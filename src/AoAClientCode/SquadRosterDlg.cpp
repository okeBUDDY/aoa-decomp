// Squad roster dialog (IDD 0xBC). The original file name is unknown.
// The class is named in log texts of 2.8.2.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: functions change places otherwise (docs/pch.md)
#include "StdAfx.h"
// clang-format on
#include "ActiveSkin.h"
#include "AoA_Notify.hpp"
#include "ClientComm.h"
#include "SquadRosterDlg.h"

// Skin controls, named by their captions.
#define IDC_INFO_PANEL 0x550
#define IDC_LIST_PANEL 0x551
#define IDC_KICK 0x552
#define IDC_SUSPEND 0x553
#define IDC_MAKE_MEMBER 0x554
#define IDC_MAKE_FLIGHT_LEADER 0x555
#define IDC_MAKE_DEPUTY 0x556
#define IDC_MAKE_EXECUTIVE 0x557
#define IDC_TRANSFER_LEADER 0x558  // "Transfer Wingleader Status"
#define HANDLE_COLUMN_WIDTH 80
#define RANK_COLUMN_WIDTH 130
#define NO_PRIVILEGE_TEXT "Insufficient Squad Privilege level"

// FUNCTION: AOA_2_8_0 0x403D30
CAoA_Roster_mfc::CAoA_Roster_mfc(CWnd* pcParent)
    : CDialog(IDD_SQUAD_ROSTER, pcParent) {}

void CAoA_Roster_mfc::DoDataExchange(CDataExchange* pDX) {}

// FUNCTION: AOA_2_9_2 0x404970
// ?_GetBaseMessageMap@CAoA_Roster_mfc@@KGPBUAFX_MSGMAP@@XZ
// FUNCTION: AOA_2_8_0 0x403E20
// ?GetMessageMap@CAoA_Roster_mfc@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CAoA_Roster_mfc, CDialog)
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x403E30
void CAoA_Roster_mfc::ShowSquad(CString strSquad) {
#if AOA_VERSION >= AOA_2_8_2
  strcpy(m_acSquad, strSquad);
#else
  CVarArray<DWORD> cMembers(true);
  HWND hList = GetDlgItem(IDC_ROSTER_LIST)->m_hWnd;
  ListView_DeleteAllItems(hList);
  m_strSquad = strSquad;
  DWORD dwSquad = m_pcSquadMgr->FindSquad(strSquad)->GetId();
  cMembers = m_pcSquadMgr->FindSquadById(dwSquad)->GetMembers();

  CStr cRank;
  for (unsigned int i = 0u; i < cMembers.m_uCount; i++) {
    SNotifyKey cKey;
    if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, cMembers.m_pacList[i])) {
      CStr cHandle(cKey.m_cName);
      DWORD dwId = cKey.m_dwId;
      if (dwId == m_pcSquadMgr->FindSquad(m_strSquad)->GetLeader())
        cRank = "Squad Leader";
      else
        cRank = DeputyToString(cKey.m_byRank);

      LVITEM sItem;
      memset(&sItem, 0, sizeof(sItem));
      sItem.mask = LVIF_TEXT | LVIF_PARAM;
      sItem.iItem = i;
      sItem.iSubItem = ROSTERCOL_HANDLE;
      sItem.lParam = cMembers.m_pacList[i];
      sItem.pszText = cHandle.GetBuffer();
      ListView_InsertItem(hList, &sItem);
      ListView_SetItem(hList, &sItem);

      sItem.mask = LVIF_TEXT;
      sItem.iItem = i;
      sItem.iSubItem = ROSTERCOL_RANK;
      sItem.pszText = cRank.GetBuffer();
      ListView_InsertItem(hList, &sItem);
      ListView_SetItem(hList, &sItem);
    } else {
      g_pcComm->SendRequestNotifyDetails(cMembers.m_pacList[i]);
      g_cLog.Printf(
          "CAOAStationDlg::ShowRosterWindow Did not find [%d]> %ld, requesting",
          i, cMembers.m_pacList[i]);
    }
  }
#endif
}

