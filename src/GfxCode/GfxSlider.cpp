#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxSlider.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\GfxCode\\GfxSlider.cpp"
#endif
// Scroll bar / slider window (original: D:\dv\aoa\src\GfxCode\GfxSlider.cpp).

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "GfxSlider.hpp"
#include "WinMgr.hpp"

#define MIN_THUMB_LEN 17
#define SLIDER_LIGHT_COLOR 0x31u, 0x42u, 0x67u
#define DARK_COLOR 0x1Fu, 0x2Au, 0x42u
#define FILL_COLOR 0x85u, 0x85u, 0x85u
#define EDGE_COLOR 0x31u, 0x2Fu, 0x26u
#define ARROW_ROW_2 3  // widths of an arrow's rows
#define ARROW_ROW_3 5
#define EVEN_MASK 0xFFFE

// FUNCTION: AOA_2_8_0 0x4EAE60
// ??0CGfxSlider@@QAE@XZ
CGfxSlider::CGfxSlider() {
  AddChild(&m_cUp, false);
  AddChild(&m_cDown, false);
  AddChild(&m_cThumb, false);
  m_cUp.AddListener(this, this);
  m_cDown.AddListener(this, this);
  m_cThumb.AddListener(this, this);
  m_cUp.SetAutoRelease(true);
  m_cDown.SetAutoRelease(true);
  m_iUpSize = 1;
  m_iDownSize = 1;
  m_iMax = 1;
  m_iPage = 1;
  m_iStep = 1;
  m_bVertical = true;
  m_iMin = 0;
  m_iPos = 0;
  m_iMinThumb = MIN_THUMB_LEN;
  m_pcNotify = NULL;
  m_rcTrack.Set(0, 0, 0, 0);
  SetDrag(false, false);
  SetSizable(false, false);
  SGfxColor sBack;
  sBack.SetRGB(WINDOW_BACK_COLOR);
  SetBackColor(sBack);
  SetKeepIn(false, false);
  m_bRedrawOnFocus = false;
  m_sLight.m_sColor.SetRGB(SLIDER_LIGHT_COLOR);
  m_sDark.m_sColor.SetRGB(DARK_COLOR);
  m_sFill.m_sColor.SetRGB(FILL_COLOR);
  m_sEdge.m_sColor.SetRGB(EDGE_COLOR);
}

// FUNCTION: AOA_2_8_0 0x4EB0D0
// ??1CGfxSlider@@UAE@XZ
CGfxSlider::~CGfxSlider() {}

// FUNCTION: AOA_2_8_0 0x4EB260
// ?SetVertical@CGfxSlider@@QAEX_N@Z
void CGfxSlider::SetVertical(bool bVertical) {
  m_bVertical = bVertical;
  m_cThumb.SetDrag(!bVertical, bVertical);
  m_cThumb.SetLimited(!m_bVertical, m_bVertical);
  SetUpSize(m_iUpSize);
  SetDownSize(m_iDownSize);
  LayoutTrack();
}

