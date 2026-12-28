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
if ! python3 -c 'import pefile, capstone' 2>/dev/null; then
  # Debian and Ubuntu refuse a plain pip install outside of an environment
  python3 -m pip install -q pefile capstone 2>/dev/null || python3 -m pip install -q --break-system-packages pefile capstone
fi
TC=${VC6_DIR:-$HOME/vc6}
if [ ! -x "$TC/vc6sp4/bin/cl" ]; then
  mkdir -p "$TC" && tar xzf "$LIBRARY/toolchain/vc6sp4-ready/vc6sp4.tar.gz" -C "$TC"
fi
# The Python programs stand in the folder ext beside the clone. For other places set RECCMP_VENV and
# CLANG_FORMAT_VENV, and leave them set: tools/reccmp_build.py and tools/layout.py read them too.
EXT="$(dirname "$ROOT")/ext"
# https://github.com/isledecomp/reccmp, in an environment of its own
REC=${RECCMP_VENV:-$EXT/reccmp-venv}
if [ ! -x "$REC/bin/reccmp-reccmp" ]; then
  mkdir -p "$(dirname "$REC")" && python3 -m venv "$REC" && "$REC/bin/pip" install -q reccmp==0.1.12
fi
# clang-format for tools/layout.py, in an environment of its own
CFV=${CLANG_FORMAT_VENV:-$EXT/cf-venv}
if [ ! -x "$CFV/bin/clang-format" ]; then
  mkdir -p "$(dirname "$CFV")" && python3 -m venv "$CFV" && "$CFV/bin/pip" install -q clang-format==23.1.8
fi
"$ROOT/tools/newversion.sh" 2.8.0
echo "c76236f5a60b63410fedb551e244b8ecec8a1f75  $ROOT/build/v2.8.0/orig/AoAClient.exe" | sha1sum -c -
echo "Now: export PATH=$TC/vc6sp4/bin:\$PATH"
