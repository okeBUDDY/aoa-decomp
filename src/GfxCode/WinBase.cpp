#line 2 "D:\\dv\\aoa\\src\\GfxCode\\WinBase.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\GfxCode\\WinBase.cpp"
#endif
// 2D window base (original: D:\dv\aoa\src\GfxCode\WinBase.cpp).

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "GameWndMgr.hpp"
#include "KeyMgr.hpp"
#include "Point.hpp"
#include "Timer.hpp"
#include "WinMgr.hpp"

#define DEFAULT_SHOW_TIME 2000u  // ms
#define DEFAULT_LIMITS 1024, 768
#define MAX_EXTENT 1024
#define DEFAULT_WIN_TEXT_COLOR 0u, 0u, 0u, 0xFFu
#define DEFAULT_WIN_BACK_COLOR 0xFFu, 0xFFu, 0xFFu, 0xFFu

#define WIN_STREAM_ID 0x7317BA2Eu
#define WIN_STREAM_VERSION 0x00010001u

// FUNCTION: AOA_2_8_0 0x510DA0
// ??0CGfxWin@@QAE@PBD@Z
CGfxWin::CGfxWin(const char* pcName) {
  m_uUnused = 0u;
  m_bVisible = false;
  m_bCanFocus = true;
  m_bCanActivate = false;
  m_bUnusedA = false;
  m_bCanHover = false;
  m_bFocused = false;
  m_bActive = false;
  m_bUnusedB = false;
  m_bDragX = true;
  m_bDragY = true;
  m_bSizeX = true;
  m_bSizeY = true;
  m_bUnusedC = false;
  m_bRedrawOnActivate = false;
  m_bAutoHide = false;
  m_bLimitX = false;
  m_bLimitY = false;
  m_bResized = false;
  m_bUnusedD = false;
  m_bDirty = false;
  m_bHover = false;
  m_bGrabCursor = true;
  m_bHoverAlone = true;
  m_bUnusedE = true;
  m_bLoadSize = true;
  if (pcName) m_sRef.m_cName = pcName;
  m_sRef.m_dwTag = 0u;
  m_sRef.m_iId = 0;
  m_dwShownAt = 0u;
  m_dwShowFor = DEFAULT_SHOW_TIME;
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_sLimits.SetPosSize(0, 0, DEFAULT_LIMITS);
  m_sGrab.x = 0;
  m_sGrab.y = 0;
  SetExtent(m_sMinSize, 0, 0);
  SetExtent(m_sMaxSize, MAX_EXTENT, MAX_EXTENT);
  m_sBorder.Set(0, 0, 0, 0);
  m_sColor.Set(DEFAULT_WIN_TEXT_COLOR);
  m_sBackColor.Set(DEFAULT_WIN_BACK_COLOR);
  m_sMargins.Set(0, 0, 0, 0);
  m_sWindow.Set(0, 0, 0, 0);
  m_sClient = m_sWindow;
  m_sInner = m_sClient;
  m_sScreen = m_sWindow;
  m_sSaved.m_bSet = false;
  m_sSaved.m_bVisible = false;
  m_sSaved.m_sWindow = m_sWindow;
  m_dwUnusedC = 0u;
  m_pcChildMgr = new CWinMgr;
  m_pcChildMgr->SetOwner(this);
  m_pcMgr = 0;
  m_pcParent = 0;
  m_cNotify.SetSimpleCopy(true);
  m_cExtraNotify.SetSimpleCopy(true);
}

// FUNCTION: AOA_2_8_0 0x511020
// ??1CGfxWin@@UAE@XZ
CGfxWin::~CGfxWin() {
  if (m_pcMgr) m_pcMgr->Remove(this);
  if (m_pcChildMgr) {
    delete m_pcChildMgr;
    m_pcChildMgr = 0;
  }
}