// FUNCTION: AOA_2_8_0 0x4EB330
// ?SetSize@CGfxSlider@@UAE_NHH_N@Z
bool CGfxSlider::SetSize(int iWidth, int iHeight, bool bForce) {
  if (CGfxWinBase::SetSize(iWidth, iHeight, bForce)) {
    SetUpSize(m_iUpSize);
    SetDownSize(m_iDownSize);
    LayoutTrack();
    SetPos(m_iPos + 1, false);
    return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4EB3E0
// ?SetUpSize@CGfxSlider@@QAEXH@Z
void CGfxSlider::SetUpSize(int iSize) {
  m_iUpSize = iSize;
  if (m_bVertical)
    m_cUp.SetSize(m_rcWin.right - m_rcWin.left + 1, iSize, true);
  else
    m_cUp.SetSize(iSize, m_rcWin.bottom - m_rcWin.top + 1, true);
}

// FUNCTION: AOA_2_8_0 0x4EB450
// ?SetDownSize@CGfxSlider@@QAEXH@Z
void CGfxSlider::SetDownSize(int iSize) {
  m_iDownSize = iSize;
  if (m_bVertical) {
    m_cDown.SetSize(m_rcWin.right - m_rcWin.left + 1, iSize, true);
    m_cDown.SetWinPos(0, m_rcWin.GetHeight() - m_cDown.m_rcWin.GetHeight() - 1,
                      true);
  } else {
    m_cDown.SetSize(iSize, m_rcWin.bottom - m_rcWin.top + 1, true);
    m_cDown.SetWinPos(m_rcWin.GetWidth() - m_cDown.m_rcWin.GetWidth() - 1, 0,
                      true);
  }
}

// FUNCTION: AOA_2_8_0 0x4EB520
// ?LayoutTrack@CGfxSlider@@QAEXXZ
void CGfxSlider::LayoutTrack() {
  m_rcTrack.SetPos(0, 0);
  m_rcTrack.SetSize(m_rcWin.GetWidth(), m_rcWin.GetHeight());
  m_rcTrackAbs = m_rcFrame;
  if (m_bVertical) {
    m_rcTrack.top += m_cUp.m_rcWin.GetHeight();
    m_rcTrack.bottom -= m_cDown.m_rcWin.GetHeight();
  } else {
    m_rcTrack.left += m_cUp.m_rcWin.GetWidth();
    m_rcTrack.right -= m_cDown.m_rcWin.GetWidth();
  }
  m_rcTrackAbs = m_rcTrack;
  m_rcTrackAbs.Offset(m_rcWin.left, m_rcWin.top);
  m_rcTrackAbs.bottom--;
  SizeThumb();
}

// FUNCTION: AOA_2_8_0 0x4EB6D0
// ?SizeThumb@CGfxSlider@@QAEXXZ
void CGfxSlider::SizeThumb() {
  long lRange = m_iMax - m_iMin;
  if (lRange < m_iPage) lRange = m_iPage;
#line 143
  AOA_ASSERT(lRange);
  if (m_bVertical) {
    int iLen = m_rcTrack.GetHeight() * m_iPage / lRange;
    if (iLen < m_iMinThumb) iLen = m_iMinThumb;
    m_cThumb.SetSize(m_rcWin.GetWidth(), iLen, true);
    iLen >>= 1;
    m_cThumb.SetOffset(0, iLen);
    m_cThumb.SetLimitsY(m_rcTrack.top + iLen,
                        m_rcTrack.bottom - (iLen & EVEN_MASK));
  } else {
    int iLen = m_rcTrack.GetWidth() * m_iPage / lRange;
    if (iLen < m_iMinThumb) iLen = m_iMinThumb;
    m_cThumb.SetSize(iLen, m_rcWin.GetHeight(), true);
    iLen >>= 1;
    m_cThumb.SetOffset(iLen, 0);
    m_cThumb.SetLimitsX(iLen + m_rcTrack.left,
                        m_rcTrack.right - (iLen & EVEN_MASK));
  }
}

// FUNCTION: AOA_2_8_0 0x4EB820
// ?ThumbToPos@CGfxSlider@@QAEHXZ
int CGfxSlider::ThumbToPos() {
  if (m_bVertical) {
    int iLen = m_cThumb.m_rcLimits.GetHeight();
    if (iLen == 0) return m_iMin;
    int iRange = m_iMax - m_iPage - m_iMin;
    if (iRange <= 0) iRange = 1;
    if (m_pcNotify)
      m_pcNotify->OnChange(
          m_cThumb.m_dwTag,
          ((m_cThumb.m_rcWin.top - m_cThumb.m_rcLimits.top + m_cThumb.m_iOffY) *
               iRange +
           (iLen >> 1)) /
                  iLen +
              m_iMin);
  } else {
    int iLen = m_cThumb.m_rcLimits.GetWidth() - 1;
    if (!iLen) return m_iMin;
    int iRange = m_iMax - m_iPage - m_iMin + 1;
    if (iRange <= 0) iRange = 1;
    m_iPos =
        ((m_cThumb.m_rcWin.left + m_cThumb.m_iOffX - m_cThumb.m_rcLimits.left) *
             iRange +
         (iLen >> 1)) /
            iLen +
        m_iMin;
    if (m_pcNotify) m_pcNotify->OnChange(m_cThumb.m_dwTag, m_iPos);
  }
  return m_iPos;
}

// FUNCTION: AOA_2_8_0 0x4EB940
// ?OnChildMoved@CGfxSlider@@UAEXPAVCGfxWinBase@@HH@Z
void CGfxSlider::OnChildMoved(CGfxWinBase* pcChild, int, int) {
  if (pcChild->m_dwTag == m_cThumb.m_dwTag) ThumbToPos();
}

// FUNCTION: AOA_2_8_0 0x4EB960
// ?SetSurface@CGfxSlider@@UAEXK@Z
void CGfxSlider::SetSurface(unsigned long dwSurface) {
  CGfxWinBase::SetSurface(dwSurface);
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  pcSurface->PackColor(&m_sLight);
  pcSurface->PackColor(&m_sDark);
  pcSurface->PackColor(&m_sFill);
  pcSurface->PackColor(&m_sEdge);
}

// Folded with 0x4F0BC0 in the exe.
bool CGfxSlider::DrawBackground() { return true; }

// FUNCTION: AOA_2_8_0 0x4EBC00
// ?DrawContent@CGfxSlider@@UAE_NXZ
bool CGfxSlider::DrawContent() {
  if (m_bDirty) {
    if (!m_byBackAlpha) {
      if (!m_pcParent) m_pcSurface->Fill(&m_rcTrackAbs, 0);
    } else
      m_pcSurface->FillRGBA(&m_rcTrackAbs, m_dwBackColor);
    m_bDirty = false;
    m_bChildDirty = true;
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x4EBC70
// ?SetNotify@CGfxSlider@@QAEXPAVIGfxSliderNotify@@PAVIGfxBtnDrawNotify@@@Z
void CGfxSlider::SetNotify(IGfxSliderNotify* pcNotify,
                           IGfxBtnDrawNotify* pcDrawNotify) {
  if (pcNotify) {
#line 268
    AOA_ASSERT(m_pcNotify == NULL);
    m_pcNotify = pcNotify;
  }
  if (pcDrawNotify) {
    m_cUp.RemoveListener(NULL, this);
    m_cDown.RemoveListener(NULL, this);
    m_cThumb.RemoveListener(NULL, this);
    m_cUp.AddListener(NULL, pcDrawNotify);
    m_cDown.AddListener(NULL, pcDrawNotify);
    m_cThumb.AddListener(NULL, pcDrawNotify);
  }
}

// FUNCTION: AOA_2_8_0 0x4EBD40
// ?SetVisibleParts@CGfxSlider@@QAEX_N00@Z
void CGfxSlider::SetVisibleParts(bool bUp, bool bThumb, bool bDown) {
  SetVisible(bUp | bThumb | bDown);
  m_cUp.SetVisible(bUp);
  m_cDown.SetVisible(bDown);
  m_cThumb.SetVisible(bThumb);
}

// FUNCTION: AOA_2_8_0 0x4EBDA0
// ?SetHasHover@CGfxSlider@@QAEX_N00@Z
void CGfxSlider::SetHasHover(bool bUp, bool bThumb, bool bDown) {
  if (m_cUp.m_bHasHover != bUp) {
    m_cUp.m_bDirty = true;
    m_cUp.m_bHasHover = bUp;
  }
  if (m_cDown.m_bHasHover != bDown) {
    m_cDown.m_bDirty = true;
    m_cDown.m_bHasHover = bDown;
  }
  if (m_cThumb.m_bHasHover != bThumb) {
    m_cThumb.m_bDirty = true;
    m_cThumb.m_bHasHover = bThumb;
  }
}

// Moves the thumb to the place of iPos and, with bNotify, says so to the owner.
// FUNCTION: AOA_2_8_0 0x4EBE30
// ?SetPos@CGfxSlider@@QAEXH_N@Z
void CGfxSlider::SetPos(int iPos, bool bNotify) {
  if (iPos == m_iPos) return;
  if (iPos > m_iMax)
    iPos = m_iMax;
  else if (iPos < m_iMin)
    iPos = m_iMin;
  m_iPos = iPos;
  int iRange;
  if (m_bVertical) {
    iRange = m_iMax - m_iPage - m_iMin;
    if (iRange <= 0) {
      iPos = m_iMin;
      iRange = 1;
    }
    m_cThumb.SetWinPos(
        m_cThumb.m_rcWin.left,
        (m_cThumb.m_rcLimits.GetHeight() * (iPos - m_iMin) + (iRange >> 1)) /
                iRange +
            m_cThumb.m_rcLimits.top,
        true);
    if (bNotify && m_pcNotify) m_pcNotify->OnChange(m_cThumb.m_dwTag, m_iPos);
  } else {
    iRange = m_iMax - m_iPage - m_iMin;
    if (iRange <= 0) {
      iPos = m_iMin;
      iRange = 1;
    }
    m_cThumb.SetWinPos(
        (m_cThumb.m_rcLimits.GetWidth() * (iPos - m_iMin) + (iRange >> 1)) /
                iRange +
            m_cThumb.m_rcLimits.left,
        m_cThumb.m_rcWin.top, true);
    if (bNotify && m_pcNotify) m_pcNotify->OnChange(m_cThumb.m_dwTag, m_iPos);
  }
}

// FUNCTION: AOA_2_8_0 0x4EBF80
// ?SetRange@CGfxSlider@@QAEXHH@Z
void CGfxSlider::SetRange(int iMin, int iMax) {
  m_iMin = iMin;
  m_iMax = iMax;
  SizeThumb();
}

// FUNCTION: AOA_2_8_0 0x4EBFA0
// ?SetMax@CGfxSlider@@QAEXH@Z
void CGfxSlider::SetMax(int iMax) {
  if (m_iMax != iMax) {
    m_iMax = iMax;
    SizeThumb();
  }
}

// FUNCTION: AOA_2_8_0 0x4EBFC0
// ?SetPage@CGfxSlider@@QAEXH@Z
void CGfxSlider::SetPage(int iPage) {
  if (m_iPage != iPage) {
    m_iPage = iPage;
    SizeThumb();
  }
}

// FUNCTION: AOA_2_8_0 0x4EBFE0
// ?OnPress@CGfxSlider@@UAEXK@Z
void CGfxSlider::OnPress(unsigned long dwTag) {
  if (dwTag == m_cUp.m_dwTag)
    SetPos(m_iPos - m_iStep, true);
  else if (dwTag == m_cDown.m_dwTag)
    SetPos(m_iStep + m_iPos, true);
}

// FUNCTION: AOA_2_8_0 0x4EC030
// ?OnDrawBtnDown@CGfxSlider@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CGfxSlider::OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                               SRect* prcClient) {
  int iX = prcClient->left + 2;
  if (dwTag == m_cThumb.m_dwTag) {
    int iLen = prcClient->GetHeight();
    pcSurface->DrawHLine(iX - 1, prcClient->top, ARROW_ROW_2,
                         m_sEdge.m_dwPacked);
    pcSurface->DrawHLine(iX - 1, prcClient->bottom, ARROW_ROW_2,
                         m_sEdge.m_dwPacked);
    iLen -= 2;
    pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen, m_sFill.m_dwPacked);
    pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen, m_sFill.m_dwPacked);
    pcSurface->DrawVLine(iX, prcClient->top + 1, iLen, m_sFill.m_dwPacked);
  } else if (dwTag == m_cUp.m_dwTag) {
    int iMid = prcClient->left + 2;
    pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_sDark.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_sDark.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->top + 1, m_sDark.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->top + 2, ARROW_ROW_2,
                         m_sDark.m_dwPacked);
  } else if (dwTag == m_cDown.m_dwTag) {
    int iMid = prcClient->left + 2;
    pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_sDark.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_sDark.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_sDark.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->bottom - 2, ARROW_ROW_2,
                         m_sDark.m_dwPacked);
  }
}

