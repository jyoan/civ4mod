# Make the mod of the automated tests: Mods\Trait_Workshop_AutoTest starts a test scenario by itself, checks the values of the mod with
# Python, ends the turns, lets the AI play alone for some turns and writes the results to a log. tools\run_autotest.ps1 does it all with
# one command: it calls this tool, starts the game, presses the one button left in its menu and prints the results.
#
#   python -I tools\make_autotest_mod.py [--ai-turns N] [--ai-seconds N]    make <BtS>\Mods\Trait_Workshop_AutoTest
#                                              [--cases a,b] [--no-saves]  only these cases, without the quick saves between them
#                                              [--no-cases]                the game starts and waits for a request
#                                              [--seed N]                  other random numbers (1 without it)
#                                              [--scenario NAME]           another start: SCENARIOS in a file with the cases
#                                              [--world "MAUI HAWAII, .."] the map of the Earth with these leaders instead, where only the
#                                                                          AI plays (tools\make_world_scenario.py)
#                                              [--package FILE.zip]        with --world: the mod of a release zip (tools\package.py, the
#                                                                          Japanese edition) instead of Assets\
#                                              [--dll FILE]                another DLL than that of Assets\ (tools\compare_dll.py)
#   python -I tools\make_autotest_mod.py --check                            only check the Python of tools\autotest\ (nothing is installed)
#   python -I tools\make_autotest_mod.py --remove                           delete the mod again
#   powershell -ExecutionPolicy Bypass -File tools\launch.ps1 -Mod Trait_Workshop_AutoTest
#
# The mod is a copy of Assets\ with the test data (build.bat first when the DLL has changed) and
#   - the Python of tools\autotest\: the runner (CvAutoTest.py) and the entry point of the events. The cases and the watcher of the AI
#     (CASES below) are read from the repository while the game runs
#   - TRAIT_TEST_AI without two things that change the values of the cases by chance: a random basic trait in the first turn
#     (TraitGain/RandomBasic), and the projects that move a city, with which the AI Mansa takes its capital away from the sea
#   - the technologies of the test data with a lower iAIWeight: at the end of a long game the AI learns them, and founds test religions
#   - the scenario with its ModPath changed to this mod
#   - an .ini with SkipMainMenu = 1 and ForceScenario, as in the mod Afterworld of BtS: the settings of the player are not touched
# Nothing of it goes to Assets\ or to the released mod. The results, in Documents\My Games\Beyond the Sword(J)\Logs:
#   AutoTest.log       the cases (ok / FAIL / RESULT); every run ends with a line that starts with END, or the game has crashed
#   AutoTest_ai.csv    a line for each player and turn of the game of the AI alone
#   AutoTest_aiuse.tsv, AutoTest_history.tsv    what the players did in it (tools\ai_report.py)
#   AutoTest_pictures\ the pictures that the cases have taken of the window (tools\run_autotest.ps1 does it)
# The quick save of the game is used to go back to the start before every case; tools\run_autotest.ps1 keeps those of the player.
#
# Exit code: 0 = done, 1 = an error (nothing is installed), 2 = Civ4 is running (nothing is installed)

import ast
import importlib.util
import os
import re
import shutil
import sys
import zipfile

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOURCE = os.path.join(REPO, 'tools', 'autotest')
TEST_MOD = 'Trait_Workshop_AutoTest'
SCENARIO = 'Claude_Test_V3.CivBeyondSwordWBSave'
TRAITS = os.path.join('XML', 'Civilizations', 'CIV4TraitInfos.xml')
PROJECTS = os.path.join('XML', 'GameInfo', 'CIV4ProjectInfo.xml')
TECHS = os.path.join('XML', 'Technologies', 'CIV4TechInfos.xml')
MARKER = 'made_by_make_autotest_mod.txt'
USER = os.path.join(os.path.expanduser('~'), 'Documents', 'My Games', 'Beyond the Sword(J)')
LOGS = os.path.join(USER, 'Logs')
# The file of tools\autotest\ and its place in Assets\Python\
PYTHON = {
	'CvAutoTest.py': 'CvAutoTest.py',
	'CvEventInterface.py': os.path.join('EntryPoints', 'CvEventInterface.py'),
}
# The game reads these from the repository, in this order. Those with "Civ" are only in the branch with the real civilizations
CASES = ['CvAutoTestWatch.py', 'CvAutoTestCases.py', 'CvAutoTestScreens.py', 'CvAutoTestTexts.py', 'CvAutoTestCivs.py', 'CvAutoTestCivAI.py', 'CvAutoTestCivScreens.py']
# Built-in functions that came after Python 2.4
NEW_NAMES = ['all', 'any', 'next', 'bin', 'bytes', 'print', 'format', 'nonlocal']


