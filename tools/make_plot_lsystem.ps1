# Writes Assets\XML\Buildings\CIV4PlotLSystem.xml: the plot L-system of the base game, where an improvement of the mod that
# uses the art of a base game improvement (the same <ArtDefineTag>) is added next to it in every <Attribute Class="Improvement">
# list, and gets a copy of each <ArtRef Name="goal:IMPROVEMENT_..."> of it. The game draws the crops of the farms, the fences
# of the pastures and other ground details only for the improvements named in those lists, and finds the main art of the
# improvement (the farm house and the size of its fields, the mine on the hill) by the goal with the name of the improvement,
# so a unique farm would show neither the fields nor the house in its place.
# An improvement with an art define of its own (for another button) still counts when its model has the file name of a base
# game improvement's; a model in another folder (a changed copy) also takes the place of the base model in its goals.
# It also adds the entries of each tools\plot_lsystem*.xml (nodes and productions of the mod, such as the walls on the edges
# of a plot in the first trials) before </LSystemInfos>, unless the file names an improvement that the
# mod does not have (a package without test data), and takes the improvements of their PLOT_ROOT productions out of the generic PLOT_ROOT productions (IMPROVEMENT_ALL) and
# out of the goals of the bonuses with fTwist (they turn the whole layout of the plot by -45 degrees).
# With the environment variable LSYSTEM_LOG=1 it turns on the log of the game (Logs\LSystem.log), which is large.
# Example: IMPROVEMENT_TEST_FARM has ART_DEF_IMPROVEMENT_FARM, so "IMPROVEMENT_FARM" becomes
# "IMPROVEMENT_FARM,IMPROVEMENT_TEST_FARM" and "...,!IMPROVEMENT_FARM" becomes "...,!IMPROVEMENT_FARM,!IMPROVEMENT_TEST_FARM".
# The resources of the mod get the same: one with the art define or the model (<NIF>) of a resource of the base game that the lists
# name (the spices, the dye) is added next to it in the <Attribute Class="Bonus"> lists and gets a copy of its goal:BONUS_...
# build.bat runs it before each deploy; tools\package.py runs it again on the package after removing the test data.
# The file is generated, not edited by hand (ignored by git). When no improvement of the mod shares the art of a base game
# improvement, the file is removed and the game uses its own.
#   powershell -ExecutionPolicy Bypass -File tools\make_plot_lsystem.ps1 [-Bts "<BtS folder>"] [-Assets "<Assets folder>"]
# Exit code: 0 = done, 1 = the base game files are not found.

param([string]$Bts = '', [string]$Assets = '')

$repo = Split-Path -Parent $PSScriptRoot
if ($Bts -eq '') {
	# The path of the game is defined once, in build.bat
	$found = Select-String -Path (Join-Path $repo 'build.bat') -Pattern '^set "BTS=(.*)"' | Select-Object -First 1
	if ($found -ne $null) {
		$Bts = $found.Matches[0].Groups[1].Value
	}
}
if ($Assets -eq '') {
	$Assets = Join-Path $repo 'Assets'
}
$civ4 = Split-Path -Parent $Bts
$baseRoots = @((Join-Path $Bts 'Assets'), (Join-Path $civ4 'Warlords(J)\Assets'), (Join-Path $civ4 'Assets'))
$latin1 = [Text.Encoding]::GetEncoding(28591)

# The first of BtS, Warlords and Civ4 that has the file, as the game reads it
function Find-BaseFile([string]$relative) {
	foreach ($root in $baseRoots) {
		$path = Join-Path $root $relative
		if (Test-Path $path) {
			return $path
		}
	}
	return $null
}

# Type -> ArtDefineTag of the improvements of a CIV4ImprovementInfos.xml (or of the resources), in the order of the file
function Read-ImprovementArt([string]$path, [string]$element = 'ImprovementInfo') {
	$art = New-Object 'System.Collections.Specialized.OrderedDictionary'
	$text = $latin1.GetString([IO.File]::ReadAllBytes($path))
	foreach ($m in [regex]::Matches($text, "(?s)<$element>.*?</$element>")) {
		$type = [regex]::Match($m.Value, '<Type>\s*(\w+)\s*</Type>')
		$tag = [regex]::Match($m.Value, '<ArtDefineTag>\s*(\w+)\s*</ArtDefineTag>')
		if ($type.Success -and $tag.Success) {
			$art[$type.Groups[1].Value] = $tag.Groups[1].Value
		}
	}
	return $art
}

