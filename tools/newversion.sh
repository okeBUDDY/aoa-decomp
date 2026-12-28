#!/usr/bin/env bash
# Make the folder in which one build of the game is worked on (tools/version.py): build/v2.8.2 for 2.8.2.
# usage: tools/newversion.sh 2.8.2        LIBRARY=... as for tools/setup.sh; XAUDIO_SDK=... for another copy of xasdk328.zip
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
LIBRARY=${LIBRARY:-$(dirname "$ROOT")/library}
N=$1; DIR="$ROOT/build/v$N"
mkdir -p "$DIR/orig" "$ROOT/docs/versions/$N"
if [ -d "$DIR/docs" ] && [ ! -L "$DIR/docs" ]; then find "$DIR/docs" -type l -delete; rmdir "$DIR/docs"; fi      # it was a folder of links
ln -sfn ../../src "$DIR/src"; ln -sfn ../../tools "$DIR/tools"; ln -sfn "../../docs/versions/$N" "$DIR/docs"
for f in AoAClient.exe ActiveSkin.ocx; do
  [ -e "$DIR/orig/$f" ] || cp "$LIBRARY/games/ace-of-angels-$N/$f" "$DIR/orig/"
done
# The Xaudio SDK's headers and its C++ wrapper, which src/Xaudio/XaudioPlayer.cpp includes; they may not be copied into the repo (docs/XAUDIO.md)
if [ ! -e "$DIR/orig/xaudio/XaudioPlayer.cpp" ]; then
  python3 -I - "${XAUDIO_SDK:-$LIBRARY/toolchain/xaudio/xasdk328.zip}" "$DIR/orig/xaudio" <<'EOF'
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
echo "$N" > "$DIR/orig/version"
if [ "$(printf '%s\n' 2.9 "$N" | sort -V | head -1)" = 2.9 ]; then      # built with Service Pack 5; the others with the toolchain of tools/setup.sh
  TC=${VC6_DIR:-$HOME/vc6}
  [ -x "$TC/vc6sp5/bin/cl" ] || { mkdir -p "$TC"; tar xzf "$LIBRARY/toolchain/vc6sp5-ready/vc6sp5.tar.gz" -C "$TC"; }
  echo "Put its compiler in front: export PATH=$TC/vc6sp5/bin:\$PATH"
fi
echo "$DIR: run its scripts, for example build/v$N/tools/checkall.sh"
