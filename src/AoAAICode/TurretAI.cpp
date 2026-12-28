// What aims and fires a turret (0x4E9410-0x4E9E7A; the original file name is
// unknown, directory ..\..\Src\AoAAICode).
#include <math.h>
#include "AoAGame.h"
#include "GfxItemBase.hpp"
#include "GunSystemData.hpp"
#include "ObjectAI.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#define SCAN_TIME 500u          // ms
#define MAX_TARGET_TIME 10000u  // ms on one target
#define NEAR_DIST 15000.0f
#define NEAR_ANGLE 0.174532f  // 10 degrees
#define FAR_ANGLE 0.034906f   // 2 degrees
#if AOA_VERSION >= AOA_2_9_2
#define TURN_RATE 60.0f  // degrees a second
#define RADIANS_PER_DEGREE 0.017453292f
// Where the red team's base is; the blue one's has the same z below 0.
#define BASE_X 9961.0f
#define BASE_Y -1543.0f
#define BASE_Z 202509.0f
#define LEAD_FACTOR 0.7f  // of the way that the target flies until the hit
#else
#define TURN_RATE 0.78539816f  // 45 degrees a second
#endif

// FUNCTION: AOA_2_8_0 0x4E9410
// ??0CTurretAI@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4E9490
// ?GetKind@CTurretAI@@UAEHXZ
// FUNCTION: AOA_2_8_0 0x4E94C0
// ??1CTurretAI@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4E9E70
// ??_ECTurretAI@@WCLI@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4E94A0
// ??_GCTurretAI@@UAEPAXI@Z
CTurretAI::CTurretAI() {
  m_bShipGun = false;
#if AOA_VERSION >= AOA_2_9_2
  m_bTeamChosen = false;
#endif
}

// FUNCTION: AOA_2_8_0 0x4E9520
// ?SetTarget@CTurretAI@@UAEXPAVCGameShip@@@Z
void CTurretAI::SetTarget(CGameShip* pcTarget) {
  if (CObjectAI::m_pcTarget != pcTarget) {
    g_cLog.Printf(
        "WARNING (CTurretAI::SetTarget) should not be called directly.");
    CObjectAI::m_pcTarget = pcTarget;
  }
}

// FUNCTION: AOA_2_8_0 0x4E9550
// ?ChangeTarget@CTurretAI@@UAE_NPAVCGameShip@@@Z
bool CTurretAI::ChangeTarget(CGameShip* pcTarget) {
  bool bChanged = CTargetSeeker::ChangeTarget(pcTarget);
  if (bChanged) {
    CGunSystemData* pcGun = GetGun();
    if (pcGun) {
      pcGun->SetTriggered(false);
      pcGun->m_bTurretFire = false;
      if (m_bShipGun) {
        CGfxItemBase* pcGfx = (CGfxItemBase*)GetGfxLink(pcGun);
        if (pcGfx) {
          CModelFrame* pcFrame = &pcGfx->m_cNode.m_cFrame;
          pcFrame->m_vSpeed.y = 0.0f;
          pcFrame->SetSpin(0.0f, 0.0f, false, 0.0f);
          pcFrame->m_vSpeed.z = 0.0f;
        }
      }
    }
    if (!m_bShipGun) {
      CGameShip* pcShip = m_pcObjControlling;
      pcShip->m_sState.m_dwControls &= ~CONTROL_FIRE;
      pcShip->m_sState.StopTurning();
    }
  }
  return bChanged;
}

// FUNCTION: AOA_2_8_0 0x4E9610
// ?GetGfx@CTurretAI@@UAEPAVCGfxItemBase@@XZ
CGfxItemBase* CTurretAI::GetGfx() {
  if (m_bShipGun) {
    if (m_pcSystem) return (CGfxItemBase*)GetGfxLink(m_pcSystem);
  } else if (m_pcObjControlling)
    return (CGfxItemBase*)m_pcObjControlling->m_pcGfxObj;
  return NULL;
}

