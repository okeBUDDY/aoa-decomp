#!/usr/bin/env bash
# Clean full check with one check.py per source file, JOBS at a time (default: CPU count).
# Writes build/check_full.log, then prints compile errors and tools/progress.py.
# usage: tools/checkall.sh        KEEP_OBJ=1 tools/checkall.sh reuses build/obj
set -euo pipefail
unset TMPDIR
command -v cl >/dev/null || { echo "cl not found: put the toolchain bin directory on PATH (see tools/setup.sh)" >&2; exit 1; }
cd "$(dirname "$0")/.."
[ -n "${KEEP_OBJ:-}" ] || rm -rf build/obj
rm -rf build/checkparts; mkdir -p build/checkparts
find src -name '*.cpp' | sort | xargs -P "${JOBS:-$(nproc)}" -I{} sh -c \
  'python3 tools/check.py "$1" > "build/checkparts/$(echo "$1" | tr / _).log" 2>&1 || true' _ {}
cat build/checkparts/*.log > build/check_full.log
grep -E '^ERR|error C|Traceback' build/check_full.log || true
python3 tools/progress.py
if grep -q Traceback build/check_full.log; then echo 'check.py crashed on some files' >&2; exit 1; fi
