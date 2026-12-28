// Collisions between the game's ships, missiles, powerups and flags
// (0x4B5B60-0x4B8D40, original file Z:\Src\AoAIncludeCode\Collisions.cpp).
#include "Collisions.hpp"

#include "AOAStationDlg.h"
#include "AoAGame.h"
#include "AoAScene.h"
#include "AoA_Gunshot.hpp"
#include "AoA_SceneObj.hpp"
#include "ClientComm.h"
#include "FlagPlace.hpp"
#include "GfxItemBase.hpp"
#include "GfxObj.hpp"
#include "MissileSystemData.hpp"
#include "ObjectAI.hpp"
#include "Params.hpp"
#include "PtrDList.hpp"
#include "Random.hpp"
#include "ResMgr.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"

#define SHIELD_REST_TIME 100u   // ms before the same shield is hit again
#define POWERUP_REST_TIME 750u  // ms before a powerup can be taken again
#line 205 "Z:\\Src\\AoAIncludeCode\\Collisions.cpp"
#if AOA_VERSION >= AOA_2_8_2
#line 205 "D:\\dv\\aoa\\Src\\AoAIncludeCode\\Collisions.cpp"
#endif
#if AOA_VERSION >= AOA_2_9_2
#line 204 "C:\\dv\\aoa\\Src\\AoAIncludeCode\\Collisions.cpp"
#endif

// how fast a ship leaves a shield that it hit
#define BOUNCE_LEAST_SPEED 580.0f  // straight out, when it would be slower
#define BOUNCE_SPEED 1200.0f

#define FLAG_GUARD_DIST 5000.0f  // from a flag to where its guards appear
// of the warhead's range, how far beside its target a missile goes off
#define MISSILE_ASIDE_PART 0.3f
// of a missile near a ship that is not its target
#define OTHER_SHIP_RANGE 400.0f
#define OTHER_SHIP_ASIDE 80.0f
#define BOUNCE_PART 0.6f  // the speed that two ships keep
#define REPAIR_RATE 0.1f  // CSceneObj's repair after POWERUP_REPAIR
#define REPAIR_POINTS 50.0f
#define WARP_LEAST_SPEED 100.0f  // a slower ship comes out nearer to the gate
// in front of the gate, in the direction of flight
#define WARP_EXIT_DIST 1000.0f

#define SHIELD_STEP_BACK 10.0f  // more than the way of one frame
#define TOUCH_SHAKE 0.05f       // how much a shield's push shakes a ship
#define SHAKE_DECAY 0.5f
#define SHAKE_TURN_PART 0.5f  // of the turning that a hit gives
#define POWERUP_SHIELD5_LEVEL 5.0f
#define POWERUP_SHIELD10_LEVEL 10.0f
#define POWERUP_SHIELD20_LEVEL 20.0f
#define MOST_REPAIRS 2  // systems that POWERUP_REPAIR repairs
// The hit of a collision from the change of the speed c:
// 0.0034 + 6e-5 c + 3e-8 c^2 - 3e-12 c^3, from HIT_LEAST to 1
#define HIT_BASE 0.0034f
#define HIT_PER_CHANGE 6e-5f
#define HIT_PER_CHANGE_SQ 3e-8f
#define HIT_PER_CHANGE_CUBE 3e-12f
#define HIT_LEAST 0.1f

// the texts of the hits, which build 2.9.2 doesn't log any more
#if AOA_VERSION >= AOA_2_9_2
#define LOG_DETAIL \
  if (false) g_cLog.Printf
#define LOG_SPEED(rvVel) GetSpeed(rvVel)
#else
#define LOG_DETAIL g_cLog.Printf
#define LOG_SPEED(rvVel) rvVel.GetLenRoot()
#endif

#define ARENA_WARP_LOG(szWhat) "WARNING ::CollideWithArenaWarp " szWhat " NULL"
#if AOA_VERSION >= AOA_2_9_2
#define WARP_LOG(szWhat) "WARNING ::CollideWithNodeWarp " szWhat " NULL"
#else
#define WARP_LOG(szWhat) "WARNING ::CollideWithWarp " szWhat " NULL"
#endif

// FUNCTION: AOA_2_8_0 0x4B5B60
// ??0CCollisions@@QAE@XZ
CCollisions::CCollisions() {
  m_lFlagTime = 0;
#if AOA_VERSION >= AOA_2_9_2
  m_bWarpMenu = false;
#endif
}

// FUNCTION: AOA_2_8_0 0x4B5B80
// ??1CCollisions@@QAE@XZ
CCollisions::~CCollisions() { Reset(); }

// FUNCTION: AOA_2_8_0 0x4B5DC0
// ?OnObjectCreated@CCollisions@@QAEXPAVCGameShip@@@Z
void CCollisions::OnObjectCreated(CGameShip* pcObject) {
  if (m_lFlagTime == 0)
    g_pcWorld->GetParams()->GetValue("FLAGDISABLEDFOR", &m_lFlagTime);
  CGameShip* pcShip = pcObject;
#if AOA_VERSION >= AOA_2_9_2
  if (!pcShip || !pcShip->m_bSolid ||
      pcShip->m_iTerrainType == TERRAIN_FLY_THROUGH)
    return;
#endif
  if (Find(m_cObjects, pcShip)) return;
  if (Find(m_cMissiles, pcShip)) return;
  CPtrDNode<SCollisionObj>* pcNode;
  if (pcShip->m_bMissile)
    pcNode = m_cMissiles.Add(new SCollisionObj(pcShip), true);
  else
    pcNode = m_cObjects.Add(new SCollisionObj(pcShip), true);
  pcNode->SetNodeID(pcShip->GetNetId());
}

// FUNCTION: AOA_2_8_0 0x4B6030
// ?OnObjectGone@CCollisions@@QAEXPAVCGameShip@@@Z
void CCollisions::OnObjectGone(CGameShip* pcShip) {
  CPtrDNode<SCollisionObj>* pcNode = Find(m_cObjects, pcShip);
  if (pcNode) {
    delete pcNode;
    return;
  }
  pcNode = Find(m_cMissiles, pcShip);
  if (pcNode) delete pcNode;
}

#define MAX_COLLISION_DIST 40000.0f  // other ships farther away are left out

// Takes a point back by a way.
static inline void MoveBack(CVector& rvPos, const CVector& rvWay) {
  rvPos.x -= rvWay.x;
  rvPos.y -= rvWay.y;
  rvPos.z -= rvWay.z;
}

#if AOA_VERSION >= AOA_2_9_2
// asks for the arenas that a warp gate leads to
inline void CCollisions::CollideWithArenaWarp(CGameShip* pcObj,
                                              CGameShip* pcWarp) {
  if (!pcObj) {
    g_cLog.Printf(ARENA_WARP_LOG("pcObj"));
    return;
  }
  if (!pcWarp) {
    g_cLog.Printf(ARENA_WARP_LOG("pcWarp"));
    return;
  }
  g_pcComm->RequestWarpTargets(pcWarp->GetName());
  m_bWarpMenu = true;
  g_pcSound->Play(ceSoundWARP1, SOUND_ONCE);
  g_pcComm->SendEmitSound(0u, g_pcWorld->GetSelf()->GetNetId(), ceSoundWARP1);
}

