// Millisecond tick timer (GetTickCount).
#ifndef TIMER_HPP
#define TIMER_HPP

#include <windows.h>

class CTimer {
 public:
  CTimer();
  DWORD Now();
  DWORD GetNow() const { return m_dwNow; }

  DWORD m_dwPeriod;  // +0x00
#if AOA_VERSION >= AOA_2_9_2
  static DWORD m_dwNow;  // 0x5E8E5C in 2.9.2
#else
  DWORD m_dwNow;  // +0x04 last GetTickCount()
#endif
  DWORD m_dwExpire;  // +0x08 m_dwNow + m_dwPeriod
  DWORD m_dwPrev;    // +0x0C
  DWORD m_dwDelta;   // +0x10 m_dwNow - m_dwPrev
};

extern CTimer* g_pcTime;  // 0x5E350C the game's clock

#endif
