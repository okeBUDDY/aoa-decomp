// The skills page of 2.9.2's character window (IDD 0xC7), also with perks and
// backgrounds, whose controls are hidden in the template. The original file
// name is unknown.
#include "StdAfx.h"

#include "CharacterPages.h"
#include "ClientComm.h"

#define IDC_SKILLS_LIST 0x57A
#define IDC_PERKS_LIST 0x49C
#define IDC_BACKGROUNDS_LIST 0x49D
#define IDC_SKILL_TEXT 0x582
#define IDC_PERK_TEXT 0x583
#define IDC_BACKGROUND_TEXT 0x475
#define IDC_SKILL_INCREASE 0x584
#define IDC_SKILL_DECREASE 0x585
#define SKILL_ROW_LEN 128

// FUNCTION: AOA_2_9_2 0x40BE20
// ??0CCharacterSkills@@QAE@PAVCWnd@@@Z
CCharacterSkills::CCharacterSkills(CWnd* pcParent)
    : CDialog(IDD_CHARACTER_SKILLS, pcParent) {
  m_psSkills = NULL;
  m_iSkills = 0;
  m_psPerks = NULL;
  m_iPerks = 0;
  m_psBackgrounds = NULL;
  m_iBackgrounds = 0;
}

// SYNTHETIC: AOA_2_9_2 0x40BE60
// ??_GCCharacterSkills@@UAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x40BE80
// ??1CCharacterSkills@@UAE@XZ
CCharacterSkills::~CCharacterSkills() {
  g_pcComm->RemoveChatListener(this);
  if (m_psSkills) {
    delete[] m_psSkills;
    m_psSkills = NULL;
  }
  m_iSkills = 0;
  if (m_psPerks) {
    delete[] m_psPerks;
    m_psPerks = NULL;
  }
  m_iPerks = 0;
  if (m_psBackgrounds) {
    delete[] m_psBackgrounds;
    m_psBackgrounds = NULL;
  }
  m_iBackgrounds = 0;
}

// The buttons of perks and backgrounds have the wrong numbers here, so only
// those of the skills work.
// FUNCTION: AOA_2_9_2 0x40BF30
// ?GetMessageMap@CCharacterSkills@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CCharacterSkills, CDialog)
ON_WM_CLOSE()
ON_LBN_SELCHANGE(IDC_SKILLS_LIST, OnSelectSkill)
ON_LBN_SELCHANGE(IDC_PERKS_LIST, OnSelectPerk)
ON_LBN_SELCHANGE(IDC_BACKGROUNDS_LIST, OnSelectBackground)
ON_BN_CLICKED(IDC_SKILL_INCREASE, OnIncreaseSkill)
ON_BN_CLICKED(IDC_SKILL_DECREASE, OnDecreaseSkill)
ON_BN_CLICKED(IDC_SKILL_INCREASE, OnIncreasePerk)
ON_BN_CLICKED(IDC_SKILL_DECREASE, OnDecreasePerk)
ON_BN_CLICKED(IDC_SKILL_INCREASE, OnIncreaseBackground)
ON_BN_CLICKED(IDC_SKILL_DECREASE, OnDecreaseBackground)
END_MESSAGE_MAP()

// FUNCTION: AOA_2_9_2 0x40BF40
// ?GetEventSinkMap@CCharacterSkills@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CCharacterSkills, CDialog)
END_EVENTSINK_MAP()

void CCharacterSkills::OnClose() { CDialog::OnClose(); }

// Asks the station what the character's race and nation can learn.
// FUNCTION: AOA_2_9_2 0x40BF50
// ?OnInitDialog@CCharacterSkills@@UAEHXZ
BOOL CCharacterSkills::OnInitDialog() {
  CDialog::OnInitDialog();
  g_pcComm->AddChatListener(this);
  char acRace[NAME_LEN] = "";
  char acNation[NAME_LEN] = "";
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (psCharacter) {
    strcpy(acRace, psCharacter->m_acRace);
    strcpy(acNation, psCharacter->m_acNation);
  }
  g_pcComm->SendRequestTCPData(acRace, acNation, JOB_SKILLS, NULL);
  g_pcComm->SendRequestTCPData(acRace, acNation, JOB_PERKS, NULL);
  g_pcComm->SendRequestTCPData(acRace, acNation, JOB_BACKGROUNDS, NULL);
  return TRUE;
}

