#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxBillboard.cpp"
// Pictures of far-away items (original:
// D:\dv\aoa\src\DirectXCode\DxBillboard.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include <d3d.h>
#include "DxBillboard.hpp"

// GLOBAL: AOA_2_8_0 0x5dd488
unsigned int CDxBillboardMgr::s_uNextId = 1;

// FUNCTION: AOA_2_8_0 0x51c2a0
// ??0CDxBillboard@@QAE@I@Z
// SYNTHETIC: AOA_2_8_0 0x51c450
// ??_GCDxBillboard@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x51c470
// ??1CDxBillboard@@UAE@XZ
CDxBillboard::CDxBillboard(unsigned int uId)
    : m_uId(uId), m_cUnk1e8(true)
{
    m_pcMgr = NULL;
    SetDist(0);
    SetEdgeDist(0);
    m_fLeft = -4000.0f;
    m_fTop = 4000.0f;
    m_fRight = 4000.0f;
    m_fBottom = -4000.0f;
    m_vPos.Set(0, 0, -2000000.0f);
    m_fUnk1c8 = 10.0f;
    m_bRedraw = false;
    m_fSize = -100.0f;
    SetVisible(false);
    m_bRemove = false;
    m_cMatrix.SetIdentity();
    m_cUnk1d4.SetSimpleCopy(true);
    m_cUnk1d4.SetSize(8);
    m_cUnk1e8.SetSimpleCopy(true);
    m_cUnk1e8.SetSize(8);
    DWORD& rdwUnk1fc = m_dwUnk1fc;
    rdwUnk1fc = 0;
    Set3DDevice(true);
    m_cList.Setup(false, true, false, 1);
    m_cList.Enable(true);
}

// FUNCTION: AOA_2_8_0 0x51c5b0
// ?OnUnlink@CDxBillboard@@UAEXKK_N@Z
void CDxBillboard::OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast)
{
    if (dwData == ceLinkItem && m_pcMgr)
        m_bRemove = true;
}

// FUNCTION: AOA_2_8_0 0x51c5d0
// ?SetArea@CDxBillboard@@QAEXPBUSRect@@M0@Z
void CDxBillboard::SetArea(const SRect* prcItem, float fViewDist, const SRect* prcTex)
{
    m_rcItem = *prcItem;
    m_rcItem.Offset(-m_rcItem.left, -m_rcItem.top);
    m_rcTex = *prcTex;
    float fScale = m_fDist / fViewDist;
    m_fLeft = prcItem->left * fScale;
    m_fTop = -prcItem->top * fScale;
    m_fRight = prcItem->right * fScale;
    m_fBottom = -prcItem->bottom * fScale;
    PlaceCorners();
    PlaceTexture();
}

// FUNCTION: AOA_2_8_0 0x51c6d0
// ?OnFrameAlloc@CDxBillboard@@UAEXPAUSDxTexFrame@@PAUSDxFrameUse@@@Z
void CDxBillboard::OnFrameAlloc(SDxTexFrame* pcFrame, SDxFrameUse* psUse)
{
    DWORD dwColor = g_pcGfx->m_cPrimary.PackColor((DWORD)0);
    pcFrame->m_pcSurface->SetTransparencyColor(dwColor, dwColor, -1);
}

// FUNCTION: AOA_2_8_0 0x51c770
// ?PlaceCorners@CDxBillboard@@QAEXXZ
void CDxBillboard::PlaceCorners()
{
    const CVector& rvRight = m_vRight;
    const CVector& rvUp = m_vUp;
    CVector& rvCorner0 = m_avCorners[0];
    rvCorner0.x = m_fTop * rvUp.x + m_fLeft * rvRight.x;
    rvCorner0.y = m_fTop * rvUp.y + m_fLeft * rvRight.y;
    rvCorner0.z = m_fTop * rvUp.z + m_fLeft * rvRight.z;
    CVector& rvCorner1 = m_avCorners[1];
    rvCorner1.x = m_fTop * rvUp.x + m_fRight * rvRight.x;
    rvCorner1.y = m_fTop * rvUp.y + m_fRight * rvRight.y;
    rvCorner1.z = m_fTop * rvUp.z + m_fRight * rvRight.z;
    unsigned int i = 2;
    CVector& rvCorner2 = m_avCorners[i];
    rvCorner2.x = m_fBottom * rvUp.x + m_fRight * rvRight.x;
    rvCorner2.y = m_fBottom * rvUp.y + m_fRight * rvRight.y;
    rvCorner2.z = m_fBottom * rvUp.z + m_fRight * rvRight.z;
    i++;
    m_avCorners[i].x = m_fBottom * rvUp.x + m_fLeft * rvRight.x;
    m_avCorners[i].y = m_fBottom * rvUp.y + m_fLeft * rvRight.y;
    m_avCorners[i].z = m_fBottom * rvUp.z + m_fLeft * rvRight.z;
    for (i = 0; i < 4; i++)
    {
        m_cList.SetVertex(i, m_avCorners[i] + m_vPos);
    }
}

