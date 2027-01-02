# Runs the automated tests in the game with one command: makes the test mod (tools\make_autotest_mod.py), starts Civ4 with it, presses
# "Play Now!" in its menu, waits for the log of the tests and prints the results.
#
#   powershell -ExecutionPolicy Bypass -File tools\run_autotest.ps1 [-AiTurns 30] [-Seconds 1800] [-Cases facing,storm] [-Seed 1] [-Keep]
#   powershell -ExecutionPolicy Bypass -File tools\run_autotest.ps1 -NoStart [-Close]
#       starts nothing: puts the saves of the player back once the game is closed, and prints the results of the last run. -Close closes a
#       game that an earlier call has kept open
#
# At the end the game is closed and the saves come back, unless -Keep leaves it open for more requests (not after a run that hangs). -Seed 2 (3, ...) gives the cases other random numbers than usual: for a new
# case, or after a change of one, to see whether it passes by luck.
# -Scenario ROUND starts the scenario another way (SCENARIOS of a file with the cases): for the cases made for it, and the game has to be
# started for it. A run without -Scenario needs a new start after that too.
# -World 'MAUI HAWAII, DIDO CARTHAGE' is a game of these leaders on the map of the Earth instead of the scenario, where the AI plays alone for
# -AiTurns (tools\make_world_scenario.py). What every player did is in AutoTest_aiuse.tsv then: python -I tools\ai_report.py prints it.
# -Package FILE.zip with -World takes the mod of a release zip (tools\package.py, the Japanese edition) instead of Assets\: does the
# release start and play without the test data?
# -Dll FILE takes another DLL than that of Assets\ (tools\compare_dll.py: does a faster DLL play the same game?)
# The script watches the game (Wait-Run): the results come as they are there, once a minute a line says what is running, and a run that
# hangs ends after one to three minutes, with a picture of the window (AutoTest_pictures\stalled.png).
# With -Keep the game stays open and takes requests, so a case can be corrected and tried again without a new start. The last request goes
# without -Keep:
#   ... -File tools\run_autotest.ps1 -Cases facing,storm    runs these cases of tools\autotest\CvAutoTestCases.py, read again from the file
#   ... -File tools\run_autotest.ps1 -Cases CIVS            runs those of a list: the real civilizations (CvAutoTestCivs.py, only in civ-design)
#   ... -File tools\run_autotest.ps1 -Cases all             runs all of them; with -AiTurns 30 the AI plays alone after them
#   ... -File tools\run_autotest.ps1 -Cases SCREENS         takes the pictures for what only eyes can check. They go to Logs\AutoTest_pictures
#   ... -File tools\run_autotest.ps1 -CodeFile some.py      runs Python code in the game (CvAutoTest.py, Runner.readRequest).
#       Without a game that is running it starts one, for this code alone
#
# SkipMainMenu and ForceScenario of the .ini leave one button, so it needs one click. A popup that the runner cannot avoid gets clicks too
# (Push-Popup). A click is a message to the window of the game that this script has started: the mouse does not move, and no other window
# gets it.
# The game keeps only its last autosaves (MaxAutoSaves), and the cases use the quick save, so a test would push out those of the
# player: they are copied to Saves\single\auto_before_autotest and quick_before_autotest first, and come back, without those of the
# test, at the next call after the game is closed.
# It closes only the game that this script has started (the user allowed that on 2026-12-29): Logs\AutoTest_game.txt has the number
# and the start time of its process. Any other Civ4 stays open.
# Exit codes: 0 = every case passed, 1 = a case failed, or a crash, 2 = Civ4 is already running (nothing was started), 3 = the run was
# ended before its END: the game hangs, or -Seconds are over

param([int]$AiTurns = 30, [int]$Seconds = 1800, [switch]$NoStart, [switch]$Close, [switch]$Keep, [string]$Cases = '', [string]$CodeFile = '', [int]$Seed = 1,
	[string]$Scenario = '', [string]$World = '', [string]$Package = '', [string]$Dll = '')

$ErrorActionPreference = 'Stop'

# Seconds without a sign, after which a run ends (Wait-Run)
$startSeconds = 180		# no log yet: the game loads the XML
$menuSeconds = 90		# from the first line of the log to the start of the scenario
$frozenSeconds = 120	# no line in the log and no sign of life (Runner.tellAlive): the game hangs, or a step of a case does not end
$quietSeconds = 240		# signs of life, but the same case in the same turn and no line. Runner.waitFor gives up after 60

