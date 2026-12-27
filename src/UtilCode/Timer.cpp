// Original file name unknown (UtilCode). Linked right after the CMutex code.
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include "Timer.hpp"

DWORD g_adwUnused6[25];     // 0x608f8c nothing in the exe refers to it (placeholder name)

// FUNCTION: AOA_2_8_0 0x56c630
CTimer::CTimer()
{
    m_dwPeriod = 0;
    m_dwPrev = m_dwNow;
    m_dwNow = GetTickCount();
    m_dwDelta = m_dwNow - m_dwPrev;
    m_dwNow = GetTickCount();
    m_dwExpire = m_dwPeriod + m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x56c670
DWORD CTimer::Now()
{
    return m_dwNow = GetTickCount();
}
