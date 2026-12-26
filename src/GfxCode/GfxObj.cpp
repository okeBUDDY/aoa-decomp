// 3D objects (original: D:\dv\aoa\Src\GfxCode\GfxObj.cpp).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/DataStream.hpp"
#include "GfxObj.hpp"

// Mark and version of the stored form (placeholder names).
#define GFXOBJ_DATAID       0x500010d
#define GFXOBJ_VERSION      0x10001

// An object with a larger box is hit where its triangles are (placeholder name).
#define GFXOBJ_BIG          500.0f

extern DWORD g_dwFps;               // 0x5e451c

// FUNCTION: 0x503b00 ??0CGfxObj@@QAE@XZ
CGfxObj::CGfxObj() : m_cCorners(true)
{
    SetType(ceTypeObj);
    m_bCorners = false;
    m_fTimeToMeet = 0;
    m_fSpeed = 0;
    m_fClosing = 0;
    m_cCorners.SetSimpleCopy(true);
    m_cCorners.SetSize(ceCorners);
    m_sScreen.Set(0, 0, 0, 0);
    m_bMeshLimits = true;
}

// FUNCTION: 0x503c50 ??_GCGfxObj@@UAEPAXI@Z
// FUNCTION: 0x503c70 ??1CGfxObj@@UAE@XZ
CGfxObj::~CGfxObj()
{
    Clear();
}

// FUNCTION: 0x504090 ?UnlinkAll@CLifeLinker@@QAEXXZ

// FUNCTION: 0x5041f0 ?SetTime@CGfxObj@@UAE_NK@Z
bool CGfxObj::SetTime(DWORD dwTime)
{
    m_bCorners = false;
    m_bProjected = false;
    bool bMoved = CGfxItemBase::SetTime(dwTime);
    if (bMoved)
    {
        for (CGfxMeshNode* pcMesh = m_cMeshes.m_pcFirstNode; pcMesh; pcMesh = pcMesh->m_pcNext)
            pcMesh->m_pcItem->SetTime(dwTime);
        for (CGfxDummyNode* pcDummy = m_cDummies.m_pcFirstNode; pcDummy; pcDummy = pcDummy->m_pcNext)
            pcDummy->m_pcItem->SetTime(dwTime);
    }
    return bMoved;
}

static inline void ClearName(CStr& rcName) { rcName.Set(NULL); }

// empties the lists of parts
static inline void ClearLists(CGfxObj* pcObj)
{
    pcObj->m_cMeshes.RemoveAll();
    pcObj->m_cDummies.RemoveAll();
    pcObj->m_cBoxes.RemoveAll();
    pcObj->m_cLights.RemoveAll();
    pcObj->m_cMats.RemoveAll();
}

// FUNCTION: 0x504260 ?Clear@CGfxObj@@QAEXXZ
void CGfxObj::Clear()
{
    UnlinkAll();
    ClearLists(this);
    ClearName(m_cName);
}

// FUNCTION: 0x504410 ?AddMesh@CGfxObj@@QAEPAVCGfxMesh@@ABV2@@Z
CGfxMesh* CGfxObj::AddMesh(const CGfxMesh& cMesh)
{
    CGfxMesh* pcMesh = m_cMeshes.AddNode()->m_pcItem;
    pcMesh->CopyMesh(cMesh);
    pcMesh->SetParent(this);
    return pcMesh;
}

static inline void Sum(CVector& rvSum, const CVector& rvA, const CVector& rvB)
{
    rvSum.x = rvA.x + rvB.x;
    rvSum.y = rvA.y + rvB.y;
    rvSum.z = rvA.z + rvB.z;
}

// FUNCTION: 0x504440 ?UpdateBox@CGfxObj@@QAEXXZ
void CGfxObj::UpdateBox()
{
    CGfxBox cBox;
    for (CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxMesh* pcMesh = pcNode->m_pcItem;
        const CGfxBox& rcBox = pcMesh->m_cBox;
        CVector vMin;
        Sum(vMin, pcMesh->m_cNode.GetPos(), rcBox.m_vMin);
        cBox.AddPoint(&vMin);
        CVector vMax;
        Sum(vMax, pcMesh->m_cNode.GetPos(), rcBox.m_vMax);
        cBox.AddPoint(&vMax);
    }
    SetBox(cBox);
    cBox.GetCorners(m_cCorners);
    SetMargin(35.0f);
}

// FUNCTION: 0x504570 ?SetMargin@CGfxObj@@QAEXM@Z
void CGfxObj::SetMargin(float fMargin)
{
    m_fMargin = fMargin;
    m_cOuterBox = m_cBox;
    m_cOuterBox.Inflate(fMargin, fMargin, fMargin);
}

