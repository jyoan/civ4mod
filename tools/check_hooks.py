# Checks the Python expressions of the XML (PyOn..., PyCondition, PyRequirement, PyResult, PyMiscast) and the Actions without
# starting the game.
# tools\check_refs.ps1 runs it when Python 3 is installed. By hand:
#   python -I tools\check_hooks.py [<Assets folder>]
#
# Errors, each with the item, the tag and the line:
#   - an expression that is not Python, or that uses something Python 2.4 (the Python of the game) does not have
#   - a name that does not exist, with the nearest name ("did you mean gainGold?")
#   - a function of CvHookUtils.py etc. with the wrong number of arguments
#   - a method that CyPlayer, CyCity, CyUnit or CyPlot does not have (only when the C++ sources are in the repository)
# Actions (only when the C++ sources are in the repository, as the tables of CvActions.cpp are read):
#   - a When that is not an event, with the nearest name
#   - a tag of If or Do that the event does not have, a tag twice, a list with the wrong kind of types, and a Do without an effect or
#     with a part missing
#   - Do/Python and If/PyCondition, as the hook of the event
#   - the tables themselves: the events against the names of the Python hooks, and the elements of Actions in the Schemas (they are
#     written by tools\make_actions_schema.py from tools\actions_schema.xml)
# Values that the game accepts without a word, but that do not do what they look like:
#   - a comment before an entry of a list of an info, with which the game does not read the last entry
#   - iCombatLimit 0 of a unit with a strength (as in a copy of the worker), with which it never attacks
# The names in quotes ('TECH_X') are checked by check_refs.ps1. The game looks for the first two kinds itself when a game starts
# (CvHookErrors.py). The names an expression can use are read from HOOK_ARGUMENTS of CvTraitInterface.py, UNIT_HOOK_ARGUMENTS and
# INFO_HOOK_ARGUMENTS of CvHookInterface.py and INFO_HOOKS of CvHookErrors.py, so a new hook needs no change here.
# Output: one line for each error as check_refs.ps1 writes them, then a line "check_hooks: ..."
# Exit code: 0 = no errors, 1 = errors.

import ast
import difflib
import glob
import html
import os
import re
import sys
import xml.etree.ElementTree as ElementTree
import xml.parsers.expat

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import make_actions_schema

# The infos of the XML: the element of an item, and the file
INFO_FILES = {
	'Trait': r'Civilizations\CIV4TraitInfos.xml',
	'Building': r'Buildings\CIV4BuildingInfos.xml',
	'Promotion': r'Units\CIV4PromotionInfos.xml',
	'Tech': r'Technologies\CIV4TechInfos.xml',
	'Civic': r'GameInfo\CIV4CivicInfos.xml',
	'Religion': r'GameInfo\CIV4ReligionInfo.xml',
	'Corporation': r'GameInfo\CIV4CorporationInfo.xml',
	'Project': r'GameInfo\CIV4ProjectInfo.xml',
	'Improvement': r'Terrain\CIV4ImprovementInfos.xml',
	'Unit': r'Units\CIV4UnitInfos.xml',
	'Spell': r'Units\CIV4SpellInfos.xml',
}

# The class of the names an expression can use
NAME_CLASSES = {
	'pPlayer': 'CyPlayer', 'pCity': 'CyCity', 'pPlot': 'CyPlot', 'pUnit': 'CyUnit', 'pOpponent': 'CyUnit', 'pEnemy': 'CyUnit',
	'pCaster': 'CyUnit',
}

# The built-in names of Python 2.4
BUILTINS = set('''ArithmeticError AssertionError AttributeError Exception False IndexError KeyError NameError None TypeError
	ValueError True ZeroDivisionError abs apply basestring bool buffer callable chr classmethod cmp coerce compile complex delattr
	dict dir divmod enumerate eval execfile file filter float frozenset getattr globals hasattr hash help hex id input int intern
	isinstance issubclass iter len list locals long map max min object oct open ord pow property range raw_input reduce reload repr
	reversed round set setattr slice sorted staticmethod str sum super tuple type unichr unicode vars xrange zip'''.split())

