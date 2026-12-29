# Runs the automated tests in the game with one command: makes the test mod (tools\make_autotest_mod.py), starts Civ4 with it, presses
# "Play Now!" in its menu, waits for the log of the tests and prints the results.
#
#   powershell -ExecutionPolicy Bypass -File tools\run_autotest.ps1 [-AiTurns 30] [-Seconds 900] [-Cases facing,storm] [-Seed 1] [-Close]
#   powershell -ExecutionPolicy Bypass -File tools\run_autotest.ps1 -NoStart [-Close]
#       starts nothing: puts the saves of the player back once the game is closed, and prints the results of the last run
#
# -Close closes the game at the end and puts the saves back. -Seed 2 (3, ...) gives the cases other random numbers than usual: for a new
# case, or after a change of one, to see whether it passes by luck.
# -Scenario ROUND starts the scenario another way (SCENARIOS of a file with the cases): for the cases made for it, and the game has to be
# started for it. A run without -Scenario needs a new start after that too.
# After the run the game stays open and takes requests, so a case can be corrected and tried again without a new start:
#   ... -File tools\run_autotest.ps1 -Cases facing,storm    runs these cases of tools\autotest\CvAutoTestCases.py, read again from the file
#   ... -File tools\run_autotest.ps1 -Cases CIVS            runs those of a list: the real civilizations (CvAutoTestCivs.py, only in civ-design)
#   ... -File tools\run_autotest.ps1 -Cases all             runs all of them; with -AiTurns 30 the AI plays alone after them
#   ... -File tools\run_autotest.ps1 -CodeFile some.py      runs Python code in the game (CvAutoTest.py, Runner.readRequest)
#
# SkipMainMenu and ForceScenario of the .ini leave one button, so it needs one click. A popup that the runner cannot avoid gets clicks too
# (Push-Popup). A click is a message to the window of the game that this script has started: the mouse does not move, and no other window
# gets it.
# The game keeps only its last autosaves (MaxAutoSaves), and the cases use the quick save, so a test would push out those of the
# player: they are copied to Saves\single\auto_before_autotest and quick_before_autotest first, and come back, without those of the
# test, at the next call after the game is closed.
# -Close ends only the game that this script has started (the user allowed that on 2026-12-29): Logs\AutoTest_game.txt has the number
# and the start time of its process. Any other Civ4 stays open.
# Exit codes: 0 = every case passed, 1 = a case failed, a crash, or no result in time, 2 = Civ4 is already running (nothing was started)

param([int]$AiTurns = 30, [int]$Seconds = 900, [switch]$NoStart, [switch]$Close, [string]$Cases = '', [string]$CodeFile = '', [int]$Seed = 1,
	[string]$Scenario = '')

$ErrorActionPreference = 'Stop'

$mod = 'Trait_Workshop_AutoTest'
$user = Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games\Beyond the Sword(J)'
$logs = Join-Path $user 'Logs'
$log = Join-Path $logs 'AutoTest.log'
$request = Join-Path $logs 'AutoTest_request.py'
$owned = Join-Path $logs 'AutoTest_game.txt'
$saves = Join-Path $user 'Saves\single'
$started = Get-Date

function Get-Game {
	return Get-Process -Name Civ4BeyondSword -ErrorAction SilentlyContinue | Select-Object -First 1
}

# The running game is the one of the tests: launch.ps1 names the mod in its command line. Another one gets neither requests nor clicks
function Test-AutoTestGame {
	$game = Get-CimInstance Win32_Process -Filter "Name='Civ4BeyondSword.exe'" | Select-Object -First 1
	return $null -ne $game -and "$($game.CommandLine)".Contains("mods\$mod""")
}

# The game that this script has just started: its number and start time, for Close-AutoTestGame
function Save-GameNumber($game) {
	if ($null -ne $game -and (Test-AutoTestGame)) {
		[IO.File]::WriteAllText($owned, "$($game.Id) $($game.StartTime.Ticks)")
		return $true
	}
	return $false
}

