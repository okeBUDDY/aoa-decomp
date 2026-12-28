// The dialog that makes the player's character in 2.9.2, "Create New Character"
// (IDD 0xC5). The original file name is unknown.
#include "StdAfx.h"

#include "CharacterPages.h"
#include "ClientComm.h"
#include "PlayerLoginInfo.hpp"

#define IDC_NATIONS_LIST 0x567
#define IDC_NATION_TEXT 0x566
#define IDC_RACES_LIST 0x568
#define IDC_RACE_TEXT 0x569
#define IDC_CREATE_CHARACTER 0x56E
#define IDC_CANCEL_CHARACTER 0x443
#define IDC_SHOW_ALL_RACES 0x56F
#define IDC_SHOW_ALL_NATIONS 0x570
#define ATTRIBUTE_START 10.0f
#define ATTRIBUTE_NAME_LEN 0x100

// An attribute that every character has.
struct SAttributeKind  // 0x108 bytes
{
  char m_acName[ATTRIBUTE_NAME_LEN];  // +0x000
  DWORD m_dwId;                       // +0x100
  unsigned int m_uCost;               // +0x104
};
struct SAttributeKinds {
  int m_iCount;               // +0x00
  SAttributeKind* m_psKinds;  // +0x04
};
// GLOBAL: AOA_2_9_2 0x5E39E8
static SAttributeKinds s_sKinds;

// FUNCTION: AOA_2_9_2 0x40D530
// ??0CNewCharacterDlg@@QAE@PAVCWnd@@@Z
CNewCharacterDlg::CNewCharacterDlg(CWnd* pcParent)
    : CDialog(IDD_NEW_CHARACTER, pcParent) {}

// SYNTHETIC: AOA_2_9_2 0x40D560
// ??_GCNewCharacterDlg@@UAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x40D580
// ??1CNewCharacterDlg@@UAE@XZ
CNewCharacterDlg::~CNewCharacterDlg() {
  g_pcComm->RemoveChatListener(this);
  if (s_sKinds.m_psKinds) {
    delete[] s_sKinds.m_psKinds;
    s_sKinds.m_psKinds = NULL;
  }
}

// FUNCTION: AOA_2_9_2 0x40D610
// ?GetMessageMap@CNewCharacterDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CNewCharacterDlg, CDialog)
ON_WM_CLOSE()
ON_LBN_SELCHANGE(IDC_RACES_LIST, OnSelectRace)
ON_LBN_SELCHANGE(IDC_NATIONS_LIST, OnSelectNation)
ON_BN_CLICKED(IDC_CREATE_CHARACTER, OnCreate)
ON_BN_CLICKED(IDC_CANCEL_CHARACTER, OnCancelCharacter)
ON_BN_CLICKED(IDC_SHOW_ALL_RACES, OnShowAllRaces)
ON_BN_CLICKED(IDC_SHOW_ALL_NATIONS, OnShowAllNations)
END_MESSAGE_MAP()

// FUNCTION: AOA_2_9_2 0x40D620
// ?GetEventSinkMap@CNewCharacterDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CNewCharacterDlg, CDialog)
END_EVENTSINK_MAP()

void CNewCharacterDlg::OnClose() { CDialog::OnClose(); }

// FUNCTION: AOA_2_9_2 0x40D630
// ?OnInitDialog@CNewCharacterDlg@@UAEHXZ
BOOL CNewCharacterDlg::OnInitDialog() {
  g_pcComm->AddChatListener(this);
  CComboBox* pcGender = (CComboBox*)GetDlgItem(IDC_CHARACTER_GENDER);
  pcGender->ResetContent();
  pcGender->AddString("Male");
  pcGender->AddString("Female");
  pcGender->SetCurSel(0);
  CDialog::OnInitDialog();
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_NATIONS, NULL);
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_RACES, NULL);
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_ATTRIBUTES, NULL);
  m_bFirstNations = true;
  m_bFirstRaces = true;
  return TRUE;
}

