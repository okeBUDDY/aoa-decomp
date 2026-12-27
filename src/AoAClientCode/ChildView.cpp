// The wizard's view window (0x40b100-0x40b119); the file name is the wizard's too.
#include "StdAfx.h"
#include "ChildView.h"

CChildView::CChildView()
{
}

CChildView::~CChildView()
{
}

BEGIN_MESSAGE_MAP(CChildView, CWnd)
    ON_WM_PAINT()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x40b100
void CChildView::OnPaint()
{
    CPaintDC dc(this);
}
