$ErrorActionPreference = 'Stop'
$Archives = @(Get-ChildItem build-windows -Filter '*-win64.zip' -File)
if ($Archives.Count -ne 1) { throw "Expected one native win64 ZIP, found $($Archives.Count)" }
$Extract = Join-Path $env:RUNNER_TEMP 'luckging-unpacked'
Expand-Archive -LiteralPath $Archives[0].FullName -DestinationPath $Extract
$Roots = @(Get-ChildItem $Extract -Directory)
if ($Roots.Count -ne 1) { throw 'Expected exactly one package root' }
$Root = $Roots[0].FullName
foreach ($Path in @('DDNet.exe', 'SDL2.dll', 'storage.cfg', 'license.txt', 'data/BestClient/ActayWide-Bold.otf', 'data/BestClient/languages/russian.txt', 'data/gui_buttons.png', 'data/shader')) {
  if (-not (Test-Path (Join-Path $Root $Path))) { throw "Required package item missing: $Path" }
}
# The default MSVC configuration links the dynamic CRT. Ship Microsoft's
# redistributable x64 CRT beside the program rather than relying on the runner.
$CrtDirs = @(Get-ChildItem (Join-Path $env:VCToolsRedistDir 'x64') -Directory -Filter 'Microsoft.VC*.CRT')
if ($CrtDirs.Count -ne 1) { throw "Expected one MSVC x64 CRT directory in $env:VCToolsRedistDir, found $($CrtDirs.Count)" }
$CrtDlls = @(Get-ChildItem $CrtDirs[0].FullName -File -Filter '*.dll')
if ($CrtDlls.Count -eq 0) { throw 'MSVC CRT DLLs missing' }
$CrtDlls | Copy-Item -Destination $Root -Force

# Compare every source data file against the extracted package, not just names.
$SourceData = (Resolve-Path data).Path
$DataFiles = @(Get-ChildItem $SourceData -File -Recurse)
foreach ($File in $DataFiles) {
  $Relative = $File.FullName.Substring($SourceData.Length + 1)
  $Packaged = Join-Path (Join-Path $Root 'data') $Relative
  if (-not (Test-Path -LiteralPath $Packaged -PathType Leaf)) { throw "Missing data/$Relative" }
  if ((Get-FileHash -Algorithm SHA256 -LiteralPath $File.FullName).Hash -ne (Get-FileHash -Algorithm SHA256 -LiteralPath $Packaged).Hash) { throw "Changed data/$Relative" }
}
Write-Host "::notice title=Data verification::Verified $($DataFiles.Count) source data files by SHA256"

# Check imports for the client, other packaged programs and all bundled DLLs.
# Windows system and API-set DLLs are provided by the target OS, not copied.
$Binaries = @(Get-ChildItem $Root -File | Where-Object { $_.Extension -in @('.exe', '.dll') })
foreach ($Binary in $Binaries) {
  $Imports = & dumpbin /nologo /dependents $Binary.FullName
  if ($LASTEXITCODE -ne 0) { throw "dumpbin failed on $($Binary.Name)" }
  foreach ($Line in $Imports) {
    $Name = $Line.Trim()
    if ($Name -notmatch '^[A-Za-z0-9_.-]+\.dll$') { continue }
    if ($Name -match '^(api-ms-win-|ext-ms-win-)') { continue }
    if (-not (Test-Path (Join-Path $Root $Name)) -and -not (Test-Path (Join-Path $env:SystemRoot "System32/$Name"))) {
      throw "Unresolved import $Name required by $($Binary.Name)"
    }
  }
}
Write-Host "::notice title=Dependency verification::Validated imports for $($Binaries.Count) EXE/DLL files against package and Windows System32"
$Names = (Get-ChildItem $Root | ForEach-Object { $_.Name }) -join ", "
Write-Host "::notice title=Package contents::$Names"
Write-Host 'Top-level package files:'
Get-ChildItem $Root | Select-Object Name, Length | Format-Table -AutoSize

# Package smoke test is informational: hosted runners may not expose a graphics
# desktop/driver. Never reuse the runner account's normal config directory.
$env:APPDATA = Join-Path $env:RUNNER_TEMP 'luckging-smoke-appdata'
New-Item -ItemType Directory -Force $env:APPDATA | Out-Null
$Process = Start-Process -FilePath (Join-Path $Root 'DDNet.exe') -WorkingDirectory $Root -PassThru
Start-Sleep -Seconds 20
$Process.Refresh()
if ($Process.HasExited) {
  Write-Warning "Smoke process exited within 20s, exit code $($Process.ExitCode); GUI not verified"
  Write-Host "::notice title=Smoke test::Process exited within 20s, code $($Process.ExitCode); GUI not verified"
} else {
  Write-Host '::notice title=Smoke test::Client process stayed alive for 20s; graphical output and interaction not verified'
  Stop-Process -Id $Process.Id -Force
}
New-Item -ItemType Directory -Force artifacts | Out-Null
# Exclude any smoke-generated files from the delivered package by re-extracting
# the original package, then add only the redistributable runtime files.
$Clean = Join-Path $env:RUNNER_TEMP 'luckging-clean'
Expand-Archive -LiteralPath $Archives[0].FullName -DestinationPath $Clean
$CleanRoot = @(Get-ChildItem $Clean -Directory)[0].FullName
$CrtDlls | Copy-Item -Destination $CleanRoot -Force
Compress-Archive -Path $CleanRoot -DestinationPath artifacts/Luckging-Windows-x64-Release.zip -CompressionLevel Optimal
if (-not (Test-Path artifacts/Luckging-Windows-x64-Release.zip -PathType Leaf)) { throw 'Final archive missing' }
Write-Host "::notice title=Archive SHA256::$((Get-FileHash artifacts/Luckging-Windows-x64-Release.zip -Algorithm SHA256).Hash)"
$Verify = Join-Path $env:RUNNER_TEMP 'luckging-final-verification'
Expand-Archive -LiteralPath (Resolve-Path artifacts/Luckging-Windows-x64-Release.zip) -DestinationPath $Verify
$FinalRoot = @(Get-ChildItem $Verify -Directory)
if ($FinalRoot.Count -ne 1) { throw 'Final archive must have one top-level directory' }
$CleanFiles = @(Get-ChildItem $CleanRoot -File -Recurse)
$FinalFiles = @(Get-ChildItem $FinalRoot[0].FullName -File -Recurse)
if ($CleanFiles.Count -ne $FinalFiles.Count) { throw 'Final archive file count differs from staging' }
foreach ($File in $CleanFiles) {
  $Relative = $File.FullName.Substring($CleanRoot.Length + 1)
  $Restored = Join-Path $FinalRoot[0].FullName $Relative
  if (-not (Test-Path -LiteralPath $Restored -PathType Leaf)) { throw "Final archive missing $Relative" }
  if ((Get-FileHash -LiteralPath $File.FullName -Algorithm SHA256).Hash -ne (Get-FileHash -LiteralPath $Restored -Algorithm SHA256).Hash) { throw "Final archive mismatch: $Relative" }
}
Write-Host "::notice title=Final ZIP verification::Extracted and verified $($FinalFiles.Count) files by SHA256"
