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

## Workflow

1. Annotate each function with the address it should match:
   ```cpp
   // FUNCTION: 0x4b92c0
   unsigned int CKeyInfo::IsHatMapped(long lIndex) { ... }
   ```
   Template instantiations and other compiler-generated functions can carry their symbol after the address (`// FUNCTION: 0x4b9c10 ?Add@?$CVarArray@_N@@QAEIIPB_N@Z`). Without one, the checker picks the obj function that fits the address best.
2. Run `tools/check.py [files]`. Add `-v` to print a diff for every non-matching function. The summary line gives the match count and the number of functions in files that failed to compile, and lists those files. The exit code is 2 if any file failed to compile, 1 if anything doesn't match, and 0 if everything matches.
3. Relocated operands (calls, globals, strings) are masked, so only code shape is compared for now. Checking relocation targets will come once symbols are mapped.

## Binary map

- `0x401000–0x56dcc0`: game code, about 245 C++ objects. Obj order follows the project file, e.g. `AoA_DamageDisp.cpp` at 0x40c…, `KeyInfo.cpp` at 0x4b9…, `MyDialog.cpp` at 0x567….
- `0x56dcc0–0x583f80`: **Xaudio MP3 SDK 3.2.8c** from MpegTV, the static `mt` library (third-party C). All 34 linked objs are byte-identical to the SDK lib; see `docs/XAUDIO.md`. It is not decompiled.
- `0x583fbc–`: MFC import thunks, CRT startup (`WinMainCRTStartup` at 0x5845ea), `ehvecdtr`, comsupp (`_com_issue_error`), and `.text$x` EH funclets.
- No RTTI (`/GR-`). The only type descriptors come from comsupp and Xaudio.
- The linker folded identical functions (`/OPT:ICF`), so for example `ret 4` stubs from different objs share one address.

## Status

139 of 4,474 functions match, 1.4% of the code. `tools/check.py` without a file name checks everything.

## Legal

This repo holds no files of the game and none of the compiler or the SDKs; you need your own copies. Ace of Angels and the other names belong to their owners,
who have nothing to do with this project.
