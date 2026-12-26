// Items of the 3D scene (original: D:\dv\aoa\Src\GfxCode\GfxItemBase.cpp).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/DataStream.hpp"
#include "GfxItemBase.hpp"

// FUNCTION: 0x4f8c90 ??0CGfxHitTest@@QAE@XZ
CGfxHitTest::CGfxHitTest() : m_bUnk02(false), m_cHits(true), m_cSkipIds(true)
{
    m_dwUnk0c = 0;
    m_bUnk10 = true;
    m_bSpheres = false;
    m_bList = false;
    m_fMaxDist = 500.0f;
    m_fRadius = 0;
    m_cHits.SetGrowBy(5);
}

// FUNCTION: 0x4f8ce0 ?IsSkipped@CGfxHitTest@@QAE_NK@Z
bool CGfxHitTest::IsSkipped(DWORD dwId)
{
    for (unsigned int i = 0; i < m_cSkipIds.m_uCount; i++)
        if (m_cSkipIds.m_pacList[i] == dwId)
            return true;
    return false;
}

int CGfxItemBase::s_iNextId = 1;

// FUNCTION: 0x4f8d10 ??0CGfxItemBase@@QAE@XZ
CGfxItemBase::CGfxItemBase() : m_cNode(CGfxKtx::ceNodeNone), m_iItemId(s_iNextId++), m_cWorld(true)
{
    m_eType = ceTypeNone;
    m_bEnabled = true;
    m_bVisible = true;
    m_bSizeOk = true;
    m_bWorldPos = false;
    m_bWorldDir = false;
    m_bInView = false;
    m_bInRange = false;
    m_bViewed = false;
    m_bScreen = false;
    m_vToItem.Clear();
    m_fRadius = 0;
    m_fDist = 0;
    m_fEdgeDist = 0;
    m_fEdgeCos = 0;
    m_fDepth = 0;
    m_fCos = 0;
    m_cWorld.SetIdentity();
    m_bWorld = false;
    m_fSize = 0;
    m_fMinSize = 5.0f;
    m_fMaxSize = 4096.0f;
    m_pcParent = NULL;
    m_dwUnk14c = 0;
}

// FUNCTION: 0x4f8ea0 ??_GCGfxItemBase@@UAEPAXI@Z
// FUNCTION: 0x4f8ec0 ??1CGfxItemBase@@UAE@XZ
CGfxItemBase::~CGfxItemBase()
{
}

// FUNCTION: 0x4f9030 ?Copy@CGfxItemBase@@QAEXABV1@@Z
void CGfxItemBase::Copy(const CGfxItemBase& rcOther)
{
    if (m_cName.IsEmpty())
        m_cName = rcOther.m_cName;
    m_cNode.Copy(rcOther.m_cNode);
    m_cBox = rcOther.m_cBox;
    m_eType = rcOther.m_eType;
    m_fRadius = rcOther.m_fRadius;
    m_bEnabled = rcOther.m_bEnabled;
    m_fMinSize = rcOther.m_fMinSize;
    m_fMaxSize = rcOther.m_fMaxSize;
    m_bScreen = rcOther.m_bScreen;
    m_vScreen = rcOther.m_vScreen;
    m_sScreen = rcOther.m_sScreen;
    m_cText = rcOther.m_cText;
    m_bSizeOk = rcOther.m_bSizeOk;
}

// FUNCTION: 0x4f9180 ?SetType@CGfxItemBase@@QAEXW4EType@1@@Z
void CGfxItemBase::SetType(EType eType)
{
    m_eType = eType;
    switch (eType)
    {
    case ceTypeMesh:
        m_cNode.m_eNodeType = CGfxKtx::ceNodeMesh;
        m_bEnabled = true;
        break;
    case ceTypeDummy:
        m_cNode.m_eNodeType = CGfxKtx::ceNodeDummy;
        m_bEnabled = true;
        break;
    case ceTypeBox:
        m_cNode.m_eNodeType = CGfxKtx::ceNodeBox;
        m_bEnabled = false;
        break;
    case ceTypeLight:
        m_cNode.m_eNodeType = CGfxKtx::ceNodeLight;
        m_bEnabled = false;
        break;
    case ceTypeObj:
        m_cNode.m_eNodeType = CGfxKtx::ceNodeObj;
        m_bEnabled = true;
        break;
    }
}

// FUNCTION: 0x4f9220 ?IsDrawn@CGfxItemBase@@QAE_NXZ
bool CGfxItemBase::IsDrawn()
{
    return m_bVisible && m_bEnabled && m_bSizeOk;
}

