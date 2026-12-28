$ErrorActionPreference = "Stop"

if ($env:RUNNER_OS -ne "Windows") {
    throw "setup-windows.ps1 must run on Windows."
}

# setup-msys2 adds the selected MINGW environment to PATH. Its installation
# directory is managed by the action and must not be hard-coded here.
$gccCommand = Get-Command gcc.exe -CommandType Application -ErrorAction SilentlyContinue |
    Select-Object -First 1
$makeCommand = Get-Command mingw32-make.exe -CommandType Application -ErrorAction SilentlyContinue |
    Select-Object -First 1

if ($null -eq $gccCommand) {
    throw "MSYS2 MINGW64 GCC was not found in PATH. Check the msys2/setup-msys2 step and its install packages."
}
if ($null -eq $makeCommand) {
    throw "MSYS2 MINGW64 make was not found in PATH. Check the msys2/setup-msys2 step and its install packages."
}

$gcc = $gccCommand.Source
$make = $makeCommand.Source
$mingwBin = Split-Path -Parent $gcc

if ((Split-Path -Parent $make) -ne $mingwBin) {
    throw "GCC and make must come from the same MinGW environment. GCC: $gcc; make: $make"
}
if ((Split-Path -Leaf $mingwBin) -ne "bin" -or
    (Split-Path -Leaf (Split-Path -Parent $mingwBin)) -ne "mingw64") {
    throw "Expected the MSYS2 MINGW64 toolchain, but found GCC at: $gcc"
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
