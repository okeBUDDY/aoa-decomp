// Third page of the Squads window (IDD 0xC0, ctor 0x405FE0, vtable 0x5933A0).
// Class and file names are placeholders, after the caption of its button.
#ifndef SQUADMESSAGESDLG_H
#define SQUADMESSAGESDLG_H

#include "SquadRosterDlg.h"

#define IDD_SQUAD_MESSAGES 0xC0
// VTABLE: AOA_2_8_0 0x593320 IChatListener
// VTABLE: AOA_2_8_0 0x593340 ISquadListener
// VTABLE: AOA_2_8_0 0x5933A0 CDialog
class CSquadMessagesDlg : public CDialog,
                          public ISquadListener,
                          public IChatListener {
 public:
  CSquadMessagesDlg(CWnd* pcParent);  // 0x405FE0
  // Destructor is compiler-generated (0x406080).

  virtual BOOL OnInitDialog();                      // 0x4060F0
  virtual void DoDataExchange(CDataExchange* pDX);  // 0x4010F0 (folded)
  virtual void OnPlayersFound();                    // 0x406F50
  virtual void OnSquadsFound();                     // 0x407010
  virtual void OnRequestsChanged();                 // 0x407260

  void SetRank(int iRank);          // 0x403270 (folded with the treaty page's)
  void SetSquad(CString strSquad);  // 0x407210
  void FillList(CVarArray<SSquadListEntry> cList);  // 0x4070D0 search results

  afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);  // 0x4073B0
  afx_msg void OnInvite();                              // 0x4063C0
  afx_msg void OnSolicit();                             // 0x406570
  afx_msg void OnSquadInfo();       // empty (folded at 0x448020)
  afx_msg void OnSearch();          // 0x406690
  afx_msg void OnAcceptRequest();   // 0x406760
  afx_msg void OnClearRequests();   // 0x4069C0
  afx_msg void OnDenyRequest();     // 0x406A80
  afx_msg void OnDeleteRequests();  // 0x406CC0

  CSquadMgr* m_pcSquadMgr;  // +0x68
  CString m_strSquad;       // +0x6C
  int m_iRank;              // +0x70 our rank in the squad (ESquadRank)

  DECLARE_MESSAGE_MAP()
};

#endif
