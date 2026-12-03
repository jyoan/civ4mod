# Build the English edition of the mod and install it into the Mods folder of an English Civ4 BtS.
#
#   python -I tools\deploy_english.py "<English BtS folder>"
#
# <English BtS folder> is the folder that holds Civ4BeyondSword.exe and Assets\, for example
# "C:\Program Files (x86)\Steam\steamapps\common\Sid Meier's Civilization IV Beyond the Sword\Beyond the Sword".
# Its Warlords and base game folders are looked up next to it.
#
# The English edition is made from the Japanese one:
#   - the DLL is CvGameCoreDLL\Release_en\CvGameCoreDLL.dll (run "build.bat en" first)
#   - the Python files with CYBERFRONT blocks are converted by tools\make_english.py
#   - the font sheets are made by tools\make_english_font.py
#   - everything else in Assets\ is copied as it is
# The mod name and the Japanese game folder are read from build.bat. If Civ4 is running and the mod is already
# installed (its DLL is in use), nothing is installed.
# Exit code: 0 = done, 1 = failed, 2 = Civ4 is running (nothing installed).

import os
import re
import shutil
import subprocess
import sys
import tempfile


def read_setting(repo, name):
	text = open(os.path.join(repo, 'build.bat'), 'rb').read().decode('ascii', 'replace')
	found = re.search(r'(?m)^set "%s=(.*)"' % name, text)
	return found.group(1) if found else None


def newest_source(folder):
	newest = 0
	for name in os.listdir(folder):
		if name.endswith('.cpp') or name.endswith('.h') or name.endswith('.inl'):
			newest = max(newest, os.path.getmtime(os.path.join(folder, name)))
	return newest


def run(arguments):
	return subprocess.call([sys.executable, '-I'] + arguments)


def civ4_running(folder):
	"""True if a Civ4BeyondSword.exe of that game folder is running (the Japanese edition elsewhere does not count)."""
	output = subprocess.run(['powershell', '-NoProfile', '-Command',
		'(Get-Process -Name Civ4BeyondSword -ErrorAction SilentlyContinue).Path'],
		capture_output=True, text=True).stdout
	folder = os.path.normcase(os.path.abspath(folder)) + os.sep
	return any(os.path.normcase(line.strip()).startswith(folder) for line in output.splitlines() if line.strip())


def build_stage(repo, en_bts, stage):
	"""Put the English edition of the mod into stage/Assets (and the .ini next to it). Returns 0, or 1 on an error."""
	en_root = os.path.dirname(en_bts)
	bts = read_setting(repo, 'BTS')
	mod_name = read_setting(repo, 'MODNAME')
	if not bts or not mod_name:
		print('ERROR: BTS or MODNAME is not set in build.bat')
		return 1
	jp_root = os.path.dirname(bts)
	if not os.path.isfile(os.path.join(en_bts, 'Civ4BeyondSword.exe')) or not os.path.isdir(os.path.join(en_bts, 'Assets')):
		print('ERROR: %s is not a Beyond the Sword folder' % en_bts)
		return 1
	dll_folder = os.path.join(repo, 'CvGameCoreDLL')
	dll = os.path.join(dll_folder, 'Release_en', 'CvGameCoreDLL.dll')
	if not os.path.isfile(dll):
		print('ERROR: %s is missing. Run build.bat en first.' % dll)
		return 1
	if os.path.getmtime(dll) < newest_source(dll_folder):
		print('ERROR: %s is older than the sources. Run build.bat en first.' % dll)
		return 1
	shutil.copytree(os.path.join(repo, 'Assets'), os.path.join(stage, 'Assets'),
		ignore=shutil.ignore_patterns('__pycache__', '*.pyc'))
	if run([os.path.join(repo, 'tools', 'make_english.py'), stage]) != 0:
		return 1
	jp_folders = ';'.join([os.path.join(bts, 'Assets'), os.path.join(jp_root, 'Warlords(J)', 'Assets'), os.path.join(jp_root, 'Assets')])
	en_folders = ';'.join([os.path.join(en_bts, 'Assets'), os.path.join(en_root, 'Warlords', 'Assets'), os.path.join(en_root, 'Assets')])
	if run([os.path.join(repo, 'tools', 'make_english_font.py'), jp_folders, en_folders, stage]) != 0:
		return 1
	shutil.copyfile(dll, os.path.join(stage, 'Assets', 'CvGameCoreDLL.dll'))
	shutil.copyfile(os.path.join(repo, mod_name + '.ini'), os.path.join(stage, mod_name + '.ini'))
	# The Japanese edition marker must not be left in the Python files
	for folder, dirs, files in os.walk(os.path.join(stage, 'Assets', 'Python')):
		for name in files:
			if name.endswith('.py') and b'CYBERFRONT' in open(os.path.join(folder, name), 'rb').read():
				print('ERROR: CYBERFRONT is left in %s' % os.path.join(folder, name))
				return 1
	return 0


def main(argv):
	if len(argv) != 2:
		print(__doc__)
		return 1
	repo = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
	en_bts = os.path.abspath(argv[1])
	mod_name = read_setting(repo, 'MODNAME')
	mods = os.path.join(en_bts, 'Mods')
	if not os.path.isdir(mods):
		print('ERROR: %s does not exist' % mods)
		return 1
	stage = tempfile.mkdtemp(prefix='civ4_english_')
	try:
		if build_stage(repo, en_bts, stage) != 0:
			return 1
		target = os.path.join(mods, mod_name)
		# A running Civ4 keeps the DLL of the mod it loaded open; a folder without a DLL is not in use
		if civ4_running(en_bts) and os.path.isfile(os.path.join(target, 'Assets', 'CvGameCoreDLL.dll')):
			print('SKIPPED: Civ4 is running. Quit it and run this again.')
			return 2
		code = subprocess.call(['robocopy', os.path.join(stage, 'Assets'), os.path.join(target, 'Assets'),
			'/MIR', '/R:2', '/W:1', '/NJH', '/NJS', '/NP', '/NDL', '/NFL'])
		if code >= 8:
			print('ERROR: robocopy failed (%d)' % code)
			return 1
		shutil.copyfile(os.path.join(stage, mod_name + '.ini'), os.path.join(target, mod_name + '.ini'))
		print('Installed the English edition to: %s' % target)
		return 0
	finally:
		shutil.rmtree(stage, ignore_errors=True)


if __name__ == '__main__':
	sys.exit(main(sys.argv))