// FUNCTION: AOA_2_8_0 0x4EC1E0
// ?OnDrawBtnHover@CGfxSlider@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CGfxSlider::OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                                SRect* prcClient) {
  int iX = prcClient->left + 2;
  if (dwTag == m_cThumb.m_dwTag) {
    int iLen = prcClient->GetHeight();
    pcSurface->DrawHLine(iX - 1, prcClient->top, ARROW_ROW_2,
                         m_sEdge.m_dwPacked);
    pcSurface->DrawHLine(iX - 1, prcClient->bottom, ARROW_ROW_2,
                         m_sEdge.m_dwPacked);
    iLen -= 2;
    pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen, m_sFill.m_dwPacked);
    pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen, m_sFill.m_dwPacked);
    pcSurface->DrawVLine(iX, prcClient->top + 1, iLen, m_sFill.m_dwPacked);
  } else if (dwTag == m_cUp.m_dwTag) {
    int iMid = prcClient->left + 2;
    pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_sLight.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_sLight.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->top + 1, m_sFill.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->top + 2, ARROW_ROW_2,
                         m_sFill.m_dwPacked);
  } else if (dwTag == m_cDown.m_dwTag) {
    int iMid = prcClient->left + 2;
    pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_sLight.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_sLight.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_sFill.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->bottom - 2, ARROW_ROW_2,
                         m_sFill.m_dwPacked);
  }
}

