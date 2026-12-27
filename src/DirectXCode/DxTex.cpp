#line 2 "D:\\dv\\aoa\\Src\\DirectXCode\\DxTex.cpp"
// DirectXCode\DxTex.cpp: textures made of frames. Only the small functions
// are here so far.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "Dx7Api.hpp"
#include "DxImageInfo.hpp"

// Lists of characters copy with memcpy from the start (compare SquadMgr.hpp).
inline CVarArray<char>::CVarArray()
{
    m_uCount = 0;
    m_uFree = 0;
    m_uGrowBy = 2;
    m_pacList = NULL;
    m_bSimpleCopy = true;
}

// A surface this file keeps; what it is for is not known yet (name placeholder).
// at 0x607900; its static init and atexit destructor:
// SYNTHETIC: AOA_2_8_0 0x54e3c0
// $E
// SYNTHETIC: AOA_2_8_0 0x54e3e0
// $E
// GLOBAL: AOA_2_8_0 0x607900
CDxSurface g_cDxTexSurface;

// FUNCTION: AOA_2_8_0 0x54e3f0
// ??0CDxTexView@@QAE@XZ
CDxTexView::CDxTexView()
    : m_cHandles(true)
{
    m_pcMgr = NULL;
    m_dwCurFrame = 0;
    m_uBitCount = 0;
    m_b3DDevice = false;
    m_uAlphaBits = 0;
    m_cSize.Set(0, 0);
    m_pcSurface = NULL;
    m_dwKind = 0;
    m_cHandles.SetSize(4);
    m_cHandles.Fill(0);
}

// Takes the texture's block with ID uId, or all of them, out of a frame. The
// same as Detach 0x54f4c0, expanded in the destructor (placeholder name).
inline void DetachAll(CDxTex* pcFrame, CDxTexView* pcTex, unsigned int uId)
{
    CVarArray<unsigned int> cIds(true);
    for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = pcTex->m_cFrames.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        cIds.Add(pcNode->m_pcItem->m_uId);
    if (uId == 0)
    {
        for (unsigned int i = 0; i < cIds.GetCount(); i++)
            if (pcFrame->IsUsedBy(cIds.GetList()[i]))
                pcFrame->Release(cIds[i], false);
    }
    else
        pcFrame->Release(uId, false);
}

// SYNTHETIC: AOA_2_8_0 0x54e4c0
// ??_GCDxTexView@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x54e4e0
// ??1CDxTexView@@UAE@XZ
CDxTexView::~CDxTexView()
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

// FUNCTION: AOA_2_8_0 0x54e6d0
// ?SetSlot@CDxTexView@@QAEXIK@Z
void CDxTexView::SetSlot(unsigned int idx, DWORD val)
{
    if (idx < m_cHandles.m_uCount)
        m_cHandles.m_pacList[idx] = val;
}

