// Explosions (original: D:\dv\aoa\src\GfxCode\ExplosionHdlr.cpp).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include <d3d.h>
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/DataStream.hpp"
#include "../UtilCode/Random.hpp"
#include "../DirectXCode/DxObj.hpp"
#include "ExplosionHdlr.hpp"

extern CRandom* g_pRandom;          // 0x5e34ec

// FUNCTION: 0x5078c0 ??1SDebrisElement@@QAE@XZ
SDebrisElement::~SDebrisElement()
{
    if (pcDxMesh)
        g_pDx7Api->GetMeshMgr()->Remove(pcDxMesh, NULL);
}

// FUNCTION: 0x507920 ??0CExplosionHdlr@@QAE@XZ
CExplosionHdlr::CExplosionHdlr()
{
    m_dwTime = 0;
    m_pcObjMgr = NULL;
    m_dwUnk1c = 0;
    m_pcSfxMgr = NULL;
    m_fNearest = 0.0f;
    m_fFarthest = 0.0f;
}

// FUNCTION: 0x507950 ?ExplodeFighter@CExplosionHdlr@@QAEXPAVCGfxObj@@K@Z
void CExplosionHdlr::ExplodeFighter(CGfxObj* pcObj, DWORD dwTime)
{
    if (!m_pcObjMgr || !pcObj)
        return;
    CExplosionNode* pcNode = m_cExplosions.AddNode();
    CExplosion* pcExplosion = pcNode->m_pcItem;
    pcExplosion->m_eKind = CExplosion::ceFighter;
    pcExplosion->m_dwStart = dwTime;
    pcExplosion->m_dwDelay = g_pRandom->RandInt(100, 400);
    pcExplosion->m_dwLifetime = pcExplosion->m_dwDelay + 9200;
    pcExplosion->m_uEffectId = 0;
    pcExplosion->m_dwBreakFrom = 0;
    pcExplosion->m_dwBreakTime = 1200;
    pcExplosion->m_dwDebris = 45;
    pcExplosion->m_iSlowTime = 1000;
    pcExplosion->m_fSlow = 8.0f;
    pcExplosion->m_fUnk370 = 15.0f;
    pcExplosion->m_dwLastTime = dwTime;
    pcExplosion->m_cObj.Copy(*pcObj);
    pcExplosion->m_cObj.SetEnabled(true);
    pcExplosion->m_cObj.SetVisible(true);
    pcExplosion->m_cObj.m_bMeshLimits = false;

    // it tumbles
    CModelFrame& rcFrame = pcExplosion->m_cObj.m_cNode.m_cFrame;
    rcFrame.CopyAxes(*pcObj->m_cNode.GetMatrix());
    rcFrame.SetSpin(g_pRandom->RandLess(119, 60) * 0.01745329252f, 0.0f, false, 0.0f);
    rcFrame.m_vSpeed.y = g_pRandom->RandLess(83, 42) * 0.01745329252f;
    rcFrame.m_vSpeed.z = g_pRandom->RandLess(79, 40) * 0.01745329252f;
    m_pcObjMgr->AddRef(&pcExplosion->m_cObj, true);

    if (m_pcSfxMgr)
    {
        CGfxSfx* pcSfx = m_pcSfxMgr->Start("Fighter Explode_1.sfx", pcExplosion->m_cObj.m_iItemId);
        if (pcSfx)
            pcExplosion->m_uEffectId = pcSfx->m_uId;
    }
}

