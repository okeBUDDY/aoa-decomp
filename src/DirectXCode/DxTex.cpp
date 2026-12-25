// DirectXCode\DxTex.cpp: textures made of frames. Only the small functions
// are here so far.
#define LINKLIST_DEFINE_FIND
#define LINKLIST_DEFINE_ADDID
#include "../AoAClientCode/StdAfx.h"
#include "Dx7Api.hpp"
#include "DxImageInfo.hpp"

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
    m_cUnk2c.Fill(0);
}

// Takes the texture's block with ID uId, or all of them, out of a frame. The
// same as Detach 0x54f4c0, expanded in the destructor (placeholder name).
inline void DetachAll(SDxTexFrame* pcFrame, CDxTex* pcTex, unsigned int uId)
{
    CVarArray<unsigned int> cIds(true);
    for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = pcTex->m_cFrames.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        cIds.Add(pcNode->m_pcItem->m_uId);
    if (uId == 0)
    {
        for (unsigned int i = 0; i < cIds.GetCount(); i++)
            if (pcFrame->IsUsedBy(cIds[i]))
                pcFrame->Release(cIds[i], false);
    }
    else
        pcFrame->Release(uId, false);
}

// FUNCTION: 0x54e4c0 ??_GCDxTex@@UAEPAXI@Z
// FUNCTION: 0x54e4e0 ??1CDxTex@@UAE@XZ
// Near miss: 8 bytes, eax and edx rotated in the loop over the IDs.
CDxTex::~CDxTex()
{
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.m_pcFirstNode;
    while (pcNode != NULL)
    {
        CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNext = pcNode->m_pcNext;
        DetachAll(pcNode->m_pcItem->m_pFrame, this, pcNode->m_pcItem->m_uId);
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
// FUNCTION: 0x550ee0 ?Select@SDxTexFrame@@QAEXK@Z
void SDxTexFrame::Select(DWORD dwStage)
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

// FUNCTION: 0x54e9c0 ?Load@CDxTex@@UAEPAUSDxFrameUse@@PBD_N@Z
// Near miss: 592 bytes, same calls, the exe keeps 0 in ebx and spills &m_cFrames.
SDxFrameUse* CDxTex::Load(const char* pcFile, bool bTiled)
{
    CDxImageMgr* pcMgr = m_pcMgr;
    if (!pcMgr)
        pcMgr = g_pDx7Api->m_pImageMgr;
    DxLog(g_pDx7Api, "Loading.. (%20s)", pcFile);
    SDxImageInfo* psInfo = pcMgr->FindSize(pcFile);
    if (!psInfo)
    {
        g_cLog.Printf("WARNING (CDxTexView::SetTexture) Unable to locate texture data (%s)", pcFile);
        return NULL;
    }
    m_cName = pcFile;
    int iWidth = psInfo->cTgaInfo.GetWidth();
    int iBits = psInfo->cTgaInfo.GetBits();
    int iHeight = psInfo->cTgaInfo.GetHeight();
    if (m_uBitCount == 0)
    {
        if (iBits != 16 && iBits != 24)
        {
            if (iBits != 32)
            {
                g_cLog.Printf("WARNING (CDxTexView::SetTexture) Invalid TGA bit size (%s)", pcFile);
                return NULL;
            }
            SetBits(16, 4);
        }
        else
        {
            SetBits(16, 0);
        }
        m_b3DDevice = false;
    }
    if (!bTiled)
    {
        SetSize(g_sMaxTexSize.lx, g_sMaxTexSize.ly);
    }
    DoRemoveFrames(0, true);
    SDxFrameUse* psUse = Resize(iWidth, iHeight, bTiled ? 1 : 0);
    if (!psUse)
    {
        g_cLog.Printf("WARNING (CDxTexView::SetTexture) Unable to allocated texture block (%s: %d %d)",
                      pcFile, iWidth, iHeight);
        return NULL;
    }
    SDxTexFrame* pcTex = GetFrame(psUse->GetId());
#line 292
    AOA_ASSERT(pcTex);
    CDxSurface* pcSurface = pcTex->m_pcSurface;
    if (psUse->GetRefs() <= 1)
    {
        CDxSurface* pcFill;
        if (pcSurface->GetBitCounts() == 0x565)
        {
            if (!g_cDxTexSurface.m_bLocked)
                g_cDxTexSurface.CreateLike(pcSurface->m_cSurfaceList[pcSurface->m_uCurrent].piDxSurface, 512, 512, 0, 1);
            pcFill = &g_cDxTexSurface;
        }
        else
            pcFill = pcSurface;
        CPoint ptDest(psUse->GetArea().left, psUse->GetArea().top);
        SRect rcAll(0, 0, psInfo->cTgaInfo.GetWidth() - 1, psInfo->cTgaInfo.GetHeight() - 1);
        if (psUse->GetRefs() <= 1)
            pcFill->CopyFromBuffer(psInfo->GetPixels(), iBits, &rcAll, rcAll.GetWidth(), &ptDest);
        if (pcFill != pcSurface)
        {
            CPoint ptFrom(psUse->GetArea().left, psUse->GetArea().top);
            pcFill->Blit(pcSurface, &ptFrom, &psUse->rcArea);
        }
    }
    DxLog(g_pDx7Api, "Load Texture.. (%20s) (%d %d %d) Format(%x) : Tex(%s) Block(%d) Rect(%d %d %d %d)",
          pcFile, iWidth, iHeight, iBits, pcSurface->GetBitCounts(), pcTex->GetName(), psUse->GetId(),
          psUse->GetArea().left, psUse->GetArea().top, psUse->GetArea().right, psUse->GetArea().bottom);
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
    return (RECT*)&pcNode->m_pcItem->m_rc;
}

// FUNCTION: 0x54ed40
RECT* CDxTex::GetTextureRect(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
#line 374
    AOA_ASSERT(pcNode);
    return (RECT*)&pcNode->m_pcItem->m_pFrame->m_pcSurface->m_rcArea;
}

// Fills a RECT from a corner and a size; the original's helper is inlined
// (its name is unknown).
inline void SetRectInline(SRect* prc, int iLeft, int iTop, int iWidth, int iHeight)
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
        if (pcNode->m_pcItem->m_pFrame == pFrame && psDesc->uId == pcNode->m_pcItem->m_uId)
            return;
    }
    if (m_dwCurFrame == 0)
        m_dwCurFrame = psDesc->uId;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNew = m_cFrames.AddNode();
    pcNew->SetNodeID(psDesc->uId);
    SDxTexFrameRef* pRef = pcNew->m_pcItem;
    pRef->m_pFrame = pFrame;
    pRef->m_uId = psDesc->uId;
    pRef->m_rc.SetTopLeft(psDesc->cBlockPos.cx * psDesc->iCellSize, psDesc->cBlockPos.cy * psDesc->iCellSize);
    pRef->m_rc.SetSize(psDesc->cBlockSize.cx * psDesc->iCellSize, psDesc->cBlockSize.cy * psDesc->iCellSize);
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
            if (pRef->m_uId != dwHandle)
                continue;
            if (m_dwCurFrame != dwHandle)
                goto detach;
        }
        m_dwCurFrame = 0;
    detach:
        if (bDetach)
            pRef->m_pFrame->Detach(this, dwHandle, 0);
        pcNode->DeleteNode();
    }
    m_cUnk2c[0] = 0;
}

