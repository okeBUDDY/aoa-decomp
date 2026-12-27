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
# https://github.com/isledecomp/reccmp, in an environment of its own (tools/reccmp_build.py looks there)
REC=${RECCMP_VENV:-$(dirname "$ROOT")/ext/reccmp-venv}     # elsewhere: also set RECCMP to its bin folder
if [ ! -x "$REC/bin/reccmp-reccmp" ]; then
  mkdir -p "$(dirname "$REC")" && python3 -m venv "$REC" && "$REC/bin/pip" install -q reccmp==0.1.12
fi
# clang-format for tools/layout.py, in an environment of its own
CFV=${CLANG_FORMAT_VENV:-$(dirname "$ROOT")/ext/cf-venv}   # elsewhere: also set CLANG_FORMAT to its bin/clang-format
if [ ! -x "$CFV/bin/clang-format" ]; then
  mkdir -p "$(dirname "$CFV")" && python3 -m venv "$CFV" && "$CFV/bin/pip" install -q clang-format==23.1.8
fi
mkdir -p "$ROOT/orig"
cp -n "$LIBRARY/games/ace-of-angels-2.8.0/AoAClient.exe" "$ROOT/orig/" || true
cp -n "$LIBRARY/games/ace-of-angels-2.8.0/ActiveSkin.ocx" "$ROOT/orig/" || true
# The Xaudio SDK's headers and its C++ wrapper, which src/Xaudio/XaudioPlayer.cpp includes; they may not be copied into the repo (docs/XAUDIO.md)
if [ ! -e "$ROOT/orig/xaudio/XaudioPlayer.cpp" ]; then
  python3 -I - "${XAUDIO_SDK:-$LIBRARY/toolchain/xaudio/xasdk328.zip}" "$ROOT/orig/xaudio" <<'EOF'
import os, sys, zipfile
sdk, folder = sys.argv[1:]
os.makedirs(folder, exist_ok=True)
with zipfile.ZipFile(sdk) as z:
    for name in z.namelist():
        where, file = os.path.split(name)
        if file and where in ('xasdk-3.2.8/include', 'xasdk-3.2.8/lib/cpp'):
            with open(os.path.join(folder, file), 'wb') as f: f.write(z.read(name))
EOF
fi
echo "c76236f5a60b63410fedb551e244b8ecec8a1f75  $ROOT/orig/AoAClient.exe" | sha1sum -c -
echo "Now: export PATH=$TC/vc6sp4/bin:\$PATH"
