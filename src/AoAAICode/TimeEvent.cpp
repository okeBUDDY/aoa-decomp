// The script's event that happens at a time (0x4E3C60-0x4E3DD1, original
// directory D:\dv\aoa\src\AoAAICode; the file name is a guess). A file of its
// own: AIScript.cpp calls the constructor without expanding it.

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AIActions.hpp"
#include "Timer.hpp"

#define MINUTES_PER_HOUR 60
#define SECONDS_PER_MINUTE 60

extern CTimer* g_pcTime;  // 0x5E350C

// FUNCTION: AOA_2_8_0 0x4E3C60
// ??0CTimeEvent@@QAE@XZ
CTimeEvent::CTimeEvent() : CAIEvent(EVENT_TIME) {
  m_dwTime = 0u;
  m_dwRepeat = 0u;
  m_bMission = false;
  m_bDone = false;
}

// SYNTHETIC: AOA_2_8_0 0x4E3C90
// ??_GCTimeEvent@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4E3CB0
// ??1CTimeEvent@@UAE@XZ
CTimeEvent::~CTimeEvent() {}

// FUNCTION: AOA_2_8_0 0x4E3CC0
// ?SetTime@CTimeEvent@@QAEXHHH_N@Z
void CTimeEvent::SetTime(int iHours, int iMinutes, int iSeconds,
                         bool bMission) {
  m_dwTime =
      ((iHours * MINUTES_PER_HOUR + iMinutes) * SECONDS_PER_MINUTE + iSeconds) *
          MS_PER_SECOND +
      g_pcTime->m_dwNow;
  m_bMission = bMission;
  // the time of day a second time, not the mission's start: the original's
  // mistake
  if (bMission) m_dwTime += g_pcTime->m_dwNow;
}

// FUNCTION: AOA_2_8_0 0x4E3D20
// ?PerformActions@CTimeEvent@@UAE_NPAUSAIEvent@@PAVCObjectAI@@@Z
bool CTimeEvent::PerformActions(SAIEvent* psEvent, CObjectAI* pcObjAI) {
  if (m_bDone) return true;
  if (!psEvent) {
    g_cLog.Printf("WARNING CTimeEvent::PerformActions null psEvent");
    return false;
  }
  if (psEvent->m_dwType != EVENT_TIME) return false;
  if (!pcObjAI) {
    g_cLog.Printf("WARNING CTimeEvent::PerformActions null pcObjAI");
    return false;
  }
  if (psEvent->m_dwTime < m_dwTime) return false;
  for (CAIAction* pcAction = m_pcActions; pcAction;
       pcAction = pcAction->m_pcNext)
    pcAction->DoAction(pcObjAI);
  if (m_dwRepeat) {
    m_dwTime = g_pcTime->m_dwNow + m_dwRepeat;
    m_bMission = false;
    return false;
  }
  m_bDone = true;
  return true;
}