# What Python 3 reads and Python 2.4 does not
NEW_SYNTAX = {
	'IfExp': 'Python 2.4 has no "a if condition else b" (write: condition and a)',
	'JoinedStr': "Python 2.4 has no f'...' (write: 'text %d' % value)",
	'NamedExpr': 'Python 2.4 has no :=',
	'Set': 'Python 2.4 has no {a, b} (write: [a, b])',
	'SetComp': 'Python 2.4 has no {... for ...}',
	'DictComp': 'Python 2.4 has no {...: ... for ...}',
	'MatMult': 'Python 2.4 has no @ operator',
}


def read(path):
	with open(path, 'rb') as f:
		return f.read().decode('latin-1')


def literal(text, name):
	"""The value of a table (NAME = (...) or {...}) of a Python file of the mod"""
	start = re.search(r'^%s = ' % name, text, re.M)
	if start is None:
		raise SystemExit('check_hooks: %s not found' % name)
	close = {'(': ')', '{': '}'}[text[start.end()]]
	end = re.search(r'^\%s' % close, text[start.end():], re.M)
	return ast.literal_eval(text[start.end():start.end() + end.end()])


def function_arguments(text):
	"""The functions a file defines at the top level: name -> (least, most, text of the arguments); most None: any number"""
	functions = {}
	for m in re.finditer(r'^def (\w+)\((.*?)\):', text, re.M | re.S):
		try:
			arguments = ast.parse('def f(%s): pass' % m.group(2)).body[0].args
		except SyntaxError:
			functions[m.group(1)] = (0, None, m.group(2))
			continue
		most = len(arguments.args)
		least = most - len(arguments.defaults)
		functions[m.group(1)] = (least, None if arguments.vararg or arguments.kwarg else most, ' '.join(m.group(2).split()))
	return functions


class Names:
	"""What the expressions of one module (CvTraitInterface etc.) can use"""

	def __init__(self, python_folder, module):
		self.functions = {}
		self.names = set(BUILTINS)
		self.add(python_folder, module, set())

	def add(self, python_folder, module, done):
		if module in done:
			return
		done.add(module)
		paths = glob.glob(os.path.join(python_folder, '**', module + '.py'), recursive=True)
		if not paths:
			return	# a module of the game (CvPythonExtensions)
		text = read(paths[0])
		for m in re.finditer(r'^from (\w+) import \*', text, re.M):
			self.add(python_folder, m.group(1), done)
		self.functions.update(function_arguments(text))
		self.names.update(re.findall(r'^(?:class |import )?(\w+)(?: =|[(:]|\s*$)', text, re.M))

	def has(self, name):
		# The classes and the enums of the game (CvPythonExtensions)
		return name in self.names or name in self.functions or re.match(r'Cy[A-Z]|[A-Z]\w*Types$', name) is not None


def class_methods():
	"""The methods of CyPlayer, CyCity, CyUnit and CyPlot, from the C++ sources; empty when they are not there"""
	methods = {}
	for name in set(NAME_CLASSES.values()):
		found = set()
		for path in glob.glob(os.path.join(REPO, 'CvGameCoreDLL', name + 'Interface*.cpp')):
			found.update(re.findall(r'\.def\("(\w+)"', read(path)))
		if found:
			methods[name] = found
	return methods


def comments_in_lists(path):
	"""The comments before an entry of a list in an info: (line, type of the info, tag of the list). The functions of BtS that read a list
	(SetVariableListTagPair and others) count its entries, and take the comment for the first one: they never come to the last entry"""
	found = []
	nodes = []		# from the root to where the parser is: tag, type of its info, tags of its children, lines of the comments, how many of them are before a child
	parser = xml.parsers.expat.ParserCreate()

	def start(tag, attributes):
		item = None if not nodes else [''] if tag.endswith('Info') else nodes[-1][1]
		if nodes:
			nodes[-1][2].append(tag)
			nodes[-1][4] = len(nodes[-1][3])
		nodes.append([tag, item, [], [], 0])

	def text(data):
		if len(nodes) > 1 and nodes[-1][0] == 'Type' and nodes[-2][0].endswith('Info'):
			nodes[-1][1][0] += data.strip()

	def comment(data):
		if nodes:
			nodes[-1][3].append(parser.CurrentLineNumber)

	def end(tag):
		tag, item, children, lines, before = nodes.pop()
		if nodes and item is not None and nodes[-1][1] is item and len(set(children)) == 1:
			found.extend((line, item[0], tag) for line in lines[:before])

	parser.StartElementHandler = start
	parser.EndElementHandler = end
	parser.CharacterDataHandler = text
	parser.CommentHandler = comment
	with open(path, 'rb') as f:
		parser.ParseFile(f)
	return sorted(found)


