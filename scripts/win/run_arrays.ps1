param(
  [string]$Algo = "create",
  [string]$Variant = "baseline",
  [int]$N = 1000000,
  [int]$Reps = 3,
  [string]$Pattern = "random",
  [switch]$Warmup
)

# Prefer VS generator output; fall back to Ninja-style if present
$exeVs = Join-Path "build" "chapters/01_arrays/RelWithDebInfo/arrays.exe"
$exeNinja = Join-Path "build" "chapters/01_arrays/arrays.exe"
$exe = if (Test-Path $exeVs) { $exeVs } elseif (Test-Path $exeNinja) { $exeNinja } else { $null }

if (-not $exe) {
  Write-Host "arrays.exe not found. Building..."
  pwsh scripts/win/build.ps1
  $exe = if (Test-Path $exeVs) { $exeVs } elseif (Test-Path $exeNinja) { $exeNinja } else { $null }
}

if (-not $exe) { throw "arrays.exe still not found after build." }

$args = @("--algo=$Algo","--variant=$Variant","--n=$N","--reps=$Reps","--pattern=$Pattern")
if ($Warmup) { $args += "--warmup" }

& $exe @args
