// Rectangles and frames drawn from one vertex list (original:
// D:\dv\aoa\src\DirectXCode\DxFVFBlock.cpp, 0x52C7C0-0x52E10F).
#include "AoAAssert.hpp"
#include "DxWin.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 203 "D:\\dv\\aoa\\src\\DirectXCode\\DxFVFBlock.cpp"

// FUNCTION: AOA_2_8_0 0x52C7C0
// ??0CDxFVFBlock@@QAE@H@Z
CDxFVFBlock::CDxFVFBlock(int iUnused) {
  m_cBlocks.SkipFirst();
  m_cVertices.Setup(VERTEX_SCREEN_COLOR);
#if AOA_VERSION >= AOA_2_8_2
  m_usIndices = 0u;
  m_usVertices = 0u;
#else
  ResetCounts();
#endif
  m_dwImage = 0u;
  m_iUnused = iUnused;
  m_bPacked = true;
}

// FUNCTION: AOA_2_8_0 0x52C8B0
// ?Setup@CDxFVFBlock@@QAEX_N00I@Z
void CDxFVFBlock::Setup(bool bRHW, bool bDiffuse, bool bNormal,
                        unsigned int uTexCount) {
#if AOA_VERSION >= AOA_2_9_2
  Clear();
#else
  m_cBlocks.DeleteAll();
  m_cVertices.Clear(true);
  m_usIndices = 0u;
  m_usVertices = 0u;
#endif
  m_cVertices.Setup(bRHW, bDiffuse, bNormal, uTexCount);
}

