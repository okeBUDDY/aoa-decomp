// DirectXCode\DxTex.cpp: textures made of frames. Only the small functions
// are here so far.
#define LINKLIST_DEFINE_FIND
#include "../AoAClientCode/StdAfx.h"
#include "Dx7Api.hpp"

// A surface this file keeps; what it is for is not known yet (name placeholder).
// at 0x607900; its static init and atexit destructor:
// FUNCTION: 0x54e3c0
// FUNCTION: 0x54e3e0
CDxSurface g_cDxTexSurface;

// FUNCTION: 0x54e3f0
CDxTex::CDxTex()
    : m_cUnk2c(true)
{
    m_pcMgr = NULL;
    m_dwCurFrame = 0;
    m_uBitCount = 0;
    m_b3DDevice = false;
    m_uAlphaBits = 0;
    m_dwWidth = 0;
    m_dwHeight = 0;
    m_pcSurface = NULL;
    m_dwUnk28 = 0;
    m_cUnk2c.SetSize(4);
    m_cUnk2c.SetBytes();
}

// FUNCTION: 0x54e4c0 ??_GCDxTex@@UAEPAXI@Z
// FUNCTION: 0x54e4e0 ??1CDxTex@@UAE@XZ
CDxTex::~CDxTex()
{
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.m_pcFirstNode;
    while (pcNode != NULL)
    {
        CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNext = pcNode->m_pcNext;
        SDxTexFrame* pcFrame = pcNode->m_pcItem->m_pFrame;
        DWORD dwId = pcNode->m_pcItem->m_dwUnk04;
        CVarArray<DWORD> cIds(true);
        for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcOther = m_cFrames.m_pcFirstNode;
             pcOther != NULL; pcOther = pcOther->m_pcNext)
            cIds.Add(1, &pcOther->m_pcItem->m_dwUnk04);
        if (dwId == 0)
        {
            for (unsigned int i = 0; i < cIds.GetCount(); i++)
                if (pcFrame->m_cUses.Find(cIds[i]) != NULL)
                    pcFrame->Release(cIds[i], 0);
        }
        else
            pcFrame->Release(dwId, 0);
        delete pcNode;
        pcNode = pcNext;
    }
}

// FUNCTION: 0x54e6d0
void CDxTex::SetSlot(unsigned int idx, DWORD val)
{
    if (idx < m_cUnk2c.m_uCount)
        m_cUnk2c.m_pacList[idx] = val;
}

// Defined further down in the original file (its assert is at line 1133).
// Its out-of-line copy is 0x550ee0 (?Select@SDxTexFrame@@QAEXK@Z), called from
// other objs (0x440ee7, 0x53495c, ...); it needs a caller that does not inline it.
inline void SDxTexFrame::Select(DWORD dwStage)
{
#line 1133
    AOA_ASSERT(m_pcMgr);
    m_pcMgr->Bind(this, dwStage);
}

// FUNCTION: 0x54e6f0
bool CDxTex::Select(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CDxStageStates* pcStages = &g_pDx7Api->m_c3DSurface.m_cStageStates;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
    if (pcNode)
    {
        SDxTexFrame* pcTex = pcNode->m_pcItem->m_pFrame;
#line 89
        AOA_ASSERT(pcTex);
        pcTex->Select(0);
    }
    else
        pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
    if (m_pcMgr)
    {
        for (unsigned int i = 1; i < m_cUnk2c.m_uCount; i++)
        {
            SDxTexFrame* pcTex = m_pcMgr->Find(m_cUnk2c[i], 0);
            if (!pcTex)
            {
                pcStages->Set(i, D3DTSS_COLOROP, D3DTOP_DISABLE);
                break;
            }
            m_pcMgr->Bind(pcTex, i);
        }
    }
    return true;
}

// FUNCTION: 0x54e840
void CDxTex::SetFormat(unsigned int uBitCount, unsigned int uAlphaBits)
{
    if (uBitCount == 0 && g_pDx7Api->m_bActive)
        uBitCount = g_pDx7Api->m_cPrimary.m_uBitCount;
    m_uBitCount = uBitCount;
    m_uAlphaBits = (uBitCount == 32) ? 8 : uAlphaBits;
}

// FUNCTION: 0x54e880
void CDxTex::SetSurface(CDxSurface* pcSurface)
{
    m_pcSurface = pcSurface;
    if (pcSurface)
    {
        m_uBitCount = pcSurface->m_uBitCount;
        m_uAlphaBits = pcSurface->GetAlphaBits();
    }
}

