#line 2 "D:\\dv\\aoa\\Src\\AoAAICode\\Missile_AI.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\Src\\AoAAICode\\Missile_AI.cpp"
#endif
// What flies a missile after its target (0x4E4D40-0x4E5254, original file
// D:\dv\aoa\Src\AoAAICode\Missile_AI.cpp).

#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "GfxItemBase.hpp"
#include "MissileSystemData.hpp"
#include "ObjectAI.hpp"
#include "TerrainNames.hpp"

extern CAOAWorld* g_pcWorld;  // 0x5E34F4

// it aims at a place behind its target, so that it does not brake
#define MISSILE_PILOT_RANGE -5000.0f
#define MISSILE_PILOT_SPEED 60000.0f
// nearer than that a missile steers more gently
#define MISSILE_NEAR_DIST 11000.0f
#define MISSILE_NEAR_DIVISOR 1.1f

// FUNCTION: AOA_2_8_0 0x4E4D40
// ??0CMissileAI@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4E4DE0
// ?GetKind@CMissileAI@@UAEHXZ
// SYNTHETIC: AOA_2_8_0 0x4E4DF0
// ??_GCMissileAI@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4E4E10
// ??1CAutoPilot@@QAE@XZ
CMissileAI::CMissileAI() {
  m_fAccel = -1.0f;
  m_fTurnAccel = 0;
  m_fTurnRate = 0;
  m_dwSystemId = 0u;
  m_iGfxItemId = 0;
  m_cPilot.SetFromEdge(false);
  m_cPilot.SetRange(MISSILE_PILOT_RANGE);
  m_cPilot.SetSpeed(MISSILE_PILOT_SPEED);
  m_cPilot.m_bMeet = true;
}

// FUNCTION: AOA_2_8_0 0x4E4E40
// ??1CMissileAI@@UAE@XZ
CMissileAI::~CMissileAI() {}

// The server scales how fast missiles speed up and turn.
inline float GetMissileScale() { return g_pcWorld->m_fAIBaseAccelFactor; }

// FUNCTION: AOA_2_8_0 0x4E4EB0
// ?DoTick@CMissileAI@@UAEXXZ
void CMissileAI::DoTick() {
  CObjectAI::DoTick();
  if (m_bRemove) return;
  CGameShip* pcShip = m_pcObjControlling;
  if (!pcShip || !pcShip->m_bActive) return;
  SShipState* psState = &pcShip->m_sState;
  SShipState* psTarget = &m_pcTarget->m_sState;
  if (m_fAccel == -1.0f) {
    m_dwScanTime = 0u;
    m_fAccel = GetMissileScale() * pcShip->m_sState.m_sLimits.m_usMaxAccel;
    m_fTurnAccel =
        GetMissileScale() * pcShip->m_sState.m_sLimits.m_usMaxPitchAccel;
    m_fTurnRate =
        GetMissileScale() * pcShip->m_sState.m_sLimits.m_usMaxPitchRate;
  }
  if (!m_pcTarget) {
    g_cLog.Printf("PANIC ::DoTick() m_pcTarget NULL");
    return;
  }
  if (!m_pcTarget->m_bActive) {
    pcShip->m_bDead = true;
    return;
  }
  CMissileSystemData* pcSystem =
      (CMissileSystemData*)pcShip->m_pcSceneObj->Get(ceSystemMissile);
  if (!pcSystem) {
    g_cLog.Printf(
        "WARNING: CMissileAI::DoTick() missile system not attached to missile "
        "object.");
    return;
  }
  float fAccuracy = pcSystem->m_dwAccuracy / PERCENT_PER_WHOLE;
  if (fAccuracy > m_fAccuracy) m_fAccuracy = fAccuracy;
  if (!(m_pcObjControlling->m_sState.m_dwControls & CONTROL_LOCKED_ON))
    m_fAccuracy = pcSystem->m_dwAccuracy / PERCENT_PER_WHOLE;
  float fScale;
  if (psState->DistanceTo(psTarget) > MISSILE_NEAR_DIST)
    fScale = m_fAccuracy * m_fAccuracy;
  else
    fScale = m_fAccuracy * m_fAccuracy / MISSILE_NEAR_DIVISOR;
  pcShip->m_sState.m_sLimits.m_usMaxAccel = (WORD)(fScale * m_fAccel);
  pcShip->m_sState.m_sLimits.m_usMaxRollRate = (WORD)(fScale * m_fTurnRate);
  pcShip->m_sState.m_sLimits.m_usMaxRollAccel = (WORD)(fScale * m_fTurnAccel);
  pcShip->m_sState.m_sLimits.m_usMaxPitchRate = (WORD)(fScale * m_fTurnRate);
  pcShip->m_sState.m_sLimits.m_usMaxPitchAccel = (WORD)(fScale * m_fTurnAccel);
  pcShip->m_sState.m_sLimits.m_usMaxYawRate = (WORD)(fScale * m_fTurnRate);
  pcShip->m_sState.m_sLimits.m_usMaxYawAccel = (WORD)(fScale * m_fTurnAccel);
  m_cPilot.SetTarget(m_pcTarget);
  m_cPilot.Update(pcShip);
}

// FUNCTION: AOA_2_8_0 0x4E5110
// ?Launch@CMissileAI@@QAEXK@Z
void CMissileAI::Launch(DWORD dwSystemId) {
  CGameShip* pcTgtObj = m_pcTarget;
  if (!pcTgtObj) return;
  CShipSystem* pcSystem = pcTgtObj->GetSceneObj()->FindById(dwSystemId);
  if (pcSystem && GetGfxLink(pcSystem)) {
    m_dwSystemId = dwSystemId;
    CGfxItemBase* pcGfx = (CGfxItemBase*)GetGfxLink(pcSystem);
    m_iGfxItemId = pcGfx->m_iItemId;
    D3DVECTOR vPos = *pcGfx->GetWorldPos();
    if (!pcTgtObj->m_pcGfxObj)
      g_cLog.Printf("[DEBUG WARNING] Msg[%s] %s:%d", "pcTgtObj->GetGfxObj()",
                    __FILE__, 0x151);
    ((CGfxItemBase*)pcTgtObj->m_pcGfxObj)
        ->ToLocalPos(&vPos.x, &vPos.y, &vPos.z);
    m_cPilot.SetOffset(vPos.x, vPos.y, vPos.z);
  } else {
    m_dwSystemId = 0u;
    m_iGfxItemId = 0;
    m_cPilot.SetOffset(0, 0, 0);
  }
}
