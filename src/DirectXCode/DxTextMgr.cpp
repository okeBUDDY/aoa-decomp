// DirectXCode\DxTextMgr.cpp: text strings drawn from bitmap fonts.
#include "Dx7Api.hpp"
#include "DxErrorString.hpp"
#include "DxImageMgr.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 8 "D:\\dv\\aoa\\src\\DirectXCode\\DxTextMgr.cpp"

// pixels, of a texture for texts and of a font's picture
#define FONT_PAGE_SIZE 256
#define FONT_CHARS 96   // from '!' on
#define FONT_WIDTH 96u  // two fonts stand side by side in a picture
#define CELL_SIZE 16    // of a sign
#define LARGE_WIDTH 32  // of one in the largest font
#define LARGE_HEIGHT 21
#define NO_NUMBER 0x7FFFFFFF  // no number was written yet
#define FONT_COUNT 8u
// those up to there share the pictures aoatext1 and aoatext2
#define LAST_SMALL_FONT 3u
#define SPACE_WIDTH 3
#define ASCII_CHARS 0x80u     // others are shown as '*'
#define RGB_MASK_4444 0xFFFu  // a pixel without its alpha
// the slip of the original, 0x7FFF would be right
#define RGB_MASK_1555 0xEFFFu
#define PIXEL_16BIT_MASK 0xFFFFu
#define FONT_DESC_LEN 1024u
#define UNUSED_YELLOW 0xFFFFFF00u
#define UNUSED_ORANGE 0xFFFF6400u

// GLOBAL: AOA_2_8_0 0x5DF19C
DWORD CDxTextMgr::s_dwNextId = 1u;

// The surface the strings are rendered onto, with its static init and atexit
// destructor.
// SYNTHETIC: AOA_2_8_0 0x553080
// $E
// SYNTHETIC: AOA_2_8_0 0x5530A0
// $E
// GLOBAL: AOA_2_8_0 0x607A68
CDxSurface g_cTextSurface;

// FUNCTION: AOA_2_8_0 0x5530B0
// ??0CDxTextItem@@QAE@XZ
CDxTextItem::CDxTextItem() {
  m_dwId = 0u;
  m_iFont = DXFONT_BANK_GOTHIC;
  m_bLayered = true;
  m_bPrivate = 1u;
  m_iRefs = 1;
  m_cSize.Set(FONT_PAGE_SIZE, FONT_PAGE_SIZE);
  SetFormat(ALPHA_COLOR_BITS, FULL_ALPHA_BITS);
  m_dwKind = DXPAGE_TEXT;
  m_iNumber = NO_NUMBER;
}

// SYNTHETIC: AOA_2_8_0 0x553150
// ??_GCDxTextItem@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x553170
// ??1CDxTextItem@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x5531D0
// ?OnFrameMade@CDxTextItem@@UAEXPAUCDxTex@@@Z
void CDxTextItem::OnFrameMade(CDxTex* pcFrame) {
  pcFrame->m_pcSurface->FillArea(0);
}

// FUNCTION: AOA_2_8_0 0x5531F0
// ??0CDxTextMgr@@QAE@XZ
CDxTextMgr::CDxTextMgr() {
  m_pcTarget = NULL;
  m_pcImageMgr = NULL;
  m_cFonts.SetSize(FONT_COUNT);
  for (unsigned int i = 0u; i <= LAST_SMALL_FONT; i++)
    m_cFonts[i].m_cFile.Format("aoatext%d.tga", i / 2u + 1u);
  m_cFonts[DXFONT_BANK_GOTHIC].m_cName = "Bank Gothic";
  m_cFonts[DXFONT_LCD].m_cName = "LCD";
  m_cFonts[DXFONT_SMALL].m_cName = "Small Aliased";
  m_cFonts[DXFONT_SMALLEST].m_cName = "Smallest";
  m_cFonts[DXFONT_LARGE_SANS].m_cName = "LargeSans";
  m_cFonts[DXFONT_LARGE_SANS].m_cFile = "largetext.tga";
  m_cFonts[DXFONT_MEDIUM_SANS].m_cName = "MediumSans";
  m_cFonts[DXFONT_MEDIUM_SANS].m_cFile = "newtext.tga";
  m_cFonts[DXFONT_RUSSELL_SQUARE].m_cName = "RussellSquare";
  m_cFonts[DXFONT_RUSSELL_SQUARE].m_cFile = "newtext.tga";
  m_cFonts[DXFONT_LUCINDA].m_cName = "Lucinda Medium";
  m_cFonts[DXFONT_LUCINDA].m_cFile = "aoatext3.tga";
  m_dwUnused = 0u;
  m_dwUnused2 = 0u;
  m_dwUnusedYellow = UNUSED_YELLOW;
  m_dwUnusedOrange = UNUSED_ORANGE;
  m_cLayers.SetSize(1u);
  m_iLayer = 0;
}

// FUNCTION: AOA_2_8_0 0x5533F0
// ??1CDxTextMgr@@QAE@XZ
CDxTextMgr::~CDxTextMgr() {}

