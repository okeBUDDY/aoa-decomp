// What flies a ship by a script (0x4e5260-0x4e6413, original directory
// D:\dv\aoa\src\AoAAICode).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "LogFile.hpp"
#include "Timer.hpp"
#include "GfxObj.hpp"
#include "Params.hpp"
#include "ShotPredictor.hpp"
#include "AIScript.hpp"

extern CTimer* g_pcTime;                // 0x5e350c
extern CAOAWorld* g_pcWorld;               // 0x5e34f4

// FUNCTION: AOA_2_8_0 0x4e5260
// ?Reset@SAIParams@@QAEXXZ
void SAIParams::Reset()
{
    Clear();
}

// FUNCTION: AOA_2_8_0 0x4e52c0
// ??0CObjectAI@@QAE@XZ
CObjectAI::CObjectAI()
{
    m_bUnk288 = false;
    m_pcNext = NULL;
    m_pcScript = NULL;
    m_pcObjControlling = NULL;
    m_bRemove = false;
    m_bUnkdd = false;
    m_dwScanTime = 0;
    m_dwUnk6c = 0;
    m_dwUnk70 = 0;
    m_dwUnk74 = 0;
    m_pcTarget = NULL;
    m_fECMRatio = 0;
    m_fAccuracy = 0;
    m_dwUnkd4 = 0;
    m_dwUnkd8 = 0;
    m_iTargetDist = 0;
    m_fECMEffect = g_pcWorld->m_fECMEffectiveness / 100.0f;
    m_fScanWeight = g_pcWorld->m_fAIScanWeight;
    m_fFastSpeed = g_pcWorld->m_fAIFastSpeed;
    m_fFastFactor = g_pcWorld->m_fAIFastFactor;
    m_fMaxAccuracy = 1.0f;
    strcpy(m_szName, "---");
    m_iUnk08 = 0;
    g_pcWorld->GetParams()->GetValue("DISTANCETOWAYPOINTENGINEHAPPY", &m_fWaypointRange);
    m_pcPredictor = new CShotPredictor;
    m_bUnk288 = false;
    m_bUnk289 = true;
    m_bOnTarget = false;
    m_pcSystem = NULL;
    m_vHome.x = 0;
    m_vHome.y = 0;
    m_vHome.z = 0;
    m_fHomeDist = 0;
    m_vWaypoint.x = 0;
    m_vWaypoint.y = 0;
    m_vWaypoint.z = 0;
    m_fCruiseSpeed = 0;
    m_vGuess.x = 0;
    m_vGuess.y = 0;
    m_vGuess.z = 0;
    m_pcPilot = NULL;
    m_dwWait = 0;
    m_fUnk298 = 0;
    m_pcTargeting = NULL;
    m_dwTeam = 0;
}

