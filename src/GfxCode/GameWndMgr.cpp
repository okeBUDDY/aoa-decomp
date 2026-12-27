// The in-game mouse state (see GameWndMgr.hpp). No __FILE__ reference
// survives.
// clang-format off: the headers below need these first
#include "StdAfx.h"
// clang-format on
#include "GameWndMgr.hpp"
#include "Timer.hpp"

extern CTimer* g_pcTime;  // 0x5E350C
// GLOBAL: AOA_2_8_0 0x6077A8
CGameWndMgr* g_pcGameWndMgr = NULL;

// FUNCTION: AOA_2_8_0 0x50E4C0
// ??0CGameWndMgr@@QAE@XZ
CGameWndMgr::CGameWndMgr() {
  m_iCursorX = 0;
  m_iCursorY = 0;
  m_iLastX = 0;
  m_iLastY = 0;
  m_dwMoveTime = 0u;
  m_bMoved = false;
  m_iWheel = 0;
  m_bWheelMoved = false;
  m_iOriginX = 0;
  m_iOriginY = 0;
  m_dwButtons = 0u;
  m_sLeft.Clear();
  m_sRight.Clear();
  m_sMiddle.Clear();
  m_bChanged = false;
  m_dwEventTime = 0u;
  m_iLastEvent = 0;
  m_bShowCursor = false;
  m_uHideDelay = 0u;
  m_pcDragWin = 0;
  m_pcGrabWin = 0;
}

// FUNCTION: AOA_2_8_0 0x50E550
CGameWndMgr::~CGameWndMgr() {}

// FUNCTION: AOA_2_8_0 0x50E610
void CGameWndMgr::OnWheel(int iDelta) {
  m_bWheelMoved = true;
  m_iWheel += iDelta / WHEEL_DELTA;
}

// FUNCTION: AOA_2_8_0 0x50E640
void CGameWndMgr::OnButton(UINT uMsg) {
  DWORD dwNow;
  switch (uMsg) {
    case WM_LBUTTONDBLCLK:
      m_sButtons.SetDouble(1u);
      m_sLeft.m_iX = m_iCursorX;
      m_sLeft.m_bDown = true;
      m_sLeft.m_bPressed = true;
      m_sLeft.m_iY = m_iCursorY;
      dwNow = g_pcTime->m_dwNow;
      m_iLastEvent = MOUSE_EVENT_LEFT;
      m_sLeft.m_dwDownTime = dwNow;
      m_dwEventTime = dwNow;
      break;
    case WM_LBUTTONDOWN:
      m_sButtons.SetLeft(1u);
      m_sLeft.m_iX = m_iCursorX;
      m_sLeft.m_bDown = true;
      m_sLeft.m_bPressed = true;
      m_sLeft.m_iY = m_iCursorY;
      dwNow = g_pcTime->m_dwNow;
      m_iLastEvent = MOUSE_EVENT_LEFT;
      m_sLeft.m_dwDownTime = dwNow;
      m_dwEventTime = dwNow;
      break;
    case WM_RBUTTONDOWN:
      m_sButtons.SetRight(1u);
      m_sRight.m_iX = m_iCursorX;
      m_sRight.m_bDown = true;
      m_sRight.m_bPressed = true;
      m_sRight.m_iY = m_iCursorY;
      dwNow = g_pcTime->m_dwNow;
      m_iLastEvent = MOUSE_EVENT_RIGHT;
      m_sRight.m_dwDownTime = dwNow;
      m_dwEventTime = dwNow;
      break;
    case WM_MBUTTONDOWN:
      m_sButtons.SetMiddle(1u);
      m_sMiddle.m_iX = m_iCursorX;
      m_sMiddle.m_bDown = true;
      m_sMiddle.m_bPressed = true;
      m_sMiddle.m_iY = m_iCursorY;
      dwNow = g_pcTime->m_dwNow;
      m_iLastEvent = MOUSE_EVENT_MIDDLE;
      m_sMiddle.m_dwDownTime = dwNow;
      m_dwEventTime = dwNow;
      break;
    case WM_LBUTTONUP:
      m_sButtons.SetLeft(0u);
      m_sButtons.SetDouble(0u);
      m_sLeft.m_bDown = false;
      dwNow = g_pcTime->m_dwNow;
      m_iLastEvent = MOUSE_EVENT_LEFT;
      m_sLeft.m_dwUpTime = dwNow;
      m_dwEventTime = dwNow;
      break;
    case WM_RBUTTONUP:
      m_sButtons.SetRight(0u);
      m_sRight.m_bDown = false;
      dwNow = g_pcTime->m_dwNow;
      m_iLastEvent = MOUSE_EVENT_RIGHT;
      m_sRight.m_dwUpTime = dwNow;
      m_dwEventTime = dwNow;
      break;
    case WM_MBUTTONUP:
      m_sButtons.SetMiddle(0u);
      m_sMiddle.m_bDown = false;
      dwNow = g_pcTime->m_dwNow;
      m_iLastEvent = MOUSE_EVENT_MIDDLE;
      m_sMiddle.m_dwUpTime = dwNow;
      m_dwEventTime = dwNow;
      break;
  }
  m_bChanged = true;
  m_bShowCursor = true;
}

// FUNCTION: AOA_2_8_0 0x50E7C0
void CGameWndMgr::OnMove(int x, int y) {
  m_iOriginX = x;
  m_iOriginY = y;
}

// FUNCTION: AOA_2_8_0 0x50E7E0
void CGameWndMgr::SetCursor(int x, int y) {
  if (m_iCursorX != x || m_iCursorY != y) {
    m_iCursorX = x;
    m_iCursorY = y;
    DWORD dwNow = g_pcTime->m_dwNow;
    m_iLastEvent = MOUSE_EVENT_MOVE;
    m_dwMoveTime = dwNow;
    m_dwEventTime = dwNow;
    m_bMoved = true;
    m_bShowCursor = true;
  }
}

// FUNCTION: AOA_2_8_0 0x50E820
// ?SetCenter@CGameWndMgr@@QAEXHH@Z
void CGameWndMgr::SetCenter(int x, int y) {
  SetCursor(x, y);
  SetCursorPos(m_iOriginX + x, m_iOriginY + y);
}

// FUNCTION: AOA_2_8_0 0x50E870
void CGameWndMgr::Tick() {
  m_bMoved = false;
  m_bChanged = false;
  m_sRight.m_bPressed = false;
  m_sLeft.m_bPressed = false;
  m_sMiddle.m_bPressed = false;
  m_iWheel = 0;
  m_bWheelMoved = false;
  m_iLastX = m_iCursorX;
  m_iLastY = m_iCursorY;
  if (m_uHideDelay > 0u && m_dwButtons == 0u &&
      g_pcTime->m_dwNow - m_dwEventTime > m_uHideDelay)
    m_bShowCursor = false;
}