// FUNCTION: 0x5045d0 ?UpdateView@CGfxObj@@QAEXPAVCGfxKtx@@PAUSView@CDx7Api@@_N@Z
void CGfxObj::UpdateView(CGfxKtx* pcViewer, CDx7Api::SView* pView, bool bCorners)
{
    CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode;
    float fMin = 10000.0f;
    float fMax = 0;
    if (m_bMeshLimits)
    {
        for (; pcNode; pcNode = pcNode->m_pcNext)
        {
            float fMeshMin = pcNode->m_pcItem->m_fMinSize;
            float fMeshMax = pcNode->m_pcItem->m_fMaxSize;
            if (fMeshMin < fMin)
                fMin = fMeshMin;
            if (fMeshMax > fMax)
                fMax = fMeshMax;
        }
    }
    if (fMax < fMin)
    {
        fMin = 5.0f;
        fMax = 4096.0f;
    }
    SetSizeLimits(fMin, fMax);
    CGfxItemBase::UpdateView(pcViewer, pView);
    if (IsDrawn())
    {
        float fSize = m_fSize;
        for (pcNode = m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGfxMesh* pcMesh = pcNode->m_pcItem;
            if (HasMeshLimits())
                pcMesh->CheckSize(fSize);
        }
    }
    CVector vVelocity = m_cNode.m_vVelocity;
    m_fSpeed = vVelocity.GetLength();
    CVector vViewer = pcViewer->m_vVelocity;
    m_fClosing = vViewer.Dot(m_vToItem) - vVelocity.Dot(m_vToItem);
    if (m_fClosing != 0.0f)
    {
        if ((double)m_fDist > m_fRadius)
            m_fTimeToMeet = m_fEdgeDist / m_fClosing;
        else
            m_fTimeToMeet = m_fDist / m_fClosing;
    }
    else
        m_fTimeToMeet = 1e9f;
    if (bCorners)
        UpdateCorners();
}

// turns a vector into the world, without the position
static inline void TurnVector(CMatrix* pcMatrix, CVector& rvVec)
{
    float fZ = (pcMatrix->m_vRight.z * rvVec.x + (pcMatrix->m_vDir.z * rvVec.z)) + (pcMatrix->m_vUp.z * rvVec.y);
    float fY = (pcMatrix->m_vRight.y * rvVec.x + pcMatrix->m_vDir.y * rvVec.z) + pcMatrix->m_vUp.y * rvVec.y;
    float fX = (pcMatrix->m_vDir.x * rvVec.z + pcMatrix->m_vUp.x * rvVec.y) + (pcMatrix->m_vRight.x * rvVec.x);
    rvVec.x = fX;
    rvVec.y = fY;
    rvVec.z = fZ;
}

static inline void MoveVector(CVector* pvVec, const CVector& rvWay)
{
    *pvVec += rvWay;
}

// FUNCTION: 0x5047e0 ?UpdateCorners@CGfxObj@@QAEXXZ
void CGfxObj::UpdateCorners()
{
    if (m_bCorners)
        return;
    CMatrix& rcMatrix = *m_cNode.GetMatrix();
    CMatrix* pcMatrix = &rcMatrix;
    CVector vLowest(0, 0, 0);
    for (int i = 0; i < ceCorners; i++)
    {
        m_avCorners[i] = m_cCorners[i];
        TurnVector(pcMatrix, m_avCorners[i]);
        if (vLowest.x >= m_avCorners[i].x)
        {
            vLowest.x = m_avCorners[i].x;
            m_aiLowest[0] = i;
        }
        if (vLowest.y >= m_avCorners[i].y)
        {
            vLowest.y = m_avCorners[i].y;
            m_aiLowest[1] = i;
        }
        if (vLowest.z >= m_avCorners[i].z)
        {
            vLowest.z = m_avCorners[i].z;
            m_aiLowest[2] = i;
        }
        MoveVector(&m_avCorners[i], *(CVector*)&pcMatrix->m_vPos);
    }
    m_bCorners = true;
}