// two triangles for each rect of four vertices
static inline void WriteRectIndices(WORD* pwIndex, WORD wFirst, WORD wIndices) {
  for (WORD i = 0u; i < wIndices; i++) {
    WORD wCorner = i % INDICES_PER_RECT;
    *pwIndex++ = wFirst + wCorner % TRIANGLE_CORNERS +
                 i / INDICES_PER_RECT * RECT_CORNERS + (wCorner >> 2);
  }
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x55ECD0
// ?AddBlocks@CDxFVFBlock@@QAEPAUSBlock@1@H@Z
CDxFVFBlock::SBlock* CDxFVFBlock::AddBlocks(int iCount) {
  unsigned int uSlot = 0u;
  bool bSeveral = iCount > 1;
  for (int i = 0; i < iCount; i++) {
    SBlock* psNew = m_cBlocks.AddNew(&uSlot, bSeveral);
    psNew->m_uNumber = uSlot;
  }
  return m_cBlocks.m_cPtrList[uSlot - iCount + 1u];
}
#endif

// Adds rectangles on the screen, each a block of its own; returns the first
// one's number.
// FUNCTION: AOA_2_8_0 0x52C980
// ?AddRects@CDxFVFBlock@@QAEHHH@Z
int CDxFVFBlock::AddRects(int iRects, int iId) {
  WORD wVertices = iRects * RECT_CORNERS;
  WORD wFirst = m_cVertices.AddVertices(wVertices, true);
  WORD wFirstIndex = m_cVertices.m_cIndices.GetCount();
  WORD wIndices = iRects * INDICES_PER_RECT;
  WORD* pwIndex = m_cVertices.AddIndices(wIndices, true);
  WriteRectIndices(pwIndex, wFirst, wIndices);

#if AOA_VERSION >= AOA_2_9_2
  SBlock* psFirst = AddBlocks(iRects);
#else
  unsigned int uSlot = 0u;
  bool bSeveral = iRects > 1;
  for (int j = 0; j < iRects; j++) {
    SBlock* psNew = m_cBlocks.AddNew(&uSlot, bSeveral);
    psNew->m_uNumber = uSlot;
  }
  SBlock* psFirst = m_cBlocks.m_cPtrList[uSlot - iRects + 1u];
#endif
  for (WORD w = 0u; w < iRects; w++) {
    SBlock* psBlock = m_cBlocks.m_cPtrList[psFirst->m_uNumber + w];
    psBlock->eType = ceRHWRectangle;
    psBlock->m_usFirstVertex = wFirst + w * RECT_CORNERS;
    psBlock->m_usFirstIndex = wFirstIndex + w * INDICES_PER_RECT;
    psBlock->m_usVertices = RECT_CORNERS;
    psBlock->m_usIndices = INDICES_PER_RECT;
    psBlock->m_iId = iId;
    psBlock->m_bShown = true;
    m_cVertices.SetColor(psBlock->m_usFirstVertex, RECT_CORNERS, COLOR_WHITE);
  }
  m_usVertices += wVertices;
  m_usIndices += wIndices;
  return psFirst->m_uNumber;
}

// FUNCTION: AOA_2_8_0 0x52CB20
// ?AddFrame@CDxFVFBlock@@QAEHHH@Z
int CDxFVFBlock::AddFrame(int iRects, int iId) {
  WORD wVertices = iRects * RECT_CORNERS;
  WORD wFirst = m_cVertices.AddVertices(wVertices, true);
  WORD wFirstIndex = m_cVertices.m_cIndices.GetCount();
  WORD wIndices = iRects * INDICES_PER_RECT;
  WORD* pwIndex = m_cVertices.AddIndices(wIndices, true);
  WriteRectIndices(pwIndex, wFirst, wIndices);

#if AOA_VERSION >= AOA_2_9_2
  SBlock* psBlock = AddBlocks(1);
#else
  unsigned int uSlot = 0u;
  m_cBlocks.AddNew(&uSlot)->m_uNumber = uSlot;
  SBlock* psBlock = m_cBlocks.m_cPtrList[uSlot];
#endif
  psBlock->eType = ceRHWFrame;
  psBlock->m_usFirstVertex = wFirst;
  psBlock->m_usFirstIndex = wFirstIndex;
  psBlock->m_usVertices = iRects * RECT_CORNERS;
  psBlock->m_usIndices = wIndices;
  psBlock->uRectCount = iRects;
  psBlock->m_iId = iId;
  psBlock->m_bShown = true;
  m_cVertices.SetColor(wFirst, wVertices, COLOR_WHITE);
  m_usVertices += wVertices;
  m_usIndices += wIndices;
  return psBlock->m_uNumber;
}

// The same for rectangles in space.
// FUNCTION: AOA_2_8_0 0x52CC70
// ?Add3DRects@CDxFVFBlock@@QAEHH@Z
int CDxFVFBlock::Add3DRects(int iRects) {
  WORD wVertices = iRects * RECT_CORNERS;
  WORD wFirst = m_cVertices.AddVertices(wVertices, true);
  WORD wFirstIndex = m_cVertices.m_cIndices.GetCount();
  WORD wIndices = iRects * INDICES_PER_RECT;
  WORD* pwIndex = m_cVertices.AddIndices(wIndices, true);
  WriteRectIndices(pwIndex, wFirst, wIndices);

#if AOA_VERSION >= AOA_2_9_2
  SBlock* psFirst = AddBlocks(iRects);
#else
  unsigned int uSlot = 0u;
  bool bSeveral = iRects > 1;
  for (int j = 0; j < iRects; j++) {
    SBlock* psNew = m_cBlocks.AddNew(&uSlot, bSeveral);
    psNew->m_uNumber = uSlot;
  }
  SBlock* psFirst = m_cBlocks.m_cPtrList[uSlot - iRects + 1u];
#endif
  for (WORD w = 0u; w < iRects; w++) {
    SBlock* psBlock = m_cBlocks.m_cPtrList[psFirst->m_uNumber + w];
    psBlock->eType = ce3DRectangle;
    psBlock->m_usFirstVertex = wFirst + w * RECT_CORNERS;
    psBlock->m_usFirstIndex = wFirstIndex + w * INDICES_PER_RECT;
    psBlock->m_usVertices = RECT_CORNERS;
    psBlock->m_usIndices = INDICES_PER_RECT;
    psBlock->m_bShown = true;
    m_cVertices.SetColor(psBlock->m_usFirstVertex, RECT_CORNERS, COLOR_WHITE);
  }
  m_usVertices += wVertices;
  m_usIndices += wIndices;
  return psFirst->m_uNumber;
}

// FUNCTION: AOA_2_8_0 0x52CE10
// ?Remove@CDxFVFBlock@@QAEXH@Z
void CDxFVFBlock::Remove(int iBlock) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
    WORD wVertices = psBlock->m_usVertices;
    for (SBlock* psOther = m_cBlocks.GetFirst(); psOther;
         psOther = m_cBlocks.GetNext()) {
      if (psOther == psBlock) continue;
      if (psOther->m_usFirstVertex > psBlock->m_usFirstVertex) {
        psOther->m_usFirstVertex -= wVertices;
        WORD* pwIndex = &m_cVertices.m_cIndices[psOther->m_usFirstIndex];
        for (unsigned int i = 0u; i < psOther->m_usIndices; i++)
          *pwIndex++ -= wVertices;
      }
      if (psOther->m_usFirstIndex > psBlock->m_usFirstIndex)
        psOther->m_usFirstIndex -= psBlock->m_usIndices;
    }
    m_usVertices -= psBlock->m_usVertices;
    m_usIndices -= psBlock->m_usIndices;
    m_cVertices.RemoveVertices(psBlock->m_usFirstVertex, psBlock->m_usVertices);
    m_cVertices.RemoveIndices(psBlock->m_usFirstIndex, psBlock->m_usIndices);
    m_cBlocks.Delete(iBlock);
  }
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x55F280
// ?Clear@CDxFVFBlock@@QAEXXZ
void CDxFVFBlock::Clear() {
  m_cBlocks.DeleteAll();
  m_cVertices.Clear(true);
  m_usIndices = 0u;
  m_usVertices = 0u;
}
#endif

