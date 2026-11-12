// Assert/log helpers used throughout the client.
// The real names of the logger class and its global are unknown; these are placeholders.
#ifndef AOAASSERT_HPP
#define AOAASSERT_HPP

#include <stdlib.h>

class CLogFile
{
public:
    void Printf(const char* pcFormat, ...);     // 0x569860 (varargs member, so __cdecl with this on the stack)
};

extern CLogFile g_cLog;                          // 0x608d38

// Original line numbers matter: __LINE__ is pushed as an immediate. Use #line in
// headers/sources when a function's surrounding text is not yet recovered.
#define AOA_ASSERT(exp) \
    if (!(exp)) { g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", #exp, __FILE__, __LINE__); exit(2); }

#endif