def load_tool(name):
	spec = importlib.util.spec_from_file_location(name, os.path.join(REPO, 'tools', name + '.py'))
	module = importlib.util.module_from_spec(spec)
	spec.loader.exec_module(module)
	return module


def python_errors(path, new_syntax):
	"""What the Python 2.4 of the game would not read in a file of tools\\autotest\\"""
	name = os.path.basename(path)
	data = open(path, 'rb').read()
	try:
		tree = ast.parse(data.decode('ascii'))
	except (UnicodeDecodeError, SyntaxError) as e:
		return ['%s: %s' % (name, e)]
	errors = []
	for node in ast.walk(tree):
		line = getattr(node, 'lineno', 0)
		kind = type(node).__name__
		if kind in new_syntax:
			errors.append('%s line %d: %s' % (name, line, new_syntax[kind]))
		elif kind in ('With', 'AsyncFunctionDef', 'Nonlocal', 'YieldFrom', 'Match'):
			errors.append('%s line %d: Python 2.4 has no %s' % (name, line, kind))
		elif kind == 'Try' and (node.finalbody and node.handlers or [h for h in node.handlers if h.name]):
			errors.append('%s line %d: Python 2.4 has no "except ... as" and no "except" with "finally"' % (name, line))
		elif kind == 'Call' and isinstance(node.func, ast.Name) and node.func.id in NEW_NAMES:
			errors.append('%s line %d: Python 2.4 has no %s()' % (name, line, node.func.id))
	return errors


def replaced(text, pattern, value, what):
	"""The text with the one match of the pattern replaced."""
	text, count = re.subn(pattern, lambda m: value, text)
	if count != 1:
		raise SystemExit('ERROR: %s: %d places instead of 1' % (what, count))
	return text


def without_random_trait(text):
	"""The traits without TraitGain/RandomBasic of TRAIT_TEST_AI."""
	start = text.index('<Type>TRAIT_TEST_AI</Type>')
	end = text.index('</TraitInfo>', start)
	info = replaced(text[start:end], r'(?s)\s*<TraitGain>\s*<RandomBasic>.*?</RandomBasic>\s*</TraitGain>', '', 'RandomBasic of TRAIT_TEST_AI')
	return text[:start] + info + text[end:]


def without_moving_cities(text):
	"""The projects, those that move a city without TRAIT_TEST_AI in their PrereqOrTraits."""
	infos = re.split(r'(?=<ProjectInfo>)', text)
	for i, info in enumerate(infos):
		if '<RelocateDirection>' in info:
			infos[i] = re.sub(r'\s*<TraitType>TRAIT_TEST_AI</TraitType>', '', info)
	return ''.join(infos)


def without_test_techs(text):
	"""The technologies, those of the test data that the AI should not learn with a weight that is low enough."""
	return text.replace('<iAIWeight>-10000</iAIWeight>', '<iAIWeight>-100000</iAIWeight>')


def read(path):
	return open(path, 'rb').read().decode('ascii')


def package_files(path):
	"""{place in the folder of the mod: its bytes} of a release zip, which has one folder with the name of the mod."""
	with zipfile.ZipFile(path) as z:
		return {name.split('/', 1)[1]: z.read(name) for name in z.namelist() if not name.endswith('/')}