// FUNCTION: AOA_2_8_0 0x51c960
// ?PlaceTexture@CDxBillboard@@QAEXXZ
void CDxBillboard::PlaceTexture()
{
    if (m_cFrames.GetCount() == 0)
        return;
    RECT* prcAll = GetTextureRect(0);
    SRect rcTex(m_rcTex);
    float fWidth = (float)(prcAll->right - prcAll->left + 1);
    float fHeight = (float)(prcAll->bottom - prcAll->top + 1);
    SFVFUV sMax;
    float fLeft = rcTex.left / fWidth;
    float fTop = rcTex.top / fHeight;
    sMax.u = (rcTex.right + 1.0f) / fWidth;
    sMax.v = (rcTex.bottom + 1.0f) / fHeight;
    m_cList.SetVertexUV(0, 0, fLeft, fTop);
    m_cList.SetVertexUV(1, 0, sMax.u, fTop);
    m_cList.SetVertexUV(2, 0, sMax.u, sMax.v);
    m_cList.SetVertexUV(3, 0, fLeft, sMax.v);
}

// FUNCTION: AOA_2_8_0 0x51ca50
// ??0CDxBillboardMgr@@QAE@XZ
CDxBillboardMgr::CDxBillboardMgr()
{
    m_pcGfxRef = NULL;
    m_fUnk20 = 0;
    m_fUnk24 = 0;
    m_dwFindFlags = 0;
    m_dwFindArg = 0;
    m_pcFindNode = NULL;
    m_iVisible = 0;
}

// FUNCTION: AOA_2_8_0 0x51ca80
// ??1CDxBillboardMgr@@QAE@XZ
CDxBillboardMgr::~CDxBillboardMgr()
{
}