// SYNTHETIC: AOA_2_8_0 0x4e5500
// ??_GCObjectAI@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4e5520
// ??1CObjectAI@@UAE@XZ
CObjectAI::~CObjectAI()
{
    if (m_pcScript)
    {
        delete m_pcScript;
        m_pcScript = NULL;
    }
    if (m_pcPredictor)
    {
        delete m_pcPredictor;
        m_pcPredictor = NULL;
    }
    DeletePilot();
    if (m_pcTargeting)
    {
        delete m_pcTargeting;
        m_pcTargeting = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4e5600
// ?DoTick@CObjectAI@@UAEXXZ
void CObjectAI::DoTick()
{
    if (!m_pcObjControlling)
        return;
    UpdateTeam();
    if (m_pcTargeting)
        m_pcTargeting->Update(g_pcTime->m_dwNow);
    if (m_pcTarget)
    {
        // how well the target shows on the scanner
        float fRatio = g_pcWorld->GetECMShift(m_pcObjControlling->m_sState.DistanceTo(&m_pcTarget->m_sState),
            m_pcObjControlling->GetECCM(), m_pcTarget->GetECM(), m_fScanWeight, -1.0f);
        m_fECMRatio = fRatio;
        float fMax = m_fMaxAccuracy;
        m_fAccuracy = fMax;
        if (fRatio < 0)
            m_fAccuracy = fRatio * m_fECMEffect + fMax;
        if (m_pcTarget->m_sState.m_fSpeed > m_fFastSpeed)
            m_fAccuracy *= m_fFastFactor * m_pcTarget->m_sState.m_fSpeed;
        if (m_fAccuracy < 0)
            m_fAccuracy = 0;
        if (m_fAccuracy > m_fMaxAccuracy)
            m_fAccuracy = m_fMaxAccuracy;
    }
    switch (m_sParams.m_cInitialMode)
    {
    case 1:
        TickMode1();
        break;
    case 2:
        TickMode2();
        break;
    case 3:
        TickMode3();
        break;
    case MODE_WAYPOINT:
        TickWaypoint();
        break;
    case 5:
        TickMode5();
        break;
    case MODE_IDLE:
        TickIdle();
        break;
    case MODE_INTERCEPT:
        TickIntercept();
        break;
    case MODE_WAIT:
        TickWait();
        break;
    default:
        g_cLog.Printf("WARNING CPlayerAI::DoTick() bad AI mode[%d]", m_sParams.m_cInitialMode);
    }
}

// FUNCTION: AOA_2_8_0 0x4e57b0
// ?InitInterceptAI@CObjectAI@@QAEXPAVCGameShip@@@Z
void CObjectAI::InitInterceptAI(CGameShip* pcTarget)
{
    if (!m_pcPilot)
        m_pcPilot = new CAutoPilot;
    m_pcPilot->SetTarget(pcTarget);
}

// FUNCTION: AOA_2_8_0 0x4e5830
// ?InitInterceptAI@CObjectAI@@QAEXMKMPBUSAIWaypoint@@@Z
void CObjectAI::InitInterceptAI(float fSpeed, DWORD dwDelay, float fUnk298, const SAIWaypoint* psWaypoint)
{
    if (!m_pcPilot)
        m_pcPilot = new CAutoPilot;
    m_pcPilot->SetSpeed(fSpeed);
    m_pcPilot->SetPos(m_sIntercept.m_fX, m_sIntercept.m_fY, m_sIntercept.m_fZ);
    m_dwWait = dwDelay;
    m_fUnk298 = fUnk298;
    m_sParams.m_cInitialMode = MODE_INTERCEPT;
    m_sIntercept = *psWaypoint;
    g_cLog.Printf("CObjectAI::InitInterceptAI %f %f %f [%s]", m_sIntercept.m_fX, m_sIntercept.m_fY,
        m_sIntercept.m_fZ, m_sIntercept.m_cName.Str());
}

// FUNCTION: AOA_2_8_0 0x4e5950
// ?Start@CObjectAI@@QAEPAVCTargetingAI@@XZ
CTargetingAI* CObjectAI::Start()
{
    if (m_pcTargeting)
        return m_pcTargeting;
    m_pcTargeting = new CTargetingAI;
    UpdateTeam();
    if (m_pcObjControlling)
        m_pcTargeting->SetGfxObj(m_pcObjControlling->m_pLabel);
    return m_pcTargeting;
}

// FUNCTION: AOA_2_8_0 0x4e59e0
// ?SetObjectControlling@CObjectAI@@UAEXPAVCGameShip@@@Z
void CObjectAI::SetObjectControlling(CGameShip* pcShip)
{
    m_pcObjControlling = pcShip;
    UpdateTeam();
}

// FUNCTION: AOA_2_8_0 0x4e59f0
// ?UpdateTeam@CObjectAI@@UAE_NXZ
bool CObjectAI::UpdateTeam()
{
    if (!m_pcObjControlling || !m_pcObjControlling->m_pTeam)
        return false;
    DWORD dwTeam = m_pcObjControlling->m_pTeam->m_dwTag;
    if (dwTeam == m_dwTeam)
        return false;
    if (m_pcTargeting)
    {
        m_pcTargeting->RemoveTeam(m_dwTeam);
        m_pcTargeting->AddTeam(dwTeam);
    }
    m_dwTeam = dwTeam;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4e5a40
// ?SetGuess@CObjectAI@@QAEXMMM@Z
void CObjectAI::SetGuess(float fX, float fY, float fZ)
{
    m_vGuess.x = fX;
    m_vGuess.y = fY;
    m_vGuess.z = fZ;
}

// FUNCTION: AOA_2_8_0 0x4e5a70
// ?SetName@CObjectAI@@QAEXPBD@Z
void CObjectAI::SetName(const char* pcName)
{
    strcpy(m_szName, pcName);
}

// FUNCTION: AOA_2_8_0 0x4e5aa0
// ?GetThreat@CObjectAI@@QAEHPAVCGameShip@@@Z
int CObjectAI::GetThreat(CGameShip* pcShip)
{
    if (!pcShip)
        return 0;
    if (!m_pcObjControlling)
        return 0;
    int iThreat = pcShip->m_pTeam != m_pcObjControlling->m_pTeam ? 50 : -50;
    float fWeight = 2.0f;
    if (!(pcShip->m_sState.m_dwControls & 0x40))
        fWeight = 1.0f;
    if (GetAimAtMeCos(pcShip) + 0.005 > 1.0)
        iThreat += (int)(fWeight * 15.0f);
    if (iThreat > 100)
        iThreat = 100;
    else if (iThreat < -100)
        iThreat = -100;
    return iThreat;
}

// FUNCTION: AOA_2_8_0 0x4e5b60
// ?TurnTo@CObjectAI@@QAEXPBUSAimPoint@@MM@Z
void CObjectAI::TurnTo(const SAimPoint* psPoint, float fRate, float fSpeed)
{
    if (!psPoint)
        return;
    if (!m_pcObjControlling)
        return;
    SShipState& rsState = m_pcObjControlling->m_sState;
    float fDZ = psPoint->GetPosZ() - rsState.m_vPos.z;
    float fDY = psPoint->m_vPos.y - rsState.m_vPos.y;
    float fDX = psPoint->m_vPos.x - rsState.m_vPos.x;
    float fAhead = fDX * rsState.m_aafAxis[0][2] + fDY * rsState.m_aafAxis[1][2] + fDZ * rsState.m_aafAxis[2][2];
    float fVZ = psPoint->m_vVelocity.z - rsState.m_vVelocity.z;
    float fVY = psPoint->m_vVelocity.y - rsState.m_vVelocity.y;
    float fVX = psPoint->m_vVelocity.x - rsState.m_vVelocity.x;
    float fTime = fAhead / (fSpeed -
                   ((fVX * rsState.m_aafAxis[0][2] + fVY * rsState.m_aafAxis[1][2]) + fVZ * rsState.m_aafAxis[2][2]));
    float fX = (((fVY * rsState.m_aafAxis[1][0] + fVZ * rsState.m_aafAxis[2][0]) + fVX * rsState.m_aafAxis[0][0]) * fTime +
               ((fDX * rsState.m_aafAxis[0][0] + fDY * rsState.m_aafAxis[1][0]) + fDZ * rsState.m_aafAxis[2][0]))
               * 500.0f / fAhead;
    float fY = ((-((fVY * rsState.m_aafAxis[1][1] + fVZ * rsState.m_aafAxis[2][1]) + fVX * rsState.m_aafAxis[0][1])) * fTime +
               (-((fDY * rsState.m_aafAxis[1][1] + fDZ * rsState.m_aafAxis[2][1]) + fDX * rsState.m_aafAxis[0][1])))
               * 500.0f / fAhead;
    float fTurnX = (float)fabs(sin(atan2(fX, fAhead))) * 6.0f;
    float fTurnY = (float)fabs(sin(atan2(fY, fAhead))) * 6.0f;
    float fAim = m_sParams.m_fPredictorOpenFire * 500.0f;
    if (fAhead < 0)
    {
        // behind the ship: turn round as fast as possible
        if (rsState.m_dwPowerupType == 0)
        {
            rsState.m_dwPowerupType = 1;
            rsState.StopRoll();
        }
        fX = -fX;
        fY = -fY;
        fTurnX = 1.0f;
        fTurnY = 1.0f;
    }
    else
    {
        rsState.m_dwPowerupType = 0;
        if (fabs(fX * 0.002f) < fAim && fabs(fY * 0.002f) < fAim)
            m_bOnTarget = true;
        else
            m_bOnTarget = false;
    }
    rsState.m_dwCollisionEnd = 0;
    fTurnX *= fRate;
    fTurnY *= fRate;
    if (fX < 0)
        rsState.m_fTurnX = -(rsState.m_usTurnRateX * fTurnX);
    else
        rsState.m_fTurnX = rsState.m_usTurnRateX * fTurnX;
    if (fY < 0)
        rsState.m_fTurnY = rsState.m_usTurnRateY * fTurnY;
    else
        rsState.m_fTurnY = -(rsState.m_usTurnRateY * fTurnY);
}

// FUNCTION: AOA_2_8_0 0x4e5e40
// ?AquireHostileTarget@CObjectAI@@QAEPAVCGameShip@@XZ
CGameShip* CObjectAI::AquireHostileTarget()
{
    float fDist;
    float fX, fY, fZ;
    if (m_pcSystem)
    {
        CGfxObj* pcGfx = (CGfxObj*)m_pcSystem->LookUpLink(0x51870005);
        if (!pcGfx)
        {
            g_cLog.Printf("WARNING ::AquireHostileTarget GetGfxLink returned NULL");
            m_pcTarget = NULL;
            return NULL;
        }
        fX = pcGfx->GetWorldPos()->x;
        fY = pcGfx->GetWorldPos()->y;
        fZ = pcGfx->GetWorldPos()->z;
    }
    else
    {
        fX = m_pcObjControlling->m_sState.m_vPos.x;
        fY = m_pcObjControlling->m_sState.m_vPos.y;
        fZ = m_pcObjControlling->m_sState.m_vPos.z;
    }
    float fBest = m_sParams.m_fMaxAcquireRange2;
    m_pcTarget = NULL;
    m_iTargetDist = 0;
    int i;
    for (i = 0; i < g_pcWorld->m_ucMaxPlayers; i++)
    {
        CGameShip* pcShip = &g_pcWorld->m_acSelf[i];
        if (pcShip->m_bActive && pcShip->m_pTeam != m_pcObjControlling->m_pTeam && !pcShip->m_bChaseTarget)
        {
            float fDZ = pcShip->m_sState.m_vPos.z - fZ;
            float fDY = pcShip->m_sState.m_vPos.y - fY;
            float fDX = pcShip->m_sState.m_vPos.x - fX;
            fDist = fDX * fDX + fDY * fDY + fDZ * fDZ;
            if (fDist < fBest)
            {
                fBest = fDist;
                m_iTargetDist = (int)sqrt(fDist);
                m_pcTarget = pcShip;
            }
        }
    }
    for (i = 0; i < g_pcWorld->m_usMaxObjects; i++)
    {
        CGameShip* pcShip = g_pcWorld->GetShip(i);
        if (pcShip->m_bActive && pcShip->m_pTeam != m_pcObjControlling->m_pTeam && !pcShip->m_bChaseTarget && pcShip->m_bAITarget)
        {
            float fDZ = pcShip->m_sState.m_vPos.z - fZ;
            float fDY = pcShip->m_sState.m_vPos.y - fY;
            float fDX = pcShip->m_sState.m_vPos.x - fX;
            fDist = fDX * fDX + fDY * fDY + fDZ * fDZ;
            if (fDist < fBest)
            {
                fBest = fDist;
                m_iTargetDist = (int)sqrt(fDist);
                m_pcTarget = pcShip;
            }
        }
    }
    return m_pcTarget;
}

// FUNCTION: AOA_2_8_0 0x4e6060
// ?ProcessEvent@CObjectAI@@UAE_NPAUSAlliesTick@@@Z
bool CObjectAI::ProcessEvent(SAlliesTick* psEvent)
{
    if (m_pcScript)
        return m_pcScript->ProcessEvent(psEvent);
    return true;
}

// FUNCTION: AOA_2_8_0 0x4e6080
// ?TickWaypoint@CObjectAI@@UAEXXZ
void CObjectAI::TickWaypoint()
{
    float fX = m_pcObjControlling->m_sState.m_vPos.x;
    float fY = m_pcObjControlling->m_sState.m_vPos.y;
    float fZ = m_pcObjControlling->m_sState.m_vPos.z;
    if ((float)sqrt((fX - m_vWaypoint.x) * (fX - m_vWaypoint.x) + (fY - m_vWaypoint.y) * (fY - m_vWaypoint.y) +
        (fZ - m_vWaypoint.z) * (fZ - m_vWaypoint.z)) < m_fWaypointRange)
    {
        m_sParams.m_cInitialMode = MODE_IDLE;
        m_pcObjControlling->m_sState.m_dwControls &= ~1;
        m_pcObjControlling->m_sState.m_dwControls |= 0x80;
    }
    SAimPoint sPoint;
    sPoint.m_vPos = m_vWaypoint;
    sPoint.m_vVelocity.x = 0;
    sPoint.m_vVelocity.y = 0;
    sPoint.m_vVelocity.z = 0;
    TurnTo(&sPoint, 1.0f, m_fCruiseSpeed * 0.86f);
    m_pcObjControlling->m_sState.m_dwControls |= 2;
    m_pcObjControlling->m_sState.m_dwControls &= ~0x40;
    m_pcObjControlling->m_sState.m_sThrottle = (short)m_sParams.m_fWaypointSpeed;
    m_pcObjControlling->m_sState.m_dwControls |= 1;
}

inline void CObjectAI::DeletePilot()
{
    if (m_pcPilot)
    {
        delete m_pcPilot;
        m_pcPilot = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4e61a0
// ?TickIntercept@CObjectAI@@UAEXXZ
void CObjectAI::TickIntercept()
{
    if (m_pcPilot && m_pcObjControlling)
    {
        m_pcPilot->Update(m_pcObjControlling);
        if (m_pcPilot->HasArrived(100.0f))
        {
            g_cLog.Printf("Intercept Achieved");
            m_dwWaitTime = g_pcTime->m_dwNow;
            m_sParams.m_cInitialMode = MODE_WAIT;
        }
        return;
    }
    DeletePilot();
    m_sParams.m_cInitialMode = MODE_IDLE;
}

// FUNCTION: AOA_2_8_0 0x4e6220
// ?TickWait@CObjectAI@@UAEXXZ
void CObjectAI::TickWait()
{
    DWORD dwNow = g_pcTime->m_dwNow;
    DWORD dwGone = dwNow - m_dwWaitTime;
    m_dwWaitTime = dwNow;
    if (dwGone < m_dwWait)
    {
        m_dwWait -= dwGone;
        return;
    }
    m_sParams.m_cInitialMode = MODE_IDLE;
    DeletePilot();
}

// FUNCTION: AOA_2_8_0 0x4e6280
// ?GetPredictorAngleCos@CObjectAI@@QAEMPAVCGameShip@@@Z
float CObjectAI::GetPredictorAngleCos(CGameShip* pcShip)
{
    if (!m_pcObjControlling)
        return 0.0f;
    if (!m_pcObjControlling->m_pLabel)
        return 0.0f;
    if (!pcShip)
        return 0.0f;
    return GetPredictorAngleCos(m_pcObjControlling->m_pLabel, pcShip->m_pLabel);
}

// The dot product with the first vector passed by value (placeholder name)
static inline float DotCopy(D3DVECTOR vA, const D3DVECTOR& rvB)
{
    return (float)(vA.y * rvB.y) + vA.x * rvB.x + vA.z * rvB.z;
}

// FUNCTION: AOA_2_8_0 0x4e62d0
// ?GetPredictorAngleCos@CObjectAI@@QAEMPAVCGfxItemBase@@0@Z
float CObjectAI::GetPredictorAngleCos(CGfxItemBase* pcSelf, CGfxItemBase* pcTgt)
{
    if (!m_pcPredictor)
    {
        g_cLog.Printf("WARNING CObjectAI::GetPredictorAngleCos m_pcPredictor null");
        return 0.0f;
    }
    SShotPrediction sShot;
    m_pcPredictor->Predict(&sShot, pcSelf, pcTgt, 4600.0f);
    if (sShot.m_iResult != SShotPrediction::SHOT_NEAR && sShot.m_iResult != SShotPrediction::SHOT_INRANGE)
        return 0.0f;
    CVector vTo;
    vTo.SetDiff(sShot.m_vPos, *(CVector*)&pcSelf->m_cNode.m_cFrame.m_vPos);
    CVector vDir(*(CVector*)&pcSelf->m_cNode.m_cFrame.m_vDir);
    return DotCopy(vTo, vDir) / (vDir.GetLength() * vTo.GetLength());
}
