# Make a playable mod from the XML of the beginner chapters of the manual (first-trait.md, samples.md), by doing what they tell the
# reader to do. So the examples of the manual are the ones that were tried in the game.
#
#   python -I tools\make_sample_mod.py [ja|en] [--user]    make <BtS>\Mods\Trait_Workshop_Samples (default: the Japanese manual)
#   python -I tools\make_sample_mod.py [ja|en] --check     only the checks: nothing is installed (also while Civ4 is running)
#   python -I tools\make_sample_mod.py --remove            delete it again (in both places)
#   powershell -ExecutionPolicy Bypass -File tools\launch.ps1 -Mod Trait_Workshop_Samples
#
# --user: into the MODS folder of Documents\My Games\Beyond the Sword(J) instead.
# The number of infos differs from the other mods: delete the *.dat of the cache of the game before and after.
#
# The mod is the one of the release package (Assets\ without the test data, see tools\package.py) and the blocks "```xml" of the
# chapters in their order. A block without "xml" is not used. The text between the block before (or the heading) and the block
# says where it goes, in the names in backquotes: the file (`Units\CIV4UnitInfos.xml`), the entry (`UNIT_VIKING_BESERKER`) if any,
# and the closing tag (`</UnitInfo>`) the block goes above: the first one after the <Type> of the entry, or the last one of the file.
#   - a block with the <Type> of an earlier block replaces it
#   - a block that starts with <?xml is a whole text file, written in the encoding it names, and <TEXT> goes to the end of that file
# Then all the traits of the chapters are given to the leader of first-trait.md, so one game shows them all.
#
# Checks: the XML against the Schemas (check_xml.ps1), the names and the Actions (check_refs.ps1), and that the blocks of the Japanese
# and the English manual are the same (but for the texts of the languages).
# Exit code: 0 = done, 1 = an error (nothing is installed), 2 = Civ4 is running (nothing is installed)

import importlib.util
import os
import re
import shutil
import subprocess
import sys
import tempfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CHAPTERS = ['first-trait.md', 'samples.md']
SAMPLE_MOD = 'Trait_Workshop_Samples'
MARKER = 'made_by_make_sample_mod.txt'

BLOCK = re.compile(r'(?ms)^```xml\n(.*?)^```$')
NAME = re.compile(r'`([^`\n]+)`')
TYPE = re.compile(r'<Type>(\w+)</Type>')


class SampleError(Exception):
	pass


def load_tool(name):
	spec = importlib.util.spec_from_file_location(name, os.path.join(REPO, 'tools', name + '.py'))
	module = importlib.util.module_from_spec(spec)
	spec.loader.exec_module(module)
	return module


def read_blocks(language):
	"""The XML blocks of the chapters: (chapter and line, the names in backquotes before the block, the XML)."""
	blocks = []
	for chapter in CHAPTERS:
		path = os.path.join(REPO, 'docs', 'manual', language, chapter)
		text = open(path, 'rb').read().decode('utf-8').replace('\r\n', '\n')
		end = 0
		for m in BLOCK.finditer(text):
			before = text[end:m.start()]
			heading = list(re.finditer(r'(?m)^#+ .*$', before))
			if heading:
				before = before[heading[-1].end():]
			blocks.append(('%s line %d' % (chapter, text.count('\n', 0, m.start()) + 1), NAME.findall(before), m.group(1)))
			end = m.end()
	return blocks


def without_texts(xml):
	"""The XML of a block without what differs between the languages of the manual."""
	xml = re.sub(r'encoding="[^"]*"', 'encoding=""', xml)
	return re.sub(r'<(English|French|German|Italian|Spanish|Japanese)>.*?</\1>', r'<\1/>', xml)


def compare_manuals():
	"""Report the blocks that differ between the Japanese and the English manual. Returns False if there are any."""
	paths = [os.path.join(REPO, 'docs', 'manual', 'en', chapter) for chapter in CHAPTERS]
	missing = [path for path in paths if not os.path.isfile(path)]
	if missing:
		print('the English manual has no %s yet: not compared' % ', '.join(os.path.basename(path) for path in missing))
		return True
	japanese = read_blocks('ja')
	english = read_blocks('en')
	same = len(japanese) == len(english)
	if not same:
		print('ERROR: %d blocks in the Japanese manual, %d in the English one' % (len(japanese), len(english)))
	for ja, en in zip(japanese, english):
		if without_texts(ja[2]) != without_texts(en[2]):
			print('ERROR: the blocks differ: ja %s, en %s' % (ja[0], en[0]))
			same = False
	return same


