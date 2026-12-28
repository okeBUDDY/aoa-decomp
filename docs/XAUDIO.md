# Xaudio SDK in AoAClient.exe

The MP3 library linked into the exe is third-party code, the **Xaudio SDK 3.2.8c** of MpegTV: the static library `lib/static/mt/xaudio.lib`.
All 34 objects that the exe takes from it are byte-identical to the SDK's, so nothing of it is decompiled. `tools/link.py` links the library itself.

| Build | Where the library stands |
|---|---|
| 2.8.0 | 0x56DCC0–0x583F80 |
| 2.8.2 | from 0x56EEB0 |
| 2.9.2 | from 0x52B9F0 |
| 2.11.1 | from 0x52BA10 |

- The objects stand together, in the library's order (control_win32.obj first, layerI.obj last).
- memory.obj, fft.obj and event_forwarder.obj are in the library, but nothing needs them, so they are not in the exe.
- Plain 3.2.8 is not the version: two functions of its decoder.obj differ, `decoder_input_send_message` (0x573F20 in 2.8.0) and
  `decoder_output_send_message` (0x5748E0).
- The library for the DLL runtime (`mtdll`) is not the one either; only 14 objects match.

To check it, in a build's folder (the zip holds the library):

    python3 -I tools/libmatch.py <sdk>/lib/static/mt/xaudio.lib orig/AoAClient.exe 520000 588000

It searches the exe for each object's code, addresses masked, and finds 34 of 37 in 2.8.0 and in 2.11.1.

## The SDK's files

The SDK's license doesn't allow copies to be given to others, so none of its files are in this repo. The scripts take them from the zips in
`toolchain/xaudio/` of the folder `library`:

- `xasdk328c.zip`: the library for `tools/link.py`.
- `xasdk328.zip`: the headers and `lib/cpp/XaudioPlayer.cpp`/`.h`, which `tools/newversion.sh` unpacks unchanged into `orig/xaudio` of a build's folder.
  `XAUDIO_SDK` can name another zip. `tools/check.py` puts that folder on the include path.

## XaudioPlayer.cpp

The SDK comes with the source of a C++ class around the library, and the game compiled it as one of its own files (0x486730–0x486F6F in 2.8.0).
`src/Xaudio/XaudioPlayer.cpp` is our own file: it includes the SDK's and holds the reccmp marks, each with its symbol or class name, and the
`#pragma hdrstop` that gives the original's order of functions ([pch.md](pch.md)).

Compiled with the game's flags the SDK's text matches all functions: `XaudioMessageHandler`, the constructor and destructors of `XaudioPlayer`, and those
of `XA_Player` that this file needs (destructors, `Run`, `ProcessMessage`). The linker joined the empty `On*` functions of the class with equal ones of
the game (0x403850, 0x44E7E0, 0x44E7F0).
