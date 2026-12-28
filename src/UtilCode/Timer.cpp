// Original file name unknown (UtilCode). Linked right after the CMutex code.
// clang-format off: tools/check.py reads the row whole
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
// clang-format on
#include "Timer.hpp"

DWORD g_adwUnused1[25];  // 0x608F8C nothing in the exe refers to it

#if AOA_VERSION >= AOA_2_9_2
DWORD CTimer::m_dwNow;
#endif

// FUNCTION: AOA_2_8_0 0x56C630
CTimer::CTimer() {
  m_dwPeriod = 0u;
  m_dwPrev = m_dwNow;
  m_dwNow = GetTickCount();
  m_dwDelta = m_dwNow - m_dwPrev;
  m_dwNow = GetTickCount();
  m_dwExpire = m_dwPeriod + m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x56C670
DWORD CTimer::Now() { return m_dwNow = GetTickCount(); }
