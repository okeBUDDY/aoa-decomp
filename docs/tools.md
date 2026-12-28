# Tools

What each script does, and the details of the three ways to compare: [check.py](#checkpy), [reccmp](#reccmp) and the [permuter](#permuter).
Every script says at its top how it is called.

| Path | What |
|---|---|
| `tools/check.py` | Compiles annotated files and checks every annotated function against the exe |
| `tools/checkall.sh` | Clean full check, one check.py per source file in parallel (about a minute); writes `build/check_full.log` and prints progress |
| `tools/check_refs.py` | Checks that calls and globals in matched functions go to the right addresses, which check.py masks (run after checkall.sh; `-a` includes data) |
| `tools/find_twin.py` | For matched functions that refer to the wrong thing: finds the copy in the exe whose references all fit (swapped addresses in `docs/versions/`) |
| `tools/reccmp_doubts.py` | Functions that match in check.py but not in reccmp; run it for a build that is not identical yet |
| `tools/strcheck.py`, `tools/check_data.py` | Compare the texts, numbers, jump tables and data that matched functions use; `checkall.sh` runs them |
| `tools/check_eh.py` | Compares the clean-up tables (states of the exception handling) of all matched functions, which nothing else does; `-v` prints both sides. `checkall.sh` runs it and writes `build/check_eh.log` |
| `tools/checkdefines.py` | Reports a `#define` name with several values, or one in a `.cpp` that repeats a header's; nothing else shows either. `checkall.sh` runs it and writes `build/checkdefines.log` |
| `tools/link.py` | Links all objects into `build/link/AoAClient.exe` as the original was, with the functions in the original's order (`tools/linkorder.py`, needs `build/check_full.log`; `--plain` leaves that out); `--strict` fails on missing or doubled symbols. From 2.9.2 on it also makes `wsock32.lib` in the old long format from service pack 5's: the tool stamp of those exes counts one import library in that format, and only as such does WSOCK32.dll take its place in the import tables. `tools/version.py` says which files go into `GfxCode.lib` and that service pack 4 compiled that library: the stamp counts 18 C++ objects of it, as many as the link takes from there. The originals took their DirectX ids from the `dxguid.lib` of the DirectX 9.0 SDK Update of 2003 (`toolchain/dxsdk9` in the folder `library`), which link.py puts in front of 7's. |
| `tools/exediff.py` | Compares that exe with the original, section by section |
| `tools/linkdata.py` | What still differs in the data of that exe: tables word by word, places of the variables without a start value, and the form of divisions (`x / 20.0f` or `x * 0.05f`) |
| `tools/callcheck.py` | Whether every call, every stored function address and every virtual table entry of the matching functions leads to the same function as in the original; `check.py` masks addresses and can't see that. Run it after each `tools/link.py` |
| `tools/samebytes.py` | Counts the bytes of that exe that equal the original at the same place, per section; `-l` lists what differs |
| `tools/newversion.sh 2.8.2` | Makes `build/v2.8.2`, the folder in which another build of the game (here 2.8.2) is worked on: run the same scripts through it, `build/v2.8.2/tools/checkall.sh` |
| `tools/shifts.py` | For another build: the open functions whose instructions are the exe's but for numbers, and which number changes (`0x348->0x34C`) stand in the most functions. Mostly members that moved, so a class put right settles many functions; `-s` prints the sums only |
| `tools/version.py` | Describes the builds: their code ranges, files, libraries and compiler, and how their differences are written (`#if AOA_VERSION >= AOA_2_8_2`) |
| `tools/versionfuncs.py` | Makes the function list of another build, like `docs/versions/2.8.2/functions.txt` |
| `tools/layout.py` | Puts the layout of `.clang-format` on the sources and keeps the line numbers of the asserts right |
| `tools/declrows.py` | After a change of shared headers: checks in all builds the files whose functions turn with the number of declarations (20 seconds) and puts the right `#include` row there where one turned (about 15 seconds per file); `-n` only reports, `--anew` also drops rows that are no longer needed |
| `tools/flipfix.py` | The same for one build, by moving a file's own `#include` rows; for the few cases that declrows.py doesn't settle |
| `tools/reccmp_build.py` | Builds the exe with debug information and runs reccmp on it (see reccmp below) |
| `tools/marks.py` | The form of the function marks in `src/`, and the reader that all tools use |
| `tools/progress.py` | Reads a full check log (`tools/check.py \| tee build/check_full.log`) and prints matched functions and bytes against all game code of the build (0x401000-0x56dcc0 in 2.8.0) |
| `tools/objdiff.py` | Diffs one obj symbol against an exe address (`-b` shows bytes) |
| `tools/disasm.py` | Disassembles the exe at an address |
| `tools/libmatch.py` | Finds statically linked library functions by masked signature |
| `tools/mfcords.py` | Maps MFC42.DLL ordinals (and the exe's MFC import thunks) to decorated names, from the toolchain's `mfc42.lib`. `docs/versions/2.8.0/import_thunks.json` is its output for the exe |
| `tools/make_lgn.py` | Writes a v13 `.lgn` player login file for any of the builds (and optionally `notify_state.dat`) for autologin. See `docs/AUTOLOGIN.md` |
| `tools/filemap.py` | Lists the `__FILE__` strings and the code that references them (a rough obj map) |
| `tools/vtable.py` | Prints an MFC class's vtable and message map |
| `tools/dec.sh` | Decompiles addresses with Ghidra, without changing the project. `GHIDRA` names Ghidra's folder, `GHIDRA_PROJ` the one that holds the project `AoA` |
| `tools/exeres.py` | Takes the pictures, the cursors and the data of the dialogs' ActiveX controls (with the skins) out of the original exe into `build/link/res`, where `src/AoAClientCode/AoAClient.rc` finds them. `tools/link.py` runs it and compiles that file with the VC6 `rc` |
| `tools/coff.py`, `tools/mslink.py` | Parts of others: reading objects, and the linker with Microsoft's qsort |
| `tools/ghidra/` | Scripts for Ghidra without its window: create the functions that its analysis misses, export the function list, decompile a list of addresses |
| `tools/setup.sh` | Sets up a new container: Wine, the toolchain, reccmp, clang-format and the folder of 2.8.0 |
| `tools/linkorder.py`, `tools/link_order.txt` | The order of the functions and of the source files for `link.py` |
| `tools/pdbmove.py` | Corrects places in the PDB for reccmp (see below) |
| `tools/perm_import.py`, `tools/perm_compile.py`, `tools/perm_norm.py` | Connect the [permuter](#permuter) |
| `tools/stlnames/` | The STL headers by their long names, for the include path |

## check.py

`tools/check.py [files]` compiles the files and compares every marked function with the exe. `-v` prints the difference of each function that doesn't match.
The exit code is 2 if a file failed to compile, 1 if something doesn't match, 0 otherwise. Calls, globals and strings are masked;
`check_refs.py`, `strcheck.py` and `check_data.py` compare them.

## reccmp

[reccmp](https://github.com/isledecomp/reccmp) compares our whole linked exe with the original. Install it with `tools/setup.sh`, which puts it into `ext/reccmp-venv` beside the clone (another place: `RECCMP_VENV`; the bare names below need its `bin` in `PATH`).

```bash
tools/checkall.sh                                   # first: gives the symbols of the unnamed marks
tools/reccmp_build.py                               # /Z7 build with a PDB, the totals, and build/reccmp/different.txt
tools/reccmp_build.py --verbose 0x4bd190            # the diff of one function
tools/reccmp_build.py --html report.html           # goes to build/reccmp
cd build/reccmp && reccmp-vtable --target AOA_2_8_0       # also reccmp-datacmp, reccmp-stackcmp, reccmp-roadmap, reccmp-decomplint
```

- The marks in `src/` have reccmp's form with the target `AOA_2_8_0`; all variants are at the top of `tools/marks.py`. `FUNCTION` without a name stands right above the function's text. In files with more than one `#line` row reccmp can't find a function by its line, so the symbol follows on the next line there.
- Each build is a target of its own in `reccmp-project.yml`: `AOA_2_8_0`, `AOA_2_8_2`, `AOA_2_9_2`, `AOA_2_11_1`. Run `build/v2.8.2/tools/reccmp_build.py` or `build/v2.9.2/tools/reccmp_build.py`; the results are in that folder's `build/reccmp`. The marks in `src/` have the addresses of 2.8.0, so for the other three the script writes the addresses from `docs/versions/` into `marks.csv`; only functions that 2.8.0 lacks have a mark with the build's name. Every function of 2.11.1 is in 2.9.2 too, so it has no marks of its own: `docs/versions/2.11.1/from-2.9.2.txt` gives the address for each mark of 2.9.2.
- The names come from a second link in `build/reccmp`, with `/Z7` and a PDB and the functions in the original's order. What reccmp compares is `build/link/AoAClient.exe` itself, which has no debug information, like the original: `tools/pdbmove.py` corrects the PDB's places in `.rdata`, where the debug link has a few bytes more (28 in 2.8.0). If the two links differ in the code, the exe of the debug link is compared and the script says so.
- `build/reccmp/marks.csv` is written by the script. It holds the addresses of library functions, vtables and global data, taken from the operands of the matched functions, and the names of folded functions. An address with two objects is listed in `build/reccmp/two_objects.txt`. Once our exe is the original byte for byte, every name of the PDB stands at the same address there, so nothing has to be concluded and also static functions and the libraries' data get their names.
- reccmp names the target of each operand and sees what the linker chose, so it finds more than `check.py`, which masks operands and looks at the objects. `check.py` stays the quick check for one file. A function counts as matched if `check.py` says so; what only reccmp calls different is a question of the link: another folded copy, another place, or a wrong name.
- All four builds are at 100% (every function paired, at the original's address and equal, class tables too). reccmp warns about an ambiguous match for the initialisers of global objects (`$E`), whose names are not unique; they pair in the order of their addresses.

## Permuter

[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) randomly rewrites a function's source (temporaries, statement order, expression shapes, loop forms and more) and keeps the versions whose compiled code is closer to the original. It isn't vendored here: clone it anywhere and point `PERMUTER` at it. The default is `ext/decomp-permuter` beside the clone. It needs `pycparser` and `toml` from pip and GNU `objdump`.

```sh
export PATH=$HOME/vc6/vc6sp4/bin:$PATH
tools/perm_import.py src/GfxCode/GfxWinMgr.cpp 0x4f1660        # writes permuter/<Class__Method>_<addr>/
python3 $PERMUTER/permuter.py permuter/CGfxWinMgr__D_CGfxWinMgr_4f1660 --debug --stack-diffs   # parse check + base score
python3 $PERMUTER/permuter.py permuter/CGfxWinMgr__D_CGfxWinMgr_4f1660 -j4 --stack-diffs --no-ignore-branch-targets --better-only
```

**Always pass `--stack-diffs`.** The permuter's x86 settings treat every `disp(%esi)` and `disp(%ebp)` as a stack slot and ignore those offsets unless this flag is set. Without it, a function that loads two members in the wrong order scores 0.

**Also pass `--no-ignore-branch-targets`.** By default the permuter replaces every branch target with `<target>`, so a function that differs only in where a jump lands (a VC6 tail merge) scores 0. With the flag each wrong target costs 1. Matched functions still score 0 with it.

Improvements land in `permuter/<dir>/output-<score>-<n>/source.c`, which is C++ despite the name. Copy the function body back into the real file, keeping the repo's conventions, and confirm with `tools/check.py`. A score of 0 means the instruction text matches, not necessarily the bytes; check.py has the final say. `permuter/` is git-ignored.

How the pieces fit:
- **`tools/perm_import.py`** turns one annotated C++ function into the permuter's C-only input (`base.c`). The file's text before and after the function is passed through as `#pragma _permuter b64literal` lines that pycparser never sees. The C++ header becomes `PERM_IGNORE(real header {) PERM_PRETEND(Class__Method(params) {)`. The opening brace has to sit inside both, so that PERM_PRETEND's closing pragma lands inside the body where pycparser accepts it. In the body:
  - `A::B` becomes `A__B` (and `::B` becomes `G__B`), with `#define`s for them in the hidden prelude;
  - type names used in declarations and casts get `PERM_PRETEND` typedefs;
  - `#line N` becomes a b64literal pragma, so assert line immediates stay right however the body is reformatted;
  - one-line statements with new/delete, templates, references, constructor-style declarations or C++ casts are `PERM_IGNORE`d.

  If `--debug` still reports a syntax error, fix `base.c` by hand with the same tools.
- **`compile.sh` → `tools/perm_compile.py`** compiles a candidate as the original file name, with that file's `// FLAGS:` and the include paths check.py uses. It then cuts out the function by its mangled symbol (recorded at import), normalises it and wraps it as an ELF i386 object (`objcopy -I binary`), because the permuter only reads ELF.
- **`tools/perm_norm.py`** normalises both sides the same way, and `target.o` is the original's bytes after the same normalisation:
  - relocated fields are zeroed: COFF relocations on our side, and on the original's side imm32/disp32 operands whose value lies inside the image, since the exe has no `.reloc`;
  - out-of-function rel32 jumps and all call displacements are zeroed;
  - switch tables after the code are zeroed through their `jmp`;
  - padding is dropped;
  - the original's extent is Ghidra's size extended over any switch table.

  When this was made, it agreed with check.py on 733 of 737 functions; the other 4 had a wrong size in `docs/versions/2.8.0/functions.txt`.

Limits: the permuter only edits the parsed body, so changes to headers, inline helpers or other functions are still manual. Statements wrapped in `PERM_IGNORE` stay where they are. A run takes about 1,000 candidates a minute with `-j4`.
