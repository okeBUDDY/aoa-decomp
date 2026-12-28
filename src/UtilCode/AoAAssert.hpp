// The assert, the logger and the small macros that all folders use.
// The real names of the logger class and its global are unknown.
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
// Where a build of the game has the assert on another line, LINE_IN holds the
// lines of 2.8.0, 2.8.2 and 2.9.2.
#if AOA_VERSION >= AOA_2_9_2
#define LINE_IN(line280, line282, line292) line292
#elif AOA_VERSION >= AOA_2_8_2
#define LINE_IN(line280, line282, line292) line282
#else
#define LINE_IN(line280, line282, line292) line280
#endif
// the same with the line of 2.11.1 behind it, where that differs from 2.9.2's
#if AOA_VERSION >= AOA_2_11_1
#define LINE_IN_4(line280, line282, line292, line2111) line2111
#else
#define LINE_IN_4(line280, line282, line292, line2111) \
  LINE_IN(line280, line282, line292)
#endif

// for functions that are inline from that build on (docs/pch.md)
#if AOA_VERSION >= AOA_2_8_2
#define INLINE_FROM_2_8_2 inline
#else
#define INLINE_FROM_2_8_2
#endif
#if AOA_VERSION >= AOA_2_9_2
#define INLINE_FROM_2_9_2 inline
#else
#define INLINE_FROM_2_9_2
#endif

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
// the same without the end of the program; only Missile_AI.cpp has one
#define AOA_WARN_IF_NOT(exp) \
  if (!(exp))                \
  g_cLog.Printf("[DEBUG WARNING] Msg[%s] %s:%d", #exp, __FILE__, __LINE__)
#endif

// The exe shows only what these expand to; the names are the usual ones.
#define ABS(x) ((x) > 0 ? (x) : -(x))
#define SQ(x) ((x) * (x))
#define ROUND(x) ((int)((x) >= 0 ? (x) + 0.5 : (x) - 0.5))
#define BITS_PER_BYTE 8
#define DEGREE 0.01745329252f  // in radians
#define PI_CUT_OFF 3.1415926f  // cut, not rounded
#define HALF_PI 1.5707964f     // a right angle in radians
#define QUARTER_PI 0.78539816f
#define MS_PER_SECOND 1000  // times are kept in milliseconds
#define MS_PER_SECOND_F 1000.0f
#define FULL_PERCENT 100          // the whole of something, in percent
#define PERCENT_PER_WHOLE 100.0f  // between a share of 1 and percent
#define UNITS_PER_METER_F 10.0f   // the world is kept in tenths of a meter
#define KM_PER_UNIT 0.0001f
#define DECIMAL_RADIX 10  // for itoa
#define SAFE_DELETE(p) \
  if (p) {             \
    delete (p);        \
    (p) = NULL;        \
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