void CCharacterSkills::ShowPoints()  // folded into 0x40B990
{
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  char acText[POINTS_TEXT_LEN];
  sprintf(acText, "%.0f", psCharacter->m_fPoints);
  SetDlgItemText(IDC_CHARACTER_POINTS, acText);
}

// FUNCTION: AOA_2_9_2 0x40C060
// ?OnSkills@CCharacterSkills@@UAEXPAUSTraitEntry@@H@Z
void CCharacterSkills::OnSkills(STraitEntry* psSkills, int iCount) {
  if (psSkills && iCount) {
    if (m_psSkills) {
      delete[] m_psSkills;
      m_psSkills = NULL;
    }
    m_psSkills = new STraitEntry[iCount];
    m_iSkills = iCount;
    memcpy(m_psSkills, psSkills, iCount * sizeof(STraitEntry));
    ShowSkills();
  }
}

// FUNCTION: AOA_2_9_2 0x40C0D0
// ?OnPerks@CCharacterSkills@@UAEXPAUSTraitEntry@@H@Z
void CCharacterSkills::OnPerks(STraitEntry* psPerks, int iCount) {
  if (psPerks && iCount) {
    if (m_psPerks) {
      delete[] m_psPerks;
      m_psPerks = NULL;
    }
    m_psPerks = new STraitEntry[iCount];
    m_iPerks = iCount;
    memcpy(m_psPerks, psPerks, iCount * sizeof(STraitEntry));
    ShowPerks();
  }
}

// FUNCTION: AOA_2_9_2 0x40C140
// ?OnBackgrounds@CCharacterSkills@@UAEXPAUSTraitEntry@@H@Z
void CCharacterSkills::OnBackgrounds(STraitEntry* psBackgrounds, int iCount) {
  if (psBackgrounds && iCount) {
    if (m_psBackgrounds) {
      delete[] m_psBackgrounds;
      m_psBackgrounds = NULL;
    }
    m_psBackgrounds = new STraitEntry[iCount];
    m_iBackgrounds = iCount;
    memcpy(m_psBackgrounds, psBackgrounds, iCount * sizeof(STraitEntry));
    ShowBackgrounds();
  }
}

// FUNCTION: AOA_2_9_2 0x40C1B0
// ?OnSelectSkill@CCharacterSkills@@QAEXXZ
void CCharacterSkills::OnSelectSkill() {
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_SKILLS_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem != LB_ERR && m_psSkills) {
    // the number of the row is taken, which is the same in these lists
    pcList->GetItemData(iItem);
    g_pcComm->SendRequestTCPData(m_psSkills[iItem].m_acName, NULL,
                                 JOB_SKILL_TEXT, NULL);
  }
}

// FUNCTION: AOA_2_9_2 0x40C220
// ?OnSelectPerk@CCharacterSkills@@QAEXXZ
void CCharacterSkills::OnSelectPerk() {
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_PERKS_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem != LB_ERR && m_psPerks) {
    // the number of the row is taken, which is the same in these lists
    pcList->GetItemData(iItem);
    g_pcComm->SendRequestTCPData(m_psPerks[iItem].m_acName, NULL, JOB_PERK_TEXT,
                                 NULL);
  }
}

// FUNCTION: AOA_2_9_2 0x40C290
// ?OnSelectBackground@CCharacterSkills@@QAEXXZ
void CCharacterSkills::OnSelectBackground() {
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_BACKGROUNDS_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem != LB_ERR && m_psBackgrounds) {
    // the number of the row is taken, which is the same in these lists
    pcList->GetItemData(iItem);
    g_pcComm->SendRequestTCPData(m_psBackgrounds[iItem].m_acName, NULL,
                                 JOB_BACKGROUND_TEXT, NULL);
  }
}

