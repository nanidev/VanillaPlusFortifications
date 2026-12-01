<#
  Vanilla+ Modular Fortifications by nanidev - support the author: https://ko-fi.com/nanidev
  Packs the mod into build\@VanillaPlusFortifications using DayZ Tools' Addon Builder.
  Requirements: DayZ Tools (Steam) installed and the P: drive mounted (DayZ Tools > Mount Drive P:).
  Usage:  .\build.ps1
		  .\build.ps1 -DayZTools "D:\Steam\steamapps\common\DayZ Tools"
#>
param(
	[string]$DayZTools = "C:\Program Files (x86)\Steam\steamapps\common\DayZ Tools",
	[string]$PDrive = "P:\"
)

$ErrorActionPreference = "Stop"
$Name = "VanillaPlusFortifications"
$Source = $PSScriptRoot
$Stage = Join-Path $PDrive $Name
$ModOut = Join-Path $Source "build\@$Name"
$AddonsOut = Join-Path $ModOut "Addons"
$Temp = Join-Path $env:TEMP "$($Name)_build"
$AddonBuilder = Join-Path $DayZTools "Bin\AddonBuilder\AddonBuilder.exe"

if (-not (Test-Path $PDrive)) { throw "Drive $PDrive is not mounted. Mount it from DayZ Tools first." }
if (-not (Test-Path $AddonBuilder)) { throw "AddonBuilder.exe not found at $AddonBuilder" }

New-Item -ItemType Directory -Path $AddonsOut -Force | Out-Null
# A signature only matches the PBO it was made for, so drop old ones; sign the new PBO afterwards (DSSignFile)
Get-ChildItem $AddonsOut -Filter *.bisign -ErrorAction SilentlyContinue | Remove-Item -Force

# Only config.cpp, scripts and data go into the PBO. The stage is cleared first so files left by older builds (or excluded now) are not packed.
if (Test-Path $Stage) { Remove-Item $Stage -Recurse -Force }
robocopy $Source $Stage /MIR /XD .git .github .vs .vscode build server images keys /XF *.md *.ps1 LICENSE .gitignore mod.cpp *.pbo /NFL /NDL /NJH /NJS | Out-Null

$ErrorActionPreference = "Continue" # AddonBuilder writes an informational line to stderr, which Stop would treat as an error
& $AddonBuilder $Stage $AddonsOut -packonly -clear "-temp=$Temp" "-prefix=$Name" | Out-Null
$ErrorActionPreference = "Stop"
if ($LASTEXITCODE -ne 0) { throw "AddonBuilder failed with exit code $LASTEXITCODE" }

Copy-Item (Join-Path $Source "mod.cpp") $ModOut -Force
# Public keys only (*.bikey); servers load them from the mod's keys folder
$KeysOut = Join-Path $ModOut "keys"
New-Item -ItemType Directory -Path $KeysOut -Force | Out-Null
Copy-Item (Join-Path $Source "keys\*.bikey") $KeysOut -Force
Write-Host "Built $ModOut"
