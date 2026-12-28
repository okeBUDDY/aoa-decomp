#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTextBox.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxTextBox.cpp"
#endif
// A window with one text on the 3D screen (original:
// D:\dv\aoa\src\DirectXCode\DxTextBox.cpp, 0x5529E0-0x553075).
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "DxWin.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define DEFAULT_BOX_TEXT_COLOR 255u, 0u, 0u, 255u

// FUNCTION: AOA_2_8_0 0x5529E0
// ??0CDxWinText@@QAE@XZ
CDxWinText::CDxWinText() : CGfxWin(NULL) {
  m_sTextColor.Set(DEFAULT_BOX_TEXT_COLOR);
  m_iFont = DXFONT_SMALL;
  m_iAlign = DXTEXT_LEFT;
  m_sTextSize.Set(0, 0);
  m_pcBlock = NULL;
  m_pcFrame = NULL;
  m_psTexBlock = NULL;
  m_iBlock = 0;
  m_bRedraw = false;
  SetDrag(false, false);
  SetCanFocus(false);
  Show(true);
  Attach(this);
}

// SYNTHETIC: AOA_2_8_0 0x552AE0
// ??_GCDxWinText@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x552B00
// ??1CDxWinText@@UAE@XZ
CDxWinText::~CDxWinText() {
  if (m_iBlock) m_pcBlock->Remove(m_iBlock);
  if (m_pcFrame && m_psTexBlock) m_pcFrame->FreeUse(m_psTexBlock->uId);
}

// FUNCTION: AOA_2_8_0 0x552BA0
// ?SetBlock@CDxWinText@@QAEXPAVCDxFVFBlock@@PAUCDxTex@@@Z
void CDxWinText::SetBlock(CDxFVFBlock* pcBlock, CDxTex* pcFrame) {
  m_pcBlock = pcBlock;
  if (m_bVisible && !m_cText.IsEmpty()) AddBlock();
  m_pcFrame = pcFrame;
  m_bRedraw = !IsStrEmpty(m_cText);
}

// FUNCTION: AOA_2_8_0 0x552C30
// ?SetText@CDxWinText@@QAEXPBD@Z
void CDxWinText::SetText(const char* pcText) {
  if (m_cText != pcText) {
    m_cText = pcText;
    m_bRedraw = true;
    if (!m_iBlock && m_bVisible && m_pcBlock) {
      AddBlock();
      PlaceBlock();
    }
  }
}

// FUNCTION: AOA_2_8_0 0x552CE0
// ?SetColor@CDxWinText@@QAEXPBUSWinColor@@@Z
void CDxWinText::SetColor(const SWinColor* psColor) {
  m_sTextColor = *psColor;
  if (m_iBlock) m_pcBlock->SetColor(m_iBlock, &m_sTextColor);
}

// FUNCTION: AOA_2_8_0 0x552D10
// ?SetFont@CDxWinText@@QAEXH@Z
void CDxWinText::SetFont(int iFont) {
  if (m_iFont != iFont) {
    m_iFont = iFont;
    m_bRedraw = true;
  }
}

// FUNCTION: AOA_2_8_0 0x552D30
// ?SetAlign@CDxWinText@@QAEXH@Z
void CDxWinText::SetAlign(int iAlign) {
  if (m_iAlign != iAlign) {
    m_iAlign = iAlign;
    m_bRedraw = true;
  }
}

inline bool CDxWinText::CheckTexBlock() {
  if (!m_psTexBlock) return false;
  if (m_pcFrame->Fits(m_psTexBlock->uId, m_sTextSize.x, m_sTextSize.y, 1))
    return true;
  m_pcFrame->FreeUse(m_psTexBlock->uId);
  return false;
}

// FUNCTION: AOA_2_8_0 0x552D50
// ?Update@CDxWinText@@UAEXXZ
void CDxWinText::Update() {
  if (!m_bRedraw || !m_pcFrame || !m_iBlock) return;
  CDxTextMgr* pcTextMgr = g_pcGfx->m_pcTextMgr;
  CDxSurface* pcSurface = m_pcFrame->m_pcSurface;
  m_sTextSize.Set(1, 1);
  pcTextMgr->Measure(m_cText, m_iFont, (SIZE*)&m_sTextSize);
  if (!CheckTexBlock())
    m_psTexBlock = m_pcFrame->Alloc(m_sTextSize.x, m_sTextSize.y, 0);
#line 131
  AOA_ASSERT(m_psTexBlock);
  SRect rcText = m_psTexBlock->rcArea;
  rcText.right = rcText.left + m_sTextSize.x - 1;
  rcText.bottom = rcText.top + m_sTextSize.y - 1;
  if (!m_cText.IsEmpty())
    pcTextMgr->ComposeTextTexture(&m_cText, pcSurface, &rcText, m_iFont, true);
  else
    pcTextMgr->ClearTextSurface(pcSurface, &rcText);
  m_pcBlock->SetTex(m_iBlock, &rcText, pcSurface->m_dwSurfWidth,
                    pcSurface->m_dwSurfHeight);
  PlaceBlock();
  m_bRedraw = false;
}

// FUNCTION: AOA_2_8_0 0x552F00
// ?PlaceBlock@CDxWinText@@QAEXXZ
void CDxWinText::PlaceBlock() {
  if (m_iBlock && m_psTexBlock) {
    SRect sRect;
    GetInnerScreenRect(&sRect);
    sRect.SetSize(m_psTexBlock->rcArea.right - m_psTexBlock->rcArea.left + 1,
                  m_psTexBlock->rcArea.bottom - m_psTexBlock->rcArea.top + 1);
    if (m_iAlign == DXTEXT_CENTER)
      sRect.Offset((m_sInner.GetWidth() - m_sTextSize.x) >> 1,
                   (m_sInner.GetHeight() - m_sTextSize.y) >> 1);
    m_pcBlock->SetRect(m_iBlock, &sRect);
  }
}

// FUNCTION: AOA_2_8_0 0x552FE0
// ?OnWinScreenMoved@CDxWinText@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxWinText::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  PlaceBlock();
}

// FUNCTION: AOA_2_8_0 0x552FF0
// ?OnWinSized@CDxWinText@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxWinText::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {
  PlaceBlock();
}

// FUNCTION: AOA_2_8_0 0x553000
// ?WinChangedVisibile@CDxWinText@@UAEXPAUSWinRef@@_N@Z
void CDxWinText::WinChangedVisibile(SWinRef* pcRef, bool bOn) {
  if (bOn) {
    if (!m_iBlock && m_pcBlock && !m_cText.IsEmpty()) {
      m_iBlock = m_pcBlock->AddRects(1, 0);
      m_pcBlock->SetColor(m_iBlock, &m_sTextColor);
      PlaceBlock();
    } else
      m_pcBlock->Show(m_iBlock);
  } else if (m_iBlock)
    m_pcBlock->Hide(m_iBlock);
}
