// Millisecond tick timer (GetTickCount). Class and member names are placeholders.
#ifndef TIMER_HPP
#define TIMER_HPP

#include <windows.h>

class CTimer
{
public:
    CTimer();
    DWORD Now();
    DWORD GetNow() const { return m_dwNow; }

    DWORD m_dwPeriod;   // +0x00
    DWORD m_dwNow;      // +0x04 last GetTickCount()
    DWORD m_dwExpire;   // +0x08 m_dwNow + m_dwPeriod
    DWORD m_dwPrev;     // +0x0c
    DWORD m_dwDelta;    // +0x10 m_dwNow - m_dwPrev
};

#endif
