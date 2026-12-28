// The empty page of 2.9.2's character window (IDD 0xC9). The original file name
// is unknown.
#include "StdAfx.h"

#include "CharacterPages.h"
#include "Resource.h"

// FUNCTION: AOA_2_9_2 0x40D4C0
// ??0CCharacterStartPage@@QAE@PAVCWnd@@@Z
CCharacterStartPage::CCharacterStartPage(CWnd* pcParent)
    : CDialog(IDD_CHARACTER_START, pcParent) {}

// SYNTHETIC: AOA_2_9_2 0x40D4E0
// ??_GCCharacterStartPage@@UAEPAXI@Z

// (folded with the one of CSquadTreatyDlg)
void CCharacterStartPage::DoDataExchange(CDataExchange* pDX) {
  CDialog::DoDataExchange(pDX);
}

// FUNCTION: AOA_2_9_2 0x40D500
// ?GetMessageMap@CCharacterStartPage@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CCharacterStartPage, CDialog)
ON_WM_CLOSE()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_9_2 0x40D510
// ?GetEventSinkMap@CCharacterStartPage@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CCharacterStartPage, CDialog)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_9_2 0x40D520
// ?OnInitDialog@CCharacterStartPage@@UAEHXZ
BOOL CCharacterStartPage::OnInitDialog() {
  CDialog::OnInitDialog();
  return TRUE;
}

void CCharacterStartPage::OnClose() { CDialog::OnClose(); }

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x401950
// ??1CCharacterStartPage@@UAE@XZ
