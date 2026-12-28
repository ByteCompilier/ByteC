#!/usr/bin/env bash
set -euo pipefail

if [[ "$(uname -s)" != "Linux" ]]; then
    echo "setup-linux.sh must run on Linux." >&2
    exit 2
fi

export DEBIAN_FRONTEND=noninteractive
sudo apt-get update
sudo apt-get install -y --no-install-recommends \
    gcc \
    make \
    pkg-config \
    libasound2-dev \
    libgl1-mesa-dev \
    libglu1-mesa-dev \
    libx11-dev \
    libxrandr-dev \
    libxi-dev \
    libxcursor-dev \
    libxinerama-dev \
    libxkbcommon-dev \
    libwayland-dev

python -m pip install --upgrade "cmake>=4.3,<5"

echo "BYTEC_GCC=$(command -v gcc)" >> "$GITHUB_ENV"
echo "BYTEC_MAKE=$(command -v make)" >> "$GITHUB_ENV"

gcc --version
cmake --version
