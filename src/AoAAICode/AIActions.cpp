// What an AI script can do and the events it does it on (0x4E0300-0x4E0D6F,
// original directory D:\dv\aoa\src\AoAAICode; the file name is a guess).
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include <math.h>
#include "AIActions.hpp"
#include "ClientComm.h"
#include "GfxObj.hpp"
#include "Random.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

extern CRandom* g_pcRandom;  // 0x5E34EC

// FUNCTION: AOA_2_8_0 0x4E0300
// ?DoAction@CActionAcquireHostile@@UAEXPAVCObjectAI@@@Z
void CActionAcquireHostile::DoAction(CObjectAI* pcObjAI) {
  g_cLog.Printf("Acquiring Hostile Target");
  if (!pcObjAI) {
    g_cLog.Printf("WARNING CActionAcquireHostile::DoAction pcObjAI null");
    return;
  }
  CGameShip* pcObj = pcObjAI->m_pcObjControlling;
  CShipSystem* pcSystem = pcObjAI->m_pcSystem;
  if (!pcObj) {
    g_cLog.Printf("WARNING CActionAcquireHostile::DoAction pcObj null");
    return;
  }
  pcObjAI->SetTarget(NULL);
  // where it looks from: the turret or the ship
  float fX, fY, fZ;
  if (pcSystem) {
    CGfxObj* pcGfx = GetGfxLink(pcSystem);
    if (!pcGfx) {
      g_cLog.Printf(
          "WARNING CActionAcquireHostile::DoAction GetGfxLink returned NULL");
      return;
    }
    fX = pcGfx->GetWorldPos()->x;
    fY = pcGfx->GetWorldPos()->y;
    fZ = pcGfx->GetWorldPos()->z;
  } else {
    fX = pcObj->GetState()->m_vPos.x;
    fY = pcObj->GetState()->m_vPos.y;
    fZ = pcObj->GetState()->m_vPos.z;
  }
  // the nearest player of another team in range
  float fBest2 = m_fRange2;
  pcObjAI->m_iTargetDist = 0;
  int i;
  for (i = 0; i < g_pcWorld->GetSelfCount(); i++) {
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
    if (pcSelf->m_bActive && pcSelf->GetTeam() != pcObj->GetTeam() &&
        !pcSelf->IsChaseTarget()) {
      float fDZ = pcSelf->GetState()->m_vPos.z - fZ;
      float fDY = pcSelf->GetState()->m_vPos.y - fY;
      float fDX = pcSelf->GetState()->m_vPos.x - fX;
      float fDist2 = fDX * fDX + fDY * fDY + fDZ * fDZ;
      if (fDist2 < fBest2) {
        fBest2 = fDist2;
        pcObjAI->m_iTargetDist = (int)sqrtf(fDist2);
        pcObjAI->SetTarget(pcSelf);
      }
    }
  }
  // or a nearer ship that the computer may attack
  for (i = 0; i < g_pcWorld->GetShipCount(); i++) {
    CGameShip* pcShip = g_pcWorld->GetShip(i);
    if (pcShip->m_bActive && pcShip->GetTeam() != pcObj->GetTeam() &&
        !pcShip->IsChaseTarget() && pcShip->m_bAITarget) {
      float fDZ = pcShip->GetState()->m_vPos.z - fZ;
      float fDY = pcShip->GetState()->m_vPos.y - fY;
      float fDX = pcShip->GetState()->m_vPos.x - fX;
      float fDist2 = fDX * fDX + fDY * fDY + fDZ * fDZ;
      if (fDist2 < fBest2) {
        fBest2 = fDist2;
        pcObjAI->m_iTargetDist = (int)sqrtf(fDist2);
        pcObjAI->SetTarget(pcShip);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4E0580
// ??0CActionEmit@@QAE@XZ
CActionEmit::CActionEmit() {
  m_pcString = NULL;
  m_iEmitType = 0;
}

// FUNCTION: AOA_2_8_0 0x4E05C0
// ??1CActionEmit@@UAE@XZ
CActionEmit::~CActionEmit() { SAFE_DELETE(m_pcString); }

// FUNCTION: AOA_2_8_0 0x4E0630
// ?SetStringToEmit@CActionEmit@@QAEXPBD@Z
void CActionEmit::SetStringToEmit(const char* pcStr) {
  if (!pcStr) {
    g_cLog.Printf("PANIC ::SetStringToEmit buf NULL");
    return;
  }
  SAFE_DELETE(m_pcString);
  m_pcString = new char[strlen(pcStr) + 1u];
  strcpy(m_pcString, pcStr);
}

// Sends player iSelf a text that comes from object dwFromId.
static inline void Tell(int iSelf, DWORD dwFromId, CStr& rcText) {
  g_pcComm->SendDirectMessage(iSelf, dwFromId, 0u, &rcText);
}

// FUNCTION: AOA_2_8_0 0x4E06B0
// ?DoAction@CActionEmit@@UAEXPAVCObjectAI@@@Z
void CActionEmit::DoAction(CObjectAI* pcObjAI) {
  if (!m_pcString) {
    g_cLog.Printf("WARNING CActionEmit::DoAction null String");
    return;
  }
  if (!pcObjAI) {
    g_cLog.Printf("WARNING CActionEmit::DoAction null pcObjAI");
    return;
  }
  CGameShip* pcObj = pcObjAI->m_pcObjControlling;
  if (!pcObj) {
    g_cLog.Printf("WARNING CActionEmit::DoAction null O");
    return;
  }
  for (int i = 1; i < g_pcWorld->m_ucMaxPlayers; i++) {
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
    switch (m_iEmitType) {
      case EMIT_HOSTILE:
      case EMIT_FRIEND:
      case EMIT_UNFRIENDLY:
      case EMIT_ALLIED:
      case EMIT_NEUTRAL:
        break;
      case EMIT_TEAM:
        if (pcObj->GetTeam() == pcSelf->m_pcTeam)
          Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
        break;
      case EMIT_NOT_TEAM:
        if (pcObj->GetTeam() != pcSelf->GetTeam())
          Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
        break;
      case EMIT_ARENA:
        Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
        break;
      case EMIT_LAST_ATTACKED:
        if (pcObjAI->m_pcTarget && pcObjAI->m_pcTarget == pcSelf)
          Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
        break;
      default:
        g_cLog.Printf("CActionEmit::DoAction unhandled emit type [%d]",
                      m_iEmitType);
        break;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4E09C0
// ??0CActionGuessTargetPosition@@QAE@XZ
CActionGuessTargetPosition::CActionGuessTargetPosition() {
  m_iUnusedAccuracy = 0;
  m_iMissBy = MISS_BY_ECM;
  m_fLastAccuracy = 0;
}

// FUNCTION: AOA_2_8_0 0x4E09F0
// ?DoAction@CActionGuessTargetPosition@@UAEXPAVCObjectAI@@@Z
void CActionGuessTargetPosition::DoAction(CObjectAI* pcObjAI) {
  if (!g_pcWorld->m_bServer) return;
  if (!pcObjAI) {
    g_cLog.Printf("WARNING CActionGuessTargetPosition::DoAction null pcObjAI");
    return;
  }
  if (!pcObjAI->m_pcObjControlling) {
    g_cLog.Printf(
        "WARNING CActionGuessTargetPosition::DoAction [%s] null Object "
        "Controlling",
        pcObjAI->m_szName);
    return;
  }
  if (!pcObjAI->m_pcTarget) {
    g_cLog.Printf(
        "WARNING CActionGuessTargetPosition::DoAction [%s] null Target "
        "Controlling",
        pcObjAI->m_szName);
    return;
  }
  float fMiss = 1.0f - pcObjAI->GetAccuracy();
  float fRange = g_pcWorld->m_fGuessRange;
  if (m_iMissBy == MISS_BY_RANDOM) fMiss = 1.0f;
  float fX = g_pcRandom->RandUpTo(fRange) * fMiss;
  float fY = g_pcRandom->RandUpTo(fRange) * fMiss;
  float fZ = g_pcRandom->RandUpTo(fRange) * fMiss;
  m_fLastAccuracy = pcObjAI->GetAccuracy();
  if (g_pcRandom->RandBit()) fX = -fX;
  if (g_pcRandom->RandBit()) fY = -fY;
  if (g_pcRandom->RandBit()) fZ = -fZ;
  pcObjAI->SetGuess(fX, fY, fZ);
}

// FUNCTION: AOA_2_8_0 0x4E0C60
// ??0CActionIntercept@@QAE@XZ
CActionIntercept::CActionIntercept() {}

// FUNCTION: AOA_2_8_0 0x4E0D00
// ?DoAction@CActionIntercept@@UAEXPAVCObjectAI@@@Z
void CActionIntercept::DoAction(CObjectAI* pcObjAI) {
  if (!pcObjAI) {
    g_cLog.Printf("WARNING CActionIntercept::DoAction null pcObjAI");
    return;
  }
  CGameShip* pcTarget = g_pcWorld->FindObjectByName(m_sWaypoint.m_cName.Str());
  if (pcTarget)
#if AOA_VERSION >= AOA_2_9_2
    pcObjAI->InitInterceptAI(pcTarget, 0);
#else
    pcObjAI->InitInterceptAI(pcTarget);
#endif
  else
    pcObjAI->InitInterceptAI(m_fSpeed, m_dwDelay, m_fInterceptUnused,
                             &m_sWaypoint);
}

// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x4E09E0
// ??1CActionGuessTargetPosition@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4E0CA0
// ??1CActionIntercept@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4E05A0
// ??_GCActionEmit@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4E0C80
// ??_GCActionIntercept@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4E3850
// ??_GCActionGuessTargetPosition@@UAEPAXI@Z
