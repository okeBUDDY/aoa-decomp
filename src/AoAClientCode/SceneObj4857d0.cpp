// The obj that starts at 0x449c80, just before the scene code. Its original
// file name is not known; it starts with the global below.
#include "StdAfx.h"

// A 0x40-byte object with a vtable (ctor 0x4857d0, dtor 0x485840). Placeholder.
class CUnk4857d0
{
public:
    CUnk4857d0();
    ~CUnk4857d0();
};

// Its static init (ctor call + atexit) and its atexit destructor.
// FUNCTION: 0x449c80
// FUNCTION: 0x449ca0
CUnk4857d0 g_cUnk4857d0;     // 0x5e3538
