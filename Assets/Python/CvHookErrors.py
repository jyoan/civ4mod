## Sid Meier's Civilization 4
## CvHookErrors.py (added by Trait Workshop)
##
## Evaluates the Python expressions of the XML (the hooks PyOn..., PyCondition, and PyRequirement, PyResult and PyMiscast of the
## spells) and says where an expression with an error is. An error shows
##   - on the screen and in the event log, once for each place:
##       XML error in TRAIT_X, PyOnCityFounded: NameError: name 'gainGolds' is not defined
##   - in Logs\PythonErr.log (LoggingEnabled = 1 in CivilizationIV.ini), with the whole expression. The place is also the name of
##     the file in the traceback: File "TRAIT_X, PyOnCityFounded"
## For PyCondition the place is the trait that the item of ConditionalFreeTraits gives. The place of Do/Python of an Action is the
## item and the event: TRAIT_X, Actions/OnCityFounded (If/PyCondition: Actions/OnCityFounded/PyCondition).
## checkHookExpressions looks for the two most common mistakes in all the expressions when a game starts or is loaded, so they
## show without waiting for the hook to be called: an expression that is not Python, and a name that does not exist.
## tools\check_hooks.py (run by tools\check_refs.ps1) finds more before the game is started.
## The other modules get these functions from CvHookUtils.py, which imports everything here.

from CvPythonExtensions import *
import __builtin__
import sys

gc = CyGlobalContext()

# The hooks that are not of an info with events: those of the traits are in HOOK_ARGUMENTS of CvTraitInterface.py, those of the units,
# promotions, buildings, techs, civics, religions, corporations, projects and improvements in UNIT_HOOK_ARGUMENTS and INFO_HOOK_ARGUMENTS
# of CvHookInterface.py. The module that
# evaluates the expression, the info (get...Info of CyGlobalContext), the tag, and the names the expression can use. To add a hook,
# add its line here.
# tools\check_hooks.py reads this list too, so keep it a plain list of strings
INFO_HOOKS = (
	('CvHookInterface', 'Trait', 'PyCondition', ('pPlayer', 'eTrait')),
	('CvSpellInterface', 'Spell', 'PyRequirement', ('pCaster', 'eSpell')),
	('CvSpellInterface', 'Spell', 'PyResult', ('pCaster', 'eSpell')),
	('CvSpellInterface', 'Spell', 'PyMiscast', ('pCaster', 'eSpell')),
)

# At most this many errors on the screen in a game. PythonErr.log has all of them
MAX_HOOK_ERRORS_SHOWN = 10

# (the code, hasNestedCode) of each expression, compiled the first time it is used. eval of a string compiles it again each time;
# the hooks and the PyRequirement of the spells (each time the action buttons are drawn) are called very often
g_dHookCode = {}

# The places whose error was shown in this game, and the errors that wait until the screen can show them
g_dHookErrorPlaces = {}
g_lHookErrorsWaiting = []

def hasNestedCode(pCode):
	"The expression has a function of its own (a lambda or a generator), which sees only one dictionary of names, the global one"
	for kConst in pCode.co_consts:
		if isinstance(kConst, type(pCode)):
			return True
	return False

def getHookCode(szExpression, szPlace):
	"(the compiled code of a Python expression of the XML for eval, hasNestedCode of it): the same as eval of the string, which skips the spaces and tabs at the start. A traceback shows szPlace as the name of the file"
	tKey = (szPlace, szExpression)
	tCode = g_dHookCode.get(tKey)
	if tCode is None:
		pCode = compile(szExpression.lstrip(' \t'), szPlace, 'eval')
		tCode = (pCode, hasNestedCode(pCode))
		g_dHookCode[tKey] = tCode
	return tCode

def compileHookExpression(szExpression, szPlace):
	return getHookCode(szExpression, szPlace)[0]

def evalHook(szInfo, szTag, szExpression, dModule, dNames):
	"The value of the expression of the tag szTag of the item szInfo (PyOnCityFounded of TRAIT_X). It can use the functions of the module that calls this (dModule: globals()) and the names dNames. An error is reported with its place and raised again, so the game handles it as before"
	try:
		(pCode, bNested) = getHookCode(szExpression, szInfo + ', ' + szTag)
		if bNested:
			# One dictionary for both, so a function inside the expression (lambda) can use the names too
			dAll = dModule.copy()
			dAll.update(dNames)
			return eval(pCode, dAll)
		# Without one, no copy of the names of the module: some hooks run for every move of a unit
		return eval(pCode, dModule, dNames.copy())
	except:
		kType, kError = sys.exc_info()[:2]
		reportHookError(szInfo, szTag, szExpression, hookErrorText(kType, kError))
		raise

