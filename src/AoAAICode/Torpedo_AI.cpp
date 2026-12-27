// CTorpedoAI (0x568560-0x568896). No assert names the file; the name follows Missile_AI.cpp.
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "LogFile.hpp"
#include "GfxItemBase.hpp"
#include "AoA_SceneObj.hpp"
#include "MissileSystemData.hpp"
#include "ObjectAI.hpp"

// FUNCTION: AOA_2_8_0 0x568560
// ??0CTorpedoAI@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x5685a0
// ?GetKind@CTorpedoAI@@UAEHXZ
// SYNTHETIC: AOA_2_8_0 0x5685b0
// ??_GCTorpedoAI@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x5685d0
// ??1CTorpedoAI@@UAE@XZ
CTorpedoAI::CTorpedoAI()
{
    m_bAtTarget = false;
    m_bUnk2bc = false;
    m_dwLaunched = 0;
    m_dwFlightTime = 0;
    m_dwLifeTime = 0;
}

// FUNCTION: AOA_2_8_0 0x5685e0
// ?Launch@CTorpedoAI@@QAEXPAVCGameShip@@0@Z
void CTorpedoAI::Launch(CGameShip* pcTorpedo, CGameShip* pcTarget)
{
    if (!pcTorpedo || !pcTarget)
        return;
    SetObjectControlling(pcTorpedo);
    if (!pcTorpedo->m_pcSceneObj)
        return;
    CMissileSystemData* pcSystem = (CMissileSystemData*)pcTorpedo->m_pcSceneObj->Get(ceSystem);
    if (!pcSystem)
        return;
    if (pcSystem->GetFC() == ceFuseDistance)
    {
        CGfxItemBase* pcGfx = (CGfxItemBase*)pcTorpedo->m_pLabel;
        CGfxItemBase* pcTargetGfx = (CGfxItemBase*)pcTarget->m_pLabel;
        CSceneObj* pcTargetSystems = (CSceneObj*)pcTarget->m_pcSceneObj;
        if (!pcGfx || !pcTargetGfx || !pcTargetSystems)
            return;
        const CVector& rvPos = pcGfx->GetWorldPosRef();
        float fRadius = pcTargetGfx->GetRadius();
        const CVector& rvDir = (const CVector&)pcGfx->m_cNode.m_cFrame.m_vDir;
        const CVector& rvTarget = pcTargetGfx->GetWorldPosRef();
        float fDist = Distance(rvPos, rvTarget) - fRadius;
        float fMaxDist = fRadius + fRadius + fDist;
        CGfxHitTest cHits;
        if (pcTargetSystems->HitTest(rvPos, rvDir, fMaxDist, &cHits, false) && cHits.m_cHitItemList.GetCount() && cHits.m_cHitItemList[0].m_bHasPoint)
            fDist = sqrtf(cHits.m_cHitItemList[0].m_fDist);
        float fSpeed = pcTorpedo->m_sState.m_fSpeed;
        int iTime = (int)(fDist * 1000.0f / fSpeed);
        m_dwLaunched = g_cFrameStats.m_dwTime;
        m_dwFlightTime = iTime;
        m_bUnk2bc = false;
        m_bAtTarget = false;
        m_dwLifeTime = iTime + ceMissTime;
    }
    else if (pcSystem->GetFC() == ceFuseTime)
    {
        m_dwLaunched = g_cFrameStats.m_dwTime;
        m_bUnk2bc = false;
        m_bAtTarget = false;
        m_dwFlightTime = (DWORD)-1;
        m_dwLifeTime = pcSystem->GetDC();
    }
}

// FUNCTION: AOA_2_8_0 0x5687e0
void CTorpedoAI::DoTick()
{
    CObjectAI::DoTick();
    if (m_bRemove)
        return;
    if (!m_dwLaunched)
        return;
    CGameShip* pcShip = m_pcObjControlling;
    if (!pcShip || !pcShip->m_bActive)
        return;
    CMissileSystemData* pcSystem = (CMissileSystemData*)pcShip->m_pcSceneObj->Get(ceSystem);
    if (!pcSystem || pcSystem->m_iKind != 4)
    {
        g_cLog.Printf("WARNING: CTorpedoAI::DoTick() system not attached to object.");
        return;
    }
    DWORD dwTime = g_cFrameStats.m_dwTime - m_dwLaunched;
    if (dwTime >= m_dwLifeTime)
    {
        pcShip->m_bDead = true;
        return;
    }
    if (pcSystem->m_dwFC == ceFuseDistance && dwTime >= m_dwFlightTime)
        m_bAtTarget = true;
}