#line 1137
// FUNCTION: AOA_2_8_0 0x54e6f0
// ?Select@CDxTexView@@QAE_NK@Z
bool CDxTexView::Select(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
    if (pcNode)
    {
        CDxTex* pcTex = pcNode->m_pcItem->m_pFrame;
#line 89
        AOA_ASSERT(pcTex);
        pcTex->Select(0);
    }
    else
        pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
    if (m_pcMgr)
    {
        for (unsigned int i = 1; i < m_cHandles.m_uCount; i++)
        {
            CDxTex* pcTex = m_pcMgr->GetTexture(m_cHandles[i], 0);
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

// FUNCTION: AOA_2_8_0 0x54e800
// ?GetFrame@CDxTexView@@QAEPAUCDxTex@@I@Z
CDxTex* CDxTexView::GetFrame(unsigned int uId)
{
    if (uId == 0)
        uId = m_dwCurFrame;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(uId);
    if (pcNode && pcNode->m_pcItem)
        return pcNode->m_pcItem->m_pFrame;
    return 0;
}

// FUNCTION: AOA_2_8_0 0x54e840
// ?SetFormat@CDxTexView@@QAEXII@Z
void CDxTexView::SetFormat(unsigned int uBitCount, unsigned int uAlphaBits)
{
    if (uBitCount == 0 && g_pcGfx->m_bActive)
        uBitCount = g_pcGfx->m_cPrimary.m_uBitCount;
    m_uBitCount = uBitCount;
    m_uAlphaBits = (uBitCount == 32) ? 8 : uAlphaBits;
}

// FUNCTION: AOA_2_8_0 0x54e880
// ?SetSurface@CDxTexView@@QAEXPAVCDxSurface@@@Z
void CDxTexView::SetSurface(CDxSurface* pcSurface)
{
    m_pcSurface = pcSurface;
    if (pcSurface)
    {
        m_uBitCount = pcSurface->m_uBitCount;
        m_uAlphaBits = pcSurface->GetAlphaBits();
    }
}

// FUNCTION: AOA_2_8_0 0x54e8d0
// ?IsCompatible@CDxTexView@@QAE_NPAVCDxSurface@@@Z
bool CDxTexView::IsCompatible(CDxSurface* pcSurface)
{
    if (m_b3DDevice != (bool)((pcSurface->m_cSurfaceList[pcSurface->m_uActiveSurfaceIndex].sDDSD.ddsCaps.dwCaps
                         >> 13) & 1))
        return false;
    unsigned int uAlphaBits = m_uAlphaBits;
    unsigned int uBitCount = m_uBitCount;
    if (uBitCount == 0)
        uBitCount = g_pcGfx->m_cPrimary.m_uBitCount;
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
    bool bAlpha = uAlphaBits == uSurfAlpha;
    bool bBits = uBitCount == pcSurface->m_uBitCount;
    bool bSize = !m_cSize.lx || !m_cSize.ly ||
        ((DWORD)m_cSize.lx == pcSurface->m_dwSurfWidth && (DWORD)m_cSize.ly == pcSurface->m_dwSurfHeight);
    return bBits && bAlpha && bSize && pcSurface->m_dwKind == m_dwKind;
}

#line 465
// FUNCTION: AOA_2_8_0 0x54e9c0
// ?SetTexture@CDxTexView@@UAEPAUSDxFrameUse@@PBD_N@Z
SDxFrameUse* CDxTexView::SetTexture(const char* pcFile, bool bTiled)
{
    CDxImageMgr* pcMgr = m_pcMgr;
    if (!pcMgr)
        pcMgr = g_pcGfx->m_pcImageMgr;
    DxLog(g_pcGfx, "Loading.. (%20s)", pcFile);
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
        switch (iBits)
        {
        case 16:
            SetBits(16, 0);
            m_b3DDevice = false;
            break;
        case 24:
            SetBits(16, 0);
            m_b3DDevice = false;
            break;
        case 32:
            SetBits(16, 4);
            m_b3DDevice = false;
            break;
        default:
                g_cLog.Printf("WARNING (CDxTexView::SetTexture) Invalid TGA bit size (%s)", pcFile);
                return NULL;
        }
    }
    if (!bTiled)
    {
        SetSize(g_cDxSettings.m_sMaxTexSize.lx, g_cDxSettings.m_sMaxTexSize.ly);
    }
    RemoveFrames(0, true);
    SDxFrameUse* psUse = Resize(iWidth, iHeight, bTiled ? 1 : 0);
    if (!psUse)
    {
        g_cLog.Printf("WARNING (CDxTexView::SetTexture) Unable to allocated texture block (%s: %d %d)",
                      pcFile, iWidth, iHeight);
        return NULL;
    }
    CDxTex* pcTex = GetFrame(psUse->GetId());
#line 292
    AOA_ASSERT(pcTex);
    CDxSurface* pcSurface = pcTex->m_pcSurface;
    if (psUse->GetRefs() <= 1)
    {
        CDxSurface* pcFill;
        if (pcSurface->GetBitCounts() == 0x565)
        {
            if (!g_cDxTexSurface.m_bLocked)
                g_cDxTexSurface.CreateLike(pcSurface->m_cSurfaceList[pcSurface->m_uActiveSurfaceIndex].piDxSurface, 512, 512, 0, 1);
            pcFill = &g_cDxTexSurface;
        }
        else
            pcFill = pcSurface;
        CPoint ptDest(psUse->GetArea().left, psUse->GetArea().top);
        SRect rcAll;
        rcAll.SetPosSize(0, 0, psInfo->cTgaInfo.GetWidth(), psInfo->cTgaInfo.GetHeight());
        if (psUse->GetRefs() <= 1)
            pcFill->CopyFromBuffer(psInfo->GetPixels(), iBits, &rcAll, rcAll.GetWidth(), &ptDest);
        if (pcFill != pcSurface)
        {
            CPoint ptFrom(psUse->GetArea().left, psUse->GetArea().top);
            pcFill->Blit(pcSurface, &ptFrom, &psUse->rcArea);
        }
    }
    DxLog(g_pcGfx, "Load Texture.. (%20s) (%d %d %d) Format(%x) : Tex(%s) Block(%d) Rect(%d %d %d %d)",
          pcFile, iWidth, iHeight, iBits, pcSurface->GetBitCounts(), pcTex->GetName(), psUse->uId,
          psUse->GetArea().left, psUse->GetArea().top, psUse->GetArea().right, psUse->GetArea().bottom);
    return psUse;
}

#line 322
// FUNCTION: AOA_2_8_0 0x54ece0
// ?GetFrameRect@CDxTexView@@QAEPAUSRect@@K@Z
SRect* CDxTexView::GetFrameRect(DWORD dwId)
{
    if (dwId == 0)
        dwId = m_dwCurFrame;
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
#line 364
    AOA_ASSERT(pcNode);
    return &pcNode->m_pcItem->m_rc;
}

#line 368
// FUNCTION: AOA_2_8_0 0x54ed40
// ?GetTextureRect@CDxTexView@@QAEPAUSRect@@K@Z
SRect* CDxTexView::GetTextureRect(DWORD dwId)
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
inline void SetRectInline(SRect* prc, int iLeft, int iTop, int iWidth, int iHeight)
{
    prc->left = iLeft;
    prc->top = iTop;
    prc->right = iLeft - 1 + iWidth;
    prc->bottom = iTop - 1 + iHeight;
}

// FUNCTION: AOA_2_8_0 0x54eda0
// ?AddFrame@CDxTexView@@QAEXPAUCDxTex@@PAUSDxFrameUse@@@Z
void CDxTexView::AddFrame(CDxTex* pFrame, SDxFrameUse* psDesc)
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
    m_cHandles[0] = pFrame->m_dwHandle;
}

// FUNCTION: AOA_2_8_0 0x54ee40
// ?RemoveFrames@CDxTexView@@QAEXK_N@Z
void CDxTexView::RemoveFrames(DWORD dwHandle, bool bDetach)
{
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.m_pcFirstNode;
    while (pcNode)
    {
        CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNext = pcNode->m_pcNext;
        SDxTexFrameRef* pRef = pcNode->m_pcItem;
        if (pRef->m_pFrame && (!dwHandle || pRef->m_uId == dwHandle))
        {
            if (!dwHandle || m_dwCurFrame == dwHandle)
                m_dwCurFrame = 0;
            if (bDetach)
                pRef->m_pFrame->Detach(this, dwHandle, 0);
            pcNode->DeleteNode();
        }
        pcNode = pcNext;
    }
    m_cHandles[0] = 0;
}

#line 173
// FUNCTION: AOA_2_8_0 0x54eeb0
// ?Resize@CDxTexView@@QAEPAUSDxFrameUse@@HHH@Z
SDxFrameUse* CDxTexView::Resize(int cx, int cy, int iFlags)
{
    CDxImageMgr* pcMgr = m_pcMgr;
    if (!pcMgr)
        pcMgr = g_pcGfx->m_pcImageMgr;
#line 454
    AOA_ASSERT(pcMgr);
    SDxFrameUse* psUse = pcMgr->Alloc(this, cx, cy, iFlags);
    if (psUse && psUse->uId == m_dwCurFrame)
    {
        CDxTex* pcTex = GetFrame(psUse->uId);
#line 459
        AOA_ASSERT(pcTex);
        OnFrameAlloc(pcTex, psUse);
    }
    return psUse;
}

// FUNCTION: AOA_2_8_0 0x54ef80
// ??0CDxTex@@QAE@XZ
CDxTex::CDxTex()
{
    m_dwHandle = 0;
    m_pcMgr = NULL;
    m_pcSurface = NULL;
    m_psKind = NULL;
    m_bBumpMap = false;
    m_iCellSize = 16;
}

// FUNCTION: AOA_2_8_0 0x54efc0
// ??1CDxTex@@QAE@XZ
CDxTex::~CDxTex()
{
    Free();
}

// FUNCTION: AOA_2_8_0 0x54f1e0
// ?Free@CDxTex@@QAEXXZ
void CDxTex::Free()
{
    for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
    {
        if (pcNode->GetItem()->pcTex)
            pcNode->GetItem()->pcTex->RemoveFrames(pcNode->GetItem()->uId, false);
    }
    m_cUses.RemoveAll();
    m_cFree.RemoveAll();
    if (m_pcSurface)
    {
        delete m_pcSurface;
        m_pcSurface = NULL;
    }
}

#line 478
// FUNCTION: AOA_2_8_0 0x54f3b0
// ?SetMgr@CDxTex@@QAEXPAVCDxImageMgr@@@Z
void CDxTex::SetMgr(CDxImageMgr* pcMgr)
{
#line 509
    AOA_ASSERT(pcMgr);
    AOA_ASSERT(m_pcMgr == NULL);
    m_pcMgr = pcMgr;
}

// FUNCTION: AOA_2_8_0 0x54f420
// ?SetName@CDxTex@@QAEXPBD@Z
void CDxTex::SetName(const char* pcName)
{
    m_cName = pcName;
    if (m_pcSurface)
    {
        CStr cText;
        cText.Format("Texture_%s", pcName ? pcName : "(none)");
        m_pcSurface->SetName(cText);
    }
}

// FUNCTION: AOA_2_8_0 0x54f4c0
// ?Detach@CDxTex@@QAEXPAVCDxTexView@@K_N@Z
void CDxTex::Detach(CDxTexView* pcTex, DWORD dwHandle, bool bRemove)
{
    CSimpleVarArray<unsigned int> cIds;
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

// FUNCTION: AOA_2_8_0 0x54f640
// ?Release@CDxTex@@QAE_NK_N@Z
bool CDxTex::Release(DWORD dwId, bool bRemove)
{
    CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.Find(dwId);
    if (pcNode == NULL)
        return false;
    SDxFrameUse* pUse = pcNode->m_pcItem;
    if (--pUse->iRefs < 0)
        pUse->iRefs = 0;
    if (pUse->iRefs <= 0)
    {
        if (bRemove && pcNode->GetItem()->pcTex)
            pcNode->GetItem()->pcTex->RemoveFrames(dwId, false);
        delete pcNode;
        Free550950();
    }
    return true;
}

// The next block ID (0x5dede4).
// GLOBAL: AOA_2_8_0 0x5dede4
static unsigned int s_uNextBlockId = 1;

#line 546
// FUNCTION: AOA_2_8_0 0x54f710
// ?AllocBlock@CDxTex@@QAEPAUSDxFrameUse@@PAVCDxTexView@@ABUSDxBlockReq@@@Z
SDxFrameUse* CDxTex::AllocBlock(CDxTexView* pcTex, const SDxBlockReq& sReqBlock)
{
    CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cFree.Find(sReqBlock.uId);
    if (pcNode == NULL)
        return NULL;
    SDxFrameUse* psAvailBlock = pcNode->m_pcItem;
    unsigned int uId = s_uNextBlockId++;
    SDxFrameUse* psBlock = m_cUses.AddItem(uId);
    psBlock->cBlockPos = psAvailBlock->cBlockPos;
#line 583
    AOA_ASSERT(sReqBlock.cBlockSize <= psAvailBlock->cBlockSize);
    psBlock->cBlockSize = sReqBlock.cBlockSize;
    psBlock->cPixelSize = sReqBlock.cPixelSize;
    int iCellSize = m_iCellSize;
    psBlock->iCellSize = iCellSize;
    SetRectInline(&psBlock->rcArea, psBlock->cBlockPos.cx * iCellSize,
        psBlock->cBlockPos.cy * iCellSize, sReqBlock.cPixelSize.cx, sReqBlock.cPixelSize.cy);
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

// FUNCTION: AOA_2_8_0 0x54f830
// ?AddUse@CDxTex@@QAEHPAVCDxTexView@@K@Z
int CDxTex::AddUse(CDxTexView* pcTex, DWORD dwId)
{
    SDxFrameUse* psBlock = m_cUses.GetItem(dwId);
    int iRefs = ++psBlock->iRefs;
    pcTex->AddFrame(this, psBlock);
    pcTex->m_pcMgr = m_pcMgr;
    return iRefs;
}

// FUNCTION: AOA_2_8_0 0x54f880
// ?FindBlock@CDxTex@@QAE_NHHPAUSDxBlockReq@@@Z
bool CDxTex::FindBlock(int iWidth, int iHeight, SDxBlockReq* psReq)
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
        bool bFound = false;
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
                bFound = true;
            }
        }
        if (bFound)
            break;
    }
    if (sReqBlock.uId == 0)
        return false;
    *psReq = sReqBlock;
    return true;
}