// FUNCTION: 0x54e8d0 ?IsCompatible@CDxTex@@QAE_NPAVCDxSurface@@@Z
bool CDxTex::IsCompatible(CDxSurface* pcSurface)
{
    if (m_b3DDevice != (bool)((pcSurface->m_cSurfaceList[pcSurface->m_uCurrent].sDDSD.ddsCaps.dwCaps
                         >> 13) & 1))
        return false;
    unsigned int uAlphaBits = m_uAlphaBits;
    unsigned int uBitCount = m_uBitCount;
    if (uBitCount == 0)
        uBitCount = g_pDx7Api->m_cPrimary.m_uBitCount;
    if (uBitCount == 32)
    {
        if (uAlphaBits == 0)
            uAlphaBits = 8;
    }
    else if (uAlphaBits == 0)
        goto check;
    if (uAlphaBits > g_cDxSettings.m_uMaxAlphaBits)
    {
        uAlphaBits = g_cDxSettings.m_uMaxAlphaBits;
        if (uAlphaBits < 8)
            uBitCount = 16;
    }
check:
    unsigned int uSurfAlpha = pcSurface->GetAlphaBits();
    bool bSize = !m_dwWidth || !m_dwHeight ||
        (m_dwWidth == pcSurface->m_dwSurfWidth && m_dwHeight == pcSurface->m_dwSurfHeight);
    if (uBitCount == pcSurface->m_uBitCount && uAlphaBits == uSurfAlpha && bSize &&
        pcSurface->m_dwUnk14 == m_dwUnk28)
        return true;
    return false;
}

// FUNCTION: 0x54e800
SDxTexFrame* CDxTex::GetFrame(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
    if (pcNode && pcNode->m_pcItem)
        return pcNode->m_pcItem->m_pFrame;
    return 0;
}

// FUNCTION: 0x54eeb0 ?Resize@CDxTex@@QAEPAUSDxFrameUse@@HHH@Z
SDxFrameUse* CDxTex::Resize(int cx, int cy, int iArg)
{
    CDxImageMgr* pcMgr = m_pcMgr;
    if (!pcMgr)
        pcMgr = g_pDx7Api->m_pImageMgr;
#line 454
    AOA_ASSERT(pcMgr);
    SDxFrameUse* psUse = pcMgr->Alloc(this, cx, cy, iArg);
    if (psUse && psUse->uId == m_dwCurFrame)
    {
        SDxTexFrame* pcTex = GetFrame(psUse->uId);
#line 459
        AOA_ASSERT(pcTex);
        OnFrameAlloc(pcTex, psUse);
    }
    return psUse;
}

// FUNCTION: 0x54ece0
RECT* CDxTex::GetFrameRect(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
#line 364
    AOA_ASSERT(pcNode);
    return &pcNode->m_pcItem->m_rc;
}

// FUNCTION: 0x54ed40
RECT* CDxTex::GetTextureRect(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
#line 374
    AOA_ASSERT(pcNode);
    return &pcNode->m_pcItem->m_pFrame->m_pcSurface->m_rcArea;
}

// Fills a RECT from a corner and a size; the original's helper is inlined
// (its name is unknown).
inline void SetRectInline(RECT* prc, int iLeft, int iTop, int iWidth, int iHeight)
{
    prc->left = iLeft;
    prc->top = iTop;
    prc->right = iLeft - 1 + iWidth;
    prc->bottom = iTop - 1 + iHeight;
}

// Near miss: this and pFrame swap ebx/ebp, and the original multiplies each
// pair (x, y then height, width) with the scale loaded once.
// FUNCTION: 0x54eda0 ?AddFrame@CDxTex@@QAEXPAUSDxTexFrame@@PAUSDxFrameUse@@@Z
void CDxTex::AddFrame(SDxTexFrame* pFrame, SDxFrameUse* psDesc)
{
    for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.m_pcFirstNode;
         pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->m_pFrame == pFrame && psDesc->uId == pcNode->m_pcItem->m_dwUnk04)
            return;
    }
    if (m_dwCurFrame == 0)
        m_dwCurFrame = psDesc->uId;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNew = m_cFrames.AddNode();
    pcNew->SetNodeID(psDesc->uId);
    SDxTexFrameRef* pRef = pcNew->m_pcItem;
    pRef->m_pFrame = pFrame;
    pRef->m_dwUnk04 = psDesc->uId;
    int iLeft = psDesc->cBlockPos.cx * psDesc->iCellSize;
    int iTop = psDesc->cBlockPos.cy * psDesc->iCellSize;
    pRef->m_rc.left = iLeft;
    pRef->m_rc.top = iTop;
    pRef->m_rc.right = psDesc->cBlockSize.cx * psDesc->iCellSize + iLeft - 1;
    pRef->m_rc.bottom = pRef->m_rc.top + psDesc->cBlockSize.cy * psDesc->iCellSize - 1;
    m_cUnk2c[0] = pFrame->m_dwHandle;
}

