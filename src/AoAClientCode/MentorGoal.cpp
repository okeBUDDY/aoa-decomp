// What the player has to do to finish a step of the tutorial.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "MentorText.hpp"
#include "AoAScene.h"

// FUNCTION: AOA_2_8_0 0x47c4d0
// ??0CMentorStopGoal@@QAE@XZ
CMentorStopGoal::CMentorStopGoal()
{
    m_iUnk08 = 1;
}

// FUNCTION: AOA_2_8_0 0x47c4f0
// ??0CMentorKillGoal@@QAE@XZ
CMentorKillGoal::CMentorKillGoal()
{
    m_iUnk08 = 1;
    m_bUnk10 = false;
}

// FUNCTION: AOA_2_8_0 0x47c510
bool CMentorStopGoal::IsReached(CGameSelf* pcSelf)
{
    if (pcSelf->m_sState.m_vPos.x <= m_cPos.x + m_fRadius && pcSelf->m_sState.m_vPos.x >= m_cPos.x - m_fRadius && pcSelf->m_sState.m_vPos.y <= m_cPos.y + m_fRadius && pcSelf->m_sState.m_vPos.y >= m_cPos.y - m_fRadius && pcSelf->m_sState.m_vPos.z <= m_cPos.z + m_fRadius && pcSelf->m_sState.m_vPos.z >= m_cPos.z - m_fRadius && (m_fMaxSpeed == -1.0f || pcSelf->m_sState.m_fSpeed == m_fMaxSpeed))
        return true;
    return false;
}

// FUNCTION: AOA_2_8_0 0x47c5a0
bool CMentorKillGoal::IsReached(CGameSelf* pcSelf)
{
    if (g_pcWorld->FindObjectByName(m_pcName)->m_bUnk223)
    {
        m_bUnk10 = true;
        return false;
    }
    if (m_bUnk10 == true && !g_pcWorld->FindObjectByName(m_pcName)->m_bUnk223)
        return true;
    return false;
}
