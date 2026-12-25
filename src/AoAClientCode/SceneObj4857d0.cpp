// The obj that starts at 0x449c80, just before the scene code. Its original
// file name is not known; it starts with the global below.
#include "StdAfx.h"
#include "AoAGame.h"
#include "PracticeDrones.hpp"

// Its static init (ctor call + atexit) and its atexit destructor.
// FUNCTION: 0x449c80
// FUNCTION: 0x449ca0
CPracticeDrones g_cPracticeDrones;     // 0x5e3538
