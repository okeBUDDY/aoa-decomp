// What flies a computer player's ship (0x4e6420-0x4e6da0; the original file name
// is unknown, directory D:\dv\aoa\src\AoAAICode).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "Random.hpp"
#include "Timer.hpp"
#include "GunSystemData.hpp"
#include "ObjectAI.hpp"

extern CTimer* g_pcTime;                // 0x5e350c
extern CRandom* g_pcRandom;              // 0x5e34ec

// FUNCTION: AOA_2_8_0 0x4e6420
// ??0CRobotAI@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4e6480
// ??1CRobotAI@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4e6460
// ??_GCRobotAI@@UAEPAXI@Z
CRobotAI::CRobotAI()
{
    m_iThreat = 0;
    m_dwModeTime = 0;
    m_dwDodgeTime = 0;
    m_fHomeDist = 0;
    m_pcAssigned = NULL;
    m_bNew = true;
}

// FUNCTION: AOA_2_8_0 0x4e6490
// ?DoTick@CRobotAI@@UAEXXZ
void CRobotAI::DoTick()
{
    if (m_bNew && m_pcObjControlling)
    {
        m_bNew = false;
        m_fThrottle = (unsigned short)m_pcObjControlling->m_sState.m_sThrottle;
        m_pcObjControlling->m_bSequentialFire = true;
    }
    if (!m_pcObjControlling)
        return;
    CObjectAI::DoTick();
    if (m_bRemove)
        return;
    float fX = m_pcObjControlling->m_sState.m_vPos.x;
    float fY = m_pcObjControlling->m_sState.m_vPos.y;
    float fZ = m_pcObjControlling->m_sState.m_vPos.z;
    m_fHomeDist = (float)sqrt((fX - m_vHome.x) * (fX - m_vHome.x) + (fY - m_vHome.y) * (fY - m_vHome.y) +
        (fZ - m_vHome.z) * (fZ - m_vHome.z));
    if (m_pcObjControlling->m_iDormant != -1)
    {
        m_pcObjControlling->m_sState.m_dwControls &= ~1;
        m_pcObjControlling->m_sState.m_dwControls &= ~0x20;
        m_pcObjControlling->m_sState.m_dwControls |= 0x80;
        return;
    }
    if (!m_pcAssigned)
    {
        if (m_dwScanTime < g_pcTime->GetNow())
        {
            m_dwScanTime = m_sParams.m_iMsToReacquire + g_pcTime->GetNow();
            AquireHostileTarget();
            m_pcObjControlling->m_pcTargetShip = (CPlayer*)m_pcTarget;
        }
    }
    else
    {
        m_pcObjControlling->m_pcTargetShip = m_pcAssigned;
        SetTarget(m_pcAssigned);
        m_iTargetDist = (int)m_pcAssigned->m_sState.DistanceTo(&m_pcObjControlling->m_sState);
    }
    if (!m_pcAssigned && (!m_pcObjControlling->m_pcTargetShip || m_fHomeDist > 40000.0f) && m_sParams.m_cInitialMode)
    {
        m_sParams.m_cInitialMode = MODE_GO_HOME;
        return;
    }
    if (m_sParams.m_cInitialMode == MODE_GO_HOME)
    {
        Jink();
        m_sParams.m_cInitialMode = MODE_JINK;
    }
    m_iThreat = GetThreat(GetPrey());
    if (GetPredictorAngleCos(GetPrey()) + 0.005 > 1.0 && (DWORD)m_iTargetDist < 10000)
        m_pcObjControlling->m_sState.m_dwControls |= 0x40;
    else
        m_pcObjControlling->m_sState.m_dwControls &= ~0x40;
}

// FUNCTION: AOA_2_8_0 0x4e66a0
// ?TickMode1@CRobotAI@@UAEXXZ
void CRobotAI::TickMode1()
{
    if (!m_pcObjControlling)
        return;
    m_pcObjControlling->m_sState.m_dwControls &= ~2;
    DWORD dwNow = g_pcTime->GetNow();
    if (m_dwModeTime < dwNow)
    {
        m_sParams.m_cInitialMode = MODE_RETURN_FIRE;
        m_dwModeTime = m_sParams.m_iMsToNextJink + dwNow;
    }
}

// FUNCTION: AOA_2_8_0 0x4e66e0
// ?TickMode3@CRobotAI@@UAEXXZ
void CRobotAI::TickMode3()
{
    if (!m_pcObjControlling->m_pcTargetShip)
        return;
    m_pcObjControlling->m_sState.m_sThrottle = (short)m_sParams.m_fTargetSpeed;
    m_pcObjControlling->m_sState.m_dwControls &= ~2;
    if (m_dwModeTime < g_pcTime->GetNow())
    {
        m_dwModeTime = m_sParams.m_iMsToReturnFire + g_pcTime->GetNow();
        if (m_iThreat > 65)
        {
            m_dwDodgeTime = g_pcTime->GetNow() + m_sParams.m_iMsToDodge;
            Jink();
            m_sParams.m_cInitialMode = MODE_JINK;
            return;
        }
    }
    float fRange = 0.0f;
    CSceneObj* pcSystems = m_pcObjControlling->m_pcSceneObj;
    m_pcObjControlling->m_bSequentialFire = true;
    CGunSystemData* pcGun = (CGunSystemData*)pcSystems->Get(ceSystemGun);
    while (pcGun)
    {
        fRange += pcGun->m_usMuzzleSpeed;
        pcGun->SetRate(pcGun->m_fMaxRate / pcGun->m_fCapacity * 0.5f);
        pcGun = (CGunSystemData*)pcSystems->GetNext();
    }
    SAimPoint sPoint;
    sPoint.m_vPos.x = m_pcObjControlling->m_pcTargetShip->m_sState.m_vPos.x;
    sPoint.m_vPos.y = m_pcObjControlling->m_pcTargetShip->m_sState.m_vPos.y;
    sPoint.m_vPos.z = m_pcObjControlling->m_pcTargetShip->m_sState.m_vPos.z;
    sPoint.m_vVelocity.x = m_pcObjControlling->m_pcTargetShip->m_sState.m_vWantVelocity.x;
    sPoint.m_vVelocity.y = m_pcObjControlling->m_pcTargetShip->m_sState.m_vWantVelocity.y;
    sPoint.m_vVelocity.z = m_pcObjControlling->m_pcTargetShip->m_sState.m_vWantVelocity.z;
    TurnTo(&sPoint, 1.0f, fRange * 0.86f);
    SetEngine();
}

