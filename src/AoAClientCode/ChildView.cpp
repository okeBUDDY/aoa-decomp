// The wizard's view window (0x40B100-0x40B119); the file name is the wizard's
// too.

// the headers below need these first
#include "StdAfx.h"

#include "ChildView.h"

CChildView::CChildView() {}

CChildView::~CChildView() {}

BEGIN_MESSAGE_MAP(CChildView, CWnd)
ON_WM_PAINT()
END_MESSAGE_MAP()

// Nothing makes the view and the linker dropped this from 2.8.0 on; build 2.7.1
// has it at 0x41DFE0.
BOOL CChildView::PreCreateWindow(CREATESTRUCT& cs) {
  if (!CWnd::PreCreateWindow(cs)) return FALSE;
  cs.dwExStyle |= WS_EX_CLIENTEDGE;
  cs.style &= ~WS_BORDER;
  cs.lpszClass = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
                                     ::LoadCursor(NULL, IDC_ARROW),
                                     (HBRUSH)(COLOR_WINDOW + 1), NULL);
  return TRUE;
}

// FUNCTION: AOA_2_8_0 0x40B100
void CChildView::OnPaint() { CPaintDC dc(this); }
