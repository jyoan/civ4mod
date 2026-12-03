# Keeps a copy of CvGameCoreDLL.dll and its .pdb for every build, so tools\crashdump.py can name the functions of a
# crash dump even after the DLL has been rebuilt. Called by build.bat after a successful build.
# The copies go to symbols\<date>-<time>_<PE timestamp>\ (ignored by git); only the newest $Keep are kept.

param(
	[Parameter(Mandatory = $true)][string]$Dll,
	[int]$Keep = 40
)

$ErrorActionPreference = 'Stop'

$root = Split-Path -Parent $PSScriptRoot
$pdb = [System.IO.Path]::ChangeExtension($Dll, '.pdb')
if (-not (Test-Path $pdb)) {
	Write-Output "save_symbols: $pdb not found; nothing saved"
	exit 0
}

# TimeDateStamp of the PE header: the minidump records the same value for the loaded module
$bytes = [System.IO.File]::ReadAllBytes($Dll)
$pe = [BitConverter]::ToInt32($bytes, 0x3c)
$stamp = [BitConverter]::ToUInt32($bytes, $pe + 8)
$time = ([DateTime]'1970-01-01Z').AddSeconds($stamp).ToLocalTime()
$name = '{0}_{1:x8}' -f $time.ToString('yyyyMMdd-HHmmss'), $stamp

$base = Join-Path $root 'symbols'
$dir = Join-Path $base $name
if (Test-Path $dir) {
	exit 0
}
New-Item -ItemType Directory -Force $dir | Out-Null
Copy-Item $Dll $dir
Copy-Item $pdb $dir

# which source the DLL was built from (build.bat leaves git off PATH, so look in the usual place too)
$info = 'git not found'
$git = Get-Command git -ErrorAction SilentlyContinue | Select-Object -First 1 -ExpandProperty Source
if (-not $git -and (Test-Path 'C:\Program Files\Git\cmd\git.exe')) {
	$git = 'C:\Program Files\Git\cmd\git.exe'
}
if ($git) {
	$branch = & $git -C $root rev-parse --abbrev-ref HEAD 2>$null
	$commit = & $git -C $root rev-parse --short HEAD 2>$null
	$dirty = & $git -C $root status --porcelain --untracked-files=no -- CvGameCoreDLL 2>$null
	$info = "branch $branch`r`ncommit $commit"
	if ($dirty) {
		$info += ' (with uncommitted changes in CvGameCoreDLL)'
	}
}
[System.IO.File]::WriteAllText((Join-Path $dir 'build.txt'), $info + "`r`n")
Write-Output "Symbols saved:   symbols\$name"

$old = Get-ChildItem $base -Directory | Sort-Object Name -Descending | Select-Object -Skip $Keep
foreach ($d in $old) {
	Remove-Item -Recurse -Force $d.FullName
}