// FUNCTION: AOA_2_8_0 0x511100
// ?Attach@CGfxWin@@QAEXPAVIWinNotify@@@Z
void CGfxWin::Attach(IWinNotify* pcNotify) {
  if (!pcNotify) return;
  for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
    if (m_cNotify[i] == pcNotify) return;
  m_cNotify.Add(1u, &pcNotify);
}

// FUNCTION: AOA_2_8_0 0x511240
// ?Detach@CGfxWin@@QAEXPAVIWinNotify@@@Z
void CGfxWin::Detach(IWinNotify* pcNotify) {
  for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
    if (m_cNotify[i] == pcNotify) {
      m_cNotify.Remove(i, i);
      return;
    }
}

// FUNCTION: AOA_2_8_0 0x511330
// ?SetParent@CGfxWin@@QAEXPAV1@@Z
void CGfxWin::SetParent(CGfxWin* pcParent) {
  if (m_pcParent != pcParent) {
    m_pcParent = pcParent;
    if (pcParent) UpdateScreenRect();
  }
}

// FUNCTION: AOA_2_8_0 0x511350
// ?AddChild@CGfxWin@@QAEXPAV1@_N@Z
void CGfxWin::AddChild(CGfxWin* pcWin, bool bOwnsWin) {
  m_pcChildMgr->Add(pcWin, bOwnsWin);
}

// FUNCTION: AOA_2_8_0 0x511370
// ?SetName@CGfxWin@@QAEXPBD@Z
void CGfxWin::SetName(const char* pcName) {
  if (pcName && strcmp(m_sRef.m_cName.Str(), pcName) != 0) {
    m_sRef.m_cName.Set(pcName);
    for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
      m_cNotify[i]->OnWinName(&m_sRef, &m_sRef.m_cName);
  }
}

// FUNCTION: AOA_2_8_0 0x511400
// ?SetMgr@CGfxWin@@QAEXPAVCWinMgr@@@Z
void CGfxWin::SetMgr(CWinMgr* pcMgr) { m_pcMgr = pcMgr; }

// FUNCTION: AOA_2_8_0 0x511410
// ?OnRestore@CGfxWin@@UAEXXZ
void CGfxWin::OnRestore() { m_pcChildMgr->Restore(); }

// FUNCTION: AOA_2_8_0 0x511420
// ?Update@CGfxWin@@UAEXXZ
void CGfxWin::Update() { m_pcChildMgr->Update(); }

// FUNCTION: AOA_2_8_0 0x511430
// ?Draw@CGfxWin@@UAEXXZ
void CGfxWin::Draw() { m_pcChildMgr->Draw(); }

// FUNCTION: AOA_2_8_0 0x511440
// ?MoveTo@CGfxWin@@QAE_NHH@Z
bool CGfxWin::MoveTo(int iX, int iY) {
  if (m_bLimitX) {
    if (iX < m_sLimits.left) iX = m_sLimits.left;
    int iWidth = m_sWindow.right - m_sWindow.left;
    if (iX + iWidth > m_sLimits.right) iX = m_sLimits.right - iWidth;
  }
  if (m_bLimitY) {
    if (iY < m_sLimits.top) iY = m_sLimits.top;
    int iHeight = m_sWindow.bottom - m_sWindow.top;
    if (iY + iHeight > m_sLimits.bottom) iY = m_sLimits.bottom - iHeight;
  }
  if (m_sWindow.left == iX && m_sWindow.top == iY) {
    UpdateScreenRect();
    return false;
  }
  m_sWindow.SetPos(iX, iY);
  CalcClient();
  UpdateScreenRect();
  OnChanged(true, false);
  for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
    m_cNotify[i]->OnWinMoved(&m_sRef, &m_sWindow);
  return true;
}

// FUNCTION: AOA_2_8_0 0x511620
// ?SetPosSize@CGfxWin@@QAEXHHHH@Z
void CGfxWin::SetPosSize(int iX, int iY, int iWidth, int iHeight) {
  MoveTo(iX, iY);
  SetSize(iWidth, iHeight);
}