# ArtDefineTag -> the <NIF> and <KFM> of a CIV4ArtDefines_Improvement.xml (or _Bonus.xml)
function Read-ImprovementModel([string]$path, [string]$element = 'ImprovementArtInfo') {
	$model = @{}
	$text = $latin1.GetString([IO.File]::ReadAllBytes($path))
	foreach ($m in [regex]::Matches($text, "(?s)<$element>.*?</$element>")) {
		$type = [regex]::Match($m.Value, '<Type>\s*(\w+)\s*</Type>')
		$nif = [regex]::Match($m.Value, '<NIF>\s*([^<\s][^<]*?)\s*</NIF>')
		$kfm = [regex]::Match($m.Value, '<KFM>\s*([^<\s][^<]*?)\s*</KFM>')
		if ($type.Success -and $nif.Success) {
			$model[$type.Groups[1].Value] = @{ Nif = $nif.Groups[1].Value; Kfm = $kfm.Groups[1].Value }
		}
	}
	return $model
}

$relLSystem = 'XML\Buildings\CIV4PlotLSystem.xml'
$relImprovements = 'XML\Terrain\CIV4ImprovementInfos.xml'
$relArt = 'XML\Art\CIV4ArtDefines_Improvement.xml'
$baseLSystem = Find-BaseFile $relLSystem
$baseImprovements = Find-BaseFile $relImprovements
if ($baseLSystem -eq $null -or $baseImprovements -eq $null) {
	Write-Output "make_plot_lsystem: the base game is not found at $Bts"
	exit 1
}
$output = Join-Path $Assets $relLSystem

# Base game improvement -> the improvements of the mod with its art
$baseArt = Read-ImprovementArt $baseImprovements
$added = @{}
# Improvement of the mod -> its own model, which replaces the one of the base game in its goals
$ownModel = @{}
$modImprovements = Join-Path $Assets $relImprovements
if (Test-Path $modImprovements) {
	$modArt = Read-ImprovementArt $modImprovements
	# The mod's art defines replace the file of the base game, so they have the base game's entries too
	$artPath = Join-Path $Assets $relArt
	if (-not (Test-Path $artPath)) {
		$artPath = Find-BaseFile $relArt
	}
	$model = Read-ImprovementModel $artPath
	foreach ($type in $modArt.Keys) {
		if ($baseArt.Contains($type)) {
			continue
		}
		$tag = $modArt[$type]
		$same = @($baseArt.Keys | Where-Object { $baseArt[$_] -eq $tag })
		if ($same.Count -eq 0 -and $model.ContainsKey($tag)) {
			# An art define of its own (another button or a changed copy of the model): the base game improvements whose
			# model has the same file name
			$leaf = Split-Path -Leaf $model[$tag].Nif
			$same = @($baseArt.Keys | Where-Object { $model.ContainsKey($baseArt[$_]) -and (Split-Path -Leaf $model[$baseArt[$_]].Nif) -eq $leaf })
			if ($same.Count -gt 0 -and $model[$tag].Nif -ne $model[$baseArt[$same[0]]].Nif) {
				$ownModel[$type] = $model[$tag]
			}
		}
		foreach ($baseType in $same) {
			if (-not $added.ContainsKey($baseType)) {
				$added[$baseType] = New-Object 'System.Collections.Generic.List[string]'
			}
			$added[$baseType].Add($type)
		}
	}
}