// FUNCTION: 0x4f9250 ?SetSizeLimits@CGfxItemBase@@QAEXMM@Z
void CGfxItemBase::SetSizeLimits(float fMin, float fMax)
{
    m_fMinSize = fMin;
    m_fMaxSize = fMax;
}

// FUNCTION: 0x4f9270 ?SetBox@CGfxItemBase@@QAEXABVCGfxBox@@@Z
void CGfxItemBase::SetBox(const CGfxBox& rcBox)
{
    m_cBox = rcBox;
    if (m_eType == ceTypeObj)
        m_fRadius = m_cBox.GetRadius() + m_cBox.GetCenter().GetLength();
    else
        m_fRadius = m_cBox.GetRadius();
    OnBoxChanged(m_cBox);
}

// FUNCTION: 0x4f9320 ?SetEnabled@CGfxItemBase@@QAEX_N@Z
void CGfxItemBase::SetEnabled(bool bEnabled)
{
    m_bEnabled = bEnabled;
}

// FUNCTION: 0x4f9330 ?SetTime@CGfxItemBase@@UAE_NK@Z
bool CGfxItemBase::SetTime(DWORD dwTime)
{
    m_bWorldPos = false;
    m_bWorldDir = false;
    m_bWorld = false;
    m_bViewed = false;
    m_bScreen = false;
    return m_cNode.SetTime(dwTime);
}

// FUNCTION: 0x4f9370 ?OnUnlink@CGfxItemBase@@UAEXKK_N@Z
void CGfxItemBase::OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast)
{
    if (dwData == ceLinkItemParent)
        m_pcParent = NULL;
}

// FUNCTION: 0x4f9390 ?SetParent@CGfxItemBase@@QAEXPAV1@@Z
void CGfxItemBase::SetParent(CGfxItemBase* pcParent)
{
    CLifeLinker* pcOld = FindLink(ceLinkItemParent);
    if (pcOld)
    {
        if (pcOld->m_dwOwnerId == pcParent->m_dwOwnerId)
            return;
        Unlink(pcOld, true);
    }
#line 251 "D:\\dv\\aoa\\Src\\GfxCode\\GfxItemBase.cpp"
    AOA_ASSERT(GetLinkByData( ceLinkItemParent ) == NULL);
    Link(pcParent, ceLinkItemParent, true);
#line 253 "D:\\dv\\aoa\\Src\\GfxCode\\GfxItemBase.cpp"
    AOA_ASSERT(m_pcParent == NULL);
    m_pcParent = pcParent;
    pcParent->SetLinkData(this, ceLinkItemChild);
    m_cNode.SetParent(&pcParent->m_cNode);
}

// FUNCTION: 0x4f95d0 ?GetWorldPos@CGfxItemBase@@QAEPAU_D3DVECTOR@@XZ
D3DVECTOR* CGfxItemBase::GetWorldPos()
{
    if (!m_bWorldPos)
    {
        GetWorldMatrix()->GetPos(&m_vWorldPos);
        m_bWorldPos = true;
    }
    return &m_vWorldPos;
}

// FUNCTION: 0x4f9660 ?GetWorldMatrix@CGfxItemBase@@QAEPAVCMatrix@@XZ
CMatrix* CGfxItemBase::GetWorldMatrix()
{
    if (!m_bWorld)
    {
        m_cWorld = m_cNode.m_cFrame;
        if (m_pcParent)
            m_pcParent->GetWorldMatrix()->Apply(&m_cWorld);
        m_bWorld = true;
    }
    return &m_cWorld;
}

// FUNCTION: 0x4f96c0 ?GetWorldDir@CGfxItemBase@@QAEPAU_D3DVECTOR@@XZ
D3DVECTOR* CGfxItemBase::GetWorldDir()
{
    if (!m_bWorldDir)
    {
        CMatrix* pcFrame = m_cNode.GetMatrix();
        m_vWorldDir.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
        if (m_pcParent)
            m_pcParent->m_cNode.GetMatrix()->Transform(&m_vWorldDir);
        m_bWorldDir = true;
    }
    return &m_vWorldDir;
}

// FUNCTION: 0x4f9790 ?ToLocalDir@CGfxItemBase@@QAEXPAM00@Z
void CGfxItemBase::ToLocalDir(float* pfX, float* pfY, float* pfZ)
{
    if (m_pcParent)
        m_pcParent->ToLocalDir(pfX, pfY, pfZ);
    CVector vDir(*pfX, *pfY, *pfZ);
    m_cNode.GetMatrix()->TransformBack(&vDir, false);
    *pfX = vDir.x;
    *pfY = vDir.y;
    *pfZ = vDir.z;
}

