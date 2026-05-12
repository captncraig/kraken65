#!/bin/sh
# Launch KSP with the PTY ioctl shim preloaded.
# Bypasses Steam (signed launcher would strip DYLD_*).

set -e

DIR="$(cd "$(dirname "$0")" && pwd)"
SHIM="$DIR/pty_shim.dylib"
KSP="/Users/craig.peterson/Library/Application Support/Steam/steamapps/common/Kerbal Space Program/KSP.app/Contents/MacOS/KSP"

if [ ! -f "$SHIM" ]; then
    echo "Building shim..."
    (cd "$DIR" && make)
fi

exec env DYLD_INSERT_LIBRARIES="$SHIM" "$KSP"