// SYNTHETIC: AOA_2_8_0 0x403DB0
// ??_GCAoA_Roster_mfc@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x403DD0
// ??1CAoA_Roster_mfc@@UAE@XZ
#if AOA_VERSION >= AOA_2_9_2
CAoA_Roster_mfc::~CAoA_Roster_mfc() { g_pcComm->RemoveChatListener(this); }
#endif

// Sets up the list of members and gives the buttons their skin.
// FUNCTION: AOA_2_8_0 0x4041A0
BOOL CAoA_Roster_mfc::OnInitDialog() {
  CDialog::OnInitDialog();
  m_pcSquadMgr = g_pcAOAStationDlg->GetSquadMgr();
  m_pcSquadMgr->AddListener(this);
  g_pcComm->AddChatListener(this);

  HWND hList = GetDlgItem(IDC_ROSTER_LIST)->m_hWnd;
  LVCOLUMN sColumn;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Handle";
  sColumn.cx = HANDLE_COLUMN_WIDTH;
  ListView_InsertColumn(hList, ROSTERCOL_HANDLE, &sColumn);
  sColumn.pszText = "Rank";
  sColumn.cx = RANK_COLUMN_WIDTH;
  ListView_InsertColumn(hList, ROSTERCOL_RANK, &sColumn);

  ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
  ISkinPanelPtr pInfoPanel = GetDlgItem(IDC_INFO_PANEL)->GetControlUnknown();
  pInfoPanel->raw_ApplySkin(pForm, NULL);
  ISkinPanelPtr pListPanel = GetDlgItem(IDC_LIST_PANEL)->GetControlUnknown();
  pListPanel->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pKick = GetDlgItem(IDC_KICK)->GetControlUnknown();
  pKick->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pSuspend = GetDlgItem(IDC_SUSPEND)->GetControlUnknown();
  pSuspend->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pMember = GetDlgItem(IDC_MAKE_MEMBER)->GetControlUnknown();
  pMember->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pFlightLeader =
      GetDlgItem(IDC_MAKE_FLIGHT_LEADER)->GetControlUnknown();
  pFlightLeader->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pDeputy = GetDlgItem(IDC_MAKE_DEPUTY)->GetControlUnknown();
  pDeputy->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pExecutive =
      GetDlgItem(IDC_MAKE_EXECUTIVE)->GetControlUnknown();
  pExecutive->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pLeader = GetDlgItem(IDC_TRANSFER_LEADER)->GetControlUnknown();
  pLeader->raw_ApplySkin(pForm, NULL);

  // As macros: three more inline calls would leave no budget for the last
  // button pointer's destructor.
  CListCtrl* pcList = (CListCtrl*)GetDlgItem(IDC_ROSTER_LIST);
  ListView_SetTextBkColor(pcList->m_hWnd, SQUADS_BACK_COLOR);
  ListView_SetBkColor(pcList->m_hWnd, SQUADS_BACK_COLOR);
  ListView_SetTextColor(pcList->m_hWnd, SQUADS_TEXT_COLOR);
  return TRUE;
}

// FUNCTION: AOA_2_8_0 0x404770
// ?GetEventSinkMap@CAoA_Roster_mfc@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CAoA_Roster_mfc, CDialog)
ON_EVENT(CAoA_Roster_mfc, IDC_KICK, DISPID_BUTTON_CLICK, OnKick, VTS_NONE)
ON_EVENT(CAoA_Roster_mfc, IDC_MAKE_DEPUTY, DISPID_BUTTON_CLICK, OnMakeDeputy,
         VTS_NONE)
ON_EVENT(CAoA_Roster_mfc, IDC_MAKE_EXECUTIVE, DISPID_BUTTON_CLICK,
         OnMakeExecutive, VTS_NONE)
ON_EVENT(CAoA_Roster_mfc, IDC_MAKE_FLIGHT_LEADER, DISPID_BUTTON_CLICK,
         OnMakeFlightLeader, VTS_NONE)
ON_EVENT(CAoA_Roster_mfc, IDC_MAKE_MEMBER, DISPID_BUTTON_CLICK, OnMakeMember,
         VTS_NONE)
