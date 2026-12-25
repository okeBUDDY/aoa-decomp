// Main frame window and the frame statistics (0x40b120-0x40b3b8). No __FILE__ reference survives, so the
// file name is a placeholder.
#include "StdAfx.h"
#include "AoAMainWnd.h"
#include "AoAGame.h"
#include "../DirectXCode/Dx7Api.hpp"

// FUNCTION: 0x40b120
CFrameStats g_cFrameStats;              // 0x5e2e18

// FUNCTION: 0x40b150 ?Tick@CFrameStats@@QAEXK@Z
void CFrameStats::Tick(DWORD dwNow)
{
    if (dwNow == m_dwTime)
        return;
    if (m_dwTime)
        m_dwDelta = dwNow - m_dwTime;
    m_dwTime = dwNow;
    m_dwTotal += m_dwDelta;
    m_dwFrames++;
    if (m_dwDelta == 0)
        return;
    if (m_dwRateTime)
        m_dwRate = (m_dwFrames - m_dwRateFrames) / (dwNow - m_dwRateTime);
    m_dwRateTime = dwNow;
    m_dwRateFrames = m_dwFrames;
}

// FUNCTION: 0x40b1b0 ?_GetBaseClass@CAoAMainWnd@@KGPAUCRuntimeClass@@XZ
// FUNCTION: 0x40b1c0 ?GetRuntimeClass@CAoAMainWnd@@UBEPAUCRuntimeClass@@XZ
IMPLEMENT_DYNAMIC(CAoAMainWnd, CWnd)

// FUNCTION: 0x40b1f0
CAoAMainWnd::CAoAMainWnd()
{
}

// FUNCTION: 0x40b210 ??_GCAoAMainWnd@@UAEPAXI@Z
// FUNCTION: 0x40b230 ??1CAoAMainWnd@@UAE@XZ
CAoAMainWnd::~CAoAMainWnd()
{
}

// FUNCTION: 0x40b1d0 ?_GetBaseMessageMap@CAoAMainWnd@@KGPBUAFX_MSGMAP@@XZ
// FUNCTION: 0x40b1e0 ?GetMessageMap@CAoAMainWnd@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CAoAMainWnd, CWnd)
    ON_WM_CREATE()
    ON_WM_SETFOCUS()
    ON_WM_SIZE()
    ON_WM_MOVE()
END_MESSAGE_MAP()

// FUNCTION: 0x40b240
int CAoAMainWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    // centre on the screen
    CRect rc;
    GetWindowRect(&rc);
    int iWidth = rc.right - rc.left;
    int iX = (GetSystemMetrics(SM_CXSCREEN) - iWidth) >> 1;
    int iHeight = rc.bottom - rc.top;
    int iY = (GetSystemMetrics(SM_CYSCREEN) - iHeight) >> 1;
    SetWindowPos(NULL, iX, iY, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    return 0;
}

// FUNCTION: 0x40b2c0
BOOL CAoAMainWnd::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CWnd::PreCreateWindow(cs))
        return FALSE;
    return TRUE;
}

// FUNCTION: 0x40b2e0
LRESULT CAoAMainWnd::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = AoAWndProc(m_hWnd, message, wParam, lParam);
    if (lResult == -1)
        lResult = CWnd::DefWindowProc(message, wParam, lParam);
    return lResult;
}

// FUNCTION: 0x40b320
void CAoAMainWnd::OnSize(UINT nType, int cx, int cy)
{
    CWnd::OnSize(nType, cx, cy);
    CRect rc;
    GetClientRect(&rc);
}

// FUNCTION: 0x40b350
void CAoAMainWnd::OnMove(int x, int y)
{
    CWnd::OnMove(x, y);
    CRect rc;
    GetClientRect(&rc);
    ClientToScreen(&rc);
    if (g_pDx7Api && g_pDx7Api->m_bActive && g_pDx7Api->m_iMode != 2)
        g_pDx7Api->m_c3DSurface.SetPosition(rc.left, rc.top);
}

// FUNCTION: 0x40b3b0
void CAoAMainWnd::OnSetFocus(CWnd* pOldWnd)
{
    CWnd::OnSetFocus(pOldWnd);
}