def hookTag(szTag):
	"The tag of the Python hook whose names an expression can use: szTag itself ('PyOnMove'), or that of the event of an Action ('OnMove')"
	if szTag.startswith('Py'):
		return szTag
	return 'Py' + szTag

def hookPlace(szTag, bCondition):
	"The place of an expression in the messages: 'PyOnMove' for a hook, 'Actions/OnMove' for an Action"
	if not szTag.startswith('Py'):
		szTag = 'Actions/' + szTag
	if bCondition:
		szTag = szTag + '/PyCondition'
	return szTag

def hookErrorText(kType, kError):
	"An exception in one line, as at the end of a traceback"
	szType = getattr(kType, '__name__', str(kType))
	if isinstance(kError, SyntaxError) and kError.offset:
		return '%s: %s (character %d)' % (szType, kError.msg, kError.offset)
	return '%s: %s' % (szType, kError)

def reportHookError(szInfo, szTag, szExpression, szError):
	"Writes an error of an expression to PythonErr.log and shows it on the screen, once for each place and error in a game"
	tPlace = (szInfo, szTag, szError)
	if g_dHookErrorPlaces.has_key(tPlace):
		return
	g_dHookErrorPlaces[tPlace] = True
	sys.stderr.write('XML error in %s, %s: %s\n    %s\n' % (szInfo, szTag, szError, szExpression.strip()))
	if len(g_dHookErrorPlaces) <= MAX_HOOK_ERRORS_SHOWN:
		g_lHookErrorsWaiting.append(tPlace)
	showHookErrors()

def showHookErrors():
	"Shows the waiting errors to the player of this computer (nothing while the game is not ready). Only the messages of the screen: the game itself does not change"
	if not g_lHookErrorsWaiting or not CyGame().isFinalInitialized() or CyGame().getActivePlayer() == -1:
		return
	for tPlace in g_lHookErrorsWaiting:
		# < and > are font tags in a message
		tArgs = tuple([szText.replace('<', '(').replace('>', ')') for szText in tPlace])
		szText = CyTranslator().getText('TXT_KEY_MISC_XML_HOOK_ERROR', tArgs)
		CyInterface().addMessage(CyGame().getActivePlayer(), True, gc.getDefineINT('EVENT_MESSAGE_TIME_LONG'), szText, '', InterfaceMessageTypes.MESSAGE_TYPE_INFO, None, gc.getInfoTypeForString('COLOR_RED'), -1, -1, False, False)
	del g_lHookErrorsWaiting[:]

def unknownHookNames(pCode, dNames):
	"The names that the code reads and neither dNames nor Python defines. Reads the byte code of Python 2.4"
	lszRead = []
	dStored = {}
	i = 0
	while i < len(pCode.co_code):
		iOperation = ord(pCode.co_code[i])
		i += 1
		if iOperation >= 90:	# the operations with an argument (2 bytes)
			iArgument = ord(pCode.co_code[i]) + 256 * ord(pCode.co_code[i + 1])
			i += 2
			if iOperation in (101, 116):	# LOAD_NAME, LOAD_GLOBAL
				lszRead.append(pCode.co_names[iArgument])
			elif iOperation == 90:	# STORE_NAME: the variable of a list comprehension
				dStored[pCode.co_names[iArgument]] = True
	lszUnknown = []
	for szName in lszRead:
		if not (dNames.has_key(szName) or dStored.has_key(szName) or hasattr(__builtin__, szName) or szName in lszUnknown):
			lszUnknown.append(szName)
	for kConstant in pCode.co_consts:
		if type(kConstant) is type(pCode):
			lszUnknown.extend(unknownHookNames(kConstant, dNames))
	return lszUnknown

