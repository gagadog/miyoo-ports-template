# Build the release zip. Only template files are included; no game data.
$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$outDir = Join-Path $root 'dist'
$stage = Join-Path $outDir 'stage'
$version = 'v1.0.0'
$zip = Join-Path $outDir "miyoo-ports-template-$version.zip"

if (Test-Path $stage) { Remove-Item $stage -Recurse -Force }
New-Item -ItemType Directory -Force -Path $stage | Out-Null

foreach ($f in @('README.md','LICENSE','launch.sh','exitwatch.py','config.sample.json','port.sample.json')) {
  Copy-Item (Join-Path $root $f) $stage -Force
}
Copy-Item (Join-Path $root 'hotkey') (Join-Path $stage 'hotkey') -Recurse -Force
Copy-Item (Join-Path $root 'docs') (Join-Path $stage 'docs') -Recurse -Force
Get-ChildItem $stage -Recurse -File -Include '*.log','*.zip' | Remove-Item -Force

if (Test-Path $zip) { Remove-Item $zip -Force }
Push-Location $stage
tar.exe -a -cf $zip *
Pop-Location
Remove-Item $stage -Recurse -Force
Write-Output "built $zip"
Get-Item $zip | Select-Object Name,Length