// FUNCTION: AOA_2_8_0 0x4e68b0
// ?TickIdle@CRobotAI@@UAEXXZ
void CRobotAI::TickIdle()
{
    m_pcObjControlling->m_sState.m_dwControls |= 0x80;
    m_pcObjControlling->m_sState.SetWantVelocity(0, 0, 0);
    m_pcObjControlling->m_sState.StopTurn();
    m_pcObjControlling->m_sState.m_dwControls = 0;
    m_dwModeTime = 0;
    m_dwDodgeTime = 0;
    m_dwScanTime = 0;
    m_pcObjControlling->m_sState.m_sThrottle = (short)m_fThrottle;
    if (m_pcObjControlling->m_pcTargetShip)
        m_sParams.m_cInitialMode = MODE_ATTACK;
}

// FUNCTION: AOA_2_8_0 0x4e6940
// ?TickMode2@CRobotAI@@UAEXXZ
void CRobotAI::TickMode2()
{
    if (m_dwModeTime < g_pcTime->GetNow())
    {
        Jink();
        m_dwModeTime = g_pcTime->GetNow() + m_sParams.m_iMsToNextJink;
        m_sParams.m_cInitialMode = MODE_JINK;
        return;
    }
    m_pcObjControlling->m_sState.StopTurn();
    m_pcObjControlling->m_sState.m_dwControls = 0;
    DWORD dwNow = g_pcTime->GetNow();
    if (m_dwDodgeTime < dwNow)
    {
        m_sParams.m_cInitialMode = MODE_ATTACK;
        m_dwModeTime = m_sParams.m_iMsToReturnFire + dwNow;
        SetEngine();
    }
}

// FUNCTION: AOA_2_8_0 0x4e6a20
// ?TickMode5@CRobotAI@@UAEXXZ
void CRobotAI::TickMode5()
{
    SAimPoint sPoint;
    sPoint.m_vPos.x = m_vHome.x;
    sPoint.m_vPos.y = m_vHome.y;
    sPoint.m_vPos.z = m_vHome.z;
    sPoint.m_vVelocity.x = 0;
    sPoint.m_vVelocity.y = 0;
    sPoint.m_vVelocity.z = 0;
    TurnTo(&sPoint, 1.0f, m_fCruiseSpeed * 0.86f);
    m_pcObjControlling->m_sState.m_dwControls |= 2;
    m_pcObjControlling->m_sState.m_dwControls &= ~0x40;
    m_pcObjControlling->m_sState.m_dwControls |= 1;
    m_pcObjControlling->m_sState.m_dwControls &= ~0x20;
    m_pcObjControlling->m_sState.m_sThrottle = (short)m_sParams.m_fWaypointSpeed;
    if (m_fHomeDist < m_fWaypointRange)
    {
        m_pcObjControlling->m_sState.m_dwControls &= ~1;
        m_pcObjControlling->m_sState.m_dwControls |= 0x80;
        m_sParams.m_cInitialMode = MODE_IDLE;
    }
}

// A random roll rate (placeholder name).
static inline int RandRoll(CRandom* pcRandom, CGameShip* pcShip)
{
    int iMin = -pcShip->m_sState.m_usTurnRateZ;
    return pcRandom->RandRange(iMin, pcShip->m_sState.m_usTurnRateZ);
}

// FUNCTION: AOA_2_8_0 0x4e6b10
// ?Jink@CRobotAI@@QAEXXZ
void CRobotAI::Jink()
{
    m_dwModeTime = g_pcTime->GetNow() + m_sParams.m_iMsToNextJink;
    int iX = g_pcRandom->RandRange(-m_pcObjControlling->m_sState.m_usTurnRateX, m_pcObjControlling->m_sState.m_usTurnRateX);
    int iMinY = -m_pcObjControlling->m_sState.m_usTurnRateY;
    int iY = g_pcRandom->RandRange(iMinY, m_pcObjControlling->m_sState.m_usTurnRateY);
    int iZ = RandRoll(g_pcRandom, m_pcObjControlling);
    m_pcObjControlling->m_sState.SetTurn(iX * 0.33333334f, iY * 0.33333334f, iZ * 0.25f);
    m_pcObjControlling->m_sState.m_dwControls |= g_pcRandom->RandBit() ? 1 : 0x20;
}