// FUNCTION: AOA_2_8_0 0x52D010
// ?GetVertices@CDxFVFBlock@@QAEPAMHPAH@Z
float* CDxFVFBlock::GetVertices(int iBlock, int* piStride) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock == NULL) return NULL;
  if (piStride != NULL) *piStride = m_cVertices.GetStride();
  return m_cVertices.GetVertex(psBlock->m_usFirstVertex);
}

// FUNCTION: AOA_2_8_0 0x52D060
// ?FindId@CDxFVFBlock@@QAEHH@Z
int CDxFVFBlock::FindId(int iId) {
  for (SBlock* psBlock = m_cBlocks.GetFirst(); psBlock;
       psBlock = m_cBlocks.GetNext())
    if (psBlock->m_iId == iId) return psBlock->m_uNumber;
  return 0;
}

// FUNCTION: AOA_2_8_0 0x52D0E0
// ?Set3DRect@CDxFVFBlock@@QAEXHPBVCVector@@00@Z
void CDxFVFBlock::Set3DRect(int iBlock, const CVector* pvCenter,
                            const CVector* pvRight, const CVector* pvUp) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
    AOA_ASSERT(psBlock->eType == ce3DRectangle);
    float* pfPos = m_cVertices.GetVertex(psBlock->m_usFirstVertex);
    unsigned int uSkip = m_cVertices.GetStride() - POSITION_FLOATS;
    *pfPos++ = pvCenter->x - pvRight->x + pvUp->x;
    *pfPos++ = pvCenter->y - pvRight->y + pvUp->y;
    *pfPos++ = pvCenter->z - pvRight->z + pvUp->z;
    pfPos += uSkip;
    *pfPos++ = pvCenter->x + pvRight->x + pvUp->x;
    *pfPos++ = pvCenter->y + pvRight->y + pvUp->y;
    *pfPos++ = pvCenter->z + pvRight->z + pvUp->z;
    pfPos += uSkip;
    *pfPos++ = pvCenter->x + pvRight->x - pvUp->x;
    *pfPos++ = pvCenter->y + pvRight->y - pvUp->y;
    *pfPos++ = pvCenter->z + pvRight->z - pvUp->z;
    pfPos += uSkip;
    *pfPos++ = pvCenter->x - pvRight->x - pvUp->x;
    *pfPos++ = pvCenter->y - pvRight->y - pvUp->y;
    *pfPos++ = pvCenter->z - pvRight->z - pvUp->z;
  }
}

// FUNCTION: AOA_2_8_0 0x52D200
// ?SetRect@CDxFVFBlock@@QAEXHPBUSRect@@@Z
void CDxFVFBlock::SetRect(int iBlock, const SRect* psRect) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
#line 466
    AOA_ASSERT(psBlock->eType == ceRHWRectangle);
    psBlock->m_sRect = *psRect;
    m_cVertices.SetPosition(psBlock->m_usFirstVertex, psRect, 0.0f, 1.0f);
  }
}

