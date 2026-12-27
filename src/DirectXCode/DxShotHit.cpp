#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxShotHit.cpp"
// The flashes where shots hit ships (original: D:\dv\aoa\src\DirectXCode\
// DxShotHit.cpp, 0x53f210-0x540cd9).
#define VARARRAY_DEFINE_COPY_AS
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "LinkList.hpp"
#include "AoAGame.h"
#include "DxCapShipMesh.hpp"
#include "DxShotHit.hpp"

#define HIT_VERTEX          (D3DFVF_XYZ | D3DFVF_DIFFUSE)
#define HIT_TEXTURE         "HitFx2.tga"
#define MAX_HIT_DIST        30000.0f
#define HIT_LIFETIME        600         // ms
#define HIT_FRAMES          25          // pictures in the texture, 5 by 5
#define HIT_FRAME_TIME      630         // ms for all of them
#define FRAME_COLUMNS       5
#define FRAME_SIZE          0.19921875f // in the texture
#define HIT_HEIGHT          10.0f       // above the hull at first
#define HIT_SINK            5.0f        // and how much it comes down in a frame
#define MIN_SIZE            15.0f
#define GROWTH              120.0f
#define MAX_DRAW_DIST       12000.0f
#define MIN_HIT_COS         0.6246950626373291f

// one axis of a frame
inline void GetAxis(CVector* pvAxis, const D3DVECTOR& rvVec)
{
    pvAxis->Set(rvVec.x, rvVec.y, rvVec.z);
}

// the way a frame looks
inline CVector GetViewDir(const CFrame* pcFrame)
{
    CVector vDir;
    GetAxis(&vDir, pcFrame->m_vDir);
    return vDir;
}

// moves a point
inline void MoveBy(CVector& rvPos, const CVector& rvWay)
{
    rvPos.x = rvWay.x + rvPos.x;
    rvPos.y = rvWay.y + rvPos.y;
    rvPos.z = rvWay.z + rvPos.z;
}

inline void MoveBack(CVector& rvPos, const CVector& rvWay)
{
    rvPos.x = rvPos.x - rvWay.x;
    rvPos.y = rvPos.y - rvWay.y;
    rvPos.z = rvPos.z - rvWay.z;
}

// turns a vector into a frame's own axes
inline void TurnBack(const CFrame& rcFrame, CVector* pvVec)
{
    float fZ = (rcFrame.m_vDir.y * pvVec->y + rcFrame.m_vDir.z * pvVec->z) + rcFrame.m_vDir.x * pvVec->x;
    float fY = (rcFrame.m_vUp.y * pvVec->y + rcFrame.m_vUp.z * pvVec->z) + rcFrame.m_vUp.x * pvVec->x;
    pvVec->x = (rcFrame.m_vRight.y * pvVec->y + rcFrame.m_vRight.z * pvVec->z) + rcFrame.m_vRight.x * pvVec->x;
    pvVec->y = fY;
    pvVec->z = fZ;
}

// the cross product, kept in the first vector
inline CVector& CrossWith(CVector& rvA, const CVector& rvVec)
{
    float fX = rvA.x;
    float fY = rvA.y;
    rvA.x = fY * rvVec.z - rvA.z * rvVec.y;
    rvA.y = (rvVec.x * rvA.z) - rvVec.z * fX;
    rvA.z = (fX * rvVec.y) - (fY * rvVec.x);
    return rvA;
}

inline void Unit(CVector& rvVec) { rvVec.Normalize(); }

// FUNCTION: AOA_2_8_0 0x53f210
// ??0CItemHits@@QAE@PAVCGfxItemBase@@@Z
CItemHits::CItemHits(CGfxItemBase* pcItem) : m_cPos(true), m_dwItemType(pcItem->m_eType)
{
    Link(pcItem, m_dwItemType, true);
    m_cPos.SetSimpleCopy(true);
    m_cPos.SetGrowBy(5);
    m_cNormals.SetSimpleCopy(true);
    m_cNormals.SetGrowBy(5);
    m_cRights.SetSimpleCopy(true);
    m_cRights.SetGrowBy(5);
    m_cUps.SetSimpleCopy(true);
    m_cUps.SetGrowBy(5);
    m_cStarts.SetSimpleCopy(true);
    m_cStarts.SetGrowBy(5);
    m_cEnds.SetSimpleCopy(true);
    m_cEnds.SetGrowBy(5);
}

// SYNTHETIC: AOA_2_8_0 0x53f3e0
// ??_GCItemHits@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x53f400
// ??1CItemHits@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x53f520
// ?OnUnlink@CItemHits@@UAEXKK_N@Z
void CItemHits::OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast)
{
    m_cEnds.Fill(0);
}

