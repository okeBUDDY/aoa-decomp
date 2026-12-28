// The yes/no question of 2.9.2's character window (IDD 0xC4). The original file
// name is unknown.
#include "StdAfx.h"

#include "ActiveSkin.h"
#include "CharacterPages.h"

#define IDC_WARNING_TEXT 0x565
// ActiveSkin buttons (SkinButton controls)
#define IDC_WARNING_YES 0x564
#define IDC_WARNING_NO 0x563

// FUNCTION: AOA_2_9_2 0x40B420
// ??0CWarningDlg@@QAE@PBDPAVCWnd@@@Z
CWarningDlg::CWarningDlg(const char* pcText, CWnd* pcParent)
    : CDialog(IDD_WARNING, pcParent) {
  if (pcText)
    strcpy(m_acText, pcText);
  else
    m_acText[0] = 0;
}

// (folded with the one of CSquadTreatyDlg)
void CWarningDlg::DoDataExchange(CDataExchange* pDX) {
  CDialog::DoDataExchange(pDX);
}

// FUNCTION: AOA_2_9_2 0x40B480
// ?GetMessageMap@CWarningDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CWarningDlg, CDialog)
ON_WM_CLOSE()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_9_2 0x40B490
// ?GetEventSinkMap@CWarningDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CWarningDlg, CDialog)
ON_EVENT(CWarningDlg, IDC_WARNING_YES, DISPID_BUTTON_CLICK, OnYes, VTS_NONE)
ON_EVENT(CWarningDlg, IDC_WARNING_NO, DISPID_BUTTON_CLICK, OnNo, VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_9_2 0x40B4A0
// ?OnInitDialog@CWarningDlg@@UAEHXZ
BOOL CWarningDlg::OnInitDialog() {
  CDialog::OnInitDialog();
  ISkinFormPtr pForm = GetDlgItem(IDC_CHARACTER_SKIN)->GetControlUnknown();
  ISkinButtonPtr pYes = GetDlgItem(IDC_WARNING_YES)->GetControlUnknown();
  pYes->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pNo = GetDlgItem(IDC_WARNING_NO)->GetControlUnknown();
  pNo->raw_ApplySkin(pForm, NULL);
  SetDlgItemText(IDC_WARNING_TEXT, m_acText);
  return TRUE;
}

// FUNCTION: AOA_2_9_2 0x40B660
// ?OnYes@CWarningDlg@@QAEXXZ
void CWarningDlg::OnYes() { EndDialog(TRUE); }

// FUNCTION: AOA_2_9_2 0x40B670
// ?OnNo@CWarningDlg@@QAEXXZ
void CWarningDlg::OnNo() { EndDialog(FALSE); }

// FUNCTION: AOA_2_9_2 0x40B680
// ?OnClose@CWarningDlg@@QAEXXZ
void CWarningDlg::OnClose() { CDialog::OnClose(); }