// FUNCTION: AOA_2_9_2 0x40D700
// ?OnNations@CNewCharacterDlg@@UAEXPAUSTraitEntry@@H@Z
void CNewCharacterDlg::OnNations(STraitEntry* psNations, int iCount) {
  if (psNations && iCount) {
    CListBox* pcList = (CListBox*)GetDlgItem(IDC_NATIONS_LIST);
    pcList->ResetContent();
    for (int i = 0; i < iCount; i++)
      pcList->SetItemData(pcList->AddString(psNations[i].m_acName),
                          psNations[i].m_dwId);
    if (m_bFirstNations) {
      m_bFirstNations = false;
      return;
    }
    pcList->SetCurSel(0);
    SetDlgItemText(IDC_NATION_TEXT, "");
    char acName[OBJECT_NAME_LEN];
    pcList->GetText(0, acName);
    g_pcComm->SendRequestTCPData(acName, NULL, JOB_NATION_TEXT, NULL);
  }
}

// FUNCTION: AOA_2_9_2 0x40D7F0
// ?OnRaces@CNewCharacterDlg@@UAEXPAUSTraitEntry@@H@Z
void CNewCharacterDlg::OnRaces(STraitEntry* psRaces, int iCount) {
  if (psRaces && iCount) {
    CListBox* pcList = (CListBox*)GetDlgItem(IDC_RACES_LIST);
    pcList->ResetContent();
    for (int i = 0; i < iCount; i++)
      pcList->SetItemData(pcList->AddString(psRaces[i].m_acName),
                          psRaces[i].m_dwId);
    if (m_bFirstRaces) {
      m_bFirstRaces = false;
      return;
    }
    pcList->SetCurSel(0);
    SetDlgItemText(IDC_RACE_TEXT, "");
    char acName[OBJECT_NAME_LEN];
    pcList->GetText(0, acName);
    g_pcComm->SendRequestTCPData(acName, NULL, JOB_RACE_TEXT, NULL);
  }
}

// FUNCTION: AOA_2_9_2 0x40D8E0
// ?OnSelectNation@CNewCharacterDlg@@QAEXXZ
void CNewCharacterDlg::OnSelectNation() {
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_NATIONS_LIST);
  int iItem = pcList->GetCurSel();
  SetDlgItemText(IDC_NATION_TEXT, "");
  if (iItem != LB_ERR) {
    char acText[OBJECT_NAME_LEN];
    pcList->GetText(iItem, acText);
    g_pcComm->SendRequestTCPData(acText, NULL, JOB_NATION_TEXT, NULL);
    sprintf(acText, "%d", pcList->GetItemData(iItem));
    SetDlgItemText(IDC_RACE_TEXT, "");
    ((CListBox*)GetDlgItem(IDC_RACES_LIST))->ResetContent();
    g_pcComm->SendRequestTCPData(acText, NULL, JOB_RACES, NULL);
  }
}

// FUNCTION: AOA_2_9_2 0x40D9D0
// ?OnSelectRace@CNewCharacterDlg@@QAEXXZ
void CNewCharacterDlg::OnSelectRace() {
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_RACES_LIST);
  int iItem = pcList->GetCurSel();
  SetDlgItemText(IDC_RACE_TEXT, "");
  if (iItem != LB_ERR) {
    char acText[OBJECT_NAME_LEN];
    pcList->GetText(iItem, acText);
    g_pcComm->SendRequestTCPData(acText, NULL, JOB_RACE_TEXT, NULL);
    g_pcComm->SendRequestTCPData(acText, NULL, JOB_TRAITS_UNUSED_B, NULL);
    sprintf(acText, "%d", pcList->GetItemData(iItem));
    SetDlgItemText(IDC_NATION_TEXT, "");
    ((CListBox*)GetDlgItem(IDC_NATIONS_LIST))->ResetContent();
    g_pcComm->SendRequestTCPData(acText, NULL, JOB_NATIONS, NULL);
  }
}

// FUNCTION: AOA_2_9_2 0x40DAD0
// ?OnNationText@CNewCharacterDlg@@UAEXPBD@Z
void CNewCharacterDlg::OnNationText(const char* pcText) {
  if (pcText) SetDlgItemText(IDC_NATION_TEXT, pcText);
}

// FUNCTION: AOA_2_9_2 0x40DAF0
// ?OnRaceText@CNewCharacterDlg@@UAEXPBD@Z
void CNewCharacterDlg::OnRaceText(const char* pcText) {
  if (pcText) SetDlgItemText(IDC_RACE_TEXT, pcText);
}

