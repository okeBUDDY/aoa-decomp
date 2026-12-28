// DirectXCode\DxTex.cpp: textures that smaller pictures
// share, each in a frame of its own.
#include "Dx7Api.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete can't throw
#endif
#include "DxImageInfo.hpp"
#include "GfxMat.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 11 "D:\\dv\\aoa\\Src\\DirectXCode\\DxTex.cpp"

#define MAX_STAGES 4u
#define SCRATCH_SIZE 512, 512
#define DEFAULT_CELL_SIZE 16
#define LARGE_BACKGROUND_SIZE 512
#define ALPHA_BITS_4444 4u
#define DDSCAPS_3DDEVICE_BIT 13  // the place of DDSCAPS_3DDEVICE
// what CDxTex::FindFreeBlocks notes for each cell of a texture
#define CELL_IN_USE 0
#define CELL_FREE 1
#define CELL_IN_BLOCK 2  // free, and in a free block already

// Lists of characters copy with memcpy from the start (compare SquadMgr.hpp).
inline CVarArray<char>::CVarArray() {
  m_uCount = 0u;
  m_uFree = 0u;
  m_uGrowBy = 2u;
  m_pacList = NULL;
  m_bSimpleCopy = true;
}

// Pictures for textures with 5, 6 and 5 bits per color are drawn on this one
// first and copied from there. Its static init and atexit destructor:
// SYNTHETIC: AOA_2_8_0 0x54E3C0
// $E
// SYNTHETIC: AOA_2_8_0 0x54E3E0
// $E
// SYNTHETIC: AOA_2_9_2 0x562570
// $E
// SYNTHETIC: AOA_2_9_2 0x562580
// $E
// GLOBAL: AOA_2_8_0 0x607900
CDxSurface g_cDxTexSurface;

// FUNCTION: AOA_2_8_0 0x54E3F0
// ??0CDxTexView@@QAE@XZ
CDxTexView::CDxTexView() : m_cHandles(true) {
  m_pcMgr = NULL;
  m_dwCurFrame = 0u;
  m_uBitCount = 0u;
  m_b3DDevice = false;
  m_uAlphaBits = 0u;
  m_cSize.Set(0, 0);
  m_pcSurface = NULL;
  m_dwKind = DXPAGE_PICTURE;
  m_cHandles.SetSize(MAX_STAGES);
  m_cHandles.Fill(0u);
}

#if AOA_VERSION < AOA_2_9_2
// Takes the texture's block with ID uId, or all of them, out of a frame. The
// same as Detach 0x54F4C0, expanded in the destructor.
inline void DetachAll(CDxTex* pcFrame, CDxTexView* pcTex, unsigned int uId) {
  CVarArray<unsigned int> cIds(true);
  for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode =
           pcTex->m_cFrames.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    cIds.Add(pcNode->m_pcItem->m_uId);
  if (uId == 0u) {
    for (unsigned int i = 0u; i < cIds.GetCount(); i++)
      if (pcFrame->IsUsedBy(cIds.GetList()[i]))
        pcFrame->Release(cIds[i], false);
  } else
    pcFrame->Release(uId, false);
}
#endif

// SYNTHETIC: AOA_2_8_0 0x54E4C0
// ??_GCDxTexView@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x54E4E0
// ??1CDxTexView@@UAE@XZ
CDxTexView::~CDxTexView() {
  CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.m_pcFirstNode;
  while (pcNode != NULL) {
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNext = pcNode->m_pcNext;
#if AOA_VERSION >= AOA_2_9_2
    SDxTexFrameRef* pRef = pcNode->m_pcItem;
    pRef->m_pcFrame->Detach(this, pRef->m_uId, false);
#else
    DetachAll(pcNode->m_pcItem->m_pcFrame, this, pcNode->m_pcItem->m_uId);
#endif
    delete pcNode;
    pcNode = pcNext;
  }
}

// FUNCTION: AOA_2_8_0 0x54E6D0
// ?SetSlot@CDxTexView@@QAEXIK@Z
void CDxTexView::SetSlot(unsigned int uSlot, DWORD dwHandle) {
  if (uSlot < m_cHandles.m_uCount) m_cHandles.m_pacList[uSlot] = dwHandle;
}