class SampleMod:
	def __init__(self, assets):
		self.assets = assets
		self.text_file = None		# (path, encoding) of the text file of the reader
		self.added = {}				# the <Type> of the blocks so far: (path, XML)
		self.leader = None			# (path, <Type>, closing tag) of the first leader who got a trait
		self.given = []

	def find(self, name):
		"""The file a chapter means with "MyMod\\Assets\\XML\\Units\\CIV4UnitInfos.xml" or "Units\\CIV4UnitInfos.xml"."""
		relative = re.sub(r'^.*Assets\\XML\\', '', name)
		path = os.path.join(self.assets, 'XML', relative)
		return path if os.path.isfile(path) else None

	def read(self, path):
		encoding = self.text_file[1] if self.text_file and self.text_file[0] == path else 'ascii'
		return open(path, 'rb').read().decode(encoding)

	def write(self, path, text):
		encoding = self.text_file[1] if self.text_file and self.text_file[0] == path else 'ascii'
		open(path, 'wb').write(re.sub(r'\r?\n', '\r\n', text).encode(encoding))

	def insert(self, path, entry, closing, xml):
		"""Put the XML above the closing tag: the first one after the <Type> of the entry, or the last one of the file."""
		text = self.read(path)
		if entry is None:
			position = text.rfind(closing)
		else:
			start = text.find('<Type>%s</Type>' % entry)
			if start == -1:
				raise SampleError('%s has no %s' % (os.path.basename(path), entry))
			position = text.find(closing, start)
		if position == -1:
			raise SampleError('%s has no %s' % (os.path.basename(path), closing))
		position = text.rfind('\n', 0, position) + 1
		self.write(path, text[:position] + xml + text[position:])

	def apply(self, names, xml):
		if xml.startswith('<?xml'):
			files = [name for name in names if re.match(r'CIV4GameText_\w+\.xml$', name)]
			if not files:
				raise SampleError('the name of the text file (CIV4GameText_...xml) is not in the text before')
			encoding = re.search(r'encoding="([^"]+)"', xml).group(1)
			self.text_file = (os.path.join(self.assets, 'XML', 'Text', files[0]), 'cp932' if encoding == 'Shift_JIS' else encoding)
			self.write(self.text_file[0], xml)
			return 'made %s (%s)' % (files[0], encoding)
		if xml.startswith('<TEXT>'):
			if self.text_file is None:
				raise SampleError('there is no text file yet')
			self.insert(self.text_file[0], None, '</Civ4GameText>', xml)
			return 'texts in %s' % os.path.basename(self.text_file[0])

		types = TYPE.findall(xml)
		if types and types[0] in self.added:
			path, old = self.added[types[0]]
			text = self.read(path).replace('\r\n', '\n')
			if text.count(old) != 1:
				raise SampleError('the earlier %s is not in %s' % (types[0], os.path.basename(path)))
			self.write(path, text.replace(old, xml))
			self.added[types[0]] = (path, xml)
			return 'replaced %s' % types[0]

		files = [path for path in map(self.find, (name for name in names if name.endswith('.xml'))) if path]
		entries = [name for name in names if re.match(r'[A-Z][A-Z0-9]*_[A-Z0-9_]+$', name)]
		closings = [name for name in names if re.match(r'</\w+>$', name)]
		if len(files) != 1 or not closings:
			raise SampleError('the text before does not name one file of the mod and a closing tag: %s' % ', '.join(names))
		entry = entries[0] if entries else None
		if not types and entry is None:
			raise SampleError('the text before does not name the entry the block goes into')
		self.insert(files[0], None if types else entry, closings[-1], xml)
		if types:
			self.added[types[0]] = (files[0], xml)
			return 'added %s to %s' % (types[0], os.path.basename(files[0]))
		if xml.startswith('<Trait>'):
			self.given += re.findall(r'<TraitType>(\w+)</TraitType>', xml)
			self.leader = self.leader or (files[0], entry, closings[-1])
		return 'added %s to %s' % (re.match(r'<(\w+)>', xml).group(1), entry)

	def give_all_traits(self):
		"""Give the leader of the chapter the traits of the samples too."""
		names = [name for name in self.added if name.startswith('TRAIT_') and name not in self.given]
		if not names:
			return
		if self.leader is None:
			raise SampleError('no leader got a trait')
		for name in names:
			self.insert(self.leader[0], self.leader[1], self.leader[2],
				'<Trait>\n\t<TraitType>%s</TraitType>\n\t<bTrait>1</bTrait>\n</Trait>\n' % name)
		print('gave %s to %s too' % (', '.join(names), self.leader[1]))


