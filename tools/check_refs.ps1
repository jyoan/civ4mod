# Checks the names the mod refers to in its XML and Python, and the format of its source files.
# build.bat runs it after each build (the errors do not stop the deploy). By hand:
#   powershell -ExecutionPolicy Bypass -File tools\check_refs.ps1
# With -Assets "<folder>" it checks that Assets folder (a package made by tools\package.py) instead of the repository:
# only the XML, Python and the format of those files are checked.
#
# The game reads each XML file from the first of Mod, BtS, Warlords and Civ4 that has it (ModularLoading = 0), so the
# names defined are collected from those files: <Type> (and the other defining elements below), the names listed in
# GlobalTypes.xml, and the <Tag> of the text XML. Then, in the files of the mod:
#   error    a name with a known prefix (TRAIT_, UNIT_, ...) that is not defined, e.g. TRAIT_INDUSTRIUS
#   error    a TXT_KEY_ that no text XML has (the game would show the key itself)
#   error    a <Type> twice in a file
#   error    a <DefineName> in the RuleChanges of a trait that the traits cannot change, and a constant of TRAIT_RULE_LIST
#            (CvEnums.h) without its text or that no GlobalDefines file has
#   warning  a name of another kind than the element takes (e.g. a UNIT_ name in <TraitType>). The kinds an element
#            takes are learned from the base game files; an element they do not use takes the kind its name gives
#            (<SpecialBuildingType> takes SPECIALBUILDING_ names)
#   warning  a text key defined twice in the text XML of the mod
#   error    a text that uses an argument twice (%s1 ... %s1): the game replaces only one of them
#   error    the same for the names in quotes in the Python of the mod and in the Python expressions of the XML (Py...)
#   error    a Python expression of the XML that is not Python 2.4, or with a name, a method or a number of arguments that does
#            not exist (tools\check_hooks.py; skipped when Python 3 is not installed)
#   warning  ConditionalFreeTraits of the traits in a loop (TRAIT_A gives TRAIT_B, TRAIT_B gives TRAIT_A, or a trait
#            gives itself): once gained, the traits of the loop keep each other when the conditions no longer hold
#   warning  a playable leader (bPlayable civilization, bLeaderAvailability 1, not a test one) with no response in
#            AI_DIPLOCOMMENT_FIRST_CONTACT: that type has no general response, so the AI says nothing at the first contact
#   error    a ModNetMessage number (MOD_NET_MESSAGE_ constants of the DLL and of the Python) used by two constants, or a
#            sendModNetMessage of the Python without such a constant
#   error    a character that is not ASCII, or a line that does not end with CRLF, in the XML, Python, C++ sources,
#            Makefile, build.bat, Trait_Workshop.ini and tools
#   warning  a tag new since the last release that breaks the naming rules, or a tag of 3.0 under its old name
#            (tools\check_names.py; skipped when Python 3 or git is not installed)
# A file the mod copied from the base game keeps the mistakes of the original: a reference the base game file also
# has is only counted, not shown.
# Exit code: 0 = no errors, 1 = errors.

param([string]$Bts = '', [string]$Assets = '')

$repo = Split-Path -Parent $PSScriptRoot
if ($Bts -eq '') {
	# The path of the game is defined once, in build.bat
	$found = Select-String -Path (Join-Path $repo 'build.bat') -Pattern '^set "BTS=(.*)"' | Select-Object -First 1
	if ($found -ne $null) {
		$Bts = $found.Matches[0].Groups[1].Value
	}
}
$civ4 = Split-Path -Parent $Bts
$modAssets = Join-Path $repo 'Assets'
if ($Assets -ne '') {
	$modAssets = (Resolve-Path $Assets).Path
}
$roots = @($modAssets, (Join-Path $Bts 'Assets'), (Join-Path $civ4 'Warlords(J)\Assets'), (Join-Path $civ4 'Assets'))
if (-not (Test-Path (Join-Path $roots[1] 'XML'))) {
	Write-Output "check_refs: the game is not found at $Bts; skipped"
	exit 0
}