def units_that_never_attack(path):
	"""The units with a strength, but with iCombatLimit 0 and without bOnlyDefensive: (line, type). CvUnit::canAttack compares the damage of the
	defender with that limit"""
	found = []
	text = read(path)
	for m in re.finditer(r'<UnitInfo>.*?</UnitInfo>', text, re.S):
		values = dict(re.findall(r'<(Type|iCombat|iCombatLimit|bOnlyDefensive)>([^<]*)</', m.group()))
		if int(values.get('iCombat', 0)) > 0 and int(values.get('iCombatLimit', 0)) == 0 and values.get('bOnlyDefensive', '0') != '1':
			found.append((text.count('\n', 0, m.start()) + 1, values['Type']))
	return found


def nearest(name, names):
	near = difflib.get_close_matches(name, sorted(names), 1, 0.7)
	return ' (did you mean %s?)' % near[0] if near else ''


def problems(expression, arguments, names, methods):
	"""The mistakes of one expression, as texts"""
	try:
		tree = ast.parse(expression.strip(), mode='eval')
	except SyntaxError as e:
		near = expression.strip()[max(0, (e.offset or 1) - 1):][:20]
		return ['not a Python expression: %s%s' % (e.msg, ' near "%s"' % near if near else ' at the end')]
	found = []
	own = set(arguments)
	for node in ast.walk(tree):
		kind = type(node).__name__
		if kind in NEW_SYNTAX:
			found.append(NEW_SYNTAX[kind])
		if isinstance(node, ast.Lambda):
			own.update(a.arg for a in node.args.args)
		elif isinstance(node, ast.Name) and isinstance(node.ctx, ast.Store):
			own.add(node.id)
	for node in ast.walk(tree):
		if isinstance(node, ast.Name) and isinstance(node.ctx, ast.Load) and node.id not in own and not names.has(node.id):
			found.append('%s does not exist%s. This tag can use %s' % (node.id, nearest(node.id, own | names.names | set(names.functions)), ', '.join(arguments)))
		elif isinstance(node, ast.Attribute) and isinstance(node.value, ast.Name) and node.value.id in arguments:
			known = methods.get(NAME_CLASSES.get(node.value.id))
			if known and node.attr not in known:
				found.append('%s has no %s%s' % (node.value.id, node.attr, nearest(node.attr, known)))
		elif isinstance(node, ast.Call) and isinstance(node.func, ast.Name) and node.func.id not in own and node.func.id in names.functions:
			least, most, text = names.functions[node.func.id]
			if any(isinstance(a, ast.Starred) for a in node.args) or any(k.arg is None for k in node.keywords):
				continue
			count = len(node.args) + len(node.keywords)
			if count < least or (most is not None and count > most):
				found.append('%s has %d arguments, it takes %s(%s)' % (node.func.id, count, node.func.id, text))
	return found


