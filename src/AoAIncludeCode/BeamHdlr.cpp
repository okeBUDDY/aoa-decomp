// The effects of beam guns and of turrets that blow up (0x4B8E80-0x4B8FA9).
// clang-format off: the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
// clang-format on
#include "AoA_Gunshot.hpp"
#include "Dx7Api.hpp"
#include "ExplosionHdlr.hpp"
#include "GfxItemBase.hpp"
#include "GunSystemData.hpp"

#define CANNON_GRADE 500u  // smaller guns have no effect of their own

// SYNTHETIC: AOA_2_8_0 0x4B8E70
// $E
// GLOBAL: AOA_2_8_0 0x5E3DA4
CBeamHdlr g_cBeams;

// FUNCTION: AOA_2_8_0 0x4B8E80
// ?OnSystemDestroyed@CBeamHdlr@@QAEXPAVCShipSystem@@PAVCGfxItemBase@@@Z
void CBeamHdlr::OnSystemDestroyed(CShipSystem* pcSystem, CGfxItemBase* pcItem) {
  if (!pcItem || !g_pcGfx) return;
  CMatrix* pcMatrix = pcItem->m_cNode.GetMatrix();
  pcItem = pcItem->GetTopParent();
  CGfxSfxMgr* pcSfxMgr = g_pcGfx->m_pcSfxMgr;
  if (pcSystem->m_iType == ceSystemGun) {
    g_cLog.Printf("Loading turret explosion effect");
    int iItemId = pcItem->m_iItemId;
    CGfxSfx* pcSfx = pcSfxMgr->Add(
        "TurretExp01.sfx", (CVector*)&pcMatrix->m_vPos, iItemId,
        (CVector*)&pcMatrix->m_vDir, (CVector*)&pcMatrix->m_vRight);
    if (pcSfx) pcSfx->Attach(pcItem);
  }
}

// FUNCTION: AOA_2_8_0 0x4B8F10
// ?Fire@CBeamHdlr@@QAEXPAVCGunSystemData@@PAVCGfxItemBase@@@Z
void CBeamHdlr::Fire(CGunSystemData* pcGun, CGfxItemBase* pcItem) {
  if (!pcItem || !g_pcGfx) return;
  CGfxItemBase* pcTop = pcItem->GetTopParent();
  if ((unsigned int)pcGun->GetCaliber() >= CANNON_GRADE) {
    CMatrix* pcMatrix = pcItem->GetWorldMatrix();
    int iItemId = pcTop->m_iItemId;
    CGfxSfxMgr* pcSfxMgr = g_pcGfx->m_pcSfxMgr;
    CGfxSfx* pcSfx =
        pcSfxMgr->Add("CannonFire01.sfx", &pcItem->m_cNode.GetPos(), iItemId,
                      (CVector*)&pcMatrix->m_vDir, (CVector*)&pcMatrix->m_vUp);
    if (pcSfx) pcSfx->Attach(pcTop);
  }
}

// FUNCTION: AOA_2_8_0 0x4B8F90
// ?GetTopParent@CGfxItemBase@@QAEPAV1@XZ
CGfxItemBase* CGfxItemBase::GetTopParent() {
  if (m_pcParent) return m_pcParent->GetTopParent();
  return this;
}

// Folded with another empty function in the exe (0x402060).
void CBeamHdlr::OnMissileHit(CShipSystem* pcWarhead, CGfxItemBase* pcMissile,
                             CGfxItemBase* pcTarget, CGfxItemBase* pcItem) {}
