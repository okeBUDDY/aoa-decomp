// Treaties page of the Squads window (IDD 0xBA, ctor 0x401000, vtable
// 0x5929B8); same shape as the roster.
#ifndef SQUADTREATYDLG_H
#define SQUADTREATYDLG_H

#include "SquadRosterDlg.h"

#define IDD_SQUAD_TREATY 0xBA
// VTABLE: AOA_2_8_0 0x592938 IChatListener
// VTABLE: AOA_2_8_0 0x592958 ISquadListener
// VTABLE: AOA_2_8_0 0x5929B8 CDialog
class CSquadTreatyDlg : public CDialog,
                        public ISquadListener,
                        public IChatListener {
 public:
  CSquadTreatyDlg(CWnd* pcParent);  // 0x401000
#if AOA_VERSION >= AOA_2_9_2
  virtual ~CSquadTreatyDlg();
#endif
  // Destructor is compiler-generated (0x4010A0).

  virtual void OnTreatyProposed(CVarArray<struct STreaty>* pcList,
                                bool bNotify);  // 0x401AD0
  virtual void OnTreatyAccepted(CVarArray<struct STreaty>* pcList,
                                bool bNotify);  // 0x401B20
  virtual void OnTreatyCanceled(CVarArray<struct STreaty>* pcList,
                                bool bNotify);  // 0x401B40
  virtual void OnSquadsFound();  // 0x402070 the squad list changed
  void FillSquadList(CVarArray<SSquadListEntry> cList);     // 0x402130
  virtual void OnTreatiesTo(CVarArray<STreaty>* pcList);    // 0x401B60
  virtual void OnTreatiesFrom(CVarArray<STreaty>* pcList);  // 0x401CD0
  virtual void OnTreatiesWith(CVarArray<STreaty>* pcList);  // 0x401E40
  virtual BOOL OnInitDialog();                              // 0x401110
  virtual void DoDataExchange(CDataExchange* pDX);          // 0x4010F0
  virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);     // 0x402830
  void ShowSquad(CString strSquad);                         // 0x4031A0
  void SetCurrentPrivLevel(int iRank);                      // 0x403270

  afx_msg void OnContextMenu(CWnd* pWnd, CPoint pos);   // 0x402270
  afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);  // 0x402320
  // Context menu commands.
  afx_msg void OnMenuCancelTreaty();   // 0x402350
  afx_msg void OnMenuDeclareWar();     // 0x402540
  afx_msg void OnMenuNeutrality();     // 0x4025D0
  afx_msg void OnMenuNonAggression();  // 0x402660
  afx_msg void OnMenuPartnership();    // 0x4026F0
  afx_msg void OnMenuAlliance();       // 0x402780
  afx_msg void OnSquadDetails();       // 0x402810
  // Skin control events.
  void OnFind();                                              // 0x401FC0
  void OnSkinDblClick(LPDISPATCH pItem, long, short, short);  // 0x402060
  void OnAcceptTreaty();                                      // 0x402850
  void OnBreakTreaty();                                       // 0x402A60
  void OnAlliance();                                          // 0x402C70
  void OnNeutrality();                                        // 0x402D10
  void OnNonAggression();                                     // 0x402DB0
  void OnPartnership();                                       // 0x402E50
  void OnRefuseTreaty();                                      // 0x402EF0
  void OnDeclareWar();                                        // 0x403100

  CSquadMgr* m_pcSquadMgr;  // +0x68
  CString m_strSquad;       // +0x6C
  int m_iRank;              // +0x70 our rank in the squad (ESquadRank)

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#endif