$latin1 = [Text.Encoding]::GetEncoding(28591)
$nameElement = New-Object Text.RegularExpressions.Regex('<(\w+)>\s*(([A-Z][A-Z0-9]*)(?:_[A-Z0-9]+)+)\s*</\1>', 'Compiled')
$pyElement = New-Object Text.RegularExpressions.Regex('<(Py\w+)>([^<]*)</\1>', 'Compiled')
$quotedName = New-Object Text.RegularExpressions.Regex('([''"])(([A-Z][A-Z0-9]*)(?:_[A-Z0-9]+)+)\1', 'Compiled')
$languageElement = New-Object Text.RegularExpressions.Regex('<(English|French|German|Italian|Spanish|Japanese)>([^<]*)</\1>', 'Compiled')
$textArgument = New-Object Text.RegularExpressions.Regex('%([A-Za-z])(\d+)', 'Compiled')
$definingElements = @{ 'Type' = 1; 'ScriptID' = 1; 'SoundID' = 1; 'DefineName' = 1; 'InfoType' = 1; 'Name' = 1 }

$defined = New-Object 'System.Collections.Generic.HashSet[string]'
$textTags = New-Object 'System.Collections.Generic.HashSet[string]'
$learned = New-Object 'System.Collections.Generic.HashSet[string]'
$errors = 0
$warnings = 0
$inherited = 0

function Read-Text([string]$path) {
	return $latin1.GetString([IO.File]::ReadAllBytes($path))
}

function Write-Problem([string]$level, [string]$file, [int]$line, [string]$message) {
	if ($level -eq 'error') {
		$script:errors++
	}
	else {
		$script:warnings++
	}
	Write-Output ("{0} line {1}: {2}: {3}" -f $file, $line, $level, $message)
}

# bDefine: the names the file defines count. bLearn: the kinds of names its elements take are learned (base game files)
function Add-Names([string]$text, [bool]$bGlobalTypes, [bool]$bDefine, [bool]$bLearn) {
	foreach ($m in $nameElement.Matches($text)) {
		$element = $m.Groups[1].Value
		$value = $m.Groups[2].Value
		if ($element -eq 'Tag') {
			if ($bDefine) {
				[void]$textTags.Add($value)
			}
		}
		elseif ($bGlobalTypes -or $definingElements.ContainsKey($element)) {
			if ($bDefine) {
				[void]$defined.Add($value)
			}
		}
		elseif ($bLearn) {
			# No function call here: this runs for each of about 100,000 names
			[void]$learned.Add($element + '|' + $m.Groups[3].Value)
		}
	}
}

# The line of a position in a text
function Get-Line([string]$text, [int]$index) {
	return $text.Substring(0, $index).Split("`n").Count
}

# The message for a name that does not exist, or $null. Called only for the names the quick test in the loops rejects
function Get-NameProblem([string]$value, [string]$where) {
	if ($value.StartsWith('TXT_KEY_')) {
		return "$value is not a text key of any text XML ($where)"
	}
	return "$value is not defined ($where)"
}

# The prefixes of the names an element takes, or $null when unknown
$expectedCache = @{}
function Get-ExpectedPrefixes([string]$element) {
	if ($elementPrefixes.ContainsKey($element)) {
		return $elementPrefixes[$element]
	}
	if (-not $expectedCache.ContainsKey($element)) {
		$expectedCache[$element] = $null
		if ($element -cmatch '^([A-Z][A-Za-z]*?)Type$') {
			$prefix = $matches[1].ToUpper()
			if ($prefixes.Contains($prefix)) {
				$list = New-Object 'System.Collections.Generic.List[string]'
				$list.Add($prefix)
				$expectedCache[$element] = $list
			}
		}
	}
	return $expectedCache[$element]
}

# The XML files the game reads, from the first root that has each; Base is the base game file a file of the mod replaces
$xmlFiles = @{}
for ($r = 0; $r -lt $roots.Count; $r++) {
	$dir = Join-Path $roots[$r] 'XML'
	if (-not (Test-Path $dir)) {
		continue
	}
	foreach ($f in Get-ChildItem $dir -Recurse -Filter *.xml) {
		$rel = $f.FullName.Substring($dir.Length + 1).ToLower()
		if ($rel.Contains('schema')) {
			continue
		}
		if (-not $xmlFiles.ContainsKey($rel)) {
			$xmlFiles[$rel] = @{ Path = $f.FullName; Root = $r; Base = $null }
		}
		elseif ($xmlFiles[$rel].Root -eq 0 -and $xmlFiles[$rel].Base -eq $null) {
			$xmlFiles[$rel].Base = $f.FullName
		}
	}
}

