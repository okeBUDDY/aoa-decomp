// What aims and fires a turret (0x4e9410-0x4e9e7a; the original file name is
// unknown, directory ..\..\Src\AoAAICode).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAGame.h"
#include "GfxItemBase.hpp"
#include "GunSystemData.hpp"
#include "ObjectAI.hpp"

#define GUN_GROUP       12              // of a ship's systems
#define CLASS_SHIP      0x5002          // CSceneObj::m_iObjClass
#define CONTROL_FIRE    0x40            // SShipState::m_dwControls
#define SCAN_TIME       500             // ms
#define MAX_TARGET_TIME 10000           // ms on one target
#define NEAR_DIST       15000.0f
#define NEAR_ANGLE      0.174532f       // 10 degrees
#define FAR_ANGLE       0.034906f       // 2 degrees
#define TURN_RATE       0.78539816f      // 45 degrees a second

// FUNCTION: AOA_2_8_0 0x4e9410
// ??0CTurretAI@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4e9490
// ?GetKind@CTurretAI@@UAEHXZ
// FUNCTION: AOA_2_8_0 0x4e94c0
// ??1CTurretAI@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4e9e70
// ??_ECTurretAI@@WCLI@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4e94a0
// ??_GCTurretAI@@UAEPAXI@Z
CTurretAI::CTurretAI()
{
    m_bShipGun = false;
}

// FUNCTION: AOA_2_8_0 0x4e9520
// ?SetTarget@CTurretAI@@UAEXPAVCGameShip@@@Z
void CTurretAI::SetTarget(CGameShip* pcTarget)
{
    if (CObjectAI::m_pcTarget != pcTarget)
    {
        g_cLog.Printf("WARNING (CTurretAI::SetTarget) should not be called directly.");
        CObjectAI::m_pcTarget = pcTarget;
    }
}

// FUNCTION: AOA_2_8_0 0x4e9550
// ?ChangeTarget@CTurretAI@@UAE_NPAVCGameShip@@@Z
bool CTurretAI::ChangeTarget(CGameShip* pcTarget)
{
    bool bChanged = CTargetSeeker::ChangeTarget(pcTarget);
    if (bChanged)
    {
        CGunSystemData* pcGun = GetGun();
        if (pcGun)
        {
            pcGun->SetTriggered(false);
            pcGun->m_bTurretFire = false;
            if (m_bShipGun)
            {
                CGfxItemBase* pcGfx = (CGfxItemBase*)GetGfxLink(pcGun);
                if (pcGfx)
                {
                    CModelFrame* pcFrame = &pcGfx->m_cNode.m_cFrame;
                    pcFrame->m_vSpeed.y = 0.0f;
                    pcFrame->SetSpin(0.0f, 0.0f, false, 0.0f);
                    pcFrame->m_vSpeed.z = 0.0f;
                }
            }
        }
        if (!m_bShipGun)
        {
            CGameShip* pcShip = m_pcObjControlling;
            pcShip->m_sState.m_dwControls &= ~CONTROL_FIRE;
            pcShip->m_sState.StopRoll();
        }
    }
    return bChanged;
}

// FUNCTION: AOA_2_8_0 0x4e9610
// ?GetGfx@CTurretAI@@UAEPAVCGfxItemBase@@XZ
CGfxItemBase* CTurretAI::GetGfx()
{
    if (m_bShipGun)
    {
        if (m_pcSystem)
            return (CGfxItemBase*)GetGfxLink(m_pcSystem);
    }
    else if (m_pcObjControlling)
        return (CGfxItemBase*)m_pcObjControlling->m_pLabel;
    return NULL;
}

// turns a vector into the frame's own axes
inline void ToLocal(const CFrame* pcFrame, D3DVECTOR* pvVec)
{
    float fZ = (pcFrame->m_vDir.y * pvVec->y + pcFrame->m_vDir.z * pvVec->z) + pcFrame->m_vDir.x * pvVec->x;
    float fY = (pcFrame->m_vUp.y * pvVec->y + pcFrame->m_vUp.z * pvVec->z) + pcFrame->m_vUp.x * pvVec->x;
    float fX = (pcFrame->m_vRight.y * pvVec->y + pcFrame->m_vRight.z * pvVec->z) + pcFrame->m_vRight.x * pvVec->x;
    pvVec->x = fX;
    pvVec->y = fY;
    pvVec->z = fZ;
}