// FUNCTION: 0x504920 ?Project@CGfxObj@@QAEXPAVCGfxKtx@@HPBUtagPOINT@@@Z
void CGfxObj::Project(CGfxKtx* pcViewer, int iScale, const POINT* psMiddle)
{
    if (!m_bProjected && iScale >= 1 && pcViewer)
    {
        if (!m_bCorners)
            UpdateCorners();
        CMatrix* pcView = pcViewer->GetMatrix();
        CVector vPos = m_cNode.GetPos() - pcViewer->GetPos();
        CVector vView = vPos;
        pcView->TransformBack(&vView, false);
        m_fViewX = vView.x;
        float fPosY = vView.y;
        float fPosZ = vView.z;
        m_fViewY = -fPosY;
        if (fPosZ <= 0.0f)
        {
            m_sScreen.Set(0, 0, 0, 0);
            m_sScreenPos.x = -1;
            m_sScreenPos.y = -1;
        }
        else
        {
            CSimpleVarArray<CVector> cPoints;
            m_cBox.GetCrossCorners(cPoints);
            m_cNode.GetMatrix()->TransformAll(cPoints.GetList(), ceCorners);
            pcView->TransformBackAll(cPoints.GetList(), ceCorners);
            for (unsigned int i = 0; i < ceCorners; i++)
            {
                CVector& rvPoint = cPoints[i];
                rvPoint.z += fPosZ;
                float fScale = iScale / rvPoint.z;
                rvPoint.x = (rvPoint.x + vView.x) * fScale;
                rvPoint.y = -((rvPoint.y + fPosY) * fScale);
            }
            float fScale = iScale / fPosZ;
            m_sScreenPos.x = (int)((m_fViewX * fScale) + 0.5f) + psMiddle->x;
            m_sScreenPos.y = (int)((m_fViewY * fScale) + 0.5f) + psMiddle->y;
            float fMinX, fMaxX, fMinY, fMaxY;
            fMinX = fMaxX = cPoints[0].x;
            fMinY = fMaxY = cPoints[0].y;
            for (i = 0; i < ceCorners; i++)
            {
                if (fMinX > cPoints[i].x)
                    fMinX = cPoints[i].x;
                if (fMaxX < cPoints[i].x)
                    fMaxX = cPoints[i].x;
                if (fMinY > cPoints[i].y)
                    fMinY = cPoints[i].y;
                if (fMaxY < cPoints[i].y)
                    fMaxY = cPoints[i].y;
            }
            m_sScreen.left = (int)(fMinX - 0.5f) + psMiddle->x;
            m_sScreen.right = (int)(fMaxX + 0.5f) + psMiddle->x;
            m_sScreen.top = (int)(fMinY - 0.5f) + psMiddle->y;
            m_sScreen.bottom = (int)(fMaxY + 0.5f) + psMiddle->y;
            m_iOffsetX = (m_sScreen.GetWidth() >> 1) - m_sScreenPos.x + m_sScreen.left;
            m_iOffsetY = (m_sScreen.GetHeight() >> 1) - m_sScreenPos.y + m_sScreen.top;
            m_bProjected = true;
        }
    }
}

static inline void SwapHits(CVarArray<SGfxHit>& rcHits, int iA, int iB)
{
    SGfxHit sHit = rcHits[iA];
    rcHits[iA] = rcHits[iB];
    rcHits[iB] = sHit;
}

// from the frame's axes to the ones that it is given in
// FUNCTION: 0x504d30 ?HitTest@CGfxObj@@UAE_NABVCVector@@0MPAVCGfxHitTest@@@Z
bool CGfxObj::HitTest(const CVector& rvStart, const CVector& rvDir, float fMaxDist, CGfxHitTest* psSel)
{
#line 565
    AOA_ASSERT(psSel);
    psSel->m_cHits.RemoveAll();
    if (fMaxDist < 0.001f)
        return false;
    if (psSel->m_bList)
    {
        CVector vStart = rvStart;
        CVector vDir = rvDir;
        ToLocalPos(&vStart.x, &vStart.y, &vStart.z);
        CMatrix* pcMatrix = GetWorldMatrix();
        pcMatrix->TransformBack(&vDir, false);
        return CGfxItemBase::HitTest(vStart, vDir, fMaxDist, psSel);
    }

    bool bHit = false;
    SGfxHit sHit;
    if (psSel->GetUnk0c0())
    {
        for (CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGfxMesh* pcMesh = pcNode->m_pcItem;
            if (!psSel->IsSkipped((DWORD)pcMesh) && pcMesh->m_bSizeOk && pcMesh->m_bEnabled
                && pcMesh->HitTest(rvStart, rvDir, fMaxDist, psSel))
            {
                bHit = true;
                if (psSel->m_bUnk10)
                    break;
            }
        }
    }
    if (psSel->GetUnk0c1() && !(bHit & psSel->m_bUnk10))
    {
        for (CGfxDummyNode* pcNode = m_cDummies.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGfxDummy* pcDummy = pcNode->m_pcItem;
            if (!psSel->IsSkipped((DWORD)pcDummy) && pcDummy->HitTest(rvStart, rvDir, fMaxDist, psSel))
            {
                bHit = true;
                if (psSel->m_bUnk10)
                    break;
            }
        }
    }
    if (bHit)
    {
        CFrame* pcFrame = m_cNode.GetMatrix();
        CVarArray<SGfxHit>& rcHits = psSel->m_cHits;
        // the nearest first
        int i = 0;
        int iHits = psSel->m_cHits.m_uCount;
        for (; i < iHits; )
        {
            int iTo = i;
            for (int j = i + 1; j < iHits; j++)
            {
                if (rcHits[iTo].m_fDist > rcHits[iTo + 1].m_fDist)
                    iTo++;
                else
                    break;
            }
            if (iTo != i)
            {
                sHit = rcHits[iTo];
                rcHits[iTo] = rcHits[i];
                rcHits[i] = sHit;
                continue;
            }
            for (j = 0; j < iHits; j++)
            {
                if (rcHits[j].m_fDist > rcHits[i].m_fDist)
                {
                    sHit = rcHits[j];
                    rcHits[j] = rcHits[i];
                    rcHits[i] = sHit;
                    break;
                }
            }
            i++;
        }
        for (i = 0; i < iHits; i++)
        {
            SGfxHit& rsHit = psSel->m_cHits[i];
            if (rsHit.m_bUnk04)
            {
                (CVector&)rsHit.m_vNormal = (CVector&)rsHit.m_vLocalNormal;
                pcFrame->Rotate((CVector*)&rsHit.m_vNormal);
                *(CVector*)&rsHit.m_vPos += rsHit.m_pcItem->GetPos();
            }
        }
    }
    return bHit;
}