class Actions:
	"""The tables of CvActions.cpp: the events and what they have, and the tags of If and Do"""

	# Other ways an event has something: (what a tag needs, what the event has)
	OTHER_ARGS = {
		'ACTION_ARG_PLAYER': ('ACTION_ARG_TEAM', 'ACTION_ARG_ENEMY', 'ACTION_ARG_DYING_ENEMY', 'ACTION_ARG_VICTIM', 'ACTION_ARG_FOREIGN_CITY'),
		'ACTION_ARG_FIRST': ('ACTION_ARG_ORDER',),
		'ACTION_ARG_UNIT': ('ACTION_ARG_DYING_UNIT', 'ACTION_ARG_VICTIM'),
	}
	# The units of the event: of the player and of the other one
	OWN_UNIT = ('ACTION_ARG_UNIT', 'ACTION_ARG_DYING_UNIT')
	OTHER_UNIT = ('ACTION_ARG_ENEMY', 'ACTION_ARG_DYING_ENEMY', 'ACTION_ARG_VICTIM')
	CITY = ('ACTION_ARG_CITY', 'ACTION_ARG_FOREIGN_CITY')
	# The tags of the types in the lists
	LISTS = {
		'UnitClasses': 'UnitClassType', 'BuildingClasses': 'BuildingClassType', 'Techs': 'TechType', 'Religions': 'ReligionType',
		'Corporations': 'CorporationType', 'Projects': 'ProjectType', 'Civics': 'CivicType', 'Improvements': 'ImprovementType',
		'Routes': 'RouteType', 'Promotions': 'PromotionType', 'UnitCombats': 'UnitCombatType', 'Domains': 'DomainType',
		'Terrains': 'TerrainType', 'Features': 'FeatureType', 'FreeTraits': 'TraitType', 'GainPromotions': 'PromotionType',
		'LosePromotions': 'PromotionType',
	}
	UNIT_EFFECTS = ('GainPromotions', 'LosePromotions')
	PLOT_EFFECTS = ('ImprovementType', 'RouteType', 'FeatureType')

	def __init__(self):
		self.events = {}	# Trait or Unit -> {event: its arguments}. The promotions have the events of the units
		path = os.path.join(REPO, 'CvGameCoreDLL', 'CvActions.cpp')
		if not os.path.exists(path):
			return
		text = read(path)
		for info, table in (('Trait', 'g_aActionEvents'), ('Unit', 'g_aUnitActionEvents'), ('Building', 'g_aBuildingActionEvents'), ('Tech', 'g_aTechActionEvents'), ('Civic', 'g_aCivicActionEvents'),
				('Religion', 'g_aReligionActionEvents'), ('Corporation', 'g_aCorporationActionEvents'), ('Project', 'g_aProjectActionEvents'), ('Improvement', 'g_aImprovementActionEvents')):
			rows = re.search(r'ActionEventInfo %s\[\] =\s*\{(.*?)^\};' % table, text, re.M | re.S).group(1)
			self.events[info] = dict((m.group(1), m.group(2).split(', '))
				for m in re.finditer(r'^\t\{ "(On\w+)", "\w+", \w+, "\w*", \{ ([^}]*) \} \},', rows, re.M))
		self.needs = dict(re.findall(r'^\t\{ "(\w+)", (ACTION_ARG_\w+), (?:ACTION_INFO_\w+ |"\w+", "\w+" )\},', text, re.M))
		self.needs['iVoyagePercent'] = 'ACTION_ARG_VOYAGE'
		self.needs['iTimeZones'] = 'ACTION_ARG_TIME_ZONES'
		effects = re.findall(r'^\tX\(\w+, "(\w+)", "\w+",(?: \w+,)? (ACTION_SCOPE_\w+)\)', text, re.M)
		self.numbers = [tag for tag, _ in effects]	# and the yes or no effects
		self.unit_effects = [tag for tag, scope in effects if scope == 'ACTION_SCOPE_UNIT']
		self.plot_effects = [tag for tag, scope in effects if scope == 'ACTION_SCOPE_PLOT']
		self.speeds = re.findall(r'^\t\{ "(\w+)", &CvGameSpeedInfo', text, re.M)

	def table(self, info):
		return self.events['Unit' if info == 'Promotion' else info]

	def event(self, info, when):
		"""The name of the event; the traits and the units have other names for two, and both work"""
		names = {'OnCombatWin': 'OnCombatWon', 'OnCombatLoss': 'OnCombatLost'}
		if info != 'Trait':
			names = dict((b, a) for a, b in names.items())
		return names.get(when, when)

	def table_problems(self, hooks):
		"""An event that does not match its Python hook (a mistake in CvActions.cpp, CvTraitInterface.py or CvHookInterface.py), and
		different elements of Actions in the two Schemas"""
		found = []
		for info, own, file in (('Trait', 2, 'CvTraitInterface.py'), ('Unit', 1, 'CvHookInterface.py'), ('Building', 2, 'CvHookInterface.py'), ('Tech', 2, 'CvHookInterface.py'), ('Civic', 2, 'CvHookInterface.py'),
				('Religion', 2, 'CvHookInterface.py'), ('Corporation', 2, 'CvHookInterface.py'), ('Project', 2, 'CvHookInterface.py'), ('Improvement', 2, 'CvHookInterface.py')):
			tags = dict((tag[2:], arguments) for (i, tag), (_, arguments) in hooks.items() if i == info and tag.startswith('PyOn'))
			for when in sorted(set(tags) | set(self.table(info))):
				if when not in tags or when not in self.table(info):
					found.append('%s (%s) is only in %s' % (when, info, file if when in tags else 'CvActions.cpp'))
				elif len([a for a in self.table(info)[when] if a != 'NO_ACTION_ARG']) != len(tags[when]) - own:
					found.append('%s (%s) has other arguments in CvActions.cpp than in %s' % (when, info, file))
		path = os.path.join(REPO, 'CvGameCoreDLL', 'CvUnitEvents.h')
		if os.path.exists(path):
			tags = set(re.findall(r'^\tX\(\w+, "Py(\w+)"\)', read(path), re.M))
			for when in sorted(tags ^ set(self.table('Unit'))):
				found.append('%s is only in one of UNIT_EVENT_LIST and g_aUnitActionEvents' % when)
		path = os.path.join(REPO, 'CvGameCoreDLL', 'CvInfoEvents.cpp')
		if os.path.exists(path):
			for info, tags in re.findall(r'g_asz(\w+)EventTags\[\w+\] =\s*\{(.*?)\};', read(path), re.S):
				tags = set(re.findall(r'"Py(\w+)"', tags))
				for when in sorted(tags ^ set(self.table(info))):
					found.append('%s is only in one of g_asz%sEventTags of CvInfoEvents.cpp and the table of CvActions.cpp' % (when, info))
		# The Schemas have the elements of tools\actions_schema.xml (written by tools\make_actions_schema.py), and the Schema of the traits
		# has the same elements of Actions
		fragment = make_actions_schema.read(make_actions_schema.FRAGMENT)
		civilizations = make_actions_schema.read(os.path.join(REPO, 'Assets', 'XML', r'Civilizations\CIV4CivilizationsSchema.xml'))
		for name in ('If', 'Do', 'UnitCondition', 'OpponentCondition', 'PlotCondition', 'CityCondition', 'Action'):
			elements = [re.search(r'<ElementType name="%s".*?</ElementType>' % name, schema, re.S) for schema in (civilizations, fragment)]
			if None in elements or ' '.join(elements[0].group().split()) != ' '.join(elements[1].group().split()):
				found.append('%s is not the same in CIV4CivilizationsSchema.xml and tools\\actions_schema.xml' % name)
		for schema in make_actions_schema.ANCHORS:
			messages = []
			if make_actions_schema.written(schema, fragment, messages) != make_actions_schema.read(os.path.join(REPO, 'Assets', 'XML', schema[0])):
				found.append('%s is not up to date: run python -I tools\\make_actions_schema.py' % schema[0])
			found += messages
		return found

	def problems(self, info, action):
		"""The mistakes of one <Action> (an XML element) of a trait, a unit or a promotion, as texts"""
		found = []
		when = self.event(info, (action.findtext('When') or '').strip())
		if when not in self.table(info):
			return ['%s is not an event%s' % (when or 'an empty When', nearest(when, self.table(info)))]
		event = self.table(info)[when]

		def has(*arguments):
			return any(a in event for a in arguments)

		def needed(argument):
			return has(argument, *self.OTHER_ARGS.get(argument, ()))

		condition = action.find('If')
		condition = condition if condition is not None else []
		effect = action.find('Do')
		effect = effect if effect is not None else []
		if info == 'Trait' and action.find('iAIValue') is not None:
			found.append('iAIValue does nothing in the Actions of a trait: the AI does not choose traits')
		parts = [(condition, 'If'), (effect, 'Do')]
		parts += [(e, 'If/' + e.tag) for e in condition if e.tag in ('UnitCondition', 'OpponentCondition', 'PlotCondition')]
		for part, name in parts:
			tags = [e.tag for e in part]
			for tag in sorted(set(t for t in tags if tags.count(t) > 1)):
				found.append('%s twice in %s: only the first one counts' % (tag, name))
			for e in part:
				for child in e if e.tag in self.LISTS else ():
					if child.tag != self.LISTS[e.tag]:
						found.append('%s/%s takes %s, not %s' % (name, e.tag, self.LISTS[e.tag], child.tag))
		for e in condition:
			if e.tag in self.needs and not needed(self.needs[e.tag]):
				found.append('If/%s does not fit %s' % (e.tag, when))
			if info == 'Building' and e.tag == 'PrereqBuildingClass':
				found.append('If/PrereqBuildingClass cannot be used in the Actions of a building: the Schema of the buildings uses the name for the prerequisites of the building')
		tags = [e.tag for e in condition]
		units = has(*self.OWN_UNIT) or has(*self.OTHER_UNIT)
		if 'UnitCondition' in tags and not has(*self.OWN_UNIT):
			found.append('If/UnitCondition: %s has no unit of the player' % when)
		if 'OpponentCondition' in tags and not has(*self.OTHER_UNIT):
			found.append('If/OpponentCondition: %s has no unit of another player' % when)
		if 'PlotCondition' in tags and not (units or has('ACTION_ARG_PLOT') or has(*self.CITY)):
			found.append('If/PlotCondition: %s has no tile' % when)

		do = dict((e.tag, (e.text or '').strip()) for e in effect)
		target = do.get('Target', '')
		if target not in ('', 'CAPITAL', 'ALL_CITIES', 'OPPONENT'):
			found.append('Target %s is not CAPITAL, ALL_CITIES or OPPONENT' % target)
		if target == 'OPPONENT' and not needed('ACTION_ARG_PLAYER'):
			found.append('Target OPPONENT: %s has no other player' % when)
		if 'CityCondition' in do and target != 'ALL_CITIES':
			found.append('Do/CityCondition is only for Target ALL_CITIES (If/CityCondition is the condition of the Action)')
		if do.get('SpeedScale', 'NONE') not in self.speeds + ['NONE']:
			found.append('SpeedScale %s is not one of %s' % (do['SpeedScale'], ', '.join(self.speeds)))
		if 'iExecutives' in do and not needed('ACTION_ARG_CORPORATION'):
			found.append('iExecutives: %s has no corporation' % when)
		for tag, need in (('iNumUnits', 'UnitClasses'), ('iTraitTurns', 'FreeTraits'), ('GreatPersonClassType', 'iGreatPeoplePoints')):
			if tag in do and need not in do:
				found.append('%s without %s' % (tag, need))
		for tag, prefix in (('GreatPersonClassType', 'UNITCLASS_'), ('ImprovementType', 'IMPROVEMENT_'), ('RouteType', 'ROUTE_'), ('FeatureType', 'FEATURE_'), ('LeaderType', 'LEADER_')):
			if do.get(tag, 'NONE') != 'NONE' and not do[tag].startswith(prefix):
				found.append('%s takes %s names' % (tag, prefix))
		numbers = [t for t in self.numbers if do.get(t, '0') not in ('', '0')]
		others = [t for t in ('FreeTraits', 'LeaderType', 'BuildingClasses', 'UnitClasses', 'Python', 'Message') + self.UNIT_EFFECTS + self.PLOT_EFFECTS if t in do and do.get(t) != 'NONE']
		if not numbers and not others:
			found.append('Do has no effect')
		for tag in numbers + others:
			if tag in self.unit_effects or tag in self.UNIT_EFFECTS:
				if not has('ACTION_ARG_ENEMY' if target == 'OPPONENT' else 'ACTION_ARG_UNIT'):
					found.append('%s: %s has no unit%s, or the unit dies' % (tag, when, ' of another player' if target == 'OPPONENT' else ' of the player'))
			if (tag in self.plot_effects or tag in self.PLOT_EFFECTS) and not (units or has('ACTION_ARG_PLOT')):
				found.append('%s: %s has no tile' % (tag, when))
		return found