// FUNCTION: 0x4f9840 ?ToLocalPos@CGfxItemBase@@QAEXPAM00@Z
void CGfxItemBase::ToLocalPos(float* pfX, float* pfY, float* pfZ)
{
    D3DVECTOR* pvPos = GetWorldPos();
    *pfX -= pvPos->x;
    *pfY -= pvPos->y;
    *pfZ -= pvPos->z;
    if (m_pcParent)
        m_pcParent->ToLocalDir(pfX, pfY, pfZ);
    CVector vDir(*pfX, *pfY, *pfZ);
    m_cNode.GetMatrix()->TransformBack(&vDir, false);
    *pfX = vDir.x;
    *pfY = vDir.y;
    *pfZ = vDir.z;
}

// FUNCTION: 0x4f99e0 ?TransformBack@CFrame@@QAEXPAU_D3DVECTOR@@_N@Z

// FUNCTION: 0x4f9a60 ?SetPos@CGfxItemBase@@QAEXMMM@Z
void CGfxItemBase::SetPos(float fX, float fY, float fZ)
{
    m_bWorld = false;
    m_cNode.SetPos(fX, fY, fZ);
}

// FUNCTION: 0x4f9a90 ?SetPos@CGfxItemBase@@QAEXPBU_D3DVECTOR@@@Z
void CGfxItemBase::SetPos(const D3DVECTOR* pvPos)
{
    m_bWorld = false;
    m_cNode.SetPos(pvPos->x, pvPos->y, pvPos->z);
}

// FUNCTION: 0x4f9ac0 ?SetVisible@CGfxItemBase@@QAEX_N@Z
void CGfxItemBase::SetVisible(bool bVisible)
{
    if (m_bVisible == bVisible)
        return;
    int iLinks = m_cLinks.m_uCount;
    for (int i = 0; i < iLinks; i++)
    {
        CGfxItemBase* pcItem = (CGfxItemBase*)m_cLinks.m_pacList[i].m_pcLink;
        if (pcItem && GetLinkData(pcItem) == ceLinkItemChild && pcItem->m_eType == ceTypeMesh)
            pcItem->SetVisible(bVisible);
    }
    m_bVisible = bVisible;
}

// FUNCTION: 0x4f9b40 ?CheckSize@CGfxItemBase@@QAEXM@Z
void CGfxItemBase::CheckSize(float fSize)
{
    m_bSizeOk = IsSizeInLimits(fSize);
}

// FUNCTION: 0x4f9bb0 ?UpdateView@CGfxItemBase@@QAEXPAVCGfxKtx@@PAUSView@CDx7Api@@@Z
void CGfxItemBase::UpdateView(CGfxKtx* pcViewer, CDx7Api::SView* pView)
{
    m_vToItem = m_cNode.GetPos() - pcViewer->GetPos();
    m_fDist = m_vToItem.GetLength();
    m_vToItem /= m_fDist;
    float fEdge = Abs(m_fDist - m_fRadius);
    m_fEdgeDist = fEdge;
    CMatrix* pcFrame = pcViewer->GetMatrix();
    CVector vDir;
    vDir.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
    m_fCos = m_vToItem.Dot(vDir);
    m_fDepth = m_fCos * m_fDist;
    if (m_fDist != 0.0f)
    {
        m_fSize = m_fRadius + m_fRadius;
        m_fSize = pView->m_fUnk98 / m_fDist * m_fSize;
        if (m_fSize > 4000.0f)
            m_fSize = 4000.0f;
        if (m_fSize < 10.0f)
        {
            m_fEdgeCos = m_fCos;
            m_bInView = m_fEdgeCos >= 0.62469506f;
        }
        else
        {
            float fAngle = (float)acos(m_fCos);
            fAngle -= (float)asin(m_fRadius / m_fDist);
            m_fEdgeCos = (float)cos(fAngle);
            m_bInView = IsAngleInView(fAngle);
        }
    }
    else
    {
        m_fSize = m_fRadius + m_fRadius;
        m_bInView = false;
        m_fEdgeCos = m_fCos;
    }
    m_bInRange = m_fDist > 0.0f && fEdge < 61000.0f;
    bool bSizeOk = IsSizeInLimits(m_fSize);
    SetVisible(m_bInView && bSizeOk && m_bEnabled && m_fSize > 5.0f && m_bInRange);
    m_bViewed = true;
}

