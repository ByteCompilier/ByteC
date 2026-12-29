#!/usr/bin/env python3
"""Build and test ByteC using only the toolchain prepared for the host OS.

All downloaded files and temporary CMake compatibility adjustments live in a
temporary copy. This script never installs packages and never edits the
checked-out repository.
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
from pathlib import Path, PurePosixPath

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


def run(command: list[str], *, cwd: Path | None = None,
        env: dict[str, str] | None = None) -> None:
    print("+", subprocess.list2cmdline(command), flush=True)
    subprocess.run(command, cwd=cwd, env=env, check=True)


def require_file_from_env(name: str, fallback: str | None = None) -> str:
    value = os.environ.get(name) or fallback
    if not value:
        raise RuntimeError(f"{name} is not set. Run the setup script for this operating system first.")
    path = shutil.which(value) if not Path(value).is_absolute() else value
    if not path or not Path(path).is_file():
        raise RuntimeError(f"{name} points to a missing executable: {value}")
    return str(Path(path).resolve())


def select_toolchain() -> tuple[str, str | None, dict[str, str]]:
    system = platform.system()
    env = os.environ.copy()
    compiler = require_file_from_env("BYTEC_GCC", "gcc")

    if system == "Windows":
        make = require_file_from_env("BYTEC_MAKE")
        mingw_bin = str(Path(compiler).parent)
        # Ensure gcc.exe, mingw32-make.exe and MinGW runtime DLLs all come
        # from the exact same MINGW64 installation.
        env["PATH"] = mingw_bin + os.pathsep + env.get("PATH", "")
        if Path(make).parent.resolve() != Path(compiler).parent.resolve():
            raise RuntimeError(
                "The MinGW compiler and make must come from the same MINGW64 directory: "
                f"GCC={compiler}, make={make}"
            )
        if "mingw" not in subprocess.check_output(
            [compiler, "-dumpmachine"], text=True
        ).lower():
            raise RuntimeError(f"BYTEC_GCC is not a MinGW cross compiler: {compiler}")
        return compiler, make, env

    if system == "Darwin":
        if "gcc-" not in Path(compiler).name:
            raise RuntimeError(
                f"macOS must use Homebrew GCC, not Apple's Clang: {compiler}"
            )
    elif system == "Linux":
        if "gcc" not in Path(compiler).name:
            raise RuntimeError(f"Linux must use GCC: {compiler}")
    else:
        raise RuntimeError(f"Unsupported operating system: {system}")

    make = os.environ.get("BYTEC_MAKE") or shutil.which("make")
    if not make:
        raise RuntimeError("GNU make is required but was not found.")
    return compiler, str(Path(make).resolve()), env


def select_asset() -> tuple[str, str, str]:
    system = platform.system()
    machine = platform.machine().lower()
    if system == "Linux":
        key = "linux-aarch64" if machine in {"aarch64", "arm64"} else "linux-x86_64"
    elif system == "Darwin":
        key = "macos"
    elif system == "Windows":
        # Windows ARM hosted runners execute x64 MinGW binaries using the
        # operating system's x64 emulation. Raylib's ARM64 package is MSVC-only.
        key = "windows-x86_64"
        if "arm" in machine:
            print("Windows ARM64 host: using x64 MinGW/Raylib under x64 emulation.")
    else:
        raise RuntimeError(f"Unsupported operating system: {system}")
    return ASSETS[key]


def safe_extract(archive: Path, destination: Path) -> None:
    root = destination.resolve()
    if zipfile.is_zipfile(archive):
        with zipfile.ZipFile(archive) as package:
            for item in package.infolist():
                target = (destination / item.filename).resolve()
                if root not in target.parents and target != root:
                    raise RuntimeError(f"Unsafe path in Raylib ZIP: {item.filename}")
            package.extractall(destination)
        return

    with tarfile.open(archive, "r:gz") as package:
        members = package.getmembers()
        for item in members:
            target = (destination / item.name).resolve()
            if root not in target.parents and target != root:
                raise RuntimeError(f"Unsafe path in Raylib archive: {item.name}")
        package.extractall(destination, members=members)


def install_raylib(temp_root: Path, source: Path) -> None:
    name, url, expected_sha256 = select_asset()
    download = temp_root / name
    print(f"Downloading official Raylib {RAYLIB_VERSION}: {name}", flush=True)
    urllib.request.urlretrieve(url, download)

    digest = hashlib.sha256(download.read_bytes()).hexdigest()
    if digest != expected_sha256:
        raise RuntimeError(
            f"Raylib archive checksum mismatch: expected {expected_sha256}, got {digest}"
        )

    unpacked = temp_root / "raylib-package"
    unpacked.mkdir()
    safe_extract(download, unpacked)

    headers = sorted(unpacked.rglob("raylib.h"), key=lambda p: len(p.parts))
    libraries = sorted(unpacked.rglob("libraylib.a"), key=lambda p: len(p.parts))
    if not headers or not libraries:
        raise RuntimeError(f"{name} does not contain raylib.h and libraylib.a")

    destination = source / "third_party" / "raylib"
    if destination.exists():
        shutil.rmtree(destination)
    destination.mkdir(parents=True)
    for item in headers[0].parent.iterdir():
        if item.is_file():
            shutil.copy2(item, destination / item.name)
    shutil.copy2(libraries[0], destination / "libraylib.a")

    if platform.system() == "Darwin":
        info = subprocess.check_output(
            ["lipo", "-info", str(destination / "libraylib.a")], text=True
        )
        machine = platform.machine().lower()
        expected_arch = "arm64" if machine in {"arm64", "aarch64"} else "x86_64"
        if expected_arch not in info:
            raise RuntimeError(
                f"Raylib macOS archive lacks {expected_arch}: {info.strip()}"
            )
        print(f"Raylib architectures: {info.strip()}")

    print(f"Raylib library installed in temporary source: {destination}")


def resolve_case_insensitive(root: Path, include_name: str) -> Path | None:
    """Resolve a Windows-style, case-insensitive include path on POSIX."""
    normalized = include_name.replace("\\", "/")
    parts = PurePosixPath(normalized).parts
    current = root

    for part in parts:
        if part in {"", ".", "/"}:
            continue
        if part == "..":
            current = current.parent
            continue

        exact = current / part
        if exact.exists():
            current = exact
            continue

        if not current.is_dir():
            return None
        matches = [
            child for child in current.iterdir()
            if child.name.casefold() == part.casefold()
        ]
        if len(matches) != 1:
            return None
        current = matches[0]

    return current if current.is_file() else None


def prepare_posix_include_aliases(source: Path) -> None:
    """Reproduce Win32 path behavior for existing INCLUDE statements.

    The preprocessor formats five argument slots, leaving four trailing
    spaces after a one-argument INCLUDE path. Win32 ignores trailing spaces in
    file names; POSIX does not. Temporary aliases preserve the original
    source/test files while making those exact paths openable on Linux/macOS.
    """
    if os.name == "nt":
        return

    include_pattern = re.compile(r"^\s*INCLUDE\s+(\S+)", re.IGNORECASE)
    aliases: set[str] = set()

    for test_file in (source / "tests").rglob("*.bytec"):
        try:
            lines = test_file.read_text(encoding="utf-8").splitlines()
        except (OSError, UnicodeError):
            continue

        for line in lines:
            match = include_pattern.match(line)
            if not match:
                continue
            include_name = match.group(1)
            if include_name in aliases:
                continue
            aliases.add(include_name)

            target = resolve_case_insensitive(source, include_name)
            if target is None:
                print(f"WARNING: INCLUDE target not found in temporary tree: {include_name}")
                continue

            # preprocessor.c builds: arg1 + ' ' + arg2 + ' ' + arg3 +
            # ' ' + arg4 + ' ' + garbage. With one argument this is 4 spaces.
            alias = source / (include_name + "    ")
            if alias.exists():
                continue
            try:
                alias.symlink_to(target)
            except OSError:
                shutil.copy2(target, alias)


def adapt_cmake(source: Path) -> None:
    cmake_file = source / "CMakeLists.txt"
    content = cmake_file.read_text(encoding="utf-8")

    if os.name != "nt":
        # strdup is POSIX, not ISO C11. Expose its declaration in the
        # temporary build without changing the project's C11 source files.
        project_line = "project(ByteC C)"
        if project_line not in content:
            raise RuntimeError("Could not find project(ByteC C) in CMakeLists.txt.")
        content = content.replace(
            project_line,
            project_line + "\nadd_compile_definitions(_POSIX_C_SOURCE=200809L)",
            1,
        )

        # GCC 11 (Ubuntu 22.04) does not recognize this newer analyzer flag.
        # Remove the exact option only from this disposable CMake copy.
        content = re.sub(
            r"(?<!\S)-Wanalyzer-fd-leak(?=\s|\)|$)",
            "",
            content,
        )

        # These executable targets are Windows-only in the real CMake file.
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
        raise RuntimeError("Could not find the expected ByteC Raylib link block.")

    system = platform.system()
    if system == "Windows":
        replacement = """target_link_libraries(ByteC PRIVATE
        raylib
        opengl32
        gdi32
        winmm
)"""
    elif system == "Darwin":
        replacement = """target_link_libraries(ByteC PRIVATE
        raylib
        "-framework OpenGL"
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
        "-framework CoreAudio"
        "-framework CoreFoundation"
        "-framework QuartzCore"
)"""
    elif system == "Linux":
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
    else:
        raise RuntimeError(f"Unsupported operating system: {system}")

    content = link_block.sub(replacement, content, count=1)
    cmake_file.write_text(content, encoding="utf-8")


def main() -> int:
    compiler, make, env = select_toolchain()
    print(f"Host: {platform.platform()} ({platform.machine()})")
    print(f"Selected GCC: {compiler}")
    print(f"Selected make: {make}")
    run([compiler, "--version"], env=env)
    run(["cmake", "--version"], env=env)

    with tempfile.TemporaryDirectory(prefix="bytec-ci-") as temporary:
        temp_root = Path(temporary)
        source = temp_root / "source"
        shutil.copytree(
            ROOT,
            source,
            ignore=shutil.ignore_patterns(
                ".git", ".github", "build", "cmake-build-*",
                "__pycache__", "prep.bc",
            ),
        )

        install_raylib(temp_root, source)
        prepare_posix_include_aliases(source)
        adapt_cmake(source)

        build = temp_root / "build"
        env["CC"] = compiler
        generator = "MinGW Makefiles" if platform.system() == "Windows" else "Unix Makefiles"
        configure = [
            "cmake", "-S", str(source), "-B", str(build),
            "-G", generator,
            "-DCMAKE_BUILD_TYPE=Release",
            f"-DCMAKE_C_COMPILER={compiler}",
            f"-DCMAKE_MAKE_PROGRAM={make}",
        ]
        run(configure, env=env)
        run(
            ["cmake", "--build", str(build), "--target", "ByteC", "--parallel"],
            env=env,
        )

        executable = build / ("ByteC.exe" if os.name == "nt" else "ByteC")
        if not executable.is_file():
            raise RuntimeError(f"Build succeeded but executable was not found: {executable}")

        run(
            [sys.executable, str(source / "tests" / "run_tests.py"), str(executable)],
            cwd=source,
            env=env,
        )

    print("ByteC cross-platform build and tests completed successfully.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