// FUNCTION: AOA_2_8_0 0x511650
// ?Drag@CGfxWin@@QAE_NHH@Z
bool CGfxWin::Drag(int iX, int iY) {
  bool bMoved = false;
  if (m_bCanFocus) {
    int iNewX = m_sWindow.left + iX;
    int iNewY = m_sWindow.top + iY;
    if (!m_bDragX)
      iNewX = m_sWindow.left;
    else if (m_sWindow.left != iNewX)
      bMoved = true;
    if (!m_bDragY)
      iNewY = m_sWindow.top;
    else if (m_sWindow.top != iNewY)
      bMoved = true;
    if (bMoved) bMoved = MoveTo(iNewX, iNewY);
  }
  return bMoved;
}

// FUNCTION: AOA_2_8_0 0x5116B0
// ?SetSize@CGfxWin@@QAE_NHH@Z
bool CGfxWin::SetSize(int iWidth, int iHeight) {
  if (iWidth < m_sMinSize.cx) iWidth = m_sMinSize.cx;
  if (iWidth > m_sMaxSize.cx) iWidth = m_sMaxSize.cx;
  if (iHeight < m_sMinSize.cy) iHeight = m_sMinSize.cy;
  if (iHeight > m_sMaxSize.cy) iHeight = m_sMaxSize.cy;
  bool bChanged = false;
  if (m_sWindow.GetWidth() != iWidth) bChanged = true;
  if (m_sWindow.GetHeight() != iHeight) bChanged = true;
  if (bChanged) {
    m_sWindow.SetSize(iWidth, iHeight);
    CalcClient();
    m_sScreen.SetSize(iWidth, iHeight);
    m_bResized = true;
    m_bDirty = true;
    OnChanged(false, true);
    for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
      m_cNotify[i]->OnWinSized(&m_sRef, &m_sWindow, &m_sScreen);
  }
  return bChanged;
}

// FUNCTION: AOA_2_8_0 0x511860
// ?SetRect@CGfxWin@@QAEXPBUSRect@@@Z
void CGfxWin::SetRect(const SRect* psRect) {
  MoveTo(psRect->left, psRect->top);
  SetSize(psRect->GetWidth(), psRect->GetHeight());
}

// FUNCTION: AOA_2_8_0 0x5118A0
// ?SetLimits@CGfxWin@@QAEX_N0PBUSRect@@@Z
void CGfxWin::SetLimits(bool bX, bool bY, const SRect* psLimits) {
  m_bLimitX = bX;
  m_bLimitY = bY;
  if ((bX || bY) && psLimits) m_sLimits = *psLimits;
}

// FUNCTION: AOA_2_8_0 0x511900
// ?SetMargins@CGfxWin@@QAEXHHHH@Z
void CGfxWin::SetMargins(int iLeft, int iTop, int iRight, int iBottom) {
  m_sMargins.Set(iLeft, iTop, iRight, iBottom);
  CalcInner();
  m_bResized = true;
  m_bDirty = true;
  for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
    m_cNotify[i]->OnWinMargins(&m_sRef, &m_sMargins);
}

// FUNCTION: AOA_2_8_0 0x5119E0
// ?SetMinSize@CGfxWin@@QAEXHH@Z
void CGfxWin::SetMinSize(int iWidth, int iHeight) {
  if (m_sMinSize.cx != iWidth || m_sMinSize.cy != iHeight) {
    m_sMinSize.cx = iWidth;
    m_sMinSize.cy = iHeight;
    SetSize(m_sWindow.GetWidth(), m_sWindow.GetHeight());
  }
}

// FUNCTION: AOA_2_8_0 0x511A30
// ?SetMaxSize@CGfxWin@@QAEXHH@Z
void CGfxWin::SetMaxSize(int iWidth, int iHeight) {
  if (m_sMaxSize.cx != iWidth || m_sMaxSize.cy != iHeight) {
    m_sMaxSize.cx = iWidth;
    m_sMaxSize.cy = iHeight;
    SetSize(m_sWindow.GetWidth(), m_sWindow.GetHeight());
  }
}