// turns all points by a matrix, and back
static inline void TurnPoints(CVector* pvVecs, const CMatrix* pcMatrix, unsigned int uNum)
{
    for (unsigned int i = 0; i < uNum; i++)
    {
        CVector& rvVec = pvVecs[i];
        float fZ = (pcMatrix->m_vDir.z * rvVec.z + pcMatrix->m_vRight.z * rvVec.x) + (pcMatrix->m_vUp.z * rvVec.y);
        float fY = (pcMatrix->m_vUp.y * rvVec.y + (pcMatrix->m_vDir.y * rvVec.z)) + pcMatrix->m_vRight.y * rvVec.x;
        float fX = (pcMatrix->m_vUp.x * rvVec.y + (pcMatrix->m_vDir.x * rvVec.z)) + pcMatrix->m_vRight.x * rvVec.x;
        rvVec.Set(fX, fY, fZ);
    }
}
static inline void TurnPointsBack(const CMatrix* pcMatrix, CVector* pvVecs, unsigned char ucNum)
{
    for (unsigned int i = 0; i < ucNum; i++)
    {
        CVector& rvVec = pvVecs[i];
        float fZ = (pcMatrix->m_vDir.z * rvVec.z + (pcMatrix->m_vDir.y * rvVec.y)) + rvVec.x * pcMatrix->m_vDir.x;
        float fY = (pcMatrix->m_vUp.z * rvVec.z + (pcMatrix->m_vUp.x * rvVec.x)) + (pcMatrix->m_vUp.y * rvVec.y);
        float fX = (pcMatrix->m_vRight.z * rvVec.z + (pcMatrix->m_vRight.x * rvVec.x)) + pcMatrix->m_vRight.y * rvVec.y;
        rvVec.x = fX;
        rvVec.y = fY;
        rvVec.z = fZ;
    }
}

// FUNCTION: 0x4f9f20 ?GetScreenRect@CGfxItemBase@@QAE_NPAUSRect@@PAUSGfxPoint@@PAUSView@CDx7Api@@@Z
// Near miss: 8 bytes, the two factors of one product in the first loop over the corners.
bool CGfxItemBase::GetScreenRect(SRect* psRect, SGfxPoint* pvCenter, CDx7Api::SView* pView)
{
#line 460 "D:\\dv\\aoa\\Src\\GfxCode\\GfxItemBase.cpp"
    AOA_ASSERT(psRect);
    if (!m_bScreen)
    {
        m_bScreen = true;
        CVarArray<CVector> cPoints(true);
        m_cBox.GetCorners(cPoints);
        OnBoxChanged(m_cBox);
        TurnPoints(&cPoints[0], (CMatrix*)GetWorldMatrix(), cPoints.m_uCount);
        CFrame* pcFrame = (CFrame*)&pView->m_cFrame.m_vRight;
        TurnPointsBack((CMatrix*)pcFrame, &cPoints[0], cPoints.m_uCount);
        float fCenterX = (float)pView->m_iCenterX;
        float fCenterY = (float)pView->m_iCenterY;
        float fScale = pView->m_fUnk98;
        CVector vPos = GetWorldPosRef() - *(CVector*)&pView->m_vPos;
        pcFrame->TransformBack(&vPos);
        if (vPos.z < pView->m_fNearZ)
        {
            m_vScreen.x = -1.0f;
            return false;
        }
        float fZoom = fScale / vPos.z;
        m_vScreen.Set(vPos.x * fZoom + fCenterX, fCenterY - vPos.y * fZoom);
        unsigned int i;
        for (i = 0; i < 8; i++)
        {
            CVector* pvPoint = &cPoints.m_pacList[i];
            *pvPoint += vPos;
            fZoom = fScale / pvPoint->z;
            pvPoint->x = pvPoint->x * fZoom + fCenterX;
            pvPoint->y = fCenterY - pvPoint->y * fZoom;
        }
        float fMinX, fMaxX, fMinY, fMaxY;
        fMinX = fMaxX = cPoints.m_pacList[0].x;
        fMinY = fMaxY = cPoints.m_pacList[0].y;
        for (i = 1; i < cPoints.m_uCount; i++)
        {
            float fX = cPoints.m_pacList[i].x;
            if (fMinX > fX)
                fMinX = fX;
            if (fMaxX < fX)
                fMaxX = fX;
            float fY = cPoints.m_pacList[i].y;
            if (fMinY > fY)
                fMinY = fY;
            if (fMaxY < fY)
                fMaxY = fY;
        }
        m_sScreen.left = (int)fMinX;
        m_sScreen.top = (int)fMinY;
        m_sScreen.bottom = (int)(fMaxY + 0.5f);
        m_sScreen.right = (int)(fMaxX + 0.5f);
    }
    else if (m_vScreen.x < 0.0f)
        return false;
    *psRect = m_sScreen;
    if (pvCenter)
        *pvCenter = m_vScreen;
    return true;
}