// Puts the parts of a frame around psRect: its corners, psWidth in size, the
// sides between them, and the middle if it has one.
// FUNCTION: AOA_2_8_0 0x52D280
// ?SetFrame@CDxFVFBlock@@QAEXHPBUSRect@@PBUSWinPoint@@@Z
void CDxFVFBlock::SetFrame(int iBlock, const SRect* psRect,
                           const SWinPoint* psWidth) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
#line 484
    AOA_ASSERT(psBlock->eType == ceRHWFrame);
    psBlock->m_sRect = *psRect;
    if (psBlock->uRectCount == FRAME_PARTS_ALL) {
      SRect sRect;
      int iWidth =
          (psRect->right - psWidth->x) - (psRect->left + psWidth->x) + 1;
      int iHeight = psRect->GetHeight() - 2 * psWidth->y;
      sRect.SetPosSize(psRect->left, psRect->top, psWidth->x, psWidth->y);
      WORD wVertex = psBlock->m_usFirstVertex;
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left, psRect->top + psWidth->y + iHeight,
                       psWidth->x, psWidth->y);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left + psWidth->x + iWidth, psRect->top,
                       psWidth->x, psWidth->y);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left + psWidth->x + iWidth,
                       psRect->top + psWidth->y + iHeight, psWidth->x,
                       psWidth->y);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      // the sides
      sRect.SetPosSize(psRect->left + psWidth->x, psRect->top, iWidth,
                       psWidth->y);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left + psWidth->x,
                       psRect->top + psWidth->y + iHeight, iWidth, psWidth->y);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left, psRect->top + psWidth->y, psWidth->x,
                       iHeight);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left + psWidth->x + iWidth,
                       psRect->top + psWidth->y, psWidth->x, iHeight);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
    } else if (psBlock->uRectCount == FRAME_PARTS_SIDES) {
      SRect sRect;
      int iWidth =
          (psRect->right - psWidth->x) - (psRect->left + psWidth->x) + 1;
      int iHeight = psRect->GetHeight();
      WORD wVertex = psBlock->m_usFirstVertex;
      sRect.SetPosSize(psRect->left + psWidth->x, psRect->top, iWidth,
                       psWidth->y);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left + psWidth->x,
                       psRect->top - psWidth->y + iHeight, iWidth, psWidth->y);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left, psRect->top, psWidth->x, iHeight);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left + psWidth->x + iWidth, psRect->top,
                       psWidth->x, iHeight);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
    } else if (psBlock->uRectCount == FRAME_PARTS_BAR) {
      SRect sRect;
      int iWidth =
          (psRect->right - psWidth->x) - (psRect->left + psWidth->x) + 1;
      int iHeight = psRect->GetHeight();
      WORD wVertex = psBlock->m_usFirstVertex;
      sRect.SetPosSize(psRect->left + psWidth->x, psRect->top, iWidth, iHeight);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left, psRect->top, psWidth->x, iHeight);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
      wVertex += RECT_CORNERS;
      sRect.SetPosSize(psRect->left + psWidth->x + iWidth, psRect->top,
                       psWidth->x, iHeight);
      m_cVertices.SetPosition(wVertex, &sRect, 0.0f, 1.0f);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x52D7C0
// ?SetFrameTex@CDxFVFBlock@@QAEXHPBUSRect@@0000000HH@Z
void CDxFVFBlock::SetFrameTex(int iBlock, const SRect* psTopLeft,
                              const SRect* psBottomLeft,
                              const SRect* psTopRight,
                              const SRect* psBottomRight, const SRect* psTop,
                              const SRect* psBottom, const SRect* psLeft,
                              const SRect* psRight, int iTexWidth,
                              int iTexHeight) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
#line 609
    AOA_ASSERT(psBlock->eType == ceRHWFrame);
    AOA_ASSERT(psBlock->uRectCount == 8);
    float fWidth = iTexWidth;
    float fHeight = iTexHeight;
    WORD wVertex = psBlock->m_usFirstVertex;
    m_cVertices.SetTexRect(wVertex, 0, psTopLeft, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psBottomLeft, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psTopRight, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psBottomRight, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psTop, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psBottom, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psLeft, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psRight, fWidth, fHeight);
  }
}

