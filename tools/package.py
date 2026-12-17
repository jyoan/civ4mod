# Make the release zip of the mod of the current branch, without the test data.
#
#   python -I tools\package.py ja OUT.zip
#   python -I tools\package.py en OUT.zip --english-bts "<English BtS folder>"
#   python -I tools\package.py ja-steam OUT.zip
#
# ja: the Japanese edition. Run "build.bat" first (the DLL is CvGameCoreDLL\Release\CvGameCoreDLL.dll).
# en: the English edition (see tools\deploy_english.py). Run "build.bat en" first.
# ja-steam: for the English Steam version with the unofficial Japanese patch (Civ4 Multi Wiki, Civ4BeyondSword_japan.exe).
#   The patch is the Japanese edition (fonts, Python) with the English DLL interface, and it shows the Japanese texts
#   in the <French> slot. So the package has the Japanese Python and fonts, the DLL of "build.bat en" (CvGameCoreDLL\Release_en),
#   and the texts whose <French> is replaced by the <Japanese> of the same entry. The manual is the Japanese one;
#   the README is README_ja-steam.txt.
#
# What it does:
#   1. stages Assets\ (English: Python, fonts and DLL of the English edition)
#   2. removes the test data (see docs\test-data.md): every Info whose <Type> has the word TEST (TRAIT_TEST_GREAT_LEAP,
#      CIVILIZATION_TEST, ...; PROTEST is not a match), every text whose <Tag> has it, every XML comment that has it
#      (disabled test entries), every one-line reference to such a name left in the other Infos (a TRAIT_TEST in a list),
#      the text file CIV4GameText_TraitWorkshop_Test.xml and the console helper Python\ct.py. Fails when a list of conditions
#      (PrereqOrTraits, ...) had only such references: empty, it is no condition, so everybody could use the Info.
#      Also removes the lines from "# >>> TEST DATA" to "# <<< TEST DATA" of the other Python files (the helpers of the
#      test entries)
#   3. checks the result: no word TEST is left in the XML and in the code of the Python, and
#      tools\check_refs.ps1 -Assets finds no error
#   4. adds the modder manual of the edition (docs\manual\ja or docs\manual\en, as <MODNAME>\Manual\) when the branch has it,
#      and checks it: the links between the chapters, and no name of the test data
#   5. adds docs\package\<MODNAME>\README_<edition>.txt as <MODNAME>\README.txt, with <MODNAME> in the text replaced by the mod
#      name (fails when the file is missing; warns about the placeholders <VERSION>, <AUTHOR>, <CONTACT> that are left)
#   6. writes OUT.zip with the folder <MODNAME>\ (the mod name is MODNAME of build.bat) holding Assets\, Manual\, README.txt
#      and the .ini
#
# Exit code: 0 = done, 1 = failed (no zip is written).

import ctypes
import importlib.util
import os
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile

TOKEN = re.compile(r'(?<![A-Za-z0-9])TEST(?![A-Za-z0-9])')
# comments, processing instructions, or a tag (group 1 = "/" of a closing tag, 2 = name, 3 = "/" of an empty tag)
TAG = re.compile(r'<!--.*?-->|<\?.*?\?>|<(/?)([A-Za-z_][\w.-]*)[^>]*?(/?)>', re.S)
COMMENT = re.compile(r'<!--.*?-->', re.S)
# a one-line element whose value is a name, e.g. <TraitType>TRAIT_TEST</TraitType>
REFERENCE = re.compile(r'(?m)^[ \t]*<(\w+)>([A-Z][A-Z0-9_]*)</\1>[ \t]*\r?$')
# a list of conditions with nothing in it, e.g. <PrereqOrTraits></PrereqOrTraits>
EMPTY_CONDITION = re.compile(r'<(\w*(?i:prereq)\w*)>\s*</\1>')
INFO_TYPE = re.compile(r'<Type>(\w+)</Type>')
# the helpers of the test entries in the Python of the mod, with their marker lines
PYTHON_TEST_BEGIN = b'# >>> TEST DATA'
PYTHON_TEST_END = b'# <<< TEST DATA'
PYTHON_TEST_BLOCK = re.compile(rb'(?ms)^# >>> TEST DATA.*?^# <<< TEST DATA[^\n]*\n')

# a name of the test data in the manual (TRAIT_TEST_FOO, TEST_FOO); the names of the base game that have the word are allowed
MANUAL_TEST_NAME = re.compile(r'(?<![A-Za-z0-9])(?:[A-Z0-9]+_)*TEST(?:_[A-Z0-9]+)*(?![A-Za-z0-9])')
MANUAL_ALLOWED_NAMES = ['REVOLT_TEST_PROB']
MANUAL_LINK = re.compile(r'\]\(([^)#\s]+\.md)(?:#[^)\s]*)?\)')