// FUNCTION: 0x54ee40 ?RemoveFrames@CDxTex@@QAEXK_N@Z
void CDxTex::RemoveFrames(DWORD dwHandle, bool bDetach)
{
    DoRemoveFrames(dwHandle, bDetach);
}

// FUNCTION: 0x54ef80 ??0SDxTexFrame@@QAE@XZ
SDxTexFrame::SDxTexFrame()
{
    m_dwHandle = 0;
    m_pcMgr = NULL;
    m_pcSurface = NULL;
    m_psKind = NULL;
    m_bBumpMap = false;
    m_iCellSize = 16;
}

// FUNCTION: 0x54efc0 ??1SDxTexFrame@@QAE@XZ
// Near miss: 314 bytes, this in edi, and the exe expands DeleteNode in the second list destructor.
SDxTexFrame::~SDxTexFrame()
{
    Free();
}

// FUNCTION: 0x54f1e0 ?Free@SDxTexFrame@@QAEXXZ
void SDxTexFrame::Free()
{
    for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
    {
        SDxFrameUse* psUse = pcNode->m_pcItem;
        if (psUse->pcTex)
            psUse->pcTex->DoRemoveFrames(psUse->uId, false);
    }
    m_cUses.RemoveAll();
    m_cFree.RemoveAll();
    if (m_pcSurface)
    {
        delete m_pcSurface;
        m_pcSurface = NULL;
    }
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

// FUNCTION: 0x54f4c0 ?Detach@SDxTexFrame@@QAEXPAVCDxTex@@K_N@Z
// Near miss: 155 bytes, the ID in ecx, and the exe keeps Remove(-1, -1) a call in the list destructor.
void SDxTexFrame::Detach(CDxTex* pcTex, DWORD dwHandle, bool bRemove)
{
    CVarArray<unsigned int> cIds(true);
    for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = pcTex->m_cFrames.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
        cIds.Add(pcNode->m_pcItem->m_uId);
    if (dwHandle == 0)
    {
        for (unsigned int i = 0; i < cIds.GetCount(); i++)
            if (m_cUses.Find(cIds[i]) != NULL)
                Release(cIds[i], bRemove);
    }
    else
        Release(dwHandle, bRemove);
}

// The next block ID (0x5dede4).
static unsigned int s_uNextBlockId;

// Near miss (3 bytes): the original keeps the pixel height in ebx (the free
// block's register), ours in edx.
// FUNCTION: 0x54f710 ?AllocBlock@SDxTexFrame@@QAEPAUSDxFrameUse@@PAVCDxTex@@ABUSDxBlockReq@@@Z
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

// The asserts' name for the cell size.
#define m_lBlockPixelSize m_iCellSize

// FUNCTION: 0x54fb20 ?Create@SDxTexFrame@@QAE_NHHHHH_NH@Z
bool SDxTexFrame::Create(int lWidth, int lHeight, int iBits, int iAlphaBits, int iArg5, bool b3DDevice, int iArg7)
{
#define g_pcGfx g_pDx7Api
#line 738
    AOA_ASSERT(g_pcGfx);
    CDx3DSurface* pcTarget = &g_pcGfx->m_c3DSurface;
#line 740
    AOA_ASSERT(pcTarget);
    if (m_pcSurface)
    {
        delete m_pcSurface;
        m_pcSurface = NULL;
    }
#line 744
    AOA_ASSERT(g_pcGfx);
    m_pcSurface = new CDxSurface;
#line 746
    AOA_ASSERT(m_pcSurface);
    m_pcSurface->SetName(m_cName.Str());
    DxLog(g_pDx7Api, "(CDxTex::AllocTexture) Creating Texture [%s] ID(%d)", m_cName.Str(), GetTextureID());
    if (iBits != 32 && !iAlphaBits)
        m_pcSurface->SetFormat(lWidth, lHeight, iBits, b3DDevice);
    else
    {
        if (!iAlphaBits)
            iAlphaBits = 8;
        m_pcSurface->SetAlphaFormat(lWidth, lHeight, iAlphaBits, b3DDevice);
    }
    bool bOK = m_pcSurface->Allocate(1, iArg5, iArg7);
    if (!bOK)
        return false;
    m_cFree.RemoveAll();
    m_cUses.RemoveAll();
    SDxFrameUse* psBlock = m_cFree.AddItem(s_uNextBlockId++);
    psBlock->cBlockPos.Set(0, 0);
#line 766
    AOA_ASSERT((lWidth % m_lBlockPixelSize) == 0);
    AOA_ASSERT((lHeight % m_lBlockPixelSize) == 0);
    psBlock->cBlockSize.Set(lWidth / m_iCellSize, lHeight / m_iCellSize);
    psBlock->cPixelSize.Set(lWidth, lHeight);
    psBlock->rcArea.SetPosSize(0, 0, lWidth, lHeight);
    return true;
}

// FUNCTION: 0x54ff70 ?CreateLike@SDxTexFrame@@QAE_NHHPAUIDirectDrawSurface7@@H@Z
bool SDxTexFrame::CreateLike(int lWidth, int lHeight, IDirectDrawSurface7* piLike, int)
{
#line 781
    AOA_ASSERT(g_pcGfx);
    CDx3DSurface* pcTarget = &g_pcGfx->m_c3DSurface;
#line 783
    AOA_ASSERT(pcTarget);
    if (m_pcSurface)
    {
        delete m_pcSurface;
        m_pcSurface = NULL;
    }
#line 787
    AOA_ASSERT(g_pcGfx);
    m_pcSurface = new CDxSurface;
#line 789
    AOA_ASSERT(m_pcSurface);
    m_pcSurface->SetName(m_cName.Str());
    DxLog(g_pDx7Api, "(CDxTex::AllocCompatibleTexture) Creating Texture [%s] ID(%d)", m_cName.Str(), GetTextureID());
    if (!m_pcSurface->CreateLike(piLike, lWidth, lHeight, 1, 0))
        return false;
    m_cFree.RemoveAll();
    m_cUses.RemoveAll();
    SDxFrameUse* psBlock = m_cFree.AddItem(s_uNextBlockId++);
    psBlock->cBlockPos.Set(0, 0);
#line 803
    AOA_ASSERT((lWidth % m_lBlockPixelSize) == 0);
    AOA_ASSERT((lHeight % m_lBlockPixelSize) == 0);
    psBlock->cBlockSize.Set(lWidth / m_iCellSize, lHeight / m_iCellSize);
    psBlock->cPixelSize.Set(lWidth, lHeight);
    psBlock->rcArea.SetPosSize(0, 0, lWidth, lHeight);
    return true;
}

// FUNCTION: 0x550300 ?SetImage@SDxTexFrame@@QAEPAUSDxFrameUse@@PBDHHHHHPAVCDxTex@@@Z
SDxFrameUse* SDxTexFrame::SetImage(const char* szRawData, int iWidth, int iHeight, int iBits, int iArg5, int iArg6, CDxTex* pcTex)
{
#line 856
    AOA_ASSERT(szRawData);
    DxLog(g_pDx7Api, "(CDxTex::CreateContentFromRawData) Creating Texture [%s] ID(%d)", m_cName.Str(), GetTextureID());
    if (m_psKind && m_psKind->m_iKind == 1)
    {
        g_cLog.Printf("Converting to bump map dudv texture.");
        SetBumpMap(true);
    }
    else
    {
        if (m_pcSurface)
        {
            delete m_pcSurface;
            m_pcSurface = NULL;
        }
        m_pcSurface = new CDxSurface;
        m_pcSurface->SetName(m_cName.Str());
        bool bOK = m_pcSurface->CreateFrom(szRawData, iWidth, iHeight, iBits, iArg5, iArg6);
        if (m_cName.Compare("Space4.tga", false) && !bOK && m_pcMgr)
        {
            SDxImageInfo* psInfo = m_pcMgr->FindSize("Space4-2.tga");
            if (!psInfo)
                return NULL;
            SetName("Space4-2.tga");
            iBits = psInfo->cTgaInfo.m_iBits;
            iHeight = psInfo->cTgaInfo.m_iHeight;
            iWidth = psInfo->cTgaInfo.m_iWidth;
            return SetImage(psInfo->m_pcPixels, iWidth, iHeight, iBits, iArg5, iArg6, pcTex);
        }
    }
    m_cFree.RemoveAll();
    m_cUses.RemoveAll();
    SDxFrameUse* psBlock = m_cFree.AddItem(s_uNextBlockId++);
    psBlock->cBlockPos.Set(0, 0);
    int lWidth = m_pcSurface->m_dwSurfWidth;
    int lHeight = m_pcSurface->m_dwSurfHeight;
#line 898
    AOA_ASSERT((lWidth % m_lBlockPixelSize) == 0);
    AOA_ASSERT((lHeight % m_lBlockPixelSize) == 0);
    psBlock->cBlockSize.Set(lWidth / m_iCellSize, lHeight / m_iCellSize);
    psBlock->cPixelSize.Set(lWidth, lHeight);
    psBlock->rcArea.SetPosSize(0, 0, lWidth, lHeight);
    SDxBlockReq sReqBlock;
    FindBlock(lWidth, lHeight, &sReqBlock);
    SDxFrameUse* psUse = AllocBlock(pcTex, sReqBlock);
    if (!psUse)
        DxLog(g_pDx7Api, "ERROR (CDxTex::CreateContentFromRawData) unable to lock texture (%s) ID(%d)", m_cName.Str(), GetTextureID());
    return psUse;
}

// FUNCTION: 0x550780 ?SetBumpMap@SDxTexFrame@@QAEX_N@Z
void SDxTexFrame::SetBumpMap(bool bBumpMap)
{
    SDxImageInfo* psData = m_pcMgr->FindSize(m_cName.Str());
#line 920
    AOA_ASSERT(psData);
    if (bBumpMap == true)
    {
        if (m_bBumpMap || psData->cTgaInfo.GetBits() != 24)
            return;
        if (psData->GetPixels())
        {
            CDxSurface* pcNew = new CDxSurface;
            pcNew->SetName(m_cName.Str());
            int iWidth = psData->cTgaInfo.GetWidth();
            int iHeight = psData->cTgaInfo.GetHeight();
            pcNew->SetBumpMap(iWidth, iHeight);
            if (pcNew->Allocate(1, 0, 0))
            {
                pcNew->FillBumpMap(psData->GetPixels(), iWidth, iHeight, 0);
                if (m_pcSurface)
                {
                    delete m_pcSurface;
                    m_pcSurface = NULL;
                }
                m_pcSurface = pcNew;
                m_bBumpMap = true;
            }
        }
    }
    else
    {
        if (!m_bBumpMap)
            return;
        CDxSurface* pcNew = new CDxSurface;
        pcNew->SetName(m_cName.Str());
        if (pcNew->CreateFrom(psData->m_pcPixels, psData->cTgaInfo.GetWidth(), psData->cTgaInfo.GetHeight(),
                              psData->cTgaInfo.GetBits(), 0, 0))
        {
            if (m_pcSurface)
            {
                delete m_pcSurface;
                m_pcSurface = NULL;
            }
            m_pcSurface = pcNew;
            m_bBumpMap = false;
        }
    }
    if (m_pcMgr)
        m_pcMgr->Unbind(this);
}

// Works out the free blocks again: the rectangles of cells no use covers.
// FUNCTION: 0x550950 ?Free550950@SDxTexFrame@@QAEXXZ
// Near miss: 1180 bytes, same blocks, other registers.
void SDxTexFrame::Free550950()
{
    m_cFree.RemoveAll();
    int iDone = 0;
    int iCols = (int)m_pcSurface->m_dwSurfWidth / m_iCellSize;
    int iRows = (int)m_pcSurface->m_dwSurfHeight / m_iCellSize;
    int iTotal = iRows * iCols;
    // 0 = in use, 1 = free, 2 = free and in a block already
    CVarArray<CVarArray<char> > cGrid;
    cGrid.SetSize(iRows);
    for (unsigned int i = 0; i < cGrid.GetCount(); i++)
    {
        cGrid[i].SetSize(iCols);
        cGrid[i].Fill(1);
    }
    for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
    {
        SDxFrameUse* psUse = pcNode->m_pcItem;
        for (int y = psUse->cBlockPos.cy; y < psUse->cBlockPos.cy + psUse->cBlockSize.cy; y++)
        {
            for (int x = psUse->cBlockPos.cx; x < psUse->cBlockPos.cx + psUse->cBlockSize.cx; x++)
            {
                char& rcCell = cGrid[y][x];
                if (rcCell == 1)
                    iDone++;
                rcCell = 0;
            }
        }
    }
    if (iTotal <= 1)
        return;
    for (unsigned int uRow = 0; uRow < cGrid.GetCount(); uRow++)
    {
        CVarArray<char>& rcRow = cGrid[uRow];
        for (int x = 0; x < (int)rcRow.GetCount(); x++)
        {
            char& rcCell = rcRow[x];
            if (rcCell)
            {
                int iTop = uRow;
                int iWidth = 1;
                int iHeight = 1;
                bool bNew = false;
                if (rcCell == 1)
                    iDone++;
                rcCell = 2;
                int i;
                for (i = x + 1; i < (int)rcRow.GetCount(); i++)
                {
                    char& rcNext = rcRow[i];
                    if (!rcNext)
                        break;
                    iWidth++;
                    if (rcNext == 1)
                    {
                        iDone++;
                        bNew = true;
                    }
                    rcNext = 2;
                }
                int y;
                for (y = uRow + 1; y < (int)cGrid.GetCount(); y++)
                {
                    int iFree = 0;
                    bool bAny = false;
                    for (i = x; i < x + iWidth; i++)
                    {
                        if (!cGrid[y][i])
                            break;
                        iFree++;
                        if (cGrid[y][i] == 1)
                            bAny = true;
                    }
                    if (iFree != iWidth)
                        break;
                    iHeight++;
                    bNew |= bAny;
                    for (i = x; i < x + iWidth; i++)
                    {
                        char& rcNext = cGrid[y][i];
                        if (rcNext == 1)
                            iDone++;
                        rcNext = 2;
                    }
                    if (!bAny)
                        break;
                }
                for (y = uRow - 1; y >= 0; y--)
                {
                    int iFree = 0;
                    bool bAny = false;
                    for (i = x; i < x + iWidth; i++)
                    {
                        if (!cGrid[y][i])
                            break;
                        iFree++;
                        if (cGrid[y][i] == 1)
                            bAny = true;
                    }
                    if (iFree != iWidth)
                        break;
                    iHeight++;
                    iTop--;
                    bNew |= bAny;
                    for (i = x; i < x + iWidth; i++)
                    {
                        char& rcNext = cGrid[y][i];
                        if (rcNext == 1)
                            iDone++;
                        rcNext = 2;
                    }
                    if (!bAny)
                        break;
                }
                if (bNew)
                {
                    SDxFrameUse* psBlock = m_cFree.AddItem(s_uNextBlockId++);
                    psBlock->cBlockPos.Set(x, iTop);
                    psBlock->cBlockSize.Set(iWidth, iHeight);
                }
            }
            if (iDone >= iTotal)
                return;
        }
    }
}

// FUNCTION: 0x550f20 ?Restore@SDxTexFrame@@QAEXXZ
void SDxTexFrame::Restore()
{
    if (!m_pcSurface)
        return;
    m_pcSurface->Reset(false, NULL);
    for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->pcTex)
            pcNode->m_pcItem->pcTex->Unknown3();
    }
}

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
// FUNCTION: 0x551260 ?AddNode@?$CLinkIDList@USDxFrameUse@@I@@QAEPAV?$CLinkIDNode@USDxFrameUse@@I@@ABI@Z
// FUNCTION: 0x551400 ??_G?$CLinkIDNode@USDxFrameUse@@I@@UAEPAXI@Z
// FUNCTION: 0x551530 ??1SDxFrameUse@@QAE@XZ
// FUNCTION: 0x551540 ??0?$CLinkIDNode@USDxFrameUse@@I@@QAE@PAV?$CLinkIDList@USDxFrameUse@@I@@ABI@Z
// FUNCTION: 0x551640 ?Remove@?$CVarArray@V?$CVarArray@D@@@@QAEXJJ@Z
// FUNCTION: 0x5517a0 ?Add@?$CVarArray@V?$CVarArray@D@@@@QAEIIPBV?$CVarArray@D@@@Z
