#!/usr/bin/env python3
"""Build and test ByteC in a disposable, runner-local source tree.

The checked-out repository is never edited. Platform-specific CMake changes
and downloaded Raylib files exist only in a temporary directory.
"""

from __future__ import annotations

import hashlib
import os
import platform
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
import urllib.request
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
RAYLIB_VERSION = "6.2"

ASSETS = {
    "linux-x86_64": (
        "raylib-6.2_linux_amd64.tar.gz",
        "https://github.com/raysan5/raylib/releases/download/6.2/raylib-6.2_linux_amd64.tar.gz",
        "586bbc32f3596d439382b1c5dbc6c1c573eb7e1d00fe92be7d4deb116883720d",
    ),
    "linux-aarch64": (
        "raylib-6.2_linux_arm64.tar.gz",
        "https://github.com/raysan5/raylib/releases/download/6.2/raylib-6.2_linux_arm64.tar.gz",
        "281f3456c9e11c090442f5c1ca923c2c272c8fe53e6693fcd22f07c52f76da5a",
    ),
    "macos": (
        "raylib-6.2_macos.tar.gz",
        "https://github.com/raysan5/raylib/releases/download/6.2/raylib-6.2_macos.tar.gz",
        "100437734a44d56ed9d2a1c4b249dbfc6d6cc3477a45e306f9f56fe5f1e2b4ef",
    ),
    "windows-x86_64": (
        "raylib-6.2_win64_mingw-w64.zip",
        "https://github.com/raysan5/raylib/releases/download/6.2/raylib-6.2_win64_mingw-w64.zip",
        "48ba378d100fe7e13fc2c35d708764b855b815596f3b0a31746e37259283961f",
    ),
}

def run(command: list[str], *, cwd: Path | None = None, env: dict[str, str] | None = None) -> None:
    print("+", " ".join(command), flush=True)
    subprocess.run(command, cwd=cwd, env=env, check=True)

def _gcc_version(candidate: str) -> tuple[int, ...]:
    try:
        output = subprocess.check_output(
            [candidate, "-dumpfullversion", "-dumpversion"],
            text=True,
            stderr=subprocess.STDOUT,
        ).strip()
    except (OSError, subprocess.CalledProcessError):
        return ()
    match = re.search(r"\\d+(?:\\.\\d+)+", output)
    return tuple(int(part) for part in match.group(0).split(".")) if match else ()


def _windows_gcc_candidates() -> list[tuple[tuple[int, ...], str]]:
    directories = [Path(item.strip('"')) for item in os.environ.get("PATH", "").split(os.pathsep) if item]
    directories.extend((
        Path("C:/msys64/mingw64/bin"),
        Path("C:/msys2/mingw64/bin"),
        Path("C:/mingw64/bin"),
    ))
    found: dict[str, tuple[tuple[int, ...], str]] = {}
    for directory in directories:
        candidate = directory / "gcc.exe"
        if not candidate.is_file():
            continue
        path = str(candidate.resolve())
        if path not in found:
            version = _gcc_version(path)
            if version:
                found[path] = (version, path)
    return sorted(found.values(), reverse=True)


def _refresh_msys2_gcc() -> None:
    pacman = shutil.which("pacman")
    if not pacman:
        for candidate in (
            Path("C:/msys64/usr/bin/pacman.exe"),
            Path("C:/msys2/usr/bin/pacman.exe"),
            Path("C:/usr/bin/pacman.exe"),
        ):
            if candidate.is_file():
                pacman = str(candidate)
                break
    if not pacman:
        raise RuntimeError(
            "The available MinGW GCC is older than 15.2, and MSYS2 pacman was not found "
            "to update the MINGW64 toolchain."
        )

    print("Refreshing the MSYS2 MINGW64 toolchain because the preinstalled GCC is too old.")
    update = subprocess.run([pacman, "-Syu", "--noconfirm"], check=False)
    if update.returncode != 0:
        print("MSYS2 requested another update pass; retrying the full update.")
        subprocess.run([pacman, "-Syu", "--noconfirm"], check=True)
    subprocess.run(
        [pacman, "-S", "--needed", "--noconfirm", "mingw-w64-x86_64-gcc"],
        check=True,
    )


