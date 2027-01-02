# Checks the names of the XML tags against the naming rules (docs/xml-rules.md, "Names of the tags").
# tools\check_refs.ps1 runs it when Python 3 and git are installed. By hand:
#   python -I tools\check_names.py [--docs] [--base <git tag or commit>]
#
# Only the tags that are new since the last release (the newest tag v* of git before HEAD) are checked: a published name stays,
# because the XML of other people uses it. Warnings, each with the Schema and the tag:
#   - the letter of the type: i for a number, b for a boolean, a capital letter for a node or a text
#   - a child that repeats the name of its parent (Commander/CommanderUnitClass: Commander/UnitClassType says the same). The entry
#     of a list (Agendas/Agenda) and its Type (Agenda/AgendaType) are right
#   - a number that is a limit without iMax or iMin (Cap, Limit, Threshold, Distance)
#   - a word that turns the meaning around (iLostGold for the gold that the player gets)
#   - an upper limit (iMax) that the DLL does not read with -1 as the value when it is left out: -1 is "no limit" everywhere
#   - an old name (OLD_NAMES) in the XML of the mod: the DLL still reads it, but the mod uses the new one
# With --docs also the new tags that docs\tags or one of the manuals does not have: for the review before a release
# (docs\source-review.md).
# Output: one line for each warning, then a line "check_names: ...". Exit code: 0 = no warnings, 1 = warnings.

import glob
import os
import re
import shutil
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# Tags of 3.0 that have a new name. The DLL reads both (readRenamedValue in CvTraitInfo.cpp), the table for the users is in the
# manual (README.md)
OLD_NAMES = {
	'bUnitsWrapX': 'bOwnerWrapX',
	'bUnitsWrapY': 'bOwnerWrapY',
	'iMaxGap': 'iMaxOpenPlots',
	'iCappedPercent': 'iFullCityPercent',
	'iSeaZoneLand': 'iMinLandPlots',
	'iKeepTurns': 'iTurnsAfterPeace',
	'iUnheldTurns': 'iTurnsWithoutUnit',
	'iGreatPeoplePoolPercent': 'iGreatPeopleToCapitalPercent',
	'bProvokeWar': 'nothing (ProvokeWar itself turns it on)',
}
# The item that has the old names on purpose
OLD_NAMES_ITEM = 'TRAIT_TEST_OLD_NAMES'

# New tags that break a rule on purpose: 'Parent/Child' or 'Tag', with the reason
ALLOWED = {
	'bNotOwnCivic': 'a condition of the bonus (not while the owner has the civic too), not a value',
}

LIMIT_WORDS = ('Cap', 'Capped', 'Limit', 'Threshold', 'Distance')
REVERSED_WORDS = ('Lost', 'Loss', 'Unheld', 'Not')


def words(szName):
	return re.findall(r'[A-Z][a-z0-9]*|[a-z]+', szName)


def readSchema(szText):
	'The elements of a Schema: {name: type}, and the pairs (parent, child)'
	szText = re.sub(r'<!--.*?-->', '', szText, flags=re.S)
	types = {}
	pairs = set()
	for match in re.finditer(r'<ElementType\s+([^>]*?)(/>|>(.*?)</ElementType>)', szText, re.S):
		attributes = dict(re.findall(r'([\w:]+)\s*=\s*"([^"]*)"', match.group(1)))
		types[attributes['name']] = attributes.get('dt:type', 'node' if match.group(3) is not None else 'text')
		for child in re.findall(r'<element\s+type\s*=\s*"([^"]+)"', match.group(3) or ''):
			pairs.add((attributes['name'], child))
	return (types, pairs)


def findGit():
	for szPath in (shutil.which('git'), r'C:\Program Files\Git\cmd\git.exe'):
		if szPath and os.path.exists(szPath):
			return szPath
	return None


def run(szGit, *args):
	result = subprocess.run([szGit, '-C', REPO] + list(args), stdin=subprocess.DEVNULL, capture_output=True, timeout=30)
	return result.stdout.decode('latin-1') if result.returncode == 0 else None


def checkName(szName, szType):
	'The rules for a new tag by itself'
	if szType == 'int' and not re.match(r'i[A-Z]', szName):
		yield 'is a number: its name begins with i'
	if szType == 'boolean' and not re.match(r'b[A-Z]', szName):
		yield 'is a boolean: its name begins with b'
	if szType in ('node', 'text') and not re.match(r'[A-Z]', szName):
		yield 'is a node or a text: its name begins with a capital letter'
	aWords = words(szName)
	if szType == 'int' and not ('Max' in aWords or 'Min' in aWords):
		for szWord in LIMIT_WORDS:
			if szWord in aWords:
				yield '"%s" is a limit: say which one with iMax or iMin' % szWord
	for szWord in REVERSED_WORDS:
		if szWord in aWords:
			yield '"%s" turns the meaning around: name what the player gets or what is allowed' % szWord