#line 646
// FUNCTION: AOA_2_8_0 0x54f990
// ?Fits@CDxTex@@QAE_NKHHH@Z
bool CDxTex::Fits(DWORD dwId, int iWidth, int iHeight, int iSlack)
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

// FUNCTION: AOA_2_8_0 0x54fa50
// ?Alloc@CDxTex@@QAEPAUSDxFrameUse@@HHH@Z
SDxFrameUse* CDxTex::Alloc(int iWidth, int iHeight, int)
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

// FUNCTION: AOA_2_8_0 0x54fab0
// ?FreeUse@CDxTex@@QAEXK@Z
void CDxTex::FreeUse(DWORD dwId)
{
    CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.Find(dwId);
    if (pcNode)
    {
        delete pcNode;
        Free550950();
    }
}

// FUNCTION: AOA_2_8_0 0x54faf0
// ?GetUse@CDxTex@@QAEPAUSDxFrameUse@@K@Z
SDxFrameUse* CDxTex::GetUse(DWORD dwId)
{
    return m_cUses.GetItem(dwId);
}

// The asserts' name for the cell size.
#define m_lBlockPixelSize m_iCellSize

#line 758
// FUNCTION: AOA_2_8_0 0x54fb20
// ?AllocTexture@CDxTex@@QAE_NHHHH_N00@Z
bool CDxTex::AllocTexture(int lWidth, int lHeight, int iBits, int iAlphaBits, bool bSystem, bool b3DDevice, bool bArg7)
{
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
    DxLog(g_pcGfx, "(CDxTex::AllocTexture) Creating Texture [%s] ID(%d)", m_cName.Str(), GetTextureID());
    if (iBits != 32 && !iAlphaBits)
        m_pcSurface->SetFormat(lWidth, lHeight, iBits, b3DDevice);
    else
    {
        if (!iAlphaBits)
            iAlphaBits = 8;
        m_pcSurface->SetAlphaFormat(lWidth, lHeight, iAlphaBits, b3DDevice);
    }
    bool bOK = m_pcSurface->Allocate(1, bSystem, bArg7);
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

#line 774
// FUNCTION: AOA_2_8_0 0x54ff70
// ?AllocCompatibleTexture@CDxTex@@QAE_NHHPAUIDirectDrawSurface7@@H@Z
bool CDxTex::AllocCompatibleTexture(int lWidth, int lHeight, IDirectDrawSurface7* piLike, int)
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
    DxLog(g_pcGfx, "(CDxTex::AllocCompatibleTexture) Creating Texture [%s] ID(%d)", m_cName.Str(), GetTextureID());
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

#line 811
// FUNCTION: AOA_2_8_0 0x550300
// ?CreateContentFromRawData@CDxTex@@QAEPAUSDxFrameUse@@PBDHHH_N1PAVCDxTexView@@@Z
SDxFrameUse* CDxTex::CreateContentFromRawData(const char* szRawData, int iWidth, int iHeight, int iBits, bool bSystem, bool b3DDevice, CDxTexView* pcTex)
{
#line 856
    AOA_ASSERT(szRawData);
    DxLog(g_pcGfx, "(CDxTex::CreateContentFromRawData) Creating Texture [%s] ID(%d)", m_cName.Str(), GetTextureID());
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
        bool bOK = m_pcSurface->CreateFrom(szRawData, iWidth, iHeight, iBits, bSystem, b3DDevice);
        if (m_cName.Compare("Space4.tga", false) && !bOK && m_pcMgr)
        {
            SDxImageInfo* psInfo = m_pcMgr->FindSize("Space4-2.tga");
            if (!psInfo)
                return NULL;
            SetName("Space4-2.tga");
            iBits = psInfo->cTgaInfo.m_iBits;
            iHeight = psInfo->cTgaInfo.m_iHeight;
            iWidth = psInfo->cTgaInfo.m_iWidth;
            return CreateContentFromRawData(psInfo->m_pcPixels, iWidth, iHeight, iBits, bSystem, b3DDevice, pcTex);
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
        DxLog(g_pcGfx, "ERROR (CDxTex::CreateContentFromRawData) unable to lock texture (%s) ID(%d)", m_cName.Str(), GetTextureID());
    return psUse;
}

#line 911
// FUNCTION: AOA_2_8_0 0x550780
// ?SetBumpMap@CDxTex@@QAEX_N@Z
void CDxTex::SetBumpMap(bool bBumpMap)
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
// FUNCTION: AOA_2_8_0 0x550950
// ?Free550950@CDxTex@@QAEXXZ
void CDxTex::Free550950()
{
    m_cFree.RemoveAll();
    int iDone = 0;
    int iCols = (int)m_pcSurface->m_dwSurfWidth / m_iCellSize;
    int iRows = (int)m_pcSurface->m_dwSurfHeight / m_iCellSize;
    int iTotal = iRows * iCols;
    // 0 = in use, 1 = free, 2 = free and in a block already
    CVarArray<CVarArray<char> > cGrid;
    cGrid.SetSize(iRows);
    cGrid.SetSimpleCopy(true);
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
            CVarArray<char>& rcLine = cGrid[y];
            for (int x = psUse->cBlockPos.cx; x < psUse->cBlockPos.cx + psUse->cBlockSize.cx; x++)
            {
                if (rcLine[x] == 1)
                    iDone++;
                rcLine[x] = 0;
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
            CPoint ptTop(x, uRow);
            if (rcRow[x])
            {
                bool bNew = false;
                int iWidth = 1;
                if (rcRow[x] == 1)
                    iDone++;
                rcRow[x] = 2;
                int i;
                for (i = x + 1; i < (int)rcRow.GetCount(); i++)
                {
                    if (!rcRow[i])
                        break;
                    iWidth++;
                    if (rcRow[i] == 1)
                    {
                        iDone++;
                        bNew = true;
                    }
                    rcRow[i] = 2;
                }
                int iHeight = 1;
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
                    bNew |= bAny;
                    iHeight++;
                    CVarArray<char>& rcMark = cGrid[y];
                    for (i = x; i < x + iWidth; i++)
                    {
                        if (rcMark[i] == 1)
                            iDone++;
                        rcMark[i] = 2;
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
                    bNew |= bAny;
                    iHeight++;
                    ptTop.y--;
                    CVarArray<char>& rcMark = cGrid[y];
                    for (i = x; i < x + iWidth; i++)
                    {
                        if (rcMark[i] == 1)
                            iDone++;
                        rcMark[i] = 2;
                    }
                    if (!bAny)
                        break;
                }
                if (bNew)
                {
                    SDxFrameUse* psBlock = m_cFree.AddItem(s_uNextBlockId++);
                    psBlock->cBlockPos.Set(ptTop.x, ptTop.y);
                    psBlock->cBlockSize.Set(iWidth, iHeight);
                }
            }
            if (iDone >= iTotal)
                return;
        }
    }
}

#line 69
// Defined further down in the original file (its assert is at line 1133).
// FUNCTION: AOA_2_8_0 0x550ee0
// ?Select@CDxTex@@QAEXK@Z
void CDxTex::Select(DWORD dwStage)
{
#line 1133
    AOA_ASSERT(m_pcMgr);
    m_pcMgr->Bind(this, dwStage);
}

// FUNCTION: AOA_2_8_0 0x550f20
// ?Restore@CDxTex@@QAEXXZ
void CDxTex::Restore()
{
    if (!m_pcSurface)
        return;
    m_pcSurface->Reset(false, NULL);
    for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->pcTex)
            pcNode->m_pcItem->pcTex->OnRestore();
    }
}

