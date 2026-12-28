// The window for the player's own character in 2.9.2, "Character Manager"
// (IDD 0xC3). Its first name stands in a log text; the names of the pages are
// ours, but for CCharacterSkills.
#ifndef CHARACTERDLG_H
#define CHARACTERDLG_H

#include <memory>
#include "CharacterPages.h"

#define IDD_CHARACTER 0xC3

// VTABLE: AOA_2_9_2 0x58C798 IChatListener
// VTABLE: AOA_2_9_2 0x58C7FC CDialog
class CAoA_Character_mfc : public CDialog, public IChatListener {
 public:
  CAoA_Character_mfc(CWnd* pcParent);
  virtual ~CAoA_Character_mfc();

  virtual void DoDataExchange(CDataExchange* pDX);
  virtual BOOL OnInitDialog();
  virtual void OnCharacterListReturned(SCharacterEntry* psEntries,
                                       unsigned int uCount);
  virtual void OnUnusedEventB(DWORD dwUnused);

  afx_msg void OnClose();
  // the four buttons at the top; without a character the first three offer to
  // make one
  afx_msg void OnShowAttributes();
  afx_msg void OnShowSkills();
  afx_msg void OnShowHistory();
  afx_msg void OnDeleteCharacter();

  std::auto_ptr<CCharacterSkills> m_pcSkills;          // +0x64
  std::auto_ptr<CCharacterAttributes> m_pcAttributes;  // +0x6C
  std::auto_ptr<CCharacterHistory> m_pcHistory;        // +0x74
  std::auto_ptr<CCharacterStartPage> m_pcStartPage;    // +0x7C

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#endif