// FUNCTION: AOA_2_8_0 0x54E6F0
// ?Select@CDxTexView@@QAE_NK@Z
bool CDxTexView::Select(DWORD dwId) {
  if (dwId == 0u) dwId = m_dwCurFrame;
  CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
  CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
  if (pcNode) {
    CDxTex* pcTex = pcNode->m_pcItem->m_pcFrame;
#line 89
    AOA_ASSERT(pcTex);
    pcTex->Select(0u);
  } else
    pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_DISABLE);
  if (m_pcMgr) {
    for (unsigned int i = 1u; i < m_cHandles.m_uCount; i++) {
      CDxTex* pcTex = m_pcMgr->GetTexture(m_cHandles[i], 0);
      if (!pcTex) {
        pcStages->Set(i, D3DTSS_COLOROP, D3DTOP_DISABLE);
        break;
      }
      m_pcMgr->Bind(pcTex, i);
    }
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x54E800
// ?GetFrame@CDxTexView@@QAEPAUCDxTex@@I@Z
CDxTex* CDxTexView::GetFrame(unsigned int uId) {
  if (uId == 0u) uId = m_dwCurFrame;
  CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(uId);
  if (pcNode && pcNode->m_pcItem) return pcNode->m_pcItem->m_pcFrame;
  return 0;
}

// FUNCTION: AOA_2_8_0 0x54E840
// ?SetFormat@CDxTexView@@QAEXII@Z
void CDxTexView::SetFormat(unsigned int uBitCount, unsigned int uAlphaBits) {
  if (uBitCount == 0u && g_pcGfx->m_bActive)
    uBitCount = g_pcGfx->m_cPrimary.m_uBitCount;
  m_uBitCount = uBitCount;
  m_uAlphaBits = (uBitCount == ALPHA_COLOR_BITS) ? FULL_ALPHA_BITS : uAlphaBits;
}

// FUNCTION: AOA_2_8_0 0x54E880
// ?SetSurface@CDxTexView@@QAEXPAVCDxSurface@@@Z
void CDxTexView::SetSurface(CDxSurface* pcSurface) {
  m_pcSurface = pcSurface;
  if (pcSurface) {
    m_uBitCount = pcSurface->m_uBitCount;
    m_uAlphaBits = pcSurface->GetAlphaBits();
  }
}

// FUNCTION: AOA_2_8_0 0x54E8D0
// ?IsCompatible@CDxTexView@@QAE_NPAVCDxSurface@@@Z
bool CDxTexView::IsCompatible(CDxSurface* pcSurface) {
  if (m_b3DDevice !=
      (bool)((pcSurface->m_cSurfaceList[pcSurface->m_uActiveSurfaceIndex]
                  .sDDSD.ddsCaps.dwCaps >>
              DDSCAPS_3DDEVICE_BIT) &
             1u))
    return false;
  unsigned int uAlphaBits = m_uAlphaBits;
  unsigned int uBitCount = m_uBitCount;
  if (uBitCount == 0u) uBitCount = g_pcGfx->m_cPrimary.m_uBitCount;
  if (uBitCount == ALPHA_COLOR_BITS) {
    if (uAlphaBits == 0u) uAlphaBits = FULL_ALPHA_BITS;
  } else if (uAlphaBits == 0u)
    goto check;
  if (uAlphaBits > g_cDxSettings.m_uMaxAlphaBits) {
    uAlphaBits = g_cDxSettings.m_uMaxAlphaBits;
    if (uAlphaBits < FULL_ALPHA_BITS) uBitCount = HIGH_COLOR_BITS;
  }
check:
  unsigned int uSurfAlpha = pcSurface->GetAlphaBits();
  bool bAlpha = uAlphaBits == uSurfAlpha;
  bool bBits = uBitCount == pcSurface->m_uBitCount;
  bool bSize = !m_cSize.lx || !m_cSize.ly ||
               ((DWORD)m_cSize.lx == pcSurface->m_dwSurfWidth &&
                (DWORD)m_cSize.ly == pcSurface->m_dwSurfHeight);
  return bBits && bAlpha && bSize && pcSurface->m_dwKind == m_dwKind;
}

// FUNCTION: AOA_2_8_0 0x54E9C0
// ?SetTexture@CDxTexView@@UAEPAUSDxFrameUse@@PBD_N@Z
SDxFrameUse* CDxTexView::SetTexture(const char* pcFile, bool bTiled) {
  CDxImageMgr* pcMgr = m_pcMgr;
  if (!pcMgr) pcMgr = g_pcGfx->m_pcImageMgr;
  DxLog(g_pcGfx, "Loading.. (%20s)", pcFile);
  SDxImageInfo* psInfo = pcMgr->GetImageInfo(pcFile);
  if (!psInfo) {
    g_cLog.Printf(
        "WARNING (CDxTexView::SetTexture) Unable to locate texture data (%s)",
        pcFile);
    return NULL;
  }
  m_cName = pcFile;
  // 16 bits for each pixel, with transparency only if the file has it
  int iBits = psInfo->cTgaInfo.GetBits();
  int iWidth = psInfo->cTgaInfo.GetWidth();
  int iHeight = psInfo->cTgaInfo.GetHeight();
  if (m_uBitCount == 0u) {
    switch (iBits) {
      case HIGH_COLOR_BITS:
        SetBits(HIGH_COLOR_BITS, 0u);
        m_b3DDevice = false;
        break;
      case TRUE_COLOR_BITS:
        SetBits(HIGH_COLOR_BITS, 0u);
        m_b3DDevice = false;
        break;
      case ALPHA_COLOR_BITS:
        SetBits(HIGH_COLOR_BITS, ALPHA_BITS_4444);
        m_b3DDevice = false;
        break;
      default:
        g_cLog.Printf(
            "WARNING (CDxTexView::SetTexture) Invalid TGA bit size (%s)",
            pcFile);
        return NULL;
    }
  }
  // a tiled one needs a texture of its own, others can share one
  if (!bTiled) {
    SetSize(g_cDxSettings.m_sMaxTexSize.lx, g_cDxSettings.m_sMaxTexSize.ly);
  }
  RemoveFrames(0u, true);
  SDxFrameUse* psUse = Resize(iWidth, iHeight, bTiled ? 1 : 0);
  if (!psUse) {
    g_cLog.Printf(
        "WARNING (CDxTexView::SetTexture) Unable to allocated texture block "
        "(%s: %d %d)",
        pcFile, iWidth, iHeight);
    return NULL;
  }
  // copy the pixels, unless they are in the texture already
  CDxTex* pcTex = GetFrame(psUse->GetId());
#line 292
  AOA_ASSERT(pcTex);
  CDxSurface* pcSurface = pcTex->m_pcSurface;
  if (psUse->GetRefs() <= 1) {
    CDxSurface* pcFill;
    if (pcSurface->GetBitCounts() == BITCOUNTS_565) {
      if (!g_cDxTexSurface.m_bAllocated)
        g_cDxTexSurface.CreateLike(
            pcSurface->m_cSurfaceList[pcSurface->m_uActiveSurfaceIndex]
                .piDxSurface,
            SCRATCH_SIZE, 0, 1);
      pcFill = &g_cDxTexSurface;
    } else
      pcFill = pcSurface;
    CPoint ptDest(psUse->GetArea().left, psUse->GetArea().top);
    SRect rcAll;
    rcAll.SetPosSize(0, 0, psInfo->cTgaInfo.GetWidth(),
                     psInfo->cTgaInfo.GetHeight());
    if (psUse->GetRefs() <= 1)
      pcFill->CopyFromBuffer(psInfo->GetPixels(), iBits, &rcAll,
                             rcAll.GetWidth(), &ptDest);
    if (pcFill != pcSurface) {
      CPoint ptFrom(psUse->GetArea().left, psUse->GetArea().top);
      pcFill->Blit(pcSurface, &ptFrom, &psUse->rcArea);
    }
  }
  DxLog(g_pcGfx,
        "Load Texture.. (%20s) (%d %d %d) Format(%x) : Tex(%s) Block(%d) "
        "Rect(%d %d %d %d)",
        pcFile, iWidth, iHeight, iBits, pcSurface->GetBitCounts(),
        pcTex->GetName(), psUse->uId, psUse->GetArea().left,
        psUse->GetArea().top, psUse->GetArea().right, psUse->GetArea().bottom);
  return psUse;
}

// FUNCTION: AOA_2_8_0 0x54ECE0
// ?GetFrameRect@CDxTexView@@QAEPAUSRect@@K@Z
SRect* CDxTexView::GetFrameRect(DWORD dwId) {
  if (dwId == 0u) dwId = m_dwCurFrame;
  CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
#line 364
  AOA_ASSERT(pcNode);
  return &pcNode->m_pcItem->m_rc;
}

// FUNCTION: AOA_2_8_0 0x54ED40
// ?GetTextureRect@CDxTexView@@QAEPAUSRect@@K@Z
SRect* CDxTexView::GetTextureRect(DWORD dwId) {
  if (dwId == 0u) dwId = m_dwCurFrame;
  CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.Find(dwId);
#line 374
  AOA_ASSERT(pcNode);
  return &pcNode->m_pcItem->m_pcFrame->m_pcSurface->m_rcArea;
}

// Fills a RECT from a corner and a size; the original's helper is inlined
// (its name is unknown).
inline void SetRectInline(SRect* prc, int iLeft, int iTop, int iWidth,
                          int iHeight) {
  prc->left = iLeft;
  prc->top = iTop;
  prc->right = iLeft - 1 + iWidth;
  prc->bottom = iTop - 1 + iHeight;
}

// FUNCTION: AOA_2_8_0 0x54EDA0
// ?AddFrame@CDxTexView@@QAEXPAUCDxTex@@PAUSDxFrameUse@@@Z
void CDxTexView::AddFrame(CDxTex* pFrame, SDxFrameUse* psDesc) {
  for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode =
           m_cFrames.m_pcFirstNode;
       pcNode != NULL; pcNode = pcNode->m_pcNext) {
    if (pcNode->m_pcItem->m_pcFrame == pFrame &&
        psDesc->uId == pcNode->m_pcItem->m_uId)
      return;
  }
  if (m_dwCurFrame == 0u) m_dwCurFrame = psDesc->uId;
  CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNew = m_cFrames.AddNode();
  pcNew->SetNodeID(psDesc->uId);
  SDxTexFrameRef* pRef = pcNew->m_pcItem;
  pRef->m_pcFrame = pFrame;
  pRef->m_uId = psDesc->uId;
  pRef->m_rc.SetOrigin(psDesc->cBlockPos.cx * psDesc->iCellSize,
                       psDesc->cBlockPos.cy * psDesc->iCellSize);
  pRef->m_rc.SetSize(psDesc->cBlockSize.cx * psDesc->iCellSize,
                     psDesc->cBlockSize.cy * psDesc->iCellSize);
  m_cHandles[0u] = pFrame->m_dwHandle;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x562DC0
// ?GetFrameIds@CDxTexView@@QAEXAAV?$CVarArray@I@@@Z
void CDxTexView::GetFrameIds(CVarArray<unsigned int>& rcIds) {
  for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode =
           m_cFrames.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    rcIds.Add(pcNode->m_pcItem->m_uId);
}

#endif
// FUNCTION: AOA_2_8_0 0x54EE40
// ?RemoveFrames@CDxTexView@@QAEXK_N@Z
void CDxTexView::RemoveFrames(DWORD dwHandle, bool bDetach) {
  CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode = m_cFrames.m_pcFirstNode;
  while (pcNode) {
    CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNext = pcNode->m_pcNext;
    SDxTexFrameRef* pRef = pcNode->m_pcItem;
    if (pRef->m_pcFrame && (!dwHandle || pRef->m_uId == dwHandle)) {
      if (!dwHandle || m_dwCurFrame == dwHandle) m_dwCurFrame = 0u;
      if (bDetach) pRef->m_pcFrame->Detach(this, dwHandle, false);
      pcNode->DeleteNode();
    }
    pcNode = pcNext;
  }
  m_cHandles[0u] = 0u;
}

// FUNCTION: AOA_2_8_0 0x54EEB0
// ?Resize@CDxTexView@@QAEPAUSDxFrameUse@@HHH@Z
SDxFrameUse* CDxTexView::Resize(int cx, int cy, int iFlags) {
  CDxImageMgr* pcMgr = m_pcMgr;
  if (!pcMgr) pcMgr = g_pcGfx->m_pcImageMgr;
#line 454
  AOA_ASSERT(pcMgr);
  SDxFrameUse* psUse = pcMgr->Alloc(this, cx, cy, iFlags);
  if (psUse && psUse->uId == m_dwCurFrame) {
    CDxTex* pcTex = GetFrame(psUse->uId);
#line 459
    AOA_ASSERT(pcTex);
    OnFrameAlloc(pcTex, psUse);
  }
  return psUse;
}

// FUNCTION: AOA_2_8_0 0x54EF80
// ??0CDxTex@@QAE@XZ
CDxTex::CDxTex() {
  m_dwHandle = 0u;
  m_pcMgr = NULL;
  m_pcSurface = NULL;
  m_pcTexMat = NULL;
  m_bBumpMap = false;
  m_iCellSize = DEFAULT_CELL_SIZE;
}

// FUNCTION: AOA_2_8_0 0x54EFC0
// ??1CDxTex@@QAE@XZ
CDxTex::~CDxTex() { Free(); }

// FUNCTION: AOA_2_8_0 0x54F1E0
// ?Free@CDxTex@@QAEXXZ
void CDxTex::Free() {
  for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->GetItem()->pcTex)
      pcNode->GetItem()->pcTex->RemoveFrames(pcNode->GetItem()->uId, false);
  }
  m_cUses.RemoveAll();
  m_cFree.RemoveAll();
  SAFE_DELETE(m_pcSurface);
}