// FUNCTION: 0x505130 ?Touches@CGfxObj@@QAE_NPAV1@PAUSGfxTouch@@@Z
bool CGfxObj::Touches(CGfxObj* pcOther, SGfxTouch* psTouch)
{
    psTouch->m_bHasNormal = false;
    if (pcOther->GetPos().GetDistance(GetPos()) - (pcOther->m_fRadius + m_fRadius) > 0.0f)
        return false;
    UpdateCorners();
    pcOther->UpdateCorners();
    if (pcOther->m_cBox.m_fRadius <= GFXOBJ_BIG && m_cBox.m_fRadius <= GFXOBJ_BIG)
    {
        // whether the ranges overlap on each axis
        bool abHit[3] = { false, false, false };
        CVector* apvLow[3];
        CVector* apvHigh[3];
        for (int i = 0; i < 3; i++)
        {
            int iLow = m_aiLowest[i];
            int iHigh = iLow & 1 ? iLow - 1 : iLow + 1;
            int iOtherLow = pcOther->m_aiLowest[i];
            int iOtherHigh = iOtherLow & 1 ? iOtherLow - 1 : iOtherLow + 1;
            apvLow[i] = &m_avCorners[iLow];
            apvHigh[i] = &m_avCorners[iHigh];
            CVector* pvLow = &pcOther->m_avCorners[iOtherLow];
            CVector* pvHigh = &pcOther->m_avCorners[iOtherHigh];
            if (i == 0)
            {
                if (pvHigh->x > apvLow[i]->x && pvHigh->x < apvHigh[i]->x)
                    abHit[0] = true;
                else if (apvHigh[i]->x > pvLow->x && apvHigh[i]->x < pvHigh->x)
                    abHit[0] = true;
            }
            else if (i == 1)
            {
                if (pvHigh->y > apvLow[i]->y && pvHigh->y < apvHigh[i]->y)
                    abHit[1] = true;
                else if (apvHigh[i]->y > pvLow->y && apvHigh[i]->y < pvHigh->y)
                    abHit[1] = true;
            }
            else if (i == 2)
            {
                if (pvHigh->z > apvLow[i]->z && pvHigh->z < apvHigh[i]->z
                    || apvHigh[i]->z > pvLow->z && apvHigh[i]->z < pvHigh->z)
                    abHit[2] = true;
            }
            if (abHit[i] != true)
                return false;
        }
        return true;
    }
    if (pcOther->m_cBox.m_fRadius > GFXOBJ_BIG)
        return TouchesMeshes(pcOther, psTouch);
    if (m_cBox.m_fRadius > GFXOBJ_BIG)
        return pcOther->TouchesMeshes(this, psTouch);
    return true;
}

// the two flags a mesh needs before a hit counts
static inline bool IsSizeOk(const CGfxMesh* pcMesh) { return pcMesh->m_bSizeOk; }
static inline bool IsEnabled(const CGfxMesh* pcMesh) { return pcMesh->m_bEnabled; }

static inline CLinkIDList<CGfxMesh, unsigned int>* GetMeshes(CGfxObj* pcObj) { return &pcObj->m_cMeshes; }

static inline void TurnNormal(const CMatrix* pcMatrix, CVector* pvVec)
{
    float fZ = ((pcMatrix->m_vDir.z * pvVec->z) + pcMatrix->m_vRight.z * pvVec->x) + pcMatrix->m_vUp.z * pvVec->y;
    float fY = (pcMatrix->m_vDir.y * pvVec->z + pcMatrix->m_vUp.y * pvVec->y) + pcMatrix->m_vRight.y * pvVec->x;
    float fX = (pcMatrix->m_vDir.x * pvVec->z + pcMatrix->m_vUp.x * pvVec->y) + pcMatrix->m_vRight.x * pvVec->x;
    pvVec->x = fX;
    pvVec->y = fY;
    pvVec->z = fZ;
}