// FUNCTION: 0x507b40 ?ExplodeMine@CExplosionHdlr@@QAEXPAVCGfxObj@@K@Z
void CExplosionHdlr::ExplodeMine(CGfxObj* pcObj, DWORD dwTime)
{
    if (!m_pcObjMgr || !pcObj)
        return;
    CExplosionNode* pcNode = m_cExplosions.AddNode();
    CExplosion* pcExplosion = pcNode->m_pcItem;
    pcExplosion->m_eKind = CExplosion::ceMine;
    pcExplosion->m_dwStart = dwTime;
    pcExplosion->m_dwDelay = 0;
    pcExplosion->m_dwLifetime = 9200;
    pcExplosion->m_uEffectId = 0;
    pcExplosion->m_dwBreakFrom = 0;
    pcExplosion->m_dwBreakTime = 1200;
    pcExplosion->m_dwDebris = 45;
    pcExplosion->m_iSlowTime = 0;
    pcExplosion->m_fSlow = 8.0f;
    pcExplosion->m_fUnk370 = 15.0f;
    pcExplosion->m_dwLastTime = dwTime;
    pcExplosion->m_cObj.Copy(*pcObj);
    pcExplosion->m_cObj.SetEnabled(true);
    CModelFrame& rcFrame = pcExplosion->m_cObj.m_cNode.m_cFrame;
    rcFrame.CopyAxes(*pcObj->m_cNode.GetMatrix());
    m_pcObjMgr->AddRef(&pcExplosion->m_cObj, true);

    if (m_pcSfxMgr)
    {
        CGfxSfx* pcSfx = m_pcSfxMgr->Start("TurretMine Explode_1.sfx", pcExplosion->m_cObj.m_iItemId);
        if (pcSfx)
            pcExplosion->m_uEffectId = pcSfx->m_uId;
    }
}

// FUNCTION: 0x507c50 ?ExplodeMissile@CExplosionHdlr@@QAEXPAVCGfxObj@@K@Z
void CExplosionHdlr::ExplodeMissile(CGfxObj* pcObj, DWORD dwTime)
{
    if (!m_pcObjMgr || !pcObj)
        return;
    CExplosionNode* pcNode = m_cExplosions.AddNode();
    CExplosion* pcExplosion = pcNode->m_pcItem;
    pcExplosion->m_eKind = CExplosion::ceMissile;
    pcExplosion->m_dwStart = dwTime;
    pcExplosion->m_dwDelay = 0;
    pcExplosion->m_dwLifetime = 4200;
    pcExplosion->m_uEffectId = 0;
    pcExplosion->m_dwBreakFrom = 0;
    pcExplosion->m_dwBreakTime = 500;
    pcExplosion->m_iSlowTime = 0;
    pcExplosion->m_fSlow = 1.0f;
    pcExplosion->m_fUnk370 = 1.0f;
    pcExplosion->m_dwLastTime = dwTime;
    pcExplosion->m_dwDebris = 200;
    pcExplosion->m_cObj.Copy(*pcObj);

    CModelFrame& rcFrame = pcExplosion->m_cObj.m_cNode.m_cFrame;
    rcFrame.CopyAxes(*pcObj->m_cNode.GetMatrix());
    rcFrame.SetSpin(0.558f, 0.0f, false, 0.0f);
    CVector vVelocity = pcExplosion->m_cObj.m_cNode.m_vVelocity;
    vVelocity *= 0.01f;
    pcExplosion->m_cObj.m_cNode.m_vVelocity = vVelocity;
    m_pcObjMgr->AddRef(&pcExplosion->m_cObj, true);

    if (m_pcSfxMgr)
    {
        CGfxSfx* pcSfx = m_pcSfxMgr->Start("Missile Explode_1.sfx", pcExplosion->m_cObj.m_iItemId);
        if (pcSfx)
            pcExplosion->m_uEffectId = pcSfx->m_uId;
    }
}