// FUNCTION: AOA_2_9_2 0x40C300
// ?OnSkillText@CCharacterSkills@@UAEXPBD@Z
void CCharacterSkills::OnSkillText(const char* pcText) {
  SetDlgItemText(IDC_SKILL_TEXT, pcText);
}

// FUNCTION: AOA_2_9_2 0x40C320
// ?OnPerkText@CCharacterSkills@@UAEXPBD@Z
void CCharacterSkills::OnPerkText(const char* pcText) {
  SetDlgItemText(IDC_PERK_TEXT, pcText);
}

// FUNCTION: AOA_2_9_2 0x40C340
// ?OnBackgroundText@CCharacterSkills@@UAEXPBD@Z
void CCharacterSkills::OnBackgroundText(const char* pcText) {
  SetDlgItemText(IDC_BACKGROUND_TEXT, pcText);
}

// FUNCTION: AOA_2_9_2 0x40C360
// ?OnIncreaseSkill@CCharacterSkills@@QAEXXZ
void CCharacterSkills::OnIncreaseSkill() {
  if (!m_psSkills) return;
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_SKILLS_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem == LB_ERR) {
    MessageBox("Please select a skill to increase");
    return;
  }
  int iIndex = pcList->GetItemData(iItem);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  float fCost = m_psSkills[iIndex].m_uCost;
  if (fCost > psCharacter->m_fPoints) {
    MessageBox("Not enough points remaining");
    return;
  }
  psCharacter->m_fPoints -= fCost;
  SetSkillLevel(&m_psSkills[iIndex]);
  ShowSkills();
}

// FUNCTION: AOA_2_9_2 0x40C460
// ?OnIncreasePerk@CCharacterSkills@@QAEXXZ
void CCharacterSkills::OnIncreasePerk() {
  if (!m_psPerks) return;
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_PERKS_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem == LB_ERR) {
    MessageBox("Please select a perk to increase");
    return;
  }
  int iIndex = pcList->GetItemData(iItem);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  float fCost = m_psPerks[iIndex].m_uCost;
  if (fCost > psCharacter->m_fPoints) {
    MessageBox("Not enough points remaining");
    return;
  }
  psCharacter->m_fPoints -= fCost;
  SetPerkLevel(&m_psPerks[iIndex]);
  ShowPerks();
}

// FUNCTION: AOA_2_9_2 0x40C560
// ?OnIncreaseBackground@CCharacterSkills@@QAEXXZ
void CCharacterSkills::OnIncreaseBackground() {
  if (!m_psBackgrounds) return;
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_BACKGROUNDS_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem == LB_ERR) {
    MessageBox("Please select a background to increase");
    return;
  }
  int iIndex = pcList->GetItemData(iItem);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  float fCost = m_psBackgrounds[iIndex].m_uCost;
  if (fCost > psCharacter->m_fPoints) {
    MessageBox("Not enough points remaining");
    return;
  }
  psCharacter->m_fPoints -= fCost;
  SetBackLevel(&m_psBackgrounds[iIndex]);
  ShowBackgrounds();
}

// FUNCTION: AOA_2_9_2 0x40C660
// ?OnDecreaseSkill@CCharacterSkills@@QAEXXZ
void CCharacterSkills::OnDecreaseSkill() {
  if (!m_psSkills) return;
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_SKILLS_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem == LB_ERR) {
    MessageBox("Please select a skill to decrease");
    return;
  }
  int iIndex = pcList->GetItemData(iItem);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  float fCost = m_psSkills[iIndex].m_uCost;
  psCharacter->m_fPoints += fCost;
  LowerSkill(&m_psSkills[iIndex]);
  ShowSkills();
}

// FUNCTION: AOA_2_9_2 0x40C7D0
// ?OnDecreasePerk@CCharacterSkills@@QAEXXZ
void CCharacterSkills::OnDecreasePerk() {
  if (!m_psPerks) return;
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_PERKS_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem == LB_ERR) {
    MessageBox("Please select a perk to decrease");
    return;
  }
  int iIndex = pcList->GetItemData(iItem);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  float fCost = m_psPerks[iIndex].m_uCost;
  psCharacter->m_fPoints += fCost;
  LowerPerk(&m_psPerks[iIndex]);
  ShowPerks();
}