def gcc_path() -> str:
    if sys.platform == "darwin":
        for version in range(20, 10, -1):
            candidate = shutil.which(f"gcc-{version}")
            if candidate:
                return candidate
        brew_prefix = subprocess.check_output(
            ["brew", "--prefix", "gcc"], text=True
        ).strip()
        candidates = sorted(Path(brew_prefix, "bin").glob("gcc-*"), reverse=True)
        for candidate in candidates:
            if candidate.is_file() and os.access(candidate, os.X_OK):
                return str(candidate)
        raise RuntimeError("Homebrew GCC was installed, but no versioned gcc executable was found.")

    if sys.platform == "win32":
        candidates = _windows_gcc_candidates()
        compatible = [item for item in candidates if item[0] >= (15, 2)]
        if not compatible:
            _refresh_msys2_gcc()
            candidates = _windows_gcc_candidates()
            compatible = [item for item in candidates if item[0] >= (15, 2)]
        if not compatible:
            versions = ", ".join(f"{'.'.join(map(str, version))} ({path})" for version, path in candidates)
            raise RuntimeError(
                "Raylib 6.2's official MinGW archive requires the compatible GCC 15.2+ "
                f"toolchain. Available GCC candidates: {versions or 'none'}"
            )
        version, candidate = compatible[0]
        print(f"Selected compatible MinGW GCC {'.'.join(map(str, version))}: {candidate}")
        return candidate

    candidate = shutil.which("gcc")
    if not candidate:
        raise RuntimeError("GCC is required; no gcc executable was found on PATH.")
    return candidate

def select_asset() -> tuple[str, str, str]:
    system = platform.system()
    machine = platform.machine().lower()
    if system == "Linux":
        key = "linux-aarch64" if machine in {"aarch64", "arm64"} else "linux-x86_64"
    elif system == "Darwin":
        key = "macos"
    elif system == "Windows":
        # Both Windows ARM64 hosted labels use the x64 MinGW toolchain and
        # x64 Windows emulation. The official Raylib release has no MinGW ARM64
        # archive; its ARM64 archive is MSVC-only and must not be linked to GCC.
        key = "windows-x86_64"
        if "arm" in machine:
            print("Windows ARM64 host: using x64 MinGW GCC/Raylib under Windows x64 emulation.")
    else:
        raise RuntimeError(f"Unsupported operating system: {system}")
    return ASSETS[key]

def safe_extract(archive: Path, destination: Path) -> None:
    destination_resolved = destination.resolve()
    if zipfile.is_zipfile(archive):
        with zipfile.ZipFile(archive) as package:
            for item in package.infolist():
                target = (destination / item.filename).resolve()
                if destination_resolved not in target.parents and target != destination_resolved:
                    raise RuntimeError(f"Unsafe path in Raylib ZIP: {item.filename}")
            package.extractall(destination)
        return
    with tarfile.open(archive, "r:gz") as package:
        members = package.getmembers()
        for item in members:
            target = (destination / item.name).resolve()
            if destination_resolved not in target.parents and target != destination_resolved:
                raise RuntimeError(f"Unsafe path in Raylib archive: {item.name}")
        package.extractall(destination, members=members)

def install_raylib(temp_root: Path) -> Path:
    name, url, expected_sha256 = select_asset()
    download = temp_root / name
    print(f"Downloading official Raylib {RAYLIB_VERSION}: {name}", flush=True)
    urllib.request.urlretrieve(url, download)
    digest = hashlib.sha256(download.read_bytes()).hexdigest()
    if digest != expected_sha256:
        raise RuntimeError(f"Raylib archive checksum mismatch: expected {expected_sha256}, got {digest}")

    unpacked = temp_root / "raylib-package"
    unpacked.mkdir()
    safe_extract(download, unpacked)

    headers = sorted(unpacked.rglob("raylib.h"), key=lambda p: len(p.parts))
    libraries = sorted(unpacked.rglob("libraylib.a"), key=lambda p: len(p.parts))
    if not headers or not libraries:
        raise RuntimeError(f"{name} does not contain raylib.h and libraylib.a")
    header_dir = headers[0].parent
    library = libraries[0]

    destination = temp_root / "source" / "third_party" / "raylib"
    if destination.exists():
        shutil.rmtree(destination)
    destination.mkdir(parents=True)
    for item in header_dir.iterdir():
        if item.is_file():
            shutil.copy2(item, destination / item.name)
    shutil.copy2(library, destination / "libraylib.a")

    if sys.platform == "darwin":
        info = subprocess.check_output(["lipo", "-info", str(destination / "libraylib.a")], text=True)
        host_arch = platform.machine().lower()
        wanted = "arm64" if host_arch in {"arm64", "aarch64"} else "x86_64"
        if wanted not in info:
            raise RuntimeError(f"Raylib macOS archive lacks host architecture {wanted}: {info.strip()}")
        print(f"Raylib architectures: {info.strip()}")
    print(f"Raylib headers: {destination}")
    print(f"Raylib static library: {destination / 'libraylib.a'}")
    return destination

