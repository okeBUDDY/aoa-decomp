#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxWinBtn.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\GfxCode\\GfxWinBtn.cpp"
#endif
// Push button window (original: D:\dv\aoa\src\GfxCode\GfxWinBtn.cpp).

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "GameWndMgr.hpp"
#include "GfxWinBtn.hpp"
#include "Timer.hpp"

#define DEFAULT_REPEAT_DELAY 120u  // ms

// FUNCTION: AOA_2_8_0 0x4F0970
// ??0CGfxWinBtn@@QAE@XZ
CGfxWinBtn::CGfxWinBtn() { Init(); }

// FUNCTION: AOA_2_8_0 0x4F0A20
// ??0CGfxWinBtn@@QAE@ABVCStr@@@Z
CGfxWinBtn::CGfxWinBtn(const CStr& rcText) {
  Init();
  SetText(rcText.Str());
}

// FUNCTION: AOA_2_8_0 0x4F0AF0
// ?Init@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::Init() {
  m_bDragX = false;
  m_bDragY = false;
  SetSizable(false, false);
  m_pcDrawNotify = NULL;
  m_bRedrawOnFocus = true;
  m_pcDrawNotify = NULL;
  m_bEditable = false;
  m_bUnused = true;
  m_bUnusedFlag = false;
  m_bCanFocus = true;
  m_iState = BTN_STATE_NONE;
  m_bTakesMouse = false;
  m_bDown = false;
  m_bHover = false;
  m_bRepeat = false;
  m_bAutoRelease = false;
  m_bToggle = false;
  m_bHasHover = false;
  m_bOff = false;
  m_dwRepeatAt = 0u;
  m_dwRepeatDelay = DEFAULT_REPEAT_DELAY;
  m_cImages.SetSize(BTN_STATE_NONE);
  m_cImages.Fill(0u);
  m_cSrcRects.SetSize(BTN_STATE_NONE);
  m_cSrcRects.Fill(0u);
}

// FUNCTION: AOA_2_8_0 0x4F0BC0
// ?DrawBackground@CGfxWinBtn@@UAE_NXZ
bool CGfxWinBtn::DrawBackground() { return true; }

// FUNCTION: AOA_2_8_0 0x4F0BD0
// ?DrawContent@CGfxWinBtn@@UAE_NXZ
bool CGfxWinBtn::DrawContent() {
  if (m_bDirty) {
    if (m_bCanFocus) {
      if (m_bDown)
        DrawDown();
      else {
        DrawUp();
        if ((m_bToggle | !m_bDown) && m_bHover && m_bHasHover) DrawHover();
      }
    } else if (m_bOff)
      DrawOff();
    else
      DrawUp();
    m_bDirty = false;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4F0C70
// ?DrawImage@CGfxWinBtn@@QAEXPAVCGfxWinSurface@@USRect@@@Z
void CGfxWinBtn::DrawImage(CGfxWinSurface* pcImage, SRect rcSrc) {
  if (pcImage) {
    if (m_rcClient.GetWidth() < rcSrc.GetWidth()) {
      rcSrc.right = rcSrc.left + m_rcClient.GetWidth() - 1;
    }
    if (m_rcClient.GetHeight() < rcSrc.GetHeight()) {
      // the original sets the right side here too, not the bottom
      rcSrc.right = rcSrc.left + m_rcClient.GetHeight() - 1;
    }
    POINT pt;
    pt.x = m_rcClient.left;
    pt.y = m_rcClient.top;
    pcImage->Blit(m_pcSurface, &pt, &rcSrc);
  }
}

// FUNCTION: AOA_2_8_0 0x4F0D20
// ?DrawDown@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::DrawDown() {
  if (m_iState != BTN_STATE_DOWN || m_bRedraw) {
    if (m_cImages.m_pacList[BTN_STATE_DOWN])
      DrawImage(m_cImages.m_pacList[BTN_STATE_DOWN],
                m_cSrcRects.m_pacList[BTN_STATE_DOWN]);
    if (m_pcDrawNotify)
      m_pcDrawNotify->OnDrawBtnDown(m_dwTag, m_pcSurface, &m_rcClient);
    m_iState = BTN_STATE_DOWN;
  }
}

// FUNCTION: AOA_2_8_0 0x4F0DA0
// ?DrawUp@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::DrawUp() {
  if (m_iState != BTN_STATE_UP || m_bRedraw) {
    if (m_cImages.m_pacList[BTN_STATE_UP])
      DrawImage(m_cImages.m_pacList[BTN_STATE_UP],
                m_cSrcRects.m_pacList[BTN_STATE_UP]);
    if (m_pcDrawNotify)
      m_pcDrawNotify->OnDrawBtnUp(m_dwTag, m_pcSurface, &m_rcClient);
    m_iState = BTN_STATE_UP;
  }
}