def main():
	assets = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.join(REPO, 'Assets')
	python_folder = os.path.join(assets, 'Python')
	hooks = {}	# (info, tag) -> (module, names)
	for tag, arguments in literal(read(os.path.join(python_folder, 'EntryPoints', 'CvTraitInterface.py')), 'HOOK_ARGUMENTS').items():
		hooks['Trait', tag] = ('CvTraitInterface', ('pPlayer', 'eTrait') + arguments)
	for tag, arguments in literal(read(os.path.join(python_folder, 'EntryPoints', 'CvHookInterface.py')), 'UNIT_HOOK_ARGUMENTS').items():
		hooks['Unit', tag] = ('CvHookInterface', ('pPlayer', 'pUnit') + arguments)
		hooks['Promotion', tag] = ('CvHookInterface', ('pPlayer', 'pUnit', 'ePromotion') + arguments)
	own_names = {'Building': 'eBuilding', 'Tech': 'eTech', 'Civic': 'eCivic', 'Religion': 'eReligion', 'Corporation': 'eCorporation', 'Project': 'eProject',
		'Improvement': 'eImprovement'}
	for info, table in literal(read(os.path.join(python_folder, 'EntryPoints', 'CvHookInterface.py')), 'INFO_HOOK_ARGUMENTS').items():
		for tag, arguments in table.items():
			hooks[info, tag] = ('CvHookInterface', ('pPlayer', own_names[info]) + arguments)
	for module, info, tag, arguments in literal(read(os.path.join(python_folder, 'CvHookErrors.py')), 'INFO_HOOKS'):
		hooks[info, tag] = (module, arguments)
	names = {}
	for module, _ in hooks.values():
		if module not in names:
			names[module] = Names(python_folder, module)
	methods = class_methods()
	actions = Actions()

	errors = 0
	count = 0
	action_count = 0
	if actions.events:
		for problem in actions.table_problems(hooks):
			errors += 1
			print('check_hooks: error: %s' % problem)
	for info, file in INFO_FILES.items():
		path = os.path.join(assets, 'XML', file)
		if not os.path.exists(path):
			continue
		# The comments become spaces, so the lines stay
		text = re.sub(r'<!--.*?-->', lambda m: re.sub(r'[^\n]', ' ', m.group()), read(path), flags=re.S)
		for item in re.finditer(r'<%sInfo>(.*?)</%sInfo>' % (info, info), text, re.S):
			item_type = re.search(r'<Type>\s*(\w+)', item.group(1))
			content = item.group(1)
			for m in re.finditer(r'<Action>.*?</Action>', item.group(1), re.S):
				# Its Python is not a hook of the item
				content = content.replace(m.group(), re.sub(r'[^\n]', ' ', m.group()), 1)
				if not actions.events:
					break
				action_count += 1
				action = ElementTree.fromstring(m.group())
				when = (action.findtext('When') or '').strip()
				found = actions.problems(info, action)
				for tag in ('Do/Python', 'If/PyCondition'):
					expression = action.findtext(tag)
					if expression and expression.strip() and (info, 'Py' + actions.event(info, when)) in hooks:
						count += 1
						module, arguments = hooks[info, 'Py' + actions.event(info, when)]
						found += problems(expression, arguments, names[module], methods)
				for problem in found:
					errors += 1
					line = text.count('\n', 0, item.start(1) + m.start()) + 1
					print('Assets\\XML\\%s line %d: error: %s, Actions/%s: %s' % (file, line, item_type.group(1) if item_type else '?', when, problem))
			for m in re.finditer(r'<(Py\w+)>([^<]*)</\1>', content):
				expression = html.unescape(m.group(2))
				if (info, m.group(1)) not in hooks or not expression.strip():
					continue	# PyConditionText is a text key; Python of the Actions is checked above
				count += 1
				module, arguments = hooks[info, m.group(1)]
				for problem in problems(expression, arguments, names[module], methods):
					errors += 1
					line = text.count('\n', 0, item.start(1) + m.start()) + 1
					print('Assets\\XML\\%s line %d: error: %s, %s: %s' % (file, line, item_type.group(1) if item_type else '?', m.group(1), problem))
	for path in sorted(glob.glob(os.path.join(assets, 'XML', '*', '*.xml'))):
		if os.path.basename(os.path.dirname(path)) == 'Text' or 'Schema' in os.path.basename(path):
			continue
		for line, item_type, tag in comments_in_lists(path):
			errors += 1
			print('Assets\\XML\\%s line %d: error: %s, %s: a comment before an entry of the list, so the game does not read the last entry '
				'(put the comment before <%s>)' % (os.path.relpath(path, os.path.join(assets, 'XML')), line, item_type or '?', tag, tag))
	units = os.path.join(assets, 'XML', 'Units', 'CIV4UnitInfos.xml')
	if os.path.isfile(units):
		for line, item_type in units_that_never_attack(units):
			errors += 1
			print('Assets\\XML\\Units\\CIV4UnitInfos.xml line %d: error: %s: the unit has a strength, but with iCombatLimit 0 it never attacks (100, or '
				'bOnlyDefensive 1)' % (line, item_type))
	print('check_hooks: %d Python expressions and %d Actions of the XML: %d errors' % (count, action_count, errors))
	return 1 if errors else 0


if __name__ == '__main__':
	sys.exit(main())