// FUNCTION: AOA_2_8_0 0x5534A0
// ?SetLayer@CDxTextMgr@@QAEXH@Z
void CDxTextMgr::SetLayer(int iLayer) {
  if (iLayer < (int)m_cLayers.m_uCount) m_iLayer = iLayer;
}

// FUNCTION: AOA_2_8_0 0x5534C0
// ?AddLayer@CDxTextMgr@@QAEHXZ
int CDxTextMgr::AddLayer() { return m_cLayers.Add(1u, NULL); }

// FUNCTION: AOA_2_8_0 0x5534D0
// ?GetTextSize@CDxTextMgr@@QAEPAUtagSIZE@@K@Z
SIZE* CDxTextMgr::GetTextSize(DWORD dwId) {
  CDxTextNode* pcNode = Find(dwId);
  if (pcNode == NULL) return NULL;
  return &pcNode->m_pcItem->m_size;
}

// FUNCTION: AOA_2_8_0 0x553530
// ?GetTextInfo@CDxTextMgr@@QAE_NKPAUSDxTextInfo@@@Z
bool CDxTextMgr::GetTextInfo(DWORD dwId, SDxTextInfo* psRetInfo) {
  AOA_ASSERT(psRetInfo);
  CDxTextNode* pcNode = Find(dwId);
  if (pcNode == NULL) return false;
  CDxTextItem* pcItem = pcNode->m_pcItem;
  psRetInfo->m_size.cx = pcItem->m_size.cx;
  psRetInfo->m_size.cy = pcItem->m_size.cy;
  psRetInfo->m_sMinUV = pcItem->m_sMinUV;
  psRetInfo->m_sMaxUV = pcItem->m_sMaxUV;
  psRetInfo->m_dwFrame = pcItem->GetFrame(0u)->m_dwHandle;
  return true;
}

// the DirectDraw surface that is in use of pcSurface's
inline IDirectDrawSurface7* GetDxSurface(CDxSurface* pcSurface) {
  return pcSurface->m_cSurfaceList[pcSurface->m_uActiveSurfaceIndex]
      .piDxSurface;
}

// the space between the letters of font number uFont
inline void SetFontSpacing(SDxFont& rsFont, unsigned int uFont) {
  switch ((int)uFont) {
    case DXFONT_SMALL:
      rsFont.m_iSpacing = 0;
      rsFont.m_dwUnusedSpacing = 0u;
      return;
    case DXFONT_SMALLEST:
      rsFont.m_iSpacing = 2;
      rsFont.m_dwUnusedSpacing = 0u;
      return;
  }
  rsFont.m_iSpacing = 1;
  rsFont.m_dwUnusedSpacing = 0u;
}