// FUNCTION: AOA_2_8_0 0x53f550
// ?Add@CItemHits@@QAEIXZ
unsigned int CItemHits::Add()
{
    unsigned int uIndex = m_cPos.AddNew(1);
    unsigned int uTest = m_cNormals.AddNew(1);
#line 109
    AOA_ASSERT(uTest == uIndex);
    uTest = m_cRights.AddNew(1);
#line 112
    AOA_ASSERT(uTest == uIndex);
    uTest = m_cUps.AddNew(1);
#line 115
    AOA_ASSERT(uTest == uIndex);
    uTest = m_cStarts.AddNew(1);
#line 118
    AOA_ASSERT(uTest == uIndex);
    uTest = m_cEnds.AddNew(1);
#line 121
    AOA_ASSERT(uTest == uIndex);
    return uIndex;
}

// FUNCTION: AOA_2_8_0 0x53f800
// ??0CDxShotHit@@QAE@XZ
CDxShotHit::CDxShotHit()
{
    m_pcTarget = NULL;
    m_uActiveHitCount = 0;
    m_cLists.SetSize(ceListCount);
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
    {
        DWORD dwFVF = HIT_VERTEX;
        D3DPRIMITIVETYPE eType = D3DPT_TRIANGLELIST;
        switch (i)
        {
        case ceListLines:
            eType = D3DPT_LINELIST;
            break;
        case ceListQuads:
            dwFVF = HIT_VERTEX | D3DFVF_TEX1;
            break;
        }
        m_cLists[i].m_ePrimType = eType;
        m_cLists[i].SetFVF(dwFVF);
        m_cLists[i].Rebuild();
    }
}

// SYNTHETIC: AOA_2_8_0 0x53f900
// ??_GCDxShotHit@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x53f920
// ??1CDxShotHit@@UAE@XZ
CDxShotHit::~CDxShotHit()
{
}

// FUNCTION: AOA_2_8_0 0x53fa50
// ?SetTarget@CDxShotHit@@QAEXPAVCDx3DSurface@@@Z
void CDxShotHit::SetTarget(CDx3DSurface* pcTarget)
{
#line 177
    AOA_ASSERT(pcTarget);
    m_pcTarget = pcTarget;
    SetTexture(HIT_TEXTURE, true);
}

// FUNCTION: AOA_2_8_0 0x53faa0
// ?OnHit@CDxShotHit@@UAEXKPAVCGfxItemBase@@PAVCGunshot@@PAUSGfxHit@@@Z
void CDxShotHit::OnHit(DWORD dwTime, CGfxItemBase* pcItem, CGunshot* pcShot, SGfxHit* psHit)
{
    float fEdgeDist = pcItem->m_fEdgeDist;
    if (fEdgeDist > MAX_HIT_DIST)
        return;
    if (psHit->pcGfxItem)
    {
        CDxCapShipMesh* pcMesh = (CDxCapShipMesh*)pcItem->FindLink(CGfxItemBase::ceLinkDxMesh);
        if (pcMesh && pcMesh->GetKind() == 1)
        {
            pcMesh->OnHit(dwTime, (DWORD)pcShot, psHit);
            return;
        }
    }
    pcItem->GetWorldMatrix();
    pcItem->GetWorldPos();
    CItemHits* pcHits = FindHits(pcItem);
    if (!pcHits)
        pcHits = AddHits(pcItem);
    unsigned int uIndex = pcHits->Add();
    pcHits->SetTimes(uIndex, dwTime, dwTime + HIT_LIFETIME);
    if (psHit && psHit->m_bHasPoint)
    {
        const CVector& rvNormal = (const CVector&)psHit->m_vLocalNormal;
        CVector vPos = (const CVector&)psHit->m_vPos + rvNormal * HIT_HEIGHT;
        pcHits->m_cPos[uIndex] = vPos;
        pcHits->m_cNormals[uIndex] = rvNormal;
    }
    else
    {
        CVector vPos;
        vPos.SetDiff((const CVector&)pcShot->m_vLastPos, pcItem->GetPos());
        TurnBack(*(CFrame*)&pcItem->m_cNode.m_cFrame, &vPos);
        vPos.NormalizeLen();
        pcHits->m_cNormals[uIndex] = vPos;
        vPos *= pcItem->GetRadius();
        pcHits->m_cPos[uIndex] = vPos;
    }
    CVector& rvRight = pcHits->m_cRights[uIndex];
    CFrame* pcFrame = pcShot->m_pcShooter->m_pLabel->m_cNode.GetMatrix();
    GetAxis(&rvRight, pcFrame->m_vRight);
    CrossWith(rvRight, pcHits->m_cNormals[uIndex]);
    rvRight.NormalizeLen();
    CVector& rvUp = pcHits->m_cUps[uIndex];
    rvUp = pcHits->m_cNormals[uIndex];
    CrossWith(rvUp, rvRight);
    Unit(rvUp);
    AddHit();
}

