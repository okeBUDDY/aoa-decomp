// 2D slider window, 0x5151C0 to 0x515B1F.
// (a file of its own: CWinTable calls functions of it in the exe that VC6 would
// expand in the same file; the file's name is ours)

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "GameWndMgr.hpp"
#include "WinTable.hpp"

#define DEFAULT_MIN_THUMB 20

// FUNCTION: AOA_2_8_0 0x5151C0
// ??0CWinSlider@@QAE@XZ
CWinSlider::CWinSlider()
    : CGfxWin(NULL), m_cSliderNotify(true), m_cThumb(NULL) {
  m_bHorizontal = false;
  m_iMin = 0;
  m_iMax = 0;
  m_iPos = 0;
  m_iPage = 0;
  m_iMinThumb = DEFAULT_MIN_THUMB;
  m_sThumbMargins.SetAll(0, 0, 0, 0);
  m_bDragX = false;
  m_bDragY = false;
  m_bSizeX = false;
  m_bSizeY = false;
  m_bPlacing = false;
  m_cThumb.SetName("Slider");
  AddChild(&m_cThumb, false);
  m_cThumb.AddListener(this, NULL);
  m_cThumb.SetDrag(false, true);
  m_cThumb.Show(true);
  m_cThumb.Attach(this);
  m_cThumb.SetGrabCursor(true);
  Show(true);
  Attach(this);
}

// SYNTHETIC: AOA_2_8_0 0x515330
// ??_GCWinSlider@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x515350
// ??1CWinSlider@@UAE@XZ
CWinSlider::~CWinSlider() {}

// FUNCTION: AOA_2_8_0 0x515420
// ?SetHorizontal@CWinSlider@@QAEX_N@Z
void CWinSlider::SetHorizontal(bool bHorizontal) {
  m_bHorizontal = bHorizontal;
  if (bHorizontal) {
    m_cThumb.m_bDragX = true;
    m_cThumb.m_bDragY = false;
  } else {
    m_cThumb.m_bDragX = false;
    m_cThumb.m_bDragY = true;
  }
}

// FUNCTION: AOA_2_8_0 0x515460
// ?SetMinThumb@CWinSlider@@QAEXH@Z
void CWinSlider::SetMinThumb(int iSize) {
  m_iMinThumb = iSize;
  PlaceThumb();
}

// FUNCTION: AOA_2_8_0 0x515480
// ?SetPage@CWinSlider@@QAEXH@Z
void CWinSlider::SetPage(int iPage) {
  m_iPage = iPage;
  PlaceThumb();
}

// FUNCTION: AOA_2_8_0 0x5154A0
// ?SetRange@CWinSlider@@QAEXHH@Z
void CWinSlider::SetRange(int iMin, int iMax) {
  m_iMin = iMin;
  m_iMax = iMax;
  if (m_iPos < iMin)
    m_iPos = iMin;
  else if (m_iPos > iMax)
    m_iPos = iMax;
  PlaceThumb();
}

// FUNCTION: AOA_2_8_0 0x5154F0
// ?SetPos@CWinSlider@@QAEXH@Z
void CWinSlider::SetPos(int iPos) {
  if (iPos < m_iMin)
    iPos = m_iMin;
  else if (iPos > m_iMax - m_iPage)
    iPos = m_iMax - m_iPage;
  if (m_iPos != iPos) {
    m_iPos = iPos;
    PlaceThumb();
  }
}

// FUNCTION: AOA_2_8_0 0x515530
// ?SetThumbMargins@CWinSlider@@QAEXHHHH@Z
void CWinSlider::SetThumbMargins(int iLeft, int iTop, int iRight, int iBottom) {
  m_sThumbMargins.Set(iLeft, iTop, iRight, iBottom);
  SRect sTrack;
  GetTrack(&sTrack);
  m_cThumb.SetSize(sTrack.GetWidth(), sTrack.GetHeight());
}

// FUNCTION: AOA_2_8_0 0x5155B0
// ?AddListener@CWinSlider@@QAEXPAVISliderNotify@@PAVIWinNotify@@@Z
void CWinSlider::AddListener(ISliderNotify* pcSliderNotify,
                             IWinNotify* pcNotify) {
  if (pcNotify) Attach(pcNotify);
  for (unsigned int i = 0u; i < m_cSliderNotify.GetCount(); i++)
    if (m_cSliderNotify[i] == pcSliderNotify) return;
  m_cSliderNotify.Add(1u, &pcSliderNotify);
}