// turns a vector into the frame's own axes
inline void ToLocal(const CFrame* pcFrame, CVector* pvVec) {
#if AOA_VERSION >= AOA_2_9_2
  pvVec->Set(((*pvVec).x * pcFrame->m_vRight.x) +
                 (*pvVec).y * pcFrame->m_vRight.y +
                 (*pvVec).z * pcFrame->m_vRight.z,
             ((*pvVec).x * pcFrame->m_vUp.x) + (*pvVec).y * pcFrame->m_vUp.y +
                 (*pvVec).z * pcFrame->m_vUp.z,
             ((*pvVec).x * pcFrame->m_vDir.x) + (*pvVec).y * pcFrame->m_vDir.y +
                 (*pvVec).z * pcFrame->m_vDir.z);
#else
  pvVec->Set((*pvVec).x * pcFrame->m_vRight.x +
                 (*pvVec).y * pcFrame->m_vRight.y +
                 (*pvVec).z * pcFrame->m_vRight.z,
             (*pvVec).x * pcFrame->m_vUp.x + (*pvVec).y * pcFrame->m_vUp.y +
                 (*pvVec).z * pcFrame->m_vUp.z,
             (*pvVec).x * pcFrame->m_vDir.x + (*pvVec).y * pcFrame->m_vDir.y +
                 (*pvVec).z * pcFrame->m_vDir.z);
#endif
}

// Sets whether the gun points well enough at a target so far away: the nearer
// the target, the larger the angle that is still good.
inline void CTurretAI::CheckAim(float fDist) {
  float fNear = (NEAR_DIST - fDist) * (1.0f / NEAR_DIST);
  if (fNear < 0.0f) fNear = 0.0f;
  float fAngle = m_cTurn.m_fAngle;
  m_bOnTarget =
      fAngle < fNear * NEAR_ANGLE + (FAR_ANGLE - fNear * FAR_ANGLE) ? 1 : 0;
}