// the way of one frame at that speed
static inline float GetFrameWay(float fSpeed) { return fSpeed / (g_dwFps + 1); }

// FUNCTION: 0x505390 ?TouchesMeshes@CGfxObj@@QAE_NPAV1@PAUSGfxTouch@@@Z
// Near miss (8 bytes): only the stack places of fLowX, fLowY and one temporary.
bool CGfxObj::TouchesMeshes(CGfxObj* pcOther, SGfxTouch* psTouch)
{
    CFrame* pcFrame = pcOther->m_cNode.GetMatrix();
    CVector vRel = GetPos() - pcOther->GetPos();
    pcFrame->TransformBack(&vRel, false);
    vRel.x = -vRel.x;
    vRel.y = -vRel.y;

    // the box in the other object's axes, two of them turned round
    int aiLowest[3];
    CVector avCorners[ceCorners];
    CVector vWay;
    float fLowY = 0;
    float fLowZ = 0;
    float fLowX = 0;
    for (int i = 0; i < ceCorners; i++)
    {
        CVector& rvCorner = avCorners[i];
        rvCorner = m_avCorners[i];
        rvCorner.SetDiff(rvCorner, GetPos());
        pcFrame->TransformBack(&rvCorner, false);
        if (fLowX > rvCorner.x)
        {
            aiLowest[0] = i;
            fLowX = rvCorner.x;
        }
        if (fLowY > rvCorner.y)
        {
            aiLowest[1] = i;
            fLowY = rvCorner.y;
        }
        if (fLowZ > rvCorner.z)
        {
            fLowZ = rvCorner.z;
            aiLowest[2] = i;
        }
        rvCorner += vRel;
        rvCorner.x = -rvCorner.x;
        rvCorner.y = -rvCorner.y;
    }

    // three edges, and the way of the middle until the next frame
    CVector* apvTo[4];
    CVector* apvFrom[4];
    for (i = 0; i < 3; i++)
    {
        int iHigh = aiLowest[i] & 1 ? aiLowest[i] - 1 : aiLowest[i] + 1;
        apvFrom[i] = &avCorners[aiLowest[i]];
        apvTo[i] = &avCorners[iHigh];
    }
    CVector avMiddle[2];
    int iLines = 3;
    avMiddle[0] = *apvTo[0] - *apvFrom[0];
    avMiddle[0] *= 0.5f;
    avMiddle[0] += *apvFrom[0];
    apvFrom[3] = avMiddle;
    vWay = GetVelocity();
    float fWay = vWay.GetLen();
    float fSpeed = fWay;
    if (fWay == 0.0f)
        fSpeed = 1.0f;
    fWay = GetFrameWay(fWay);
    avMiddle[1] = avMiddle[0];
    apvTo[3] = &avMiddle[1];
    pcFrame->TransformBack(&vWay, false);
    vWay /= fSpeed;
    vWay *= fWay;
    apvTo[3]->x += vWay.x;
    apvTo[3]->y += vWay.y;
    apvTo[3]->z += vWay.z;
    if (fWay > GetRadius())
        iLines = 4;

    bool bRet = false;
    for (CGfxMeshNode* pcNode = GetMeshes(pcOther)->GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    {
        CGfxMesh* pcMesh = pcNode->GetItem();
        if (IsSizeOk(pcMesh) && IsEnabled(pcMesh) && pcMesh->Touches(apvFrom, apvTo, iLines, psTouch) == true)
        {
            bRet = true;
            if (psTouch->m_bNormal)
            {
                CVector& rvNormal = psTouch->m_vNormal;
                rvNormal = psTouch->m_vLocalNormal;
                TurnNormal((CMatrix*)pcFrame, &rvNormal);
            }
            break;
        }
    }
    return bRet;
}

// the direction a matrix looks in
static inline CVector GetDirection(CMatrix* pcMatrix)
{
    return CVector(pcMatrix->m_vDir.x, pcMatrix->m_vDir.y, pcMatrix->m_vDir.z);
}
// the dot product, z first
static inline float DotFromZ(const CVector& rvA, const CVector& rvB)
{
    float fY = rvB.y;
    float fZ = rvB.z;
    float fDot = rvA.z * fZ;
    fDot += rvA.y * fY;
    fDot += rvA.x * rvB.x;
    return fDot;
}

// FUNCTION: 0x505850 ?IsAhead@CGfxObj@@QAE_NPAVCGfxItemBase@@MM@Z
bool CGfxObj::IsAhead(CGfxItemBase* pcItem, float fRange, float fRadius)
{
    CVector vTo;
    vTo = pcItem->m_cNode.GetOffset(&m_cNode);
    double dLength = sqrt(vTo.GetLengthSq());
    float fLen = (float)dLength;
    float fDist = (float)dLength;
    if (pcItem->m_fRadius < fRadius)
    {
        float fItemRadius = pcItem->m_fRadius;
        fDist -= fItemRadius;
    }
    if (fDist <= fRange)
    {
        if (fDist < fRadius)
            return true;
        CVector vDir = GetDirection(m_cNode.GetMatrix());
        vDir.Normalize();
        double dLen = fLen;
        vTo.x = (float)(vTo.x / dLen);
        vTo.y = (float)(vTo.y / dLen);
        vTo.z = (float)(vTo.z / dLen);
        float fAlong = DotFromZ(vDir, vTo);
        if (fAlong >= 0.0f)
        {
            fAlong *= fDist;
            if (fAlong <= fRange && fDist * fDist - fAlong * fAlong < fRadius * fRadius)
                return true;
        }
    }
    return false;
}

// FUNCTION: 0x505a00 ?FindItem@CGfxObj@@QAEPAVCGfxItemBase@@W4EType@2@PBD@Z
CGfxItemBase* CGfxObj::FindItem(EType eType, const char* szName)
{
    switch (eType)
    {
    case ceTypeMesh:
    {
        for (CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetItem()->m_cName.Compare(szName, false))
                return pcNode->m_pcItem;
        break;
    }
    case ceTypeDummy:
    {
        for (CGfxDummyNode* pcNode = m_cDummies.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetItem()->m_cName.Compare(szName, false))
                return pcNode->m_pcItem;
        break;
    }
    case ceTypeLight:
    {
        for (CGfxLightNode* pcNode = m_cLights.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetItem()->m_cName.Compare(szName, false))
                return pcNode->m_pcItem;
        break;
    }
    case ceTypeBox:
    {
        for (CGfxBoxNode* pcNode = m_cBoxes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetItem()->m_cName.Compare(szName, false))
                return pcNode->m_pcItem;
        break;
    }
    }
    return NULL;
}

// FUNCTION: 0x505b00 ?FindItem@CGfxObj@@QAEPAVCGfxItemBase@@H@Z
CGfxItemBase* CGfxObj::FindItem(int iItemId)
{
    for (CGfxMeshNode* pcMesh = m_cMeshes.m_pcFirstNode; pcMesh; pcMesh = pcMesh->m_pcNext)
        if (pcMesh->m_pcItem->m_iItemId == iItemId)
            return pcMesh->m_pcItem;
    for (CGfxDummyNode* pcDummy = m_cDummies.m_pcFirstNode; pcDummy; pcDummy = pcDummy->m_pcNext)
        if (pcDummy->m_pcItem->m_iItemId == iItemId)
            return pcDummy->m_pcItem;
    return NULL;
}

// Helpers of CGfxObj::Copy (placeholder names).
template <class N, class T>
static inline void CopyItem(N* pcNode, const T& rcFrom)
{
    pcNode->m_pcItem->Copy(rcFrom);
}

template <class N, class T>
static inline void AssignItem(N* pcNode, const T& rcFrom)
{
    *pcNode->m_pcItem = rcFrom;
}

template <class T>
static inline void SetOwner(T* pcItem, CGfxObj* pcObj)
{
    pcItem->SetParent(pcObj);
}

template <class L>
static inline void ClearList(L& rcList)
{
    rcList.RemoveAll();
}

// FUNCTION: 0x505b50 ?Copy@CGfxObj@@QAEXABV1@@Z
void CGfxObj::Copy(const CGfxObj& rcOther)
{
    CGfxItemBase::Copy(rcOther);
    m_bMeshLimits = rcOther.m_bMeshLimits;
    m_cMats.RemoveAll();
    for (CGfxMatNode* pcMat = rcOther.m_cMats.m_pcFirstNode; pcMat; pcMat = pcMat->GetNext())
        CopyItem(m_cMats.AddNode(), *pcMat->GetItem());
    m_cBoxes.RemoveAll();
    for (CGfxBoxNode* pcBox = rcOther.m_cBoxes.m_pcFirstNode; pcBox; pcBox = pcBox->GetNext())
        AssignItem(m_cBoxes.AddNode(), *pcBox->GetItem());
    m_cLights.RemoveAll();
    for (CGfxLightNode* pcLight = rcOther.m_cLights.m_pcFirstNode; pcLight; pcLight = pcLight->GetNext())
        AssignItem(m_cLights.AddNode(), *pcLight->GetItem());
    m_cMeshes.RemoveAll();
    for (CGfxMeshNode* pcMesh = rcOther.m_cMeshes.m_pcFirstNode; pcMesh; pcMesh = pcMesh->GetNext())
    {
        const CGfxMesh* pcOld = pcMesh->GetItem();
        CGfxMesh* pcNew = m_cMeshes.AddNode()->GetItem();
        pcNew->CopyMesh(*pcOld);
        SetOwner(pcNew, this);
    }
    ClearList(m_cDummies);
    for (CGfxDummyNode* pcDummy = rcOther.m_cDummies.m_pcFirstNode; pcDummy; pcDummy = pcDummy->GetNext())
    {
        const CGfxDummy* pcOld = pcDummy->GetItem();
        CGfxDummy* pcNew = m_cDummies.AddNode()->GetItem();
        pcNew->Copy(*pcOld);
        SetOwner(pcNew, this);
    }
    UpdateParents();
    UpdateBox();
}

// FUNCTION: 0x505f30 ?Write@CGfxObj@@UAEXAAVCDataStream@@@Z
void CGfxObj::Write(CDataStream& rcStream)
{
    CGfxItemBase::Write(rcStream);
    rcStream.Write((uint32)GFXOBJ_DATAID);
    rcStream.Write((uint32)GFXOBJ_VERSION);
    rcStream.Write(m_cMats.GetCount());
    for (CGfxMatNode* pcMat = m_cMats.m_pcFirstNode; pcMat; pcMat = pcMat->m_pcNext)
        if (pcMat->m_pcItem)
            pcMat->m_pcItem->Write(rcStream);
    rcStream.Write(m_cMeshes.GetCount());
    for (CGfxMeshNode* pcMesh = m_cMeshes.m_pcFirstNode; pcMesh; pcMesh = pcMesh->m_pcNext)
        if (pcMesh->m_pcItem)
            pcMesh->m_pcItem->Write(rcStream);
    rcStream.Write(m_cLights.GetCount());
    for (CGfxLightNode* pcLight = m_cLights.m_pcFirstNode; pcLight; pcLight = pcLight->m_pcNext)
        if (pcLight->m_pcItem)
            pcLight->m_pcItem->Write(rcStream);
    rcStream.Write(m_cBoxes.GetCount());
    for (CGfxBoxNode* pcBox = m_cBoxes.m_pcFirstNode; pcBox; pcBox = pcBox->m_pcNext)
        if (pcBox->m_pcItem)
            pcBox->m_pcItem->Write(rcStream);
    rcStream.Write(m_cDummies.GetCount());
    for (CGfxDummyNode* pcDummy = m_cDummies.m_pcFirstNode; pcDummy; pcDummy = pcDummy->m_pcNext)
        if (pcDummy->m_pcItem)
            pcDummy->m_pcItem->Write(rcStream);
}

// FUNCTION: 0x506320 ?Read@CGfxObj@@UAEXAAVCDataStream@@@Z
void CGfxObj::Read(CDataStream& rcStream)
{
    CGfxItemBase::Read(rcStream);
    uint32 uID;
    rcStream.Read(uID);
    if (uID != GFXOBJ_DATAID)
    {
        rcStream.Rewind(sizeof(uID));
        ReadOld(rcStream, 0);
        return;
    }
    uint32 uVersion;
    rcStream.Read(uVersion);
    if (uVersion != GFXOBJ_VERSION)
        ReadOld(rcStream, uVersion);
    else
        ReadOld(rcStream, 0);
}

template <class T>
static inline void ReadItem(T* pcItem, CDataStream& rcStream)
{
    pcItem->Read(rcStream);
}

// FUNCTION: 0x506470 ?ReadOld@CGfxObj@@QAE_NAAVCDataStream@@I@Z
bool CGfxObj::ReadOld(CDataStream& rcStream, uint32 uVersion)
{
    if (uVersion == 0)
    {
        uint32 uCount;
        uint32 i;
        m_cMats.RemoveAll();
        rcStream.Read(uCount);
        for (i = 0; i < uCount; i++)
        {
            CGfxMatNode* pcNode = m_cMats.AddNode();
            ReadItem(pcNode->GetItem(), rcStream);
        }
        m_cMeshes.RemoveAll();
        rcStream.Read(uCount);
        for (i = 0; i < uCount; i++)
        {
            CGfxMeshNode* pcNode = m_cMeshes.AddNode();
            ReadItem(pcNode->GetItem(), rcStream);
            CGfxMesh* pcMesh = pcNode->GetItem();
            CGfxMat* pcMat = FindMat(pcMesh->m_cUnk204.Str());
            if (pcMat && pcMat->m_cStages.GetCount() > pcMesh->m_pcActiveRenderConfig->m_cMat.m_cStages.GetCount())
            {
                CGfxMat& rcMat = pcMesh->m_pcActiveRenderConfig->m_cMat;
                rcMat.Copy(*pcMat);
            }
        }
        UpdateBox();
        m_cLights.RemoveAll();
        rcStream.Read(uCount);
        for (i = 0; i < uCount; i++)
        {
            CGfxLightNode* pcNode = m_cLights.AddNode();
            ReadItem(pcNode->GetItem(), rcStream);
        }
        m_cBoxes.RemoveAll();
        rcStream.Read(uCount);
        for (i = 0; i < uCount; i++)
        {
            CGfxBoxNode* pcNode = m_cBoxes.AddNode();
            ReadItem(pcNode->GetItem(), rcStream);
        }
        m_cDummies.RemoveAll();
        rcStream.Read(uCount);
        for (i = 0; i < uCount; i++)
        {
            CGfxDummyNode* pcNode = m_cDummies.AddNode();
            ReadItem(pcNode->GetItem(), rcStream);
        }
        CMatrix cIdentity(true);
        cIdentity.SetIdentity();
        m_cNode.SetMatrix(&cIdentity, true);
        UpdateParents();
    }
    return true;
}

// FUNCTION: 0x506980 ?FindNode@CGfxObj@@QAEPAVCGfxItemBase@@W4EType@CGfxKtx@@I@Z
CGfxItemBase* CGfxObj::FindNode(CGfxKtx::EType eType, uint32 uId)
{
    if (uId == 0xffff)
        return NULL;
    if (eType == CGfxKtx::ceNodeDummy)
    {
        for (CGfxDummyNode* pcNode = m_cDummies.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGfxDummy* pcItem = pcNode->m_pcItem;
            if (pcItem->m_cNode.m_uId == uId)
                return pcItem;
        }
    }
    else if (eType == CGfxKtx::ceNodeMesh)
    {
        for (CGfxMeshNode* pcNode = m_cMeshes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGfxMesh* pcItem = pcNode->m_pcItem;
            if (pcItem->m_cNode.m_uId == uId)
                return pcItem;
        }
    }
    else if (eType == CGfxKtx::ceNodeLight)
    {
        for (CGfxLightNode* pcNode = m_cLights.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGfxLight* pcItem = pcNode->m_pcItem;
            if (pcItem->m_cNode.m_uId == uId)
                return pcItem;
        }
    }
    else if (eType == CGfxKtx::ceNodeBox)
    {
        for (CGfxBoxNode* pcNode = m_cBoxes.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGfxBoxItem* pcItem = pcNode->m_pcItem;
            if (pcItem->m_cNode.m_uId == uId)
                return pcItem;
        }
    }
    return NULL;
}

// FUNCTION: 0x506a20 ?UpdateParents@CGfxObj@@QAEXXZ
void CGfxObj::UpdateParents()
{
    for (CGfxDummyNode* pcDummy = m_cDummies.m_pcFirstNode; pcDummy; pcDummy = pcDummy->m_pcNext)
        SetParentOf(pcDummy->m_pcItem);
    for (CGfxMeshNode* pcMesh = m_cMeshes.m_pcFirstNode; pcMesh; pcMesh = pcMesh->m_pcNext)
        SetParentOf(pcMesh->m_pcItem);
    for (CGfxLightNode* pcLight = m_cLights.m_pcFirstNode; pcLight; pcLight = pcLight->m_pcNext)
        SetParentOf(pcLight->m_pcItem);
    for (CGfxBoxNode* pcBox = m_cBoxes.m_pcFirstNode; pcBox; pcBox = pcBox->m_pcNext)
        SetParentOf(pcBox->m_pcItem);
}

// Compiled from the headers (template members):
// FUNCTION: 0x506b00 ?AddNode@?$CLinkIDList@VCGfxMat@@I@@QAEPAV?$CLinkIDNode@VCGfxMat@@I@@XZ
// FUNCTION: 0x506c60 ?AddNode@?$CLinkIDList@VCGfxBoxItem@@I@@QAEPAV?$CLinkIDNode@VCGfxBoxItem@@I@@XZ
// FUNCTION: 0x506e10 ?AddNode@?$CLinkIDList@VCGfxLight@@I@@QAEPAV?$CLinkIDNode@VCGfxLight@@I@@XZ
// FUNCTION: 0x506fc0 ?AddNode@?$CLinkIDList@VCGfxMesh@@I@@QAEPAV?$CLinkIDNode@VCGfxMesh@@I@@XZ
// FUNCTION: 0x507120 ?AddNode@?$CLinkIDList@VCGfxDummy@@I@@QAEPAV?$CLinkIDNode@VCGfxDummy@@I@@XZ
// FUNCTION: 0x5072d0 ??_G?$CLinkIDNode@VCGfxMat@@I@@UAEPAXI@Z
// FUNCTION: 0x507400 ??_G?$CLinkIDNode@VCGfxMesh@@I@@UAEPAXI@Z
// FUNCTION: 0x507530 ??_G?$CLinkIDNode@VCGfxLight@@I@@UAEPAXI@Z
// FUNCTION: 0x507660 ??_G?$CLinkIDNode@VCGfxBoxItem@@I@@UAEPAXI@Z
// FUNCTION: 0x507790 ??_G?$CLinkIDNode@VCGfxDummy@@I@@UAEPAXI@Z
