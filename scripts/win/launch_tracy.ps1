# scripts/win/launch_tracy.ps1
# Prefer prebuilt binaries under tools/tracy, then submodule build outputs.
$candidates = @(
  "tools/tracy/tracy-profiler.exe",
  "tools/tracy/Tracy.exe",
  "third_party/tracy/profiler/build/win32/Release/Tracy.exe",
  "third_party/tracy/profiler/build/win32/x64/Release/Tracy.exe",
  "third_party/tracy/profiler/build/win64/Release/Tracy.exe"
)

$ui = $null
foreach ($p in $candidates) {
  if (Test-Path $p) { $ui = (Resolve-Path $p).Path; break }
}

if (-not $ui) {
  Write-Warning "Tracy UI not found."
  Write-Host "
Place the prebuilt profiler (tracy-profiler.exe) at tools\\tracy, then re-run:"
  Write-Host "  pwsh scripts/win/launch_tracy.ps1
"
  exit 1
}

Write-Host "Launching Tracy UI: $ui"
Start-Process "$ui"