# Base game resource -> the resources of the mod with its model
$addedBonus = @{}
$baseBonuses = Find-BaseFile 'XML\Terrain\CIV4BonusInfos.xml'
$modBonuses = Join-Path $Assets 'XML\Terrain\CIV4BonusInfos.xml'
if ($baseBonuses -ne $null -and (Test-Path $modBonuses)) {
	$baseBonusArt = Read-ImprovementArt $baseBonuses 'BonusInfo'
	$modBonusArt = Read-ImprovementArt $modBonuses 'BonusInfo'
	$bonusArtPath = Join-Path $Assets 'XML\Art\CIV4ArtDefines_Bonus.xml'
	if (-not (Test-Path $bonusArtPath)) {
		$bonusArtPath = Find-BaseFile 'XML\Art\CIV4ArtDefines_Bonus.xml'
	}
	$bonusModel = Read-ImprovementModel $bonusArtPath 'BonusArtInfo'
	foreach ($type in $modBonusArt.Keys) {
		$tag = $modBonusArt[$type]
		if ($baseBonusArt.Contains($type) -or -not $bonusModel.ContainsKey($tag)) {
			continue
		}
		foreach ($baseType in $baseBonusArt.Keys) {
			$baseTag = $baseBonusArt[$baseType]
			if ($bonusModel.ContainsKey($baseTag) -and $bonusModel[$baseTag].Nif -eq $bonusModel[$tag].Nif) {
				if (-not $addedBonus.ContainsKey($baseType)) {
					$addedBonus[$baseType] = New-Object 'System.Collections.Generic.List[string]'
				}
				$addedBonus[$baseType].Add($type)
			}
		}
	}
}

$text = $latin1.GetString([IO.File]::ReadAllBytes($baseLSystem))
# The base game improvements the lists name and that improvements of the mod share the art of
$used = @{}
$evaluator = [Text.RegularExpressions.MatchEvaluator] {
	param($m)
	$names = New-Object 'System.Collections.Generic.List[string]'
	foreach ($token in $m.Groups[2].Value.Split(',')) {
		$names.Add($token.Trim())
	}
	$result = New-Object 'System.Collections.Generic.List[string]'
	foreach ($token in $names) {
		$result.Add($token)
		$prefix = ''
		$name = $token
		if ($token.StartsWith('!')) {
			$prefix = '!'
			$name = $token.Substring(1)
		}
		if ($added.ContainsKey($name)) {
			$used[$name] = 1
			foreach ($type in $added[$name]) {
				if (-not $names.Contains($prefix + $type) -and -not $result.Contains($prefix + $type)) {
					$result.Add($prefix + $type)
				}
			}
		}
	}
	return $m.Groups[1].Value + ($result -join ',') + $m.Groups[3].Value
}
$text = [regex]::Replace($text, '(<Attribute Class="Improvement">)([^<]*)(</Attribute>)', $evaluator)

# A copy of each goal of a base game improvement for the improvements of the mod with its art, right after it
$goalEvaluator = [Text.RegularExpressions.MatchEvaluator] {
	param($m)
	$name = $m.Groups[2].Value
	$result = $m.Value
	if ($added.ContainsKey($name)) {
		$used[$name] = 1
		foreach ($type in $added[$name]) {
			$copy = $m.Value.Replace('<ArtRef Name="goal:' + $name + '">', '<ArtRef Name="goal:' + $type + '">')
			if ($ownModel.ContainsKey($type)) {
				# The same model in every era
				$copy = [regex]::Replace($copy, '>NIF:[^<]*<', '>NIF:' + $ownModel[$type].Nif + '<')
				$copy = [regex]::Replace($copy, '>KFM:[^<]*<', '>KFM:' + $ownModel[$type].Kfm + '<')
			}
			$result += $copy
		}
	}
	return $result
}
$text = [regex]::Replace($text, '(?m)^([ \t]*)<ArtRef Name="goal:(IMPROVEMENT_\w+)">(?s:.*?)</ArtRef>\r\n', $goalEvaluator)

