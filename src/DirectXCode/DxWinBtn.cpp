// A button on the 3D screen (DirectXCode, 0x561BC0-0x56231C; no assert names
// the file).
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "DxWin.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define BUTTON_FONT DXFONT_LUCINDA
#define DEFAULT_BUTTON_COLOR 255u, 255u, 255u, 255u
#define HOVER_TEXT_COLOR 255u, 255u, 0u, 255u
#define DOWN_TEXT_COLOR 0u, 255u, 0u, 255u
#define BUTTON_TEXT_COLOR 0xADu, 0xFFu, 0xB0u, 0xFFu

// FUNCTION: AOA_2_8_0 0x561BC0
// ??0CDxWinBtn@@QAE@XZ
CDxWinBtn::CDxWinBtn() : CWinBtn(NULL) {
  SetName("DxWinBtn");
  m_pcBlock = NULL;
  m_iBlock = 0;
  Attach(this);
  for (int i = 0; i < DXBTN_STATES; i++) {
    m_asStates[i].m_sColor.Set(DEFAULT_BUTTON_COLOR);
    m_asStates[i].m_sTex.SetAll(0, 0, 0, 0);
    m_asStates[i].m_bTex = false;
    m_asStates[i].m_bColor = false;
  }
  m_asStates[DXBTN_HOVER].m_sTextColor.Set(HOVER_TEXT_COLOR);
  m_asStates[DXBTN_DOWN].m_sTextColor.Set(DOWN_TEXT_COLOR);
  m_asStates[DXBTN_UP].m_sTextColor.Set(DEFAULT_BUTTON_COLOR);
  m_cText.Show(false);
  m_bFrame = false;
}

// FUNCTION: AOA_2_8_0 0x561D00
// ??1CDxWinBtn@@UAE@XZ
CDxWinBtn::~CDxWinBtn() {
  if (m_pcBlock && m_iBlock) m_pcBlock->Remove(m_iBlock);
}

// FUNCTION: AOA_2_8_0 0x561DB0
// ?SetBlock@CDxWinBtn@@QAEXPAVCDxFVFBlock@@PAUCDxTex@@PBUSWinPoint@@@Z
void CDxWinBtn::SetBlock(CDxFVFBlock* pcBlock, CDxTex* pcFrame,
                         const SWinPoint* psTexSize) {
  if (m_pcBlock == pcBlock) return;
  if (m_pcBlock && m_iBlock) m_pcBlock->Remove(m_iBlock);
  m_pcBlock = pcBlock;
  m_iBlock = pcBlock->AddRects(1, 0);
  if (!m_bVisible)
    m_pcBlock->Hide(m_iBlock);
  else
    m_pcBlock->Show(m_iBlock);
  if (pcFrame) {
    int iWidth = pcFrame->m_pcSurface->m_dwSurfWidth;
    int iHeight = pcFrame->m_pcSurface->m_dwSurfHeight;
    m_iTexWidth = iWidth;
    m_iTexHeight = iHeight;
  } else {
    m_iTexWidth = psTexSize->x;
    m_iTexHeight = psTexSize->y;
  }
  int iState = GetState();
  m_pcBlock->SetColor(m_iBlock, &m_asStates[iState].m_sColor);
  m_pcBlock->SetTex(m_iBlock, &m_asStates[iState].m_sTex, m_iTexWidth,
                    m_iTexHeight);
  m_pcBlock->SetRect(m_iBlock, &m_sScreen);
  if (pcFrame) {
    m_cText.SetSize(m_sWindow.GetWidth(), m_sWindow.GetHeight());
    m_cText.SetFont(BUTTON_FONT);
    m_cText.SetColor(&SWinColor(BUTTON_TEXT_COLOR));
    m_cText.SetBlock(pcBlock, pcFrame);
    m_cText.SetAlign(DXTEXT_CENTER);
    AddChild(&m_cText, false);
  }
}

