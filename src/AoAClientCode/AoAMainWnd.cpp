// Main frame window and the frame statistics (0x40B120-0x40B3B8). No __FILE__
// reference survives.

// the headers below need these first
#include "StdAfx.h"

#include "AoAGame.h"
#include "AoAMainWnd.h"
#include "Dx7Api.hpp"

// SYNTHETIC: AOA_2_8_0 0x40B120
// $E
// GLOBAL: AOA_2_8_0 0x5E2E18
CFrameStats g_cFrameStats;

// GUESS: not in the exe, the linker dropped it. Known from: the place of
// LoadCursorA among the exe's imports. Made up: the rest.
HCURSOR GetArrowCursor() { return LoadCursor(NULL, IDC_ARROW); }

// FUNCTION: AOA_2_8_0 0x40B150
// ?Tick@CFrameStats@@QAEXK@Z
void CFrameStats::Tick(DWORD dwNow) {
  if (dwNow == m_dwTime) return;
  if (m_dwTime) m_dwDelta = dwNow - m_dwTime;
  m_dwTime = dwNow;
  m_dwTotal += m_dwDelta;
  m_dwFrames++;
  if (m_dwDelta == 0u) return;
  if (m_dwRateTime)
    m_dwRate = (m_dwFrames - m_dwRateFrames) / (dwNow - m_dwRateTime);
  m_dwRateTime = dwNow;
  m_dwRateFrames = m_dwFrames;
}

// FUNCTION: AOA_2_8_0 0x40B1B0
// ?_GetBaseClass@CMainFrame@@KGPAUCRuntimeClass@@XZ
// FUNCTION: AOA_2_8_0 0x40B1C0
// ?GetRuntimeClass@CMainFrame@@UBEPAUCRuntimeClass@@XZ
IMPLEMENT_DYNAMIC(CMainFrame, CWnd)

// FUNCTION: AOA_2_8_0 0x40B1D0
// ?_GetBaseMessageMap@CMainFrame@@KGPBUAFX_MSGMAP@@XZ
// FUNCTION: AOA_2_8_0 0x40B1E0
// ?GetMessageMap@CMainFrame@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CMainFrame, CWnd)
ON_WM_CREATE()
ON_WM_SETFOCUS()
ON_WM_SIZE()
ON_WM_MOVE()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x40B1F0
CMainFrame::CMainFrame() {}

// SYNTHETIC: AOA_2_8_0 0x40B210
// ??_GCMainFrame@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x40B230
// ??1CMainFrame@@UAE@XZ
CMainFrame::~CMainFrame() {}

// FUNCTION: AOA_2_8_0 0x40B240
int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct) {
  if (CWnd::OnCreate(lpCreateStruct) == -1) return -1;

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

// FUNCTION: AOA_2_8_0 0x40B2C0
BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs) {
  if (!CWnd::PreCreateWindow(cs)) return FALSE;
  return TRUE;
}

// FUNCTION: AOA_2_8_0 0x40B2E0
// ?DefWindowProcA@CMainFrame@@MAEJIIJ@Z
LRESULT CMainFrame::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) {
  LRESULT lResult = AoAWndProc(m_hWnd, message, wParam, lParam);
  if (lResult == WNDPROC_NOT_HANDLED)
    lResult = CWnd::DefWindowProc(message, wParam, lParam);
  return lResult;
}

// FUNCTION: AOA_2_8_0 0x40B320
void CMainFrame::OnSize(UINT nType, int cx, int cy) {
  CWnd::OnSize(nType, cx, cy);
  CRect rc;
  GetClientRect(&rc);
}

// FUNCTION: AOA_2_8_0 0x40B350
void CMainFrame::OnMove(int x, int y) {
  CWnd::OnMove(x, y);
  CRect rc;
  GetClientRect(&rc);
  ClientToScreen(&rc);
  if (g_pcGfx && g_pcGfx->m_bActive &&
      g_pcGfx->m_iCoopLevel != GFXMODE_EXCLUSIVE)
    g_pcGfx->m_c3DSurface.SetPosition(rc.left, rc.top);
}

// FUNCTION: AOA_2_8_0 0x40B3B0
void CMainFrame::OnSetFocus(CWnd* pOldWnd) { CWnd::OnSetFocus(pOldWnd); }