// FUNCTION: AOA_2_8_0 0x4E9660
// ?DoTick@CTurretAI@@UAEXXZ
void CTurretAI::DoTick() {
  CObjectAI::DoTick();
  if (m_bRemove) return;
  CGameShip* pcShip = m_pcObjControlling;
  if (!pcShip) {
    g_cLog.Printf("WARNING CTurretAI::DoTick m_pcObjControlling is NULL");
    return;
  }
  CSceneObj* pcSystems = pcShip->GetSceneObj();
  if (!pcSystems) {
    g_cLog.Printf("WARNING CTurretAI::DoTick SceneObj not found");
    return;
  }
  CGunSystemData* pcGun = GetGun();
  if (!pcGun) {
    pcGun = (CGunSystemData*)pcSystems->GetSystemItem(ceSystemGun, 0u);
    if (pcGun)
      m_pcSystem = pcGun;
    else {
      g_cLog.Printf("WARNING CTurretAI::DoTick I'm a turret with no gun! [%s]",
                    pcShip->GetName());
      return;
    }
  }
  CGfxItemBase* pcGfx = (CGfxItemBase*)GetGfxLink(pcGun);

  // Now and then: let go of a target that the gun cannot hit any more or has
  // had for long enough
  CTargetingAI* pcTargeting = CTargetSeeker::m_pcTargeting;
#if AOA_VERSION >= AOA_2_9_2
  DWORD dwNow = g_cFrameStats.m_dwTime;
  if (!m_bTeamChosen) {
    if (pcShip->GetState()->DistanceTo(BASE_X, BASE_Y, BASE_Z) <
        pcShip->GetState()->DistanceTo(BASE_X, BASE_Y, -BASE_Z)) {
      CTeam* pcTeam = g_pcWorld->m_pcteamHdlr->Find("red");
      if (pcTeam && pcTargeting) pcTargeting->AddTeam(pcTeam->m_dwTag);
    } else {
      CTeam* pcTeam = g_pcWorld->m_pcteamHdlr->Find("blue");
      if (pcTeam && pcTargeting) pcTargeting->AddTeam(pcTeam->m_dwTag);
    }
    m_bTeamChosen = true;
  }
  if (m_dwScanTime < dwNow && pcTargeting) {
#else
  if (m_dwScanTime < g_cFrameStats.m_dwTime && pcTargeting) {
    DWORD dwNow = g_cFrameStats.m_dwTime;
#endif
    m_dwScanTime = dwNow + SCAN_TIME;
    CGameShip* pcOld = GetTarget();
    if (!pcGun) pcShip->GetDamageLevel();
    if (pcOld) {
      if (!pcTargeting->CanHit(pcGfx, pcOld, false)) {
        ChangeTarget(NULL);
#if AOA_VERSION >= AOA_2_9_2
        if (GetTarget() == pcOld) return;
#endif
        return;
      }
      if (dwNow - m_dwTargetTime > MAX_TARGET_TIME) {
        ChangeTarget(NULL);
        m_bFree = true;
        return;
      }
    } else {
      m_bFree = true;
      return;
    }
  }

  // fire as fast as the gun can
  CGameShip* pcTarget = GetTarget();
  SShipSystemState sState;
  pcGun->GetState(&sState);
  pcGun->SetRate(sState.m_fMaxChargePerSec / sState.m_fMaxCharge);
  float fSpeed = pcGun->m_usMuzzleSpeed;
  if (pcShip->m_iDormant == SHIP_AWAKE && !g_pcWorld->m_bTrackTerrain &&
      pcTarget) {
    // a gun on a ship: only the gun turns, and the shot starts with the ship's
    // velocity
    if (m_bShipGun) {
      CGfxKtx* pcShipNode = &((CGfxItemBase*)pcShip->GetGfxObj())->m_cNode;
      CVector& rvTargetSpeed =
          ((CGfxItemBase*)pcTarget->GetGfxObj())->m_cNode.m_vVelocity;
      pcGfx->m_cNode.m_vVelocity = pcShipNode->m_vVelocity;
      SShotPrediction sShot;
      m_cPredictor.Predict(&sShot, pcGfx, (CGfxItemBase*)pcTarget->GetGfxObj(),
                           fSpeed);
      if (sShot.m_iResult == SShotPrediction::SHOT_NEAR ||
          sShot.m_iResult == SShotPrediction::SHOT_INRANGE) {
        CVector vDir;
        vDir.SetDiff(sShot.m_vPos, *(CVector*)pcGfx->GetWorldPos());
#if AOA_VERSION >= AOA_2_9_2
        float fDist = vDir.GetLenRoot();
#else
        float fDist = vDir.NormalizeSafe();
#endif
        if (fDist >= MIN_VECTOR_LEN) {
#if AOA_VERSION >= AOA_2_9_2
          CVector vLead(pcTarget->GetState()->m_vAccel.x,
                        pcTarget->GetState()->m_vAccel.y,
                        pcTarget->GetState()->m_vAccel.z);
          float fLead = sShot.m_fTime * LEAD_FACTOR;
          vLead *= fLead;
          vDir += vLead;
          vDir.NormalizeNonZero();
#endif
          ToLocal(pcShipNode->GetMatrix(), &vDir);
#if AOA_VERSION >= AOA_2_9_2
          float fDegrees = g_pcWorld->m_fTurretOcv * TURN_RATE;
          float fRate = (fDegrees * RADIANS_PER_DEGREE);
#endif
          m_cTurn.TurnFrame((CGfxObj*)pcGfx,
#if AOA_VERSION >= AOA_2_9_2
                            CVector(fRate, fRate, fRate), &vDir,
#else
                            CVector(TURN_RATE, TURN_RATE, TURN_RATE), &vDir,
#endif
                            rvTargetSpeed);
          CheckAim(fDist);
        } else
          m_bOnTarget = false;
      } else
        m_bOnTarget = false;
      if (m_bOnTarget && pcGun->GetLevel() > 0.0f) {
        if (!pcGun->IsTriggered()) pcGun->RandomizeReload();
        pcGun->SetTriggered(true);
        pcGun->m_bTurretFire = true;
      } else {
        pcGun->SetTriggered(false);
        pcGun->m_bTurretFire = false;
      }
    } else {
      // a turret of its own turns as a whole and fires by its controls
      SShotPrediction sShot;
      m_cPredictor.Predict(&sShot, pcGfx, (CGfxItemBase*)pcTarget->GetGfxObj(),
                           fSpeed);
      if (sShot.m_iResult == SShotPrediction::SHOT_NEAR ||
          sShot.m_iResult == SShotPrediction::SHOT_INRANGE) {
        CVector vDir;
        vDir.SetDiff(sShot.m_vPos,
                     ((CGfxItemBase*)pcShip->GetGfxObj())->m_cNode.GetPos());
        float fDist = vDir.NormalizeSafe();
        if (fDist >= MIN_VECTOR_LEN) {
          m_cTurn.TurnShip(pcShip, &vDir);
          CheckAim(fDist);
        } else
          m_bOnTarget = false;
      } else
        m_bOnTarget = false;
      if (m_bOnTarget)
        pcShip->GetState()->m_dwControls |= CONTROL_FIRE;
      else
        pcShip->GetState()->m_dwControls &= ~CONTROL_FIRE;
    }
    return;
  }
  pcShip->GetState()->m_dwControls &= ~CONTROL_FIRE;
  if (pcGun) pcGun->SetTriggered(false);
}

// FUNCTION: AOA_2_8_0 0x4E9CB0
// ?SetObjectControlling@CTurretAI@@UAEXPAVCGameShip@@@Z
void CTurretAI::SetObjectControlling(CGameShip* pcShip) {
  if (!pcShip) {
    g_cLog.Printf("WARNING CTurretAI::SetObjectControlling Null object");
    return;
  }
  if (pcShip == m_pcObjControlling) return;
  CObjectAI::SetObjectControlling(pcShip);
  CObjectAI* pcParentAI = pcShip->m_pcAI;
  CShipSystem* pcSystem = m_pcSystem;
  CTargetingAI* pcTargeting;
  if (pcShip->m_pcSceneObj &&
      pcShip->m_pcSceneObj->m_iObjClass == OBJCLASS_CAPSHIP) {
    pcTargeting = pcParentAI ? pcParentAI->GetTargeting() : NULL;
    if (!pcTargeting) {
      g_cLog.Printf(
          "WARNING: (CTurretAI::SetObjectControlling) parent object(%s) "
          "targetingAI is not initialized yet!",
          pcShip->m_szName);
      pcParentAI->Start();
      pcTargeting = pcParentAI->m_pcTargeting;
    }
    m_bShipGun = true;
  } else {
    Start();
    pcTargeting = CObjectAI::m_pcTargeting;
    m_bShipGun = false;
  }
  SetTargeting(pcTargeting);
  if (pcTargeting) {
    CGfxItemBase* pcShipGfx = (CGfxItemBase*)pcShip->m_pcGfxObj;
    CGfxItemBase* pcGfx =
        pcSystem ? (CGfxItemBase*)GetGfxLink(pcSystem) : pcShipGfx;
    if (pcShipGfx && pcGfx) {
      const CVector& rvShip = pcShipGfx->GetWorldPosRef();
      const CVector& rvGfx = pcGfx->GetWorldPosRef();
      CVector vOffset(rvGfx.x - rvShip.x, rvGfx.y - rvShip.y,
                      rvGfx.z - rvShip.z);
      pcTargeting->SetOffset(&vOffset);
    }
  }
}

// TEMPLATE: AOA_2_8_0 0x4E9E10
// ?GetItemAt@?$CPtrDataList@VCShipSystem@@@@QAEPAVCShipSystem@@I@Z

#if AOA_VERSION >= AOA_2_9_2
DWORD g_dwUnused15;  // nothing in the exe refers to it
#endif
