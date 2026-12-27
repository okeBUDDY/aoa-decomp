// The class XaudioPlayer of the Xaudio SDK 3.2.8 (lib/cpp/XaudioPlayer.cpp), which the game compiled as one of its own files. The
// SDK's text isn't in this repo, since its license doesn't allow copies: tools/setup.sh puts it into orig/xaudio. Here are
// only the marks (docs/XAUDIO.md) and the includes that stood in the precompiled header (docs/pch.md); the SDK's file has the same.
#ifndef STRICT
#define STRICT
#endif

#include <stdio.h>
#include <tchar.h>
#include "XaudioPlayer.h"
#include "control_win32.h"
#pragma hdrstop
#include <XaudioPlayer.cpp>

// FUNCTION: 0x486730 ?XaudioMessageHandler@@YGJPAUHWND__@@IIJ@Z
// FUNCTION: 0x4867c0 ??0XaudioPlayer@@QAE@PAUHINSTANCE__@@@Z
// FUNCTION: 0x486940 ??1XaudioPlayer@@UAE@XZ
// FUNCTION: 0x486920 ??_GXaudioPlayer@@UAEPAXI@Z
// FUNCTION: 0x4869c0 ??1XA_Player@@UAE@XZ
// FUNCTION: 0x4869e0 ?Run@XA_Player@@UAEHPAX@Z
// FUNCTION: 0x486a00 ?ProcessMessage@XA_Player@@UAEXPAUXA_Message@@@Z
// FUNCTION: 0x486f40 ??_GXA_Player@@UAEPAXI@Z
