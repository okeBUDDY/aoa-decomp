// Assert/log helpers used throughout the client.
// The real names of the logger class and its global are unknown; these are placeholders.
#ifndef AOAASSERT_HPP
#define AOAASSERT_HPP

#include <stdlib.h>

#ifndef LOGFILE_HPP
// Minimal view of the logger (full class in LogFile.hpp).
class CLogFile
{
public:
    void Printf(const char* pcFormat, ...);     // 0x569860 (varargs member, so __cdecl with this on the stack)
};
#endif

extern CLogFile g_cLog;                          // 0x608d38

// Original line numbers matter: __LINE__ is pushed as an immediate. Use #line in
// headers/sources when a function's surrounding text is not yet recovered.
// UtilCode objs are built with asserts compiled out (DataStream accesses there are unchecked).
#ifdef AOA_NO_ASSERT
#define AOA_ASSERT(exp)
#else
#define AOA_ASSERT(exp) \
    if (!(exp)) { g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", #exp, __FILE__, __LINE__); _exit(2); }
#endif

#endif
