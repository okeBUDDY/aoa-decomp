// The in-game mouse state (see GameWndMgr.hpp). No __FILE__ reference
// survives.

// the headers below need these first
#include "StdAfx.h"

#include "GameWndMgr.hpp"
#include "Timer.hpp"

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
  m_iLastEvent = MOUSE_EVENT_MOVE;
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

// Notes which mouse button went down or up, where and when.
// FUNCTION: AOA_2_8_0 0x50E640
void CGameWndMgr::OnButton(UINT uMsg) {
  switch (uMsg) {
    case WM_LBUTTONDBLCLK:
      m_sButtons.SetDouble(1u);
      m_sLeft.m_iX = m_iCursorX;
      m_sLeft.m_bDown = true;
      m_sLeft.m_bPressed = true;
      m_sLeft.m_iY = m_iCursorY;
      m_sLeft.m_dwDownTime = g_pcTime->m_dwNow;
      m_dwEventTime = m_sLeft.m_dwDownTime;
      m_iLastEvent = MOUSE_EVENT_LEFT;
      break;
    case WM_LBUTTONDOWN:
      m_sButtons.SetLeft(1u);
      m_sLeft.m_iX = m_iCursorX;
      m_sLeft.m_bDown = true;
      m_sLeft.m_bPressed = true;
      m_sLeft.m_iY = m_iCursorY;
      m_sLeft.m_dwDownTime = g_pcTime->m_dwNow;
      m_dwEventTime = m_sLeft.m_dwDownTime;
      m_iLastEvent = MOUSE_EVENT_LEFT;
      break;
    case WM_RBUTTONDOWN:
      m_sButtons.SetRight(1u);
      m_sRight.m_iX = m_iCursorX;
      m_sRight.m_bDown = true;
      m_sRight.m_bPressed = true;
      m_sRight.m_iY = m_iCursorY;
      m_sRight.m_dwDownTime = g_pcTime->m_dwNow;
      m_dwEventTime = m_sRight.m_dwDownTime;
      m_iLastEvent = MOUSE_EVENT_RIGHT;
      break;
    case WM_MBUTTONDOWN:
      m_sButtons.SetMiddle(1u);
      m_sMiddle.m_iX = m_iCursorX;
      m_sMiddle.m_bDown = true;
      m_sMiddle.m_bPressed = true;
      m_sMiddle.m_iY = m_iCursorY;
      m_sMiddle.m_dwDownTime = g_pcTime->m_dwNow;
      m_dwEventTime = m_sMiddle.m_dwDownTime;
      m_iLastEvent = MOUSE_EVENT_MIDDLE;
      break;
    case WM_LBUTTONUP:
      m_sButtons.SetLeft(0u);
      m_sButtons.SetDouble(0u);
      m_sLeft.m_bDown = false;
      m_sLeft.m_dwUpTime = g_pcTime->m_dwNow;
      m_dwEventTime = m_sLeft.m_dwUpTime;
      m_iLastEvent = MOUSE_EVENT_LEFT;
      break;
    case WM_RBUTTONUP:
      m_sButtons.SetRight(0u);
      m_sRight.m_bDown = false;
      m_sRight.m_dwUpTime = g_pcTime->m_dwNow;
      m_dwEventTime = m_sRight.m_dwUpTime;
      m_iLastEvent = MOUSE_EVENT_RIGHT;
      break;
    case WM_MBUTTONUP:
      m_sButtons.SetMiddle(0u);
      m_sMiddle.m_bDown = false;
      m_sMiddle.m_dwUpTime = g_pcTime->m_dwNow;
      m_dwEventTime = m_sMiddle.m_dwUpTime;
      m_iLastEvent = MOUSE_EVENT_MIDDLE;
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
    m_dwMoveTime = g_pcTime->m_dwNow;
    m_dwEventTime = m_dwMoveTime;
    m_bMoved = true;
    m_iLastEvent = MOUSE_EVENT_MOVE;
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
