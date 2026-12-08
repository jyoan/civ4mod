# Writes Assets\XML\Buildings\CIV4PlotLSystem.xml: the plot L-system of the base game, where an improvement of the mod that
# uses the art of a base game improvement (the same <ArtDefineTag>) is added next to it in every <Attribute Class="Improvement">
# list, and gets a copy of each <ArtRef Name="goal:IMPROVEMENT_..."> of it. The game draws the crops of the farms, the fences
# of the pastures and other ground details only for the improvements named in those lists, and finds the main art of the
# improvement (the farm house and the size of its fields, the mine on the hill) by the goal with the name of the improvement,
# so a unique farm would show neither the fields nor the house in its place.
# Example: IMPROVEMENT_TEST_FARM has ART_DEF_IMPROVEMENT_FARM, so "IMPROVEMENT_FARM" becomes
# "IMPROVEMENT_FARM,IMPROVEMENT_TEST_FARM" and "...,!IMPROVEMENT_FARM" becomes "...,!IMPROVEMENT_FARM,!IMPROVEMENT_TEST_FARM".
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

# Type -> ArtDefineTag of the improvements of a CIV4ImprovementInfos.xml, in the order of the file
function Read-ImprovementArt([string]$path) {
	$art = New-Object 'System.Collections.Specialized.OrderedDictionary'
	$text = $latin1.GetString([IO.File]::ReadAllBytes($path))
	foreach ($m in [regex]::Matches($text, '(?s)<ImprovementInfo>.*?</ImprovementInfo>')) {
		$type = [regex]::Match($m.Value, '<Type>\s*(\w+)\s*</Type>')
		$tag = [regex]::Match($m.Value, '<ArtDefineTag>\s*(\w+)\s*</ArtDefineTag>')
		if ($type.Success -and $tag.Success) {
			$art[$type.Groups[1].Value] = $tag.Groups[1].Value
		}
	}
	return $art
}

$relLSystem = 'XML\Buildings\CIV4PlotLSystem.xml'
$relImprovements = 'XML\Terrain\CIV4ImprovementInfos.xml'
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
$modImprovements = Join-Path $Assets $relImprovements
if (Test-Path $modImprovements) {
	$modArt = Read-ImprovementArt $modImprovements
	foreach ($type in $modArt.Keys) {
		if ($baseArt.Contains($type)) {
			continue
		}
		foreach ($baseType in $baseArt.Keys) {
			if ($baseArt[$baseType] -eq $modArt[$type]) {
				if (-not $added.ContainsKey($baseType)) {
					$added[$baseType] = New-Object 'System.Collections.Generic.List[string]'
				}
				$added[$baseType].Add($type)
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
			$result += $m.Value.Replace('<ArtRef Name="goal:' + $name + '">', '<ArtRef Name="goal:' + $type + '">')
		}
	}
	return $result
}
$text = [regex]::Replace($text, '(?m)^([ \t]*)<ArtRef Name="goal:(IMPROVEMENT_\w+)">(?s:.*?)</ArtRef>\r\n', $goalEvaluator)
if ($used.Count -eq 0) {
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
Write-Output "make_plot_lsystem: CIV4PlotLSystem.xml with $count improvements of the mod ($list)"
exit 0
