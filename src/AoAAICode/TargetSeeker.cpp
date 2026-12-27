// Something that the targeting AI gives targets to (0x4e9e80-0x4e9f61; the
// original file name is unknown, directory ..\..\Src\AoAAICode).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"
#include "TargetingAI.hpp"

// FUNCTION: AOA_2_8_0 0x4e9e80
// ??0CTargetSeeker@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4e9ea0
// ??_GCTargetSeeker@@UAEPAXI@Z
CTargetSeeker::CTargetSeeker()
{
    m_bFree = false;
    m_pcTarget = NULL;
    m_dwTargetTime = 0;
    m_dwChangeTime = 0;
    m_pcTargeting = NULL;
}

// FUNCTION: AOA_2_8_0 0x4e9ed0
// ??1CTargetSeeker@@UAE@XZ
CTargetSeeker::~CTargetSeeker()
{
    if (m_pcTargeting)
        m_pcTargeting->RemoveSeeker(this);
}

// FUNCTION: AOA_2_8_0 0x4e9ef0
// ?SetTargeting@CTargetSeeker@@QAEXPAVCTargetingAI@@@Z
void CTargetSeeker::SetTargeting(CTargetingAI* pcTargeting)
{
    if (pcTargeting && m_pcTargeting != pcTargeting)
    {
        if (m_pcTargeting)
            m_pcTargeting->RemoveSeeker(this);
        m_pcTargeting = pcTargeting;
        pcTargeting->AddSeeker(this);
    }
}

// FUNCTION: AOA_2_8_0 0x4e9f20
// ?ChangeTarget@CTargetSeeker@@UAE_NPAVCGameShip@@@Z
bool CTargetSeeker::ChangeTarget(CGameShip* pcTarget)
{
    if (m_pcTarget == pcTarget)
        return false;
    if (m_pcTargeting)
        m_pcTargeting->ChangeTarget(pcTarget, m_pcTarget);
    m_pcTarget = pcTarget;
    m_dwChangeTime = g_cFrameStats.m_dwTime;
    if (pcTarget)
        m_dwTargetTime = m_dwChangeTime;
    m_bFree = false;
    return true;
}