// FUNCTION: AOA_2_8_0 0x54F3B0
// ?SetMgr@CDxTex@@QAEXPAVCDxImageMgr@@@Z
void CDxTex::SetMgr(CDxImageMgr* pcMgr) {
#line 509
  AOA_ASSERT(pcMgr);
  AOA_ASSERT(m_pcMgr == NULL);
  m_pcMgr = pcMgr;
}

// FUNCTION: AOA_2_8_0 0x54F420
// ?SetName@CDxTex@@QAEXPBD@Z
void CDxTex::SetName(const char* pcName) {
  m_cName = pcName;
  if (m_pcSurface) {
    CStr cText;
    cText.Format("Texture_%s", pcName ? pcName : "(none)");
    m_pcSurface->SetName(cText);
  }
}

// FUNCTION: AOA_2_8_0 0x54F4C0
// ?Detach@CDxTex@@QAEXPAVCDxTexView@@K_N@Z
void CDxTex::Detach(CDxTexView* pcTex, DWORD dwHandle, bool bRemove) {
  CSimpleVarArray<unsigned int> cIds;
#if AOA_VERSION >= AOA_2_9_2
  pcTex->GetFrameIds(cIds);
#else
  for (CLinkIDNode<SDxTexFrameRef, unsigned int>* pcNode =
           pcTex->m_cFrames.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    cIds.Add(pcNode->m_pcItem->m_uId);
#endif
  if (dwHandle == 0u) {
    for (unsigned int i = 0u; i < cIds.GetCount(); i++)
      if (m_cUses.Find(cIds[i]) != NULL) Release(cIds[i], bRemove);
  } else
    Release(dwHandle, bRemove);
}

// FUNCTION: AOA_2_8_0 0x54F640
// ?Release@CDxTex@@QAE_NK_N@Z
bool CDxTex::Release(DWORD dwId, bool bRemove) {
  CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.Find(dwId);
  if (pcNode == NULL) return false;
  SDxFrameUse* pUse = pcNode->m_pcItem;
  if (--pUse->iRefs < 0) pUse->iRefs = 0;
  if (pUse->iRefs <= 0) {
    if (bRemove && pcNode->GetItem()->pcTex)
      pcNode->GetItem()->pcTex->RemoveFrames(dwId, false);
    delete pcNode;
    FindFreeBlocks();
  }
  return true;
}

// The next block ID (0x5DEDE4).
// GLOBAL: AOA_2_8_0 0x5DEDE4
static unsigned int s_uNextBlockId = 1u;

// Takes the place that FindBlock found, and gives it to pcTex if there is one.
// FUNCTION: AOA_2_8_0 0x54F710
// ?AllocBlock@CDxTex@@QAEPAUSDxFrameUse@@PAVCDxTexView@@ABUSDxBlockReq@@@Z
// FUNCTION: AOA_2_9_2 0x563290
// ?AllocBlock@CDxTex@@QAEPAUSDxFrameUse@@PAVCDxTexView@@ABUSDxBlockReq@@PBD@Z
#if AOA_VERSION >= AOA_2_9_2
SDxFrameUse* CDxTex::AllocBlock(CDxTexView* pcTex, const SDxBlockReq& sReqBlock,
                                const char* pcOwnerName) {
#else
SDxFrameUse* CDxTex::AllocBlock(CDxTexView* pcTex,
                                const SDxBlockReq& sReqBlock) {
#endif
  CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cFree.Find(sReqBlock.uId);
  if (pcNode == NULL) return NULL;
  SDxFrameUse* psAvailBlock = pcNode->m_pcItem;
  unsigned int uId = s_uNextBlockId++;
  SDxFrameUse* psBlock = m_cUses.AddItem(uId);
#if AOA_VERSION >= AOA_2_9_2
  psBlock->cOwnerName = pcOwnerName;
#endif
  psBlock->cBlockPos = psAvailBlock->cBlockPos;
#line 583
  AOA_ASSERT(sReqBlock.cBlockSize <= psAvailBlock->cBlockSize);
  psBlock->cBlockSize = sReqBlock.cBlockSize;
  psBlock->cPixelSize = sReqBlock.cPixelSize;
  int iCellSize = m_iCellSize;
  psBlock->iCellSize = iCellSize;
  SetRectInline(&psBlock->rcArea, psBlock->cBlockPos.cx * iCellSize,
                psBlock->cBlockPos.cy * iCellSize, sReqBlock.cPixelSize.cx,
                sReqBlock.cPixelSize.cy);
  psBlock->pcTex = pcTex;
#if AOA_VERSION >= AOA_2_9_2
  psBlock->pcFrame = this;
#endif
  if (pcTex) {
    pcTex->AddFrame(this, psBlock);
    pcTex->m_pcMgr = m_pcMgr;
    psBlock->cName = pcTex->m_cName;
  }
  FindFreeBlocks();
  return psBlock;
}

// FUNCTION: AOA_2_8_0 0x54F830
// ?AddUse@CDxTex@@QAEHPAVCDxTexView@@K@Z
int CDxTex::AddUse(CDxTexView* pcTex, DWORD dwId) {
  SDxFrameUse* psBlock = m_cUses.GetItem(dwId);
  int iRefs = ++psBlock->iRefs;
  pcTex->AddFrame(this, psBlock);
  pcTex->m_pcMgr = m_pcMgr;
  return iRefs;
}

// FUNCTION: AOA_2_8_0 0x54F880
// ?FindBlock@CDxTex@@QAE_NHHPAUSDxBlockReq@@@Z
bool CDxTex::FindBlock(int iWidth, int iHeight, SDxBlockReq* psReq) {
  if (m_cFree.m_uNodeCount == 0u) return false;
  SDxBlockReq sReqBlock;
  psReq->uId = 0u;
  sReqBlock.cPixelSize.cx = iWidth;
  sReqBlock.cPixelSize.cy = iHeight;
  for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cFree.m_pcFirstNode;
       pcNode != NULL; pcNode = pcNode->m_pcNext) {
    bool bFound = false;
    int iCellsX = (m_iCellSize - 1 + iWidth) / m_iCellSize;
    int iCellsY = (m_iCellSize - 1 + iHeight) / m_iCellSize;
    SDxFrameUse* psAvailBlock = pcNode->m_pcItem;
    if (iCellsX <= psAvailBlock->cBlockSize.cx &&
        iCellsY <= psAvailBlock->cBlockSize.cy) {
      float fFitX = (float)(psAvailBlock->cBlockSize.cx * m_iCellSize) / iWidth;
      float fFitY =
          (float)(psAvailBlock->cBlockSize.cy * m_iCellSize) / iHeight;
      float fFit = fFitX * fFitY;
      if (fFit != 0.0f) {
        sReqBlock.uId = psAvailBlock->uId;
        sReqBlock.fFit = fFit;
        sReqBlock.fFitX = fFitX;
        sReqBlock.fFitY = fFitY;
        sReqBlock.cBlockSize.cx = iCellsX;
        sReqBlock.cBlockSize.cy = iCellsY;
        bFound = true;
      }
    }
    if (bFound) break;
  }
  if (sReqBlock.uId == 0u) return false;
  *psReq = sReqBlock;
  return true;
}

// FUNCTION: AOA_2_8_0 0x54F990
// ?Fits@CDxTex@@QAE_NKHHH@Z
bool CDxTex::Fits(DWORD dwId, int iWidth, int iHeight, int iSlack) {
  SDxFrameUse* psBlock = m_cUses.GetItem(dwId);
  if (!psBlock) psBlock = m_cFree.GetItem(dwId);
#line 686
  AOA_ASSERT(psBlock);
  int iCellsX = (m_iCellSize - 1 + iWidth) / m_iCellSize;
  int iCellsY = (m_iCellSize - 1 + iHeight) / m_iCellSize;
  if (iCellsX <= psBlock->cBlockSize.cx && iCellsY <= psBlock->cBlockSize.cy &&
      psBlock->cBlockSize.cx - iCellsX <= iSlack &&
      psBlock->cBlockSize.cy - iCellsY <= iSlack)
    return true;
  return false;
}

// FUNCTION: AOA_2_8_0 0x54FA50
// ?Alloc@CDxTex@@QAEPAUSDxFrameUse@@HHH@Z
// FUNCTION: AOA_2_9_2 0x563570
// ?Alloc@CDxTex@@QAEPAUSDxFrameUse@@HHHPBD@Z
#if AOA_VERSION >= AOA_2_9_2
SDxFrameUse* CDxTex::Alloc(int iWidth, int iHeight, int,
                           const char* pcOwnerName) {
  SDxBlockReq sReq;
  if (FindBlock(iWidth, iHeight, &sReq))
    return AllocBlock(NULL, sReq, pcOwnerName);
  return NULL;
}
#else
SDxFrameUse* CDxTex::Alloc(int iWidth, int iHeight, int) {
  SDxBlockReq sReq;
  if (FindBlock(iWidth, iHeight, &sReq)) return AllocBlock(NULL, sReq);
  return NULL;
}
#endif

// FUNCTION: AOA_2_8_0 0x54FAB0
// ?FreeUse@CDxTex@@QAEXK@Z
void CDxTex::FreeUse(DWORD dwId) {
  CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.Find(dwId);
  if (pcNode) {
    delete pcNode;
    FindFreeBlocks();
  }
}

// FUNCTION: AOA_2_8_0 0x54FAF0
// ?GetUse@CDxTex@@QAEPAUSDxFrameUse@@K@Z
SDxFrameUse* CDxTex::GetUse(DWORD dwId) { return m_cUses.GetItem(dwId); }

// The asserts' name for the cell size.
#define m_lBlockPixelSize m_iCellSize

// FUNCTION: AOA_2_8_0 0x54FB20
// ?AllocTexture@CDxTex@@QAE_NHHHH_N00@Z
bool CDxTex::AllocTexture(int lWidth, int lHeight, int iBits, int iAlphaBits,
                          bool bSystem, bool b3DDevice, bool bBackup) {
#line 738
  AOA_ASSERT(g_pcGfx);
  CDx3DSurface* pcTarget = &g_pcGfx->m_c3DSurface;
  AOA_ASSERT(pcTarget);
  SAFE_DELETE(m_pcSurface);
#line 744
  AOA_ASSERT(g_pcGfx);
  m_pcSurface = new CDxSurface;
  AOA_ASSERT(m_pcSurface);
  m_pcSurface->SetName(m_cName.Str());
  DxLog(g_pcGfx, "(CDxTex::AllocTexture) Creating Texture [%s] ID(%d)",
        m_cName.Str(), GetTextureID());
  if (iBits != ALPHA_COLOR_BITS && !iAlphaBits)
    m_pcSurface->SetFormat(lWidth, lHeight, iBits, b3DDevice);
  else {
    if (!iAlphaBits) iAlphaBits = FULL_ALPHA_BITS;
    m_pcSurface->SetAlphaFormat(lWidth, lHeight, iAlphaBits, b3DDevice);
  }
  bool bOK = m_pcSurface->Allocate(1u, bSystem, bBackup);
  if (!bOK) return false;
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

// FUNCTION: AOA_2_8_0 0x54FF70
// ?AllocCompatibleTexture@CDxTex@@QAE_NHHPAUIDirectDrawSurface7@@H@Z
bool CDxTex::AllocCompatibleTexture(int lWidth, int lHeight,
                                    IDirectDrawSurface7* piLike, int) {
#line 781
  AOA_ASSERT(g_pcGfx);
  CDx3DSurface* pcTarget = &g_pcGfx->m_c3DSurface;
  AOA_ASSERT(pcTarget);
  SAFE_DELETE(m_pcSurface);
#line 787
  AOA_ASSERT(g_pcGfx);
  m_pcSurface = new CDxSurface;
  AOA_ASSERT(m_pcSurface);
  m_pcSurface->SetName(m_cName.Str());
  DxLog(g_pcGfx,
        "(CDxTex::AllocCompatibleTexture) Creating Texture [%s] ID(%d)",
        m_cName.Str(), GetTextureID());
  if (!m_pcSurface->CreateLike(piLike, lWidth, lHeight, true, false))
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

// Not in the exe, the linker dropped it, as nothing calls it. Written after the
// build of September 2001 (2.7.1), where CDxImageMgr calls it
// (docs/guesses.md); the names of the function and the class are ours. It was a
// member of CDxTex; declared there it would turn functions of other files. Here
// it shows by the two "Space4" names, which stand in 2.9.2 in front of the
// texts of CreateContentFromRawData.
class CDxTexUncalled : public CDxTex {
 public:
  SDxFrameUse* LoadTexMat(CDxTexView* pcView, CGfxMatStage* pcTex);
};

// loads the picture of a material's texture
SDxFrameUse* CDxTexUncalled::LoadTexMat(CDxTexView* pcView,
                                        CGfxMatStage* pcTex) {
#line 818
  AOA_ASSERT(pcTex);
  AOA_ASSERT(m_pcMgr);
  m_pcTexMat = pcTex;
  SDxImageInfo* psInfo = m_pcMgr->GetImageInfo(pcTex->m_cName.m_pcStr);
  if (!psInfo) {
    g_cLog.Printf("Unable to locate texture [%s]", pcTex->m_cName.Str());
    return NULL;
  }
  // the large background has a smaller stand-in for cards that cannot hold it
  if (pcTex->m_cName.Compare("Space4.tga", false) &&
      g_cDxSettings.m_sMaxTexSize.IsSmaller(LARGE_BACKGROUND_SIZE)) {
    pcTex->m_cName = "Space4-2.tga";
    SetName(pcTex->m_cName.m_pcStr);
    psInfo = m_pcMgr->GetImageInfo(pcTex->m_cName.m_pcStr);
    if (!psInfo) {
      g_cLog.Printf("Unable to locate texture [%s]", pcTex->m_cName.Str());
      return NULL;
    }
  }
  return CreateContentFromRawData(
      psInfo->m_pcPixels, psInfo->cTgaInfo.m_iWidth, psInfo->cTgaInfo.m_iHeight,
      psInfo->cTgaInfo.m_iBits, false, false, pcView);
}

// FUNCTION: AOA_2_8_0 0x550300
// ?CreateContentFromRawData@CDxTex@@QAEPAUSDxFrameUse@@PBDHHH_N1PAVCDxTexView@@@Z
SDxFrameUse* CDxTex::CreateContentFromRawData(const char* szRawData, int iWidth,
                                              int iHeight, int iBits,
                                              bool bSystem, bool b3DDevice,
                                              CDxTexView* pcTex) {
#line 856
  AOA_ASSERT(szRawData);
  DxLog(g_pcGfx,
        "(CDxTex::CreateContentFromRawData) Creating Texture [%s] ID(%d)",
        m_cName.Str(), GetTextureID());
  if (m_pcTexMat && m_pcTexMat->m_dwType == MATSTAGE_BUMP) {
    g_cLog.Printf("Converting to bump map dudv texture.");
    SetBumpMap(true);
  } else {
    SAFE_DELETE(m_pcSurface);
    m_pcSurface = new CDxSurface;
    m_pcSurface->SetName(m_cName.Str());
    bool bOK = m_pcSurface->CreateFrom(szRawData, iWidth, iHeight, iBits,
                                       bSystem, b3DDevice);
    // the large background has a smaller stand-in for cards that cannot hold it
    if (m_cName.Compare("Space4.tga", false) && !bOK && m_pcMgr) {
      SDxImageInfo* psInfo = m_pcMgr->GetImageInfo("Space4-2.tga");
      if (!psInfo) return NULL;
      SetName("Space4-2.tga");
      iBits = psInfo->cTgaInfo.m_iBits;
      iHeight = psInfo->cTgaInfo.m_iHeight;
      iWidth = psInfo->cTgaInfo.m_iWidth;
      return CreateContentFromRawData(psInfo->m_pcPixels, iWidth, iHeight,
                                      iBits, bSystem, b3DDevice, pcTex);
    }
  }
  // all of it is one block, and in use
  m_cFree.RemoveAll();
  m_cUses.RemoveAll();
  SDxFrameUse* psBlock = m_cFree.AddItem(s_uNextBlockId++);
  psBlock->cBlockPos.Set(0, 0);
  int lWidth = m_pcSurface->GetSurfWidth();
  int lHeight = m_pcSurface->GetSurfHeight();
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
    DxLog(g_pcGfx,
          "ERROR (CDxTex::CreateContentFromRawData) unable to lock texture "
          "(%s) ID(%d)",
          m_cName.Str(), GetTextureID());
  return psUse;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x563C10
// ?LoadSubImage@CDxTex@@QAEPAUSDxFrameUse@@PBD0@Z
SDxFrameUse* CDxTex::LoadSubImage(const char* pcFile, const char* pcOwnerName) {
  if (!m_pcSurface || !m_pcSurface->m_bAllocated) return NULL;
  CDxImageMgr* pcMgr = g_pcGfx->m_pcImageMgr;
  DxLog(g_pcGfx, "Texture(%s) : loading sub-image(%20s).", m_cName.Str(),
        pcFile);
  SDxImageInfo* psInfo = pcMgr->GetImageInfo(pcFile);
  if (!psInfo) {
    g_cLog.Printf(
        "WARNING (CDxTex::LoadSubImage) Unable to locate texture data (%s)",
        pcFile);
    return NULL;
  }
  int iWidth = psInfo->cTgaInfo.GetWidth();
  int iHeight = psInfo->cTgaInfo.GetHeight();
  int iBits = psInfo->cTgaInfo.GetBits();
  SDxFrameUse* psUse =
      Alloc(iWidth, iHeight, 0, pcOwnerName ? pcOwnerName : pcFile);
  if (!psUse) {
    g_cLog.Printf(
        "WARNING (CDxTex::LoadSubImage) %s unable to allocated texture block "
        "(%s: %d %d)",
        m_cName.Str(), pcFile, iWidth, iHeight);
    return NULL;
  }

  // copy the pixels
  CDxSurface* pcFill;
  if (m_pcSurface->GetBitCounts() == BITCOUNTS_565) {
    if (!g_cDxTexSurface.m_bAllocated)
      g_cDxTexSurface.CreateLike(
          m_pcSurface->m_cSurfaceList[m_pcSurface->m_uActiveSurfaceIndex]
              .piDxSurface,
          SCRATCH_SIZE, 0, 1);
    pcFill = &g_cDxTexSurface;
  } else
    pcFill = m_pcSurface;
  CPoint ptDest(psUse->GetArea().left, psUse->GetArea().top);
  SRect rcAll;
  rcAll.SetPosSize(0, 0, psInfo->cTgaInfo.GetWidth(),
                   psInfo->cTgaInfo.GetHeight());
  pcFill->CopyFromBuffer(psInfo->GetPixels(), iBits, &rcAll, rcAll.GetWidth(),
                         &ptDest);
  if (pcFill != m_pcSurface) {
    CPoint ptFrom(psUse->GetArea().left, psUse->GetArea().top);
    pcFill->Blit(m_pcSurface, &ptFrom, &psUse->rcArea);
  }
  DxLog(g_pcGfx,
        "Texture(%s) sub-texture loaded : (%20s) (%d %d %d) Format(%x) : "
        "Block(%d) Rect(%d %d %d %d)",
        m_cName.Str(), pcFile, iWidth, iHeight, iBits,
        m_pcSurface->GetBitCounts(), psUse->uId, psUse->GetArea().left,
        psUse->GetArea().top, psUse->GetArea().right, psUse->GetArea().bottom);
  return psUse;
}
#endif

// FUNCTION: AOA_2_8_0 0x550780
// ?SetBumpMap@CDxTex@@QAEX_N@Z
void CDxTex::SetBumpMap(bool bBumpMap) {
  SDxImageInfo* psData = m_pcMgr->GetImageInfo(m_cName.Str());
#line 920
  AOA_ASSERT(psData);
  if (bBumpMap == true) {
    if (m_bBumpMap || psData->cTgaInfo.GetBits() != TRUE_COLOR_BITS) return;
    if (psData->GetPixels()) {
      CDxSurface* pcNew = new CDxSurface;
      pcNew->SetName(m_cName.Str());
      int iWidth = psData->cTgaInfo.GetWidth();
      int iHeight = psData->cTgaInfo.GetHeight();
      pcNew->SetBumpMap(iWidth, iHeight);
      if (pcNew->Allocate(1u, false, false)) {
        pcNew->FillBumpMap(psData->GetPixels(), iWidth, iHeight, 0);
        SAFE_DELETE(m_pcSurface);
        m_pcSurface = pcNew;
        m_bBumpMap = true;
      }
    }
  } else {
    if (!m_bBumpMap) return;
    CDxSurface* pcNew = new CDxSurface;
    pcNew->SetName(m_cName.Str());
    if (pcNew->CreateFrom(psData->m_pcPixels, psData->cTgaInfo.GetWidth(),
                          psData->cTgaInfo.GetHeight(),
                          psData->cTgaInfo.GetBits(), false, false)) {
      SAFE_DELETE(m_pcSurface);
      m_pcSurface = pcNew;
      m_bBumpMap = false;
    }
  }
  if (m_pcMgr) m_pcMgr->Unbind(this);
}

// Works out the free blocks again: the rectangles of cells no use covers.
// FUNCTION: AOA_2_8_0 0x550950
// ?FindFreeBlocks@CDxTex@@QAEXXZ
void CDxTex::FindFreeBlocks() {
  m_cFree.RemoveAll();
  int iDone = 0;
  int iCols = (int)m_pcSurface->m_dwSurfWidth / m_iCellSize;
  int iRows = (int)m_pcSurface->m_dwSurfHeight / m_iCellSize;
  int iTotal = iRows * iCols;
  CVarArray<CVarArray<char> > cGrid;
  cGrid.SetSize(iRows);
  cGrid.SetSimpleCopy(true);
  for (unsigned int i = 0u; i < cGrid.GetCount(); i++) {
    cGrid[i].SetSize(iCols);
    cGrid[i].Fill(CELL_FREE);
  }
  // what is in use
  for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    SDxFrameUse* psUse = pcNode->m_pcItem;
    for (int y = psUse->cBlockPos.cy;
         y < psUse->cBlockPos.cy + psUse->cBlockSize.cy; y++) {
      CVarArray<char>& rcLine = cGrid[y];
      for (int x = psUse->cBlockPos.cx;
           x < psUse->cBlockPos.cx + psUse->cBlockSize.cx; x++) {
        if (rcLine[x] == CELL_FREE) iDone++;
        rcLine[x] = CELL_IN_USE;
      }
    }
  }
  if (iTotal <= 1) return;
  // from each free cell on the largest block: first to the right
  for (unsigned int uRow = 0u; uRow < cGrid.GetCount(); uRow++) {
    CVarArray<char>& rcRow = cGrid[uRow];
    for (int x = 0; x < (int)rcRow.GetCount(); x++) {
      CPoint ptTop(x, uRow);
      if (rcRow[x]) {
        bool bNew = false;
        int iWidth = 1;
        if (rcRow[x] == CELL_FREE) iDone++;
        rcRow[x] = CELL_IN_BLOCK;
        int i;
        for (i = x + 1; i < (int)rcRow.GetCount(); i++) {
          if (!rcRow[i]) break;
          iWidth++;
          if (rcRow[i] == CELL_FREE) {
            iDone++;
            bNew = true;
          }
          rcRow[i] = CELL_IN_BLOCK;
        }
        // then down, as long as the whole width is free
        int iHeight = 1;
        int y;
        for (y = uRow + 1u; y < (int)cGrid.GetCount(); y++) {
          int iFree = 0;
          bool bAny = false;
          for (i = x; i < x + iWidth; i++) {
            if (!cGrid[y][i]) break;
            iFree++;
            if (cGrid[y][i] == CELL_FREE) bAny = true;
          }
          if (iFree != iWidth) break;
          bNew |= bAny;
          iHeight++;
          CVarArray<char>& rcMark = cGrid[y];
          for (i = x; i < x + iWidth; i++) {
            if (rcMark[i] == CELL_FREE) iDone++;
            rcMark[i] = CELL_IN_BLOCK;
          }
          if (!bAny) break;
        }
        // and up
        for (y = uRow - 1u; y >= 0; y--) {
          int iFree = 0;
          bool bAny = false;
          for (i = x; i < x + iWidth; i++) {
            if (!cGrid[y][i]) break;
            iFree++;
            if (cGrid[y][i] == CELL_FREE) bAny = true;
          }
          if (iFree != iWidth) break;
          bNew |= bAny;
          iHeight++;
          ptTop.y--;
          CVarArray<char>& rcMark = cGrid[y];
          for (i = x; i < x + iWidth; i++) {
            if (rcMark[i] == CELL_FREE) iDone++;
            rcMark[i] = CELL_IN_BLOCK;
          }
          if (!bAny) break;
        }
        // only if a cell of it is not in another block already
        if (bNew) {
          SDxFrameUse* psBlock = m_cFree.AddItem(s_uNextBlockId++);
          (POINT&)psBlock->cBlockPos = ptTop;
          psBlock->cBlockSize.Set(iWidth, iHeight);
        }
      }
      if (iDone >= iTotal) return;
    }
  }
}

// Defined further down in the original file (its assert is at line 1133).
// FUNCTION: AOA_2_8_0 0x550EE0
// ?Select@CDxTex@@QAEXK@Z
void CDxTex::Select(DWORD dwStage) {
#line 1133
  AOA_ASSERT(m_pcMgr);
  m_pcMgr->Bind(this, dwStage);
}

// FUNCTION: AOA_2_8_0 0x550F20
// ?Restore@CDxTex@@QAEXXZ
void CDxTex::Restore() {
  if (!m_pcSurface) return;
  m_pcSurface->Reset(false, NULL);
  for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->m_pcItem->pcTex) pcNode->m_pcItem->pcTex->OnRestore();
  }
}

// Template code the linker kept from this obj:
// FUNCTION: AOA_2_8_0 0x550F60
// ?FindUse@CDxTex@@QAEPAUSDxFrameUse@@ABVCStr@@@Z
SDxFrameUse* CDxTex::FindUse(const CStr& rcName) {
  for (CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    if (pcNode->m_pcItem->cName == rcName) return pcNode->m_pcItem;
  }
  return NULL;
}

// TEMPLATE: AOA_2_8_0 0x550FE0
// ?AddNode@?$CLinkIDList@USDxTexFrameRef@@I@@QAEPAV?$CLinkIDNode@USDxTexFrameRef@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x551130
// ??_G?$CLinkIDNode@USDxTexFrameRef@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F590
// class CLinkIDNode<SDxTexFrameRef, unsigned int>
// TEMPLATE: AOA_2_8_0 0x551260
// ?AddNode@?$CLinkIDList@USDxFrameUse@@I@@QAEPAV?$CLinkIDNode@USDxFrameUse@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x551400
// ??_G?$CLinkIDNode@USDxFrameUse@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F598
// class CLinkIDNode<SDxFrameUse, unsigned int>
// FUNCTION: AOA_2_8_0 0x551530
// ??1SDxFrameUse@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x551540
// ??0?$CLinkIDNode@USDxFrameUse@@I@@QAE@PAV?$CLinkIDList@USDxFrameUse@@I@@ABI@Z
// TEMPLATE: AOA_2_8_0 0x551640
// ?Remove@?$CVarArray@V?$CVarArray@D@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x5517A0
// ?Add@?$CVarArray@V?$CVarArray@D@@@@QAEIIPBV?$CVarArray@D@@@Z
