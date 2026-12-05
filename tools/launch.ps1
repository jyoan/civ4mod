# Starts Civ4 BtS(J) with the mod that build.bat deploys (MODNAME in build.bat).
# Exit codes: 0 = launched, 1 = error, 2 = Civ4 is already running (not launched).
# Never closes a running game; the new DLL only loads at startup.
# With -Mod <name> it starts the mod of that name in Mods instead of MODNAME of build.bat (for a package checked by hand).
# With -EnglishBts "<English BtS folder>" it starts that English install instead (see tools\deploy_english.py).
# With -ExeName <file> (with -EnglishBts) it starts that exe in the folder, e.g. Civ4BeyondSword_japan.exe of the Steam Japanese patch.

param([string]$EnglishBts = '', [string]$Mod = '', [string]$ExeName = 'Civ4BeyondSword.exe')

$ErrorActionPreference = 'Stop'

$root = Split-Path -Parent $PSScriptRoot
$bat = Join-Path $root 'build.bat'
$exe = "C:\Program Files (x86)\CYBERFRONT\Sid Meier's Civilization 4(J)\Beyond the Sword(J)\Civ4BeyondSword.exe"
if ($EnglishBts -ne '') {
	$exe = Join-Path $EnglishBts $ExeName
}

$line = Select-String -Path $bat -Pattern '^set "MODNAME=(.+)"' | Select-Object -First 1
if ($null -eq $line) {
	Write-Output 'launch: MODNAME not found in build.bat'
	exit 1
}
$modName = $line.Matches[0].Groups[1].Value
if ($Mod -ne '') {
	$modName = $Mod
}

if (-not (Test-Path $exe)) {
	Write-Output "launch: exe not found: $exe"
	exit 1
}

$running = Get-Process -Name ([IO.Path]::GetFileNameWithoutExtension($ExeName)) -ErrorAction SilentlyContinue
if ($null -ne $running) {
	Write-Output "launch: Civ4 is already running (pid $($running.Id -join ', ')); not launched. Ask the user to close it."
	exit 2
}

# The inner double quotes keep "mod= mods\<name>" as one argument.
# Do not add -WorkingDirectory (the game shows "Mod Error" or crashes).
Start-Process -FilePath $exe -ArgumentList "`"mod= mods\$modName`""
Write-Output "launch: started Civ4 with mods\$modName"
exit 0