// FUNCTION: 0x507dd0 ?Update@CExplosionHdlr@@QAEXPAUSView@CDx7Api@@@Z
// Near miss: the exe's frame is 8 bytes larger, it sets the new position through a
// reference without a null check, and it loads the matrix and vector parts in another order.
void CExplosionHdlr::Update(CDx7Api::SView* psView)
{
    DWORD dwElapsed = m_dwTime > 0 ? psView->m_dwTime - m_dwTime : 0;
    if (dwElapsed == 0 && m_dwTime != 0)
        return;
    float fTime = dwElapsed * 0.001f;
    m_dwTime = psView->m_dwTime;
    m_fNearest = 1e9f;
    m_fFarthest = 0.0f;

    CExplosionNode* pcNode;
    for (pcNode = m_cExplosions.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CExplosion* pcExplosion = pcNode->m_pcItem;
        CModelFrame* pcFrame = &pcExplosion->m_cObj.m_cNode.m_cFrame;
        pcExplosion->m_cObj.Move(fTime);
        pcExplosion->m_cObj.SetTime(psView->m_dwTime);
        int iAge = psView->m_dwTime - pcExplosion->m_dwDelay - pcExplosion->m_dwStart;

        const D3DVECTOR* pvPos = pcExplosion->m_cObj.GetWorldPos();
        float fRadius = pcExplosion->m_cObj.m_fRadius;
        CVector vToObj(pvPos->x - psView->m_vPos.x, pvPos->y - psView->m_vPos.y, pvPos->z - psView->m_vPos.z);
        float fDist = (vToObj.y * psView->m_vDir.y + vToObj.z * psView->m_vDir.z) + vToObj.x * psView->m_vDir.x;
        AddRange(fDist, fRadius);

        m_pcSfxMgr->SetMatrix(pcExplosion->m_cObj.m_iItemId, pcFrame);

        int iSinceStart = psView->m_dwTime - pcExplosion->m_dwStart;
        DWORD dwSinceStart = iSinceStart > 0 ? iSinceStart : -iSinceStart;
        DWORD dwFrom = pcExplosion->m_dwBreakFrom + pcExplosion->m_dwDelay;
        if (psView->m_dwTime - pcExplosion->m_dwLastTime < 300 && dwSinceStart > dwFrom
            && dwSinceStart < pcExplosion->m_dwBreakTime + dwFrom)
        {
            CVector vZero(0.0f, 0.0f, 0.0f);
            for (CDebrisNode* pcNew = Break(pcExplosion, &pcExplosion->m_cObj, vZero, 2); pcNew;
                pcNew = pcNew->m_pcNext)
            {
                SDebrisElement* psDebrisElement = pcNew->m_pcItem;
                psDebrisElement->m_dwStart = psView->m_dwTime;
                CGfxSfx* pcTrail = NULL;
                switch (pcExplosion->m_eKind)
                {
                case CExplosion::ceFighter:
                    pcTrail = m_pcSfxMgr->Start("Fighter Debris Trail_1.sfx", psDebrisElement->m_cMesh.m_iItemId);
                    break;
                case CExplosion::ceMine:
                    pcTrail = m_pcSfxMgr->Start("TurretMine Debris Trail_1.sfx", psDebrisElement->m_cMesh.m_iItemId);
                    break;
                case CExplosion::ceMissile:
                    pcTrail = m_pcSfxMgr->Start("Missile Debris Trail_1.sfx", psDebrisElement->m_cMesh.m_iItemId);
                    break;
                }
                psDebrisElement->m_uEffectId = pcTrail ? pcTrail->m_uId : 0;
            }
        }
        pcExplosion->m_dwLastTime = psView->m_dwTime;

        for (CDebrisNode* pcDebris = pcExplosion->m_cDebris.m_pcFirstNode; pcDebris; pcDebris = pcDebris->m_pcNext)
        {
            SDebrisElement* psDebrisElement = pcDebris->m_pcItem;
            CDxMat* pcMat = psDebrisElement->pcDxMesh->m_pcMat;
            if (pcMat && iAge >= 0)
            {
                // it cools down
                pcMat->SetGray((pcExplosion->m_dwLifetime * 155 - iAge * 155) / pcExplosion->m_dwLifetime + 100);
            }

            if (psDebrisElement->m_iSlowed == 0 && iAge > pcExplosion->m_iSlowTime)
            {
            CModelFrame* pcDebrisFrame = &psDebrisElement->m_cMesh.m_cNode.m_cFrame;
                psDebrisElement->m_fSpeed = pcExplosion->m_fSlow * psDebrisElement->m_fSpeed;
                pcDebrisFrame->m_vSpeed.z = g_pRandom->RandLess(179, 90) * 0.01745329252f;
                pcDebrisFrame->m_vSpeed.y = g_pRandom->RandLess(219, 110) * 0.01745329252f;
                pcDebrisFrame->SetSpin(g_pRandom->RandLess(119, 60) * 0.01745329252f, 0.0f, false, 0.0f);
                psDebrisElement->m_iSlowed++;
            }

            CModelFrame* pcDebrisFrame = &psDebrisElement->m_cMesh.m_cNode.m_cFrame;
            float fSpeed = psDebrisElement->m_fSpeed;
            CVector vOwn(psDebrisElement->m_vDir.x * fSpeed, psDebrisElement->m_vDir.y * fSpeed, psDebrisElement->m_vDir.z * fSpeed);
            CVector vSpeed(vOwn.x + psDebrisElement->m_vSpeed.x, vOwn.y + psDebrisElement->m_vSpeed.y, vOwn.z + psDebrisElement->m_vSpeed.z);
            CVector vStep(vSpeed.x * fTime, vSpeed.y * fTime, vSpeed.z * fTime);
            CVector vNew(vStep.x + pcDebrisFrame->m_vPos.x, vStep.y + pcDebrisFrame->m_vPos.y, vStep.z + pcDebrisFrame->m_vPos.z);
            CMatrix& rcMatrix = psDebrisElement->m_cMesh.m_cNode.m_cFrame;
            rcMatrix.m_vPos.x = vNew.x;
            rcMatrix.m_vPos.y = vNew.y;
            rcMatrix.m_vPos.z = vNew.z;
            psDebrisElement->m_cMesh.SetTime(psView->m_dwTime);

            CVector vToDebris(vNew.x - psView->m_vPos.x, vNew.y - psView->m_vPos.y, vNew.z - psView->m_vPos.z);
            fDist = (vToDebris.x * psView->m_vDir.x + vToDebris.z * psView->m_vDir.z) + vToDebris.y * psView->m_vDir.y;
            AddRange(fDist, fRadius);

            if (psDebrisElement->m_uEffectId != 0)
            {
                CMatrix cMatrix = *(CMatrix*)pcDebrisFrame;
                cMatrix.m_vPos.x += psDebrisElement->m_vEffect.x;
                cMatrix.m_vPos.y += psDebrisElement->m_vEffect.y;
                cMatrix.m_vPos.z += psDebrisElement->m_vEffect.z;
                m_pcSfxMgr->SetMatrix(psDebrisElement->m_uEffectId, &cMatrix);
            }
        }
    }

    for (pcNode = m_cExplosions.m_pcFirstNode; pcNode;)
    {
        CExplosionNode* pcOld = NULL;
        if (psView->m_dwTime - pcNode->m_pcItem->m_dwStart > pcNode->m_pcItem->m_dwLifetime)
            pcOld = pcNode;
        pcNode = pcNode->m_pcNext;
        if (pcOld)
        {
            g_cLog.Printf("Removing Exploding object (%s)", pcOld->m_pcItem->m_cObj.m_cName.Str());
            g_pDx7Api->m_pcObjMgr->Remove((CDxObj*)pcOld->m_pcItem->m_cObj.FindLink(CGfxItemBase::ceLinkDxMesh));
            delete pcOld;
        }
    }
    if (m_fNearest < 0.0f || m_fNearest >= 1e8f)
        m_fNearest = 0.0f;
}

// FUNCTION: 0x509c30 ?AddNode@?$CLinkIDList@VCExplosion@@I@@QAEPAV?$CLinkIDNode@VCExplosion@@I@@XZ
// FUNCTION: 0x509db0 ??_G?$CLinkIDNode@VCExplosion@@I@@UAEPAXI@Z
// FUNCTION: 0x509ee0 ??1CExplosion@@QAE@XZ

// Compiled from headers in this file:
// FUNCTION: 0x46a2d0 ?Ran1@CRandomGen@@QAEMXZ
