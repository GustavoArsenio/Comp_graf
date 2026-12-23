#!/bin/bash
# Legacy build wrapper - now calls canonical i686 build script
# Use scripts/build-windows-i686.sh for the authoritative build

set -e

echo "======================================"
echo "Build teste - Windows i686"
echo "======================================"

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "$SCRIPT_DIR/../.." && pwd)"

# Call canonical build script
bash "$REPO_ROOT/scripts/build-windows-i686.sh" \
    "$SCRIPT_DIR/main.cpp" \
    "$REPO_ROOT/build/windows-i686/teste.exe"

echo "Build complete: build/windows-i686/teste.exe"