// FUNCTION: AOA_2_8_0 0x561F40
// ?SetState@CDxWinBtn@@QAEXHPBUSWinColor@@PBUSRect@@0@Z
void CDxWinBtn::SetState(int iState, const SWinColor* psColor,
                         const SRect* psTex, const SWinColor* psTextColor) {
  if ((unsigned int)iState >= DXBTN_STATES || !m_pcBlock || !m_iBlock) return;
  int iNow = GetState();
  if (psColor) {
    (SWinColor&)m_asStates[iState].m_sColor = *psColor;
    if (iState == iNow)
      m_pcBlock->SetColor(m_iBlock, &m_asStates[iNow].m_sColor);
  }
  if (psTex) {
    m_asStates[iState].m_sTex = *psTex;
    if (!m_bFrame && iState == iNow)
      m_pcBlock->SetTex(m_iBlock, &m_asStates[iNow].m_sTex, m_iTexWidth,
                        m_iTexHeight);
  }
  if (psTextColor) {
    (SWinColor&)m_asStates[iState].m_sTextColor = *psTextColor;
    m_cText.SetColor(&m_asStates[iNow].m_sTextColor);
  }
  m_asStates[iState].m_bColor = psColor != NULL;
  m_asStates[iState].m_bTex = psTex != NULL;
}

// FUNCTION: AOA_2_8_0 0x562090
// ?OnPress@CDxWinBtn@@UAEX_N0@Z
void CDxWinBtn::OnPress(bool bDown, bool bInside) {
  if (m_iBlock && m_pcBlock) {
    int iState;
    if (bDown)
      iState = DXBTN_DOWN;
    else if (m_bHover && m_asStates[DXBTN_HOVER].m_bTex)
      iState = DXBTN_HOVER;
    else
      iState = DXBTN_UP;
    if (m_asStates[iState].m_bColor)
      m_pcBlock->SetColor(m_iBlock, &m_asStates[iState].m_sColor);
    if (m_asStates[iState].m_bTex && !m_bFrame)
      m_pcBlock->SetTex(m_iBlock, &m_asStates[iState].m_sTex, m_iTexWidth,
                        m_iTexHeight);
    m_cText.SetColor(&m_asStates[iState].m_sTextColor);
  }
}

// FUNCTION: AOA_2_8_0 0x562160
// ?OnWinSized@CDxWinBtn@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxWinBtn::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {
  if (m_iBlock && m_pcBlock && pcRef->m_iId == GetId()) {
    if (m_bFrame)
      m_pcBlock->SetFrame(m_iBlock, psScreen, &m_sFrameWidth);
    else
      m_pcBlock->SetRect(m_iBlock, psScreen);
    m_cText.SetSize(m_sInner.GetWidth(), m_sInner.GetHeight());
  }
}

// FUNCTION: AOA_2_8_0 0x5621E0
// ?OnWinScreenMoved@CDxWinBtn@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxWinBtn::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  if (m_iBlock && m_pcBlock && pcRef->m_iId == GetId()) {
    if (m_bFrame)
      m_pcBlock->SetFrame(m_iBlock, psScreen, &m_sFrameWidth);
    else
      m_pcBlock->SetRect(m_iBlock, psScreen);
  }
}

// (hides the button when it is shown, as the original does)
// FUNCTION: AOA_2_8_0 0x562230
// ?WinChangedVisibile@CDxWinBtn@@UAEXPAUSWinRef@@_N@Z
void CDxWinBtn::WinChangedVisibile(SWinRef* pcRef, bool bOn) {
  if (m_iBlock && m_pcBlock && pcRef->m_iId == GetId()) {
    if (bOn)
      m_pcBlock->Hide(m_iBlock);
    else
      m_pcBlock->Show(m_iBlock);
  }
}

// FUNCTION: AOA_2_8_0 0x562270
// ?OnWinHover@CDxWinBtn@@UAEXPAUSWinRef@@_N@Z
void CDxWinBtn::OnWinHover(SWinRef* pcRef, bool bOn) {
  if (m_iBlock && m_pcBlock && pcRef->m_iId == GetId()) {
    int iState;
    if (bOn && m_asStates[DXBTN_HOVER].m_bTex)
      iState = DXBTN_HOVER;
    else
      iState = GetState();
    if (m_asStates[iState].m_bColor)
      m_pcBlock->SetColor(m_iBlock, &m_asStates[iState].m_sColor);
    if (m_asStates[iState].m_bTex && !m_bFrame)
      m_pcBlock->SetTex(m_iBlock, &m_asStates[iState].m_sTex, m_iTexWidth,
                        m_iTexHeight);
    m_cText.SetColor(&m_asStates[iState].m_sTextColor);
  }
}