foreach ($rel in $xmlFiles.Keys) {
	$info = $xmlFiles[$rel]
	Add-Names (Read-Text $info.Path) ($rel -eq 'globaltypes.xml') $true ($info.Root -gt 0)
	if ($info.Base -ne $null) {
		Add-Names (Read-Text $info.Base) $false $false $true
	}
}

# Names of a C++ enum that the DLL of the mod reads by name and that no XML file defines (PlotChanges of the improvements,
# Agendas of the leaders)
foreach ($name in @('PLOT_LAND', 'PLOT_HILLS', 'PLOT_PEAK', 'AGENDA_LIBERATED_CITIES', 'AGENDA_OCCUPIED_CITIES')) {
	[void]$defined.Add($name)
}

$prefixes = New-Object 'System.Collections.Generic.HashSet[string]'
foreach ($name in $defined) {
	[void]$prefixes.Add($name.Substring(0, $name.IndexOf('_')))
}

# element -> the prefixes of the names it takes in the base game
$elementPrefixes = @{}
foreach ($pair in $learned) {
	$parts = $pair.Split('|')
	if (-not $elementPrefixes.ContainsKey($parts[0])) {
		$elementPrefixes[$parts[0]] = New-Object 'System.Collections.Generic.List[string]'
	}
	$elementPrefixes[$parts[0]].Add($parts[1])
}

# The constants that RuleChanges of the traits can change: TRAIT_RULE_LIST in CvEnums.h
$traitRules = New-Object 'System.Collections.Generic.HashSet[string]'
$enumFile = Join-Path $repo 'CvGameCoreDLL\CvEnums.h'
if (Test-Path $enumFile) {
	$ruleList = [regex]::Match((Read-Text $enumFile), '#define TRAIT_RULE_LIST\(X\)(.*?)\r\n\r\n', 'Singleline')
	foreach ($m in [regex]::Matches($ruleList.Groups[1].Value, 'X\((\w+),')) {
		$value = $m.Groups[1].Value
		[void]$traitRules.Add($value)
		if (-not $textTags.Contains("TXT_KEY_RULE_$value")) {
			Write-Problem 'error' 'CvGameCoreDLL\CvEnums.h' 0 "TRAIT_RULE_LIST: TXT_KEY_RULE_$value is not in the text XML"
		}
		if (-not $defined.Contains($value)) {
			Write-Problem 'error' 'CvGameCoreDLL\CvEnums.h' 0 "TRAIT_RULE_LIST: $value is not in a GlobalDefines file"
		}
	}
	if ($traitRules.Count -eq 0) {
		Write-Problem 'error' 'CvGameCoreDLL\CvEnums.h' 0 'TRAIT_RULE_LIST was not found'
	}
}

