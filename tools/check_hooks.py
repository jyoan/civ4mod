# Checks the Python expressions of the XML (PyOn..., PyCondition, PyRequirement, PyResult, PyMiscast) without starting the game.
# tools\check_refs.ps1 runs it when Python 3 is installed. By hand:
#   python -I tools\check_hooks.py [<Assets folder>]
#
# Errors, each with the item, the tag and the line:
#   - an expression that is not Python, or that uses something Python 2.4 (the Python of the game) does not have
#   - a name that does not exist, with the nearest name ("did you mean gainGold?")
#   - a function of CvHookUtils.py etc. with the wrong number of arguments
#   - a method that CyPlayer, CyCity, CyUnit or CyPlot does not have (only when the C++ sources are in the repository)
# The names in quotes ('TECH_X') are checked by check_refs.ps1. The game looks for the first two kinds itself when a game starts
# (CvHookErrors.py). The names an expression can use are read from HOOK_ARGUMENTS of CvTraitInterface.py and INFO_HOOKS of
# CvHookErrors.py, so a new hook needs no change here.
# Output: one line for each error as check_refs.ps1 writes them, then a line "check_hooks: ..."
# Exit code: 0 = no errors, 1 = errors.

import ast
import difflib
import glob
import html
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# The infos of the XML: the element of an item, and the file
INFO_FILES = {
	'Trait': r'Civilizations\CIV4TraitInfos.xml',
	'Building': r'Buildings\CIV4BuildingInfos.xml',
	'Promotion': r'Units\CIV4PromotionInfos.xml',
	'Tech': r'Technologies\CIV4TechInfos.xml',
	'Civic': r'GameInfo\CIV4CivicInfos.xml',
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


def main():
	assets = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.join(REPO, 'Assets')
	python_folder = os.path.join(assets, 'Python')
	hooks = {}	# (info, tag) -> (module, names)
	for tag, arguments in literal(read(os.path.join(python_folder, 'EntryPoints', 'CvTraitInterface.py')), 'HOOK_ARGUMENTS').items():
		hooks['Trait', tag] = ('CvTraitInterface', ('pPlayer', 'eTrait') + arguments)
	for module, info, tag, arguments in literal(read(os.path.join(python_folder, 'CvHookErrors.py')), 'INFO_HOOKS'):
		hooks[info, tag] = (module, arguments)
	names = {}
	for module, _ in hooks.values():
		if module not in names:
			names[module] = Names(python_folder, module)
	methods = class_methods()

	errors = 0
	count = 0
	for info, file in INFO_FILES.items():
		path = os.path.join(assets, 'XML', file)
		if not os.path.exists(path):
			continue
		# The comments become spaces, so the lines stay
		text = re.sub(r'<!--.*?-->', lambda m: re.sub(r'[^\n]', ' ', m.group()), read(path), flags=re.S)
		for item in re.finditer(r'<%sInfo>(.*?)</%sInfo>' % (info, info), text, re.S):
			item_type = re.search(r'<Type>\s*(\w+)', item.group(1))
			for m in re.finditer(r'<(Py\w+)>([^<]*)</\1>', item.group(1)):
				expression = html.unescape(m.group(2))
				if (info, m.group(1)) not in hooks or not expression.strip():
					continue	# PyConditionText is a text key
				count += 1
				module, arguments = hooks[info, m.group(1)]
				for problem in problems(expression, arguments, names[module], methods):
					errors += 1
					line = text.count('\n', 0, item.start(1) + m.start()) + 1
					print('Assets\\XML\\%s line %d: error: %s, %s: %s' % (file, line, item_type.group(1) if item_type else '?', m.group(1), problem))
	print('check_hooks: %d Python expressions of the XML: %d errors' % (count, errors))
	return 1 if errors else 0


if __name__ == '__main__':
	sys.exit(main())