// Template code the linker kept from this obj:
// FUNCTION: AOA_2_8_0 0x550f60
// ?FindUse@CDxTex@@QAEPAUSDxFrameUse@@ABVCStr@@@Z
SDxFrameUse* CDxTex::FindUse(const CStr& rcName)
{
    for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->cName == rcName)
            return pcNode->m_pcItem;
    }
    return NULL;
}

// TEMPLATE: AOA_2_8_0 0x550fe0
// ?AddNode@?$CLinkIDList@USDxTexFrameRef@@I@@QAEPAV?$CLinkIDNode@USDxTexFrameRef@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x551130
// ??_G?$CLinkIDNode@USDxTexFrameRef@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f590
// class CLinkIDNode<SDxTexFrameRef, unsigned int>
// TEMPLATE: AOA_2_8_0 0x551260
// ?AddNode@?$CLinkIDList@USDxFrameUse@@I@@QAEPAV?$CLinkIDNode@USDxFrameUse@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x551400
// ??_G?$CLinkIDNode@USDxFrameUse@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f598
// class CLinkIDNode<SDxFrameUse, unsigned int>
// FUNCTION: AOA_2_8_0 0x551530
// ??1SDxFrameUse@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x551540
// ??0?$CLinkIDNode@USDxFrameUse@@I@@QAE@PAV?$CLinkIDList@USDxFrameUse@@I@@ABI@Z
// TEMPLATE: AOA_2_8_0 0x551640
// ?Remove@?$CVarArray@V?$CVarArray@D@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x5517a0
// ?Add@?$CVarArray@V?$CVarArray@D@@@@QAEIIPBV?$CVarArray@D@@@Z