ON_EVENT(CAoA_Roster_mfc, IDC_SUSPEND, DISPID_BUTTON_CLICK, OnSuspend, VTS_NONE)
ON_EVENT(CAoA_Roster_mfc, IDC_TRANSFER_LEADER, DISPID_BUTTON_CLICK,
         OnTransferLeader, VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x404780
void CAoA_Roster_mfc::OnKick() {
#if AOA_VERSION >= AOA_2_8_2
  if (m_iRank < RANK_EXECUTIVE_OFFICER) {
    MessageBox(NO_PRIVILEGE_TEXT);
    return;
  }
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_ROSTER_LIST);
  int iItem = pList->GetSelectionMark();
  LVITEM sItem;
  char acHandle[ROSTER_HANDLE_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT;
  sItem.iItem = iItem;
  sItem.iSubItem = ROSTERCOL_HANDLE;
  sItem.cchTextMax = ROSTER_HANDLE_LEN;
  sItem.pszText = acHandle;
  pList->GetItem(&sItem);
  g_cLog.Printf("kicking out [%s]", acHandle);
  m_pcSquadMgr->ExpelMember(acHandle, m_acSquad);
#else
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_ROSTER_LIST);
  int iItem = pList->GetSelectionMark();
  LVITEM sItem;
  char acHandle[ROSTER_HANDLE_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT;
  sItem.iItem = iItem;
  sItem.iSubItem = ROSTERCOL_HANDLE;
  sItem.cchTextMax = ROSTER_HANDLE_LEN;
  sItem.pszText = acHandle;
  pList->GetItem(&sItem);
  if (m_iRank == RANK_SQUAD_LEADER) {
    m_pcSquadMgr->ExpelMember(acHandle, m_strSquad);
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x404810
void CAoA_Roster_mfc::OnMakeDeputy() {
#if AOA_VERSION >= AOA_2_8_2
  if (m_iRank < RANK_EXECUTIVE_OFFICER) {
    MessageBox(NO_PRIVILEGE_TEXT);
    return;
  }
  char acHandle[ROSTER_HANDLE_LEN] = "";
  GetSelectedHandle(acHandle);
  g_cLog.Printf("making [%s] a deputy", acHandle);
  m_pcSquadMgr->SetMemberRank(acHandle, m_acSquad, RANK_DEPUTY);
#else
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_ROSTER_LIST);
  int iItem = pList->GetSelectionMark();
  LVITEM sItem;
  char acHandle[ROSTER_HANDLE_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT;
  sItem.iItem = iItem;
  sItem.iSubItem = ROSTERCOL_HANDLE;
  sItem.cchTextMax = ROSTER_HANDLE_LEN;
  sItem.pszText = acHandle;
  pList->GetItem(&sItem);
  if (m_iRank >= RANK_EXECUTIVE_OFFICER) {
    m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_DEPUTY);
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x4048A0
void CAoA_Roster_mfc::OnMakeExecutive() {
#if AOA_VERSION >= AOA_2_8_2
  if (m_iRank < RANK_SQUAD_LEADER) {
    MessageBox(NO_PRIVILEGE_TEXT);
    return;
  }
  char acHandle[ROSTER_HANDLE_LEN] = "";
  GetSelectedHandle(acHandle);
  g_cLog.Printf("making [%s] an Xo", acHandle);
  m_pcSquadMgr->SetMemberRank(acHandle, m_acSquad, RANK_EXECUTIVE_OFFICER);
#else
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_ROSTER_LIST);
  int iItem = pList->GetSelectionMark();
  LVITEM sItem;
  char acHandle[ROSTER_HANDLE_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT;
  sItem.iItem = iItem;
  sItem.iSubItem = ROSTERCOL_HANDLE;
  sItem.cchTextMax = ROSTER_HANDLE_LEN;
  sItem.pszText = acHandle;
  pList->GetItem(&sItem);
  if (m_iRank == RANK_SQUAD_LEADER) {
    m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_EXECUTIVE_OFFICER);
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x404930
void CAoA_Roster_mfc::OnMakeFlightLeader() {
#if AOA_VERSION >= AOA_2_8_2
  if (m_iRank < RANK_SQUAD_LEADER) {
    MessageBox(NO_PRIVILEGE_TEXT);
    return;
  }
  char acHandle[ROSTER_HANDLE_LEN] = "";
  GetSelectedHandle(acHandle);
  g_cLog.Printf("making [%s] a flight leader", acHandle);
  m_pcSquadMgr->SetMemberRank(acHandle, m_acSquad, RANK_FLIGHT_LEADER);
#else
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_ROSTER_LIST);
  int iItem = pList->GetSelectionMark();
  LVITEM sItem;
  char acHandle[ROSTER_HANDLE_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT;
  sItem.iItem = iItem;
  sItem.iSubItem = ROSTERCOL_HANDLE;
  sItem.cchTextMax = ROSTER_HANDLE_LEN;
  sItem.pszText = acHandle;
  pList->GetItem(&sItem);
  if (m_iRank >= RANK_EXECUTIVE_OFFICER) {
    m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_FLIGHT_LEADER);
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x4049C0
void CAoA_Roster_mfc::OnMakeMember() {
#if AOA_VERSION >= AOA_2_8_2
  if (m_iRank < RANK_EXECUTIVE_OFFICER) {
    MessageBox(NO_PRIVILEGE_TEXT);
    return;
  }
  char acHandle[ROSTER_HANDLE_LEN] = "";
  GetSelectedHandle(acHandle);
  g_cLog.Printf("making [%s] a.. non player?", acHandle);
  m_pcSquadMgr->SetMemberRank(acHandle, m_acSquad, RANK_MEMBER);
#else
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_ROSTER_LIST);
  int iItem = pList->GetSelectionMark();
  LVITEM sItem;
  char acHandle[ROSTER_HANDLE_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT;
  sItem.iItem = iItem;
  sItem.iSubItem = ROSTERCOL_HANDLE;
  sItem.cchTextMax = ROSTER_HANDLE_LEN;
  sItem.pszText = acHandle;
  pList->GetItem(&sItem);
  if (m_iRank >= RANK_EXECUTIVE_OFFICER) {
    m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_MEMBER);
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x404A50
void CAoA_Roster_mfc::OnSuspend() {
#if AOA_VERSION >= AOA_2_8_2
  if (m_iRank < RANK_EXECUTIVE_OFFICER) {
    MessageBox(NO_PRIVILEGE_TEXT);
    return;
  }
  char acHandle[ROSTER_HANDLE_LEN] = "";
  GetSelectedHandle(acHandle);
  g_cLog.Printf("suspending [%s]", acHandle);
  m_pcSquadMgr->SetMemberRank(acHandle, m_acSquad, RANK_SUSPENDED);
#else
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_ROSTER_LIST);
  int iItem = pList->GetSelectionMark();
  LVITEM sItem;
  char acHandle[ROSTER_HANDLE_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT;
  sItem.iItem = iItem;
  sItem.iSubItem = ROSTERCOL_HANDLE;
  sItem.cchTextMax = ROSTER_HANDLE_LEN;
  sItem.pszText = acHandle;
  pList->GetItem(&sItem);
  if (m_iRank >= RANK_EXECUTIVE_OFFICER) {
    MessageBox(acHandle);
    m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_SUSPENDED);
  }
#endif
}

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_8_2 0x4048F0
void CAoA_Roster_mfc::OnTransferLeader() {
  if (m_iRank < RANK_EXECUTIVE_OFFICER) {
    MessageBox(NO_PRIVILEGE_TEXT);
    return;
  }
  char acHandle[ROSTER_HANDLE_LEN] = "";
  GetSelectedHandle(acHandle);
  if (acHandle[0] == '\0') {
    MessageBox("Please select a user");
    return;
  }
  char acQuestion[LINE_LEN];
  sprintf(acQuestion, "Give ownership of squad to %s are you sure?", acHandle);
  if (MessageBox(acQuestion, GAME_TITLE, MB_OKCANCEL) != IDCANCEL) {
    g_cLog.Printf("making [%s] a wingleader", acHandle);
    g_pcComm->SetSquadLeader(acHandle, m_acSquad);
  }
}

// FUNCTION: AOA_2_9_2 0x405680
// FUNCTION: AOA_2_8_2 0x404A30
// ?ClearList@CAoA_Roster_mfc@@QAEXXZ
void CAoA_Roster_mfc::ClearList() {
  HWND hList = GetDlgItem(IDC_ROSTER_LIST)->m_hWnd;
  ListView_DeleteAllItems(hList);
}

// FUNCTION: AOA_2_8_2 0x404A50
void CAoA_Roster_mfc::SetCurrentPrivLevel(int iRank) {
  g_cLog.Printf("CAoA_Roster_mfc::SetCurrentPrivLevel [%d]", iRank);
  m_iRank = iRank;
}

// Lists the members of a squad with their ranks.
// FUNCTION: AOA_2_9_2 0x4056D0
// FUNCTION: AOA_2_8_2 0x404A80
// ?DoSquadRosterReturned@CAoA_Roster_mfc@@UAEXPAUSSquadRosterHeader@@PAUSSquadRosterRecord@@I@Z
void CAoA_Roster_mfc::DoSquadRosterReturned(SSquadRosterHeader* psSquad,
                                            SSquadRosterRecord* psMembers,
                                            unsigned int uCount) {
  if (psSquad != NULL && psMembers != NULL) {
    g_cLog.Printf("CAoA_Roster_mfc::DoSquadRosterReturned for [%s][%d]",
                  psSquad->m_acName, psSquad->m_dwId);
    ClearList();
    HWND hList = GetDlgItem(IDC_ROSTER_LIST)->m_hWnd;
    CStr cRank;
    for (unsigned int i = 0u; i < uCount; i++) {
      CStr cHandle(psMembers[i].m_acName);
      cRank = DeputyToString(psMembers[i].m_cRank);

      LVITEM sItem;
      memset(&sItem, 0, sizeof(sItem));
      sItem.mask = LVIF_TEXT | LVIF_PARAM;
      sItem.iItem = i;
      sItem.iSubItem = ROSTERCOL_HANDLE;
      sItem.pszText = cHandle.GetBuffer();
      ListView_InsertItem(hList, &sItem);
      ListView_SetItem(hList, &sItem);

      sItem.mask = LVIF_TEXT;
      sItem.iItem = i;
      sItem.iSubItem = ROSTERCOL_RANK;
      sItem.pszText = cRank.GetBuffer();
      ListView_InsertItem(hList, &sItem);
      ListView_SetItem(hList, &sItem);
    }
  }
}
#else
// FUNCTION: AOA_2_8_0 0x404AF0
void CAoA_Roster_mfc::OnTransferLeader() { m_iRank = RANK_SQUAD_LEADER; }

// FUNCTION: AOA_2_8_0 0x404B00
void CAoA_Roster_mfc::SetCurrentPrivLevel(int iRank) {
  // The original ignores the argument.
  m_iRank = RANK_SQUAD_LEADER;
}
#endif

// FUNCTION: AOA_2_8_0 0x404B10
CStr CAoA_Roster_mfc::DeputyToString(BYTE byRank) {
  switch (byRank) {
    case RANK_MEMBER:
      return CStr("Member");
    case RANK_SUSPENDED:
      return CStr("Suspended Member");
    case RANK_FLIGHT_LEADER:
      return CStr("Flight Leader");
    case RANK_DEPUTY:
      return CStr("Deputy");
    case RANK_EXECUTIVE_OFFICER:
      return CStr("Executive Officer");
    case RANK_SQUAD_LEADER:
      return CStr("Squad Leader");
    default:
#if AOA_VERSION >= AOA_2_8_2
      g_cLog.Printf(
          "WARNING CAoA_Roster_mfc::DeputyToString unhandled rank [%d]",
          byRank);
#endif
      return CStr("Unknown Rank");
  }
}
