## Sid Meier's Civilization 4
## Added by Trait Workshop: wraps a help text of the Civilopedia before it is shown.
## The game wraps a long line to the left edge of the box, so the wrapped part of a bulleted line does not start under
## the text after the bullet. wrapText breaks such lines itself and indents the wrapped part with spaces.
from CvPythonExtensions import *

# The game wraps a line a little before the width given to addMultilineText (scroll bar and margins). Lines are broken
# this many pixels before that width, so that the game does not wrap them again
WRAP_MARGIN = 24

# Characters that do not start a line, and characters that do not end one (Japanese line breaking)
NO_BREAK_BEFORE = u"\u3001\u3002\uff0c\uff0e\u30fb\uff1a\uff1b\uff1f\uff01\u309b\u309c\u30fc\u3005\uff09\u300d\u300f\u3011\u3009\u300b\uff3d\uff5d" + \
	u"\u3041\u3043\u3045\u3047\u3049\u3063\u3083\u3085\u3087\u308e\u30a1\u30a3\u30a5\u30a7\u30a9\u30c3\u30e3\u30e5\u30e7\u30ee\u30f5\u30f6" + \
	u")]},.:;!?%"
NO_BREAK_AFTER = u"\uff08\u300c\u300e\u3010\u3008\u300a\uff3b\uff5b([{"

def getWidth(szText):
	# Width in pixels; the bars keep leading and trailing spaces counted
	return CyInterface().determineWidth(u"|" + szText + u"|") - CyInterface().determineWidth(u"||")

def isWide(c):
	# A character that a line may break before or after (kana, kanji, full width forms)
	i = ord(c)
	return (0x3000 <= i <= 0x30ff) or (0x3400 <= i <= 0x9fff) or (0xf900 <= i <= 0xfaff) or (0xff00 <= i <= 0xffef)

def splitUnits(szText):
	# Returns a list of (kind, raw, visible): kind is "tag" (a color or font tag, nothing visible), "space" or "text".
	# A link is one unit, so that it is never broken (its text names the page it opens). A run of narrow characters
	# (a word, a number with its icon) is one unit; each wide character is one unit, with the characters that must
	# stay with it
	lUnits = []
	i = 0
	n = len(szText)
	while i < n:
		c = szText[i]
		if c == u"<":
			j = szText.find(u">", i)
			if j < 0:
				j = n - 1
			szTag = szText[i:j + 1]
			if szTag.startswith(u"<link"):
				k = szText.find(u"</link>", j)
				if k < 0:
					k = n
				else:
					k += len(u"</link>")
				szRaw = szText[i:k]
				lUnits.append(("text", szRaw, stripTags(szRaw)))
				i = k
			else:
				lUnits.append(("tag", szTag, u""))
				i = j + 1
			continue
		if c == u" ":
			lUnits.append(("space", c, c))
			i += 1
			continue
		if isWide(c):
			j = i + 1
		else:
			j = i
			while j < n and szText[j] != u" " and szText[j] != u"<" and not isWide(szText[j]):
				j += 1
		szRaw = szText[i:j]
		if len(lUnits) > 0 and lUnits[-1][0] == "text" and (szRaw[0] in NO_BREAK_BEFORE or lUnits[-1][2][-1:] in NO_BREAK_AFTER):
			szPrevRaw = lUnits[-1][1]
			szPrevVisible = lUnits[-1][2]
			lUnits[-1] = ("text", szPrevRaw + szRaw, szPrevVisible + szRaw)
		else:
			lUnits.append(("text", szRaw, szRaw))
		i = j
	return lUnits

def stripTags(szText):
	szResult = u""
	bInTag = False
	for c in szText:
		if c == u"<":
			bInTag = True
		elif c == u">":
			bInTag = False
		elif not bInTag:
			szResult += c
	return szResult

def wrapLine(szLine, iWidth, szBullet):
	if getWidth(stripTags(szLine)) <= iWidth:
		return szLine

	# The wrapped part starts under the text after the leading spaces and the bullet
	n = 0
	while n < len(szLine) and szLine[n] == u" ":
		n += 1
	if szLine[n:n + 1] == szBullet:
		n += 1
		while n < len(szLine) and szLine[n] == u" ":
			n += 1
	szPrefix = szLine[:n]
	iSpace = max(1, getWidth(u" "))
	szIndent = u" " * int((getWidth(szPrefix) + iSpace / 2) / iSpace)

	lResult = [szPrefix]
	szVisible = szPrefix
	lOpenTags = []
	bLineHasText = False
	for (szKind, szRaw, szUnitVisible) in splitUnits(szLine[n:]):
		if szKind == "tag":
			if szRaw.startswith(u"</"):
				if len(lOpenTags) > 0:
					lOpenTags.pop()
			elif not szRaw.endswith(u"/>"):
				lOpenTags.append(szRaw)
			lResult.append(szRaw)
			continue
		if szKind == "space":
			if bLineHasText:
				lResult.append(szRaw)
				szVisible += szRaw
			continue
		if bLineHasText and getWidth(szVisible.rstrip() + szUnitVisible) > iWidth:
			while len(lResult) > 0 and lResult[-1] == u" ":
				lResult.pop()
			szClose = u""
			for szTag in lOpenTags:
				szClose = u"</" + szTag[1:].split(u"=")[0].rstrip(u">") + u">" + szClose
			lResult.append(szClose + u"\n" + szIndent + u"".join(lOpenTags))
			szVisible = szIndent
		lResult.append(szRaw)
		szVisible += szUnitVisible
		bLineHasText = True
	return u"".join(lResult)

def wrapText(szText, iBoxWidth):
	# szText: a text for addMultilineText; iBoxWidth: the width given to addMultilineText
	iWidth = iBoxWidth - WRAP_MARGIN
	szBullet = u"%c" % CyGame().getSymbolID(FontSymbols.BULLET_CHAR)
	lLines = szText.split(u"\n")
	for i in range(len(lLines)):
		lLines[i] = wrapLine(lLines[i], iWidth, szBullet)
	return u"\n".join(lLines)