# The same for the resources: the lists, then the goals
$usedBonus = @{}
$bonusEvaluator = [Text.RegularExpressions.MatchEvaluator] {
	param($m)
	$result = New-Object 'System.Collections.Generic.List[string]'
	foreach ($part in $m.Groups[2].Value.Split(',')) {
		$token = $part.Trim()
		$result.Add($token)
		$prefix = ''
		if ($token.StartsWith('!')) {
			$prefix = '!'
		}
		$name = $token.Substring($prefix.Length)
		if ($addedBonus.ContainsKey($name)) {
			$usedBonus[$name] = 1
			foreach ($type in $addedBonus[$name]) {
				$result.Add($prefix + $type)
			}
		}
	}
	return $m.Groups[1].Value + ($result -join ',') + $m.Groups[3].Value
}
$text = [regex]::Replace($text, '(<Attribute Class="Bonus">)([^<]*)(</Attribute>)', $bonusEvaluator)
$bonusGoalEvaluator = [Text.RegularExpressions.MatchEvaluator] {
	param($m)
	$name = $m.Groups[2].Value
	$result = $m.Value
	if ($addedBonus.ContainsKey($name)) {
		$usedBonus[$name] = 1
		foreach ($type in $addedBonus[$name]) {
			$result += $m.Value.Replace('<ArtRef Name="goal:' + $name + '">', '<ArtRef Name="goal:' + $type + '">')
		}
	}
	return $result
}
$text = [regex]::Replace($text, '(?m)^([ \t]*)<ArtRef Name="goal:(BONUS_\w+)">(?s:.*?)</ArtRef>\r\n', $bonusGoalEvaluator)

# The entries of the mod (tools\plot_lsystem*.xml), each file when every improvement it names is in the mod
$extraCount = 0
$extraFiles = @()
$extras = ''
$own = New-Object 'System.Collections.Generic.List[string]'
foreach ($file in (Get-ChildItem -Path $PSScriptRoot -Filter 'plot_lsystem*.xml' | Sort-Object Name)) {
	$extra = $latin1.GetString([IO.File]::ReadAllBytes($file.FullName))
	$missing = @()
	if (Test-Path $modImprovements) {
		foreach ($m in [regex]::Matches([regex]::Replace($extra, '(?s)<!--.*?-->', ''), 'IMPROVEMENT_\w+')) {
			if ($m.Value -ne 'IMPROVEMENT_ALL' -and -not $modArt.Contains($m.Value) -and -not $baseArt.Contains($m.Value) -and $missing -notcontains $m.Value) {
				$missing += $m.Value
			}
		}
	}
	if ($missing.Count -gt 0) {
		$shown = $missing
		if ($missing.Count -gt 3) {
			$shown = @($missing[0..2]) + ('and ' + ($missing.Count - 3) + ' more')
		}
		Write-Output ('make_plot_lsystem: ' + $file.Name + ' left out, the mod has no ' + ($shown -join ', '))
		continue
	}
	$extraCount += [regex]::Matches($extra, '<LProduction ').Count
	$extraFiles += $file.Name
	$extras += $extra
	# The improvements of its PLOT_ROOT productions
	foreach ($p in [regex]::Matches($extra, '(?s)<LProduction From="PLOT_ROOT"[^>]*>.*?</LProduction>')) {
		foreach ($m in [regex]::Matches($p.Value, '<Attribute Class="Improvement">([^<]*)</Attribute>')) {
			foreach ($token in $m.Groups[1].Value.Split(',')) {
				$name = $token.Trim()
				if ($name.StartsWith('IMPROVEMENT_') -and -not $own.Contains($name)) {
					$own.Add($name)
				}
			}
		}
	}
}
if ($own.Count -gt 0) {
	# Those improvements leave the generic PLOT_ROOT productions of the game (IMPROVEMENT_ALL), as mines and forts do: the
	# search for their goal art would go through all those nodes.
	$exclude = ($own | ForEach-Object { ',!' + $_ }) -join ''
	$rootEvaluator = [Text.RegularExpressions.MatchEvaluator] {
		param($p)
		$listEvaluator = [Text.RegularExpressions.MatchEvaluator] {
			param($m)
			if (($m.Groups[2].Value.Split(',') | ForEach-Object { $_.Trim() }) -notcontains 'IMPROVEMENT_ALL') {
				return $m.Value
			}
			return $m.Groups[1].Value + $m.Groups[2].Value + $exclude + $m.Groups[3].Value
		}
		return [regex]::Replace($p.Value, '(<Attribute Class="Improvement">)([^<]*)(</Attribute>)', $listEvaluator)
	}
	$text = [regex]::Replace($text, '(?s)<LProduction From="PLOT_ROOT"[^>]*>.*?</LProduction>', $rootEvaluator)
	# The goals of the bonuses with fTwist (corn, silk and others) turn the whole layout of the plot by -45 degrees; they
	# leave out those improvements, which place their art along the edges of the plot.
	$twistEvaluator = [Text.RegularExpressions.MatchEvaluator] {
		param($m)
		if ($m.Value -notmatch 'fTwist:') {
			return $m.Value
		}
		if ($m.Value -match 'Class="Improvement"') {
			# A list with IMPROVEMENT_ALL leaves them out too; a list that names the improvements does not have them
			return [regex]::Replace($m.Value, '(<Attribute Class="Improvement">[^<]*IMPROVEMENT_ALL[^<]*)(</Attribute>)', '$1' + $exclude + '$2')
		}
		$list = 'NO_IMPROVEMENT,IMPROVEMENT_ALL' + $exclude
		return $m.Groups[1].Value + "`r`n" + $m.Groups[2].Value + '<Attribute Class="Improvement">' + $list + "</Attribute>`r`n" + $m.Groups[2].Value + $m.Groups[3].Value
	}
	$text = [regex]::Replace($text, '(?s)(<ArtRef Name="goal:BONUS_\w+">)\r\n([ \t]*)(<.*?</ArtRef>)', $twistEvaluator)
}
if ($extras -ne '') {
	$text = $text.Replace('</LSystemInfos>', $extras + '</LSystemInfos>')
}
# With the environment variable LSYSTEM_LOG=1, the game writes what it builds on each plot to Logs\LSystem.log
if ($env:LSYSTEM_LOG -eq '1') {
	$text = $text.Replace('<Attribute Class="Scalar">bEnableLogging:0</Attribute>', '<Attribute Class="Scalar">bEnableLogging:1</Attribute>')
	Write-Output 'make_plot_lsystem: bEnableLogging:1 (LSYSTEM_LOG=1)'
}
if ($used.Count -eq 0 -and $usedBonus.Count -eq 0 -and $extraCount -eq 0) {
	if (Test-Path $output) {
		Remove-Item $output -Confirm:$false
	}
	Write-Output 'make_plot_lsystem: no improvement of the mod uses the art of an improvement the plot L-system names; the game uses its own CIV4PlotLSystem.xml'
	exit 0
}

