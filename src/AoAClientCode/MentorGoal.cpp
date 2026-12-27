// What the player has to do to finish a step of the tutorial.
#include "AoAScene.h"
#include "MentorText.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define GOAL_NEAR_DISTANCE 600.0f

// GUESS: not in the exe, the linker dropped it. Known from: the number 600
// stands in front of this file's tables, behind those of OuterchangeDlg.cpp.
// Made up: the rest.
bool IsNearGoal(const D3DVECTOR& rvPos, const D3DVECTOR& rvGoal) {
  return rvPos.x - rvGoal.x < GOAL_NEAR_DISTANCE &&
         rvPos.y - rvGoal.y < GOAL_NEAR_DISTANCE &&
         rvPos.z - rvGoal.z < GOAL_NEAR_DISTANCE;
}

// FUNCTION: AOA_2_8_0 0x47C4D0
// ??0CMentorStopGoal@@QAE@XZ
CMentorStopGoal::CMentorStopGoal() { m_iUnused = 1; }

// FUNCTION: AOA_2_8_0 0x47C4F0
// ??0CMentorKillGoal@@QAE@XZ
CMentorKillGoal::CMentorKillGoal() {
  m_iUnused = 1;
  m_bSeen = false;
}

// FUNCTION: AOA_2_8_0 0x47C510
bool CMentorStopGoal::IsReached(CPlayer* pcSelf) {
  if (pcSelf->m_sState.m_vPos.x <= m_vPos.x + m_fRadius &&
      pcSelf->m_sState.m_vPos.x >= m_vPos.x - m_fRadius &&
      pcSelf->m_sState.m_vPos.y <= m_vPos.y + m_fRadius &&
      pcSelf->m_sState.m_vPos.y >= m_vPos.y - m_fRadius &&
      pcSelf->m_sState.m_vPos.z <= m_vPos.z + m_fRadius &&
      pcSelf->m_sState.m_vPos.z >= m_vPos.z - m_fRadius &&
      (m_fMaxSpeed == -1.0f || pcSelf->m_sState.m_fSpeed == m_fMaxSpeed))
    return true;
  return false;
}

// FUNCTION: AOA_2_8_0 0x47C5A0
bool CMentorKillGoal::IsReached(CPlayer* pcSelf) {
  if (g_pcWorld->FindObjectByName(m_pcName)->m_bActive) {
    m_bSeen = true;
    return false;
  }
  if (m_bSeen == true && !g_pcWorld->FindObjectByName(m_pcName)->m_bActive)
    return true;
  return false;
}
