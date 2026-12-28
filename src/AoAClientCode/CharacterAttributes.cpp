// The attributes page of 2.9.2's character window (IDD 0xC6). The original file
// name is unknown.
#include "StdAfx.h"

#include "CharacterPages.h"
#include "ClientComm.h"

#define IDC_ATTRIBUTES_LIST 0x574
#define IDC_ATTRIBUTE_TEXT 0x56F
#define IDC_ATTRIBUTES_ORGANIZATION 0x56D
#define IDC_ATTRIBUTES_NATION 0x582
#define IDC_ATTRIBUTES_RACE 0x583
#define IDC_ATTRIBUTE_INCREASE 0x580
#define IDC_ATTRIBUTE_DECREASE 0x443
#define ATTRIBUTE_MIN 10.0f
#define ATTRIBUTE_ROW_LEN 128

// FUNCTION: AOA_2_9_2 0x40B810
// ??0CCharacterAttributes@@QAE@PAVCWnd@@@Z
CCharacterAttributes::CCharacterAttributes(CWnd* pcParent)
    : CDialog(IDD_CHARACTER_ATTRIBUTES, pcParent) {}

// SYNTHETIC: AOA_2_9_2 0x40B840
// ??_GCCharacterAttributes@@UAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x40B860
// ??1CCharacterAttributes@@UAE@XZ
CCharacterAttributes::~CCharacterAttributes() {
  g_pcComm->RemoveChatListener(this);
}

// (folded with the one of CSquadTreatyDlg)
void CCharacterAttributes::DoDataExchange(CDataExchange* pDX) {
  CDialog::DoDataExchange(pDX);
}

// FUNCTION: AOA_2_9_2 0x40B8D0
// ?GetMessageMap@CCharacterAttributes@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CCharacterAttributes, CDialog)
ON_WM_CLOSE()
ON_LBN_SELCHANGE(IDC_ATTRIBUTES_LIST, OnSelectAttribute)
ON_BN_CLICKED(IDC_ATTRIBUTE_DECREASE, OnDecrease)
ON_BN_CLICKED(IDC_ATTRIBUTE_INCREASE, OnIncrease)
END_MESSAGE_MAP()

// FUNCTION: AOA_2_9_2 0x40B8E0
// ?GetEventSinkMap@CCharacterAttributes@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CCharacterAttributes, CDialog)
END_EVENTSINK_MAP()

void CCharacterAttributes::OnClose() { CDialog::OnClose(); }

// FUNCTION: AOA_2_9_2 0x40B8F0
// ?OnInitDialog@CCharacterAttributes@@UAEHXZ
BOOL CCharacterAttributes::OnInitDialog() {
  CDialog::OnInitDialog();
  g_pcComm->AddChatListener(this);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return TRUE;
  }
  SetDlgItemText(IDC_ATTRIBUTES_NATION, psCharacter->m_acNation);
  SetDlgItemText(IDC_ATTRIBUTES_RACE, psCharacter->m_acRace);
  SetDlgItemText(IDC_CHARACTER_GENDER, psCharacter->m_acGender);
  SetDlgItemText(IDC_ATTRIBUTES_ORGANIZATION, psCharacter->m_acOrganization);
  ShowAttributes();
  return TRUE;
}

// FUNCTION: AOA_2_9_2 0x40B990
// ?ShowPoints@CCharacterAttributes@@QAEXXZ
void CCharacterAttributes::ShowPoints() {
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  char acText[POINTS_TEXT_LEN];
  sprintf(acText, "%.0f", psCharacter->m_fPoints);
  SetDlgItemText(IDC_CHARACTER_POINTS, acText);
}

// FUNCTION: AOA_2_9_2 0x40BA00
// ?OnIncrease@CCharacterAttributes@@QAEXXZ
void CCharacterAttributes::OnIncrease() {
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_ATTRIBUTES_LIST);
  int iItem = pcList->GetCurSel();
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  if (psCharacter->m_fPoints <= 0.0f) {
    MessageBox("You have no more points left to spend");
    return;
  }
  if (iItem == LB_ERR) {
    MessageBox("Please select an Attribute to Increase");
    return;
  }
  int iIndex = pcList->GetItemData(iItem);
  float fCost = psCharacter->m_sAttributes.m_asTraits[iIndex].m_uCost;
  if (fCost > psCharacter->m_fPoints) {
    MessageBox("You do not have enough points to buy a level in that");
    return;
  }
  psCharacter->m_fPoints -= fCost;
  psCharacter->m_sAttributes.m_afValues[iIndex] += 1.0f;
  ShowAttributes();
}

// FUNCTION: AOA_2_9_2 0x40BB30
// ?OnDecrease@CCharacterAttributes@@QAEXXZ
void CCharacterAttributes::OnDecrease() {
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_ATTRIBUTES_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem == LB_ERR) {
    MessageBox("Please select an Attribute to Decrease");
    return;
  }
  int iIndex = pcList->GetItemData(iItem);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  float fCost = psCharacter->m_sAttributes.m_asTraits[iIndex].m_uCost;
  if (psCharacter->m_sAttributes.m_afValues[iIndex] <= ATTRIBUTE_MIN) {
    MessageBox("You cannot lower a skill below 10");
    return;
  }
  psCharacter->m_fPoints += fCost;
  psCharacter->m_sAttributes.m_afValues[iIndex] -= 1.0f;
  ShowAttributes();
}

// FUNCTION: AOA_2_9_2 0x40BC30
// ?ShowAttributes@CCharacterAttributes@@QAEXXZ
void CCharacterAttributes::ShowAttributes() {
  char acText[ATTRIBUTE_ROW_LEN];
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_ATTRIBUTES_LIST);
  int iSelected = pcList->GetCurSel();
  pcList->ResetContent();
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  for (int i = 0; i < TRAIT_MAX; i++) {
    if (psCharacter->m_sAttributes.m_asTraits[i].m_dwId > 0u) {
      sprintf(acText, "%.0f %s (%d)", psCharacter->m_sAttributes.m_afValues[i],
              psCharacter->m_sAttributes.m_asTraits[i].m_acName,
              psCharacter->m_sAttributes.m_asTraits[i].m_uCost);
      pcList->SetItemData(pcList->AddString(acText), i);
    }
  }
  if (iSelected != LB_ERR) pcList->SetCurSel(iSelected);
  sprintf(acText, "%.0f", psCharacter->m_fPoints);
  SetDlgItemText(IDC_CHARACTER_POINTS, acText);
}

// FUNCTION: AOA_2_9_2 0x40BD70
// ?OnAttributeText@CCharacterAttributes@@UAEXPBD@Z
void CCharacterAttributes::OnAttributeText(const char* pcText) {
  SetDlgItemText(IDC_ATTRIBUTE_TEXT, pcText);
}

// FUNCTION: AOA_2_9_2 0x40BD90
// ?OnSelectAttribute@CCharacterAttributes@@QAEXXZ
void CCharacterAttributes::OnSelectAttribute() {
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_ATTRIBUTES_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem != LB_ERR)
    g_pcComm->SendRequestTCPData(
        psCharacter->m_sAttributes.m_asTraits[pcList->GetItemData(iItem)]
            .m_acName,
        NULL, JOB_ATTRIBUTE_TEXT, NULL);
}
