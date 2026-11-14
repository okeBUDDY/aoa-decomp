#!/usr/bin/env bash
# Decompile addresses with Ghidra (read-only copy of the project): dec.sh ADDR[,ADDR...] OUT
G=${GHIDRA:-$HOME/ghidra_11.4.2_PUBLIC}
P=${GHIDRA_PROJ:-$HOME/ghidra_proj2}
# OUT must be a real file name: a bare hex address there (a common slip) used
# to leave stray files like "404d20" in the repo root.
if [ -z "$2" ] || [[ "$2" =~ ^(0x)?[0-9a-fA-F]+$ ]]; then
  echo "usage: dec.sh ADDR[,ADDR...] OUT  (OUT is a file name, e.g. scratch/dec.c)" >&2; exit 2
fi
"$G/support/analyzeHeadless" "$P" AoA -process AoAClient.exe -noanalysis -readOnly \
  -scriptPath "$(dirname "$0")/ghidra" -postScript Decompile.java "$1" "$(readlink -f "$2")" > /tmp/dec.log 2>&1
