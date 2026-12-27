// 2D button window, 0x512BC0 to 0x512FF0.
// (a file of its own: the exe calls functions of CGfxWin here that VC6 would
// expand if they stood in this file; the file's name is ours)

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "GameWndMgr.hpp"
#include "WinMgr.hpp"

#define DEFAULT_REPEAT_DELAY 120u  // ms

// FUNCTION: AOA_2_8_0 0x512BC0
// ??0CWinBtn@@QAE@PBD@Z
CWinBtn::CWinBtn(const char* pcName) : CGfxWin(0) {
  if (pcName) SetName(pcName);
  m_uUnusedB = 0u;
  m_bPressed = false;
  m_bDragX = false;
  m_bDragY = false;
  m_bSizeX = false;
  m_bSizeY = false;
  m_bGrabCursor = false;
  Show(true);
  SetCanHover(true);
  m_iMode = BTNMODE_PUSH;
  m_sTimes.m_dwUnusedStart = 0u;
  m_sTimes.m_dwUnusedDelay = DEFAULT_REPEAT_DELAY;
  m_cBtnNotify.SetSimpleCopy(true);
}

// SYNTHETIC: AOA_2_8_0 0x512CA0
// ??_GCWinBtn@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x512CC0
// ??1CWinBtn@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x512D30
// ?SetMode@CWinBtn@@QAEXH@Z
void CWinBtn::SetMode(int iMode) {
  if (m_iMode != iMode) m_iMode = iMode;
}

// FUNCTION: AOA_2_8_0 0x512D50
// ?OnMouse@CWinBtn@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CWinBtn::OnMouse(CGameWndMgr* pcMouse) {
  CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
  if (pcMouse->m_bChanged) {
    bool bInside = HitTest(pcMouse->GetX(), pcMouse->GetY());
    if (m_iMode == BTNMODE_PUSH) {
      if (pcHit && pcMouse->m_sButtons.m_bLeft == 1u) {
        if (m_bPressed) return pcHit;
        Press(true, bInside, true);
        return pcHit;
      }
      Press(false, bInside, true);
      SetHover(false);
      return pcHit;
    }
    if (m_iMode == BTNMODE_TOGGLE)
      if (pcHit && pcMouse->m_sButtons.m_bLeft == 1u)
        Press(!m_bPressed, bInside, true);
  }
  return pcHit;
}

// FUNCTION: AOA_2_8_0 0x512E10
// ?Press@CWinBtn@@QAEX_N00@Z
void CWinBtn::Press(bool bDown, bool bInside, bool bNotify) {
  if (bDown) {
    if (!m_bPressed) {
      m_bPressed = true;
      OnPress(true, false);
      if (bNotify)
        for (unsigned int i = 0u; i < m_cBtnNotify.GetCount(); i++)
          m_cBtnNotify[i]->OnPress(this, true, false);
    }
  } else if (m_bPressed) {
    m_bPressed = false;
    OnPress(false, bInside);
    if (bNotify)
      for (unsigned int i = 0u; i < m_cBtnNotify.GetCount(); i++)
        m_cBtnNotify[i]->OnPress(this, false, bInside);
  }
}

// FUNCTION: AOA_2_8_0 0x512ED0
// ?AddListener@CWinBtn@@QAEXPAVIWinBtnNotify@@PAVIWinNotify@@@Z
void CWinBtn::AddListener(IWinBtnNotify* pcBtnNotify, IWinNotify* pcNotify) {
  if (pcNotify) Attach(pcNotify);
  for (unsigned int i = 0u; i < m_cBtnNotify.GetCount(); i++)
    if (m_cBtnNotify[i] == pcBtnNotify) return;
  m_cBtnNotify.Add(1u, &pcBtnNotify);
}
