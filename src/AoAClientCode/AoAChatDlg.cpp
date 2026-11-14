// The NOGFX_DIALOG chat window's obj (log strings "CAOAChatDlg::"). The file
// name is a guess. Only the global and the small members are written so far.
#include "StdAfx.h"
#include "AOAStationDlg.h"

// FUNCTION: 0x461640
void CAOAChatDlg::Close()
{
    if (m_hWnd)
        ::DestroyWindow(m_hWnd);
    m_hWnd = NULL;
}

CAOAChatDlg::~CAOAChatDlg()
{
    Close();
}

// Its static init (inlined ctor + atexit) and the atexit thunk with the dtor inlined.
// FUNCTION: 0x4615e0
// FUNCTION: 0x461610
CAOAChatDlg g_cAOAChatDlg;      // 0x5e3808
