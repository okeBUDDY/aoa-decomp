# AoAClient decomp

This is a byte-matching decompilation of `AoAClient.exe` from Ace of Angels 2.8.0, linked 2002-01-03 (SHA-1 `c76236f5a60b63410fedb551e244b8ecec8a1f75`).

The goal is C++ source that, when compiled with the original toolchain, produces the same machine code as the shipped binary, one function at a time.

## Toolchain

The binary was built with **Visual C++ 6.0 SP4** (cl 12.00.8804 / c2 12.00.8799, no Processor Pack) and MFC 4.2 as a shared DLL. It links DirectX 7 import libs. `tools/setup.sh` unpacks a copy of it that runs under Wine. That copy, the game and the SDKs are not in this repo; they belong in the folder `library` beside the clone, or in the one that `LIBRARY` names.

To set up a container, run:

```sh
tools/setup.sh                       # installs wine, pefile, capstone; extracts toolchain; copies the exe to orig/
export PATH=$HOME/vc6/vc6sp4/bin:$PATH
```

### Compiler flags (confirmed by matching)

```
/nologo /c /MD /W3 /GX /O2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
```

`/O2` implies `/Gy`, so each function is its own COMDAT padded to 16 bytes with `nop`s, which is what the exe shows. A file can override the flags with a `// FLAGS: ...` line near its top.

## Layout

| Path | What |
|---|---|
| `src/` | Recovered source. It mirrors the original `Src\` tree: `AoAClientCode`, `AoAIncludeCode`, `DirectXCode`, `GfxCode`, `UtilCode`, … |
| `tools/check.py` | Compiles annotated files and checks every annotated function against the exe |
| `tools/checkall.sh` | Clean full check, one check.py per source file in parallel (about 20 s); writes `build/check_full.log` and prints progress |
| `tools/check_refs.py` | Checks that calls and globals in matched functions go to the right addresses, which check.py masks (run after checkall.sh; `-a` includes data) |
| `tools/reccmp_build.py` | Builds the exe with debug information and runs reccmp on it (see reccmp below) |
| `tools/marks.py` | The form of the function marks in `src/`, and the reader that all tools use |
| `tools/progress.py` | Reads a full check log (`tools/check.py \| tee build/check_full.log`) and prints matched functions and bytes against all game code (0x401000-0x56dcc0) |
| `tools/objdiff.py` | Diffs one obj symbol against an exe address (`-b` shows bytes) |
| `tools/disasm.py` | Disassembles the exe at an address |
| `tools/libmatch.py` | Finds statically linked library functions by masked signature |
| `tools/mfcords.py` | Maps MFC42.DLL ordinals (and the exe's MFC import thunks) to decorated names, from the toolchain's `mfc42.lib`. `docs/versions/2.8.0/import_thunks.json` is its output for the exe |
| `tools/make_lgn.py` | Writes a v13 `.lgn` player login file (and optionally `notify_state.dat`) for autologin. See `docs/AUTOLOGIN.md` |
| `tools/filemap.py` | Lists the `__FILE__` strings and the code that references them (a rough obj map) |
| `tools/ghidra/` | Headless Ghidra scripts (export the function list, batch decompile) |
| `docs/AUTOLOGIN.md` | Fast client start: autologin triggers, `.lgn` byte format, prefs record, `params.aoa` |
| `docs/versions/2.8.0/functions.txt` | Ghidra function list (address, size, name) |
| `docs/versions/2.8.0/source_files.txt` | Map from source file to address |
| `docs/versions/2.8.0/library_functions.txt` | CRT, MFC and comsupp functions found by signature |

## reccmp

[reccmp](https://github.com/isledecomp/reccmp) compares our whole linked exe with the original. Install it with `tools/setup.sh`, or by hand with `python3 -m venv ../ext/reccmp-venv && ../ext/reccmp-venv/bin/pip install reccmp==0.1.12` (`RECCMP=` names another folder with its programs).

```bash
tools/checkall.sh                                   # first: gives the symbols of the unnamed marks
tools/reccmp_build.py                               # /Z7 build with a PDB, the totals, and build/reccmp/different.txt
tools/reccmp_build.py --verbose 0x4bd190            # the diff of one function
tools/reccmp_build.py --html report.html           # goes to build/reccmp
cd build/reccmp && reccmp-vtable --target AOA_2_8_0       # also reccmp-datacmp, reccmp-stackcmp, reccmp-roadmap, reccmp-decomplint
```

- The marks in `src/` have reccmp's form with the target `AOA_2_8_0`; all variants are at the top of `tools/marks.py`. `FUNCTION` without a name stands right above the function's text. In files with more than one `#line` row reccmp can't find a function by its line, so the symbol follows on the next line there.
- The debug build is a second one in `build/reccmp`. `/Z7` changes no function's code (all compared), but the order of the functions in 11 files, so `tools/exediff.py` goes on with `build/link`.
- `build/reccmp/marks.csv` is written by the script. It holds the addresses of library functions, vtables and global data, taken from the operands of the matched functions, and the names of folded functions. An address with two objects is listed in `build/reccmp/two_objects.txt`.
- reccmp names the target of each operand and sees what the linker chose, so it finds more than `check.py`, which masks operands and looks at the objects. `check.py` stays the quick check for one file. A function counts as matched if `check.py` says so; what only reccmp calls different is a question of the link: another folded copy, another place, or a wrong name.
- 63 initialisers of global objects (`SYNTHETIC` with `$E`) count as missing in reccmp, because their names are not unique. `check.py` compares them.