// Gives the thumb its size and place after the range, the page or the position
// has changed.
// FUNCTION: AOA_2_8_0 0x5156F0
// ?PlaceThumb@CWinSlider@@QAEXXZ
void CWinSlider::PlaceThumb() {
  SRect sTrack;
  GetTrack(&sTrack);
  if (!m_bHorizontal) {
    m_cThumb.SetLimits(false, true, &sTrack);
    m_iTrack = sTrack.GetHeight();
    // the thumb is to the track what a page is to the whole range
    int iRange = m_iMax - m_iMin;
    if (iRange < m_iPage) iRange = m_iPage;
    int iOld = m_cThumb.m_sWindow.GetHeight();
    int iSize = iRange ? m_iTrack * m_iPage / iRange : m_iTrack;
    if (iSize < m_iMinThumb) iSize = m_iMinThumb;
    if (iSize != iOld || m_cThumb.m_sWindow.GetWidth() != sTrack.GetWidth())
      m_cThumb.SetSize(sTrack.GetWidth(), iSize);
    // where it stands in the rest of the track
    int iFree = m_iTrack - iSize;
    if (iFree < 0) iFree = 0;
    int iSteps = iRange - m_iPage - 1;
    if (iSteps < 0) iSteps = 0;
    int iPos = iSteps ? m_iPos * iFree / iSteps + m_sThumbMargins.top : 0;
    m_bPlacing = true;
    m_cThumb.MoveTo(m_sThumbMargins.left, iPos);
    m_bPlacing = false;
  } else {
    // the same from left to right
    m_cThumb.SetLimits(true, false, &sTrack);
    m_iTrack = sTrack.GetWidth();
    int iRange = m_iMax - m_iMin;
    if (iRange < m_iPage) iRange = m_iPage;
    int iOld = m_cThumb.m_sWindow.GetWidth();
    int iSize = iRange ? m_iTrack * m_iPage / iRange : m_iTrack;
    if (iSize < m_iMinThumb) iSize = m_iMinThumb;
    if (iSize != iOld || m_cThumb.m_sWindow.GetHeight() != sTrack.GetHeight())
      m_cThumb.SetSize(iSize, sTrack.GetHeight());
    int iFree = m_iTrack - iSize;
    if (iFree < 0) iFree = 0;
    int iSteps = iRange - m_iPage - 1;
    if (iSteps < 0) iSteps = 0;
    int iPos = iSteps ? m_iPos * iFree / iSteps + m_sThumbMargins.left : 0;
    m_bPlacing = true;
    m_cThumb.MoveTo(iPos, m_sThumbMargins.top);
    m_bPlacing = false;
  }
  NotifySlide();
}

// FUNCTION: AOA_2_8_0 0x515970
// ?ReadThumb@CWinSlider@@QAEXXZ
void CWinSlider::ReadThumb() {
  if (m_bPlacing) return;
  int iSteps = m_iMax - m_iPage - m_iMin;
  if (iSteps < 0) iSteps = 0;
  int iFree, iOffset;
  if (!m_bHorizontal) {
    iFree = m_iTrack - m_cThumb.m_sWindow.GetHeight();
    iOffset = m_cThumb.m_sWindow.top - m_sThumbMargins.top;
  } else {
    iFree = m_iTrack - m_cThumb.m_sWindow.GetWidth();
    iOffset = m_cThumb.m_sWindow.left - m_sThumbMargins.left;
  }
  m_iPos = iFree > 0 ? iOffset * iSteps / iFree : 0;
  NotifySlide();
}

// FUNCTION: AOA_2_8_0 0x515A50
// ?OnWinScreenMoved@CWinSlider@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinSlider::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  if (pcRef->m_iId != m_sRef.m_iId && pcRef->m_iId == m_cThumb.m_sRef.m_iId)
    NotifySlide();
}

// FUNCTION: AOA_2_8_0 0x515AC0
// ?OnWinMoved@CWinSlider@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinSlider::OnWinMoved(SWinRef* pcRef, SRect* psWindow) {
  if (pcRef->m_iId == m_cThumb.m_sRef.m_iId) ReadThumb();
}

// FUNCTION: AOA_2_8_0 0x515AE0
// ?OnWinSized@CWinSlider@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CWinSlider::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {
  if (pcRef->m_iId == m_sRef.m_iId) PlaceThumb();
}

// FUNCTION: AOA_2_8_0 0x515B00
// ?OnWinMargins@CWinSlider@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinSlider::OnWinMargins(SWinRef* pcRef, SRect* psMargins) {
  if (pcRef->m_iId == m_sRef.m_iId) PlaceThumb();
}

// Folded with 0x53B940.
void CWinSlider::OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {}
