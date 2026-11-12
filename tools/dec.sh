#!/usr/bin/env bash
# Decompile addresses with Ghidra (read-only copy of the project): dec.sh ADDR[,ADDR...] OUT
G=${GHIDRA:-$HOME/ghidra_11.4.2_PUBLIC}
P=${GHIDRA_PROJ:-$HOME/ghidra_proj2}
"$G/support/analyzeHeadless" "$P" AoA -process AoAClient.exe -noanalysis -readOnly \
  -scriptPath "$(dirname "$0")/ghidra" -postScript Decompile.java "$1" "$(readlink -f "$2")" > /tmp/dec.log 2>&1
