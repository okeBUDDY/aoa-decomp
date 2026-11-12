// Station (lobby) dialog. The original file name is unknown.
#include "StdAfx.h"
#include "StationDlg.h"
#include "ClientComm.h"
#include "AoAClient.h"

// FUNCTION: 0x408780
CStationDlg::CStationDlg()
    : CMyDialog(0),
      m_pcChildA(new CStationChildA(NULL)),
      m_pcChildB(new CStationChildB(NULL))
{
}

// FUNCTION: 0x408850 ??_GCStationDlg@@UAEPAXI@Z

// FUNCTION: 0x408870 ??1CStationDlg@@UAE@XZ
// Compiler-generated: an implicit destructor has no vtable store at its start.

// FUNCTION: 0x408910 ?GetMessageMap@CStationDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CStationDlg, CMyDialog)
    ON_WM_CTLCOLOR()
    ON_WM_CLOSE()
    ON_WM_TIMER()
END_MESSAGE_MAP()

// FUNCTION: 0x408920
LRESULT CStationDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = StationDlgProc(m_hWnd, message, wParam, lParam);
    if (lResult == -1)
        lResult = CMyDialog::WindowProc(message, wParam, lParam);
    return lResult;
}

// FUNCTION: 0x40a840
HBRUSH CStationDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

// FUNCTION: 0x40af90
void CStationDlg::OnClose()
{
    g_pClientComm->m_bUnk11f9 = false;
    g_pAOAStationDlg->Close();
    EndDialog(IDOK);
    g_bQuit = true;
    DeleteObject(m_hBackground);
    m_pcChildA->ShowWindow(SW_HIDE);
    CMyDialog::OnClose();
}

// FUNCTION: 0x40afe0
void CStationDlg::OnSetFont(CFont* pFont)
{
    LOGFONT lf;
    pFont->GetLogFont(&lf);
}

// FUNCTION: 0x40b000
void CStationDlg::OnTimer(UINT nIDEvent)
{
    CRect rc;
    GetWindowRect(&rc);
    SetWindowPos(NULL, 0, 0, rc.Width(), rc.Height() + 1, SWP_NOMOVE | SWP_NOZORDER);
    KillTimer(nIDEvent);
}
