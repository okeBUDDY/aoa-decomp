// Login dialog. The original file name is unknown.
#include "StdAfx.h"
#include "LoginDlg.h"

// FUNCTION: 0x403900
CLoginDlg::CLoginDlg(UINT nIDTemplate, CWnd* pParentWnd)
    : CMyDialog(nIDTemplate, pParentWnd)
{
}

// FUNCTION: 0x403960 ??_GCLoginDlg@@UAEPAXI@Z

// FUNCTION: 0x403980
// Near-miss: the original null-checks the address of m_cUI before destroying
// it (this ? this+0xd4 : 0), which a plain member does not produce.
CLoginDlg::~CLoginDlg()
{
}

// FUNCTION: 0x4039f0 ?GetMessageMap@CLoginDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CLoginDlg, CMyDialog)
    ON_WM_CLOSE()
END_MESSAGE_MAP()

// FUNCTION: 0x403a00
LRESULT CLoginDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = LoginDlgProc(m_hWnd, message, wParam, lParam);
    if (lResult == -1)
        lResult = CMyDialog::WindowProc(message, wParam, lParam);
    if (lResult == 2)
        EndDialog(1);
    return lResult;
}

// FUNCTION: 0x403a50
BOOL CLoginDlg::OnInitDialog()
{
    CMyDialog::OnInitDialog();
    SetWindowPos(NULL, 0, 0, 290, 260, SWP_NOMOVE | SWP_NOZORDER);
    m_cUI.Create(290, this);
    return TRUE;
}
