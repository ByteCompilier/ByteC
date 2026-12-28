$ErrorActionPreference = "Stop"

if ($env:RUNNER_OS -ne "Windows") {
    throw "setup-windows.ps1 must run on Windows."
}

$mingwBin = "C:\msys64\mingw64\bin"
$gcc = Join-Path $mingwBin "gcc.exe"
$make = Join-Path $mingwBin "mingw32-make.exe"

if (-not (Test-Path $gcc -PathType Leaf)) {
    throw "MSYS2 MINGW64 GCC was not found: $gcc"
}
if (-not (Test-Path $make -PathType Leaf)) {
    throw "MSYS2 MINGW64 make was not found: $make"
}

python -m pip install --upgrade "cmake>=4.3,<5"
if ($LASTEXITCODE -ne 0) {
    throw "Could not install CMake."
}

# Keep GCC, make and their runtime DLLs from the same MSYS2 environment.
$env:PATH = "$mingwBin;$env:PATH"
Add-Content -Path $env:GITHUB_ENV -Value "BYTEC_GCC=$gcc"
Add-Content -Path $env:GITHUB_ENV -Value "BYTEC_MAKE=$make"
Add-Content -Path $env:GITHUB_ENV -Value "PATH=$mingwBin;$env:PATH"

& $gcc --version
if ($LASTEXITCODE -ne 0) { throw "MinGW GCC failed." }
& $make --version
if ($LASTEXITCODE -ne 0) { throw "MinGW make failed." }
cmake --version
