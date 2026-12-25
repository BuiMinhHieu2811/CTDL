# Bien dich chuong trinh:  powershell -ExecutionPolicy Bypass -File .\source\build.ps1
$ErrorActionPreference = "Stop"
$cpp = Join-Path $PSScriptRoot "cpp"
$bin = Join-Path $PSScriptRoot "bin"
$obj = Join-Path $bin "obj"
New-Item -ItemType Directory -Force $obj | Out-Null

# Buoc 1: bien dich tung file .cpp thanh file .o (4 file cung luc)
Write-Host "[1/2] Bien dich cac file .cpp ..."
$files = Get-ChildItem $cpp -Recurse -Filter *.cpp
$include = "heap", "mst", "graph", "compare", "extra", "app" | ForEach-Object { "-I `"$cpp\$_\include`"" }   # noi chua cac file .h
$running = @()
foreach ($f in $files) {
    while (@($running | Where-Object { -not $_.HasExited }).Count -ge 4) { Start-Sleep -Milliseconds 50 }
    $options = "-std=c++14 -O2 -Wall -Wextra $include -c `"$($f.FullName)`" -o `"$obj\$($f.BaseName).o`""
    $p = Start-Process g++ -ArgumentList $options -NoNewWindow -PassThru
    $null = $p.Handle      # giu lai de doc duoc ma loi
    $running += $p
}
$running | ForEach-Object { $_.WaitForExit() }
if ($running | Where-Object { $_.ExitCode -ne 0 }) { throw "Loi bien dich, xem thong bao phia tren" }

# Buoc 2: noi cac file .o thanh hai chuong trinh
Write-Host "[2/2] Tao drone_mst.exe va test_suite.exe ..."
$common = $files | Where-Object { $_.BaseName -notin "main", "test_suite" } | ForEach-Object { "$obj\$($_.BaseName).o" }
g++ -static "$obj\main.o" $common -o "$bin\drone_mst.exe"
if ($LASTEXITCODE -ne 0) { throw "Khong tao duoc drone_mst.exe" }
g++ -static "$obj\test_suite.o" $common -o "$bin\test_suite.exe"
if ($LASTEXITCODE -ne 0) { throw "Khong tao duoc test_suite.exe" }

Write-Host "Xong. Chuong trinh nam trong $bin"