// the same with a gate that stops the ship
inline void CCollisions::CollideWithStopWarp(CGameShip* pcObj,
                                             CGameShip* pcWarp) {
  if (!pcObj) {
    g_cLog.Printf(ARENA_WARP_LOG("pcObj"));
    return;
  }
  if (!pcWarp) {
    g_cLog.Printf(ARENA_WARP_LOG("pcWarp"));
    return;
  }
  g_pcComm->RequestWarpTargets(pcWarp->GetName());
  pcObj->m_sState.SetVelocity(0.0f, 0.0f, 0.0f);
  m_bWarpMenu = true;
  g_pcSound->Play(ceSoundWARP1, SOUND_ONCE);
  g_pcComm->SendEmitSound(0u, g_pcWorld->GetSelf()->GetNetId(), ceSoundWARP1);
}

// FUNCTION: AOA_2_9_2 0x4B2EE0
// ?CollideObjects@CCollisions@@QAEXXZ
void CCollisions::CollideObjects() {
  UpdateMissiles();
#else
// FUNCTION: AOA_2_8_0 0x4B6080
// ?ProcessCollisions@CCollisions@@QAEXXZ
void CCollisions::ProcessCollisions() {
  if (m_cObjects.GetCount() == 0u) return;
  UpdateMissiles();
  if (g_pcWorld->m_bServer) return;
#endif
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  // every player against every solid object that is in view
  for (CPtrDNode<SCollisionObj>* pcNode = m_cObjects.GetFirstNode(); pcNode;
       pcNode = pcNode->GetNext()) {
    CGameShip* pcObj = pcNode->GetItem()->m_pcObj;
    bool bSelf = pcObj == pcSelf;
    if (!pcObj->IsPlayer()) continue;
    if (bSelf && pcObj->m_bClipping) continue;
    CGfxObj* pcGfx = pcObj->m_pcGfxObj;
    if (!pcGfx) continue;
    if (!bSelf) {
      if (pcGfx->m_fDist > MAX_COLLISION_DIST) continue;
      g_pcWorld->ProcessZones((CPlayer*)pcObj);
    }
    if (pcObj->IsChaseTarget() || pcObj->m_bInSafeZone) continue;
    for (CPtrDNode<SCollisionObj>* pcNode2 = m_cObjects.GetFirstNode(); pcNode2;
         pcNode2 = pcNode2->GetNext()) {
      CGameShip* pcOther = pcNode2->GetItem()->m_pcObj;
      CGfxObj* pcOtherGfx = pcOther->m_pcGfxObj;
      if (!pcOtherGfx || !pcOtherGfx->m_bViewed || !pcOtherGfx->IsDrawn())
        continue;
      if (pcOther == pcObj || pcOther == pcSelf || !pcOther->IsSolid() ||
          !pcOther->IsEnabled())
        continue;
      float fDist = pcOtherGfx->GetPos().GetDistance(pcGfx->GetPos());
      float fBoth = pcGfx->GetRadius() + pcOtherGfx->GetRadius();
      if (fDist >= fBoth) continue;
      // The bounding spheres touch. Only for the own ship things happen at a
      // zone, a gate or a flag
      switch (pcOther->m_iTerrainType) {
        case TERRAIN_POWERUP_ZONE:
          if (bSelf) CollideWithPowerup(pcObj, pcOther);
          break;
        case TERRAIN_WARPGATE:
#if AOA_VERSION >= AOA_2_9_2
          if (bSelf && !m_bWarpMenu) CollideWithWarp(pcObj, pcOther);
          break;
        case TERRAIN_ARENA_WARP:
          if (bSelf && !m_bWarpMenu) CollideWithArenaWarp(pcObj, pcOther);
          break;
        case TERRAIN_STOP_WARP:
          if (bSelf && !m_bWarpMenu) CollideWithStopWarp(pcObj, pcOther);
#else
          if (bSelf) CollideWithWarp(pcObj, pcOther);
#endif
          break;
        case TERRAIN_FLAG:
          if (bSelf) CollideWithFlag(pcObj, pcOther);
          break;
        case TERRAIN_CAPTURE_FLAG:
          if (bSelf) CollideWithCaptureFlag(pcObj, pcOther);
          break;
        case TERRAIN_TEAM_FLAG:
          if (bSelf) CollideWithCaptureFlag(pcObj, pcOther);
          break;
        default:
          if (pcOther->GetOwner() == pcObj) break;
          CSceneObj* pcSystems = pcOther->m_pcSceneObj;
          if (pcSystems->m_iObjClass == OBJCLASS_CAPSHIP) {
            // A capital ship's shields that are up come first: a ray from a
            // step back along the way to the middle of the shield
            const CVector& rvPos = pcGfx->GetWorldPosRef();
            CVector vPos;
            vPos.x = rvPos.x;
            vPos.y = rvPos.y;
            vPos.z = rvPos.z;
            float fRadius = pcGfx->m_fRadius;
            CGfxHitTest cTest;
            cTest.SetDummies(true);
            cTest.SetMeshes(false);
            cTest.m_bDetails = true;
            for (CShipSystem* pcSystem = pcSystems->Get(ceSystemShield);
                 pcSystem; pcSystem = pcSystems->GetNext()) {
              CGfxItemBase* pcItem =
                  (CGfxItemBase*)pcSystem->GetLinkByData(ceLinkSystemItem);
              if (pcItem && pcSystem->m_fLevel > 0.0f) {
                const CVector& rvShield = pcItem->GetWorldPosRef();
                CVector vDir;
                vDir.SetDiff(rvShield, vPos);
                vDir.Normalize();
                float fBack = SHIELD_STEP_BACK +
                              sqrtf(pcGfx->GetVelocity().GetLengthSq()) *
                                  (g_cFrameStats.GetDelta() / MS_PER_SECOND_F);
                MoveBack(vPos, vDir * fBack);
                if (pcItem->HitTest(vPos, vDir, fBack + fRadius, &cTest)) {
                  if (cTest.m_cHitItemList[0u].m_bHasPoint)
                    DoShieldReflection(pcObj, pcOther,
                                       &cTest.m_cHitItemList[0u].m_vNormal);
                  return;
                }
              }
            }
            // no shield in the way, so the hull itself
            SGfxTouch sTouch;
            if (pcGfx->Touches(pcOtherGfx, &sTouch))
              DoCollisionReflections(pcObj, pcOther, &sTouch);
          } else {
            SGfxTouch sTouch;
            if (pcGfx->Touches(pcOtherGfx, &sTouch))
              DoCollisionReflections(pcObj, pcOther, &sTouch);
          }
          break;
      }
    }
  }
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4B3590
// ?ProcessCollisions@CCollisions@@QAEXXZ
void CCollisions::ProcessCollisions() {
  if (m_cObjects.GetCount() != 0u && !g_pcWorld->m_bServer) CollideObjects();
}
#endif

// Makes a vector one long, unless it has no length, and returns the old length.
static inline float NormalizeVec(CVector& rvVec) {
  float fLen = rvVec.GetLen();
  if (fLen > 0.0f) rvVec.DivideBy(fLen);
  return fLen;
}

// Tests how far each missile has come since the last frame and what it hit or
// passed near enough to go off.
// FUNCTION: AOA_2_8_0 0x4B6610
// ?UpdateMissiles@CCollisions@@QAEXXZ
void CCollisions::UpdateMissiles() {
#if AOA_VERSION < AOA_2_9_2
  if (g_pcWorld->IsServer()) return;
#endif
  for (CPtrDNode<SCollisionObj>* pcNode = m_cMissiles.GetFirstNode(); pcNode;
       pcNode = pcNode->GetNext()) {
    SCollisionObj* psMissile = pcNode->GetItem();
    CGameShip* pcMissile = psMissile->m_pcObj;
    if (!pcMissile || pcMissile->m_bDead) continue;
    CGfxObj* pcGfx = pcMissile->m_pcGfxObj;
    if (!pcGfx) continue;
    CMissileAI* pcAI = (CMissileAI*)pcMissile->m_pcAI;
    if (!pcAI || pcAI->GetKind() != AI_MISSILE) continue;
    if (psMissile->m_dwLastTime) {
      // the way that the missile went since the last frame
      const CVector& rvPos = pcGfx->GetPos();
      CVector vDir;
      CVector& rvLastPos = psMissile->m_vLastPos;
      vDir.SetDiff(rvPos, rvLastPos);
      float fMoved = NormalizeVec(vDir);
      for (CPtrDNode<SCollisionObj>* pcNode2 = m_cObjects.GetFirstNode();
           pcNode2; pcNode2 = pcNode2->GetNext()) {
        CGameShip* pcObj = pcNode2->GetItem()->m_pcObj;
        if (!pcObj || pcObj->IsClipping() || pcObj->IsChaseTarget() ||
            pcObj->m_bDead || !pcObj->IsSolid() || !pcObj->m_bEnabled)
          continue;
        if (pcObj->m_bMissile && pcObj->GetOwner() == pcMissile->m_pcOwner)
          continue;
        CGfxObj* pcObjGfx = pcObj->m_pcGfxObj;
        if (!pcObjGfx || pcMissile->m_pcOwner == pcObj) continue;
        // a missile without a warhead or a target is taken away
        CMissileSystemData* pcWarhead =
            (CMissileSystemData*)pcMissile->m_pcSceneObj->Get(ceSystemMissile);
        if (!pcWarhead) {
          pcMissile->m_bDead = true;
          continue;
        }
        float fRange = (float)pcWarhead->GetFuseRange();
        float fAside = fRange * MISSILE_ASIDE_PART;
        if (!pcMissile->m_pcTargetShip) {
          pcMissile->m_bDead = true;
          continue;
        }
        // it has to come closer to ships that it does not aim at
        if (pcMissile->m_pcTargetShip != pcObj) {
          fRange = OTHER_SHIP_RANGE;
          fAside = OTHER_SHIP_ASIDE;
        }
        bool bHit = false;
        bool bTarget = false;
        float fDist = rvPos.GetDistance(pcObjGfx->GetPos());
        float fObjRadius = pcObjGfx->m_fRadius;
        if (fDist - fObjRadius - fRange > 0.0f) continue;
        if (pcObj->GetSceneObj()->m_iObjClass == OBJCLASS_CAPSHIP) {
          // did it fly through systems (shields) of a capital ship?
          CGfxHitTest cTest;
          if (pcObj->GetSceneObj()->HitTest(rvLastPos, vDir, fMoved, &cTest,
                                            true)) {
            bHit = true;
            for (unsigned int i = 0u; i < cTest.m_cHitItemList.GetCount();
                 i++) {
              CGfxItemBase* pcItem = cTest.m_cHitItemList[i].pcGfxItem;
              CShipSystem* pcSystem =
                  (CShipSystem*)(CLifeLinkItem*)pcItem->GetLinkByData(
                      ceLinkItemSystem);
              float fCracking = pcWarhead->m_fCracking;
              float fDeharm = pcWarhead->m_fDeharm;
              float fPercent = 0.0f;
              if (pcSystem &&
                  pcSystem->TakeDamage(&fPercent, &fCracking, &fDeharm)) {
                LOG_DETAIL(
                    "Status: Missile shield(%s) hit percent effective(%.2f) "
                    "Cracking(%.1f) Deharm(%.1f)",
                    pcSystem->m_cName.Str(), fPercent, fCracking, fDeharm);
                pcWarhead->SetCracking(fCracking);
                pcWarhead->SetDeharm(fDeharm);
                g_cBeams.OnMissileHit(pcWarhead, pcGfx, pcObjGfx, pcItem);
                SSystemDamage sEntry;
                sEntry.m_usSystemId = (unsigned short)pcSystem->GetId();
                sEntry.m_fCracking = fCracking;
                sEntry.m_fDeharm = fDeharm;
                sEntry.m_pcObj = pcObj;
                g_pcWorld->AddSystemDamage(sEntry);
              }
            }
          }
          // or come near enough to the one system that it aims at?
          if (pcObj == pcMissile->m_pcTargetShip) {
            CGfxItemBase* pcItem = pcObjGfx->FindItem(pcAI->GetGfxItemId());
            if (pcItem) {
              if (pcItem->GetWorldPosRef().GetDistance(rvPos) -
                      pcItem->GetRadius() <=
                  fRange) {
                bHit = true;
                float fCracking = pcWarhead->m_fCracking;
                float fDeharm = pcWarhead->m_fDeharm;
                CShipSystem* pcSystem =
                    (CShipSystem*)(CLifeLinkItem*)pcItem->GetLinkByData(
                        ceLinkItemSystem);
                float fPercent = 0.0f;
                if (pcSystem &&
                    pcSystem->TakeDamage(&fPercent, &fCracking, &fDeharm)) {
                  LOG_DETAIL(
                      "Status: Missile proximity fuse on system (%s) percent "
                      "effective(%.2f) Cracking(%.1f) Deharm(%.1f)",
                      pcSystem->m_cName.Str(), fPercent, fCracking, fDeharm);
                  pcWarhead->SetCracking(fCracking);
                  pcWarhead->SetDeharm(fDeharm);
                  g_cBeams.OnMissileHit(pcWarhead, pcGfx, pcObjGfx, pcItem);
                  SSystemDamage sEntry;
                  sEntry.m_usSystemId = (unsigned short)pcSystem->GetId();
                  sEntry.m_fCracking = fCracking;
                  sEntry.m_fDeharm = fDeharm;
                  sEntry.m_pcObj = pcObj;
                  g_pcWorld->AddSystemDamage(sEntry);
                }
              }
            }
          }
        }
        // everything else: a big object has to be touched, near a small one it
        // goes off
        if (!bHit) {
#if AOA_VERSION >= AOA_2_9_2
          bool bTouch;
          if (pcObjGfx->m_fRadius > fRange) {
            SGfxTouch sTouch;
            bTouch = pcGfx->Touches(pcObjGfx, &sTouch);
            if (bTouch)
              LOG_DETAIL("Status: Missile hit big object(%s) and was destroyed",
                         pcObj->GetName());
          } else {
            bTouch = pcGfx->IsAhead(pcObjGfx, fRange, fAside);
            if (bTouch) {
              bTarget = pcObj == pcMissile->m_pcTargetShip;
              LOG_DETAIL(
                  "Status: Missile hit small object(%s) and detonated. Was it "
                  "the Target: (%d)",
                  pcObj->GetName(), bTarget);
            }
          }
          if (!bTouch) continue;
#else
          if (pcObjGfx->m_fRadius > fRange) {
            SGfxTouch sTouch;
            if (!pcGfx->Touches(pcObjGfx, &sTouch)) continue;
            g_cLog.Printf(
                "Status: Missile hit big object(%s) and was destroyed",
                pcObj->GetName());
          } else {
            if (!pcGfx->IsAhead(pcObjGfx, fRange, fAside)) continue;
            bTarget = pcObj == pcMissile->m_pcTargetShip;
            g_cLog.Printf(
                "Status: Missile hit small object(%s) and detonated. Was it "
                "the Target: (%d)",
                pcObj->GetName(), bTarget);
          }
#endif
        }
        // online the server decides; the target's own client reports the impact
        if (!g_pcWorld->m_bOffline) {
#if AOA_VERSION >= AOA_2_9_2
          if (pcMissile->m_pcTargetShip == g_pcWorld->GetSelf() ||
              pcMissile->m_pcOwner == g_pcWorld->GetSelf())
#else
          if (pcMissile->m_pcTargetShip == g_pcWorld->GetSelf())
#endif
            g_pcComm->SendImpactMissile(0u, pcMissile, pcObj, bTarget);
          continue;
        }
        if (bTarget) {
          pcObj->SetAttacker(pcMissile->GetNetId());
          if (pcObj->m_bSimpleDamage) {
            pcObj->DoSimpleDamage(pcWarhead->GetCracking());
            LOG_DETAIL("::CollideMissile Offline collision");
          } else
            LOG_DETAIL("::CollideMissile Offline collision");
          pcMissile->DoMissileImpact(pcObj);
          pcMissile->m_bDead = true;
        } else
          pcMissile->m_bDead = true;
#if AOA_VERSION >= AOA_2_9_2
        pcMissile->m_bShowDeath = false;
#endif
      }
#if AOA_VERSION >= AOA_2_9_2
      rvLastPos = rvPos;
#else
      rvLastPos = pcGfx->GetPos();
#endif
      psMissile->m_dwLastTime = g_cFrameStats.m_dwTime;
    } else {
      psMissile->m_vLastPos = pcGfx->GetPos();
      psMissile->m_dwLastTime = g_cFrameStats.m_dwTime;
    }
  }
}

#define COLLISION_TIME 1000  // ms until the ship steers again
#define REFLECT_TIME 3000    // the same after a known normal
#define PUSH_LEAST 1.0f      // how far a ship is moved out of the other object
#define PUSH_MOST 10.0f
#define PUSH_FULL_SPEED 150.0f  // from this speed on by the most
#define MAX_SPEED_CHANGE 8000.0f

// from fMin up to fMax as fX goes from 0 to fMaxX
inline float Ramp(float fX, float fMaxX, float fMin, float fMax) {
  if (fX > fMaxX) return fMax;
  float fPart = fX * (fMax - fMin);
  return fPart / fMaxX + fMin;
}

// GLOBAL: AOA_2_8_0 0x5E3D9C
static CGameShip* s_pcLastShieldShip = NULL;  // whose shield was hit last
// GLOBAL: AOA_2_8_0 0x5E3DA0
static DWORD s_dwLastShieldTime = 0u;

// FUNCTION: AOA_2_8_0 0x4B6DE0
// ?DeflectShip@CCollisions@@QAEXPAVCGameShip@@0PBVCVector@@@Z
void CCollisions::DeflectShip(CGameShip* pcShip, CGameShip* pcSelf,
                              const CVector* pvVelocity) {
  SShipState* psState = &pcSelf->m_sState;
  CVector vVelocity(psState->m_vVelocity.x, psState->m_vVelocity.y,
                    psState->m_vVelocity.z);
  float fCos = vVelocity.Dot(pvVelocity->x, pvVelocity->y, pvVelocity->z) /
               (pvVelocity->GetLength() * vVelocity.GetLength());
  if (fCos > 1.0) {
    LOG_DETAIL("WARNING: Angle [%.2f]", fCos);
    return;
  }
  // one that flies against it keeps its velocity
  if (fCos < 0.0f) fCos = 1.0f;
  vVelocity *= fCos;
  CVector vAdd = *pvVelocity * (1.0f - fCos);
  vVelocity += vAdd;
  psState->SetVelocity(vVelocity.x, vVelocity.y, vVelocity.z);
}

// FUNCTION: AOA_2_8_0 0x4B6F50
// ?ShakeShip@CCollisions@@QAEXPAVCGameShip@@0M@Z
void CCollisions::ShakeShip(CGameShip* pcObj, CGameShip* pcOther, float fHit) {
  if (pcObj->m_bTerrain) return;
  SShipState* psState = &pcObj->m_sState;
  if (fHit != 0.0f) {
    g_pcFlightEngine->StartShake(&psState->m_sShake, fHit, fHit, SHAKE_DECAY);
    float fMax = ((float)psState->m_sLimits.m_usMaxYawAccel +
                  psState->m_sLimits.m_usMaxPitchAccel +
                  psState->m_sLimits.m_usMaxRollAccel) *
                 fHit * SHAKE_TURN_PART;
    psState->m_vTurnRate.x =
        (float)g_pcRandom->RandRange(-(int)fMax, (int)fMax);
    psState->m_vTurnRate.y =
        (float)g_pcRandom->RandRange(-(int)fMax, (int)fMax);
    psState->m_vTurnRate.z =
        (float)g_pcRandom->RandRange(-(int)fMax, (int)fMax);
  }
  if (g_pcSound->SetSoundByKinetics(ceSoundCOLLIDE2,
                                    &g_pcWorld->GetSelf()->m_sState, psState))
    g_pcSound->Play(ceSoundCOLLIDE2, SOUND_ONCE);
}

// How fast something with this velocity is.
static inline float GetSpeedSq(const CVector& rvVel) {
  return rvVel.GetLengthSq();
}
static inline float GetSpeed(const CVector& rvVel) {
  return sqrtf(GetSpeedSq(rvVel));
}

// Two objects have touched: gives both new speeds, moves the first one out of
// the other and takes the controls from it for a time that grows with the force
// of the hit.
// FUNCTION: AOA_2_8_0 0x4B7280
// ?DoCollisionReflections@CCollisions@@QAEXPAVCGameShip@@0PAUSGfxTouch@@@Z
void CCollisions::DoCollisionReflections(CGameShip* pcObjS, CGameShip* pcObjT,
                                         SGfxTouch* psTouch) {
  SShipState* psStateS = &pcObjS->m_sState;
  SShipState* psStateT = &pcObjT->m_sState;
  CVector vVelS(psStateS->m_vVelocity.x, psStateS->m_vVelocity.y,
                psStateS->m_vVelocity.z);
  CVector vVelT(psStateT->m_vVelocity.x, psStateT->m_vVelocity.y,
                psStateT->m_vVelocity.z);
#line LINE_IN(639, 639, 809)
  AOA_ASSERT(pcObjS->GetSceneObj());
  AOA_ASSERT(pcObjT->GetSceneObj());
  if (pcObjS->m_bInSafeZone || pcObjT->m_bInSafeZone) return;
  float fMassS = (float)pcObjS->GetSceneObj()->m_uMass;
  float fMassT = (float)pcObjT->GetSceneObj()->m_uMass;
  if (fMassS <= 0.0f && fMassT <= 0.0f) {
    g_cLog.Printf("ERROR (CCollisions::DoCollisionReflections) m1, m2 = 0");
    return;
  }
  const float fBounce = 0.8f;  // the speed that is left
  // the velocities after an elastic hit in one line, and a part of them is lost
  CVector vNewS;
  CVector vNewT;
  vNewT = (2 * fMassS) * vVelS - (fMassS - fMassT) * vVelT;
  vNewT /= fMassS + fMassT;
  vNewS = vVelT + vNewT - vVelS;
  vNewS *= fBounce;
  vNewT *= fBounce;
  int iTime = COLLISION_TIME;
  float fSpeed = GetSpeed(vVelS);
  float fHit = 0.0f;
  bool bAgain = psStateS->m_dwControlsDisabledUntil > g_pcTime->GetNow();
  // S is thrown back from the surface that it touched
  if (psTouch->m_bHasNormal) {
    iTime = REFLECT_TIME;
    const CVector* pvNormal = &psTouch->m_vNormal;
    CVector vNormal = *pvNormal;
    float fDot = vNewS.Dot(pvNormal->x, pvNormal->y, pvNormal->z);
    if (fDot < 0.0f) {
      vNewS = -vNewS;
      fDot = -fDot;
    }
    vNormal *= fDot + fDot;
    vNewS = vNormal - vNewS;
    // out of the other object
    vNormal = *pvNormal;
    vNormal *= Ramp(fSpeed, PUSH_FULL_SPEED, PUSH_LEAST, PUSH_MOST);
    psStateS->SetPos(vNormal.x + psStateS->m_vPos.x,
                     vNormal.y + psStateS->m_vPos.y,
                     vNormal.z + psStateS->m_vPos.z);
  } else {
    // without a surface it is moved away until the two spheres only touch
    CVector vApart(psStateS->m_vPos.x - psStateT->m_vPos.x,
                   psStateS->m_vPos.y - psStateT->m_vPos.y,
                   psStateS->m_vPos.z - psStateT->m_vPos.z);
    float fDist = vApart.GetLenDot();
    vApart /= fDist;
    float fRadiusS = pcObjS->m_pcGfxObj->m_fRadius;
    float fRadiusT = pcObjT->m_pcGfxObj->m_fRadius;
    vApart *= fRadiusS - (fDist - fRadiusT);
    psStateS->SetPos(vApart.x + psStateS->m_vPos.x,
                     vApart.y + psStateS->m_vPos.y,
                     vApart.z + psStateS->m_vPos.z);
  }
  // how hard the hit was, from 0 to 1, by the change of speed
  if (fSpeed != 0.0f) {
    float fAlong = vVelS.Dot(vNewS) / fSpeed;
    float fChange = vVelS.GetLenDot() - fAlong;
    float fNewSpeed = vNewS.GetLenDot();
    if (fNewSpeed != 0.0f) fAlong /= fNewSpeed;
    if (fChange > MAX_SPEED_CHANGE) fChange = MAX_SPEED_CHANGE;
    float fSq = fChange * fChange;
    fHit = HIT_BASE + HIT_PER_CHANGE * fChange +
           (fSq * HIT_PER_CHANGE_SQ - fSq * fChange * HIT_PER_CHANGE_CUBE);
    if (fHit > 1.0f)
      fHit = 1.0f;
    else if (fHit < HIT_LEAST)
      fHit = 0.0f;
    vNewS *= ABS(fAlong);
  }
  // for this long the ship does not answer to its controls
  iTime = (int)(iTime * fHit + 0.5f);
  if (bAgain) iTime += psStateS->m_dwControlsDisabledUntil - g_pcTime->GetNow();
  psStateS->m_dwControlsDisabledUntil = iTime + g_pcTime->GetNow();
  if (!pcObjS->m_bTerrain) psStateS->SetVelocity(vNewS.x, vNewS.y, vNewS.z);
  if (!pcObjT->m_bTerrain) psStateT->SetVelocity(vNewT.x, vNewT.y, vNewT.z);
  // the other player has to be told
  if (g_pcWorld->GetSelf()->IsOnline() && pcObjT->IsPlayer())
    g_pcComm->SendCollisionKtx(0u, pcObjS->GetNetId(), pcObjT->GetNetId(),
                               &vNewT);
  ShakeShip(pcObjS, pcObjT, fHit);
}

// A ship's velocity.
static inline CVector GetVel(const SShipState& rs) {
  return CVector(rs.m_vVelocity.x, rs.m_vVelocity.y, rs.m_vVelocity.z);
}

// The difference of two vectors, its x rounded to a float.
static inline CVector Subtract(const CVector& rvA, const CVector& rvB) {
  return CVector((float)(rvA.x - rvB.x), rvA.y - rvB.y, rvA.z - rvB.z);
}

// FUNCTION: AOA_2_8_0 0x4B79A0
// ?DoShieldReflection@CCollisions@@QAEXPAVCGameShip@@0PBVCVector@@@Z
void CCollisions::DoShieldReflection(CGameShip* pcObjS, CGameShip* pcObjT,
                                     const CVector* pvNormal) {
  SShipState* psStateS = &pcObjS->m_sState;
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  SShipState* psStateT = &pcObjT->m_sState;
  CVector vVelS = GetVel(*psStateS);
  CVector vVelT = GetVel(*psStateT);
#else
  CVector vVelS;
  vVelS.Set(psStateS->m_vVelocity.x, psStateS->m_vVelocity.y,
            psStateS->m_vVelocity.z);
  CVector vVelT = GetVel(pcObjT->m_sState);
#endif
#line LINE_IN(796, 796, 966)
  AOA_ASSERT(pcObjS->GetSceneObj());
  AOA_ASSERT(pcObjT->GetSceneObj());
  if (pcObjS->m_bInSafeZone || pcObjT->m_bInSafeZone) return;
  float fMassS = (float)pcObjS->m_pcSceneObj->m_uMass;
  float fMassT = (float)pcObjT->m_pcSceneObj->m_uMass;
  if (fMassS <= 0.0f && fMassT <= 0.0f) {
    g_cLog.Printf("ERROR (CCollisions::DoCollisionReflections) m1, m2 = 0");
    return;
  }
  // not again so soon with the same ship
  if (g_pcTime->m_dwNow - s_dwLastShieldTime < SHIELD_REST_TIME &&
      s_pcLastShieldShip == pcObjT)
    return;
#if AOA_VERSION < AOA_2_9_2
  float fSpeed = vVelS.GetLenRoot();
#endif
  LOG_DETAIL(
      "(Time(%d) Shield Collision V(%.2f) pos(%.1f %.1f %.1f) Normal(%.1f %.1f "
      "%.1f)",
      g_pcTime->m_dwNow, LOG_SPEED(vVelS), psStateS->m_vPos.x,
      psStateS->m_vPos.y, psStateS->m_vPos.z, pvNormal->x, pvNormal->y,
      pvNormal->z);
  s_pcLastShieldShip = pcObjT;
  s_dwLastShieldTime = g_pcTime->m_dwNow;
  // the speed after an elastic push between the two masses, but never a very
  // slow one
  CVector vNewS;
  CVector vNewT;
  vNewT = (2 * fMassS) * vVelS - (fMassS - fMassT) * vVelT;
  vNewT /= fMassS + fMassT;
  vNewS = Subtract(vVelT + vNewT, vVelS);
  vNewS *= BOUNCE_PART;
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  float fOldSpeed = GetSpeed(vVelS);
  float fSpeed = vNewS.GetLenRoot();
#else
  float fOldSpeed = fSpeed;
  fSpeed = vNewS.GetLenRoot();
#endif
  if (fSpeed < BOUNCE_LEAST_SPEED)
    vNewS = *pvNormal * BOUNCE_LEAST_SPEED;
  else if (fSpeed < BOUNCE_SPEED)
    vNewS *= BOUNCE_SPEED / fSpeed;
  // turn it away from the shield
  CVector vNormal = *pvNormal;
  float fDot = vNewS.Dot(pvNormal->x, pvNormal->y, pvNormal->z);
  if (fDot < 0.0f) {
    vNewS = -vNewS;
    fDot = -fDot;
  }
  vNormal *= fDot + fDot;
  vNewS = vNormal - vNewS;
  // move the ship out of the shield, further when it was fast
  vNormal = *pvNormal;
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  float fPush = Ramp(fOldSpeed, PUSH_FULL_SPEED, PUSH_LEAST, PUSH_MOST);
  vNormal.x *= fPush;
  vNormal.y *= fPush;
  vNormal.z *= fPush;
#else
  vNormal *= Ramp(fOldSpeed, PUSH_FULL_SPEED, PUSH_LEAST, PUSH_MOST);
#endif
  psStateS->SetPos(vNormal.x + psStateS->m_vPos.x,
                   vNormal.y + psStateS->m_vPos.y,
                   vNormal.z + psStateS->m_vPos.z);
  psStateS->m_dwControlsDisabledUntil = g_pcTime->m_dwNow + COLLISION_TIME;
  psStateS->SetVelocity(vNewS.x, vNewS.y, vNewS.z);
  ShakeShip(pcObjS, pcObjT, TOUCH_SHAKE);
}

// Takes a powerup and gives the ship what is in it.
// FUNCTION: AOA_2_8_0 0x4B7F30
// ?CollideWithPowerup@CCollisions@@QAEXPAVCGameShip@@0@Z
void CCollisions::CollideWithPowerup(CGameShip* pcObj, CGameShip* pcPowerup) {
  int iMissiles = 0;
  if (!pcObj) {
    g_cLog.Printf("WARNING ::CollideWithPowerup pcObj NULL");
    return;
  }
  if (!pcPowerup) {
    g_cLog.Printf("WARNING ::CollideWithPowerup pcPowerup NULL");
    return;
  }
  if (pcPowerup->m_cPowerUp >= POWERUP_TYPES)
    g_cLog.Printf("WARNING ::CollideWithPowerup bad powerup type %d",
                  pcPowerup->m_cPowerUp);
  // it vanishes, and the server is told
  pcPowerup->SetEnabled(false);
  g_pcSound->Play(ceSoundSWITCH1, SOUND_ONCE);
  g_pcComm->SendHitPowerup(pcPowerup->GetNetId());
  switch (pcPowerup->m_cPowerUp) {
    case POWERUP_MISSILE: {
      // one missile more in the first slot with room
      CSceneObj* pcSystems = pcObj->GetSceneObj();
      for (CShipSystem* pcSystem = pcSystems->GetFirstMount(OBJCLASS_MISSILE);
           pcSystem; pcSystem = pcSystems->GetNextMount()) {
        CMountSystemData* pcMount = (CMountSystemData*)pcSystem;
        for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot;
             pcSlot = pcMount->GetNextSlot()) {
          if (pcSlot->m_iLoaded < pcSlot->m_iCapacity) {
            pcSlot->AddLoaded(1);
            if (iMissiles <= 0) {
              pcSlot->m_iSelected = 1;
              pcSlot->SetChanged();
            }
            ShowSceneMessage("Missile Added");
            break;
          }
          iMissiles += pcSlot->GetReadyCount();
        }
      }
      break;
    }
    case POWERUP_SHIELD5:
      if (pcObj->GetSceneObj()) {
        CShipSystem* pcShield = pcObj->GetSceneObj()->FindByName("Shield");
        if (pcShield) {
          pcShield->m_fLevel += POWERUP_SHIELD5_LEVEL;
          if (pcShield->m_fLevel > pcShield->GetMax())
            pcShield->m_fLevel = pcShield->GetMax();
          ShowSceneMessage("Shield +5");
        }
      }
      break;
    case POWERUP_SHIELD10:
      if (pcObj->GetSceneObj()) {
        CShipSystem* pcShield = pcObj->GetSceneObj()->FindByName("Shield");
        if (pcShield) {
          pcShield->m_fLevel += POWERUP_SHIELD10_LEVEL;
          if (pcShield->m_fLevel > pcShield->GetMax())
            pcShield->m_fLevel = pcShield->GetMax();
          ShowSceneMessage("Shield +10");
        }
      }
      break;
    case POWERUP_SHIELD20:
      if (pcObj->GetSceneObj()) {
        CShipSystem* pcShield = pcObj->GetSceneObj()->FindByName("Shield");
        if (pcShield) {
          pcShield->m_fLevel += POWERUP_SHIELD20_LEVEL;
          if (pcShield->m_fLevel > pcShield->GetMax())
            pcShield->m_fLevel = pcShield->GetMax();
          ShowSceneMessage("Shield +20");
        }
      }
      break;
    case POWERUP_REPAIR:
      if (pcObj->GetSceneObj()) {
        // repairs damaged systems other than the shields, up to a certain
        // number, and lets the ship repair itself for a while
        CSceneObj* pcSystems = pcObj->GetSceneObj();
        pcSystems->m_fRepairRate = REPAIR_RATE;
        pcSystems->m_fMaxRepair = REPAIR_POINTS;
        pcSystems->m_fRepairPoints = REPAIR_POINTS;
        pcSystems->m_fAutoRepairPoint = 0.0f;
        int iRepairs = MOST_REPAIRS;
        for (CPtrDNode<CShipSystem>* pcNode =
                 pcSystems->m_cSystems.GetFirstNode();
             pcNode; pcNode = pcNode->GetNext()) {
          CShipSystem* pcSystem = pcNode->GetItem();
          if (pcSystem->GetLevel() < pcSystem->GetMax() &&
              pcSystem->m_iType != ceSystemShield) {
            pcSystem->m_fLevel = pcSystem->GetMax();
            ShowSceneMessage("Systems Repaired");
            if (--iRepairs == 0) break;
          }
        }
      }
      break;
    default:
      g_cLog.Printf("WARNING ::CollideWithPowerup default case reached [%d]",
                    pcPowerup->m_cPowerUp);
      break;
  }
  pcPowerup->m_sState.m_dwControlsDisabledUntil =
      g_pcTime->GetNow() + POWERUP_REST_TIME;
}

// FUNCTION: AOA_2_8_0 0x4B8230
// ?CollideWithWarp@CCollisions@@QAEXPAVCGameShip@@0@Z
void CCollisions::CollideWithWarp(CGameShip* pcObj, CGameShip* pcWarp) {
  if (!pcObj) {
    g_cLog.Printf(WARP_LOG("pcObj"));
    return;
  }
  if (!pcWarp) {
    g_cLog.Printf(WARP_LOG("pcWarp"));
    return;
  }
  const CVector& rvVelocity = (CVector&)pcObj->m_sState.m_vVelocity;
  float fSpeed = rvVelocity.GetLength();
  if (fSpeed < WARP_LEAST_SPEED) fSpeed = WARP_LEAST_SPEED;
  pcObj->m_sState.SetPos(
      rvVelocity.x / fSpeed * WARP_EXIT_DIST + pcWarp->m_sState.m_vTargetPos.x,
      rvVelocity.y / fSpeed * WARP_EXIT_DIST + pcWarp->m_sState.m_vTargetPos.y,
      rvVelocity.z / fSpeed * WARP_EXIT_DIST + pcWarp->m_sState.m_vTargetPos.z);
  g_pcSound->Play(ceSoundWARP1, SOUND_ONCE);
  g_pcComm->SendEmitSound(0u, g_pcWorld->GetSelf()->GetNetId(), ceSoundWARP1);
}

// A ship touches a flag: offline it calls up the opponents of the practice
// arena, online it is reported to the server.
// FUNCTION: AOA_2_8_0 0x4B8310
// ?CollideWithFlag@CCollisions@@QAEXPAVCGameShip@@0@Z
void CCollisions::CollideWithFlag(CGameShip* pcObj, CGameShip* pcFlag) {
  if (!pcObj) {
    g_cLog.Printf("WARNING ::CollideWithFlag pcObj NULL");
    return;
  }
  if (!pcFlag) {
    g_cLog.Printf("WARNING ::CollideWithFlag pcFlag NULL");
    return;
  }
  // a ship that stays at a flag sets it off only once
  if (pcObj->m_pcLastFlag == pcFlag &&
      pcObj->m_dwFlagTime > g_pcTime->GetNow()) {
    pcObj->m_dwFlagTime = g_pcTime->GetNow() + m_lFlagTime;
    return;
  }
  LOG_DETAIL("CCollisions::CollideWithFlag [%s]->[%s]", pcObj->GetName(),
             pcFlag->GetName());
  pcObj->m_pcLastFlag = pcFlag;
  pcObj->m_dwFlagTime = g_pcTime->GetNow() + m_lFlagTime;
  // offline each flag of the practice arena calls up its own opponents
  if (g_pcWorld->m_bOffline) {
    g_pcWorld->OnEnterSafeZone(g_pcWorld->GetSelf());
    CGameShip* pcShip;
    for (int i = 0; g_asFlags[i].m_szName[0] != '~'; i++) {
      if (strcmp(pcFlag->GetName(), g_asFlags[i].m_szName) == 0) {
        // the opponents appear at a short distance around the flag; the player
        // owns them
        switch (i) {
          case FLAG_ONE_YM_KHTAT:
            pcShip = g_pcWorld->AddAI(
                "Ym Khtat", g_asFlags[FLAG_ONE_YM_KHTAT].m_vPos.x,
                g_asFlags[FLAG_ONE_YM_KHTAT].m_vPos.y,
                g_asFlags[FLAG_ONE_YM_KHTAT].m_vPos.z + FLAG_GUARD_DIST, NULL);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            pcShip->SetName("Ym Khtat", SETNAME_TELL_VIEWS);
            g_pcWorld->SetObjectToBotTeam(pcShip);
            break;
          case FLAG_ONE_ZKOLE:
            pcShip = g_pcWorld->AddAI(
                "Zkole", g_asFlags[FLAG_ONE_ZKOLE].m_vPos.x,
                g_asFlags[FLAG_ONE_ZKOLE].m_vPos.y,
                g_asFlags[FLAG_ONE_ZKOLE].m_vPos.z + FLAG_GUARD_DIST, NULL);
            pcShip->SetName("Zkole", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            break;
          case FLAG_THREE_VERMOKS:
            pcShip = g_pcWorld->AddAI(
                "Vermok", g_asFlags[FLAG_THREE_VERMOKS].m_vPos.x,
                g_asFlags[FLAG_THREE_VERMOKS].m_vPos.y,
                g_asFlags[FLAG_THREE_VERMOKS].m_vPos.z + FLAG_GUARD_DIST, NULL);
            pcShip->SetName("Vermok 1", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Vermok", g_asFlags[FLAG_THREE_VERMOKS].m_vPos.x,
                g_asFlags[FLAG_THREE_VERMOKS].m_vPos.y + FLAG_GUARD_DIST,
                g_asFlags[FLAG_THREE_VERMOKS].m_vPos.z, NULL);
            pcShip->SetName("Vermok 2", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Vermok",
                g_asFlags[FLAG_THREE_VERMOKS].m_vPos.x + FLAG_GUARD_DIST,
                g_asFlags[FLAG_THREE_VERMOKS].m_vPos.y,
                g_asFlags[FLAG_THREE_VERMOKS].m_vPos.z, NULL);
            pcShip->SetName("Vermok 3", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            break;
          case FLAG_FOUR_MKULATS:
            pcShip = g_pcWorld->AddAI(
                "Mkulat", g_asFlags[FLAG_FOUR_MKULATS].m_vPos.x,
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.y,
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.z + FLAG_GUARD_DIST, NULL);
            pcShip->SetName("Mkulat 1", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Mkulat", g_asFlags[FLAG_FOUR_MKULATS].m_vPos.x,
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.y + FLAG_GUARD_DIST,
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.z, NULL);
            pcShip->SetName("Mkulat 2", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Mkulat",
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.x + FLAG_GUARD_DIST,
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.y,
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.z, NULL);
            pcShip->SetName("Mkulat 3", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Mkulat",
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.x + FLAG_GUARD_DIST,
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.y,
                g_asFlags[FLAG_FOUR_MKULATS].m_vPos.z + FLAG_GUARD_DIST, NULL);
            pcShip->SetName("Mkulat 4", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            break;
          case FLAG_TWO_ZKOLE:
            pcShip = g_pcWorld->AddAI(
                "Zkole", g_asFlags[FLAG_TWO_ZKOLE].m_vPos.x,
                g_asFlags[FLAG_TWO_ZKOLE].m_vPos.y,
                g_asFlags[FLAG_TWO_ZKOLE].m_vPos.z + FLAG_GUARD_DIST, NULL);
            pcShip->SetName("II Zkole 1", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Zkole", g_asFlags[FLAG_TWO_ZKOLE].m_vPos.x,
                g_asFlags[FLAG_TWO_ZKOLE].m_vPos.y + FLAG_GUARD_DIST,
                g_asFlags[FLAG_TWO_ZKOLE].m_vPos.z, NULL);
            pcShip->SetName("II Zkole 2", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            break;
          case FLAG_TWO_KAFIC:
            pcShip = g_pcWorld->AddAI(
                "Kafic", g_asFlags[FLAG_TWO_KAFIC].m_vPos.x,
                g_asFlags[FLAG_TWO_KAFIC].m_vPos.y,
                g_asFlags[FLAG_TWO_KAFIC].m_vPos.z + FLAG_GUARD_DIST, NULL);
            pcShip->SetName("Kafic 1", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Kafic", g_asFlags[FLAG_TWO_KAFIC].m_vPos.x,
                g_asFlags[FLAG_TWO_KAFIC].m_vPos.y + FLAG_GUARD_DIST,
                g_asFlags[FLAG_TWO_KAFIC].m_vPos.z, NULL);
            pcShip->SetName("Kafic 2", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            break;
          case FLAG_THREE_YM_KHTAT:
            pcShip = g_pcWorld->AddAI(
                "Ym Khtat", g_asFlags[FLAG_THREE_YM_KHTAT].m_vPos.x,
                g_asFlags[FLAG_THREE_YM_KHTAT].m_vPos.y,
                g_asFlags[FLAG_THREE_YM_KHTAT].m_vPos.z + FLAG_GUARD_DIST,
                NULL);
            pcShip->SetName("III Ym Khtat 1", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Ym Khtat", g_asFlags[FLAG_THREE_YM_KHTAT].m_vPos.x,
                g_asFlags[FLAG_THREE_YM_KHTAT].m_vPos.y,
                g_asFlags[FLAG_THREE_YM_KHTAT].m_vPos.z - FLAG_GUARD_DIST,
                NULL);
            pcShip->SetName("III Ym Khtat 2", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Ym Khtat", g_asFlags[FLAG_THREE_YM_KHTAT].m_vPos.x,
                g_asFlags[FLAG_THREE_YM_KHTAT].m_vPos.y + FLAG_GUARD_DIST,
                g_asFlags[FLAG_THREE_YM_KHTAT].m_vPos.z, NULL);
            pcShip->SetName("III Ym Khtat 3", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            return;
          case FLAG_THREE_VASA_CHOVO:
            pcShip = g_pcWorld->AddAI(
                "Vasa Chovo", g_asFlags[FLAG_THREE_VASA_CHOVO].m_vPos.x,
                g_asFlags[FLAG_THREE_VASA_CHOVO].m_vPos.y,
                g_asFlags[FLAG_THREE_VASA_CHOVO].m_vPos.z + FLAG_GUARD_DIST,
                NULL);
            pcShip->SetName("III Vasa Chovo 1", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Vasa Chovo", g_asFlags[FLAG_THREE_VASA_CHOVO].m_vPos.x,
                g_asFlags[FLAG_THREE_VASA_CHOVO].m_vPos.y,
                g_asFlags[FLAG_THREE_VASA_CHOVO].m_vPos.z - FLAG_GUARD_DIST,
                NULL);
            pcShip->SetName("III Vasa Chovo 2", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Vasa Chovo", g_asFlags[FLAG_THREE_VASA_CHOVO].m_vPos.x,
                g_asFlags[FLAG_THREE_VASA_CHOVO].m_vPos.y + FLAG_GUARD_DIST,
                g_asFlags[FLAG_THREE_VASA_CHOVO].m_vPos.z, NULL);
            pcShip->SetName("III Vasa Chovo 3", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            break;
          case FLAG_TWO_NAROCH:
            pcShip = g_pcWorld->AddAI(
                "Naroch", g_asFlags[FLAG_TWO_NAROCH].m_vPos.x,
                g_asFlags[FLAG_TWO_NAROCH].m_vPos.y,
                g_asFlags[FLAG_TWO_NAROCH].m_vPos.z + FLAG_GUARD_DIST, NULL);
            pcShip->SetName("II Naroch 1", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            pcShip = g_pcWorld->AddAI(
                "Naroch", g_asFlags[FLAG_TWO_NAROCH].m_vPos.x,
                g_asFlags[FLAG_TWO_NAROCH].m_vPos.y,
                g_asFlags[FLAG_TWO_NAROCH].m_vPos.z - FLAG_GUARD_DIST, NULL);
            pcShip->SetName("II Naroch 2", SETNAME_TELL_VIEWS);
            pcShip->m_pcOwner = g_pcWorld->GetSelf();
            g_pcWorld->SetObjectToBotTeam(pcShip);
            break;
        }
        return;
      }
    }
  } else
    // online the server decides
    g_pcComm->SendHitFlag(0u, pcFlag->GetNetId(), true,
                          g_pcWorld->GetSelf()->GetNetId());
}

// FUNCTION: AOA_2_8_0 0x4B8B90
// ?CollideWithCaptureFlag@CCollisions@@QAEXPAVCGameShip@@0@Z
void CCollisions::CollideWithCaptureFlag(CGameShip* pcObj, CGameShip* pcFlag) {
  if (!pcObj) {
    g_cLog.Printf("WARNING ::CollideWithCaptureFlag pcObj NULL");
    return;
  }
  if (!pcFlag) {
    g_cLog.Printf("WARNING ::CollideWithCaptureFlag pcFlag NULL");
    return;
  }
  if (pcObj->IsPlayer() && !pcObj->m_pcFlag) {
    if (pcObj->m_pcLastFlag == pcFlag &&
        pcObj->m_dwFlagTime > g_pcTime->GetNow()) {
      pcObj->m_dwFlagTime = g_pcTime->GetNow() + m_lFlagTime;
      return;
    }
#if AOA_VERSION < AOA_2_9_2
    g_cLog.Printf("CCollisions::CollideWithCaptureFlag [%s]->[%s]",
                  pcObj->GetName(), pcFlag->GetName());
#endif
    pcObj->m_pcLastFlag = pcFlag;
    pcObj->m_dwFlagTime = g_pcTime->GetNow() + m_lFlagTime;
    g_pcComm->SendHitFlag(0u, pcFlag->GetNetId(), true,
                          g_pcWorld->GetSelf()->GetNetId());
  }
}

// TEMPLATE: AOA_2_8_0 0x4B8C90
// ??0?$CPtrDNode@USCollisionObj@@@@QAE@PAV?$CPtrDataList@USCollisionObj@@@@PAUSCollisionObj@@PBK@Z
// SYNTHETIC: AOA_2_8_0 0x4B8D40
// ??_G?$CPtrDNode@USCollisionObj@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59DDC8
// class CPtrDNode<SCollisionObj>