$bytes = $latin1.GetBytes($text)
$bWrite = $true
if (Test-Path $output) {
	$old = [IO.File]::ReadAllBytes($output)
	if ($old.Length -eq $bytes.Length -and [Convert]::ToBase64String($old) -eq [Convert]::ToBase64String($bytes)) {
		$bWrite = $false
	}
}
if ($bWrite) {
	$folder = Split-Path -Parent $output
	if (-not (Test-Path $folder)) {
		New-Item -ItemType Directory -Force $folder | Out-Null
	}
	[IO.File]::WriteAllBytes($output, $bytes)
}
$count = 0
foreach ($name in $used.Keys) {
	$count += $added[$name].Count
}
$list = ($used.Keys | Sort-Object | ForEach-Object { $_.Replace('IMPROVEMENT_', '') + ': ' + (($added[$_] | ForEach-Object { $_.Replace('IMPROVEMENT_', '') }) -join ' ') }) -join '; '
Write-Output "make_plot_lsystem: CIV4PlotLSystem.xml with $count improvements of the mod ($list), $extraCount productions of $($extraFiles -join ', ')"
if ($usedBonus.Count -gt 0) {
	$list = ($usedBonus.Keys | Sort-Object | ForEach-Object { $_.Replace('BONUS_', '') + ': ' + (($addedBonus[$_] | ForEach-Object { $_.Replace('BONUS_', '') }) -join ' ') }) -join '; '
	Write-Output "make_plot_lsystem: resources of the mod with the crops of the base game ($list)"
}
exit 0