README_PLACEHOLDERS = ['<VERSION>', '<AUTHOR>', '<CONTACT>']

REMOVED_FILES = ['XML/Text/CIV4GameText_TraitWorkshop_Test.xml', 'Python/ct.py']


def long_path(path):
	"""The path without 8.3 short names (the temp folder may be given with a short name)."""
	buffer = ctypes.create_unicode_buffer(1024)
	if ctypes.windll.kernel32.GetLongPathNameW(path, buffer, 1024) == 0:
		return path
	return buffer.value


def load_module(repo, name):
	spec = importlib.util.spec_from_file_location(name, os.path.join(repo, 'tools', name + '.py'))
	module = importlib.util.module_from_spec(spec)
	spec.loader.exec_module(module)
	return module


def remove_ranges(text, ranges):
	"""Remove the ranges (start, end) and the line they leave empty."""
	for start, end in sorted(ranges, reverse=True):
		line_start = text.rfind('\n', 0, start) + 1
		if text[line_start:start].strip() == '':
			start = line_start
		line_end = text.find('\n', end)
		if line_end != -1 and text[end:line_end].strip() == '':
			end = line_end + 1
		text = text[:start] + text[end:]
	return text


def strip_comments(text):
	"""Remove the XML comments that have the word TEST. Returns (new text, number removed)."""
	ranges = [(m.start(), m.end()) for m in COMMENT.finditer(text) if TOKEN.search(m.group(0))]
	return remove_ranges(text, ranges), len(ranges)


def strip_test_entries(text, key, depth):
	"""Remove the elements whose first <key> child has the word TEST. depth = the number of ancestors of such an element
	(2 for an Info: root and list, 1 for a TEXT). Returns (new text, number removed)."""
	stack = []
	ranges = []
	for m in TAG.finditer(text):
		if m.group(2) is None or m.group(3) == '/':
			continue
		if m.group(1) == '':
			stack.append([m.group(2), m.start(), m.end(), None])
			continue
		element = stack.pop()
		if element[0] != m.group(2):
			raise ValueError('the tag <%s> is closed by </%s>' % (element[0], m.group(2)))
		if element[0] == key and stack and stack[-1][3] is None:
			stack[-1][3] = text[element[2]:m.start()]
		if element[3] is not None and TOKEN.search(element[3]) and element[0] != key:
			if len(stack) != depth:
				raise ValueError('<%s>%s</%s> is at depth %d, not %d' % (key, element[3], key, len(stack), depth))
			ranges.append((element[1], m.end()))
	return remove_ranges(text, ranges), len(ranges)


def strip_references(text, name, report):
	"""Remove the one-line elements whose value is a name with the word TEST (the entry is gone). Returns the new text."""
	ranges = []
	for m in REFERENCE.finditer(text):
		if TOKEN.search(m.group(2)):
			ranges.append((m.start(), m.end()))
			report.append('%s line %d: %s' % (name, text.count('\n', 0, m.start()) + 1, m.group(0).strip()))
	return remove_ranges(text, ranges)


def empty_conditions(text):
	"""The lists of conditions that have nothing in them, as 'TYPE of the Info: tag'."""
	found = []
	for m in EMPTY_CONDITION.finditer(text):
		types = INFO_TYPE.findall(text, 0, m.start())
		found.append('%s: %s' % (types[-1] if types else '?', m.group(1)))
	return found