// FUNCTION: 0x4fa3d0 ?GetPos@CFrame@@QBEXPAU_D3DVECTOR@@@Z

// FUNCTION: 0x4fa3f0 ?HitTest@CGfxItemBase@@UAE_NABVCVector@@0MPAVCGfxHitTest@@@Z
bool CGfxItemBase::HitTest(const CVector& rvStart, const CVector& rvDir, float fMaxDist, CGfxHitTest* pcTest)
{
    CVector vRel(-rvStart.x, -rvStart.y, -rvStart.z);
    float fDist = (float)sqrt(vRel.y * vRel.y + vRel.z * vRel.z + vRel.x * vRel.x);
    if (fDist < 1e-5f)
        return false;
    float fReach = pcTest->m_fRadius + m_fRadius;
    fReach *= fReach;
    if (fDist < m_fRadius)
    {
        if (pcTest->m_bList && pcTest->m_bSpheres)
        {
            SGfxHit* psHit = &pcTest->m_cHits.m_pacList[pcTest->m_cHits.Add(1, NULL)];
            psHit->m_pcItem = this;
            psHit->m_fDist = fReach;
        }
        return true;
    }
    if (fDist - m_fRadius > fMaxDist)
        return false;
    float fAlong = vRel.x * rvDir.x + vRel.y * rvDir.y + vRel.z * rvDir.z;
    if (-m_fRadius > fAlong)
        return false;
    if (fDist * fDist - fAlong * fAlong >= fReach && fAlong >= 0.0f)
        return false;
    if (pcTest->m_bList && pcTest->m_bSpheres)
    {
        SGfxHit* psHit = &pcTest->m_cHits.m_pacList[pcTest->m_cHits.Add(1, NULL)];
        psHit->m_pcItem = this;
        psHit->m_fDist = fAlong > 0.0f ? fAlong : 0.0f;
    }
    return true;
}

// The first long of an item in a file; the low word of the second is the
// version.
#define ITEM_DATAID        0x5f3ba5e0
#define ITEM_VERSION       0x10003

// FUNCTION: 0x4fa5b0 ?Write@CGfxItemBase@@UAEXAAVCDataStream@@@Z
void CGfxItemBase::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)ITEM_DATAID);
    rcStream.Write((uint32)ITEM_VERSION);
    uint32 uMark = rcStream.BeginBlock();
    rcStream.Write((uint32)m_eType);
    m_cName.Write(rcStream);
    m_cBox.Write(rcStream);
    m_cNode.Write(rcStream);
    rcStream.Write(m_fMinSize);
    rcStream.Write(m_fMaxSize);
    rcStream.Write(m_cText);
    rcStream.EndBlock(uMark);
}

// FUNCTION: 0x4fa900 ?Read@CGfxItemBase@@UAEXAAVCDataStream@@@Z
void CGfxItemBase::Read(CDataStream& rcStream)
{
    uint32 uID;
    rcStream.Read(uID);
#line 660 "D:\\dv\\aoa\\Src\\GfxCode\\GfxItemBase.cpp"
    AOA_ASSERT(uID == 0x5F3BA5E0);
    uint32 uVersion;
    rcStream.Read(uVersion);
#line 669
    if ((uVersion & 1) && (uVersion & 0xffff0000) != 0x10000)
        AOA_ASSERT(false);
    uint32 uMinor = uVersion & 0xffff;
    if (uMinor >= 1)
    {
        uint32 uTemp;
        rcStream.Read(uTemp);
        rcStream.Read(uTemp);
        m_eType = (EType)uTemp;
        m_cName.Read(rcStream);
        m_cBox.Read(rcStream);
        m_cNode.Read(rcStream);
        SetBox(m_cBox);
    }
    if (uMinor >= 2)
    {
        rcStream.Read(m_fMinSize);
        rcStream.Read(m_fMaxSize);
    }
    if (uMinor >= 3)
        rcStream.Read(m_cText);
}

// FUNCTION: 0x4faca0 ?GetLength@CVector@@QBEMXZ
// FUNCTION: 0x4facd0 ?Add@?$CVarArray@USGfxHit@@@@QAEIIPBUSGfxHit@@@Z
