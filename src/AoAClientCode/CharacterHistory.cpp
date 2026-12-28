// The history page of 2.9.2's character window (IDD 0xC8). The original file
// name is unknown.
#include "StdAfx.h"

#include "CharacterPages.h"

#define IDC_BIRTH_REGION 0x577
#define IDC_POLITICAL_VIEW 0x497
#define IDC_POLITICAL_PARTY 0x495

// FUNCTION: AOA_2_9_2 0x40B690
// ??0CCharacterHistory@@QAE@PAVCWnd@@@Z
CCharacterHistory::CCharacterHistory(CWnd* pcParent)
    : CDialog(IDD_CHARACTER_HISTORY, pcParent) {}

// (folded with the one of CSquadTreatyDlg)
void CCharacterHistory::DoDataExchange(CDataExchange* pDX) {
  CDialog::DoDataExchange(pDX);
}

// FUNCTION: AOA_2_9_2 0x40B6B0
// ?GetMessageMap@CCharacterHistory@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CCharacterHistory, CDialog)
ON_WM_CLOSE()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_9_2 0x40B6C0
// ?GetEventSinkMap@CCharacterHistory@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CCharacterHistory, CDialog)
END_EVENTSINK_MAP()

// The original fills the lists with stand-ins.
// FUNCTION: AOA_2_9_2 0x40B6D0
// ?OnInitDialog@CCharacterHistory@@UAEHXZ
BOOL CCharacterHistory::OnInitDialog() {
  CDialog::OnInitDialog();
  CComboBox* pcCombo = (CComboBox*)GetDlgItem(IDC_BIRTH_REGION);
  pcCombo->ResetContent();
  pcCombo->AddString("Planet Foo");
  pcCombo->AddString("Planet Woo");
  pcCombo->AddString("Colony Boo");
  pcCombo->SetCurSel(0);
  pcCombo = (CComboBox*)GetDlgItem(IDC_POLITICAL_VIEW);
  pcCombo->ResetContent();
  pcCombo->AddString("Neutral");
  pcCombo->AddString("Conservative");
  pcCombo->AddString("Liberal");
  pcCombo->SetCurSel(0);
  pcCombo = (CComboBox*)GetDlgItem(IDC_POLITICAL_PARTY);
  pcCombo->ResetContent();
  pcCombo->AddString("Democrat");
  pcCombo->AddString("Republican");
  pcCombo->AddString("Whig");
  pcCombo->SetCurSel(0);
  return TRUE;
}

void CCharacterHistory::OnClose() { CDialog::OnClose(); }
