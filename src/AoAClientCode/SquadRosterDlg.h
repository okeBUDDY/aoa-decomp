// Squad roster dialog (IDD 0xBC, ctor 0x403D30, vtable 0x592E80): a list
// view (0x45C) of squad members by handle and rank, with skin buttons that
// act on the selected member.
#ifndef SQUADROSTERDLG_H
#define SQUADROSTERDLG_H

#include "AOAStationDlg.h"
#include "ChatListener.h"
#include "Str.hpp"

#define IDD_SQUAD_ROSTER 0xBC
#define IDC_ROSTER_LIST 0x45C
#define ROSTER_HANDLE_LEN 60
#define ROSTERCOL_HANDLE 0
#define ROSTERCOL_RANK 1

// What the pages of the Squads window share.
#define IDC_SQUADS_SKIN 0x504            // ActiveSkin form control
#define SQUADS_BACK_COLOR RGB(0, 0, 81)  // of their lists
#define SQUADS_TEXT_COLOR RGB(0, 255, 64)

// Member ranks (the strings come from 0x404B10).
enum ESquadRank {
  RANK_MEMBER = 0,
  RANK_SUSPENDED,
  RANK_FLIGHT_LEADER,
  RANK_DEPUTY,
  RANK_EXECUTIVE_OFFICER,
  RANK_SQUAD_LEADER,
};

// VTABLE: AOA_2_8_0 0x592E00 IChatListener
// VTABLE: AOA_2_8_0 0x592E20 ISquadListener
// VTABLE: AOA_2_8_0 0x592E80 CDialog
class CAoA_Roster_mfc : public CDialog,
                        public ISquadListener,
                        public IChatListener {
 public:
  CAoA_Roster_mfc(CWnd* pcParent);
#if AOA_VERSION >= AOA_2_9_2
  virtual ~CAoA_Roster_mfc();
#endif
  // Destructor is compiler-generated (0x403DD0).

  virtual void DoDataExchange(CDataExchange* pDX);  // 0x4010F0 (folded)
  virtual BOOL OnInitDialog();                      // 0x4041A0
#if AOA_VERSION >= AOA_2_8_2
  virtual void DoSquadRosterReturned(SSquadRosterHeader* psSquad,
                                     SSquadRosterRecord* psMembers,
                                     unsigned int uCount);
#endif

  // Click events of the skin buttons 0x552-0x558. Each acts on the member
  // selected in the list, if our own rank allows it.
  void OnKick();              // 0x404780 (0x552)
  void OnSuspend();           // 0x404A50 (0x553)
  void OnMakeMember();        // 0x4049C0 (0x554)
  void OnMakeFlightLeader();  // 0x404930 (0x555)
  void OnMakeDeputy();        // 0x404810 (0x556)
  void OnMakeExecutive();     // 0x4048A0 (0x557)
  void OnTransferLeader();    // 0x404AF0

  void ShowSquad(CString strSquad);  // 0x403E30 fill the list with its members
  void SetCurrentPrivLevel(int iRank);  // 0x404B00
  void ClearList();                     // this and the next from 2.8.2 on
  // The handle of the member that is selected in the list.
  void GetSelectedHandle(char* pcHandle) {
    if (pcHandle) {
      CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_ROSTER_LIST);
      int iItem = pList->GetSelectionMark();
      LVITEM sItem;
      memset(&sItem, 0, sizeof(sItem));
      sItem.mask = LVIF_TEXT;
      sItem.iItem = iItem;
      sItem.iSubItem = ROSTERCOL_HANDLE;
      sItem.cchTextMax = ROSTER_HANDLE_LEN;
      sItem.pszText = pcHandle;
      pList->GetItem(&sItem);
    }
  }
  CStr DeputyToString(BYTE bRank);  // 0x404B10

  CSquadMgr* m_pcSquadMgr;  // +0x68
#if AOA_VERSION >= AOA_2_8_2
  char m_acSquad[OBJECT_NAME_LEN];  // +0x6C
#else
  CString m_strSquad;  // +0x6C
#endif
  int m_iRank;  // +0x70 (2.8.2: +0xAC) our rank in the squad (ESquadRank)

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#endif