function Close-AutoTestGame {
	$game = Get-Game
	if ($null -eq $game) {
		return
	}
	$number = if (Test-Path -LiteralPath $owned) { [IO.File]::ReadAllText($owned) } else { '' }
	if ("$($game.Id) $($game.StartTime.Ticks)" -ne $number -or -not (Test-AutoTestGame)) {
		Write-Output 'run_autotest: the Civ4 that is running was not started by this script; it stays open.'
		return
	}
	[void]$game.CloseMainWindow()
	if (-not $game.WaitForExit(8000)) {
		# A question or a popup holds the window. Nothing is lost: the saves are those of the tests
		Stop-Process -Id $game.Id -Force -Confirm:$false
		[void]$game.WaitForExit(8000)
	}
	Remove-Item -LiteralPath $owned -Confirm:$false
	Write-Output 'run_autotest: closed the game of the tests'
}

function Read-Log {
	if (-not (Test-Path -LiteralPath $log)) {
		return @()
	}
	# The game keeps the file open
	$stream = New-Object IO.FileStream($log, [IO.FileMode]::Open, [IO.FileAccess]::Read, [IO.FileShare]::ReadWrite)
	$reader = New-Object IO.StreamReader($stream, [Text.Encoding]::UTF8)
	$text = $reader.ReadToEnd()
	$reader.Close()
	return @($text -split "`r?`n" | Where-Object { $_ -ne '' })
}

