$ErrorActionPreference = "Stop"

if ($env:RUNNER_OS -ne "Windows") {
    throw "setup-windows.ps1 must run on Windows."
}

# Use the exact installation created by msys2/setup-msys2. Do not resolve
# gcc from the runner's preinstalled C:\mingw64, which may use a different CRT.
$msys2Root = $env:MSYS2_LOCATION
if ([string]::IsNullOrWhiteSpace($msys2Root)) {
    throw "MSYS2_LOCATION is missing. Expose the msys2-location output from msys2/setup-msys2."
}

$mingwBin = Join-Path $msys2Root "mingw64\bin"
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
