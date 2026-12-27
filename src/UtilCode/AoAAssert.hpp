// The assert, the logger and the small macros that all folders use.
// The real names of the logger class and its global are unknown; these are
// placeholders.
#ifndef AOAASSERT_HPP
#define AOAASSERT_HPP

#include <stdlib.h>

#ifndef LOGFILE_HPP
// Minimal view of the logger (full class in LogFile.hpp).
class CLogFile {
 public:
  void Printf(
      const char* pcFormat,
      ...);  // 0x569860 (varargs member, so __cdecl with this on the stack)
};
#endif

extern CLogFile g_cLog;  // 0x608D38

// Original line numbers matter: __LINE__ is pushed as an immediate. #line in
// the headers and sources gives each assert its own.
// UtilCode objs are built with asserts compiled out (DataStream accesses there
// are unchecked).
#ifdef AOA_NO_ASSERT
#define AOA_ASSERT(exp)
#else
#define AOA_ASSERT(exp)                                                 \
  if (!(exp)) {                                                         \
    g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", #exp, \
                  __FILE__, __LINE__);                                  \
    _exit(2);                                                           \
  }
#endif

// The exe shows only what these expand to; the names are the usual ones.
#define ABS(x) ((x) > 0 ? (x) : -(x))
#define SQ(x) ((x) * (x))
#define ROUND(x) ((int)((x) >= 0 ? (x) + 0.5 : (x) - 0.5))
#define DEGREE 0.01745329252f  // in radians
#define SAFE_DELETE(p) \
  {                    \
    if (p) {           \
      delete (p);      \
      (p) = NULL;      \
    }                  \
  }
#define SAFE_DELETE_ARRAY(p) \
  {                          \
    if (p) {                 \
      delete[] (p);          \
      (p) = NULL;            \
    }                        \
  }
#define SAFE_RELEASE(p) \
  {                     \
    if (p) {            \
      (p)->Release();   \
      (p) = NULL;       \
    }                   \
  }
// the two halves of a stored version: files with another first half need
// another reader
#define VERSION_MAJOR(version) ((version) & 0xFFFF0000)
#define VERSION_MINOR(version) ((version) & 0xFFFF)

#endif
