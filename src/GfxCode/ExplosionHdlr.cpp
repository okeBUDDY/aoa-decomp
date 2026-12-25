// Explosions (original: D:\dv\aoa\src\GfxCode\ExplosionHdlr.cpp).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include <d3d.h>
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/DataStream.hpp"
#include "../UtilCode/Random.hpp"
#include "../DirectXCode/DxObj.hpp"
#include "FaceInfo.hpp"
#include "ExplosionHdlr.hpp"

extern CRandom* g_pRandom;          // 0x5e34ec

static inline void SetFSpeed(SDebrisElement* ps, float f) { ps->m_fSpeed = f; }
static inline CGfxMesh& GetMesh(SDebrisElement* ps) { return ps->m_cMesh; }
static inline CGfxMat& GetMat(SDebrisElement* ps) { return ps->m_cMesh.m_pcActiveRenderConfig->m_cMat; }
static inline CGfxMat& GetMat(CGfxMesh& rc) { return rc.m_pcActiveRenderConfig->m_cMat; }
static inline float DotOf(const CVector& a, const CVector& b) { return (a.x * b.x) + (a.y * b.y) + (a.z * b.z); }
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
        float fDist = (vToObj.y * psView->m_cFrame.m_vDir.y + vToObj.z * psView->m_cFrame.m_vDir.z) + vToObj.x * psView->m_cFrame.m_vDir.x;
        AddRange(fDist, fRadius);

        m_pcSfxMgr->SetMatrix(pcExplosion->m_cObj.m_iItemId, pcFrame);

        int iSinceStart = psView->m_dwTime - pcExplosion->m_dwStart;
        DWORD dwSinceStart = iSinceStart > 0 ? iSinceStart : -iSinceStart;
        DWORD dwFrom = pcExplosion->m_dwBreakFrom + pcExplosion->m_dwDelay;
        if (psView->m_dwTime - pcExplosion->m_dwLastTime < 300 && dwSinceStart > dwFrom
            && dwSinceStart < pcExplosion->m_dwBreakTime + dwFrom)
        {
            CVector vZero(0.0f, 0.0f, 0.0f);
            for (CDebrisNode* pcNew = Break(&pcExplosion->m_cObj, pcExplosion, vZero, 2); pcNew;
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
            fDist = (vToDebris.x * psView->m_cFrame.m_vDir.x + vToDebris.z * psView->m_cFrame.m_vDir.z) + vToDebris.y * psView->m_cFrame.m_vDir.y;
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

// one of the pieces' axes, not yet one long
#define DEBRIS_RANDOM ((float)g_pRandom->RandRange(-100, 100))

static inline void PutCorner(SMeshFace* pcFace, int iCorner, WORD wVertex) { pcFace->m_awVertex[iCorner] = wVertex; }
static inline WORD GetCorner(const SMeshFace* psFace, int iCorner) { return psFace->m_awVertex[iCorner]; }
static inline void SetUnk208(CDxMesh* pcMesh, bool b) { pcMesh->m_bUnk208 = b; }
static inline void SetUseMatrix(CDxMesh* pcMesh, bool b) { pcMesh->m_bUseMatrix = b; }
static inline void CopyMatrix(const CMatrix* pcFrom, CModelFrame* pcTo) { *(CMatrix*)pcTo = *pcFrom; }
static inline void AddScaled(CVector& rvVec, const CVector& rvDir, float fScale)
{
    rvVec.x += rvDir.x * fScale;
    rvVec.y += rvDir.y * fScale;
    rvVec.z += rvDir.z * fScale;
}


// FUNCTION: 0x508520 ?Break@CExplosionHdlr@@QAEPAV?$CLinkIDNode@USDebrisElement@@I@@PAVCGfxObj@@PAVCExplosion@@ABVCVector@@H@Z
// Near miss: 25 bytes. All instructions are the same; seven address sums and one float sum have their parts the other way round, and two loads are swapped.
CDebrisNode* CExplosionHdlr::Break(CGfxObj* pcFrom, CExplosion* pcExplosion, const CVector& rvPos, int iMode)
{
    if (!g_pRandom)
        return NULL;
    unsigned int uPieces = 0;
    unsigned int uTries = 0;
    CDebrisNode* pcFirst = NULL;
    for (CGfxMeshNode* pcMeshNode = pcFrom->m_cMeshes.m_pcFirstNode; pcMeshNode; pcMeshNode = pcMeshNode->m_pcNext)
    {
        CGfxMesh* pcMesh = pcMeshNode->m_pcItem;
        CVarArray<SMeshVertex> cVertices(true);
        CVarArray<SMeshFace> cFaces(true);
        cFaces = pcMesh->m_cFaces;
        cVertices = pcMesh->m_cVertices;
        while (uPieces < iMode && uTries < iMode)
        {
            unsigned int i;
            // the piece is what lies in a random beam from rvPos on
            CVector vDir(DEBRIS_RANDOM, DEBRIS_RANDOM, DEBRIS_RANDOM);
            float fLen = vDir.GetLen();
            if (fLen < 0.01f)
            {
                uTries++;
                continue;
            }
            vDir.DivideBy(fLen);
            CVector vUp(DEBRIS_RANDOM, DEBRIS_RANDOM, DEBRIS_RANDOM);
            fLen = vUp.GetLen();
            if (fLen < 0.01f)
            {
                uTries++;
                continue;
            }
            vUp.x /= fLen; vUp.y /= fLen; vUp.z /= fLen;
            CVector vSide = vUp;
            vSide.CrossWith(vDir);
            vSide.NormalizeLen();
            vUp = vDir;
            vUp.CrossWith(vSide);
            vUp.NormalizeLen();

            CVarArray<SMeshFace> cNewFaces(true);
            cNewFaces.SetGrowBy(cFaces.m_uCount);
            CVarArray<DWORD> cIndices(true);
            cIndices.SetGrowBy(cFaces.m_uCount * 3);
            float fDist = (float)g_pRandom->RandRange(0, (unsigned int)pcMesh->m_fRadius >> 2);
            for (i = 0; i < cVertices.m_uCount; i++)
            {
                CVector vRel;
                vRel.SetDiff(cVertices.m_pacList[i].m_vPos, rvPos);
                if (DotOf(vRel, vDir) < fDist)
                    continue;
                float fSide = DotOf(vRel, vSide);
                if (fSide > 22.0f || fSide < -22.0f)
                    continue;
                float fUp = DotOf(vRel, vUp);
                if (fUp > 18.0f || fUp < -18.0f)
                    continue;
                // its triangles move over to the piece
                unsigned int uCount = cFaces.m_uCount;
                int iFace = 0;
                for (unsigned int j = 0; j < uCount; j++)
                {
                    SMeshFace& rsFace = cFaces.m_pacList[iFace];
                    if (rsFace.FindCorner(i) != 3)
                    {
                        cNewFaces.Add(rsFace);
                        for (unsigned int k = 0; k < 3; k++)
                            cIndices.Add((DWORD)rsFace.GetVertex(k));
                        cFaces.Remove(iFace, iFace);
                    }
                    else
                        iFace++;
                }
            }

            unsigned int uNewFaces = cNewFaces.m_uCount;
            if (uNewFaces < 5)
            {
                uTries++;
                continue;
            }

            // only the vertices that the piece uses
            CVarArray<SMeshVertex> cNewVertices(true);
            cNewVertices.SetGrowBy(uNewFaces * 3);
            CVarArray<bool> cUsed(true);
            cUsed.SetSize(cIndices.m_uCount);
            cUsed.Fill(0);
            CGfxBox cBox;
            for (unsigned int n = 0; n < cIndices.m_uCount; n++)
            {
                if (cUsed[n])
                    continue;
                unsigned int uOld = cIndices[n];
                if (uOld == cNewVertices.m_uCount)
                {
                    cNewVertices.Add(cVertices[uOld]);
                    if (cNewVertices.m_uCount == 1)
                        cBox.Set(&cVertices[uOld].m_vPos, &cVertices.m_pacList[uOld].m_vPos);
                    else
                        cBox.AddPoint(&cVertices[uOld].m_vPos);
                    for (unsigned int k = n; k < cIndices.m_uCount; k++)
                        if (cIndices[k] == uOld && !cUsed[k])
                            cUsed[k] = true;
                }
                else
                {
                    unsigned int uNew = cNewVertices.Add(cVertices[uOld]);
                    for (unsigned int k = n; k < cIndices.m_uCount; k++)
                    {
                        if (cIndices[k] == uOld && !cUsed[k])
                        {
                            cIndices.m_pacList[k] = uNew;
                            cUsed[k] = true;
                        }
                    }
                }
            }

            CDebrisNode* pcNode = pcExplosion->m_cDebris.AddNode();
            if (!pcFirst)
                pcFirst = pcNode;
            SDebrisElement* psDebrisElement = pcNode->m_pcItem;
            psDebrisElement->m_vEffect = cBox.m_vCenter;
            psDebrisElement->pcDxMesh = g_pDx7Api->GetMeshMgr()->Add();
#line 654
            AOA_ASSERT(psDebrisElement->pcDxMesh);
            SetUnk208(psDebrisElement->pcDxMesh, true);
            SetUseMatrix(psDebrisElement->pcDxMesh, true);
            psDebrisElement->m_cMesh.CopyLook(*pcMesh);
            psDebrisElement->pcDxMesh->SetPlaceItem(&psDebrisElement->m_cMesh);
            psDebrisElement->pcDxMesh->Link(&psDebrisElement->m_cMesh, CGfxItemBase::ceLinkGfxItemBase, true);
            psDebrisElement->m_cMesh.SetLinkData(psDebrisElement->pcDxMesh, CGfxItemBase::ceLinkDxMesh);
            psDebrisElement->m_cMesh.m_bVisible = true;
            CopyMatrix(pcMesh->GetWorldMatrix(), &psDebrisElement->m_cMesh.m_cNode.m_cFrame);
            CGfxMat* pcMat = pcFrom->FindMat(pcMesh->m_cUnk204.Str());
            if (pcMat)
                psDebrisElement->pcDxMesh->SetMaterial(pcMat);
            pcMesh->GetWorldMatrix()->Transform(&vDir);
            psDebrisElement->m_vSpeed = pcFrom->m_cNode.m_vVelocity * 0.9f;
            psDebrisElement->m_vDir = vDir;
            unsigned int uSpeed = g_pRandom->RandRange(0, pcExplosion->m_dwDebris >> 1);
            uSpeed += pcExplosion->m_dwDebris;
            SetFSpeed(psDebrisElement, (float)uSpeed);

            CGfxMatStage* pcStage = GetMat(psDebrisElement->m_cMesh).GetStage(0);
            if (pcStage && !pcStage->m_cName.IsEmpty())
            {
                GetMesh(psDebrisElement).RemoveStageState(0, 0);
                GetMesh(psDebrisElement).RemoveStageState(1, 0);
                GetMesh(psDebrisElement).RemoveStageState(2, 0);
                GetMesh(psDebrisElement).SetStageState(0, 1, 4);
                GetMesh(psDebrisElement).SetStageState(0, 2, 2);
                GetMesh(psDebrisElement).SetStageState(0, 3, 0);
                psDebrisElement->pcDxMesh->Setup(false, true, true, 1);
            }
            else
            {
                GetMesh(psDebrisElement).RemoveStageState(1, 0);
                GetMesh(psDebrisElement).RemoveStageState(2, 0);
                GetMesh(psDebrisElement).SetStageState(0, 1, 1);
                psDebrisElement->pcDxMesh->Setup(false, true, true, 0);
            }
            psDebrisElement->pcDxMesh->AddVertices(cNewVertices, true, false);
            if (psDebrisElement->pcDxMesh->m_uVertexUVCount)
                psDebrisElement->pcDxMesh->SetAllColors(SGfxColor(0xff, 0xff, 0xff));
            for (n = 0; n < cIndices.m_uCount; n++)
                cNewFaces[n / 3].SetVertex(n % 3, (WORD)cIndices[n]);
            psDebrisElement->pcDxMesh->AddFaces(cNewFaces, 0, false);

            if (pcExplosion->m_fUnk370 > 2.0f)
            {
                // it gets a back, and sides along the edges that no other
                // triangle shares
                CVarArray<SFaceEdges> cEdges;
                FindSharedEdges(cEdges, cNewVertices, cNewFaces, 0.01f);
                unsigned int uFaces = cNewFaces.m_uCount;
                WORD wBase = (WORD)cNewVertices.m_uCount;
                for (i = 0; i < uFaces; i++)
                {
                    SFaceEdges& rsEdges = cEdges[i];
                    if (rsEdges.IsAllShared())
                        continue;
                    if (!rsEdges.m_abShared[SFaceEdges::ceEdge01])
                    {
                        SMeshFace* pcNewFace = &cNewFaces[cNewFaces.Add(2, NULL)];
#line 747
                        AOA_ASSERT(pcNewFace);
                        SMeshFace* psFace = &cNewFaces.m_pacList[i];
                        PutCorner(pcNewFace, 0, GetCorner(psFace, 0));
                        PutCorner(pcNewFace, 1, GetCorner(psFace, 0) + wBase);
                        PutCorner(pcNewFace, 2, GetCorner(psFace, 1));
                        pcNewFace++;
                        PutCorner(pcNewFace, 0, GetCorner(psFace, 0) + wBase);
                        PutCorner(pcNewFace, 1, GetCorner(psFace, 1) + wBase);
                        PutCorner(pcNewFace, 2, GetCorner(psFace, 1));
                    }
                    if (!rsEdges.m_abShared[SFaceEdges::ceEdge02])
                    {
                        SMeshFace* pcNewFace = &cNewFaces.m_pacList[cNewFaces.Add(2, NULL)];
#line 770
                        AOA_ASSERT(pcNewFace);
                        SMeshFace* psFace = &cNewFaces[i];
                        PutCorner(pcNewFace, 0, GetCorner(psFace, 0));
                        PutCorner(pcNewFace, 1, GetCorner(psFace, 2));
                        PutCorner(pcNewFace, 2, GetCorner(psFace, 0) + wBase);
                        pcNewFace++;
                        PutCorner(pcNewFace, 0, GetCorner(psFace, 0) + wBase);
                        PutCorner(pcNewFace, 1, GetCorner(psFace, 2));
                        PutCorner(pcNewFace, 2, GetCorner(psFace, 2) + wBase);
                    }
                    if (!rsEdges.m_abShared[SFaceEdges::ceEdge12])
                    {
                        SMeshFace* pcNewFace = &cNewFaces[cNewFaces.Add(2, NULL)];
#line 793
                        AOA_ASSERT(pcNewFace);
                        SMeshFace* psFace = &cNewFaces[i];
                        PutCorner(pcNewFace, 0, GetCorner(psFace, 1));
                        PutCorner(pcNewFace, 1, GetCorner(psFace, 1) + wBase);
                        PutCorner(pcNewFace, 2, GetCorner(psFace, 2));
                        pcNewFace++;
                        PutCorner(pcNewFace, 0, GetCorner(psFace, 1) + wBase);
                        PutCorner(pcNewFace, 1, GetCorner(psFace, 2) + wBase);
                        PutCorner(pcNewFace, 2, GetCorner(psFace, 2));
                    }
                }
            }
            unsigned int uBase = cNewVertices.m_uCount;
            for (n = 0; n < uNewFaces; n++)
            {
                cNewFaces[n].Shift(0, (short)uBase);
                cNewFaces[n].Flip();
            }
            float fThick = -pcExplosion->m_fUnk370;
            for (n = 0; n < uBase; n++)
            {
                AddScaled(cNewVertices[n].m_vPos, vDir, fThick);
            }
            psDebrisElement->pcDxMesh->AddVertices(cNewVertices, true, false);
            psDebrisElement->pcDxMesh->SetColor(uBase, uBase, 0xff00ff00);
            psDebrisElement->pcDxMesh->AddFaces(cNewFaces, 0, false);
            uPieces++;
        }
        if (uPieces)
        {
            pcMesh->m_cFaces = cFaces;
            CDxMesh* pcDxMesh = (CDxMesh*)pcMesh->FindLink(CGfxItemBase::ceLinkDxMesh);
            if (pcDxMesh)
            {
                if (cFaces.m_uCount)
                    pcDxMesh->AddFaces(cFaces, 0, true);
                else
                    pcDxMesh->Show(false);
            }
        }
    }
    return pcFirst;
}

// FUNCTION: 0x509c10 ??0SMeshFace@@QAE@XZ
// FUNCTION: 0x509fe0 ??0?$CLinkIDNode@USDebrisElement@@I@@QAE@PAV?$CLinkIDList@USDebrisElement@@I@@@Z
// FUNCTION: 0x50a120 ??_G?$CLinkIDNode@USDebrisElement@@I@@UAEPAXI@Z

// FUNCTION: 0x509c30 ?AddNode@?$CLinkIDList@VCExplosion@@I@@QAEPAV?$CLinkIDNode@VCExplosion@@I@@XZ
// FUNCTION: 0x509db0 ??_G?$CLinkIDNode@VCExplosion@@I@@UAEPAXI@Z
// FUNCTION: 0x509ee0 ??1CExplosion@@QAE@XZ

// Compiled from headers in this file:
// FUNCTION: 0x46a2d0 ?Ran1@CRandomGen@@QAEMXZ