def scenario_changes(name):
	"""What changes in the scenario for another start: SCENARIOS of the files with the cases."""
	for path in [os.path.join(SOURCE, cases) for cases in CASES]:
		for node in ast.parse(read(path)).body if os.path.isfile(path) else []:
			if isinstance(node, ast.Assign) and getattr(node.targets[0], 'id', '') == 'SCENARIOS':
				changes = ast.literal_eval(node.value)
				if name in changes:
					return changes[name]
	raise SystemExit('ERROR: no file with cases has %s in SCENARIOS' % name)


def write(path, text):
	os.makedirs(os.path.dirname(path), exist_ok=True)
	open(path, 'wb').write(re.sub(r'\r?\n', '\r\n', text).encode('ascii'))


def remove(folder):
	"""Delete the mod this tool made. False if the folder is something else."""
	if not os.path.isdir(folder):
		return True
	if not os.path.isfile(os.path.join(folder, MARKER)):
		print('ERROR: %s was not made by this tool (no %s): not touched' % (folder, MARKER))
		return False
	shutil.rmtree(folder)
	print('deleted %s' % folder)
	return True


def main(argv):
	numbers = {'--ai-turns': 30, '--ai-seconds': 120, '--seed': 1}
	cases = []
	start = ''
	world = ''
	package = ''
	dll = ''
	flags = []
	arguments = argv[1:]
	while arguments:
		option = arguments.pop(0)
		if option in numbers and arguments and arguments[0].isdigit():
			numbers[option] = int(arguments.pop(0))
		elif option == '--cases' and arguments:
			cases = arguments.pop(0).split(',')
		elif option == '--scenario' and arguments:
			start = arguments.pop(0)
		elif option == '--world' and arguments:
			world = arguments.pop(0)
		elif option == '--package' and arguments:
			package = arguments.pop(0)
		elif option == '--dll' and arguments:
			dll = arguments.pop(0)
		elif option in ('--check', '--remove', '--no-saves', '--no-cases'):
			flags.append(option)
		else:
			print('unknown option %s: see the comment at the top of this file' % option)
			return 1
	if package and not world:
		print('ERROR: a release has no test data for the cases: --package needs --world')
		return 1

	errors = []
	new_syntax = load_tool('check_hooks').NEW_SYNTAX
	for name in sorted(PYTHON) + CASES:
		if 'Civ' not in name or os.path.isfile(os.path.join(SOURCE, name)):
			errors += python_errors(os.path.join(SOURCE, name), new_syntax)
	for error in errors:
		print('ERROR: ' + error)
	if errors:
		return 1
	if '--check' in flags:
		print('checked the Python of tools\\autotest: no errors, nothing installed')
		return 0

	deploy = load_tool('deploy_english')
	mod_name = deploy.read_setting(REPO, 'MODNAME')
	bts = deploy.read_setting(REPO, 'BTS')
	if deploy.civ4_running(bts):
		print('Civ4 is running: nothing done')
		return 2
	target = os.path.join(bts, 'Mods', TEST_MOD)
	if '--remove' in flags:
		return 0 if remove(target) else 1
	if not os.path.isfile(os.path.join(REPO, 'Assets', 'CvGameCoreDLL.dll')):
		print('ERROR: Assets\\CvGameCoreDLL.dll is missing: run build.bat')
		return 1

	# Everything that can fail comes before the old mod is deleted
	release = package_files(package) if package else {}
	ini = release[mod_name + '.ini'].decode('ascii') if package else read(os.path.join(REPO, mod_name + '.ini'))
	for setting, value in (('SkipMainMenu', '1'), ('ForceScenario', SCENARIO), ('SinglePlayerOnly', '1'), ('AllowPublicMaps', '0'),
			('Name', TEST_MOD), ('Description', 'Automated tests of Trait Workshop')):
		ini = replaced(ini, r'(?m)^%s *=[^\r\n]*' % setting, '%s = %s' % (setting, value), 'the .ini, ' + setting)
	if world:
		scenario = load_tool('make_world_scenario').make(REPO, bts, world)
	else:
		scenario = read(os.path.join(REPO, 'PublicMaps', SCENARIO)).replace('\r\n', '\n')
	scenario = replaced(scenario, r'(?m)^\tModPath=[^\n]*', '\tModPath=Mods\\' + TEST_MOD, 'the scenario, ModPath')
	for old, new in scenario_changes(start) if start else []:
		scenario = replaced(scenario, re.escape(old), new, 'the scenario, ' + old)
	if not package:
		traits = without_random_trait(read(os.path.join(REPO, 'Assets', TRAITS)))
		projects = without_moving_cities(read(os.path.join(REPO, 'Assets', PROJECTS)))
		techs = without_test_techs(read(os.path.join(REPO, 'Assets', TECHS)))
	settings = {
		'LOG_PATH': os.path.join(LOGS, 'AutoTest.log'),
		'CSV_PATH': os.path.join(LOGS, 'AutoTest_ai.csv'),
		'REQUEST_PATH': os.path.join(LOGS, 'AutoTest_request.py'),
		'ANSWER_PATH': os.path.join(LOGS, 'AutoTest_answer.txt'),
		'ALIVE_PATH': os.path.join(LOGS, 'AutoTest_alive.txt'),
		'BASE_PATH': os.path.join(LOGS, 'AutoTest_start.CivBeyondSwordSave'),
		'QUICK_FOLDER': os.path.join(USER, 'Saves', 'single', 'quick'),
		'CASES_PATHS': [os.path.join(SOURCE, name) for name in CASES],
		'RUNNER_PATH': os.path.join(SOURCE, 'CvAutoTest.py'),
		'FIRST_CASES': cases or ([] if world or '--no-cases' in flags else ['CASES']),		# on another map there is only the game of the AI
		'USE_SAVES': '--no-saves' not in flags and not world,
		'AI_TURNS': numbers['--ai-turns'],
		'AI_SECONDS': numbers['--ai-seconds'],
		'SEED': numbers['--seed'],
	}
	config = '# Written by tools\\make_autotest_mod.py\n' + ''.join('%s = %r\n' % item for item in sorted(settings.items()))
	if not os.path.isdir(LOGS):
		print('ERROR: %s is missing' % LOGS)
		return 1

	if not remove(target):
		return 1
	write(os.path.join(target, MARKER), 'tools\\make_autotest_mod.py makes and deletes this folder.\n')
	assets = os.path.join(target, 'Assets')
	for place, data in release.items():
		if place.startswith('Assets/'):
			os.makedirs(os.path.dirname(os.path.join(target, place)), exist_ok=True)
			open(os.path.join(target, place), 'wb').write(data)
	if not package:
		shutil.copytree(os.path.join(REPO, 'Assets'), assets, ignore=shutil.ignore_patterns('__pycache__', '*.pyc'))
		write(os.path.join(assets, TRAITS), traits)
		write(os.path.join(assets, PROJECTS), projects)
		write(os.path.join(assets, TECHS), techs)
	if dll:
		shutil.copyfile(dll, os.path.join(assets, 'CvGameCoreDLL.dll'))
	for name, place in PYTHON.items():
		write(os.path.join(assets, 'Python', place), read(os.path.join(SOURCE, name)))
	write(os.path.join(assets, 'Python', 'CvAutoTestConfig.py'), config)
	write(os.path.join(target, TEST_MOD + '.ini'), ini)
	write(os.path.join(target, 'PublicMaps', SCENARIO), scenario)
	for old in (settings['LOG_PATH'], settings['REQUEST_PATH'], settings['ALIVE_PATH']):
		if os.path.isfile(old):
			os.remove(old)
	print('made %s' % target)
	print('start it: powershell -ExecutionPolicy Bypass -File tools\\launch.ps1 -Mod %s, and press the first button' % TEST_MOD)
	print('results:  %s' % os.path.join(LOGS, 'AutoTest.log'))
	return 0


if __name__ == '__main__':
	sys.exit(main(sys.argv))
