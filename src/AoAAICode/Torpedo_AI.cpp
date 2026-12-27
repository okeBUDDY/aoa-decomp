// CTorpedoAI (0x568560-0x568896). No assert names the file; the name follows
// Missile_AI.cpp.
// clang-format off: the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "LogFile.hpp"
// clang-format on
#include "AoA_SceneObj.hpp"
#include "GfxItemBase.hpp"
#include "MissileSystemData.hpp"
#include "ObjectAI.hpp"

// FUNCTION: AOA_2_8_0 0x568560
// ??0CTorpedoAI@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x5685A0
// ?GetKind@CTorpedoAI@@UAEHXZ
// SYNTHETIC: AOA_2_8_0 0x5685B0
// ??_GCTorpedoAI@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x5685D0
// ??1CTorpedoAI@@UAE@XZ
CTorpedoAI::CTorpedoAI() {
  m_bAtTarget = false;
  m_bUnused = false;
  m_dwLaunched = 0u;
  m_dwFlightTime = 0u;
  m_dwLifeTime = 0u;
}

// FUNCTION: AOA_2_8_0 0x5685E0
// ?Launch@CTorpedoAI@@QAEXPAVCGameShip@@0@Z
void CTorpedoAI::Launch(CGameShip* pcTorpedo, CGameShip* pcTarget) {
  if (!pcTorpedo || !pcTarget) return;
  SetObjectControlling(pcTorpedo);
  if (!pcTorpedo->m_pcSceneObj) return;
  CMissileSystemData* pcSystem =
      (CMissileSystemData*)pcTorpedo->m_pcSceneObj->Get(ceSystemMissile);
  if (!pcSystem) return;
  if (pcSystem->GetFuse() == ceFuseDistance) {
    CGfxItemBase* pcGfx = (CGfxItemBase*)pcTorpedo->m_pcGfxObj;
    CGfxItemBase* pcTargetGfx = (CGfxItemBase*)pcTarget->m_pcGfxObj;
    CSceneObj* pcTargetSystems = (CSceneObj*)pcTarget->m_pcSceneObj;
    if (!pcGfx || !pcTargetGfx || !pcTargetSystems) return;
    const CVector& rvPos = pcGfx->GetWorldPosRef();
    float fRadius = pcTargetGfx->GetRadius();
    const CVector& rvDir = (const CVector&)pcGfx->m_cNode.m_cFrame.m_vDir;
    const CVector& rvTarget = pcTargetGfx->GetWorldPosRef();
    float fDist = Distance(rvPos, rvTarget) - fRadius;
    float fMaxDist = fRadius + fRadius + fDist;
    CGfxHitTest cHits;
    if (pcTargetSystems->HitTest(rvPos, rvDir, fMaxDist, &cHits, false) &&
        cHits.m_cHitItemList.GetCount() && cHits.m_cHitItemList[0u].m_bHasPoint)
      fDist = sqrtf(cHits.m_cHitItemList[0u].m_fDist);
    float fSpeed = pcTorpedo->m_sState.m_fSpeed;
    int iTime = (int)(fDist * MS_PER_SECOND_F / fSpeed);
    m_dwLaunched = g_cFrameStats.m_dwTime;
    m_dwFlightTime = iTime;
    m_bUnused = false;
    m_bAtTarget = false;
    m_dwLifeTime = iTime + ceMissTime;
  } else if (pcSystem->GetFuse() == ceFuseTime) {
    m_dwLaunched = g_cFrameStats.m_dwTime;
    m_bUnused = false;
    m_bAtTarget = false;
    m_dwFlightTime = (DWORD)-1;
    m_dwLifeTime = pcSystem->GetLifeTime();
  }
}

// FUNCTION: AOA_2_8_0 0x5687E0
void CTorpedoAI::DoTick() {
  CObjectAI::DoTick();
  if (m_bRemove) return;
  if (!m_dwLaunched) return;
  CGameShip* pcShip = m_pcObjControlling;
  if (!pcShip || !pcShip->m_bActive) return;
  CMissileSystemData* pcSystem =
      (CMissileSystemData*)pcShip->m_pcSceneObj->Get(ceSystemMissile);
  if (!pcSystem || pcSystem->m_iKind != TUNED_KIND_TORPEDO) {
    g_cLog.Printf(
        "WARNING: CTorpedoAI::DoTick() system not attached to object.");
    return;
  }
  DWORD dwTime = g_cFrameStats.m_dwTime - m_dwLaunched;
  if (dwTime >= m_dwLifeTime) {
    pcShip->m_bDead = true;
    return;
  }
  if (pcSystem->m_dwFuse == ceFuseDistance && dwTime >= m_dwFlightTime)
    m_bAtTarget = true;
}
