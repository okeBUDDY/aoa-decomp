// The wizard's view window (0x40B100-0x40B119); the file name is the wizard's
// too.
// clang-format off: the headers below need these first
#include "StdAfx.h"
// clang-format on
#include "ChildView.h"

CChildView::CChildView() {}

CChildView::~CChildView() {}

BEGIN_MESSAGE_MAP(CChildView, CWnd)
ON_WM_PAINT()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x40B100
void CChildView::OnPaint() { CPaintDC dc(this); }
