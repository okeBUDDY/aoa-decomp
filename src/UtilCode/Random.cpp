// The utility library's own random number source (probably UtilCode\Random.cpp).
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <windows.h>
#include "Random.hpp"

// Its initializer is the inlined constructor.
// FUNCTION: 0x56c2f0
CRandom g_cRandom;                  // 0x608d60
