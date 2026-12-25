// The effects of beam guns and of turrets that blow up (0x4b8e80-0x4b8fa9).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../GfxCode/ExplosionHdlr.hpp"
#include "../GfxCode/GfxItemBase.hpp"
#include "../AoADBaseCode/GunSystemData.hpp"
#include "AoA_Gunshot.hpp"

#define TURRET_SYSTEM   0xc     // CShipSystem::m_iType
#define CANNON_GRADE    500     // smaller guns have no effect of their own

// FUNCTION: 0x4b8e70
CBeamHdlr g_cBeams;                             // 0x5e3da4

// FUNCTION: 0x4b8f90 ?GetTopParent@CGfxItemBase@@QAEPAV1@XZ
inline CGfxItemBase* CGfxItemBase::GetTopParent()
{
    if (m_pcParent)
        return m_pcParent->GetTopParent();
    return this;
}

// FUNCTION: 0x4b8e80 ?OnSystemDestroyed@CBeamHdlr@@QAEXPAVCShipSystem@@PAVCGfxItemBase@@@Z
void CBeamHdlr::OnSystemDestroyed(CShipSystem* pcSystem, CGfxItemBase* pcItem)
{
    if (!pcItem || !g_pDx7Api)
        return;
    CMatrix* pcMatrix = pcItem->m_cNode.GetMatrix();
    pcItem = pcItem->GetTopParent();
    CGfxSfxMgr* pcSfxMgr = g_pDx7Api->m_pcSfxMgr;
    if (pcSystem->m_iType == TURRET_SYSTEM)
    {
        g_cLog.Printf("Loading turret explosion effect");
        int iItemId = pcItem->m_iItemId;
        CGfxSfx* pcSfx = pcSfxMgr->Add("TurretExp01.sfx", (CVector*)&pcMatrix->m_vPos, iItemId,
            (CVector*)&pcMatrix->m_vDir, (CVector*)&pcMatrix->m_vRight);
        if (pcSfx)
            pcSfx->Attach(pcItem);
    }
}

// FUNCTION: 0x4b8f10 ?Fire@CBeamHdlr@@QAEXPAVCGunSystem@@PAVCGfxItemBase@@@Z
void CBeamHdlr::Fire(CGunSystem* pcGun, CGfxItemBase* pcItem)
{
    if (!pcItem || !g_pDx7Api)
        return;
    CGfxItemBase* pcTop = pcItem->GetTopParent();
    if ((unsigned int)((CGunShipSystem*)pcGun)->GetGradeValue() >= CANNON_GRADE)
    {
        CMatrix* pcMatrix = pcItem->GetWorldMatrix();
        int iItemId = pcTop->m_iItemId;
        CGfxSfxMgr* pcSfxMgr = g_pDx7Api->m_pcSfxMgr;
        CGfxSfx* pcSfx = pcSfxMgr->Add("CannonFire01.sfx", (CVector*)&pcItem->m_cNode.GetPos(), iItemId, (CVector*)&pcMatrix->m_vDir, (CVector*)&pcMatrix->m_vUp);
        if (pcSfx)
            pcSfx->Attach(pcTop);
    }
}

// Folded with another empty function in the exe (0x402060).
void CBeamHdlr::OnMissileHit(CShipSystem* pcWarhead, CGfxItemBase* pcMissile, CGfxItemBase* pcTarget, CGfxItemBase* pcItem)
{
}