inline void CTurretAI::CheckAim(float fDist)
{
    float fNear = (NEAR_DIST - fDist) * (1.0f / NEAR_DIST);
    if (fNear < 0.0f)
        fNear = 0.0f;
    float fAngle = m_cTurn.m_fAngle;
    m_bOnTarget = fAngle < fNear * NEAR_ANGLE + (FAR_ANGLE - fNear * FAR_ANGLE) ? 1 : 0;
}

// FUNCTION: AOA_2_8_0 0x4e9660
// ?DoTick@CTurretAI@@UAEXXZ
void CTurretAI::DoTick()
{
    CObjectAI::DoTick();
    if (m_bRemove)
        return;
    CGameShip* pcShip = m_pcObjControlling;
    if (!pcShip)
    {
        g_cLog.Printf("WARNING CTurretAI::DoTick m_pcObjControlling is NULL");
        return;
    }
    CSceneObj* pcSystems = pcShip->m_pcSceneObj;
    if (!pcSystems)
    {
        g_cLog.Printf("WARNING CTurretAI::DoTick SceneObj not found");
        return;
    }
    CGunSystemData* pcGun = GetGun();
    if (!pcGun)
    {
        pcGun = (CGunSystemData*)pcSystems->GetSystemItem(GUN_GROUP, 0);
        if (pcGun)
            m_pcSystem = pcGun;
        else
        {
            g_cLog.Printf("WARNING CTurretAI::DoTick I'm a turret with no gun! [%s]", pcShip->m_szName);
            return;
        }
    }
    CGfxItemBase* pcGfx = (CGfxItemBase*)pcGun->LookUpLink(0x51870005);

    CTargetingAI* pcTargeting = CTargetSeeker::m_pcTargeting;
    if (m_dwScanTime < g_cFrameStats.m_dwTime && pcTargeting)
    {
        DWORD dwNow = g_cFrameStats.m_dwTime;
        m_dwScanTime = dwNow + SCAN_TIME;
        CGameShip* pcOld = GetTarget();
        if (!pcGun)
            pcShip->GetDamageLevel();
        if (pcOld)
        {
            if (!pcTargeting->CanHit(pcGfx, pcOld, false))
            {
                ChangeTarget(NULL);
                return;
            }
            if (dwNow - m_dwTargetTime > MAX_TARGET_TIME)
            {
                ChangeTarget(NULL);
                m_bFree = true;
                return;
            }
        }
        else
        {
            m_bFree = true;
            return;
        }
    }

    CGameShip* pcTarget = CTargetSeeker::m_pcTarget;
    SShipSystemState sState;
    pcGun->GetState(&sState);
    pcGun->SetRate(sState.m_fMaxRate / sState.m_fCapacity);
    float fSpeed = pcGun->m_usMuzzleSpeed;
    if (pcShip->m_iDormant == -1 && !g_pcWorld->m_bTrackTerrain && pcTarget)
    {
        if (m_bShipGun)
        {
            CGfxKtx* pcShipNode = &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode;
            CVector& rvTargetSpeed = ((CGfxItemBase*)pcTarget->m_pLabel)->m_cNode.m_vVelocity;
            pcGfx->m_cNode.m_vVelocity = pcShipNode->m_vVelocity;
            SShotPrediction sShot;
            m_cPredictor.Predict(&sShot, pcGfx, (CGfxItemBase*)pcTarget->m_pLabel, fSpeed);
            if (sShot.m_iResult == SShotPrediction::SHOT_NEAR || sShot.m_iResult == SShotPrediction::SHOT_INRANGE)
            {
                CVector vDir;
                vDir.SetDiff(sShot.m_vPos, *(CVector*)pcGfx->GetWorldPos());
                float fDist = vDir.NormalizeSafe();
                if (fDist >= MIN_VECTOR_LEN)
                {
                    ToLocal(&pcShipNode->m_cFrame, &vDir);
                    m_cTurn.TurnFrame((CGfxObj*)pcGfx, CVector(TURN_RATE, TURN_RATE, TURN_RATE), &vDir,
                                      rvTargetSpeed);
                    CheckAim(fDist);
                }
                else
                    m_bOnTarget = false;
            }
            else
                m_bOnTarget = false;
            if (m_bOnTarget && pcGun->m_fLevel > 0.0f)
            {
                if (!pcGun->IsTriggered())
                    pcGun->RandomizeReload();
                pcGun->SetTriggered(true);
                pcGun->m_bTurretFire = true;
            }
            else
            {
                pcGun->SetTriggered(false);
                pcGun->m_bTurretFire = false;
            }
        }
        else
        {
            SShotPrediction sShot;
            m_cPredictor.Predict(&sShot, pcGfx, (CGfxItemBase*)pcTarget->m_pLabel, fSpeed);
            if (sShot.m_iResult == SShotPrediction::SHOT_NEAR || sShot.m_iResult == SShotPrediction::SHOT_INRANGE)
            {
                CVector vDir;
                vDir.SetDiff(sShot.m_vPos, ((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetPos());
                float fDist = vDir.NormalizeSafe();
                if (fDist >= MIN_VECTOR_LEN)
                {
                    m_cTurn.TurnShip(pcShip, &vDir);
                    CheckAim(fDist);
                }
                else
                    m_bOnTarget = false;
            }
            else
                m_bOnTarget = false;
            if (m_bOnTarget)
                pcShip->m_sState.m_dwControls |= CONTROL_FIRE;
            else
                pcShip->m_sState.m_dwControls &= ~CONTROL_FIRE;
        }
        return;
    }
    pcShip->m_sState.m_dwControls &= ~CONTROL_FIRE;
    if (pcGun)
        pcGun->SetTriggered(false);
}

// FUNCTION: AOA_2_8_0 0x4e9cb0
// ?SetObjectControlling@CTurretAI@@UAEXPAVCGameShip@@@Z
void CTurretAI::SetObjectControlling(CGameShip* pcShip)
{
    if (!pcShip)
    {
        g_cLog.Printf("WARNING CTurretAI::SetObjectControlling Null object");
        return;
    }
    if (pcShip == m_pcObjControlling)
        return;
    CObjectAI::SetObjectControlling(pcShip);
    CObjectAI* pcParentAI = pcShip->m_pcAI;
    CShipSystem* pcSystem = m_pcSystem;
    CTargetingAI* pcTargeting;
    if (pcShip->m_pcSceneObj && pcShip->m_pcSceneObj->m_iObjClass == CLASS_SHIP)
    {
        pcTargeting = pcParentAI ? pcParentAI->GetTargeting() : NULL;
        if (!pcTargeting)
        {
            g_cLog.Printf("WARNING: (CTurretAI::SetObjectControlling) parent object(%s) targetingAI is not initialized yet!",
                          pcShip->m_szName);
            pcParentAI->Start();
            pcTargeting = pcParentAI->m_pcTargeting;
        }
        m_bShipGun = true;
    }
    else
    {
        Start();
        pcTargeting = CObjectAI::m_pcTargeting;
        m_bShipGun = false;
    }
    SetTargeting(pcTargeting);
    if (pcTargeting)
    {
        CGfxItemBase* pcShipGfx = (CGfxItemBase*)pcShip->m_pLabel;
        CGfxItemBase* pcGfx = pcSystem ? (CGfxItemBase*)GetGfxLink(pcSystem) : pcShipGfx;
        if (pcShipGfx && pcGfx)
        {
            const CVector& rvShip = pcShipGfx->GetWorldPosRef();
            const CVector& rvGfx = pcGfx->GetWorldPosRef();
            CVector vOffset(rvGfx.x - rvShip.x, rvGfx.y - rvShip.y, rvGfx.z - rvShip.z);
            pcTargeting->SetOffset(&vOffset);
        }
    }
}

// TEMPLATE: AOA_2_8_0 0x4e9e10
// ?GetItemAt@?$CPtrDataList@VCShipSystem@@@@QAEPAVCShipSystem@@I@Z