def allHookExpressions():
	"Every expression of the XML, as tuples: the type of the item, the tag, the expression, the module that evaluates it and the names it can use"
	import CvTraitInterface
	import CvHookInterface
	import CvSpellInterface
	dModules = {'CvHookInterface': CvHookInterface, 'CvSpellInterface': CvSpellInterface}
	lExpressions = []
	# The infos with the hooks of their events and Actions: the module, the names of every hook and those of each one
	for szInfo, pModule, tAlways, dArguments in (
		('Trait', CvTraitInterface, ('pPlayer', 'eTrait'), CvTraitInterface.HOOK_ARGUMENTS),
		('Unit', CvHookInterface, ('pPlayer', 'pUnit'), CvHookInterface.UNIT_HOOK_ARGUMENTS),
		('Promotion', CvHookInterface, ('pPlayer', 'pUnit', 'ePromotion'), CvHookInterface.UNIT_HOOK_ARGUMENTS),
		('Building', CvHookInterface, ('pPlayer', 'eBuilding'), CvHookInterface.INFO_HOOK_ARGUMENTS['Building']),
		('Tech', CvHookInterface, ('pPlayer', 'eTech'), CvHookInterface.INFO_HOOK_ARGUMENTS['Tech']),
		('Civic', CvHookInterface, ('pPlayer', 'eCivic'), CvHookInterface.INFO_HOOK_ARGUMENTS['Civic']),
		('Religion', CvHookInterface, ('pPlayer', 'eReligion'), CvHookInterface.INFO_HOOK_ARGUMENTS['Religion']),
		('Corporation', CvHookInterface, ('pPlayer', 'eCorporation'), CvHookInterface.INFO_HOOK_ARGUMENTS['Corporation']),
		('Project', CvHookInterface, ('pPlayer', 'eProject'), CvHookInterface.INFO_HOOK_ARGUMENTS['Project']),
		('Improvement', CvHookInterface, ('pPlayer', 'eImprovement'), CvHookInterface.INFO_HOOK_ARGUMENTS['Improvement'])):
		for i in range(getattr(gc, 'getNum' + szInfo + 'Infos')()):
			kInfo = getattr(gc, 'get' + szInfo + 'Info')(i)
			for szTag, tNames in dArguments.items():
				szExpression = kInfo.getPythonHookByTag(szTag)
				if szExpression:
					lExpressions.append((kInfo.getType(), szTag, szExpression, pModule, tAlways + tNames))
			# Actions: Do/Python and If/PyCondition. An Action with a mistake in the XML has no event and does not run
			for j in range(kInfo.getNumActions()):
				szWhen = kInfo.getActionWhen(j)
				if szWhen:
					for szExpression, bCondition in ((kInfo.getActionPython(j), False), (kInfo.getActionPyCondition(j), True)):
						if szExpression:
							lExpressions.append((kInfo.getType(), hookPlace(szWhen, bCondition), szExpression, pModule, tAlways + dArguments[hookTag(szWhen)]))
	for szModule, szInfo, szTag, tNames in INFO_HOOKS:
		for i in range(getattr(gc, 'getNum' + szInfo + 'Infos')()):
			kInfo = getattr(gc, 'get' + szInfo + 'Info')(i)
			if szTag == 'PyCondition':
				# The place is the trait given, as in isConditionTrue of CvHookInterface.py
				lItems = [(gc.getTraitInfo(kInfo.getConditionalFreeTraitType(j)).getType(), kInfo.getConditionalFreeTraitPyCondition(j)) for j in range(kInfo.getNumConditionalFreeTraits())]
			else:
				lItems = [(kInfo.getType(), getattr(kInfo, 'get' + szTag)())]
			for szType, szExpression in lItems:
				if szExpression:
					lExpressions.append((szType, szTag, szExpression, dModules[szModule], tNames))
	return lExpressions

def checkHookExpressions():
	"Looks for mistakes in every expression of the XML, without running it. Called when a game starts or is loaded (CvEventManager.py)"
	g_dHookErrorPlaces.clear()
	for szInfo, szTag, szExpression, pModule, tNames in allHookExpressions():
		try:
			pCode = compileHookExpression(szExpression, szInfo + ', ' + szTag)
		except SyntaxError:
			kType, kError = sys.exc_info()[:2]
			reportHookError(szInfo, szTag, szExpression, hookErrorText(kType, kError))
			continue
		dNames = vars(pModule).copy()
		for szName in tNames:
			dNames[szName] = None
		for szName in unknownHookNames(pCode, dNames):
			reportHookError(szInfo, szTag, szExpression, "NameError: name '%s' is not defined" % szName)
	showHookErrors()
