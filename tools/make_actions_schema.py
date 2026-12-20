# Writes the elements of Actions (When, If, Do, the conditions and effects, Action, Actions) into the Schemas of the infos that have
# Actions, from one file: tools\actions_schema.xml. Edit that file, run this, and the Schemas of the units and promotions, buildings,
# techs, civics and the others have the same elements. (The Schema of the traits, CIV4CivilizationsSchema.xml, has its own copy of
# the elements it needs: --check compares them.)
#
#   python -I tools\make_actions_schema.py            write the Schemas
#   python -I tools\make_actions_schema.py --check    only check that they are up to date (check_refs.ps1 runs this)
#
# The elements go between two comments, which the tool writes the first time just before the element of the first info of the
# Schema (ANCHORS). A name that the Schema defines itself outside the comments is not written again: it must be the same as in
# tools\actions_schema.xml, else the tool says so (the definition of the Schema is the one that counts then), unless it is one of
# WIDER (the Schema accepts more than the Actions need: nothing to do) or DIFFERENT (the Actions cannot use the tag in that Schema:
# check_hooks.py says so).
# Exit code: 0 = done and up to date, 1 = a Schema is not up to date (--check) or a definition differs.

import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
XML = os.path.join(REPO, 'Assets', 'XML')
FRAGMENT = os.path.join(REPO, 'tools', 'actions_schema.xml')

BEGIN = '\t<!-- Actions: begin (written by tools\\make_actions_schema.py from tools\\actions_schema.xml: change that file, not this part) -->'
END = '\t<!-- Actions: end -->'

# The names that a Schema of BtS defines for something else. The Actions of those infos cannot use the tag
DIFFERENT = (
	(r'Buildings\CIV4BuildingsSchema.xml', 'PrereqBuildingClass'),
)
# The names that a Schema defines with more elements than the Actions need (a list of UnitClassType, and also of EnslavementUnitClass)
WIDER = (
	(r'Units\CIV4UnitSchema.xml', 'UnitClasses'),
	(r'Units\CIV4UnitSchema.xml', 'UnitCombats'),
)

# The Schemas and the element that comes after the elements of Actions the first time
ANCHORS = (
	(r'Units\CIV4UnitSchema.xml', 'PyOnCreated'),
	(r'Buildings\CIV4BuildingsSchema.xml', 'BuildingInfo'),
	(r'Technologies\CIV4TechnologiesSchema.xml', 'TechInfo'),
	(r'GameInfo\CIV4GameInfoSchema.xml', 'ReligionInfo'),
	(r'Terrain\CIV4TerrainSchema.xml', 'ImprovementInfo'),
)


def read(path):
	with open(path, 'rb') as f:
		return f.read().decode('latin-1').replace('\r\n', '\n')


def blocks(text):
	"""The elements (ElementType) of a Schema at its top level, as (name, text) in order, and where each starts"""
	found = []
	lines = text.split('\n')
	current = None
	for number, line in enumerate(lines):
		m = re.match(r'\t<ElementType name="(\w+)"', line)
		if m:
			current = (m.group(1), [line], number)
			if line.rstrip().endswith('/>'):
				found.append((current[0], '\n'.join(current[1]), current[2]))
				current = None
		elif current is not None:
			current[1].append(line)
			if line.startswith('\t</ElementType>'):
				found.append((current[0], '\n'.join(current[1]), current[2]))
				current = None
	return found


def same(a, b):
	return ' '.join(a.split()) == ' '.join(b.split())


def written(schema, fragment, messages):
	"""The Schema with the elements of the fragment between the comments"""
	text = read(os.path.join(XML, schema[0]))
	begin = text.find(BEGIN)
	if begin != -1:
		end = text.index(END, begin) + len(END) + 1
		text = text[:begin] + text[end:]
	else:
		m = re.search(r'^\t<ElementType name="%s"' % schema[1], text, re.M)
		if m is None:
			raise SystemExit('make_actions_schema: %s has no element %s' % (schema[0], schema[1]))
		begin = m.start()
	own = dict((name, body) for name, body, _ in blocks(text))
	parts = []
	for name, body, _ in blocks(fragment):
		if name not in own:
			parts.append(body)
		elif not same(own[name], body) and (schema[0], name) not in DIFFERENT and (schema[0], name) not in WIDER:
			messages.append('%s: %s is defined there and differs from tools\\actions_schema.xml' % (schema[0], name))
	return text[:begin] + BEGIN + '\n' + '\n'.join(parts) + '\n' + END + '\n' + text[begin:]


def main():
	check = '--check' in sys.argv
	fragment = read(FRAGMENT)
	problems = 0
	for schema in ANCHORS:
		messages = []
		new = written(schema, fragment, messages)
		path = os.path.join(XML, schema[0])
		if new != read(path):
			if check:
				print('make_actions_schema: error: %s is not up to date: run python -I tools\\make_actions_schema.py' % schema[0])
				problems += 1
			else:
				with open(path, 'wb') as f:
					f.write(new.replace('\n', '\r\n').encode('latin-1'))
				print('make_actions_schema: wrote %s' % schema[0])
		for message in messages:
			print('make_actions_schema: error: %s' % message)
			problems += 1
	if not problems:
		print('make_actions_schema: %d Schemas have the elements of tools\\actions_schema.xml' % len(ANCHORS))
	return 1 if problems else 0


if __name__ == '__main__':
	sys.exit(main())