// FUNCTION: AOA_2_8_0 0x52D940
// ?SetFrameTex@CDxFVFBlock@@QAEXHPBUSRect@@000HH@Z
void CDxFVFBlock::SetFrameTex(int iBlock, const SRect* psTop,
                              const SRect* psBottom, const SRect* psLeft,
                              const SRect* psRight, int iTexWidth,
                              int iTexHeight) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
#line 650
    AOA_ASSERT(psBlock->eType == ceRHWFrame);
    AOA_ASSERT(psBlock->uRectCount == 4);
    float fWidth = iTexWidth;
    float fHeight = iTexHeight;
    WORD wVertex = psBlock->m_usFirstVertex;
    m_cVertices.SetTexRect(wVertex, 0, psTop, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psBottom, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psLeft, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psRight, fWidth, fHeight);
  }
}

// FUNCTION: AOA_2_8_0 0x52DA50
// ?SetFrameTex@CDxFVFBlock@@QAEXHPBUSRect@@00HH@Z
void CDxFVFBlock::SetFrameTex(int iBlock, const SRect* psMiddle,
                              const SRect* psLeft, const SRect* psRight,
                              int iTexWidth, int iTexHeight) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
#line 679
    AOA_ASSERT(psBlock->eType == ceRHWFrame);
    AOA_ASSERT(psBlock->uRectCount == 3);
    float fWidth = iTexWidth;
    float fHeight = iTexHeight;
    WORD wVertex = psBlock->m_usFirstVertex;
    m_cVertices.SetTexRect(wVertex, 0, psMiddle, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psLeft, fWidth, fHeight);
    wVertex += RECT_CORNERS;
    m_cVertices.SetTexRect(wVertex, 0, psRight, fWidth, fHeight);
  }
}

// FUNCTION: AOA_2_8_0 0x52DB50
// ?SetColor@CDxFVFBlock@@QAEXHPBUSWinColor@@@Z
void CDxFVFBlock::SetColor(int iBlock, const SWinColor* psColor) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
    m_cVertices.SetColor(
        psBlock->m_usFirstVertex, psBlock->m_usVertices,
        ((((psColor->m_ucAlpha << BITS_PER_COLOR) | psColor->m_ucRed)
              << BITS_PER_COLOR |
          psColor->m_ucGreen)
         << BITS_PER_COLOR) |
            psColor->m_ucBlue);
  }
}

// FUNCTION: AOA_2_8_0 0x52DBB0
// ?SetColor@CDxFVFBlock@@QAEXHK@Z
void CDxFVFBlock::SetColor(int iBlock, unsigned long dwColor) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
    m_cVertices.SetColor(psBlock->m_usFirstVertex, psBlock->m_usVertices,
                         dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x52DBF0
// ?SetTex@CDxFVFBlock@@QAEXHPBUSRect@@HH@Z
void CDxFVFBlock::SetTex(int iBlock, const SRect* psPart, int iTexWidth,
                         int iTexHeight) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
    m_cVertices.SetTexRect(psBlock->m_usFirstVertex, 0, psPart, iTexWidth,
                           iTexHeight);
  }
}

// FUNCTION: AOA_2_8_0 0x52DC40
// ?SetTex@CDxFVFBlock@@QAEXHPBM0@Z
void CDxFVFBlock::SetTex(int iBlock, const float* pfMin, const float* pfMax) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock != NULL) {
    m_cVertices.SetTexCoords(psBlock->m_usFirstVertex, 0, pfMin, pfMax);
  }
}

// Moves the block behind the ones that are shown.
// FUNCTION: AOA_2_8_0 0x52DC80
// ?Hide@CDxFVFBlock@@QAE_NH@Z
bool CDxFVFBlock::Hide(int iBlock) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock == NULL || !psBlock->m_bShown) return false;
  WORD wVertices = psBlock->m_usVertices;
  for (SBlock* psOther = m_cBlocks.GetFirst(); psOther;
       psOther = m_cBlocks.GetNext()) {
    if (psOther == psBlock || !psOther->m_bShown) continue;
    if (m_bPacked && psOther->m_usFirstVertex > psBlock->m_usFirstVertex)
      psOther->m_usFirstVertex -= wVertices;
    if (psOther->m_usFirstIndex > psBlock->m_usFirstIndex)
      psOther->m_usFirstIndex -= psBlock->m_usIndices;
  }
  if (m_bPacked) {
    psBlock->m_usFirstVertex = m_cVertices.MoveVertices(
        psBlock->m_usFirstVertex, m_usVertices, psBlock->m_usVertices, true);
    m_usVertices -= psBlock->m_usVertices;
  }
  psBlock->m_usFirstIndex = m_cVertices.MoveIndices(
      psBlock->m_usFirstIndex, m_usIndices, psBlock->m_usIndices);
  m_usIndices -= psBlock->m_usIndices;
  psBlock->m_bShown = false;
  return true;
}

