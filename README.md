# AoAClient decomp

This is a byte-matching decompilation of `AoAClient.exe`, the client of the space combat game Ace of Angels.
The goal is C++ source that gives the same machine code as the shipped exe when the original compiler builds it.

This decompilation was completed using generative AI (Claude Opus 5.5 and Claude Opus 5.6).

## Builds

One source text makes several builds of the game. Where they differ it says `#if AOA_VERSION >= AOA_2_9_2`.

| Build | Linked | Folder | State |
|---|---|---|---|
| 2.8.0 | 2002-01-03 | `build/v2.8.0` | the whole exe is identical |
| 2.8.2 | 2002-02-26 | `build/v2.8.2` | the whole exe is identical |
| 2.9.2 | 2003-09-26 | `build/v2.9.2` | the whole exe is identical |
| 2.11.1 | 2003-12-27 | `build/v2.11.1` | the whole exe is identical |

`tools/newversion.sh 2.9.2` makes the folder of a build: the original exe in `orig/`, everything that is built in `build/`, links to `src/`
and `tools/`, and as `docs/` the build's lists from `docs/versions/2.9.2`. Go into that folder and run the scripts there; paths like `build/check_full.log` in
these pages are meant from there. `tools/version.py` describes how it works. Run from the repo itself, a script works on 2.8.0. A build is written with dots everywhere but in C++ and in reccmp's names, which allow
none: there it is `AOA_2_9_2`. Addresses on this page are those of 2.8.0, which the marks with `AOA_2_8_0` in `src/` have.

## Status

As of 2026-12-28 all functions of all four builds match, with their texts, numbers, jump tables, call targets and globals, and reccmp is at 100% for each.
In 2.8.0 that is 4,474 functions and 1,461,631 bytes. `tools/checkall.sh` gives the current numbers, `tools/reccmp_build.py` those of reccmp.
Each linked exe is the original byte for byte (`tools/samebytes.py`):

| Build | sha256 of `AoAClient.exe` |
|---|---|
| 2.8.0 | `809ecfc42c9b2cdb1b2dc54e0945160649f40c32e267d6a96ec7e207f44a9145` |
| 2.8.2 | `4783759e27e5ae64fcc554008037e6a191dba3488067ee945d95caeab000aaba` |
| 2.9.2 | `4b6c35e2b3ab473bd98c0afa6538079ee78678d85c28406c07bc27a08cc78c7e` |
| 2.11.1 | `12ab88ca950e7b2c6297489c590c7b144a062e3a6651a06b2e23bc003967f469` |

What does not come from our source:
- The pictures, cursors and the skins of the windows, which are files of the game: `tools/exeres.py` takes them out of the original exe
  when `src/AoAClientCode/AoAClient.rc` is compiled. The dialogs and menus are written out in that file. Also the build time in the header,
  which `tools/link.py` writes.
- The order of the functions, which the linker gets as a list, as a linker script would give it: which of several equal functions
  it keeps depends on functions that the original dropped without a trace (`tools/linkorder.py`).
- Code and files that the game never uses are guesses where only traces of them are left (`docs/guesses.md`), among them the empty files in
  `src/Unrecovered/`, 11 in 2.8.x and 18 from 2.9.2 on, of which the exe holds nothing but their number.

Three functions of the game keep `#pragma auto_inline(off)`, with a note beside them: 0x4C7B00, 0x4AF420 and, from 2.9.2 on, `SMeshFace::FindCorner`
(0x50D0F0 there). The linked exe of 2.8.0 has been played side by side with the original without a real difference: station, flight, fights, flags, tutorial, terrain editor,
sound and a virtual joystick.

## Setup

The exe was built with **Visual C++ 6.0** (Service Pack 4 for 2.8.x, 5 from 2.9.2 on, no Processor Pack), MFC 4.2 as a DLL and DirectX 7. The game, the compilers and the SDKs are not in this repo.
The scripts look for them in the folder `library` beside the clone, or in the one that `LIBRARY` names:

| Path in `library` | What |
|---|---|
| `games/ace-of-angels-2.8.0/` | `AoAClient.exe` and `ActiveSkin.ocx` of the build; a folder of the same kind for each other build |
| `toolchain/vc6sp4-ready/vc6sp4.tar.gz` | Visual C++ 6.0 with Service Pack 4 and the headers and libraries of DirectX 7a, with scripts that run `cl`, `link` and `rc` under Wine |
| `toolchain/vc6sp5-ready/vc6sp5.tar.gz` | The same with Service Pack 5, for 2.9.2 and later |
| `toolchain/dxsdk9/dxguid.lib` | From the DirectX 9.0 SDK Update of 2003, for 2.9.2 and later |
| `toolchain/xaudio/` | `xasdk328.zip` and `xasdk328c.zip`, the Xaudio SDKs 3.2.8 and 3.2.8c |

In a new Linux container:

```sh
git clone URL decomp && cd decomp
tools/setup.sh                       # Wine, the toolchain, reccmp, clang-format; makes build/v2.8.0
export PATH=$HOME/vc6/vc6sp4/bin:$PATH
unset TMPDIR                         # Wine 9 crashes at the start with it
cd build/v2.8.0
tools/checkall.sh                    # compiles everything and compares it, about a minute
tools/link.py --strict               # links build/link/AoAClient.exe
tools/samebytes.py                   # compares it with the original: "IDENTICAL"
```

The toolchain goes to `~/vc6`, reccmp and clang-format to the folder `ext` beside the clone. `VC6_DIR`, `RECCMP_VENV` and `CLANG_FORMAT_VENV` name other places;
keep them set for the later steps.

For 2.9.2 and 2.11.1 make the folder with `tools/newversion.sh` and put `$HOME/vc6/vc6sp5/bin` in front of `PATH`.

The flags are `/nologo /c /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS`; a `// FLAGS:` line near the top of a file replaces them.

## Layout

| Path | What |
|---|---|
| `src/AoAClientCode` | The program: windows of the station and of the flight view, the scene, the talk with the station's server |
| `src/AoAIncludeCode` | The game: world, flight, collisions, guns, scores, missions, keys, sound, the talk with other players |
| `src/AoAAICode` | Computer pilots, turrets, missiles and their scripts |
| `src/AoADBaseCode` | The object database: ships and their systems, missions |
| `src/DirectXCode`, `src/GfxCode` | Drawing: Direct3D, textures and texts; models, windows and controls |
| `src/UtilCode`, `src/WinUtilCode` | Strings, lists, streams, files, sockets; dialogs |
| `src/Xaudio` | A small file that compiles the player class of the MP3 library; the third-party SDK's own files are not in the repo ([docs/XAUDIO.md](docs/XAUDIO.md)) |
| `tools/` | Scripts, listed in [docs/tools.md](docs/tools.md) |
| `docs/` | See the end of this page |
| `docs/versions/` | For each build its functions and their addresses, for 2.8.0 also source files, library functions and imports |
| `build/v2.8.0` and so on | A folder for each build, with the original exe and everything that is built; not in git |

The folders are the original's own; asserts and log texts in the exe hold the paths.

## Code rules

- No raw addresses or raw offsets in code (comments may hold them); use structures and classes. Offsets are fine where a real buffer is read or written.
- Name things after what they do, and constants after what the value is for. No name that only repeats the number.
- The exe has no symbols. A name that no comment traces to an assert, a log text or another source in the exe is ours; `docs/our-names.md` lists them. Don't mark them in the code.
- Unsigned numbers end in `u`; hexadecimal digits are uppercase; replace magic numbers with named constants where possible.
- Exception: the argument of `AOA_ASSERT` (and `ADD_FLAG`) is stored as text in the exe, so it stays exactly as the original wrote it. `tools/strcheck.py` shows a change there; `check.py` doesn't.
- Layout is `.clang-format`. Run `python3 tools/layout.py` before each commit: it formats, sorts includes and sets the `#line` rows of the asserts. Where the include order decides the code, the block stands between `// clang-format off` and `// clang-format on`, with the reason.

