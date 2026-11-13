// Original file name unknown (UtilCode). Linked right after the CMutex code.
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include "Timer.hpp"

// FUNCTION: 0x56c630
CTimer::CTimer()
{
    m_dwPeriod = 0;
    m_dwPrev = m_dwNow;
    m_dwNow = GetTickCount();
    m_dwDelta = m_dwNow - m_dwPrev;
    m_dwNow = GetTickCount();
    m_dwExpire = m_dwPeriod + m_dwNow;
}

// FUNCTION: 0x56c670
DWORD CTimer::Now()
{
    return m_dwNow = GetTickCount();
}