// FUNCTION: AOA_2_8_0 0x4F0E20
// ?DrawHover@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::DrawHover() {
  if (m_iState != BTN_STATE_HOVER || m_bRedraw) {
    if (m_cImages.m_pacList[BTN_STATE_HOVER])
      DrawImage(m_cImages.m_pacList[BTN_STATE_HOVER],
                m_cSrcRects.m_pacList[BTN_STATE_HOVER]);
    if (m_pcDrawNotify)
      m_pcDrawNotify->OnDrawBtnHover(m_dwTag, m_pcSurface, &m_rcClient);
    m_iState = BTN_STATE_HOVER;
  }
}

// FUNCTION: AOA_2_8_0 0x4F0EA0
// ?DrawOff@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::DrawOff() {
  if (m_iState != BTN_STATE_OFF || m_bRedraw) {
    if (m_cImages.m_pacList[BTN_STATE_OFF])
      DrawImage(m_cImages.m_pacList[BTN_STATE_OFF],
                m_cSrcRects.m_pacList[BTN_STATE_OFF]);
    if (m_pcDrawNotify)
      m_pcDrawNotify->OnDrawBtnOff(m_dwTag, m_pcSurface, &m_rcClient);
    m_iState = BTN_STATE_OFF;
  }
}

// FUNCTION: AOA_2_8_0 0x4F0F20
// ?OnPress@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::OnPress() {
  if (m_pcListener) m_pcListener->OnChildPressed(this);
  if (m_cListeners.m_uCount)
    for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++)
      m_cListeners.m_pacList[i]->OnPress(m_dwTag);
}

// FUNCTION: AOA_2_8_0 0x4F0F70
// ?OnRelease@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::OnRelease() {
  if (m_pcListener) m_pcListener->OnChildPressed(this);
  if (m_cListeners.m_uCount)
    for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++)
      m_cListeners.m_pacList[i]->OnRelease(m_dwTag);
}

// FUNCTION: AOA_2_8_0 0x4F0FC0
// ?OnEnter@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::OnEnter() {
  if (m_cListeners.m_uCount)
    for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++)
      m_cListeners.m_pacList[i]->OnEnter(m_dwTag);
}

// FUNCTION: AOA_2_8_0 0x4F1000
// ?OnLeave@CGfxWinBtn@@UAEXXZ
void CGfxWinBtn::OnLeave() {
  if (m_cListeners.m_uCount)
    for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++)
      m_cListeners.m_pacList[i]->OnLeave(m_dwTag);
}