// FUNCTION: AOA_2_8_0 0x511A80
// ?SetCanFocus@CGfxWin@@QAEX_N@Z
void CGfxWin::SetCanFocus(bool bOn) {
  m_bCanFocus = bOn;
  if (!bOn && m_bFocused) Focus(false);
}

// FUNCTION: AOA_2_8_0 0x511BA0
// ?SetCanActivate@CGfxWin@@QAEX_N@Z
void CGfxWin::SetCanActivate(bool bOn) {
  m_bCanActivate = bOn;
  if (!bOn && m_bActive) Activate(false);
}

// FUNCTION: AOA_2_8_0 0x511C10
// ?SetCanHover@CGfxWin@@QAEX_N@Z
void CGfxWin::SetCanHover(bool bOn) {
  m_bCanHover = bOn;
  if (!bOn && m_bHover) SetHover(false);
}

// FUNCTION: AOA_2_8_0 0x511C40
// ?SetAutoHide@CGfxWin@@QAEX_NH@Z
void CGfxWin::SetAutoHide(bool bOn, int iShowFor) {
  m_bAutoHide = bOn;
  if (iShowFor >= 0) m_dwShowFor = iShowFor;
}

// FUNCTION: AOA_2_8_0 0x511C70
// ?Tick@CGfxWin@@QAEXK@Z
void CGfxWin::Tick(unsigned long dwNow) {
  m_pcChildMgr->Tick(dwNow);
  if (m_bAutoHide && m_dwShownAt != 0u)
    if (dwNow > m_dwShownAt + m_dwShowFor) Show(false);
}

// FUNCTION: AOA_2_8_0 0x511CB0
// ?ToggleShow@CGfxWin@@QAEXXZ
void CGfxWin::ToggleShow() { Show(!m_bVisible); }

// FUNCTION: AOA_2_8_0 0x511CC0
// ?Show@CGfxWin@@QAEX_N@Z
void CGfxWin::Show(bool bShow) {
  if (m_bVisible != bShow) {
    m_bVisible = bShow;
    m_bDirty = true;
    if (bShow) {
      if (g_pcTime) m_dwShownAt = g_pcTime->m_dwNow;
    } else {
      m_dwShownAt = 0u;
      if (m_bFocused) Focus(false);
    }
    if (!m_pcParent) m_pcChildMgr->TellShown(bShow);
    for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
      m_cNotify[i]->WinChangedVisibile(&m_sRef, m_bVisible);
  }
}

// FUNCTION: AOA_2_8_0 0x511E00
// ?OnTopShown@CGfxWin@@UAEX_N@Z
void CGfxWin::OnTopShown(bool bOn) { m_pcChildMgr->TellShown(bOn); }

// FUNCTION: AOA_2_8_0 0x511E20
// ?Focus@CGfxWin@@QAEX_N@Z
void CGfxWin::Focus(bool bOn) {
  if (m_bFocused != bOn) {
    m_bFocused = bOn;
    if (!m_bFocused)
      Activate(false);
    else if (m_bCanActivate)
      Activate(true);
    for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
      m_cNotify[i]->OnWinFocus(&m_sRef, m_bFocused);
  }
}

// FUNCTION: AOA_2_8_0 0x511F30
// ?Activate@CGfxWin@@QAEX_N@Z
void CGfxWin::Activate(bool bOn) {
  if (m_bCanActivate && m_bActive != bOn) {
    m_bActive = bOn;
    if (m_bRedrawOnActivate) m_bDirty = true;
    for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
      m_cNotify[i]->OnWinActivate(&m_sRef, m_bActive);
  }
}