def strip_tests(assets, report):
	"""Remove the test data from a staged Assets folder. Returns the number of removed elements and comments."""
	total = 0
	for relative in REMOVED_FILES:
		path = os.path.join(assets, relative)
		if os.path.isfile(path):
			os.remove(path)
	for folder, dirs, files in os.walk(os.path.join(assets, 'XML')):
		for name in files:
			if not name.endswith('.xml'):
				continue
			path = os.path.join(folder, name)
			text = open(path, 'rb').read().decode('ascii')
			if not TOKEN.search(text):
				continue
			relative = os.path.relpath(path, assets)
			text, count = strip_comments(text)
			total += count
			if name.startswith('CIV4GameText'):
				key, depth = 'Tag', 1
			else:
				key, depth = 'Type', 2
			try:
				text, count = strip_test_entries(text, key, depth)
			except ValueError as e:
				raise ValueError('%s: %s' % (relative, e))
			total += count
			if key == 'Type':
				empty = empty_conditions(text)
				text = strip_references(text, relative, report)
				lost = [c for c in empty_conditions(text) if c not in empty]
				if lost:
					raise ValueError('%s: only test entries in the conditions of %s (give the Info a TEST name)' % (relative, ', '.join(lost)))
			open(path, 'wb').write(text.encode('ascii'))
	for folder, dirs, files in os.walk(os.path.join(assets, 'Python')):
		for name in files:
			if not name.endswith('.py'):
				continue
			path = os.path.join(folder, name)
			data = open(path, 'rb').read()
			begins = data.count(PYTHON_TEST_BEGIN)
			if begins == 0 and PYTHON_TEST_END not in data:
				continue
			stripped, count = PYTHON_TEST_BLOCK.subn(b'', data)
			if count != begins or data.count(PYTHON_TEST_END) != begins:
				raise ValueError('%s: a TEST DATA block is not closed or not opened' % os.path.relpath(path, assets))
			total += count
			open(path, 'wb').write(stripped)
	return total


def left_over(assets):
	"""The places where the word TEST is still left in the XML and in the code of the Python of a staged Assets folder."""
	found = []
	for folder, dirs, files in os.walk(assets):
		for name in files:
			if not (name.endswith('.xml') or name.endswith('.py')):
				continue
			path = os.path.join(folder, name)
			for number, line in enumerate(open(path, 'rb').read().decode('ascii').splitlines(), 1):
				# The examples in the comments of the Python mention test entries; they are not code
				if name.endswith('.py') and line.lstrip().startswith('#'):
					continue
				if TOKEN.search(line):
					found.append('%s line %d: %s' % (os.path.relpath(path, assets), number, line.strip()[:100]))
	return found


def check_manual(manual):
	"""The problems of a staged manual folder: a link to a chapter that is missing, a name of the test data."""
	found = []
	names = set(os.listdir(manual))
	for name in sorted(names):
		if not name.endswith('.md'):
			continue
		text = open(os.path.join(manual, name), 'rb').read().decode('utf-8')
		for target in MANUAL_LINK.findall(text):
			if target not in names:
				found.append('%s: the link to %s has no file' % (name, target))
		for number, line in enumerate(text.splitlines(), 1):
			for m in MANUAL_TEST_NAME.finditer(line):
				if m.group(0) not in MANUAL_ALLOWED_NAMES:
					found.append('%s line %d: %s' % (name, number, m.group(0)))
	return found


def french_from_japanese(text_folder):
	"""In every text entry that has <Japanese>, put its text into <French>. Returns the number of entries changed."""
	count = [0]
	def fix(entry):
		japanese = re.search(rb'<Japanese>(.*?)</Japanese>', entry.group(0), re.S)
		if not japanese:
			return entry.group(0)
		count[0] += 1
		return re.sub(rb'<French>.*?</French>', lambda m: b'<French>' + japanese.group(1) + b'</French>',
			entry.group(0), count=1, flags=re.S)
	for folder, dirs, files in os.walk(text_folder):
		for name in sorted(files):
			if not name.lower().endswith('.xml'):
				continue
			path = os.path.join(folder, name)
			data = open(path, 'rb').read()
			changed = re.sub(rb'<TEXT>.*?</TEXT>', fix, data, flags=re.S)
			if changed != data:
				open(path, 'wb').write(changed)
	return count[0]


def git_state(repo):
	def git(*arguments):
		return subprocess.run(['git', '-C', repo] + list(arguments), capture_output=True, text=True).stdout.strip()
	branch = git('branch', '--show-current')
	commit = git('rev-parse', '--short', 'HEAD')
	dirty = [l for l in git('status', '--porcelain', '--', 'Assets', 'CvGameCoreDLL', '*.ini', 'docs/manual', 'docs/package').splitlines()
		if not l.endswith('Assets/CvGameCoreDLL.dll')]
	return branch, commit, dirty


