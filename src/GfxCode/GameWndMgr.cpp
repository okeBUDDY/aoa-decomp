// The in-game mouse state (see GameWndMgr.hpp). No __FILE__ reference
// survives; the file name is a placeholder.
#include "../AoAClientCode/StdAfx.h"
#include "GameWndMgr.hpp"
#include "../UtilCode/Timer.hpp"

extern CTimer* g_pTimer;             // 0x5e350c

// FUNCTION: 0x50e4c0 ??0CGameWndMgr@@QAE@XZ
CGameWndMgr::CGameWndMgr()
{
    m_iCursorX = 0;
    m_iCursorY = 0;
    m_iLastX = 0;
    m_iLastY = 0;
    m_dwMoveTime = 0;
    m_bMoved = false;
    m_iWheel = 0;
    m_bWheelMoved = false;
    m_iOriginX = 0;
    m_iOriginY = 0;
    m_dwButtons = 0;
    m_sLeft.Clear();
    m_sRight.Clear();
    m_sMiddle.Clear();
    m_bChanged = false;
    m_dwEventTime = 0;
    m_iLastEvent = 0;
    m_bShowCursor = false;
    m_uHideDelay = 0;
    m_pcDragWin = 0;
    m_pcGrabWin = 0;
}

// FUNCTION: 0x50e550
CGameWndMgr::~CGameWndMgr()
{
}

// FUNCTION: 0x50e610
void CGameWndMgr::OnWheel(int iDelta)
{
    m_bWheelMoved = true;
    m_iWheel += iDelta / WHEEL_DELTA;
}

// FUNCTION: 0x50e640
void CGameWndMgr::OnButton(UINT uMsg)
{
    DWORD dwNow;
    switch (uMsg)
    {
    case WM_LBUTTONDBLCLK:
        m_sButtons.m_bDouble = 1;
        m_sLeft.m_iX = m_iCursorX;
        m_sLeft.m_bDown = true;
        m_sLeft.m_bPressed = true;
        m_sLeft.m_iY = m_iCursorY;
        dwNow = g_pTimer->m_dwNow;
        m_iLastEvent = MOUSE_EVENT_LEFT;
        m_sLeft.m_dwDownTime = dwNow;
        m_dwEventTime = dwNow;
        break;
    case WM_LBUTTONDOWN:
        m_sButtons.m_bLeft = 1;
        m_sLeft.m_iX = m_iCursorX;
        m_sLeft.m_bDown = true;
        m_sLeft.m_bPressed = true;
        m_sLeft.m_iY = m_iCursorY;
        dwNow = g_pTimer->m_dwNow;
        m_iLastEvent = MOUSE_EVENT_LEFT;
        m_sLeft.m_dwDownTime = dwNow;
        m_dwEventTime = dwNow;
        break;
    case WM_RBUTTONDOWN:
        m_sButtons.m_bRight = 1;
        m_sRight.m_iX = m_iCursorX;
        m_sRight.m_iY = m_iCursorY;
        m_sRight.m_bDown = true;
        m_sRight.m_bPressed = true;
        dwNow = g_pTimer->m_dwNow;
        m_iLastEvent = MOUSE_EVENT_RIGHT;
        m_sRight.m_dwDownTime = dwNow;
        m_dwEventTime = dwNow;
        break;
    case WM_MBUTTONDOWN:
        m_sButtons.m_bMiddle = 1;
        m_sMiddle.m_iX = m_iCursorX;
        m_sMiddle.m_iY = m_iCursorY;
        m_sMiddle.m_bDown = true;
        m_sMiddle.m_bPressed = true;
        dwNow = g_pTimer->m_dwNow;
        m_iLastEvent = MOUSE_EVENT_MIDDLE;
        m_sMiddle.m_dwDownTime = dwNow;
        m_dwEventTime = dwNow;
        break;
    case WM_LBUTTONUP:
        m_sButtons.m_bLeft = 0;
        m_sButtons.m_bDouble = 0;
        m_sLeft.m_bDown = false;
        dwNow = g_pTimer->m_dwNow;
        m_iLastEvent = MOUSE_EVENT_LEFT;
        m_sLeft.m_dwUpTime = dwNow;
        m_dwEventTime = dwNow;
        break;
    case WM_RBUTTONUP:
        m_sButtons.m_bRight = 0;
        m_sRight.m_bDown = false;
        dwNow = g_pTimer->m_dwNow;
        m_iLastEvent = MOUSE_EVENT_RIGHT;
        m_sRight.m_dwUpTime = dwNow;
        m_dwEventTime = dwNow;
        break;
    case WM_MBUTTONUP:
        m_sButtons.m_bMiddle = 0;
        m_sMiddle.m_bDown = false;
        dwNow = g_pTimer->m_dwNow;
        m_iLastEvent = MOUSE_EVENT_MIDDLE;
        m_sMiddle.m_dwUpTime = dwNow;
        m_dwEventTime = dwNow;
        break;
    }
    m_bChanged = true;
    m_bShowCursor = true;
}

// FUNCTION: 0x50e7c0
void CGameWndMgr::OnMove(int x, int y)
{
    m_iOriginX = x;
    m_iOriginY = y;
}

// FUNCTION: 0x50e7e0
void CGameWndMgr::SetCursor(int x, int y)
{
    if (m_iCursorX != x || m_iCursorY != y)
    {
        m_iCursorX = x;
        m_iCursorY = y;
        DWORD dwNow = g_pTimer->m_dwNow;
        m_iLastEvent = MOUSE_EVENT_MOVE;
        m_dwMoveTime = dwNow;
        m_dwEventTime = dwNow;
        m_bMoved = true;
        m_bShowCursor = true;
    }
}

// FUNCTION: 0x50e820 ?SetCenter@CGameWndMgr@@QAEXHH@Z
void CGameWndMgr::SetCenter(int x, int y)
{
    if (m_iCursorX != x || m_iCursorY != y)
    {
        m_iCursorX = x;
        m_iCursorY = y;
        DWORD dwNow = g_pTimer->m_dwNow;
        m_iLastEvent = MOUSE_EVENT_MOVE;
        m_dwMoveTime = dwNow;
        m_dwEventTime = dwNow;
        m_bMoved = true;
        m_bShowCursor = true;
    }
    SetCursorPos(m_iOriginX + x, m_iOriginY + y);
}

// FUNCTION: 0x50e870
void CGameWndMgr::Tick()
{
    m_bMoved = false;
    m_bChanged = false;
    m_sRight.m_bPressed = false;
    m_sLeft.m_bPressed = false;
    m_sMiddle.m_bPressed = false;
    m_iWheel = 0;
    m_bWheelMoved = false;
    m_iLastX = m_iCursorX;
    m_iLastY = m_iCursorY;
    if (m_uHideDelay > 0 && m_dwButtons == 0 &&
        g_pTimer->m_dwNow - m_dwEventTime > m_uHideDelay)
        m_bShowCursor = false;
}