// FUNCTION: AOA_2_8_0 0x52DDB0
// ?Show@CDxFVFBlock@@QAE_NH@Z
bool CDxFVFBlock::Show(int iBlock) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock == NULL || psBlock->m_bShown) return false;
  psBlock->m_bShown = true;
  if (psBlock->m_usFirstVertex != m_usVertices) {
    for (SBlock* psOther = m_cBlocks.GetFirst(); psOther;
         psOther = m_cBlocks.GetNext()) {
      if (psOther == psBlock || psOther->m_bShown) continue;
      if (m_bPacked && psOther->m_usFirstVertex < psBlock->m_usFirstVertex)
        psOther->m_usFirstVertex += psBlock->m_usVertices;
      if (psOther->m_usFirstIndex < psBlock->m_usFirstIndex)
        psOther->m_usFirstIndex += psBlock->m_usIndices;
    }
    if (m_bPacked)
      psBlock->m_usFirstVertex = m_cVertices.MoveVertices(
          psBlock->m_usFirstVertex, m_usVertices, psBlock->m_usVertices, true);
    psBlock->m_usFirstIndex = m_cVertices.MoveIndices(
        psBlock->m_usFirstIndex, m_usIndices, psBlock->m_usIndices);
  }
  if (m_bPacked) m_usVertices += psBlock->m_usVertices;
  m_usIndices += psBlock->m_usIndices;
  return true;
}

// FUNCTION: AOA_2_8_0 0x52DEF0
// ?HideAll@CDxFVFBlock@@QAEXXZ
void CDxFVFBlock::HideAll() {
  m_usIndices = 0u;
  m_usVertices = 0u;
  for (SBlock* psBlock = m_cBlocks.GetFirst(); psBlock;
       psBlock = m_cBlocks.GetNext())
    psBlock->m_bShown = false;
}

// Moves the block's indices behind the others, so that it is drawn last.
// FUNCTION: AOA_2_8_0 0x52DF60
// ?BringToFront@CDxFVFBlock@@QAEXH@Z
void CDxFVFBlock::BringToFront(int iBlock) {
  SBlock* psBlock = m_cBlocks.GetAt(iBlock);
  if (psBlock == NULL || psBlock->m_usFirstIndex >= m_usIndices) return;
  for (SBlock* psOther = m_cBlocks.GetFirst(); psOther;
       psOther = m_cBlocks.GetNext()) {
    if (psOther == psBlock || !psOther->m_bShown) continue;
    if (psOther->m_usFirstIndex > psBlock->m_usFirstIndex)
      psOther->m_usFirstIndex -= psBlock->m_usIndices;
  }
  for (unsigned int i = 0u; i < psBlock->m_usIndices; i++)
    m_cVertices.m_cIndices.MoveItem(psBlock->m_usFirstIndex, m_usIndices - 1u);
  psBlock->m_usFirstIndex = m_usIndices - psBlock->m_usIndices;
}

// FUNCTION: AOA_2_8_0 0x52E0F0
// ?Draw@CDxFVFBlock@@QAEXPAUIDirect3DDevice7@@@Z
void CDxFVFBlock::Draw(IDirect3DDevice7* piDevice) {
  if (m_usIndices != 0u)
    m_cVertices.DrawCount(piDevice, m_usVertices, m_usIndices, 0u);
}

// TEMPLATE: AOA_2_8_0 0x52E120
// ?AddNew@?$CIndexList@USBlock@CDxFVFBlock@@@@QAEPAUSBlock@CDxFVFBlock@@PAI_N@Z
