#!/usr/bin/env bash
# Clean full check with one check.py per source file, JOBS at a time (default: CPU count).
# Writes build/check_full.log, then prints compile errors and tools/progress.py.
# A cl.exe that died under Wine can hang: such a file is stopped after 240 s and tried once more.
# usage: tools/checkall.sh        NO_KEPT=1 compiles everything, also what has the same code and headers as before; KEEP_OBJ=1 tools/checkall.sh reuses build/obj
set -euo pipefail
unset TMPDIR
command -v cl >/dev/null || { echo "cl not found: put the toolchain bin directory on PATH (see tools/setup.sh)" >&2; exit 1; }
cd "$(dirname "$0")/.."
[ -e orig/version ] || cd build/v2.8.0      # run from the repo itself
[ -n "${KEEP_OBJ:-}" ] || rm -rf build/obj
# Without a running wineserver each cl starts one of its own, which takes over two seconds. This one ends by itself.
(. "$(dirname "$(readlink -f "$(command -v cl)")")/../env.sh"; wineserver -p60; wine cmd /c exit) >/dev/null 2>&1 || true
find build/kept -name "*.obj" -mtime +3 -delete 2>/dev/null || true      # objects that tools/check.py keeps for the next time (NO_KEPT=1: compile all)
rm -rf build/checkparts; mkdir -p build/checkparts
# Files that #import a type library all write the same ActiveSkin.tlh/.tli, so they run one after another, as one job.
imp=$(grep -RlE '#include ".*ActiveSkin\.h"|^#import' src | grep -v '/ActiveSkin\.h$' | sort)
if grep -qv '\.cpp$' <<<"$imp"; then echo "a header includes ActiveSkin.h: checkall.sh can't tell which files import it" >&2; exit 1; fi
{ tr '\n' ' ' <<<"$imp"; echo; find -L src -name '*.cpp' | sort | grep -vxF "$imp"; } | xargs -P "${JOBS:-$(nproc)}" -d '\n' -I{} sh -c \
  'for f in $1; do for try in 1 2; do timeout -k 5 240 python3 tools/check.py "$f" > "build/checkparts/$(echo "$f" | tr / _).log" 2>&1; [ $? -ge 124 ] || break; done; done; true' _ {}
cat build/checkparts/*.log > build/check_full.log
grep -E '^ERR|error C|Traceback' build/check_full.log || true
for l in build/checkparts/*.log; do grep -q 'annotated functions match' "$l" || echo "no result: $l"; done
python3 tools/progress.py
# These four only read the objects, so they run side by side; each prints the last line of its log.
python3 tools/strcheck.py > build/strcheck.log & strcheck=$!                       # texts and numbers, which check.py masks
python3 tools/check_data.py -v > build/check_data.log & data=$!                    # jump tables, initialised data and vtables
python3 tools/check_eh.py -v > build/check_eh.log & eh=$!                          # clean-up tables
python3 tools/checkdefines.py > build/checkdefines.log & defines=$!                # names of constants with two meanings
failed=; wait $strcheck || failed=strcheck; wait $data || failed="$failed check_data"; wait $eh || true; wait $defines || true
for l in strcheck check_data check_eh checkdefines; do tail -1 build/$l.log; done
[ -z "$failed" ] || { echo "stopped with an error: $failed" >&2; exit 1; }
if grep -q Traceback build/check_full.log; then echo 'check.py crashed on some files' >&2; exit 1; fi