# The XML of the mod. The loops run for each name of the mod: no function call on the way of a name that is fine
$modXml = Join-Path $roots[0] 'XML'
$modTags = @{}
$numXml = 0
foreach ($rel in ($xmlFiles.Keys | Sort-Object)) {
	$info = $xmlFiles[$rel]
	if ($info.Root -ne 0) {
		continue
	}
	$numXml++
	$display = 'Assets\XML\' + $info.Path.Substring($modXml.Length + 1)
	$baseText = ''
	if ($info.Base -ne $null) {
		$baseText = Read-Text $info.Base
	}
	$text = Read-Text $info.Path
	$types = @{}
	foreach ($m in $nameElement.Matches($text)) {
		$element = $m.Groups[1].Value
		$value = $m.Groups[2].Value
		$prefix = $m.Groups[3].Value
		if ($element -eq 'Tag') {
			if ($modTags.ContainsKey($value)) {
				$first = $modTags[$value]
				Write-Problem 'warning' $display (Get-Line $text $m.Index) "$value is also defined at $($first[0]) line $(Get-Line $first[1] $first[2])"
			}
			else {
				$modTags[$value] = @($display, $text, $m.Index)
			}
			continue
		}
		if ($rel -eq 'globaltypes.xml') {
			continue
		}
		if ($element -eq 'DefineName' -and $rel -eq 'civilizations\civ4traitinfos.xml') {
			if ($traitRules.Count -gt 0 -and -not $traitRules.Contains($value)) {
				Write-Problem 'error' $display (Get-Line $text $m.Index) "RuleChanges: the traits cannot change $value (TRAIT_RULE_LIST in CvEnums.h)"
			}
			continue
		}
		if ($definingElements.ContainsKey($element)) {
			if ($element -eq 'Type') {
				if (-not $types.ContainsKey($value)) {
					$types[$value] = $m.Index
				}
				elseif ([regex]::Matches($baseText, [regex]::Escape($m.Value)).Count -ge 2) {
					$inherited++
				}
				else {
					Write-Problem 'error' $display (Get-Line $text $m.Index) "$value is also the <Type> at line $(Get-Line $text $types[$value])"
				}
			}
			continue
		}
		if ($prefix -eq 'TXT') {
			if ($value.StartsWith('TXT_KEY_') -and -not $textTags.Contains($value)) {
				if ($baseText.Contains($m.Value)) {
					$inherited++
				}
				else {
					Write-Problem 'error' $display (Get-Line $text $m.Index) (Get-NameProblem $value "<$element>")
				}
			}
			continue
		}
		if ($prefixes.Contains($prefix) -and -not $defined.Contains($value) -and -not $textTags.Contains($value)) {
			if ($baseText.Contains($m.Value)) {
				$inherited++
			}
			else {
				Write-Problem 'error' $display (Get-Line $text $m.Index) (Get-NameProblem $value "<$element>")
			}
			continue
		}
		$expected = $elementPrefixes[$element]
		if ($expected -eq $null) {
			$expected = Get-ExpectedPrefixes $element
		}
		if ($expected -ne $null -and -not $expected.Contains($prefix) -and -not $baseText.Contains($m.Value)) {
			Write-Problem 'warning' $display (Get-Line $text $m.Index) ("$value is a $($prefix)_ name, but <$element> takes " + (($expected | Sort-Object | ForEach-Object { $_ + '_' }) -join ' ') + ' names')
		}
	}
	# The text XML: an argument used twice in a text (%s1 ... %s1). The game replaces only one of them and shows the other
	# as it is: pass the value again as another argument (%s3)
	if ($rel.StartsWith('text\')) {
		foreach ($m in $languageElement.Matches($text)) {
			$seen = @{}
			foreach ($a in $textArgument.Matches($m.Groups[2].Value.Replace('%%', ''))) {
				$key = $a.Groups[1].Value.ToLower() + $a.Groups[2].Value
				if ($seen.ContainsKey($key)) {
					Write-Problem 'error' $display (Get-Line $text $m.Index) "<$($m.Groups[1].Value)> uses %$key twice: the game replaces only one of them (give the value again as another argument)"
					break
				}
				$seen[$key] = 1
			}
		}
	}

	# The names in quotes in the Python expressions (PyOnGameStart, PyResult, ...)
	foreach ($m in $pyElement.Matches($text)) {
		foreach ($q in $quotedName.Matches($m.Groups[2].Value)) {
			$value = $q.Groups[2].Value
			if ($value.StartsWith('TXT_KEY_')) {
				$bOk = $textTags.Contains($value)
			}
			else {
				$bOk = (-not $prefixes.Contains($q.Groups[3].Value)) -or $defined.Contains($value)
			}
			if (-not $bOk) {
				if ($baseText.Contains($q.Value)) {
					$inherited++
				}
				else {
					Write-Problem 'error' $display (Get-Line $text $m.Index) (Get-NameProblem $value "<$($m.Groups[1].Value)>")
				}
			}
		}
	}
}

# ConditionalFreeTraits in a loop (a trait that gives itself, or A gives B and B gives A, also through other traits).
# CvPlayer::updateConditionalTraits counts the traits given by the traits the player has, so once gained, the traits of
# a loop keep giving each other even when the condition that started them no longer holds
$traitFile = $xmlFiles['civilizations\civ4traitinfos.xml']
if ($traitFile -ne $null -and $traitFile.Root -eq 0) {
	$display = 'Assets\XML\' + $traitFile.Path.Substring($modXml.Length + 1)
	$text = Read-Text $traitFile.Path
	$gives = @{}
	$givesAt = @{}
	$order = @()
	foreach ($m in [regex]::Matches($text, '<TraitInfo>(.*?)</TraitInfo>', 'Singleline')) {
		$t = [regex]::Match($m.Groups[1].Value, '<Type>\s*(\w+)\s*</Type>')
		if (-not $t.Success) {
			continue
		}
		$type = $t.Groups[1].Value
		$order += $type
		$gives[$type] = @()
		$c = [regex]::Match($m.Groups[1].Value, '<ConditionalFreeTraits>(.*?)</ConditionalFreeTraits>', 'Singleline')
		if ($c.Success) {
			foreach ($g in [regex]::Matches($c.Groups[1].Value, '<TraitType>\s*(\w+)\s*</TraitType>')) {
				$gives[$type] += $g.Groups[1].Value
				$givesAt[$type + '>' + $g.Groups[1].Value] = $m.Groups[1].Index + $c.Groups[1].Index + $g.Index
			}
		}
	}
	$loops = @{}
	foreach ($start in $order) {
		# The shortest way back to the trait (breadth first), as the list of the traits on it
		$parent = @{}
		$queue = New-Object 'System.Collections.Generic.Queue[string]'
		$queue.Enqueue($start)
		$found = $null
		while ($queue.Count -gt 0 -and $found -eq $null) {
			$n = $queue.Dequeue()
			foreach ($x in $gives[$n]) {
				if ($x -eq $start) {
					$found = $n
					break
				}
				if ($gives.ContainsKey($x) -and -not $parent.ContainsKey($x)) {
					$parent[$x] = $n
					$queue.Enqueue($x)
				}
			}
		}
		if ($found -eq $null) {
			continue
		}
		$path = @($found)
		while ($path[0] -ne $start) {
			$path = @($parent[$path[0]]) + $path
		}
		$key = ($path | Sort-Object) -join ' '
		if ($loops.ContainsKey($key)) {
			continue
		}
		$loops[$key] = 1
		$next = $start
		if ($path.Count -gt 1) {
			$next = $path[1]
		}
		Write-Problem 'warning' $display (Get-Line $text $givesAt[$start + '>' + $next]) ((($path + $start) -join ' -> ') + ': ConditionalFreeTraits in a loop. Once gained, these traits keep giving each other even when the conditions no longer hold')
	}
}

# A playable leader with no AI_DIPLOCOMMENT_FIRST_CONTACT response. That type has no response for the other leaders (the
# others of the leader-specific types have a general one), so the AI says nothing when it meets the leader. The responses
# are read from the diplomacy file the game reads (the base game one when the mod has none). Test leaders are left out
$civFile = $xmlFiles['civilizations\civ4civilizationinfos.xml']
$diploFile = $xmlFiles['gameinfo\civ4diplomacyinfos.xml']
if ($civFile -ne $null -and $civFile.Root -eq 0 -and $diploFile -ne $null) {
	$diplo = [regex]::Match((Read-Text $diploFile.Path), '<Type>\s*AI_DIPLOCOMMENT_FIRST_CONTACT\s*</Type>(.*?)</DiplomacyInfo>', 'Singleline')
	if ($diplo.Success) {
		$greeted = @{}
		$general = $false
		foreach ($r in [regex]::Matches($diplo.Groups[1].Value, '<Response>(.*?)</Response>', 'Singleline')) {
			$named = [regex]::Matches($r.Groups[1].Value, '<(?:Leader|Civilization)Type>\s*(\w+)\s*</(?:Leader|Civilization)Type>')
			foreach ($n in $named) {
				$greeted[$n.Groups[1].Value] = 1
			}
			if ($named.Count -eq 0) {
				$general = $true
			}
		}
		if (-not $general) {
			$display = 'Assets\XML\' + $civFile.Path.Substring($modXml.Length + 1)
			$text = Read-Text $civFile.Path
			foreach ($m in [regex]::Matches($text, '<CivilizationInfo>(.*?)</CivilizationInfo>', 'Singleline')) {
				$body = $m.Groups[1].Value
				$t = [regex]::Match($body, '<Type>\s*(\w+)\s*</Type>')
				if (-not $t.Success -or $greeted.ContainsKey($t.Groups[1].Value) -or $body -notmatch '<bPlayable>\s*1\s*</bPlayable>') {
					continue
				}
				$list = [regex]::Match($body, '<Leaders>(.*?)</Leaders>', 'Singleline')
				foreach ($l in [regex]::Matches($list.Groups[1].Value, '<Leader>(.*?)</Leader>', 'Singleline')) {
					$name = [regex]::Match($l.Groups[1].Value, '<LeaderName>\s*(\w+)\s*</LeaderName>')
					if (-not $name.Success -or $l.Groups[1].Value -notmatch '<bLeaderAvailability>\s*1\s*</bLeaderAvailability>') {
						continue
					}
					$leader = $name.Groups[1].Value
					if ($greeted.ContainsKey($leader) -or $leader -match '(?<![A-Za-z0-9])TEST(?![A-Za-z0-9])') {
						continue
					}
					$at = $m.Groups[1].Index + $list.Groups[1].Index + $l.Groups[1].Index + $name.Index
					Write-Problem 'warning' $display (Get-Line $text $at) "$leader is playable but has no response in AI_DIPLOCOMMENT_FIRST_CONTACT (CIV4DiplomacyInfos.xml): the AI says nothing when it first meets the leader"
				}
			}
		}
	}
}

# The Python of the mod
$modPython = Join-Path $roots[0] 'Python'
$numPython = 0
if (Test-Path $modPython) {
	foreach ($f in Get-ChildItem $modPython -Recurse -Filter *.py | Sort-Object FullName) {
		$numPython++
		$rel = $f.FullName.Substring($modPython.Length + 1)
		$display = 'Assets\Python\' + $rel
		$baseText = ''
		for ($r = 1; $r -lt $roots.Count; $r++) {
			$path = Join-Path $roots[$r] ('Python\' + $rel)
			if (Test-Path $path) {
				$baseText = Read-Text $path
				break
			}
		}
		$text = Read-Text $f.FullName
		foreach ($q in $quotedName.Matches($text)) {
			$value = $q.Groups[2].Value
			if ($value.StartsWith('TXT_KEY_')) {
				$bOk = $textTags.Contains($value)
			}
			else {
				$bOk = (-not $prefixes.Contains($q.Groups[3].Value)) -or $defined.Contains($value)
			}
			if ($bOk) {
				continue
			}
			# Not in the comment lines (the examples in them)
			$lineStart = $text.LastIndexOf("`n", [Math]::Max(0, $q.Index - 1)) + 1
			if ($text.Substring($lineStart, $q.Index - $lineStart).TrimStart().StartsWith('#')) {
				continue
			}
			if ($baseText.Contains($q.Value)) {
				$inherited++
			}
			else {
				Write-Problem 'error' $display (Get-Line $text $q.Index) (Get-NameProblem $value 'Python')
			}
		}
	}
}

# The Python expressions of the XML: tools\check_hooks.py. Python 3 is found by its registry entry, because build.bat sets a
# PATH without it, or else in the PATH (python.exe of the Windows Store is an empty program that fails). Without it only a
# line says so
$hookCheck = Join-Path $PSScriptRoot 'check_hooks.py'
$python = $null
$candidates = @()
foreach ($key in 'HKCU:\Software\Python\PythonCore\3*\InstallPath', 'HKLM:\Software\Python\PythonCore\3*\InstallPath') {
	$candidates += @(Get-ItemProperty $key -ErrorAction SilentlyContinue | ForEach-Object { $_.ExecutablePath })
}
$candidates += @(Get-Command python -ErrorAction SilentlyContinue | ForEach-Object { $_.Source })
foreach ($candidate in $candidates) {
	if ($candidate -and (Test-Path $candidate)) {
		& $candidate -I -c 'import sys; sys.exit(sys.version_info[0] != 3)' *> $null
		if ($LASTEXITCODE -eq 0) {
			$python = $candidate
			break
		}
	}
}
if ($python -ne $null) {
	$hookLines = @(& $python -I $hookCheck $modAssets)
	$bHookError = ($LASTEXITCODE -ne 0)
	$hookLines | ForEach-Object { Write-Output $_ }
	$hookErrors = @($hookLines | Where-Object { $_ -match ' line \d+: error: ' }).Count
	if ($bHookError -and $hookErrors -eq 0) {
		# The check itself failed
		$hookErrors = 1
	}
	$errors += $hookErrors
	# The names of the tags that are new since the last release
	if ($Assets -eq '') {
		$nameLines = @(& $python -I (Join-Path $PSScriptRoot 'check_names.py'))
		$nameLines | ForEach-Object { Write-Output $_ }
		$warnings += @($nameLines | Where-Object { $_ -match '^warning: ' }).Count
	}
}
else {
	Write-Output 'check_hooks: Python 3 is not installed; the Python expressions of the XML are not checked'
}

# The format: ASCII only, CRLF. The same files give the numbers of the ModNetMessages (iData1): the DLL and the Python of the
# mod share them, and the DLL takes its own first, so a Python popup with a number of the DLL never gets its answer
$netNumbers = @{}
$netDefine = New-Object Text.RegularExpressions.Regex('^[ \t]*(?:#define[ \t]+)?(MOD_NET_MESSAGE_\w+)[ \t]*=?[ \t]*\(?(-?\d+)', 'Multiline')
$netSend = New-Object Text.RegularExpressions.Regex('^[^#\r\n]*sendModNetMessage\((?!\s|\)|(?:\w+\.)?MOD_NET_MESSAGE_)', 'Multiline')
$nonAscii = New-Object Text.RegularExpressions.Regex('[^\x00-\x7F]')
$bareLf = New-Object Text.RegularExpressions.Regex('(?<!\r)\n')
$formatFiles = @()
$formatFiles += Get-ChildItem $modAssets -Recurse -Include *.xml, *.py
$displayBase = $repo
if ($Assets -eq '') {
	$formatFiles += Get-ChildItem (Join-Path $repo 'CvGameCoreDLL') -File | Where-Object { $_.Extension -match '^\.(cpp|h|inl|def)$' -or $_.Name -eq 'Makefile' }
	$formatFiles += Get-Item (Join-Path $repo 'build.bat'), (Join-Path $repo 'Trait_Workshop.ini')
	$formatFiles += Get-ChildItem (Join-Path $repo 'tools') -File -Filter *.ps1
}
else {
	$displayBase = Split-Path -Parent $modAssets
}
foreach ($f in $formatFiles) {
	$text = Read-Text $f.FullName
	$display = $f.FullName.Substring($displayBase.Length + 1)
	$m = $nonAscii.Match($text)
	if ($m.Success) {
		Write-Problem 'error' $display ($text.Substring(0, $m.Index).Split("`n").Count) 'a character that is not ASCII (write Japanese as &#NNNNN; in the text XML, English elsewhere)'
	}
	$m = $bareLf.Match($text)
	if ($m.Success) {
		Write-Problem 'error' $display ($text.Substring(0, $m.Index).Split("`n").Count) 'the line ends with LF, not CRLF'
	}
	if ($f.Extension -match '^\.(cpp|h|py)$') {
		foreach ($m in $netDefine.Matches($text)) {
			$name = $m.Groups[1].Value
			$number = $m.Groups[2].Value
			$line = Get-Line $text $m.Index
			if ($netNumbers.ContainsKey($number)) {
				Write-Problem 'error' $display $line ("$name has the ModNetMessage number $number of " + $netNumbers[$number])
			}
			else {
				$netNumbers[$number] = "$name ($display line $line)"
			}
		}
	}
	if ($f.Extension -eq '.py') {
		foreach ($m in $netSend.Matches($text)) {
			Write-Problem 'error' $display (Get-Line $text $m.Index) 'sendModNetMessage without a MOD_NET_MESSAGE_ constant (the check of the numbers does not see it)'
		}
	}
}

Write-Output ("check_refs: {0} XML and {1} Python files of the mod, {2} files for the format: {3} errors, {4} warnings ({5} problems copied from the base game not shown)" -f $numXml, $numPython, $formatFiles.Count, $errors, $warnings, $inherited)
if ($errors -gt 0) {
	exit 1
}
exit 0