def prepare_source(temp_root: Path) -> Path:
    source = temp_root / "source"
    ignored = shutil.ignore_patterns(
        ".git", ".github", "build", "cmake-build-*", "__pycache__", "prep.bc"
    )
    shutil.copytree(ROOT, source, ignore=ignored)

    # ByteC's existing tests use Windows-style INCLUDE paths such as
    # ".\\STD\\math.bytec". On POSIX, backslashes are ordinary filename
    # characters, so provide temporary aliases in the disposable CI copy.
    # The test files and the real repository remain untouched.
    if os.name != "nt":
        for include_path, target_path in (
            (r".\\STD\\math.bytec", Path("std/math.bytec")),
            (r".\\STD\\random.bytec", Path("std/random.bytec")),
        ):
            target = source / target_path
            alias = source / include_path
            if target.is_file() and not alias.exists():
                try:
                    alias.symlink_to(target_path)
                except OSError:
                    shutil.copy2(target, alias)
    return source

def adapt_cmake(source: Path) -> None:
    cmake_file = source / "CMakeLists.txt"
    content = cmake_file.read_text(encoding="utf-8")
    # This warning option is not recognized by GCC (including Ubuntu's GCC).
    # Remove it only from the disposable CI copy; do not edit project CMake.
    content = re.sub(r"(?<!\\S)-Wanalyzer-fd-leak(?=\\s|$)", "", content)
    if sys.platform != "win32":
        for target in ("bpm", "bytec_uninstaller", "bytec_installer"):
            content = re.sub(
                rf"(?m)^target_compile_options\({target}\b[^\n]*\n",
                "",
                content,
            )

    link_block = re.compile(
        r"target_link_libraries\(ByteC PRIVATE\s+raylib\s+opengl32\s+gdi32\s+winmm\s*\)",
        re.MULTILINE,
    )
    if not link_block.search(content):
        raise RuntimeError("Could not find the expected ByteC Raylib link block in CMakeLists.txt.")

    if sys.platform == "win32":
        replacement = """target_link_libraries(ByteC PRIVATE
        raylib
        opengl32
        gdi32
        winmm
)"""
    elif sys.platform == "darwin":
        replacement = """target_link_libraries(ByteC PRIVATE
        raylib
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
        "-framework CoreAudio"
        "-framework CoreFoundation"
)"""
    else:
        replacement = """target_link_libraries(ByteC PRIVATE
        raylib
        GL
        m
        pthread
        dl
        rt
        X11
        asound
)"""
    content = link_block.sub(replacement, content, count=1)
    cmake_file.write_text(content, encoding="utf-8")

def main() -> int:
    compiler = gcc_path()
    print(f"Host: {platform.platform()} ({platform.machine()})")
    run([compiler, "--version"])
    run(["cmake", "--version"])

    with tempfile.TemporaryDirectory(prefix="bytec-ci-") as temporary:
        temp_root = Path(temporary)
        source = prepare_source(temp_root)
        install_raylib(temp_root)
        adapt_cmake(source)

        build = temp_root / "build"
        env = os.environ.copy()
        env["CC"] = compiler
        generator = "MinGW Makefiles" if sys.platform == "win32" else "Unix Makefiles"
        configure = [
            "cmake", "-S", str(source), "-B", str(build),
            "-G", generator,
            "-DCMAKE_BUILD_TYPE=Release",
            f"-DCMAKE_C_COMPILER={compiler}",
        ]
        if sys.platform == "win32":
            make = shutil.which("mingw32-make")
            if not make:
                raise RuntimeError("mingw32-make is required for the MinGW Makefiles generator.")
            configure.append(f"-DCMAKE_MAKE_PROGRAM={make}")
        run(configure, env=env)
        run(["cmake", "--build", str(build), "--target", "ByteC", "--parallel"], env=env)

        executable = build / ("ByteC.exe" if sys.platform == "win32" else "ByteC")
        if not executable.is_file():
            raise RuntimeError(f"Build succeeded but executable was not found: {executable}")
        run([sys.executable, str(source / "tests" / "run_tests.py"), str(executable)], cwd=source, env=env)

    print("ByteC cross-platform build and tests completed successfully.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