// FUNCTION: AOA_2_9_2 0x40DB10
// ?OnCreate@CNewCharacterDlg@@QAEXXZ
void CNewCharacterDlg::OnCreate() {
  CListBox* pcRaces = (CListBox*)GetDlgItem(IDC_RACES_LIST);
  CListBox* pcNations = (CListBox*)GetDlgItem(IDC_NATIONS_LIST);
  char acRace[OBJECT_NAME_LEN];
  char acNation[OBJECT_NAME_LEN];
  int iItem = pcRaces->GetCurSel();
  if (iItem == LB_ERR) {
    MessageBox("Please select a Race");
    return;
  }
  pcRaces->GetText(iItem, acRace);
  iItem = pcNations->GetCurSel();
  if (iItem == LB_ERR) {
    MessageBox("Please select a Nation");
    return;
  }
  pcNations->GetText(iItem, acNation);
  CWarningDlg cDlg("Create character?", NULL);
  if (cDlg.DoModal()) {
    SCharacter* psCharacter = new SCharacter;
    memset(psCharacter, 0, sizeof(SCharacter));
    strcpy(psCharacter->m_acName, g_cLoginInfo.GetName());
    strcpy(psCharacter->m_acRace, acRace);
    strcpy(psCharacter->m_acNation, acNation);
    strcpy(psCharacter->m_acOrganization, "");
    GetDlgItemText(IDC_CHARACTER_GENDER, psCharacter->m_acGender,
                   GENDER_LEN - 1);
    psCharacter->m_fPoints = CHARACTER_POINTS;
    if (s_sKinds.m_psKinds) {
      for (int i = 0; i < s_sKinds.m_iCount; i++) {
        strcpy(psCharacter->m_sAttributes.m_asTraits[i].m_acName,
               s_sKinds.m_psKinds[i].m_acName);
        psCharacter->m_sAttributes.m_asTraits[i].m_dwId =
            s_sKinds.m_psKinds[i].m_dwId;
        psCharacter->m_sAttributes.m_asTraits[i].m_uCost =
            s_sKinds.m_psKinds[i].m_uCost;
        psCharacter->m_sAttributes.m_afValues[i] = ATTRIBUTE_START;
      }
    }
    g_pcComm->SendRequestTCPData(NULL, NULL, JOB_NEW_CHARACTER, NULL,
                                 psCharacter, sizeof(SCharacter));
    g_pcComm->SetCharacter(psCharacter);
    delete psCharacter;
    g_pcComm->RemoveChatListener(this);
    EndDialog(0);
  }
}

// FUNCTION: AOA_2_9_2 0x40DE00
// ?OnCancelCharacter@CNewCharacterDlg@@QAEXXZ
void CNewCharacterDlg::OnCancelCharacter() {
  CWarningDlg cDlg("Cancel this character?", NULL);
  if (cDlg.DoModal()) {
    g_pcComm->RemoveChatListener(this);
    EndDialog(0);
  }
}

// FUNCTION: AOA_2_9_2 0x40DE90
// ?OnShowAllRaces@CNewCharacterDlg@@QAEXXZ
void CNewCharacterDlg::OnShowAllRaces() {
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_RACES, NULL);
  ((CListBox*)GetDlgItem(IDC_NATIONS_LIST))->ResetContent();
  SetDlgItemText(IDC_NATION_TEXT, "");
}

// FUNCTION: AOA_2_9_2 0x40DEE0
// ?OnShowAllNations@CNewCharacterDlg@@QAEXXZ
void CNewCharacterDlg::OnShowAllNations() {
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_NATIONS, NULL);
  ((CListBox*)GetDlgItem(IDC_RACES_LIST))->ResetContent();
  SetDlgItemText(IDC_RACE_TEXT, "");
}

// FUNCTION: AOA_2_9_2 0x40DF30
// ?OnAttributes@CNewCharacterDlg@@UAEXPAUSTraitEntry@@H@Z
void CNewCharacterDlg::OnAttributes(STraitEntry* psAttributes, int iCount) {
  if (psAttributes && iCount) {
    s_sKinds.m_psKinds = new SAttributeKind[iCount];
    s_sKinds.m_iCount = iCount;
    for (int i = 0; i < iCount; i++) {
      strcpy(s_sKinds.m_psKinds[i].m_acName, psAttributes[i].m_acName);
      s_sKinds.m_psKinds[i].m_dwId = psAttributes[i].m_dwId;
      s_sKinds.m_psKinds[i].m_uCost = psAttributes[i].m_uCost;
    }
  }
}