// Draws the thumb and the two arrows.
// FUNCTION: AOA_2_8_0 0x4EC390
// ?OnDrawBtnUp@CGfxSlider@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CGfxSlider::OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient) {
  int iX = prcClient->left + 2;
  if (dwTag == m_cThumb.m_dwTag) {
    int iX = prcClient->left + 2;
    int iLen = prcClient->GetHeight();
    pcSurface->DrawHLine(iX - 1, prcClient->top, ARROW_ROW_2,
                         m_sEdge.m_dwPacked);
    pcSurface->DrawHLine(iX - 1, prcClient->bottom, ARROW_ROW_2,
                         m_sEdge.m_dwPacked);
    iLen -= 2;
    pcSurface->DrawVLine(iX - 1, prcClient->top + 1, iLen, m_sLight.m_dwPacked);
    pcSurface->DrawVLine(iX + 1, prcClient->top + 1, iLen, m_sLight.m_dwPacked);
    pcSurface->DrawVLine(iX, prcClient->top + 1, iLen, m_sLight.m_dwPacked);
  } else if (dwTag == m_cUp.m_dwTag) {
    int iMid = prcClient->left + 2;
    pcSurface->DrawPixel(iX - 1, prcClient->top + 1, m_sDark.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->top + 1, m_sDark.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->top + 1, m_sLight.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->top + 2, ARROW_ROW_2,
                         m_sLight.m_dwPacked);
    pcSurface->DrawHLine(iMid - 2, prcClient->bottom, ARROW_ROW_3,
                         m_sLight.m_dwPacked);
  } else if (dwTag == m_cDown.m_dwTag) {
    int iMid = prcClient->left + 2;
    pcSurface->DrawPixel(iX - 1, prcClient->bottom - 1, m_sDark.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, prcClient->bottom - 1, m_sDark.m_dwPacked);
    pcSurface->DrawPixel(iX, prcClient->bottom - 1, m_sLight.m_dwPacked);
    pcSurface->DrawHLine(iMid - 1, prcClient->bottom - 2, ARROW_ROW_2,
                         m_sLight.m_dwPacked);
    pcSurface->DrawHLine(iMid - 2, prcClient->top, ARROW_ROW_3,
                         m_sLight.m_dwPacked);
  }
}

// FUNCTION: AOA_2_8_0 0x4EC580
// ?ThumbAtTop@CGfxSlider@@QAE_NXZ
bool CGfxSlider::ThumbAtTop() {
  bool b = m_cThumb.m_rcWin.top + m_cThumb.m_iOffY <= m_cThumb.m_rcLimits.top;
  return b;
}

// FUNCTION: AOA_2_8_0 0x4EC5A0
// ?ThumbAtBottom@CGfxSlider@@QAE_NXZ
bool CGfxSlider::ThumbAtBottom() {
  bool b =
      m_cThumb.m_rcWin.top + m_cThumb.m_iOffY >= m_cThumb.m_rcLimits.bottom;
  return b;
}

// FUNCTION: AOA_2_8_0 0x4EC5C0
// ?GetThumbPos@CGfxSlider@@QAEHXZ
int CGfxSlider::GetThumbPos() {
  if (m_bVertical) return m_cThumb.m_rcClient.top + m_cThumb.m_iOffY;
  return m_cThumb.m_rcClient.left + m_cThumb.m_iOffX;
}
