// CTorpedoAI (0x568560-0x568896). No assert names the file; the name follows Missile_AI.cpp.
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../UtilCode/LogFile.hpp"
#include "../GfxCode/GfxItemBase.hpp"
#include "../AoADBaseCode/AoA_SceneObj.hpp"
#include "../AoADBaseCode/TunedSystemData.hpp"
#include "ObjectAI.hpp"

// FUNCTION: 0x568560 ??0CTorpedoAI@@QAE@XZ
// FUNCTION: 0x5685a0 ?GetKind@CTorpedoAI@@UAEHXZ
// FUNCTION: 0x5685b0 ??_GCTorpedoAI@@UAEPAXI@Z
// FUNCTION: 0x5685d0 ??1CTorpedoAI@@UAE@XZ
CTorpedoAI::CTorpedoAI()
{
    m_bAtTarget = false;
    m_bUnk2bc = false;
    m_dwLaunched = 0;
    m_dwFlightTime = 0;
    m_dwLifeTime = 0;
}

// Near miss: at the end the exe calls the Remove of the hits, ours expands it (96 bytes).
// FUNCTION: 0x5685e0 ?Launch@CTorpedoAI@@QAEXPAVCGameShip@@0@Z
void CTorpedoAI::Launch(CGameShip* pcTorpedo, CGameShip* pcTarget)
{
    if (!pcTorpedo || !pcTarget)
        return;
    SetObject(pcTorpedo);
    if (!pcTorpedo->m_pcSystems)
        return;
    CTunedShipSystem* pcSystem = (CTunedShipSystem*)pcTorpedo->m_pcSystems->Get(ceSystem);
    if (!pcSystem)
        return;
    if (pcSystem->m_dwFC == ceFuseDistance)
    {
        CGfxItemBase* pcGfx = (CGfxItemBase*)pcTorpedo->m_pLabel;
        CGfxItemBase* pcTargetGfx = (CGfxItemBase*)pcTarget->m_pLabel;
        CObjectSystems* pcTargetSystems = (CObjectSystems*)pcTarget->m_pcSystems;
        if (!pcGfx || !pcTargetGfx || !pcTargetSystems)
            return;
        const CVector& rvPos = pcGfx->GetWorldPosRef();
        float fRadius = pcTargetGfx->GetRadius();
        const CVector& rvDir = (const CVector&)pcGfx->m_cNode.m_cFrame.m_vDir;
        const CVector& rvTarget = pcTargetGfx->GetWorldPosRef();
        float fDist = Distance(rvPos, rvTarget) - fRadius;
        float fMaxDist = fRadius + fRadius + fDist;
        CGfxHitTest cHits;
        if (pcTargetSystems->HitTest(rvPos, rvDir, fMaxDist, &cHits, false) && cHits.m_cHits.GetCount() && cHits.m_cHits[0].m_bUnk04)
            fDist = sqrtf(cHits.m_cHits[0].m_fDist);
        float fSpeed = pcTorpedo->m_sState.m_fSpeed;
        int iTime = (int)(fDist * 1000.0f / fSpeed);
        m_dwLaunched = g_cFrameStats.m_dwTime;
        m_dwFlightTime = iTime;
        m_bUnk2bc = false;
        m_bAtTarget = false;
        m_dwLifeTime = iTime + ceMissTime;
    }
    else if (pcSystem->m_dwFC == ceFuseTime)
    {
        m_dwLaunched = g_cFrameStats.m_dwTime;
        m_bUnk2bc = false;
        m_bAtTarget = false;
        m_dwFlightTime = (DWORD)-1;
        m_dwLifeTime = pcSystem->GetDC();
    }
}

// FUNCTION: 0x5687e0
void CTorpedoAI::DoTick()
{
    CObjectAI::DoTick();
    if (m_bRemove)
        return;
    if (!m_dwLaunched)
        return;
    CGameShip* pcShip = m_pcShip;
    if (!pcShip || !pcShip->m_bUnk223)
        return;
    CTunedShipSystem* pcSystem = (CTunedShipSystem*)pcShip->m_pcSystems->Get(ceSystem);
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