// Explicitly inline: SDxTexFrame::Release expands it although it is fenced
// off from automatic inlining.
inline void CDxTex::DoRemoveFrames(DWORD dwHandle, bool bDetach)
{
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNext;
    for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.m_pcFirstNode;
         pcNode != NULL; pcNode = pcNext)
    {
        pcNext = pcNode->m_pcNext;
        SDxTexFrameRef* pRef = pcNode->m_pcItem;
        if (pRef->m_pFrame == NULL)
            continue;
        if (dwHandle != 0)
        {
            if (pRef->m_dwUnk04 != dwHandle)
                continue;
            if (m_dwCurFrame != dwHandle)
                goto detach;
        }
        m_dwCurFrame = 0;
    detach:
        if (bDetach)
            pRef->m_pFrame->Detach(this, dwHandle, 0);
        delete pcNode;
    }
    m_cUnk2c[0] = 0;
}

// FUNCTION: 0x54ee40 ?RemoveFrames@CDxTex@@QAEXK_N@Z
void CDxTex::RemoveFrames(DWORD dwHandle, bool bDetach)
{
    DoRemoveFrames(dwHandle, bDetach);
}

// FUNCTION: 0x54f3b0
void SDxTexFrame::SetMgr(CDxImageMgr* pcMgr)
{
#line 509
    AOA_ASSERT(pcMgr);
    AOA_ASSERT(m_pcMgr == NULL);
    m_pcMgr = pcMgr;
}

// FUNCTION: 0x54f420
void SDxTexFrame::SetName(const char* pcName)
{
    m_cName = pcName;
    if (m_pcSurface)
    {
        CStr cText;
        cText.Format("Texture_%s", pcName ? pcName : "(none)");
        m_pcSurface->SetName(cText);
    }
}

// The next block ID (0x5dede4).
static unsigned int s_uNextBlockId;

// Near miss (3 bytes): the original keeps the pixel height in ebx (the free
// block's register), ours in edx.
// FUNCTION: 0x54f710
SDxFrameUse* SDxTexFrame::AllocBlock(CDxTex* pcTex, const SDxBlockReq& sReqBlock)
{
    CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cFree.Find(sReqBlock.uId);
    if (pcNode == NULL)
        return NULL;
    SDxFrameUse* psAvailBlock = pcNode->m_pcItem;
    unsigned int uId = s_uNextBlockId++;
    SDxFrameUse* psBlock = m_cUses.AddNode(uId)->m_pcItem;
    psBlock->cBlockPos = psAvailBlock->cBlockPos;
#line 583
    AOA_ASSERT(sReqBlock.cBlockSize <= psAvailBlock->cBlockSize);
    psBlock->cBlockSize = sReqBlock.cBlockSize;
    psBlock->cPixelSize = sReqBlock.cPixelSize;
    int iCellSize = m_iCellSize;
    int iTop = psBlock->cBlockPos.cy * iCellSize;
    int iLeft = psBlock->cBlockPos.cx * iCellSize;
    psBlock->iCellSize = iCellSize;
    SetRectInline(&psBlock->rcArea, iLeft, iTop, sReqBlock.cPixelSize.cx, sReqBlock.cPixelSize.cy);
    psBlock->pcTex = pcTex;
    if (pcTex)
    {
        pcTex->AddFrame(this, psBlock);
        pcTex->m_pcMgr = m_pcMgr;
        psBlock->cName = pcTex->m_cName;
    }
    Free550950();
    return psBlock;
}

// Near miss: only the loop exit differs (the original jumps to a shared
// "return false"; ours repeats the epilogue at the loop bottom).
// FUNCTION: 0x54f880 ?FindBlock@SDxTexFrame@@QAE_NHHPAUSDxBlockReq@@@Z
bool SDxTexFrame::FindBlock(int iWidth, int iHeight, SDxBlockReq* psReq)
{
    if (m_cFree.m_uNodeCount == 0)
        return false;
    SDxBlockReq sReqBlock;
    sReqBlock.uId = 0;
    psReq->uId = 0;
    sReqBlock.fFit = 0;
    sReqBlock.fFitX = 0;
    sReqBlock.fFitY = 0;
    sReqBlock.cPixelSize.cx = iWidth;
    sReqBlock.cPixelSize.cy = iHeight;
    for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cFree.m_pcFirstNode;
         pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        int iCellsX = (m_iCellSize - 1 + iWidth) / m_iCellSize;
        int iCellsY = (m_iCellSize - 1 + iHeight) / m_iCellSize;
        SDxFrameUse* psAvailBlock = pcNode->m_pcItem;
        if (iCellsX <= psAvailBlock->cBlockSize.cx && iCellsY <= psAvailBlock->cBlockSize.cy)
        {
            float fFitX = (float)(psAvailBlock->cBlockSize.cx * m_iCellSize) / iWidth;
            float fFitY = (float)(psAvailBlock->cBlockSize.cy * m_iCellSize) / iHeight;
            float fFit = fFitX * fFitY;
            if (fFit != 0.0f)
            {
                sReqBlock.uId = psAvailBlock->uId;
                sReqBlock.fFit = fFit;
                sReqBlock.fFitX = fFitX;
                sReqBlock.fFitY = fFitY;
                sReqBlock.cBlockSize.cx = iCellsX;
                sReqBlock.cBlockSize.cy = iCellsY;
                break;
            }
        }
    }
    if (sReqBlock.uId == 0)
        return false;
    *psReq = sReqBlock;
    return true;
}