## Code rules

- No raw addresses or raw offsets in code (comments may hold them); use structures and classes. Offsets are fine where a real buffer is read or written.
- Name things after what they do, and constants after what the value is for. No name that only repeats the number.
- The exe has no symbols. A name that no comment traces to an assert, a log text or another source in the exe is ours; `docs/our-names.md` lists them. Don't mark them in the code.
- Unsigned numbers end in `u`; hexadecimal digits are uppercase; replace magic numbers with named constants where possible.
- Exception: the argument of `AOA_ASSERT` (and `ADD_FLAG`) is stored as text in the exe, so it stays exactly as the original wrote it. `tools/strcheck.py` shows a change there; `check.py` doesn't.
- Layout is `.clang-format`. Run `python3 tools/layout.py` before each commit: it formats, sorts includes and sets the `#line` rows of the asserts. Where the include order decides the code, the block stands between `// clang-format off` and `// clang-format on`, with the reason.

## Workflow

1. Annotate each function with the address it should match:
   ```cpp
   // FUNCTION: AOA_2_8_0 0x4b92c0
   unsigned int CKeyInfo::IsHatMapped(long lIndex) { ... }
   ```
   Template instantiations and other compiler-generated functions carry their symbol on the next line (`// TEMPLATE: AOA_2_8_0 0x4b9c10`, then `// ?Add@?$CVarArray@_N@@QAEIIPB_N@Z`; all forms are in `tools/marks.py`). Without one, the checker picks the obj function that fits the address best.
2. Run `tools/check.py [files]`. Add `-v` to print a diff for every non-matching function. The summary line gives the match count and the number of functions in files that failed to compile, and lists those files. The exit code is 2 if any file failed to compile, 1 if anything doesn't match, and 0 if everything matches.
3. Relocated operands (calls, globals, strings) are masked, so only code shape is compared for now. Checking relocation targets will come once symbols are mapped.
4. For register-allocation and scheduling near-misses, run decomp-permuter (next section).

## Permuter

[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) randomly rewrites a function's source (temporaries, statement order, expression shapes, loop forms and more) and keeps the versions whose compiled code is closer to the original. It isn't vendored here: clone it anywhere and point `PERMUTER` at it. The default is the folder `ext/decomp-permuter` beside the clone. It needs `pycparser` from pip and GNU `objdump`.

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

  This agrees with check.py on 733 of the 737 annotated functions. The other 4 differ only because `docs/versions/2.8.0/functions.txt` has the wrong extent.

Limits: the permuter only edits the parsed body, so changes to headers, inline helpers or other functions are still manual. Statements wrapped in `PERM_IGNORE` stay where they are. A run takes about 1,000 candidates a minute with `-j4`.

## Binary map

- `0x401000–0x56dcc0`: game code, about 245 C++ objects. Obj order follows the project file, e.g. `AoA_DamageDisp.cpp` at 0x40c…, `KeyInfo.cpp` at 0x4b9…, `MyDialog.cpp` at 0x567….
- `0x56dcc0–0x583f80`: **Xaudio MP3 SDK 3.2.8c** from MpegTV, the static `mt` library (third-party C). All 34 linked objs are byte-identical to the SDK lib; see `docs/XAUDIO.md`. It is not decompiled.
- `0x583fbc–`: MFC import thunks, CRT startup (`WinMainCRTStartup` at 0x5845ea), `ehvecdtr`, comsupp (`_com_issue_error`), and `.text$x` EH funclets.
- No RTTI (`/GR-`). The only type descriptors come from comsupp and Xaudio.
- The linker folded identical functions (`/OPT:ICF`), so for example `ret 4` stubs from different objs share one address.

## Status

4,471 of 4,474 functions match, 99.7% of the code. `tools/check.py` without a file name checks everything.

## Legal

This repo holds no files of the game and none of the compiler or the SDKs; you need your own copies. Ace of Angels and the other names belong to their owners,
who have nothing to do with this project.