// FUNCTION: AOA_2_9_2 0x40C940
// ?OnDecreaseBackground@CCharacterSkills@@QAEXXZ
void CCharacterSkills::OnDecreaseBackground() {
  if (!m_psBackgrounds) return;
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_BACKGROUNDS_LIST);
  int iItem = pcList->GetCurSel();
  if (iItem == LB_ERR) {
    MessageBox("Please select a background to decrease");
    return;
  }
  int iIndex = pcList->GetItemData(iItem);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  float fCost = m_psBackgrounds[iIndex].m_uCost;
  psCharacter->m_fPoints += fCost;
  LowerBackground(&m_psBackgrounds[iIndex]);
  ShowBackgrounds();
}

// FUNCTION: AOA_2_9_2 0x40CAB0
// ?SetSkillLevel@CCharacterSkills@@QAEMPBUSTraitEntry@@@Z
float CCharacterSkills::SetSkillLevel(const STraitEntry* psSkill) {
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (psCharacter) {
    int iFree = -1;
    int i;
    for (i = 0; i < TRAIT_MAX; i++) {
      if (!strcmp(psSkill->m_acName,
                  psCharacter->m_sSkills.m_asTraits[i].m_acName)) {
        psCharacter->m_sSkills.m_afValues[i] += 1.0f;
        return psCharacter->m_sSkills.m_afValues[i];
      }
      if (iFree == -1 && !strlen(psCharacter->m_sSkills.m_asTraits[i].m_acName))
        iFree = i;
    }
    if (iFree == -1) {
      g_cLog.Printf(
          "CCharacterSkills::SetSkillLevel :: PANIC skill list is full");
      return 0.0f;
    }
    if (m_psSkills) {
      for (i = 0; i < TRAIT_MAX; i++) {
        if (!strcmp(psSkill->m_acName, m_psSkills[i].m_acName)) {
          psCharacter->m_sSkills.m_asTraits[iFree] = m_psSkills[i];
          psCharacter->m_sSkills.m_afValues[iFree] = 1.0f;
          return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: AOA_2_9_2 0x40CC20
// ?SetPerkLevel@CCharacterSkills@@QAEMPBUSTraitEntry@@@Z
float CCharacterSkills::SetPerkLevel(const STraitEntry* psPerk) {
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (psCharacter) {
    int iFree = -1;
    int i;
    for (i = 0; i < TRAIT_MAX; i++) {
      if (!strcmp(psPerk->m_acName,
                  psCharacter->m_sPerks.m_asTraits[i].m_acName)) {
        psCharacter->m_sPerks.m_afValues[i] += 1.0f;
        return psCharacter->m_sPerks.m_afValues[i];
      }
      if (iFree == -1 && !strlen(psCharacter->m_sPerks.m_asTraits[i].m_acName))
        iFree = i;
    }
    if (iFree == -1) {
      g_cLog.Printf(
          "CCharacterSkills::SetPerkLevel :: PANIC Perk list is full");
      return 0.0f;
    }
    if (m_psPerks) {
      for (i = 0; i < TRAIT_MAX; i++) {
        if (!strcmp(psPerk->m_acName, m_psPerks[i].m_acName)) {
          psCharacter->m_sPerks.m_asTraits[iFree] = m_psPerks[i];
          psCharacter->m_sPerks.m_afValues[iFree] = 1.0f;
          return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: AOA_2_9_2 0x40CD90
// ?SetBackLevel@CCharacterSkills@@QAEMPBUSTraitEntry@@@Z
float CCharacterSkills::SetBackLevel(const STraitEntry* psBackground) {
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (psCharacter) {
    int iFree = -1;
    int i;
    for (i = 0; i < TRAIT_MAX; i++) {
      if (!strcmp(psBackground->m_acName,
                  psCharacter->m_sBackgrounds.m_asTraits[i].m_acName)) {
        psCharacter->m_sBackgrounds.m_afValues[i] += 1.0f;
        return psCharacter->m_sBackgrounds.m_afValues[i];
      }
      if (iFree == -1 &&
          !strlen(psCharacter->m_sBackgrounds.m_asTraits[i].m_acName))
        iFree = i;
    }
    if (iFree == -1) {
      g_cLog.Printf(
          "CCharacterSkills::SetBackLevel :: PANIC Back list is full");
      return 0.0f;
    }
    if (m_psBackgrounds) {
      for (i = 0; i < TRAIT_MAX; i++) {
        if (!strcmp(psBackground->m_acName, m_psBackgrounds[i].m_acName)) {
          psCharacter->m_sBackgrounds.m_asTraits[iFree] = m_psBackgrounds[i];
          psCharacter->m_sBackgrounds.m_afValues[iFree] = 1.0f;
          return 1.0f;
        }
      }
    }
  }
  return 0.0f;
}

// FUNCTION: AOA_2_9_2 0x40CF00
// ?ShowSkills@CCharacterSkills@@QAEXXZ
void CCharacterSkills::ShowSkills() {
  char acText[SKILL_ROW_LEN];
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_SKILLS_LIST);
  pcList->ResetContent();
  int iSelected = pcList->GetCurSel();
  for (int i = 0; i < m_iSkills; i++) {
    sprintf(acText, "%.0f  %s (%d)", GetSkillLevel(&m_psSkills[i]),
            m_psSkills[i].m_acName, m_psSkills[i].m_uCost);
    pcList->SetItemData(pcList->AddString(acText), i);
  }
  if (iSelected != LB_ERR) pcList->SetCurSel(iSelected);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  sprintf(acText, "%.0f", psCharacter->m_fPoints);
  SetDlgItemText(IDC_CHARACTER_POINTS, acText);
}

// FUNCTION: AOA_2_9_2 0x40D0E0
// ?ShowPerks@CCharacterSkills@@QAEXXZ
void CCharacterSkills::ShowPerks() {
  char acText[SKILL_ROW_LEN];
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_PERKS_LIST);
  pcList->ResetContent();
  int iSelected = pcList->GetCurSel();
  for (int i = 0; i < m_iPerks; i++) {
    sprintf(acText, "%.0f  %s (%d)", GetPerkLevel(&m_psPerks[i]),
            m_psPerks[i].m_acName, m_psPerks[i].m_uCost);
    pcList->SetItemData(pcList->AddString(acText), i);
  }
  if (iSelected != LB_ERR) pcList->SetCurSel(iSelected);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  sprintf(acText, "%.0f", psCharacter->m_fPoints);
  SetDlgItemText(IDC_CHARACTER_POINTS, acText);
}

// FUNCTION: AOA_2_9_2 0x40D2C0
// ?ShowBackgrounds@CCharacterSkills@@QAEXXZ
void CCharacterSkills::ShowBackgrounds() {
  char acText[SKILL_ROW_LEN];
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_BACKGROUNDS_LIST);
  pcList->ResetContent();
  int iSelected = pcList->GetCurSel();
  for (int i = 0; i < m_iBackgrounds; i++) {
    sprintf(acText, "%.0f  %s (%d)", GetBackgroundLevel(&m_psBackgrounds[i]),
            m_psBackgrounds[i].m_acName, m_psBackgrounds[i].m_uCost);
    pcList->SetItemData(pcList->AddString(acText), i);
  }
  if (iSelected != LB_ERR) pcList->SetCurSel(iSelected);
  SCharacter* psCharacter = g_pcComm->GetCharacter();
  if (!psCharacter) {
    g_cLog.Printf(NO_CHARACTER_TEXT);
    return;
  }
  sprintf(acText, "%.0f", psCharacter->m_fPoints);
  SetDlgItemText(IDC_CHARACTER_POINTS, acText);
}

// Nothing of this window remains but its message map.
class CCharacterUnusedWnd : public CWnd {
 public:
  afx_msg void OnPaint();

  DECLARE_MESSAGE_MAP()
};

BEGIN_MESSAGE_MAP(CCharacterUnusedWnd, CWnd)
ON_WM_PAINT()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_9_2 0x40D4A0
// ?OnPaint@CCharacterUnusedWnd@@QAEXXZ
void CCharacterUnusedWnd::OnPaint() { CPaintDC cDC(this); }
