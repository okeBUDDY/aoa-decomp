// The script's event that happens at a time (0x4e3c60-0x4e3dd1, original
// directory D:\dv\aoa\src\AoAAICode; the file name is a guess). A file of its
// own: AIScript.cpp calls the constructor without expanding it.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "Timer.hpp"
#include "AIActions.hpp"

extern CTimer* g_pcTime;                // 0x5e350c

enum { EVENT_TIME = 0 };

// FUNCTION: AOA_2_8_0 0x4e3c60
// ??0CTimeEvent@@QAE@XZ
CTimeEvent::CTimeEvent() : CAIEvent(EVENT_TIME)
{
    m_dwTime = 0;
    m_dwRepeat = 0;
    m_bMission = false;
    m_bDone = false;
}

// SYNTHETIC: AOA_2_8_0 0x4e3c90
// ??_GCTimeEvent@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4e3cb0
// ??1CTimeEvent@@UAE@XZ
CTimeEvent::~CTimeEvent()
{
}

// FUNCTION: AOA_2_8_0 0x4e3cc0
// ?SetTime@CTimeEvent@@QAEXHHH_N@Z
void CTimeEvent::SetTime(int iHours, int iMinutes, int iSeconds, bool bMission)
{
    m_dwTime = ((iHours * 60 + iMinutes) * 60 + iSeconds) * 1000 + g_pcTime->m_dwNow;
    m_bMission = bMission;
    if (bMission)
        m_dwTime += g_pcTime->m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x4e3d20
// ?PerformActions@CTimeEvent@@UAE_NPAUSAlliesTick@@PAVCObjectAI@@@Z
bool CTimeEvent::PerformActions(SAlliesTick* psEvent, CObjectAI* pcObjAI)
{
    if (m_bDone)
        return true;
    if (!psEvent)
    {
        g_cLog.Printf("WARNING CTimeEvent::PerformActions null psEvent");
        return false;
    }
    if (psEvent->m_dwUnk00 != EVENT_TIME)
        return false;
    if (!pcObjAI)
    {
        g_cLog.Printf("WARNING CTimeEvent::PerformActions null pcObjAI");
        return false;
    }
    if (psEvent->m_dwTime < m_dwTime)
        return false;
    for (CAIAction* pcAction = m_pcActions; pcAction; pcAction = pcAction->m_pcNext)
        pcAction->DoAction(pcObjAI);
    if (m_dwRepeat)
    {
        m_dwTime = g_pcTime->m_dwNow + m_dwRepeat;
        m_bMission = false;
        return false;
    }
    m_bDone = true;
    return true;
}