// FUNCTION: 0x54f990
bool SDxTexFrame::Fits(DWORD dwId, int iWidth, int iHeight, int iSlack)
{
    SDxFrameUse* psBlock = NULL;
    CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.Find(dwId);
    if (pcNode)
        psBlock = pcNode->m_pcItem;
    if (!psBlock)
    {
        pcNode = m_cFree.Find(dwId);
        if (pcNode)
            psBlock = pcNode->m_pcItem;
    }
#line 686
    AOA_ASSERT(psBlock);
    int iCellsX = (m_iCellSize - 1 + iWidth) / m_iCellSize;
    int iCellsY = (m_iCellSize - 1 + iHeight) / m_iCellSize;
    if (iCellsX <= psBlock->cBlockSize.cx && iCellsY <= psBlock->cBlockSize.cy &&
        psBlock->cBlockSize.cx - iCellsX <= iSlack && psBlock->cBlockSize.cy - iCellsY <= iSlack)
        return true;
    return false;
}

// FUNCTION: 0x54f830 ?AddUse@SDxTexFrame@@QAEHPAVCDxTex@@K@Z
int SDxTexFrame::AddUse(CDxTex* pcTex, DWORD dwId)
{
    SDxFrameUse* psBlock = m_cUses.GetItem(dwId);
    int iRefs = ++psBlock->iRefs;
    pcTex->AddFrame(this, psBlock);
    pcTex->m_pcMgr = m_pcMgr;
    return iRefs;
}

// FUNCTION: 0x54fa50 ?Alloc@SDxTexFrame@@QAEPAUSDxFrameUse@@HHH@Z
SDxFrameUse* SDxTexFrame::Alloc(int iWidth, int iHeight, int)
{
    SDxBlockReq sReq;
    sReq.uId = 0;
    sReq.fFit = 0;
    sReq.fFitX = 0;
    sReq.fFitY = 0;
    if (FindBlock(iWidth, iHeight, &sReq))
        return AllocBlock(NULL, sReq);
    return NULL;
}

// FUNCTION: 0x54fab0 ?FreeUse@SDxTexFrame@@QAEXK@Z
void SDxTexFrame::FreeUse(DWORD dwId)
{
    CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.Find(dwId);
    if (pcNode)
    {
        delete pcNode;
        Free550950();
    }
}

// FUNCTION: 0x54faf0 ?GetUse@SDxTexFrame@@QAEPAUSDxFrameUse@@K@Z
SDxFrameUse* SDxTexFrame::GetUse(DWORD dwId)
{
    return m_cUses.GetItem(dwId);
}

// The original always calls it (it is not inlined into ~CDxTex).
#pragma auto_inline(off)
// FUNCTION: 0x54f640 ?Release@SDxTexFrame@@QAE_NK_N@Z
bool SDxTexFrame::Release(DWORD dwId, bool bRemove)
{
    CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.Find(dwId);
    if (pcNode == NULL)
        return false;
    SDxFrameUse* pUse = pcNode->m_pcItem;
    if (--pUse->iRefs < 0)
        pUse->iRefs = 0;
    if (pUse->iRefs <= 0)
    {
        if (bRemove && pcNode->m_pcItem->pcTex)
            pcNode->m_pcItem->pcTex->DoRemoveFrames(dwId, false);
        delete pcNode;
        Free550950();
    }
    return true;
}
#pragma auto_inline(on)

// Template code the linker kept from this obj:
// Near miss (1 byte): the original tests rcName's pointer in ebp, before the
// copy to esi; ours tests the copy. The permuter can't parse the template loop.
// FUNCTION: 0x550f60 ?FindUse@SDxTexFrame@@QAEPAUSDxFrameUse@@ABVCStr@@@Z
SDxFrameUse* SDxTexFrame::FindUse(const CStr& rcName)
{
    for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->cName == rcName)
            return pcNode->m_pcItem;
    }
    return NULL;
}

// FUNCTION: 0x550fe0 ?AddNode@?$CLinkIDList@USDxTexFrameRef@@I@@QAEPAV?$CLinkIDNode@USDxTexFrameRef@@I@@XZ
// FUNCTION: 0x551130 ??_G?$CLinkIDNode@USDxTexFrameRef@@I@@UAEPAXI@Z
