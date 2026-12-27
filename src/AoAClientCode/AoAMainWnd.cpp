// Main frame window and the frame statistics (0x40b120-0x40b3b8). No __FILE__ reference survives, so the
// file name is a placeholder.
#include "StdAfx.h"
#include "AoAMainWnd.h"
#include "AoAGame.h"
#include "Dx7Api.hpp"

// SYNTHETIC: AOA_2_8_0 0x40b120
// $E
// GLOBAL: AOA_2_8_0 0x5e2e18
CFrameStats g_cFrameStats;

// FUNCTION: AOA_2_8_0 0x40b150
// ?Tick@CFrameStats@@QAEXK@Z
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

// FUNCTION: AOA_2_8_0 0x40b1b0
// ?_GetBaseClass@CMainFrame@@KGPAUCRuntimeClass@@XZ
// FUNCTION: AOA_2_8_0 0x40b1c0
// ?GetRuntimeClass@CMainFrame@@UBEPAUCRuntimeClass@@XZ
IMPLEMENT_DYNAMIC(CMainFrame, CWnd)

// FUNCTION: AOA_2_8_0 0x40b1d0
// ?_GetBaseMessageMap@CMainFrame@@KGPBUAFX_MSGMAP@@XZ
// FUNCTION: AOA_2_8_0 0x40b1e0
// ?GetMessageMap@CMainFrame@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CMainFrame, CWnd)
    ON_WM_CREATE()
    ON_WM_SETFOCUS()
    ON_WM_SIZE()
    ON_WM_MOVE()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x40b1f0
CMainFrame::CMainFrame()
{
}

// SYNTHETIC: AOA_2_8_0 0x40b210
// ??_GCMainFrame@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x40b230
// ??1CMainFrame@@UAE@XZ
CMainFrame::~CMainFrame()
{
}

// FUNCTION: AOA_2_8_0 0x40b240
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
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

// FUNCTION: AOA_2_8_0 0x40b2c0
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CWnd::PreCreateWindow(cs))
        return FALSE;
    return TRUE;
}

// FUNCTION: AOA_2_8_0 0x40b2e0
// ?DefWindowProcA@CMainFrame@@MAEJIIJ@Z
LRESULT CMainFrame::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = AoAWndProc(m_hWnd, message, wParam, lParam);
    if (lResult == -1)
        lResult = CWnd::DefWindowProc(message, wParam, lParam);
    return lResult;
}

// FUNCTION: AOA_2_8_0 0x40b320
void CMainFrame::OnSize(UINT nType, int cx, int cy)
{
    CWnd::OnSize(nType, cx, cy);
    CRect rc;
    GetClientRect(&rc);
}

// FUNCTION: AOA_2_8_0 0x40b350
void CMainFrame::OnMove(int x, int y)
{
    CWnd::OnMove(x, y);
    CRect rc;
    GetClientRect(&rc);
    ClientToScreen(&rc);
    if (g_pcGfx && g_pcGfx->m_bActive && g_pcGfx->m_iMode != 2)
        g_pcGfx->m_c3DSurface.SetPosition(rc.left, rc.top);
}

// FUNCTION: AOA_2_8_0 0x40b3b0
void CMainFrame::OnSetFocus(CWnd* pOldWnd)
{
    CWnd::OnSetFocus(pOldWnd);
}