// Says where texts are drawn and where the pictures of the fonts are, and
// measures the letters.
// FUNCTION: AOA_2_8_0 0x5535F0
// ?SetTargets@CDxTextMgr@@QAEXPAVCDx3DSurface@@PAVCDxImageMgr@@@Z
void CDxTextMgr::SetTargets(CDx3DSurface* pTarget, CDxImageMgr* pImageMgr) {
  m_pcTarget = pTarget;
  m_pcImageMgr = pImageMgr;
  if (m_pcTarget == NULL || m_pcImageMgr == NULL) return;
  int iLeft = CELL_SIZE;
  // an empty surface like the ones of the textures for texts
  CDxTextItem cItem;
  cItem.Resize(FONT_PAGE_SIZE, FONT_PAGE_SIZE, 0);
  CDxSurface* pcCompatibleSurface = cItem.GetFrame(0u)->m_pcSurface;
#line 152
  AOA_ASSERT(pcCompatibleSurface);
  CStr cDesc(FONT_DESC_LEN);
  DxLog(g_pcGfx, "(Text Status) Compatible Surface (%s) (0x%x)",
        DxSurfaceString(&cDesc, &pcCompatibleSurface->m_cSurfaceList[0u].sDDSD),
        GetDxSurface(pcCompatibleSurface));
  g_cTextSurface.SetName("TextBlank");
  int iWidth = cItem.GetTextureRect(0u)->GetWidth();
  int iHeight = cItem.GetTextureRect(0u)->GetHeight();
  g_cTextSurface.CreateLike(GetDxSurface(pcCompatibleSurface), iWidth, iHeight,
                            false, true);
  g_cTextSurface.FillArea(0);

  // the fonts: find each letter in the picture of its font
  int iCellWidth = 0;
  int iCellHeight = 0;
  unsigned int i;
  for (i = 0u; i < m_cFonts.GetCount(); i++) {
    if (i <= LAST_SMALL_FONT) {
      iCellHeight = CELL_SIZE;
      iCellWidth = CELL_SIZE;
      iLeft = (i & 1u) * FONT_WIDTH + CELL_SIZE;
    } else if (i == DXFONT_LARGE_SANS) {
      iCellWidth = LARGE_WIDTH;
      iCellHeight = LARGE_HEIGHT;
      iLeft = 0;
    } else if (i >= DXFONT_MEDIUM_SANS) {
      iCellHeight = CELL_SIZE;
      iCellWidth = CELL_SIZE;
      iLeft = ((i - 1u) & 1u) * FONT_WIDTH;
    }
    SDxFont* psFont = &m_cFonts[i];
    SDxFont& rsFont = *psFont;
    m_cFonts[i].m_dwSurface = m_pcImageMgr->LoadPlainImage(
        rsFont.m_cFile, false, GetDxSurface(pcCompatibleSurface));
    SetFontSpacing(rsFont, i);
    CDxSurface* pcTextSurface =
        m_pcImageMgr->GetSurface(rsFont.m_dwSurface, NULL);
#line 206
    AOA_ASSERT(pcTextSurface);
    if (pcTextSurface == NULL) continue;
    if (!pcTextSurface->Lock(false, -1, NULL)) continue;
    SRect rcCell;
    rcCell.SetPosSize(iLeft, 0, iCellWidth, iCellHeight);
    // the letters stand below each other, from ! on
    BYTE ucRows = FONT_PAGE_SIZE / iCellHeight;
    int iColumns = FONT_CHARS / ucRows;
    BYTE ucFirst, ucLast;
    BYTE ucColumn = 0u;
    if (iColumns > 0) {
      BYTE ucNext = '!';
      for (; ucColumn < iColumns; ucColumn++, ucNext += ucRows) {
        rcCell.SetPos(iLeft, 0);
        if (i <= LAST_SMALL_FONT) {
          switch (ucColumn) {
            case 0u:
              ucFirst = '!';
              ucLast = '0';
              break;
            case 1u:
              ucFirst = '1';
              ucLast = '?';
              break;
            case 2u:
              ucFirst = '@';
              ucLast = 'O';
              break;
            case 3u:
              ucFirst = 'P';
              ucLast = '_';
              break;
            case 4u:
              ucFirst = '`';
              ucLast = 'o';
              break;
            case 5u:
              ucFirst = 'p';
              ucLast = '~';
              break;
          }
        } else {
          ucFirst = ucNext;
          // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
          ucLast = ucFirst + ucRows - 1u;
#else
          ucLast = ucNext + ucRows - 1u;
#endif
        }
        for (BYTE c = ucFirst; c <= ucLast; c++) {
          SDxGlyph& rsGlyph = rsFont.m_cGlyphs[c];
          TrimGlyph(pcTextSurface, &rcCell, &rsGlyph.m_rc);
          rsGlyph.m_sSize.Set(rsGlyph.m_rc.GetWidth(),
                              rsGlyph.m_rc.GetHeight());
          rcCell.top += iCellHeight;
          rcCell.bottom += iCellHeight;
        }
        iLeft += iCellWidth;
      }
    }
    // the blank is an empty place at the lower right
    SDxGlyph& rsSpace = rsFont.m_cGlyphs[' '];
    rsSpace.m_sSize.Set(SPACE_WIDTH, iCellHeight);
    rsSpace.m_rc.SetOrigin(FONT_PAGE_SIZE - 1 - iCellWidth,
                           FONT_PAGE_SIZE - 1 - iCellHeight);
    rsSpace.m_rc.SetSize(rsSpace.m_sSize.cx, rsSpace.m_sSize.cy);
    pcTextSurface->Unlock(-1, NULL);
  }
  // texts that there are already take the new fonts
#if AOA_VERSION >= AOA_2_9_2
  for (i = 0u; i < m_cFonts.GetCount(); i++) {
#else
  for (i = 0u; i < m_cFonts.m_uCount; i++) {
#endif
    CDxTextNode* pcNode = m_cFonts[i].m_cItems.m_pcFirstNode;
    SDxFont& rsFont = m_cFonts[i];
    CDxSurface* pcCompatibleSurface =
        m_pcImageMgr->GetSurface(rsFont.m_dwSurface, NULL);
#line 272
    AOA_ASSERT(pcCompatibleSurface);
    if (pcCompatibleSurface == NULL) continue;
    for (; pcNode != NULL; pcNode = pcNode->m_pcNext)
      pcNode->m_pcItem->SetSurface(pcCompatibleSurface);
  }
}

// FUNCTION: AOA_2_8_0 0x553C10
// ?RestoreSurfaces@CDxTextMgr@@QAEXXZ
void CDxTextMgr::RestoreSurfaces() {
  g_cLog.Printf("Debug (CDxTextMgr::RestoreSurfaces)...");
  if (g_cTextSurface.Reset(false, 0)) g_cTextSurface.FillArea(0);
  for (unsigned int i = 0u; i < m_cFonts.m_uCount; i++) {
    for (CDxTextNode* pcNode = m_cFonts[i].m_cItems.m_pcFirstNode;
         pcNode != NULL; pcNode = pcNode->m_pcNext)
      RenderText(pcNode->m_pcItem, false);
  }
}

// FUNCTION: AOA_2_8_0 0x553C90
// ?FindTextA@CDxTextMgr@@QAEKPBDH@Z
DWORD CDxTextMgr::FindText(const char* pcText, int iFont) {
  for (CDxTextNode* pcNode = m_cFonts[iFont].m_cItems.m_pcFirstNode;
       pcNode != NULL; pcNode = pcNode->m_pcNext) {
    if (!pcNode->m_pcItem->m_bPrivate && pcText &&
        pcNode->m_pcItem->m_cText == pcText)
      break;
  }
  if (pcNode) {
    pcNode->m_pcItem->m_iRefs++;
    return pcNode->m_pcItem->m_dwId;
  }
  CDxTextItem* pcItem = NewItem(iFont);
  pcItem->m_iFont = iFont;
  pcItem->m_bPrivate = false;
  pcItem->m_bLayered = false;
  pcItem->m_iRefs = 1;
  if (m_pcTarget)
    pcItem->SetSurface(
        m_pcImageMgr->GetSurface(m_cFonts[iFont].m_dwSurface, NULL));
  pcItem->m_cText = pcText;
  RenderText(pcItem, true);
  pcItem->GetFrameRect(0u);
  return pcItem->m_dwId;
}

// FUNCTION: AOA_2_8_0 0x553E20
// ?CreateText@CDxTextMgr@@QAEKPBDH_NH@Z
DWORD CDxTextMgr::CreateText(const char* pcText, int iFont, bool bLayered,
                             int iWidth) {
  CDxTextItem* pcItem = NewItem(iFont);
  pcItem->m_iFont = iFont;
  pcItem->m_bLayered = bLayered;
  pcItem->m_bPrivate = true;
  pcItem->m_iRefs = 1;
  SIZE* pSize = &pcItem->m_size;
  if (pcText) {
    pcItem->m_cText = pcText;
    Measure(pcText, &m_cFonts[iFont], pSize);
    if (iWidth > pSize->cx) pSize->cx = iWidth;
  } else {
    Measure("Q", &m_cFonts[iFont], pSize);
    pSize->cx = iWidth;
  }
  if (m_pcTarget) {
    pcItem->SetSurface(
        m_pcImageMgr->GetSurface(m_cFonts[iFont].m_dwSurface, NULL));
    pcItem->Resize(pSize->cx, pSize->cy, 0);
  }
  if (pcText) RenderText(pcItem, false);
  return pcItem->m_dwId;
}

// FUNCTION: AOA_2_8_0 0x553F60
// ?SetText@CDxTextMgr@@QAEXKPBD@Z
void CDxTextMgr::SetText(DWORD dwId, const char* pcText) {
  CDxTextNode* pcNode = Find(dwId);
  if (pcNode == NULL) return;
  CDxTextItem* pcItem = pcNode->m_pcItem;
  if (!(pcItem->m_cText == pcText)) {
    pcItem->m_cText = pcText ? pcText : " ";
    RenderText(pcItem, false);
  }
}

// FUNCTION: AOA_2_8_0 0x554030
// ?PlaceNumber@CDxTextMgr@@QAEXHKHKKPAUtagPOINT@@_NH@Z
void CDxTextMgr::PlaceNumber(int iLayer, DWORD dwId, int iValue, DWORD dwColor,
                             DWORD dwUnused, POINT* ppt, bool bLinear,
                             int iAlign) {
  CDxTextNode* pcNode = Find(dwId);
  if (pcNode == NULL) return;
  CDxTextItem* pcItem = pcNode->m_pcItem;
  if (pcItem->m_iNumber != iValue) {
    pcItem->m_cText.Format("%d", iValue);
    RenderText(pcItem, false);
    pcItem->m_iNumber = iValue;
  }
  PlaceText(iLayer, pcItem, dwColor, dwUnused, ppt, bLinear, iAlign);
}

// FUNCTION: AOA_2_8_0 0x5540E0
// ?PlaceText@CDxTextMgr@@QAEXHKPBDKKPAUtagPOINT@@_NH@Z
void CDxTextMgr::PlaceText(int iLayer, DWORD dwId, const char* pcText,
                           DWORD dwColor, DWORD dwUnused, POINT* ppt,
                           bool bLinear, int iAlign) {
  CDxTextNode* pcNode = Find(dwId);
  if (pcNode == NULL) return;
  if (pcText != NULL) {
    CDxTextItem* pcItem = pcNode->m_pcItem;
    if (!(pcItem->m_cText == pcText)) {
      pcItem->m_cText = pcText;
      RenderText(pcItem, !pcItem->m_bPrivate);
    }
  }
  PlaceText(iLayer, pcNode->m_pcItem, dwColor, dwUnused, ppt, bLinear, iAlign);
}

// the batch of the texture dwTex, made if there is none
static inline CGfxList* GetBatch(CLinkIDList<CGfxList>* pcBatches, int iFilter,
                                 unsigned int dwTex) {
  unsigned int dwTexture = dwTex;
#if AOA_VERSION >= AOA_2_9_2
  CGfxList* pcFVF = pcBatches[iFilter].GetItem(dwTexture);
  if (pcFVF == NULL) {
    CLinkIDNode<CGfxList, unsigned int>* pcBatch = pcBatches[iFilter].AddNode();
#else
  CLinkIDNode<CGfxList, unsigned int>* pcBatch =
      pcBatches[iFilter].Find(dwTexture);
  CGfxList* pcFVF;
  if (pcBatch == NULL || (pcFVF = pcBatch->m_pcItem) == NULL) {
    pcBatch = pcBatches[iFilter].AddNode();
#endif
    pcBatch->SetNodeID(dwTexture);
    pcFVF = pcBatch->m_pcItem;
    pcFVF->m_ePrimType = D3DPT_TRIANGLELIST;
    pcFVF->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    pcFVF->SetTexCount(1u);
    pcFVF->Rebuild();
  }
  return pcFVF;
}

// FUNCTION: AOA_2_8_0 0x5541E0
// ?PlaceText@CDxTextMgr@@QAEXHPAVCDxTextItem@@KKPAUtagPOINT@@_NH@Z
void CDxTextMgr::PlaceText(int iLayer, CDxTextItem* pcItem, DWORD dwColor,
                           DWORD dwUnused, POINT* ppt, bool bLinear,
                           int iAlign) {
  SRect* prcFrame = pcItem->GetFrameRect(0u);
  int iWidth = prcFrame->right - prcFrame->left + 1;
  if (pcItem->m_size.cx < iWidth) iWidth = pcItem->m_size.cx;
  SRect rc;
  rc.SetOrigin(ppt->x, ppt->y);
  int iHeight = pcItem->m_size.cy;
  switch (iAlign) {
    case DXTEXT_RIGHT:
      rc.left -= iWidth;
      break;
    case DXTEXT_CENTER:
      rc.left -= iWidth >> 1;
      break;
  }
  rc.right = rc.left + iWidth - 1;
  rc.bottom = rc.top + iHeight - 1;
  if (pcItem->m_bLayered) {
    CLinkIDNode<SDxTextDraw, unsigned int>* pcNode =
        m_cLayers[iLayer].m_cDraws.Find(pcItem->m_dwId);
    if (pcNode == NULL) {
      pcNode = m_cLayers[iLayer].m_cDraws.AddNode();
      pcNode->SetNodeID(pcItem->m_dwId);
    }
    SDxTextDraw* psDraw = pcNode->m_pcItem;
    psDraw->m_dwTextId = pcItem->m_dwId;
    psDraw->m_dwColor = dwColor;
    psDraw->m_rc.left = rc.left;
    psDraw->m_rc.top = rc.top;
    psDraw->m_rc.right = rc.right;
    psDraw->m_rc.bottom = rc.bottom;
    psDraw->m_iFilter = bLinear ? TEXT_FILTER_LINEAR : TEXT_FILTER_POINT;
    return;
  }
  CGfxList* pcFVF =
      GetBatch(m_acBatches, bLinear ? TEXT_FILTER_LINEAR : TEXT_FILTER_POINT,
               pcItem->GetFrame(0u)->m_dwHandle);
#line 607
  AOA_ASSERT(pcFVF);
  int iVertex = pcFVF->AddRect(true);
  pcFVF->SetColor(iVertex, RECT_CORNERS, dwColor);
  pcFVF->SetPosition(iVertex, &rc, 0, 1.0f);
  pcFVF->SetTexCoords(iVertex, 0, &pcItem->m_sMinUV.u, &pcItem->m_sMaxUV.u);
}

// FUNCTION: AOA_2_8_0 0x5543E0
// ?RemoveText@CDxTextMgr@@QAEXK@Z
void CDxTextMgr::RemoveText(DWORD dwId) {
  CDxTextNode* pcNode = Find(dwId);
  CDxTextItem* pcItem = pcNode->m_pcItem;
  if (pcItem->m_iRefs > 0) pcItem->m_iRefs--;
  CLinkIDNode<SDxTextDraw, unsigned int>* pcDraw;
  for (pcDraw = m_cLayers[m_iLayer].m_cDraws.m_pcFirstNode; pcDraw != NULL;
       pcDraw = pcDraw->m_pcNext) {
    if (pcDraw->m_cID == dwId) {
      if (pcDraw) delete pcDraw;
      break;
    }
  }
  if (pcNode->m_pcItem->m_iRefs <= 0 && pcNode) delete pcNode;
}

// FUNCTION: AOA_2_8_0 0x554480
// ?Measure@CDxTextMgr@@QAEXPBDHPAUtagSIZE@@@Z
void CDxTextMgr::Measure(const char* pcText, int iFont, SIZE* pSize) {
  Measure(pcText, &m_cFonts[iFont], pSize);
}

// FUNCTION: AOA_2_8_0 0x5544A0
// ?Measure@CDxTextMgr@@QAEXPBDPAUSDxFont@@PAUtagSIZE@@@Z
void CDxTextMgr::Measure(const char* pcText, SDxFont* psFont, SIZE* pSize) {
  unsigned int uLen = pcText ? strlen(pcText) : 0u;
  int iHeight = 0, iWidth = 0;
  pSize->cx = 0;
  pSize->cy = 0;
  for (unsigned int i = 0u; i < uLen; i++) {
    unsigned char c = pcText[i];
    SDxGlyph* psGlyph =
        &psFont->m_cGlyphs.m_pacList[c >= ASCII_CHARS ? '*' : c];
    if (iHeight < psGlyph->m_sSize.cy) iHeight = psGlyph->m_sSize.cy;
    iWidth += psGlyph->m_sSize.cx + psFont->m_iSpacing;
  }
  if (uLen != 0u) iWidth -= psFont->m_iSpacing;
  pSize->cy = iHeight;
  pSize->cx = iWidth;
}

// FUNCTION: AOA_2_8_0 0x554540
// ?RenderText@CDxTextMgr@@QAEXPAVCDxTextItem@@_N@Z
void CDxTextMgr::RenderText(CDxTextItem* pcItem, bool bResize) {
  if (m_pcTarget == NULL || m_pcImageMgr == NULL || !g_pcGfx->m_bActive) return;
  Measure(pcItem->m_cText, &m_cFonts[pcItem->m_iFont], &pcItem->m_size);
  if (bResize) pcItem->Resize(pcItem->m_size.cx, pcItem->m_size.cy, 0);
  CDxTex* psFrame = pcItem->GetFrame(0u);
  CDxSurface* pcSurface = psFrame->m_pcSurface;
  SRect* prc = pcItem->GetFrameRect(0u);
  int iWidth = prc->right - prc->left + 1;
  ClearTextSurface(pcSurface, prc);
  ComposeTextTexture(&pcItem->m_cText, pcSurface, prc, pcItem->m_iFont, false);
  int iUsed = iWidth;
  if (iWidth >= pcItem->m_size.cx) iUsed = pcItem->m_size.cx;
  SRect* prcTex = pcItem->GetTextureRect(0u);
  float fTexW = (float)(prcTex->right - prcTex->left + 1);
  float fTexH = (float)(prcTex->bottom - prcTex->top + 1);
  pcItem->m_sMaxUV.u = pcItem->m_sMinUV.u = prc->left / fTexW;
  pcItem->m_sMaxUV.v = pcItem->m_sMinUV.v = prc->top / fTexH;
  pcItem->m_sMaxUV.u += iUsed / fTexW;
  pcItem->m_sMaxUV.v += pcItem->m_size.cy / fTexH;
}

// FUNCTION: AOA_2_8_0 0x554680
// ?ClearTextSurface@CDxTextMgr@@QAEXPAVCDxSurface@@PAUSRect@@@Z
void CDxTextMgr::ClearTextSurface(CDxSurface* pcSurface, SRect* prc) {
  HRESULT hr = pcSurface->Fill(prc, 0);
  if (hr != DD_OK)
    g_cLog.Printf(
        "Warning (CDxTextMgr::ClearTextSurface) clear failed HRESULT(%s).",
        DxErrorString(hr));
}

// FUNCTION: AOA_2_8_0 0x5546C0
// ?DrawAligned@CDxTextMgr@@QAEXPAVCStr@@PAVCDxSurface@@USRect@@H_NH@Z
void CDxTextMgr::DrawAligned(CStr* pcText, CDxSurface* pcSurface, SRect rc,
                             int iFont, bool bClear, int iAlign) {
  SIZE size;
  Measure(pcText->Str(), iFont, &size);
  if (bClear) pcSurface->Fill(&rc, 0);
  if (iAlign == DXTEXT_CENTER) {
    if (size.cx < rc.right - rc.left + 1)
      rc.left += (rc.right - rc.left - size.cx + 1) >> 1;
  } else if (iAlign == DXTEXT_RIGHT) {
    if (size.cx < rc.right - rc.left + 1) rc.left = rc.right - size.cx + 1;
  }
  ComposeTextTexture(pcText, pcSurface, &rc, iFont, false);
}

// FUNCTION: AOA_2_8_0 0x554780
// ?ComposeTextTexture@CDxTextMgr@@QAEXPAVCStr@@PAVCDxSurface@@PAUSRect@@H_N@Z
void CDxTextMgr::ComposeTextTexture(CStr* pcText, CDxSurface* pcSurface,
                                    SRect* prc, int iFont, bool bClear) {
  if (pcSurface == NULL || m_pcImageMgr == NULL) return;
  SDxFont* psFont = &m_cFonts[iFont];
  CDxSurface* pcFontSurface =
      m_pcImageMgr->GetSurface(psFont->m_dwSurface, NULL);
  if (pcFontSurface == NULL) return;
  // an empty background
  if (bClear) {
    CSize cSize(prc->right - prc->left + 1, prc->bottom - prc->top + 1);
    if (cSize.cx == 0 || cSize.cy == 0) {
      g_cLog.Printf(
          "Error (ComposeTextTexture) String(%s) invalid tgtrect(%d %d %d %d)",
          pcText->Str(), prc->left, prc->top, prc->right, prc->bottom);
      return;
    }
    HRESULT hr = pcSurface->Fill(prc, 0);
    if (hr != DD_OK)
      g_cLog.Printf(
          "(Warning) Text texture background erase blt failed HRESULT(%s). "
          "TgtPos(%d %d)",
          DxErrorString(hr), prc->left, prc->right);
  }
  int iWidth = prc->right - prc->left + 1;
  const char* pcChars = pcText->Str();
  POINT pt;
  pt.x = prc->left;
  pt.y = prc->top;
  int lFillHeight = prc->bottom - prc->top + 1;
  bool bCut = false;
  int iDotWidth = psFont->m_cGlyphs['.'].m_sSize.cx;
  int iLast = pcText->GetLength() - 1u;
  int i = 0;
  // letter by letter; a text that is too long ends in a dot
  while (!bCut) {
    if (i > iLast) break;
    unsigned char c = pcChars[i];
    SDxGlyph* psGlyph = &psFont->m_cGlyphs[c >= ASCII_CHARS ? '*' : c];
    int iGlyphWidth = psGlyph->m_sSize.cx;
    int iX = pt.x - prc->left;
    if (iX + iGlyphWidth > iWidth) {
      if (iX + iDotWidth > iWidth) return;
      bCut = true;
      psGlyph = &psFont->m_cGlyphs['.'];
    }
    SRect rcSource;
    rcSource = psGlyph->m_rc;
    if (psGlyph->m_sSize.cy > lFillHeight)
      rcSource.bottom = rcSource.top + lFillHeight - 1;
    rcSource.bottom &= ~1;
    HRESULT hr = pcFontSurface->Blit(pcSurface, &pt, &rcSource);
    if (hr != DD_OK)
      g_cLog.Printf(
          "(Warning) BltFastToSurface for Text construction failed HRESULT(%s) "
          "lFillHeight(%d) (%c) Rect(%d %d %d %d) btm(%d)",
          DxErrorString(hr), lFillHeight, pcChars[i], rcSource.left,
          rcSource.top, rcSource.right, rcSource.bottom, psGlyph->m_rc.bottom);
    pt.x += iGlyphWidth + psFont->m_iSpacing;
    i++;
  }
}

// FUNCTION: AOA_2_8_0 0x5549F0
// ?TrimGlyph@CDxTextMgr@@QAEXPAVCDxSurface@@PAUSRect@@1@Z
void CDxTextMgr::TrimGlyph(CDxSurface* pcSurface, SRect* prcCell,
                           SRect* prcGlyph) {
  int iMinX = prcCell->right;
  int iMinY = prcCell->bottom;
  int iMaxX = prcCell->left;
  int iMaxY = prcCell->top;
  DWORD dwMask = ~pcSurface->GetSurface(ACTIVE_SURFACE).m_sAlpha.m_dwMask;
  if (pcSurface->GetSurface(ACTIVE_SURFACE).m_sAlpha.m_dwMask == 0u) {
    if (pcSurface->m_uBitCount == ALPHA_COLOR_BITS)
      dwMask = COLOR_RGB_MASK;
    else {
      DWORD dwBitCounts = pcSurface->GetSurface(ACTIVE_SURFACE).m_dwBitCounts;
      if (dwBitCounts == BITCOUNTS_4444)
        dwMask = RGB_MASK_4444;
      else if (dwBitCounts == BITCOUNTS_1555)
        dwMask = RGB_MASK_1555;
    }
  } else if (pcSurface->m_uBitCount <= HIGH_COLOR_BITS)
    dwMask &= PIXEL_16BIT_MASK;
  for (int y = prcCell->top; y <= prcCell->bottom; y++) {
    for (int x = prcCell->left; x <= prcCell->right; x++) {
      if (pcSurface->GetPixel(x, y) & dwMask) {
        if (x < iMinX) iMinX = x;
        if (x > iMaxX) iMaxX = x;
        if (y < iMinY) iMinY = y;
        if (y > iMaxY) iMaxY = y;
      }
    }
  }
  if (iMinX > iMaxX) {
    int iSwap = iMinX;
    iMinX = iMaxX;
    iMaxX = iSwap;
  }
  if (iMaxY < prcCell->bottom) iMaxY = prcCell->bottom;
  prcGlyph->Set(iMinX, prcCell->top, iMaxX, iMaxY);
}

// the batch that a string on a layer goes to
static inline CGfxList* GetDrawBatch(CLinkIDList<CGfxList>* pcBatches,
                                     const SDxTextDraw* psDraw,
                                     CDxTextItem* pcItem) {
  return GetBatch(pcBatches, psDraw->m_iFilter, pcItem->GetTexID());
}

// Draws the texts of the present layer, all with the same texture at once.
// FUNCTION: AOA_2_8_0 0x554B50
// ?Draw@CDxTextMgr@@QAEXPAUIDirect3DDevice7@@@Z
void CDxTextMgr::Draw(IDirect3DDevice7* piDevice) {
  if (m_pcImageMgr == NULL) return;

  // queue a quad for every string on the current layer, batched by texture
  for (CLinkIDNode<SDxTextDraw, unsigned int>* pcDrawNode =
           m_cLayers[m_iLayer].m_cDraws.m_pcFirstNode;
       pcDrawNode != NULL; pcDrawNode = pcDrawNode->GetNext()) {
    SDxTextDraw* psDraw = pcDrawNode->GetItem();
    CDxTextNode* pcNode = Find(psDraw->m_dwTextId);
    if (pcNode != NULL) {
      CDxTextItem* pcItem = pcNode->m_pcItem;
      if (pcItem->m_bLayered) {
#if AOA_VERSION >= AOA_2_9_2
        CGfxList* pcFVF =
            GetBatch(m_acBatches, psDraw->m_iFilter, pcItem->GetTexID());
#else
        CGfxList* pcFVF = GetDrawBatch(m_acBatches, psDraw, pcItem);
#endif
#line 999
        AOA_ASSERT(pcFVF);
        int iVertex = pcFVF->AddRect(true);
        pcFVF->SetColor(iVertex, RECT_CORNERS, psDraw->m_dwColor);
        pcFVF->SetPosition(iVertex, &psDraw->m_rc, 0, 1.0f);
        pcFVF->SetTexCoords(iVertex, 0, &pcItem->m_sMinUV.u,
                            &pcItem->m_sMaxUV.u);
      }
    }
  }

  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  CDxStageStates* pcStage = &m_pcTarget->m_cStageStates;
  pcStage->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  pcStage->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  pcStage->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStage->Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  pcStage->Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  pcStage->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

  for (unsigned int i = 0u; i < TEXT_FILTERS; i++) {
    if (m_acBatches[i].m_uNodeCount == 0u) continue;
    switch (i) {
      case TEXT_FILTER_POINT:
        pcStage->Set(0u, D3DTSS_MINFILTER, D3DTFN_POINT);
        pcStage->Set(0u, D3DTSS_MAGFILTER, D3DTFG_POINT);
        break;
      case TEXT_FILTER_LINEAR:
        pcStage->Set(0u, D3DTSS_MINFILTER, D3DTFN_LINEAR);
        pcStage->Set(0u, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
        break;
    }
    for (CLinkIDNode<CGfxList, unsigned int>* pcBatch =
             m_acBatches[i].m_pcFirstNode;
         pcBatch != NULL; pcBatch = pcBatch->GetNext()) {
      if (pcBatch->GetItem()->GetVertexCount() != 0u) {
        m_pcImageMgr->SetCurrentTexture(pcBatch->GetNodeID(), 0, 0);
        pcBatch->GetItem()->Draw(piDevice, 0u);
      }
      pcBatch->GetItem()->Empty();
    }
  }
}

// Template instantiations emitted in this obj (code in UtilCode\LinkList.hpp):
// TEMPLATE: AOA_2_8_0 0x5553B0
// ?AddNode@?$CLinkIDList@VCDxTextItem@@I@@QAEPAV?$CLinkIDNode@VCDxTextItem@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x5559F0
// ?Add@?$CVarArray@USDxGlyph@@@@QAEIIPBUSDxGlyph@@@Z
// TEMPLATE: AOA_2_8_0 0x555820
// ?Remove@?$CVarArray@USDxFont@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x555BA0
// ?Add@?$CVarArray@USDxFont@@@@QAEIIPBUSDxFont@@@Z
// FUNCTION: AOA_2_8_0 0x555EC0
// ??0SDxFont@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x555110
// ??1?$CVarArray@USDxFont@@@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x555510
// ??_G?$CLinkIDNode@VCDxTextItem@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F638
// class CLinkIDNode<CDxTextItem, unsigned int>
// TEMPLATE: AOA_2_8_0 0x554E20
// ?AddNode@?$CLinkIDList@VCGfxList@@I@@QAEPAV?$CLinkIDNode@VCGfxList@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x555150
// ??_G?$CLinkIDNode@VCGfxList@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F628
// class CLinkIDNode<CGfxList, unsigned int>
// TEMPLATE: AOA_2_8_0 0x554F80
// ?AddNode@?$CLinkIDList@USDxTextDraw@@I@@QAEPAV?$CLinkIDNode@USDxTextDraw@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x555280
// ??_G?$CLinkIDNode@USDxTextDraw@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F630
// class CLinkIDNode<SDxTextDraw, unsigned int>

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// TEMPLATE: AOA_2_8_0 0x555640
// ?Add@?$CVarArray@USLayer@CDxTextMgr@@@@QAEIIPBUSLayer@CDxTextMgr@@@Z

// FUNCTION: AOA_2_8_0 0x556090
// ??1SDxFont@@QAE@XZ

// TEMPLATE: AOA_2_8_0 0x5550D0
// ??1?$CVarArray@USLayer@CDxTextMgr@@@@QAE@XZ

// TEMPLATE: AOA_2_8_0 0x555F70
// ?Remove@?$CVarArray@USDxGlyph@@@@QAEXJJ@Z

// Compiled from headers in this file:
// TEMPLATE: AOA_2_8_0 0x441AA0
// ?SetNodeID@?$CLinkIDNode@USDxTextDraw@@I@@UAEXABI@Z
// FUNCTION: AOA_2_8_0 0x556080
// ??0SLayer@CDxTextMgr@@QAE@XZ

// g_cTextSurface's; here since a line more above moves the asserts
// SYNTHETIC: AOA_2_9_2 0x55B8D0
// $E
// SYNTHETIC: AOA_2_9_2 0x55B8E0
// $E