// FUNCTION: AOA_2_8_0 0x51cb30
// ?Restore@CDxBillboardMgr@@QAEXXZ
void CDxBillboardMgr::Restore()
{
    for (CDxBillboardNode* pcNode = m_cList.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CDxBillboard* pcBillboard = pcNode->m_pcItem;
        CGfxItemBase* pcItem = pcBillboard->GetGfxItem();
        if (pcItem && pcItem->m_bInView && !pcItem->IsDrawn() && pcBillboard->m_bVisible)
        {
            pcBillboard->m_fUnk1c8 = 10.0f;
            pcBillboard->m_bRedraw = true;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x51cba0
// ?GetFirst@CDxBillboardMgr@@QAEPAVCDxBillboard@@KK@Z
CDxBillboard* CDxBillboardMgr::GetFirst(DWORD dwFlags, DWORD dwArg)
{
    m_dwFindFlags = dwFlags;
    m_dwFindArg = dwArg;
    m_pcFindNode = m_cList.m_pcFirstNode;
    return FindNext();
}

// FUNCTION: AOA_2_8_0 0x51cc10
// ?GetNext@CDxBillboardMgr@@QAEPAVCDxBillboard@@XZ
CDxBillboard* CDxBillboardMgr::GetNext()
{
    return FindNext();
}

// FUNCTION: AOA_2_8_0 0x51cc70
// ?Add@CDxBillboardMgr@@QAEPAVCDxBillboard@@PAVCGfxItemBase@@@Z
CDxBillboard* CDxBillboardMgr::Add(CGfxItemBase* pcItem)
{
    CDxBillboard* pcBillboard = m_cList.AddNode(s_uNextId++)->m_pcItem;
    pcBillboard->m_pcMgr = this;
    if (pcItem)
    {
        pcBillboard->Link(pcItem, CDxBillboard::ceLinkItem, true);
        pcItem->SetLinkData(pcBillboard, CDxBillboard::ceLinkBillboard);
    }
    pcBillboard->m_bRedraw = true;
    return pcBillboard;
}

// TEMPLATE: AOA_2_8_0 0x51d820
// ?AddNode@?$CLinkIDList@VCDxBillboard@@I@@QAEPAV?$CLinkIDNode@VCDxBillboard@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x51d9c0
// ??_G?$CLinkIDNode@VCDxBillboard@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f0fc
// class CLinkIDNode<CDxBillboard, unsigned int>

// FUNCTION: AOA_2_8_0 0x51cdb0
// ?Sort@CDxBillboardMgr@@QAEXXZ
void CDxBillboardMgr::Sort()
{
    for (CDxBillboardNode* pcNode = m_cList.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CDxBillboard* pcBillboard = pcNode->m_pcItem;
        if (!pcBillboard->m_bVisible)
            continue;
        bool bMove = false;
        CDxBillboardNode* pcRefNode = pcNode->m_pcPrev;
        while (pcRefNode)
        {
            CDxBillboard* pcOther = pcRefNode->m_pcItem;
            if (pcOther->m_fDist <= pcBillboard->m_fDist && pcOther->m_bVisible)
                break;
            pcRefNode = pcRefNode->m_pcPrev;
            bMove = true;
        }
        if (bMove)
        {
            if (pcRefNode)
                pcNode->MoveAfter(pcRefNode);
            else
                pcNode->MoveBefore(m_cList.m_pcFirstNode);
        }
    }
}

// the item's up axis (placeholder name)
static inline CVector GetUp(CGfxItemBase* pcItem)
{
    const D3DVECTOR& rvUp = pcItem->m_cNode.GetMatrix()->m_vUp;
    return CVector(rvUp.x, rvUp.y, rvUp.z);
}

// FUNCTION: AOA_2_8_0 0x51d0c0
// ?Update@CDxBillboardMgr@@QAEXPAVCGfxItemBase@@@Z
void CDxBillboardMgr::Update(CGfxItemBase* pcCamera)
{
#line 381
    AOA_ASSERT(m_pcGfxRef);
    CDxBillboardNode* pcNode = m_cList.m_pcFirstNode;
    while (pcNode)
    {
        CDxBillboardNode* pcOld = NULL;
        if (pcNode->m_pcItem->m_bRemove)
            pcOld = pcNode;
        pcNode = pcNode->m_pcNext;
        pcOld->DeleteNode();
    }
    m_iVisible = 0;
    m_fUnk20 = 10.0f;
    m_fUnk24 = 9.0f;
    for (pcNode = m_cList.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CDxBillboard* pcBillboard = pcNode->m_pcItem;
        CGfxItemBase* pcItem = (CGfxItemBase*)pcBillboard->FindLink(CDxBillboard::ceLinkItem);
        if (!pcItem || !pcItem->m_bInView || pcItem->IsDrawn())
        {
            pcBillboard->m_bRedraw = false;
            pcBillboard->m_bVisible = false;
            continue;
        }
        {
            float fRadius = pcItem->m_fRadius;
            pcBillboard->m_vDir = -pcItem->m_vToItem;
            CVector& rvToViewer = pcBillboard->m_vDir;
            pcBillboard->SetDist(pcItem->m_fDist);
            pcBillboard->SetEdgeDist(pcItem->m_fEdgeDist);
            pcBillboard->m_vPos = pcItem->GetPos();
            float fSize;
            if (pcBillboard->m_fDist < 100.0f || pcBillboard->m_fEdgeDist > 900000.0f)
            {
                pcBillboard->m_bVisible = false;
                continue;
            }
            if (
                (fSize = m_pcGfxRef->m_c3DSurface.GetViewDist() * fRadius / pcBillboard->m_fDist) < 2.0f)
            {
                pcBillboard->m_bVisible = false;
                continue;
            }
            const D3DVECTOR& rvDir = pcItem->m_cNode.GetMatrix()->m_vDir;
            CVector vItemDir(rvDir.x, rvDir.y, rvDir.z);
            const D3DVECTOR& rvRight = pcItem->m_cNode.GetMatrix()->m_vRight;
            CVector vItemRight(rvRight.x, rvRight.y, rvRight.z);
            float fTurnDir = (float)acos(vItemDir.Dot(rvToViewer.x, rvToViewer.y, rvToViewer.z)) * fRadius;
            float fTurnRight = (float)(acos(vItemRight.Dot(rvToViewer.x, rvToViewer.y, rvToViewer.z)) * fRadius);
            if (CGfxItemBase::Abs(pcBillboard->m_fTurnRight - fTurnRight) > 29.0f ||
                CGfxItemBase::Abs(pcBillboard->m_fTurnDir - fTurnDir) > 29.0f ||
                CGfxItemBase::Abs(pcBillboard->m_fSize - fSize) > 4.0f)
            {
                CVector vCameraUp = GetUp(pcCamera);
                CVector vDir = pcItem->m_vToItem;
                CVector vRight = vCameraUp;
                vRight.CrossWith(vDir);
                vRight.NormalizeLen();
                CVector vUp = pcItem->m_vToItem;
                vUp.CrossWith(vRight);
                vUp.NormalizeLen();
                pcBillboard->m_vRight = vRight;
                pcBillboard->m_vUp = vUp;
                pcBillboard->m_bRedraw = true;
                pcBillboard->m_fTurnRight = fTurnRight;
                pcBillboard->m_fTurnDir = fTurnDir;
                pcBillboard->m_fSize = fSize;
                pcBillboard->m_cMatrix.SetAxes3(vRight, vUp, pcItem->m_vToItem);
            }
            pcBillboard->m_bVisible = true;
            DWORD dwDist = (DWORD)pcBillboard->m_fEdgeDist;
            DWORD dwShade;
            if (dwDist <= 62000)
                dwShade = 255;
            else if (dwDist >= 100000)
                dwShade = 150;
            else
                dwShade = (100000 - dwDist) * 105 / 38000 + 150;
            dwShade &= 0xff;
            pcBillboard->m_cList.SetColor(0, 4, RGBA_MAKE(dwShade, dwShade, dwShade, 0xff));
            m_iVisible++;
        }
    }
    Sort();
}

// FUNCTION: AOA_2_8_0 0x51d630
// ?Init@CDxBillboardMgr@@QAEXPAVCDx7Api@@@Z
void CDxBillboardMgr::Init(CDx7Api* pcGfx)
{
    m_pcGfxRef = pcGfx;
#line 504
    AOA_ASSERT(m_pcGfxRef);
}

// FUNCTION: AOA_2_8_0 0x51d670
// ?Draw@CDxBillboardMgr@@QAEXPAUIDirect3DDevice7@@@Z
void CDxBillboardMgr::Draw(IDirect3DDevice7* piDevice)
{
#line 510
    AOA_ASSERT(m_pcGfxRef);
    CDxStageStates* pcStages = &m_pcGfxRef->m_c3DSurface.m_cStageStates;
    CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
    pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
    pcStages->Set(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_DISABLE);
    pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
    pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
    pcStates->Set(D3DRENDERSTATE_LIGHTING, FALSE);
    pcStages->Set(0, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
    float fNear = m_pcGfxRef->m_c3DSurface.m_fNear;
    float fFar = m_pcGfxRef->m_c3DSurface.m_fFar;
    m_pcGfxRef->m_c3DSurface.SetClip(10.0f, 2000000.0f);
    for (CDxBillboardNode* pcNode = m_cList.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
    {
        CDxBillboard* pcBillboard = pcNode->m_pcItem;
        if (pcBillboard->GetGfxItem() && pcBillboard->m_bVisible)
        {
            pcBillboard->Select(0);
            pcBillboard->m_cList.Draw(piDevice, 0);
        }
    }
    m_pcGfxRef->m_c3DSurface.SetClip(fNear, fFar);
    pcStages->Set(0, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
    pcStates->Set(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
    pcStates->Set(D3DRENDERSTATE_LIGHTING, TRUE);
}

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x51daf0
// ??_ECDxBillboard@@WCA@AEPAXI@Z