def powershell(script, *arguments):
	return subprocess.call(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', os.path.join(REPO, 'tools', script)]
		+ list(arguments), stdin=subprocess.DEVNULL)


def targets(bts):
	return [os.path.join(bts, 'Mods', SAMPLE_MOD),
		os.path.join(os.path.expanduser('~'), 'Documents', 'My Games', 'Beyond the Sword(J)', 'MODS', SAMPLE_MOD)]


def remove(folder):
	"""Delete a mod this tool made. False if the folder is something else."""
	if not os.path.isdir(folder):
		return True
	if not os.path.isfile(os.path.join(folder, MARKER)):
		print('ERROR: %s was not made by this tool (no %s): not touched' % (folder, MARKER))
		return False
	shutil.rmtree(folder)
	print('deleted %s' % folder)
	return True


def main(argv):
	options = argv[1:]
	if [option for option in options if option not in ('ja', 'en', '--user', '--check', '--remove')]:
		print(__doc__ or 'see the comment at the top of this file')
		return 1
	deploy = load_tool('deploy_english')
	package = load_tool('package')
	mod_name = deploy.read_setting(REPO, 'MODNAME')
	bts = deploy.read_setting(REPO, 'BTS')
	if '--check' not in options and deploy.civ4_running(bts):
		print('Civ4 is running: nothing done')
		return 2
	if '--remove' in options:
		return 0 if all([remove(folder) for folder in targets(bts)]) else 1
	language = 'en' if 'en' in options else 'ja'
	target = targets(bts)[1 if '--user' in options else 0]
	if not compare_manuals():
		return 1

	stage = package.long_path(tempfile.mkdtemp(prefix='civ4_samples_'))
	try:
		assets = os.path.join(stage, 'Assets')
		shutil.copytree(os.path.join(REPO, 'Assets'), assets, ignore=shutil.ignore_patterns('__pycache__', '*.pyc'))
		package.strip_tests(assets, [])
		if powershell('make_plot_lsystem.ps1', '-Bts', bts, '-Assets', assets) != 0:
			return 1
		shutil.copyfile(os.path.join(REPO, mod_name + '.ini'), os.path.join(stage, SAMPLE_MOD + '.ini'))
		open(os.path.join(stage, MARKER), 'w').write('tools\\make_sample_mod.py makes and deletes this folder.\n')

		mod = SampleMod(assets)
		for place, names, xml in read_blocks(language):
			try:
				print('%s: %s' % (place, mod.apply(names, xml)))
			except SampleError as e:
				print('ERROR: %s: %s' % (place, e))
				return 1
		mod.give_all_traits()

		# check_refs wants ASCII files: the text file as character references while it looks
		path = mod.text_file[0]
		data = open(path, 'rb').read()
		open(path, 'wb').write(data.decode(mod.text_file[1]).encode('ascii', 'xmlcharrefreplace'))
		code = powershell('check_refs.ps1', '-Bts', bts, '-Assets', assets)
		open(path, 'wb').write(data)
		if powershell('check_xml.ps1', '-Assets', assets) != 0 or code != 0:
			print('ERROR: the checks found errors: not installed')
			return 1
		if '--check' in options:
			print('checked the %s manual: no errors, nothing installed' % language)
			return 0

		if not remove(target):
			return 1
		shutil.copytree(stage, target)
		print('made %s' % target)
		return 0
	finally:
		shutil.rmtree(stage, ignore_errors=True)


if __name__ == '__main__':
	sys.exit(main(sys.argv))
