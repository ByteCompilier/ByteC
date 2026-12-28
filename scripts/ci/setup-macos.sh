#!/usr/bin/env bash
set -euo pipefail

if [[ "$(uname -s)" != "Darwin" ]]; then
    echo "setup-macos.sh must run on macOS." >&2
    exit 2
fi

brew install gcc
python3 -m pip install --upgrade "cmake>=4.3,<5"

GCC_PREFIX="$(brew --prefix gcc)"
GCC_VERSION="$(brew list --versions gcc | awk '{print $2}' | cut -d. -f1)"
GCC_PATH="$GCC_PREFIX/bin/gcc-$GCC_VERSION"

if [[ ! -x "$GCC_PATH" ]]; then
    echo "Homebrew GCC executable not found: $GCC_PATH" >&2
    exit 1
fi

echo "BYTEC_GCC=$GCC_PATH" >> "$GITHUB_ENV"
echo "BYTEC_MAKE=$(command -v make)" >> "$GITHUB_ENV"

"$GCC_PATH" --version
cmake --version