$mod = 'Trait_Workshop_AutoTest'
$user = Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'My Games\Beyond the Sword(J)'
$logs = Join-Path $user 'Logs'
$log = Join-Path $logs 'AutoTest.log'
$request = Join-Path $logs 'AutoTest_request.py'
$owned = Join-Path $logs 'AutoTest_game.txt'
$alive = Join-Path $logs 'AutoTest_alive.txt'
$answer = Join-Path $logs 'AutoTest_answer.txt'
$pictures = Join-Path $logs 'AutoTest_pictures'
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

# What the game has written to the log since the last call. The reader stays open, as the game keeps the file open too
$reader = $null
function Read-NewLines {
	if ($null -eq $script:reader) {
		if (-not (Test-Path -LiteralPath $log)) {
			return
		}
		$stream = New-Object IO.FileStream($log, [IO.FileMode]::Open, [IO.FileAccess]::Read, [IO.FileShare]::ReadWrite)
		$script:reader = New-Object IO.StreamReader($stream, [Text.Encoding]::UTF8)
	}
	while ($null -ne ($line = $script:reader.ReadLine())) {
		if ($line -ne '') {
			$line
		}
	}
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

Add-Type -ReferencedAssemblies System.Drawing @'
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
using System.Threading;
public class AutoTestWindow {
	[StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
	[DllImport("user32.dll")] static extern bool GetClientRect(IntPtr window, out RECT rect);
	[DllImport("user32.dll")] static extern bool PostMessage(IntPtr window, uint message, IntPtr w, IntPtr l);
	[DllImport("user32.dll")] static extern bool PrintWindow(IntPtr window, IntPtr dc, uint flags);
	[DllImport("user32.dll")] static extern bool IsIconic(IntPtr window);
	[DllImport("user32.dll")] static extern bool ShowWindow(IntPtr window, int command);
	[DllImport("user32.dll")] static extern bool SetProcessDPIAware();
	static int width = 1280, height = 800;		// of the game while its window is minimized: it runs on, and gets the clicks
	static AutoTestWindow() { SetProcessDPIAware(); }
	static void Send(IntPtr window, uint message, int w, int x, int y, int wait) {
		PostMessage(window, message, (IntPtr)w, (IntPtr)((y << 16) | x));
		Thread.Sleep(wait);
	}
	public static void Click(IntPtr window, int x, int y) {
		Send(window, 0x0200, 0, x, y, 120);		// WM_MOUSEMOVE: the button lights up
		Send(window, 0x0201, 1, x, y, 80);		// WM_LBUTTONDOWN
		Send(window, 0x0202, 0, x, y, 80);		// WM_LBUTTONUP
	}
	// A key (virtual key code) down and up, with repeats in between as a held key sends them. The game reads posted keys only after the
	// messages of an activation
	[DllImport("user32.dll")] static extern uint MapVirtualKey(uint code, uint type);
	public static void Key(IntPtr window, int key, int repeats) {
		Send(window, 0x001C, 1, 0, 0, 20);		// WM_ACTIVATEAPP
		Send(window, 0x0006, 1, 0, 0, 20);		// WM_ACTIVATE
		Send(window, 0x0007, 0, 0, 0, 200);		// WM_SETFOCUS
		uint down = 1u | (MapVirtualKey((uint)key, 0) << 16);
		if (key >= 0x21 && key <= 0x28 || key == 0x2D || key == 0x2E) down |= 0x01000000u;		// the arrows and their neighbours: without this the keys of the number pad
		PostMessage(window, 0x0100, (IntPtr)key, (IntPtr)unchecked((int)down));		// WM_KEYDOWN
		Thread.Sleep(80);
		for (int i = 0; i < repeats; i++) {
			PostMessage(window, 0x0100, (IntPtr)key, (IntPtr)unchecked((int)(down | 0x40000000u)));
			Thread.Sleep(33);
		}
		PostMessage(window, 0x0101, (IntPtr)key, (IntPtr)unchecked((int)(down | 0xC0000000u)));	// WM_KEYUP
		Thread.Sleep(80);
	}
	// At a part of the width and the height
	public static void ClickAt(IntPtr window, double x, double y) {
		RECT rect;
		if (!GetClientRect(window, out rect)) return;
		if (rect.Right > 0) { width = rect.Right; height = rect.Bottom; }
		Click(window, (int)(x * width), (int)(y * height));
	}
	// False when the window does not answer: a game that hangs would hold the caller too
	public static bool Picture(IntPtr window, string path) {
		bool done = false, late = false;
		Thread thread = new Thread(delegate() {
			try {
				using (Bitmap bitmap = Draw(window)) {
					if (!late) { bitmap.Save(path, ImageFormat.Png); done = true; }		// later it would be a black one
				}
			}
			catch (Exception) { }
		});
		thread.IsBackground = true;
		thread.Start();
		if (!thread.Join(8000)) late = true;
		return done;
	}
	// The window alone, also when others lie over it. A minimized one is opened behind them, without the focus
	static Bitmap Draw(IntPtr window) {
		RECT rect;
		if (IsIconic(window)) { ShowWindow(window, 4); Thread.Sleep(700); }
		GetClientRect(window, out rect);
		Bitmap bitmap = new Bitmap(rect.Right, rect.Bottom);
		using (Graphics graphics = Graphics.FromImage(bitmap)) {
			IntPtr dc = graphics.GetHdc();
			PrintWindow(window, dc, 3);		// only the client area, drawn by the 3D engine
			graphics.ReleaseHdc(dc);
		}
		return bitmap;
	}
}
'@

# The runner writes PRESS when a popup keeps the game from saving or loading: clicks down the middle of the popup at the right, where the
# button of a longer text is lower (from the second line of a list: the first is "Examine City" in the one for the production; from the
# second try on also higher, for a text of one or two lines), and one on the OK of a picture and one on that of a new technology. If that
# does not help, the text is longer than the popup: its scroll bar comes first, and the buttons go down to the end of the popup
function Push-Popup($window, [int]$try) {
	$places = @(0.27, 0.295, 0.32, 0.345, 0.37, 0.395)
	if ($try -gt 1) {
		$places = @(0.21, 0.2325) + $places
	}
	if ($try -gt 2) {
		foreach ($i in 1..3) {
			[AutoTestWindow]::ClickAt($window, 1233 / 1280, 505 / 800)
		}
		$places += @(0.42, 0.445, 0.47, 0.495, 0.52, 0.545, 0.57, 0.595, 0.62, 0.65)
	}
	foreach ($y in $places) {
		[AutoTestWindow]::ClickAt($window, 0.83, $y)
	}
	[AutoTestWindow]::ClickAt($window, 0.389, 0.8275)
	[AutoTestWindow]::ClickAt($window, 0.506, 0.7325)
}

# The runner writes SCREEN and what a case wants from the window (Case.picture and the functions after it), and waits for the answer
function Invoke-Screen($window, [string]$what, [string[]]$words) {
	switch ($what) {
		'PICTURE' {
			[void](New-Item -ItemType Directory -Force -Path $pictures)
			if ([AutoTestWindow]::Picture($window, (Join-Path $pictures "$($words[0]).png"))) {
				$script:taken++
			}
		}
		'CLICK' { [AutoTestWindow]::Click($window, $words[0], $words[1]) }
		'KEY' { [AutoTestWindow]::Key($window, $words[0], $words[1]) }
	}
	[IO.File]::WriteAllText($answer, $what)
}

# The last sign of life of the game (Runner.tellAlive), or an empty text
function Read-Alive {
	try {
		$stream = New-Object IO.FileStream($alive, [IO.FileMode]::Open, [IO.FileAccess]::Read, [IO.FileShare]::ReadWrite)
		$text = (New-Object IO.StreamReader($stream)).ReadToEnd()
		$stream.Close()
		return $text
	}
	catch {
		return ''
	}
}

# Ends a run that does not go on: says why, and what was running, and takes a picture of the window
function Stop-Run($game, [string]$why, [string]$doing) {
	$script:stopped = $true
	Write-Output "run_autotest: STOPPED: $why. Running: $doing. The last line of the log: $($script:lines | Select-Object -Last 1)"
	[void](New-Item -ItemType Directory -Force -Path $pictures)
	$path = Join-Path $pictures 'stalled.png'
	Remove-Item -LiteralPath $path -Confirm:$false -ErrorAction SilentlyContinue
	if ([AutoTestWindow]::Picture($game.MainWindowHandle, $path)) {
		Write-Output "run_autotest: the window at that time: $path"
	}
	else {
		Write-Output 'run_autotest: no picture, the window does not answer'
	}
}

# Goes along with a run until its END, answers the runner, keeps the lines of the log in $lines and prints the ones that matter. In a new
# game it presses the button in the menu first
$lines = New-Object Collections.Generic.List[string]
$taken = 0
$stopped = $false
$every = $false		# every line is printed, not only the results
function Wait-Run([datetime]$end, [bool]$new) {
	$begin = Get-Date
	$clicked = $begin
	$looked = [datetime]::MinValue
	$tries = 0
	$menu = $new
	$saved = -not $new
	$doing = 'the start of the game'
	$aliveTime = [datetime]::MinValue
	$sign = $begin			# the last line or sign of life
	$progress = $begin		# the last line, or another case or turn
	$printed = $begin
	while ($true) {
		Start-Sleep -Milliseconds 80
		if (((Get-Date) - $looked).TotalSeconds -ge 1) {
			$looked = Get-Date
			$game = Get-Game
			if (-not $saved) {
				$saved = Save-GameNumber $game
			}
			if ($null -eq $game -and (-not $new -or ($looked - $begin).TotalSeconds -gt 20)) {
				Write-Output 'run_autotest: the game has ended by itself (tools\crashdump.py reads the dump)'
				return
			}
			# The game starts 2 seconds after the click. A click before the menu is there is lost, so it comes again until then
			if ($menu -and $null -ne $game -and $script:lines.Count -gt 0 -and ($looked - $clicked).TotalSeconds -ge 6) {
				[AutoTestWindow]::ClickAt($game.MainWindowHandle, 638 / 1280, 395 / 800)
				$clicked = Get-Date
			}
			$file = Get-Item -LiteralPath $alive -ErrorAction SilentlyContinue
			if ($null -ne $file -and $file.LastWriteTime -gt $begin -and $file.LastWriteTime -ne $aliveTime) {
				$aliveTime = $file.LastWriteTime
				$sign = $looked
				$text = Read-Alive
				if ($text -ne '' -and $text -ne $doing) {
					$doing = $text
					$progress = $looked
				}
			}
			$silent = [int]($looked - $sign).TotalSeconds
			$why = ''
			if ($looked -ge $end) {
				$why = "no END after $Seconds seconds (-Seconds)"
			}
			elseif ($menu -and $script:lines.Count -eq 0) {
				if ($silent -ge $startSeconds) { $why = "the game has written no log for $silent seconds" }
			}
			elseif ($menu) {
				if ($silent -ge $menuSeconds) { $why = "the menu has not started the scenario for $silent seconds" }
			}
			elseif ($silent -ge $frozenSeconds) {
				$why = "no sign of life for $silent seconds, the game hangs"
			}
			elseif (($looked - $progress).TotalSeconds -ge $quietSeconds) {
				$why = "the same case and turn, and nothing in the log, for $quietSeconds seconds"
			}
			if ($why -ne '') {
				Stop-Run $game $why $doing
				return
			}
			if (($looked - $printed).TotalSeconds -ge 60) {
				Write-Output "run_autotest: $([int]($looked - $begin).TotalSeconds) seconds, $doing"
				$printed = $looked
			}
		}
		foreach ($line in @(Read-NewLines)) {
			$script:lines.Add($line)
			$sign = Get-Date
			$progress = $sign
			if ($every -or (Test-Result $line)) {
				Write-Output $line
				$printed = $sign
			}
			if ($line -match 'event setPlayerAlive') {
				$menu = $false
			}
			elseif ($line -match '^ *[\d.]+  CASE (\w+)') {
				$doing = "the start of $($Matches[1])"		# until the next sign of life
			}
			elseif ($line -match '^ *[\d.]+  PRESS ') {
				$tries++
				Push-Popup $game.MainWindowHandle $tries
				continue
			}
			elseif ($line -match '^ *[\d.]+    SCREEN (\w+) (.*)$') {
				Invoke-Screen $game.MainWindowHandle $Matches[1] ($Matches[2] -split ' ')
			}
			elseif ($line -match '^ *[\d.]+  END ') {
				return
			}
			$tries = 0
		}
	}
}

function Test-Result([string]$line) {
	return $line -match '  (RESULT|FAIL|ERROR|AI|END)\b'
}

function Send-Request([datetime]$end) {
	[IO.File]::WriteAllText("$request.new", $code, (New-Object Text.ASCIIEncoding))
	Move-Item -LiteralPath "$request.new" -Destination $request -Force
	Wait-Run $end $false
}

# Without -Cases the first run takes every case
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

# An error of this script does not leave the game open either
trap {
	Write-Output "run_autotest: ERROR: $_ ($($_.InvocationInfo.PositionMessage))"
	if (-not $NoStart -and -not $Keep) {
		Close-AutoTestGame
	}
	exit 1
}

$running = $null -ne (Get-Game)
$end = $started.AddSeconds($Seconds)
if (-not $running) {
	Restore-PlayerSaves
}
elseif (-not $NoStart) {
	if ($code -eq '' -or -not (Test-AutoTestGame)) {
		Write-Output 'run_autotest: Civ4 is already running; nothing started. Ask the user to close it, or use -Cases when it is the game of the tests.'
		exit 2
	}
	if ($Scenario -ne '' -or $World -ne '') {
		Write-Output 'run_autotest: another start of the scenario needs a new game; close this one first (-NoStart -Close).'
		exit 2
	}
	# The run of an earlier call can still go on
	if (-not (@(@(Read-NewLines) -match '  (REQUEST$|END )')[-1] -match '  END ')) {
		Wait-Run $end $false
		$lines.Clear()
		$taken = 0
	}
	if (-not $stopped) {
		# Every check of a request for some cases or with code of its own, and only the results of a long run
		$every = -not ($names -contains 'all')
		Send-Request $end
	}
}

if (-not $NoStart -and -not $running) {
	$options = @('--ai-turns', $(if ($CodeFile -ne '') { 0 } else { $AiTurns }), '--seed', $Seed)
	if ($CodeFile -ne '') {
		$options += '--no-cases'
	}
	elseif ($names.Count -gt 0 -and -not ($names -contains 'all')) {
		$options += @('--cases', ($names -join ','))
	}
	if ($Scenario -ne '') {
		$options += @('--scenario', $Scenario)
	}
	if ($World -ne '') {
		$options += @('--world', $World, '--ai-seconds', [Math]::Max(120, $Seconds - 60))
	}
	if ($Package -ne '') {
		$options += @('--package', (Resolve-Path -LiteralPath $Package).Path)
	}
	if ($Dll -ne '') {
		$options += @('--dll', (Resolve-Path -LiteralPath $Dll).Path)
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
	Wait-Run $end $true
	if ($CodeFile -ne '' -and $lines.Count -gt 0 -and $lines[$lines.Count - 1] -match '  END ') {
		$lines.Clear()
		$every = $true
		Send-Request $end
	}
}

if ($NoStart) {
	# The last run
	foreach ($line in @(Read-NewLines)) {
		if ($line -match '  REQUEST$') {
			$lines.Clear()
		}
		$lines.Add($line)
	}
	$lines | Where-Object { Test-Result $_ } | ForEach-Object { Write-Output $_ }
}
$last = @($lines | Where-Object { $_ -match '  END ' }) | Select-Object -Last 1
if ($null -eq $last -and -not $stopped) {
	Write-Output "run_autotest: no END in the log. Its last line: $($lines | Select-Object -Last 1)"
}
$errors = Get-Item -LiteralPath (Join-Path $logs 'PythonErr.log') -ErrorAction SilentlyContinue
if ($null -ne $errors -and $errors.Length -gt 0) {
	Write-Output "run_autotest: $($errors.FullName) has $($errors.Length) bytes"
}
Write-Output "run_autotest: every check is in $log"
if ($taken -gt 0) {
	Write-Output "run_autotest: $taken pictures in $pictures"
}
if ($Close -or -not $NoStart -and (-not $Keep -or $stopped)) {
	Close-AutoTestGame
	if ($null -eq (Get-Game)) {
		Restore-PlayerSaves
	}
}
elseif ($null -ne (Get-Game)) {
	Write-Output 'run_autotest: the game stays open and waits for requests. Close it at the end: -NoStart -Close'
}
if ($stopped) {
	exit 3
}
if ($null -ne $last -and $last -match ' 0 failed, 0 errors, 0 not run$') {
	exit 0
}
exit 1
