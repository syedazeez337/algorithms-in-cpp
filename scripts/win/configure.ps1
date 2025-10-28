param([string]$BuildType = "RelWithDebInfo")
if (-not (Test-Path "build")) { New-Item -ItemType Directory "build" | Out-Null }
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE="" -DENABLE_TRACY=ON -DALLOC_TRACKING=OFF