// the picture of the flash at a time
inline int GetHitFrame(DWORD dwTime, DWORD dwStart)
{
    return (dwTime * HIT_FRAMES - dwStart * HIT_FRAMES) / HIT_FRAME_TIME;
}

// where a ship is
inline const CVector& GetShipPos(const CGfxObj* pcLabel)
{
    return (const CVector&)pcLabel->m_cNode.m_cFrame.m_vPos;
}

// FUNCTION: AOA_2_8_0 0x53fe50
// ?Update@CDxShotHit@@QAEXKPAX@Z
void CDxShotHit::Update(DWORD dwTime, void* pvUnused)
{
    RemoveOld(dwTime);
    CVarArray<CGfxList>& rcLists = m_cLists;
    for (unsigned int i = 0; i < rcLists.GetCount(); i++)
        rcLists.m_pacList[i].Empty();
    CGfxObj* pcSelf = g_pcWorld->GetSelf()->m_pLabel;
    if (!pcSelf)
        return;
    CFrame* pcView = pcSelf->m_cNode.GetMatrix();
    CVector vAhead = GetViewDir(pcView);
    for (CLinkIDNode<CItemHits, CGfxItemBase*>* pcNode = m_cItems.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
    {
        CItemHits* pcFound = pcNode->GetItem();
        CGfxItemBase* pcItem = (CGfxItemBase*)pcFound->LookUpLink(pcFound->m_dwItemType);
        CItemHits* pcHits = FindHits(pcItem);
        if (!pcHits || !pcItem->m_bInView)
            continue;
        CGfxList* pcLines = &m_cLists[ceListLines];
        CGfxList* pcQuads = &m_cLists[ceListQuads];
        CVarArray<CVector> cPos(pcHits->m_cPos, true);
        pcItem->m_cNode.GetMatrix()->TransformAll(&cPos[0], cPos.GetCount());
        CVarArray<CVector> cRights(pcHits->m_cRights, false);
        CVarArray<CVector> cUps(pcHits->m_cUps, false);
        CVarArray<CVector> cNormals(pcHits->m_cNormals, false);
        pcItem->m_cNode.GetMatrix()->TransformAll(cRights.GetList(), cRights.GetCount());
        pcItem->m_cNode.GetMatrix()->TransformAll(&cUps[0], cUps.m_uCount);
        pcItem->m_cNode.GetMatrix()->TransformAll(cNormals.GetList(), cNormals.GetCount());
        for (unsigned int j = 0; j < cPos.GetCount(); j++)
        {
            MoveBy(cPos.GetList()[j], pcItem->GetPos());
            CVector& rvPos = cPos.GetList()[j];
            const CGfxObj* pcLabel = g_pcWorld->GetSelf()->m_pLabel;
            const CVector& rvSelf = GetShipPos(pcLabel);
            CVector vTo = cPos.m_pacList[j] - rvSelf;
            CVector vDir;
            vDir = vTo;
            float fDist = vDir.GetLen();
            if (fDist > MAX_DRAW_DIST)
                continue;
            vDir /= fDist;
            float fCos = vAhead.Dot(vDir);
            if (fCos < MIN_HIT_COS)
                continue;
            unsigned int uFirst = pcQuads->Enable(true);
            DWORD dwColor = 0xffffffff;
            pcQuads->SetColor(uFirst, 4, dwColor);
            const CVector& rvRight = cRights[j];
            const CVector& rvUp = cUps[j];
            int iFrame = GetHitFrame(dwTime, pcHits->m_cStarts[j]);
            float fSize = (iFrame * (1.0f / HIT_FRAMES)) * GROWTH + MIN_SIZE;
            pcQuads->SetVertex(uFirst, (rvRight.x - rvUp.x) * fSize + rvPos.x, (rvRight.y - rvUp.y) * fSize + rvPos.y,
                (rvRight.z - rvUp.z) * fSize + rvPos.z);
            int iNext = uFirst + 1;
            pcQuads->SetVertex(iNext, (rvUp.x + rvRight.x) * fSize + rvPos.x, (rvUp.y + rvRight.y) * fSize + rvPos.y,
                (rvUp.z + rvRight.z) * fSize + rvPos.z);
            pcQuads->SetVertex(uFirst + 2, (rvUp.x - rvRight.x) * fSize + rvPos.x, (rvUp.y - rvRight.y) * fSize + rvPos.y,
                (rvUp.z - rvRight.z) * fSize + rvPos.z);
            pcQuads->SetVertex(uFirst + 3, rvPos.x - (rvUp.x + rvRight.x) * fSize, rvPos.y - (rvUp.y + rvRight.y) * fSize,
                rvPos.z - (rvUp.z + rvRight.z) * fSize);
            int iColumn = iFrame % FRAME_COLUMNS;
            int iRow = iFrame / FRAME_COLUMNS;
            float fU = iColumn * FRAME_SIZE;
            float fV = iRow * FRAME_SIZE;
            SFVFUV sEnd(fU + FRAME_SIZE, fV + FRAME_SIZE);
            pcQuads->SetVertexUV(uFirst, 0, fU, fV);
            pcQuads->SetVertexUV(iNext, 0, sEnd.u, fV);
            pcQuads->SetVertexUV(uFirst + 2, 0, sEnd.u, sEnd.v);
            pcQuads->SetVertexUV(uFirst + 3, 0, fU, sEnd.v);
            MoveBack(pcHits->m_cPos[j], pcHits->m_cNormals[j] * HIT_SINK);
            unsigned int uLine = pcLines->AddVertices(2, true);
            pcLines->SetVertexColor(uLine, 0xffffffff);
            iNext = uLine + 1;
            pcLines->SetVertexColor(iNext, 0x88c1aee1);
            pcLines->SetVertex(uLine, rvPos);
            const CVector& rvNormal = cNormals[j];
            pcLines->SetVertex(iNext, rvNormal * (float)iFrame + rvPos);
        }
    }
}

#pragma auto_inline(off)
// Written here because the exe has it here; probably an inline function of
// LifeLinker.hpp whose copy the linker took for this place.
// FUNCTION: AOA_2_8_0 0x540770
// ?LookUpLink@CLifeLinker@@QAEPAV1@K@Z
CLifeLinker* CLifeLinker::LookUpLink(unsigned long dwData)
{
    for (unsigned int i = 0; i < m_cLinks.m_uCount; i++)
        if (m_cLinks.m_pacList[i].m_dwData == dwData)
            return m_cLinks.m_pacList[i].m_pcLink;
    return NULL;
}
#pragma auto_inline(on)

// FUNCTION: AOA_2_8_0 0x5407a0
// ?RemoveOld@CDxShotHit@@QAEXK@Z
void CDxShotHit::RemoveOld(DWORD dwTime)
{
    CLinkIDNode<CItemHits, CGfxItemBase*>* pcNode = m_cItems.m_pcFirstNode;
    while (pcNode)
    {
        CItemHits* pcHits = pcNode->m_pcItem;
        unsigned int uCount = pcHits->m_cEnds.m_uCount;
        unsigned int uAt = 0;
        for (unsigned int i = 0; i < uCount; i++)
        {
            if (pcHits->m_cEnds[uAt] < dwTime)
            {
                pcHits->Remove(uAt);
#line 398
                AOA_ASSERT(m_uActiveHitCount > 0);
                m_uActiveHitCount--;
            }
            else
                uAt++;
        }
        CLinkIDNode<CItemHits, CGfxItemBase*>* pcDone = NULL;
        if (pcHits->IsEmpty())
            pcDone = pcNode;
        pcNode = pcNode->m_pcNext;
        pcDone->DeleteNode();
    }
}

// FUNCTION: AOA_2_8_0 0x5408a0
// ?Draw@CDxShotHit@@QAEXPAUIDirect3DDevice7@@@Z
void CDxShotHit::Draw(IDirect3DDevice7* piDevice)
{
    if (!m_uActiveHitCount)
        return;
    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    CDxStageStates* pcStages = &m_pcTarget->m_cStageStates;
    pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
    pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    for (unsigned int i = 0; i < m_cLists.GetCount(); i++)
    {
        CGfxList* pcList = &m_cLists[i];
        if (pcList->GetVertexCount())
        {
            if (i == ceListQuads)
            {
                pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
                pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
                pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
                Select(0);
            }
            else
            {
                pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
                pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
            }
            pcList->Draw(piDevice, 0);
        }
    }
}

// template instances with a copy in this file
// TEMPLATE: AOA_2_8_0 0x5409c0
// ?AddNode@?$CLinkIDList@VCItemHits@@PAVCGfxItemBase@@@@QAEPAV?$CLinkIDNode@VCItemHits@@PAVCGfxItemBase@@@@ABQAVCGfxItemBase@@@Z
// SYNTHETIC: AOA_2_8_0 0x540b60
// ??_G?$CLinkIDNode@VCItemHits@@PAVCGfxItemBase@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f554
// class CLinkIDNode<CItemHits, class CGfxItemBase *>
// TEMPLATE: AOA_2_8_0 0x540c90
// ??4?$CVarArray@VCVector@@@@QAEAAV0@ABV0@@Z
