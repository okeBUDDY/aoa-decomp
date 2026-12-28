// What an AI script can do: Looks for the nearest target (0x4E0300).
// The file name is a guess.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include <math.h>
#include "AIActions.hpp"
#include "ClientComm.h"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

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
  float fBestSq = m_fRangeSq;
  pcObjAI->m_iTargetDist = 0;
  int i;
  for (i = 0; i < g_pcWorld->GetSelfCount(); i++) {
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
    if (pcSelf->m_bActive && pcSelf->GetTeam() != pcObj->GetTeam() &&
        !pcSelf->IsChaseTarget()) {
      float fDZ = pcSelf->GetState()->m_vPos.z - fZ;
      float fDY = pcSelf->GetState()->m_vPos.y - fY;
      float fDX = pcSelf->GetState()->m_vPos.x - fX;
      float fDistSq = fDX * fDX + fDY * fDY + fDZ * fDZ;
      if (fDistSq < fBestSq) {
        fBestSq = fDistSq;
        pcObjAI->m_iTargetDist = (int)sqrtf(fDistSq);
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
      float fDistSq = fDX * fDX + fDY * fDY + fDZ * fDZ;
      if (fDistSq < fBestSq) {
        fBestSq = fDistSq;
        pcObjAI->m_iTargetDist = (int)sqrtf(fDistSq);
        pcObjAI->SetTarget(pcShip);
      }
    }
  }
}
