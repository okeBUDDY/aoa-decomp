// The pages of the character window and the two dialogs around it (2.9.2).
#ifndef CHARACTERPAGES_H
#define CHARACTERPAGES_H

#include "Character.hpp"
#include "ChatListener.h"
#include "ClientComm.h"

#define IDC_CHARACTER_SKIN 0x504  // ActiveSkin form control
#define IDC_CHARACTER_POINTS 0x581
#define IDC_CHARACTER_GENDER 0x56B
#define POINTS_TEXT_LEN 32
#define NO_CHARACTER_TEXT \
  "PANIC- got into character handler without a character"

#define IDD_WARNING 0xC4
#define WARNING_TEXT_LEN 0x100
// A question with a yes and a no button.
// VTABLE: AOA_2_9_2 0x58DF98
class CWarningDlg : public CDialog  // 0x160 bytes
{
 public:
  CWarningDlg(const char* pcText, CWnd* pcParent);

  virtual void DoDataExchange(CDataExchange* pDX);
  virtual BOOL OnInitDialog();

  afx_msg void OnClose();
  afx_msg void OnYes();
  afx_msg void OnNo();

  char m_acText[WARNING_TEXT_LEN];  // +0x60

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#define IDD_CHARACTER_HISTORY 0xC8
// Where the character comes from and what it thinks; unfinished in the
// original.
// VTABLE: AOA_2_9_2 0x58E0E0
class CCharacterHistory : public CDialog  // 0x60 bytes
{
 public:
  CCharacterHistory(CWnd* pcParent);

  virtual void DoDataExchange(CDataExchange* pDX);
  virtual BOOL OnInitDialog();

