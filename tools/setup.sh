#!/usr/bin/env bash
# One-time setup of a fresh Linux container for building/checking the decomp.
# Needs the game, the toolchain and the SDKs in the folder library beside the clone, or in the one that LIBRARY names (README.md).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
LIBRARY=${LIBRARY:-$(dirname "$ROOT")/library}
if ! command -v wine >/dev/null; then
  sudo=; [ "$(id -u)" = 0 ] || sudo=sudo
  $sudo dpkg --add-architecture i386
  $sudo apt-get update -qq
  DEBIAN_FRONTEND=noninteractive $sudo apt-get install -y -qq wine wine32:i386
fi
python3 -c 'import pefile, capstone' 2>/dev/null || pip install -q pefile capstone
TC=${VC6_DIR:-$HOME/vc6}
if [ ! -x "$TC/vc6sp4/bin/cl" ]; then
  mkdir -p "$TC" && tar xzf "$LIBRARY/toolchain/vc6sp4-ready/vc6sp4.tar.gz" -C "$TC"
fi
mkdir -p "$ROOT/orig"
cp -n "$LIBRARY/games/ace-of-angels-2.8.0/AoAClient.exe" "$ROOT/orig/" || true
cp -n "$LIBRARY/games/ace-of-angels-2.8.0/ActiveSkin.ocx" "$ROOT/orig/" || true
echo "c76236f5a60b63410fedb551e244b8ecec8a1f75  $ROOT/orig/AoAClient.exe" | sha1sum -c -
echo "Now: export PATH=$TC/vc6sp4/bin:\$PATH"
