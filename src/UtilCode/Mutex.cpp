// Original file name unknown (UtilCode). Named mutex with a random name.
// clang-format off: tools/check.py reads the row whole
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
// clang-format on
#include "Mutex.hpp"
#include <stdio.h>
#include <windows.h>
#if AOA_VERSION >= AOA_2_8_2
#include <process.h>
#else
#include "Random.hpp"
#endif

#define MUTEX_NAME_LEN 20  // two numbers of 8 digits

#if AOA_VERSION < AOA_2_8_2
#define NAME_RANDOM_RANGE 2000000000

// The utility library's own random number source. Its initializer is the
// inlined constructor and stands just in front of CMutex, the only one that
// uses it.
// SYNTHETIC: AOA_2_8_0 0x56C2F0
// $E
// GLOBAL: AOA_2_8_0 0x608D60
CRandom g_cRandom;
#endif

// FUNCTION: AOA_2_8_0 0x56C520
CMutex::CMutex() {
  char acName[MUTEX_NAME_LEN];
#if AOA_VERSION >= AOA_2_8_2
  sprintf(acName, "%08X%08X", m_hMutex, _getpid());
#else
  sprintf(acName, "%08X%08X", m_hMutex,
          g_cRandom.RandSigned(NAME_RANDOM_RANGE));
#endif
  m_hMutex = CreateMutexA(NULL, FALSE, acName);
}

// FUNCTION: AOA_2_8_0 0x56C5F0
void CMutex::Lock() {
  while (WaitForSingleObject(m_hMutex, INFINITE) != WAIT_OBJECT_0);
}

// FUNCTION: AOA_2_8_0 0x56C620
void CMutex::Unlock() { ReleaseMutex(m_hMutex); }
