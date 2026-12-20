$ErrorActionPreference = "Stop"
$scriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$binDir = Join-Path $scriptDir "bin"
if (!(Test-Path $binDir)) {
    New-Item -ItemType Directory -Path $binDir | Out-Null
}

Write-Host "[1/2] Compiling drone_mst.exe (C++14, -O2)..."
g++ -std=c++14 -O2 -Wall -Wextra `
    -I "$scriptDir\cpp" `
    "$scriptDir\cpp\main.cpp" `
    -o "$binDir\drone_mst.exe"

if ($LASTEXITCODE -ne 0) { throw "Failed to compile drone_mst.exe" }

Write-Host "[2/2] Compiling test_suite.exe (C++14, -O2)..."
g++ -std=c++14 -O2 -Wall -Wextra `
    -I "$scriptDir\cpp" `
    "$scriptDir\cpp\test_suite.cpp" `
    -o "$binDir\test_suite.exe"

if ($LASTEXITCODE -ne 0) { throw "Failed to compile test_suite.exe" }

Write-Host "Build succeeded! Binaries located in $binDir"