// FUNCTION: AOA_2_8_0 0x511FA0
// ?SetHover@CGfxWin@@QAEX_N@Z
void CGfxWin::SetHover(bool bOn) {
  if (bOn != false) {
    if (m_bHover != false) {
      return;
    }
    m_bHover = true;
  } else {
    if (m_bHover == false) {
      return;
    }
    m_bHover = false;
  }
  for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++) {
    IWinNotify* pcNotify = m_cNotify[i];
    pcNotify->OnWinHover(&m_sRef, m_bHover);
  }
}

// FUNCTION: AOA_2_8_0 0x512000
// ?SaveState@CGfxWin@@QAEXXZ
void CGfxWin::SaveState() {
  m_sSaved.m_sWindow = m_sWindow;
  m_sSaved.m_bVisible = m_bVisible;
  m_sSaved.m_bSet = true;
}

// FUNCTION: AOA_2_8_0 0x512050
// ?RestoreState@CGfxWin@@QAEX_N@Z
void CGfxWin::RestoreState(bool bShowOnly) {
  if (m_sSaved.m_bSet) {
    if (!bShowOnly) SetRect(&m_sSaved.m_sWindow);
    Show(m_sSaved.m_bVisible);
  }
}

// Before 2.9.2 inline here only: the other files call it out of line.
// FUNCTION: AOA_2_8_0 0x512290
// ?GetInnerScreenRect@CGfxWin@@QAEXPAUSRect@@@Z
#if AOA_VERSION < AOA_2_9_2
inline
#endif
    void CGfxWin::GetInnerScreenRect(SRect* psRect) {
  if (psRect) {
    if (m_pcParent) {
      m_pcParent->GetInnerScreenRect(psRect);
      psRect->Offset(m_sWindow.left, m_sWindow.top);
      psRect->Offset(m_sInner.left, m_sInner.top);
      psRect->SetSize(m_sInner.GetWidth(), m_sInner.GetHeight());
    } else {
      *psRect = m_sInner;
      psRect->Offset(m_sWindow.left, m_sWindow.top);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x5120C0
// ?UpdateScreenRect@CGfxWin@@QAE_NXZ
bool CGfxWin::UpdateScreenRect() {
  SRect sScreen;
  GetScreenRect(&sScreen);
  bool bMoved = m_sScreen.left != sScreen.left || m_sScreen.top != sScreen.top;
  m_sScreen = sScreen;
  if (bMoved) {
    OnChanged(true, false);
    for (unsigned int i = 0u; i < m_cNotify.GetCount(); i++)
      m_cNotify[i]->OnWinScreenMoved(&m_sRef, &m_sScreen);
    if (m_pcChildMgr) m_pcChildMgr->UpdateScreenRects();
  }
  return bMoved;
}

// FUNCTION: AOA_2_8_0 0x512270
// ?SetSize@SRect@@QAEXHH@Z

// FUNCTION: AOA_2_8_0 0x512390
// ?HitTest@CGfxWin@@QAE_NHH@Z
bool CGfxWin::HitTest(int iX, int iY) {
  if (iX < m_sScreen.left) return false;
  if (iX > m_sScreen.right) return false;
  if (iY < m_sScreen.top) return false;
  bool b = iY <= m_sScreen.bottom;
  return b;
}

// FUNCTION: AOA_2_8_0 0x5123D0
// ?OnKey@CGfxWin@@UAE_NPAVCKeyMgr@@@Z
bool CGfxWin::OnKey(CKeyMgr* pcKeyMgr) {
  if (!m_bVisible) return false;
#line 832
  AOA_ASSERT(pcKeyMgr);
  bool bUsed = m_pcChildMgr->OnKey(pcKeyMgr);
  if (!bUsed) {
    bUsed = true;
    if (pcKeyMgr->IsDown(VK_NUMPAD8))
      Activate(false);
    else
      bUsed = false;
  }
  return bUsed;
}

// Handles the mouse over the window: hovering, a click, dragging. Returns the
// window that takes it, one inside this one first; 0 for none.
// FUNCTION: AOA_2_8_0 0x5124A0
// ?OnMouse@CGfxWin@@UAEPAV1@PAVCGameWndMgr@@@Z
CGfxWin* CGfxWin::OnMouse(CGameWndMgr* pcMouse) {
  bool bDragged = pcMouse->m_pcDragWin == this;
  if (!m_bVisible) {
    if (bDragged) pcMouse->m_pcDragWin = 0;
    return 0;
  }
  bool bInside = pcMouse->IsOver(&m_sScreen);
  // is the mouse over it now? Of some windows only one at a time can be under
  // it
  if (m_bCanHover) {
    if (bDragged || bInside) {
      if (!m_bHover) {
        if (!bDragged && m_bHoverAlone && m_pcMgr) {
          CGfxWin* pcOther = m_pcMgr->FindHover(this);
          if (pcOther) pcOther->SetHover(false);
        }
        SetHover(true);
      }
    } else if (m_bHover)
      SetHover(false);
  }
  if (m_bCanFocus) {
    // the windows inside come first
    CGfxWin* pcHit = m_pcChildMgr->OnMouse(pcMouse);
    if (pcHit) return pcHit;
    if (pcMouse->m_bChanged || pcMouse->m_sButtons.m_bLeft == 1u) {
      // a click brings it to the front and begins to drag it
      if (!bDragged) {
        if (!bInside || !pcMouse->m_bChanged) return 0;
        if (!m_bFocused && m_bCanFocus) Focus(true);
        if (!m_bActive && m_bCanActivate) Activate(true);
        pcMouse->m_pcDragWin = this;
        if (m_bGrabCursor) {
          SetGrab(pcMouse->GetX() - m_sScreen.left,
                  pcMouse->GetY() - m_sScreen.top);
        }
      }
      if (pcMouse->m_sButtons.m_bLeft == 1u) {
        // move it as far as the mouse has moved
        Drag(pcMouse->GetMoveX(), pcMouse->GetMoveY());
        if (m_bGrabCursor)
          pcMouse->SetCenter(m_sGrab.x + m_sScreen.left,
                             m_sGrab.y + m_sScreen.top);
      }
      return this;
    }
    if (pcMouse->m_pcDragWin == this) pcMouse->m_pcDragWin = 0;
  }
  return 0;
}

// FUNCTION: AOA_2_8_0 0x5126F0
// ?Write@CGfxWin@@UAEXPAVCDataStream@@@Z
void CGfxWin::Write(CDataStream* pcStream) {
  pcStream->Write((uint32)WIN_STREAM_ID);
  pcStream->Write((uint32)WIN_STREAM_VERSION);
  pcStream->Write(m_sScreen);
  pcStream->Write((uint32)m_bVisible);
}

// FUNCTION: AOA_2_8_0 0x5128F0
// ?Read@CGfxWin@@UAE_NPAVCDataStream@@_N@Z
bool CGfxWin::Read(CDataStream* pcStream, bool bSize) {
  bSize &= m_bLoadSize;
  uint32 uId;
  pcStream->Read(uId);
  if (uId != WIN_STREAM_ID) {
    pcStream->Rewind(sizeof(uId));
    return false;
  }
  uint32 uVersion;
  pcStream->Read(uVersion);
  if (VERSION_MAJOR(uVersion) != VERSION_MAJOR(WIN_STREAM_VERSION)) {
#line 962
    AOA_ASSERT(false);
  }
  SRect sRect;
  pcStream->Read(sRect);
  if (bSize)
    SetRect(&sRect);
  else
    MoveTo(sRect.left, sRect.top);
  uint32 uVisible;
  pcStream->Read(uVisible);
  Show(uVisible != 0u);
  return true;
}

// FUNCTION: AOA_2_8_0 0x512BA0
// ?BringToTop@CGfxWin@@QAEXXZ
void CGfxWin::BringToTop() {
  if (m_pcMgr) m_pcMgr->BringToTop(this);
}

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x410320
// ??4SRect@@QAEAAU0@ABU0@@Z