## Workflow

1. Each function has a mark with its address in the exe, in the form of [reccmp](https://github.com/isledecomp/reccmp). Functions that the compiler makes carry their symbol on the next line; all forms are at the top of `tools/marks.py`.
   ```cpp
   // FUNCTION: AOA_2_8_0 0x4B92C0
   unsigned int CKeyInfo::IsHatMapped(long lIndex) { ... }
   ```
2. After a change, `tools/check.py src/File.cpp` compares the functions of that file; `-v` shows what differs.
3. Before a commit run `python3 tools/layout.py`, then `tools/checkall.sh`. It compares all functions with their texts, numbers and tables. A change to a header can turn functions in other files; `tools/declrows.py` settles them for all builds.
4. `tools/check_refs.py -a build/check_full.log` checks that calls and globals go to the right addresses, and `tools/link.py --strict` links the whole program.
5. `tools/reccmp_build.py` compares the linked exe with the original in reccmp, with names from a second link that has debug information; all four builds are at 100%. `build/reccmp/different.txt` lists what differs, `--verbose 0xADDR` shows one function.
6. For a function that differs only in registers or order, read [docs/vc6.md](docs/vc6.md) first. [decomp-permuter](https://github.com/simonlindholm/decomp-permuter) tries variations by itself: `tools/perm_import.py src/File.cpp 0xADDR` ([docs/tools.md](docs/tools.md#permuter)).

## Binary map of 2.8.0

- `0x401000–0x56dcc0`: game code, 245 objects. Obj order follows the project file, e.g. `AoA_DamageDisp.cpp` at 0x40c…, `KeyInfo.cpp` at 0x4b9…, `MyDialog.cpp` at 0x567….
- `0x56dcc0–0x583f80`: **Xaudio MP3 SDK 3.2.8c** from MpegTV, the static `mt` library (third-party C). All 34 linked objs are byte-identical to the SDK lib; see `docs/XAUDIO.md`. It is not decompiled.
- `0x583fbc–`: MFC import thunks, CRT startup (`WinMainCRTStartup` at 0x5845ea), `ehvecdtr`, comsupp (`_com_issue_error`), and `.text$x` EH funclets.
- No RTTI (`/GR-`). The only type descriptors come from comsupp and Xaudio.
- The linker folded identical functions (`/OPT:ICF`), so for example `ret 4` stubs from different objs share one address.

## Where to read on

- [docs/vc6.md](docs/vc6.md): what the source has to look like for VC6 to give the original's code, by subject
- [docs/pch.md](docs/pch.md): include order and precompiled headers of the original
- [docs/tools.md](docs/tools.md): all scripts, with reccmp and the permuter in detail
- [docs/our-names.md](docs/our-names.md): names in the source that are ours
- [docs/guesses.md](docs/guesses.md): functions that the game never calls and the linker dropped, written as guesses from their traces
- [docs/QUIRKS.md](docs/QUIRKS.md): mistakes and oddities of the original, which the source keeps
- [docs/BOOT.md](docs/BOOT.md) and [docs/AUTOLOGIN.md](docs/AUTOLOGIN.md): how the program starts, and how to start it quickly
- `docs/versions/2.8.0/functions.txt`, `docs/versions/2.8.0/source_files.txt`, `docs/versions/2.8.0/library_functions.txt`: addresses of all functions, source files and library functions

## License

Our own work in this repo (the scripts, the pages, and what is ours in the source) is under the [MIT License](LICENSE). It gives no rights to the game itself:
Ace of Angels, its code and its data belong to their owners. The compiler, the SDKs and the other tools that the scripts use have licenses of their own.

This repo holds no files of the game and none of the compiler or the SDKs; you need your own copies. The owners of Ace of Angels and
of the other names have nothing to do with this project.