def main(argv):
	if len(argv) < 3 or argv[1] not in ('ja', 'en', 'ja-steam'):
		print(__doc__)
		return 1
	edition = argv[1]
	output = os.path.abspath(argv[2])
	english_bts = None
	if edition == 'en':
		if len(argv) != 5 or argv[3] != '--english-bts':
			print('ERROR: the English edition needs --english-bts "<English BtS folder>"')
			return 1
		english_bts = os.path.abspath(argv[4])
	elif len(argv) != 3:
		print(__doc__)
		return 1
	repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
	deploy = load_module(repo, 'deploy_english')
	mod_name = deploy.read_setting(repo, 'MODNAME')
	bts = deploy.read_setting(repo, 'BTS')

	branch, commit, dirty = git_state(repo)
	print('branch %s, commit %s, mod %s, edition %s' % (branch, commit, mod_name, edition))
	if dirty:
		print('ERROR: uncommitted changes in the mod. Commit them first:')
		for line in dirty:
			print('  ' + line)
		return 1

	stage = long_path(tempfile.mkdtemp(prefix='civ4_package_'))
	try:
		if edition == 'en':
			if deploy.build_stage(repo, english_bts, stage) != 0:
				return 1
		else:
			if edition == 'ja-steam':
				dll = os.path.join(repo, 'CvGameCoreDLL', 'Release_en', 'CvGameCoreDLL.dll')
				rebuild = 'build.bat en'
			else:
				dll = os.path.join(repo, 'CvGameCoreDLL', 'Release', 'CvGameCoreDLL.dll')
				rebuild = 'build.bat'
			if not os.path.isfile(dll) or os.path.getmtime(dll) < deploy.newest_source(os.path.join(repo, 'CvGameCoreDLL')):
				print('ERROR: %s is missing or older than the sources. Run %s first.' % (dll, rebuild))
				return 1
			shutil.copytree(os.path.join(repo, 'Assets'), os.path.join(stage, 'Assets'),
				ignore=shutil.ignore_patterns('__pycache__', '*.pyc'))
			shutil.copyfile(dll, os.path.join(stage, 'Assets', 'CvGameCoreDLL.dll'))
			shutil.copyfile(os.path.join(repo, mod_name + '.ini'), os.path.join(stage, mod_name + '.ini'))
			if edition == 'ja-steam':
				entries = sum(french_from_japanese(os.path.join(stage, 'Assets', *folder)) for folder in (('XML', 'Text'), ('Modules',)))
				print('put the Japanese text into <French> in %d entries' % entries)
		assets = os.path.join(stage, 'Assets')

		references = []
		removed = strip_tests(assets, references)
		print('removed %d test elements and comments' % removed)
		for line in references:
			print('removed a reference: ' + line)
		# The plot L-system again, without the test improvements
		if subprocess.call(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File',
				os.path.join(repo, 'tools', 'make_plot_lsystem.ps1'), '-Bts', bts, '-Assets', assets]) != 0:
			print('ERROR: make_plot_lsystem failed for the package')
			return 1
		problems = left_over(assets)
		if problems:
			print('ERROR: the word TEST is left:')
			for line in problems:
				print('  ' + line)
			return 1
		if subprocess.call(['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File',
				os.path.join(repo, 'tools', 'check_refs.ps1'), '-Bts', bts, '-Assets', assets]) != 0:
			print('ERROR: check_refs found errors in the package')
			return 1

		manual = os.path.join(repo, 'docs', 'manual', 'ja' if edition == 'ja-steam' else edition)
		if os.path.isdir(manual):
			shutil.copytree(manual, os.path.join(stage, 'Manual'))
			problems = check_manual(os.path.join(stage, 'Manual'))
			if problems:
				print('ERROR: problems in the manual:')
				for line in problems:
					print('  ' + line)
				return 1
			print('added the manual (%d files)' % len(os.listdir(os.path.join(stage, 'Manual'))))
		else:
			print('no manual in this branch (docs\\manual\\%s)' % os.path.basename(manual))

		readme = os.path.join(repo, 'docs', 'package', mod_name, 'README_%s.txt' % edition)
		if not os.path.isfile(readme):
			print('ERROR: %s is missing' % readme)
			return 1
		data = open(readme, 'rb').read().replace(b'<MODNAME>', mod_name.encode('ascii'))
		open(os.path.join(stage, 'README.txt'), 'wb').write(data)
		left = [p for p in README_PLACEHOLDERS if p.encode('ascii') in data]
		if left:
			print('WARNING: the README still has %s' % ', '.join(left))

		if os.path.isfile(output):
			os.remove(output)
		count = 0
		with zipfile.ZipFile(output, 'w', zipfile.ZIP_DEFLATED) as z:
			for folder, dirs, files in os.walk(stage):
				dirs.sort()
				for name in sorted(files):
					path = os.path.join(folder, name)
					z.write(path, os.path.join(mod_name, os.path.relpath(path, stage)))
					count += 1
		print('wrote %s (%d files, %.1f MB)' % (output, count, os.path.getsize(output) / 1048576.0))
		return 0
	finally:
		shutil.rmtree(stage, ignore_errors=True)


if __name__ == '__main__':
	sys.exit(main(sys.argv))