def checkPair(szParent, szChild):
	'The rule for a new tag in a node'
	szStem = re.sub(r'^[ib](?=[A-Z])', '', szChild)
	if len(szStem) >= len(szParent) and szStem.startswith(szParent) and szStem not in (szParent + 'Type', szParent + 'Class'):
		yield 'repeats the name of its node'


def checkLimits(aNames):
	'A new upper limit: GetChildXmlValByName(&m_iFoo, "iMaxFoo", -1)'
	szSource = '\n'.join([readFile(szPath) for szPath in glob.glob(os.path.join(REPO, 'CvGameCoreDLL', 'Cv*.cpp'))])
	for szName in sorted(aNames):
		if szName.startswith('iMax') and szName not in ALLOWED and re.search(r'GetChildXmlValByName\([^;]*"%s"\s*\)' % szName, szSource):
			yield '<%s> is an upper limit: read it with -1 as the value when it is left out (no limit)' % szName


def readFile(szPath):
	with open(szPath, encoding='latin-1', newline='') as file:
		return file.read()


def main():
	aArguments = sys.argv[1:]
	bDocs = '--docs' in aArguments
	szGit = findGit()
	if szGit is None:
		print('check_names: git is not installed; the names of the tags are not checked')
		return 0
	if '--base' in aArguments:
		szBase = aArguments[aArguments.index('--base') + 1]
	else:
		szBase = (run(szGit, 'describe', '--tags', '--abbrev=0', '--match', 'v[0-9]*') or '').strip()
	if not szBase:
		print('check_names: no release tag (v*); the names of the tags are not checked')
		return 0

	aWarnings = []
	aNew = set()
	for szPath in sorted(glob.glob(os.path.join(REPO, 'Assets', 'XML', '**', '*Schema.xml'), recursive=True)):
		szFile = os.path.relpath(szPath, REPO)
		(types, pairs) = readSchema(readFile(szPath))
		(oldTypes, oldPairs) = readSchema(run(szGit, 'show', '%s:%s' % (szBase, szFile.replace('\\', '/'))) or '')
		if not oldTypes:
			continue
		for szName in sorted(types):
			if szName in oldTypes or szName in OLD_NAMES:
				continue
			aNew.add(szName)
			if szName not in ALLOWED:
				aWarnings += ['%s: <%s> %s' % (szFile, szName, szText) for szText in checkName(szName, types[szName])]
		for (szParent, szChild) in sorted(pairs - oldPairs):
			if szChild not in OLD_NAMES and '%s/%s' % (szParent, szChild) not in ALLOWED:
				aWarnings += ['%s: <%s> in <%s> %s' % (szFile, szChild, szParent, szText) for szText in checkPair(szParent, szChild)]

	for szPath in sorted(glob.glob(os.path.join(REPO, 'Assets', 'XML', '**', '*.xml'), recursive=True)):
		if szPath.endswith('Schema.xml') or os.sep + 'Text' + os.sep in szPath:
			continue
		szItem = ''
		for (iLine, szLine) in enumerate(readFile(szPath).split('\n')):
			match = re.search(r'<Type>(\w+)</Type>', szLine)
			if match:
				szItem = match.group(1)
			match = re.search(r'<(\w+)>', szLine)
			if match and match.group(1) in OLD_NAMES and szItem != OLD_NAMES_ITEM:
				aWarnings.append('%s:%d: <%s> of %s is the name of 3.0, now %s' % (os.path.relpath(szPath, REPO), iLine + 1, match.group(1), szItem, OLD_NAMES[match.group(1)]))

	aWarnings += list(checkLimits(aNew))

	if bDocs:
		for szFolder in (r'docs\tags', r'docs\manual\ja', r'docs\manual\en'):
			szText = '\n'.join([readFile(szPath) for szPath in glob.glob(os.path.join(REPO, szFolder, '*.md'))])
			for szName in sorted(aNew):
				if not re.search(r'\b%s\b' % szName, szText):
					aWarnings.append('%s: <%s> is not there' % (szFolder, szName))

	for szWarning in aWarnings:
		print('warning: ' + szWarning)
	print('check_names: %d tags new since %s: %d warnings' % (len(aNew), szBase, len(aWarnings)))
	return 1 if aWarnings else 0


if __name__ == '__main__':
	sys.exit(main())