  afx_msg void OnClose();

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#define IDD_CHARACTER_ATTRIBUTES 0xC6
// VTABLE: AOA_2_9_2 0x58E270 IChatListener
// VTABLE: AOA_2_9_2 0x58E2D4 CDialog
class CCharacterAttributes : public CDialog,
                             public IChatListener  // 0x64 bytes
{
 public:
  CCharacterAttributes(CWnd* pcParent);
  virtual ~CCharacterAttributes();

  virtual void DoDataExchange(CDataExchange* pDX);
  virtual BOOL OnInitDialog();
  virtual void OnAttributeText(const char* pcText);

  void ShowPoints();
  void ShowAttributes();

  afx_msg void OnClose();
  afx_msg void OnIncrease();
  afx_msg void OnDecrease();
  afx_msg void OnSelectAttribute();

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#define IDD_CHARACTER_SKILLS 0xC7
// VTABLE: AOA_2_9_2 0x58E500 IChatListener
// VTABLE: AOA_2_9_2 0x58E564 CDialog
class CCharacterSkills : public CDialog,
                         public IChatListener  // 0x7C bytes
{
 public:
  CCharacterSkills(CWnd* pcParent);
  virtual ~CCharacterSkills();

  virtual void DoDataExchange(CDataExchange* pDX);
  virtual BOOL OnInitDialog();
  virtual void OnSkillText(const char* pcText);
  virtual void OnBackgroundText(const char* pcText);
  virtual void OnPerkText(const char* pcText);
  virtual void OnSkills(STraitEntry* psSkills, int iCount);
  virtual void OnPerks(STraitEntry* psPerks, int iCount);
  virtual void OnBackgrounds(STraitEntry* psBackgrounds, int iCount);

  // One level more of a trait, which the character may not have yet. Returns
  // the new level. The names stand in log texts.
  float SetSkillLevel(const STraitEntry* psSkill);
  float SetPerkLevel(const STraitEntry* psPerk);
  float SetBackLevel(const STraitEntry* psBackground);
  // the level of a trait that the character has, or 0
  float GetSkillLevel(const STraitEntry* psSkill) {
    SCharacter* psCharacter = g_pcComm->GetCharacter();
    if (!psCharacter) return 0.0f;
    for (int i = 0; i < TRAIT_MAX; i++)
      if (!strcmp(psSkill->m_acName,
                  psCharacter->m_sSkills.m_asTraits[i].m_acName))
        return psCharacter->m_sSkills.m_afValues[i];
    return 0.0f;
  }
  // the level of a trait that the character has, or 0
  float GetPerkLevel(const STraitEntry* psPerk) {
    SCharacter* psCharacter = g_pcComm->GetCharacter();
    if (!psCharacter) return 0.0f;
    for (int i = 0; i < TRAIT_MAX; i++)
      if (!strcmp(psPerk->m_acName,
                  psCharacter->m_sPerks.m_asTraits[i].m_acName))
        return psCharacter->m_sPerks.m_afValues[i];
    return 0.0f;
  }
  // the level of a trait that the character has, or 0
  float GetBackgroundLevel(const STraitEntry* psBackground) {
    SCharacter* psCharacter = g_pcComm->GetCharacter();
    if (!psCharacter) return 0.0f;
    for (int i = 0; i < TRAIT_MAX; i++)
      if (!strcmp(psBackground->m_acName,
                  psCharacter->m_sBackgrounds.m_asTraits[i].m_acName))
        return psCharacter->m_sBackgrounds.m_afValues[i];
    return 0.0f;
  }
  // one level less; a trait without a level goes
  void LowerSkill(const STraitEntry* psSkill) {
    SCharacter* psCharacter = g_pcComm->GetCharacter();
    if (!psCharacter) return;
    for (int i = 0; i < TRAIT_MAX; i++) {
      if (!strcmp(psSkill->m_acName,
                  psCharacter->m_sSkills.m_asTraits[i].m_acName)) {
        if (psCharacter->m_sSkills.m_afValues[i] == 1.0f) {
          psCharacter->m_sSkills.m_afValues[i] = 0.0f;
          psCharacter->m_sSkills.m_asTraits[i].m_acName[0] = 0;
        } else {
          psCharacter->m_sSkills.m_afValues[i] -= 1.0f;
          return;
        }
      }
    }
  }
  // one level less; a trait without a level goes
  void LowerPerk(const STraitEntry* psPerk) {
    SCharacter* psCharacter = g_pcComm->GetCharacter();
    if (!psCharacter) return;
    for (int i = 0; i < TRAIT_MAX; i++) {
      if (!strcmp(psPerk->m_acName,
                  psCharacter->m_sPerks.m_asTraits[i].m_acName)) {
        if (psCharacter->m_sPerks.m_afValues[i] == 1.0f) {
          psCharacter->m_sPerks.m_afValues[i] = 0.0f;
          psCharacter->m_sPerks.m_asTraits[i].m_acName[0] = 0;
        } else {
          psCharacter->m_sPerks.m_afValues[i] -= 1.0f;
          return;
        }
      }
    }
  }
  // one level less; a trait without a level goes
  void LowerBackground(const STraitEntry* psBackground) {
    SCharacter* psCharacter = g_pcComm->GetCharacter();
    if (!psCharacter) return;
    for (int i = 0; i < TRAIT_MAX; i++) {
      if (!strcmp(psBackground->m_acName,
                  psCharacter->m_sBackgrounds.m_asTraits[i].m_acName)) {
        if (psCharacter->m_sBackgrounds.m_afValues[i] == 1.0f) {
          psCharacter->m_sBackgrounds.m_afValues[i] = 0.0f;
          psCharacter->m_sBackgrounds.m_asTraits[i].m_acName[0] = 0;
        } else {
          psCharacter->m_sBackgrounds.m_afValues[i] -= 1.0f;
          return;
        }
      }
    }
  }
  void ShowPoints();
  void ShowSkills();
  void ShowPerks();
  void ShowBackgrounds();

  afx_msg void OnClose();
  afx_msg void OnSelectSkill();
  afx_msg void OnSelectPerk();
  afx_msg void OnSelectBackground();
  afx_msg void OnIncreaseSkill();
  afx_msg void OnIncreasePerk();
  afx_msg void OnIncreaseBackground();
  afx_msg void OnDecreaseSkill();
  afx_msg void OnDecreasePerk();
  afx_msg void OnDecreaseBackground();

  // what the character can learn, from the station
  int m_iSkills;                 // +0x64
  STraitEntry* m_psSkills;       // +0x68
  int m_iPerks;                  // +0x6C
  STraitEntry* m_psPerks;        // +0x70
  int m_iBackgrounds;            // +0x74
  STraitEntry* m_psBackgrounds;  // +0x78

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#define IDD_CHARACTER_START 0xC9
// What the character window shows first: nothing.
// VTABLE: AOA_2_9_2 0x58E6E8
class CCharacterStartPage : public CDialog  // 0x60 bytes
{
 public:
  CCharacterStartPage(CWnd* pcParent);

  virtual void DoDataExchange(CDataExchange* pDX);
  virtual BOOL OnInitDialog();

  afx_msg void OnClose();

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#define IDD_NEW_CHARACTER 0xC5
// VTABLE: AOA_2_9_2 0x58E8C0 IChatListener
// VTABLE: AOA_2_9_2 0x58E924 CDialog
class CNewCharacterDlg : public CDialog,
                         public IChatListener  // 0x70 bytes
{
 public:
  CNewCharacterDlg(CWnd* pcParent);
  virtual ~CNewCharacterDlg();

  virtual void DoDataExchange(CDataExchange* pDX);
  virtual BOOL OnInitDialog();
  virtual void OnNations(STraitEntry* psNations, int iCount);
  virtual void OnRaces(STraitEntry* psRaces, int iCount);
  virtual void OnNationText(const char* pcText);
  virtual void OnRaceText(const char* pcText);
  virtual void OnAttributes(STraitEntry* psAttributes, int iCount);

  afx_msg void OnClose();
  afx_msg void OnSelectNation();
  afx_msg void OnSelectRace();
  afx_msg void OnCreate();
  afx_msg void OnCancelCharacter();
  afx_msg void OnShowAllRaces();
  afx_msg void OnShowAllNations();

  DWORD m_adwUnused[2];  // +0x64
  bool m_bFirstNations;  // +0x6C no list has come yet
  bool m_bFirstRaces;    // +0x6D

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#endif