// Notices when the mouse comes, leaves, presses or lets go, and tells the
// owner.
// FUNCTION: AOA_2_8_0 0x4F1040
// ?MouseHit@CGfxWinBtn@@UAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CGfxWinBtn::MouseHit(CGameWndMgr* pcMouse) {
  if (CGfxWinBase::MouseHit(pcMouse) == NULL) {
    // the mouse has left it
    if (!HitTest(pcMouse->GetX(), pcMouse->GetY())) {
      if (m_bDown && !m_bToggle) {
        m_bDirty = true;
        m_bDown = false;
      }
      if (m_bHover) {
        m_bHover = false;
        OnLeave();
        m_bDirty = true;
      }
    }
  } else {
    // the mouse has come over it
    if (m_bRedrawOnFocus && !m_bHover && pcMouse->m_sButtons.m_bLeft != 1u) {
      m_bHover = true;
      OnEnter();
      m_bDirty = true;
    }
    // pressed; a repeating one again and again while the button is held
    if (!m_bRepeat || pcMouse->m_sButtons.m_bLeft != 1u ||
        pcMouse->m_sLeft.m_bPressed)
      m_dwRepeatAt = 0u;
    bool bPress;
    if (m_bToggle)
      bPress = pcMouse->m_sLeft.m_bPressed;
    else
      bPress = pcMouse->m_sButtons.m_bLeft == 1u;
    if ((!m_bDown || m_bRepeat) && bPress &&
        (!m_bRepeat || m_dwRepeatAt <= g_pcTime->m_dwNow)) {
      m_bHover = false;
      m_dwRepeatAt = m_dwRepeatDelay + g_pcTime->m_dwNow;
      m_bDown = true;
      m_bDirty = true;
      OnPress();
      return this;
    }
    // let go: a switch with the next click, any other with the mouse button
    if (m_bToggle) {
      if (m_bDown && pcMouse->m_sLeft.m_bPressed) {
        m_bDown = false;
        m_bDirty = true;
        OnRelease();
        return this;
      }
    } else if (m_bDown &&
               (pcMouse->m_sButtons.m_bLeft != 1u || m_bAutoRelease)) {
      m_bDown = false;
      m_bDirty = true;
      OnRelease();
      return this;
    }
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4F1200
// ?Press@CGfxWinBtn@@QAEXXZ
void CGfxWinBtn::Press() {
  if (!m_bDown) {
    m_bDirty = true;
    m_bDown = true;
    OnPress();
  }
}

// FUNCTION: AOA_2_8_0 0x4F1220
// ?Release@CGfxWinBtn@@QAEXXZ
void CGfxWinBtn::Release() {
  if (m_bDown) {
    m_bDirty = true;
    m_bDown = false;
    OnRelease();
  }
}

// FUNCTION: AOA_2_8_0 0x4F1240
// ?AddListener@CGfxWinBtn@@QAEXPAVIGfxBtnListener@@PAVIGfxBtnDrawNotify@@@Z
void CGfxWinBtn::AddListener(IGfxBtnListener* pcListener,
                             IGfxBtnDrawNotify* pcDrawNotify) {
  if (pcListener) {
    bool bFound = false;
    for (unsigned int i = 0u; i < m_cListeners.GetCount(); i++)
      if (m_cListeners[i] == pcListener) bFound = true;
    if (!bFound) m_cListeners.Add(1u, &pcListener);
  }
  if (pcDrawNotify) {
#line 378
    AOA_ASSERT(m_pcDrawNotify == NULL);
    m_pcDrawNotify = pcDrawNotify;
  }
}

// FUNCTION: AOA_2_8_0 0x4F13C0
// ?RemoveListener@CGfxWinBtn@@QAEXPAVIGfxBtnListener@@PAVIGfxBtnDrawNotify@@@Z
void CGfxWinBtn::RemoveListener(IGfxBtnListener* pcListener,
                                IGfxBtnDrawNotify* pcDrawNotify) {
  if (pcListener) {
    bool bMatch = false;
    for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++) {
      if (m_cListeners.m_pacList[i] == pcListener) {
        bMatch = true;
        m_cListeners.Remove(i, i);
      }
    }
    AOA_ASSERT(bMatch);
  }
  if (pcDrawNotify) {
#line 400
    AOA_ASSERT(m_pcDrawNotify == pcDrawNotify);
    m_pcDrawNotify = NULL;
  }
}

// FUNCTION: AOA_2_8_0 0x4F1530
// ?SetDownImage@CGfxWinBtn@@QAEXPAVCGfxWinSurface@@PBUSRect@@@Z
void CGfxWinBtn::SetDownImage(CGfxWinSurface* pcImage, const SRect* prcSrc) {
  m_cImages.m_pacList[BTN_STATE_DOWN] = pcImage;
  m_cSrcRects.m_pacList[BTN_STATE_DOWN] = *prcSrc;
  m_bDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4F1570
// ?SetUpImage@CGfxWinBtn@@QAEXPAVCGfxWinSurface@@PBUSRect@@@Z
void CGfxWinBtn::SetUpImage(CGfxWinSurface* pcImage, const SRect* prcSrc) {
  m_cImages.m_pacList[BTN_STATE_UP] = pcImage;
  m_cSrcRects.m_pacList[BTN_STATE_UP] = *prcSrc;
  m_bDirty = true;
}

// FUNCTION: AOA_2_8_0 0x4F15B0
// ?SetHoverImage@CGfxWinBtn@@QAEXPAVCGfxWinSurface@@PBUSRect@@@Z
void CGfxWinBtn::SetHoverImage(CGfxWinSurface* pcImage, const SRect* prcSrc) {
  m_cImages.m_pacList[BTN_STATE_HOVER] = pcImage;
  m_cSrcRects.m_pacList[BTN_STATE_HOVER] = *prcSrc;
  if (m_bHasHover != 1u) {
    m_bHasHover = true;
    m_bDirty = true;
  }
  m_bDirty = true;
}
