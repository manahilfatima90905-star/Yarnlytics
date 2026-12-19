$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
$vs = 'C:\Program Files\Microsoft Visual Studio\18\Community'
$cmake = Join-Path $vs 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
$tc = Join-Path $vs 'VC\vcpkg\scripts\buildsystems\vcpkg.cmake'
if (!(Test-Path $cmake) -or !(Test-Path $tc)) { throw 'Visual Studio CMake or vcpkg not found. Check installation paths.' }
& $cmake -S . -B build -A x64 "-DCMAKE_TOOLCHAIN_FILE=$tc"
if ($LASTEXITCODE -ne 0) { throw 'Configuration failed.' }
& $cmake --build build --config Release
if ($LASTEXITCODE -ne 0) { throw 'Compilation failed.' }
$exe = Join-Path $PSScriptRoot 'build\Release\YarnlyticsAPI.exe'
if (!(Test-Path $exe)) { throw 'Executable not found.' }
Write-Host 'V7: open http://127.0.0.1:8080/ after API ready appears.'
& $exe