# The first bytes of a save name its mod
function Test-AutoTestSave([string]$path) {
	$stream = New-Object IO.FileStream($path, [IO.FileMode]::Open, [IO.FileAccess]::Read, [IO.FileShare]::ReadWrite)
	$bytes = New-Object byte[] 256
	$count = $stream.Read($bytes, 0, $bytes.Length)
	$stream.Close()
	return [Text.Encoding]::ASCII.GetString($bytes, 0, $count).Contains("\$mod\")
}

function Save-PlayerSaves {
	foreach ($name in @('auto', 'quick')) {
		$files = @(Get-ChildItem -LiteralPath (Join-Path $saves $name) -File -ErrorAction SilentlyContinue | Where-Object { -not (Test-AutoTestSave $_.FullName) })
		if ($files.Count -gt 0) {
			$kept = Join-Path $saves "${name}_before_autotest"
			[void](New-Item -ItemType Directory -Force -Path $kept)
			$files | Copy-Item -Destination $kept -Force
		}
	}
}

function Restore-PlayerSaves {
	foreach ($name in @('auto', 'quick')) {
		$folder = Join-Path $saves $name
		$kept = Join-Path $saves "${name}_before_autotest"
		Get-ChildItem -LiteralPath $folder -File -ErrorAction SilentlyContinue | Where-Object { Test-AutoTestSave $_.FullName } | Remove-Item -Confirm:$false
		if (-not (Test-Path -LiteralPath $kept)) {
			continue
		}
		$back = 0
		foreach ($file in @(Get-ChildItem -LiteralPath $kept -File)) {
			# A file of the same name is this one, or a newer one the game would have written over it
			if (-not (Test-Path -LiteralPath (Join-Path $folder $file.Name))) {
				Move-Item -LiteralPath $file.FullName -Destination $folder
				$back++
			}
		}
		Remove-Item -LiteralPath $kept -Recurse -Confirm:$false
		Write-Output "run_autotest: put back $back save(s) of the player in Saves\single\$name"
	}
}

Add-Type @'
using System;
using System.Runtime.InteropServices;
public class AutoTestWindow {
	[StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
	[DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr window, out RECT rect);
	[DllImport("user32.dll")] public static extern bool PostMessage(IntPtr window, uint message, IntPtr w, IntPtr l);
	static int width = 1280, height = 800;		// of the game while its window is minimized: it runs on, and gets the clicks
	public static void Click(IntPtr window, double x, double y) {
		RECT rect;
		if (!GetClientRect(window, out rect)) return;
		if (rect.Right > 0) { width = rect.Right; height = rect.Bottom; }
		IntPtr place = (IntPtr)(((int)(y * height) << 16) | (int)(x * width));
		PostMessage(window, 0x0200, IntPtr.Zero, place);	// WM_MOUSEMOVE: the button lights up
		System.Threading.Thread.Sleep(120);
		PostMessage(window, 0x0201, (IntPtr)1, place);		// WM_LBUTTONDOWN
		System.Threading.Thread.Sleep(80);
		PostMessage(window, 0x0202, IntPtr.Zero, place);	// WM_LBUTTONUP
		System.Threading.Thread.Sleep(80);
	}
}
'@

# The runner writes PRESS when a popup keeps the game from saving or loading: clicks down the middle of the popup at the right, where the
# button of a longer text is lower (from the second line of a list: the first is "Examine City" in the one for the production), and one on
# the OK of a picture. The number of the PRESS answered so far comes back
function Push-Popup([string[]]$lines, [int]$answered) {
	$presses = @($lines -match '  PRESS ').Count
	$game = Get-Game
	if ($presses -gt $answered -and $null -ne $game) {
		foreach ($y in @(0.27, 0.295, 0.32, 0.345, 0.37, 0.395)) {
			[AutoTestWindow]::Click($game.MainWindowHandle, 0.83, $y)
		}
		[AutoTestWindow]::Click($game.MainWindowHandle, 0.389, 0.8275)
	}
	return $presses
}

function Write-Results([string[]]$lines) {
	$lines | Where-Object { $_ -match '  (RESULT|FAIL|ERROR|AI|END)\b' } | ForEach-Object { Write-Output $_ }
}

# Without -Cases the first run takes every case, and -CodeFile needs a game that is running
$names = @($Cases -split '[, ]+' | Where-Object { $_ -ne '' })
$code = ''
if ($CodeFile -ne '') {
	$code = [IO.File]::ReadAllText((Resolve-Path -LiteralPath $CodeFile).Path)
}
elseif ($names.Count -gt 0) {
	$code = if ($names -contains 'all') { 'run(*CASES)' } else { "run($(($names | ForEach-Object { "'$_'" }) -join ', '))" }
	if ($PSBoundParameters.ContainsKey('AiTurns') -and $AiTurns -gt 0) {
		$code += "`nrunAI($AiTurns)`n"
	}
}
if ($code -ne '') {
	$code = "seed($Seed)`n$code"
}

$first = -1		# the line of the log where the results begin; -1: with the last run
$running = $null -ne (Get-Game)
if (-not $running) {
	Restore-PlayerSaves
}
elseif (-not $NoStart) {
	if ($code -eq '' -or -not (Test-AutoTestGame)) {
		Write-Output 'run_autotest: Civ4 is already running; nothing started. Ask the user to close it, or use -Cases when it is the game of the tests.'
		exit 2
	}
	if ($Scenario -ne '') {
		Write-Output 'run_autotest: another start of the scenario needs a new game; close this one first (-NoStart -Close).'
		exit 2
	}
	$end = $started.AddSeconds($Seconds)
	$answered = @((Read-Log) -match '  PRESS ').Count - 1
	# The run of an earlier call can still go on
	while ((Get-Date) -lt $end -and $null -ne (Get-Game) -and -not (@((Read-Log) -match '  (REQUEST$|END )')[-1] -match '  END ')) {
		$answered = Push-Popup (Read-Log) $answered
		Start-Sleep -Milliseconds 500
	}
	$first = (Read-Log).Count
	[IO.File]::WriteAllText("$request.new", $code, (New-Object Text.ASCIIEncoding))
	Move-Item -LiteralPath "$request.new" -Destination $request -Force
	$lines = @()
	$answered = 0
	while ((Get-Date) -lt $end -and -not ($lines -match '  END ')) {
		Start-Sleep -Milliseconds 500
		$lines = @(Read-Log | Select-Object -Skip $first)
		$answered = Push-Popup $lines $answered
		if ($null -eq (Get-Game)) {
			Write-Output 'run_autotest: the game has ended by itself (tools\crashdump.py reads the dump)'
			break
		}
	}
}

if (-not $NoStart -and -not $running) {
	$first = 0
	$options = @('--ai-turns', $AiTurns, '--seed', $Seed)
	if ($names.Count -gt 0 -and -not ($names -contains 'all')) {
		$options += @('--cases', ($names -join ','))
	}
	if ($Scenario -ne '') {
		$options += @('--scenario', $Scenario)
	}
	& python -I (Join-Path $PSScriptRoot 'make_autotest_mod.py') $options
	if ($LASTEXITCODE -ne 0) {
		exit $LASTEXITCODE
	}
	# The other mods can have another number of infos (docs\xml-rules.md); the game writes these files again
	$cache = Join-Path $env:LOCALAPPDATA 'My Games\Beyond the Sword(J)\cache'
	if (Test-Path -LiteralPath $cache) {
		Get-ChildItem -LiteralPath $cache -Filter '*.dat' -File | Remove-Item -Confirm:$false
	}
	Save-PlayerSaves
	$started = Get-Date
	& powershell -NoProfile -ExecutionPolicy Bypass -File (Join-Path $PSScriptRoot 'launch.ps1') -Mod $mod
	if ($LASTEXITCODE -ne 0) {
		exit $LASTEXITCODE
	}

	$end = $started.AddSeconds($Seconds)
	$clicked = $started
	$answered = 0
	$saved = $false
	while ((Get-Date) -lt $end) {
		Start-Sleep -Milliseconds 500
		$game = Get-Game
		if (-not $saved) {
			$saved = Save-GameNumber $game
		}
		if ($null -eq $game -and ((Get-Date) - $started).TotalSeconds -gt 20) {
			Write-Output 'run_autotest: the game has ended by itself (tools\crashdump.py reads the dump)'
			break
		}
		$lines = Read-Log
		if ($lines -match '  END ') {
			break
		}
		$answered = Push-Popup $lines $answered
		# The game starts 2 seconds after the click. A click before the menu is there is lost, so it comes again until then
		if ($null -ne $game -and $lines.Count -gt 0 -and -not ($lines -match 'event setPlayerAlive') -and ((Get-Date) - $clicked).TotalSeconds -ge 6) {
			[AutoTestWindow]::Click($game.MainWindowHandle, 638 / 1280, 395 / 800)
			$clicked = Get-Date
		}
	}
}

$lines = Read-Log
if ($first -lt 0) {
	$first = 0
	for ($i = 0; $i -lt $lines.Count; $i++) {
		if ($lines[$i] -match '  REQUEST$') {
			$first = $i
		}
	}
}
$lines = @($lines | Select-Object -Skip $first)
# Every check of a request for some cases or with code of its own, and only the results of a long run
if ($running -and -not $NoStart -and -not ($names -contains 'all')) {
	$lines | ForEach-Object { Write-Output $_ }
}
else {
	Write-Results $lines
}
$last = @($lines | Where-Object { $_ -match '  END ' }) | Select-Object -Last 1
if ($null -eq $last) {
	Write-Output "run_autotest: no END in the log. Its last line: $($lines | Select-Object -Last 1)"
}
$errors = Get-Item -LiteralPath (Join-Path $logs 'PythonErr.log') -ErrorAction SilentlyContinue
if ($null -ne $errors -and $errors.Length -gt 0) {
	Write-Output "run_autotest: $($errors.FullName) has $($errors.Length) bytes"
}
Write-Output "run_autotest: every check is in $log"
if ($Close) {
	Close-AutoTestGame
	if ($null -eq (Get-Game)) {
		Restore-PlayerSaves
	}
}
if ($null -ne $last -and $last -match ' 0 failed, 0 errors, 0 not run$') {
	exit 0
}
exit 1
