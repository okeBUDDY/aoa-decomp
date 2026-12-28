// Third page of the Squads window (IDD 0xC0). The original file name is
// unknown. The class is named in log texts of 2.8.2.

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
#include "StdAfx.h"

#include "SquadMessagesDlg.h"
#pragma hdrstop
#include "AoA_Notify.hpp"
#include "ClientComm.h"
#include "PlayerLoginInfo.hpp"
#include "Str.hpp"

#define IDC_MESSAGES_REQUESTS 0x45A
#define IDC_MESSAGES_PLAYERS 0x46E
#define IDC_MESSAGES_SQUADS 0x46F
#define IDC_MESSAGES_NAME 0x476
#define IDC_ACCEPT_REQUEST 0x44F
#define IDC_DENY_REQUEST 0x450
#define IDC_CLEAR_REQUESTS 0x451   // "Clear All"
#define IDC_DELETE_REQUESTS 0x453  // "Clear Selected"
#define IDC_INVITE 0x469
#define IDC_SOLICIT 0x46A
#define IDC_SEARCH 0x46D
#define IDC_SQUAD_INFO 0x553
#define PLAYER_COLUMN_WIDTH 150
#define REQUEST_COLUMN_WIDTH 400

// FUNCTION: AOA_2_8_0 0x405FE0
CAoA_SquadSearch_mfc::CAoA_SquadSearch_mfc(CWnd* pcParent)
    : CDialog(IDD_SQUAD_MESSAGES, pcParent) {}

// SYNTHETIC: AOA_2_8_0 0x406060
// ??_GCAoA_SquadSearch_mfc@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x406080
// ??1CAoA_SquadSearch_mfc@@UAE@XZ
#if AOA_VERSION >= AOA_2_9_2
CAoA_SquadSearch_mfc::~CAoA_SquadSearch_mfc() {
  g_pcComm->RemoveChatListener(this);
}
#endif

// FUNCTION: AOA_2_8_0 0x4060D0
// ?_GetBaseMessageMap@CAoA_SquadSearch_mfc@@KGPBUAFX_MSGMAP@@XZ
// FUNCTION: AOA_2_8_0 0x4060E0
// ?GetMessageMap@CAoA_SquadSearch_mfc@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CAoA_SquadSearch_mfc, CDialog)
ON_COMMAND(IDC_INVITE, OnInvite)
ON_COMMAND(IDC_SOLICIT, OnSolicit)
ON_COMMAND(IDC_SQUAD_INFO, OnSquadInfo)
ON_COMMAND(IDC_SEARCH, OnSearch)
ON_COMMAND(IDC_ACCEPT_REQUEST, OnAcceptRequest)
ON_COMMAND(IDC_CLEAR_REQUESTS, OnClearRequests)
ON_COMMAND(IDC_DENY_REQUEST, OnDenyRequest)
ON_COMMAND(IDC_DELETE_REQUESTS, OnBtnDelete)
ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

void CAoA_SquadSearch_mfc::DoDataExchange(
    CDataExchange* pDX)  // folded into 0x4010F0
{
  CDialog::DoDataExchange(pDX);
}

#if AOA_VERSION < AOA_2_8_2
void CAoA_SquadSearch_mfc::SetCurrentPrivLevel(
    int iRank)  // folded into 0x403270
{
  m_iRank = iRank;
}
#endif

void CAoA_SquadSearch_mfc::OnSquadInfo() {}

// FUNCTION: AOA_2_8_0 0x4060F0
// ?OnInitDialog@CAoA_SquadSearch_mfc@@UAEHXZ
BOOL CAoA_SquadSearch_mfc::OnInitDialog() {
  CDialog::OnInitDialog();
#if AOA_VERSION < AOA_2_8_2
  CListCtrl* pcList = (CListCtrl*)GetDlgItem(IDC_SEARCH_RESULTS);
  pcList->SetTextBkColor(SQUADS_BACK_COLOR);
  pcList->SetBkColor(SQUADS_BACK_COLOR);
  pcList->SetTextColor(SQUADS_TEXT_COLOR);
  CListCtrl* pcRequests = (CListCtrl*)GetDlgItem(IDC_MESSAGES_REQUESTS);
  pcRequests->SetTextBkColor(SQUADS_BACK_COLOR);
  pcRequests->SetBkColor(SQUADS_BACK_COLOR);
  pcRequests->SetTextColor(SQUADS_TEXT_COLOR);
#endif
  g_pcAOAStationDlg->GetPlayerId();
  m_pcSquadMgr = g_pcAOAStationDlg->GetSquadMgr();
  m_pcSquadMgr->AddListener(this);
  g_pcComm->AddChatListener(this);

#if AOA_VERSION < AOA_2_8_2
  HWND hList = GetDlgItem(IDC_SEARCH_RESULTS)->m_hWnd;
#endif
  CButton* pcPlayers = (CButton*)GetDlgItem(IDC_MESSAGES_PLAYERS);
  CButton* pcSquads = (CButton*)GetDlgItem(IDC_MESSAGES_SQUADS);
  pcPlayers->SetCheck(BST_CHECKED);
  pcSquads->SetCheck(BST_UNCHECKED);
#if AOA_VERSION >= AOA_2_8_2
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_SQUAD_MESSAGES, NULL);
#else
  LVCOLUMN sColumn;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Player";
  sColumn.cx = PLAYER_COLUMN_WIDTH;
  ListView_InsertColumn(hList, 0, &sColumn);

  hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
  LVCOLUMN sRequestColumn;
  sRequestColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sRequestColumn.pszText = "Message";
  sRequestColumn.cx = REQUEST_COLUMN_WIDTH;
  ListView_InsertColumn(hList, 0, &sRequestColumn);

  CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
  for (unsigned int i = 0u; i < cList.m_uCount; i++) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = 0;
    sItem.lParam = cList.m_pacList[i].m_sId.m_dwId;
    CStr cText;
    cText = cList.m_pacList[i].m_cText;
    sItem.pszText = cText.GetBuffer();
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
#endif
  return TRUE;
}

// Invites the selected player to the squad, if the own rank allows it.
// FUNCTION: AOA_2_8_0 0x4063C0
void CAoA_SquadSearch_mfc::OnInvite() {
#if AOA_VERSION >= AOA_2_8_2
  if (((CButton*)GetDlgItem(IDC_MESSAGES_PLAYERS))->GetCheck()) {
    if (m_iRank < RANK_SQUAD_LEADER) {
      MessageBox("Insufficient Squad Privilege level");
      return;
    }
    if (!GetIDOfSelected()) {
      MessageBox("Please search for/select a name");
      return;
    }
    if (!strcmp(GetIDOfSelected(), g_cLoginInfo.m_cName.Str())) {
      MessageBox("May not invite yourself");
      return;
    }
    m_pcSquadMgr->InviteToSquad(m_acSelected, m_strSquad);
  }
#else
  if (((CButton*)GetDlgItem(IDC_MESSAGES_PLAYERS))->GetCheck()) {
    HWND hList = GetDlgItem(IDC_SEARCH_RESULTS)->m_hWnd;
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iItem = ListView_GetSelectionMark(hList);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    ListView_GetItem(hList, &sItem);
    DWORD dwId = sItem.lParam;
    SNotifyKey cKey;
    if (dwId != NO_MATCHES_ID &&
        g_pcComm->GetAOANotify()->GetFileRecord(&cKey, dwId)) {
      CStr cHandle(cKey.m_cName);
      if (m_iRank == RANK_SQUAD_LEADER) {
        if (cHandle != g_cLoginInfo.m_cName)
          m_pcSquadMgr->InviteToSquad(cHandle, m_strSquad);
      } else
        MessageBox(LEADERS_ONLY_TEXT);
    }
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x406570
void CAoA_SquadSearch_mfc::OnSolicit() {
#if AOA_VERSION >= AOA_2_8_2
  if (((CButton*)GetDlgItem(IDC_MESSAGES_SQUADS))->GetCheck()) {
    const char* pcSquad = GetIDOfSelected();
    if (pcSquad) {
      CStr cHandle(g_cLoginInfo.m_cName);
      m_pcSquadMgr->SolicitInvitation(cHandle, pcSquad);
    }
  }
#else
  if (((CButton*)GetDlgItem(IDC_MESSAGES_SQUADS))->GetCheck()) {
    HWND hList = GetDlgItem(IDC_SEARCH_RESULTS)->m_hWnd;
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iItem = ListView_GetSelectionMark(hList);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    ListView_GetItem(hList, &sItem);
    DWORD dwId = sItem.lParam;
    if (dwId != NO_MATCHES_ID) {
      CStr cHandle(g_cLoginInfo.m_cName);
      if (m_pcSquadMgr->FindSquadById(dwId))
        m_pcSquadMgr->SolicitInvitation(
            cHandle, m_pcSquadMgr->FindSquadById(dwId)->GetName());
    }
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x406690
void CAoA_SquadSearch_mfc::OnSearch() {
  CStr cName;
  char acName[LINE_LEN];
  GetDlgItemText(IDC_MESSAGES_NAME, acName, NAME_LEN);
  cName = acName;
  if (((CButton*)GetDlgItem(IDC_MESSAGES_PLAYERS))->GetCheck())
    m_pcSquadMgr->SearchPlayerName(cName);
  else
    m_pcSquadMgr->SearchSquadName(cName);
}

// Accepts the selected invitation or solicitation and takes it off the
// list.
// FUNCTION: AOA_2_8_0 0x406760
// ?OnAcceptRequest@CAoA_SquadSearch_mfc@@QAEXXZ
void CAoA_SquadSearch_mfc::OnAcceptRequest() {
#if AOA_VERSION >= AOA_2_8_2
  CListBox* pcRequests = (CListBox*)GetDlgItem(IDC_MESSAGES_REQUESTS);
  int iItem = pcRequests->GetCurSel();
  if (iItem != LB_ERR)
    g_pcComm->SendActOnSquadMOTD(pcRequests->GetItemData(iItem), true);
#else
  HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
  CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iItem = ListView_GetSelectionMark(hList);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iItem;
  sItem.iSubItem = 0;
  ListView_GetItem(hList, &sItem);
  DWORD dwId = sItem.lParam;
  for (unsigned int j = 0u; j < cList.m_uCount; j++) {
    if (cList.m_pacList[j].m_sId.m_dwId == dwId) {
      switch (cList.m_pacList[j].m_sId.m_dwKind) {
        case REQUEST_NOTE:
          m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
          break;
        case REQUEST_INVITATION:
          m_pcSquadMgr->AcceptInvitation(g_cLoginInfo.m_cName.Str(),
                                         cList.m_pacList[j].GetFrom());
          m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
          break;
        case REQUEST_SOLICITATION:
          m_pcSquadMgr->AcceptSolicitation(cList.m_pacList[j].GetFrom(),
                                           cList.m_pacList[j].GetSquad());
          m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
          break;
      }
    }
  }
  ListView_DeleteAllItems(hList);
  for (unsigned int i = 0u; i < cList.m_uCount; i++) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = 0;
    // The original stores the answered item's id in every row.
    sItem.lParam = cList.m_pacList[iItem].m_sId.m_dwId;
    CStr cText;
    cText = cList.m_pacList[i].m_cText;
    sItem.pszText = cText.GetBuffer();
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x4069C0
void CAoA_SquadSearch_mfc::OnClearRequests() {
#if AOA_VERSION >= AOA_2_8_2
  if (MessageBox("Delete all messages, are you sure?", GAME_TITLE,
                 MB_OKCANCEL) != IDCANCEL) {
    ((CListBox*)GetDlgItem(IDC_MESSAGES_REQUESTS))->ResetContent();
    g_pcComm->SendDeleteAllSquadMessages();
  }
#else
  HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
  ListView_DeleteAllItems(hList);
  CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
  for (unsigned int i = 0u; i < cList.m_uCount; i++)
    m_pcSquadMgr->RemoveRequest(cList.m_pacList[i].m_sId.m_dwId);
#endif
}

// Turns the selected request down.
// FUNCTION: AOA_2_8_0 0x406A80
// ?OnDenyRequest@CAoA_SquadSearch_mfc@@QAEXXZ
void CAoA_SquadSearch_mfc::OnDenyRequest() {
#if AOA_VERSION >= AOA_2_8_2
  CListBox* pcRequests = (CListBox*)GetDlgItem(IDC_MESSAGES_REQUESTS);
  int iItem = pcRequests->GetCurSel();
  if (iItem != LB_ERR)
    g_pcComm->SendActOnSquadMOTD(pcRequests->GetItemData(iItem), false);
#else
  HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
  CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iItem = ListView_GetSelectionMark(hList);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iItem;
  sItem.iSubItem = 0;
  ListView_GetItem(hList, &sItem);
  DWORD dwId = sItem.lParam;
  for (unsigned int j = 0u; j < cList.m_uCount; j++) {
    if (cList.m_pacList[j].m_sId.m_dwId == dwId) {
      switch (cList.m_pacList[j].m_sId.m_dwKind) {
        case REQUEST_NOTE:
          m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
          break;
        case REQUEST_INVITATION:
          m_pcSquadMgr->DenyInvite(g_cLoginInfo.m_cName.Str(),
                                   cList.m_pacList[j].GetFrom());
          m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
          break;
        case REQUEST_SOLICITATION:
          m_pcSquadMgr->DenySolicitation(cList.m_pacList[j].GetFrom(),
                                         cList.m_pacList[j].GetSquad());
          m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
          break;
      }
    }
  }
  ListView_DeleteAllItems(hList);
  for (unsigned int i = 0u; i < cList.m_uCount; i++) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = 0;
    sItem.lParam = cList.m_pacList[i].m_sId.m_dwId;
    CStr cText;
    cText = cList.m_pacList[i].m_cText;
    sItem.pszText = cText.GetBuffer();
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
#endif
}

// Deletes the selected messages.
// FUNCTION: AOA_2_8_0 0x406CC0
// ?OnBtnDelete@CAoA_SquadSearch_mfc@@QAEXXZ
void CAoA_SquadSearch_mfc::OnBtnDelete() {
#if AOA_VERSION >= AOA_2_8_2
  CListBox* pcRequests = (CListBox*)GetDlgItem(IDC_MESSAGES_REQUESTS);
  int iItem = pcRequests->GetCurSel();
  if (iItem != LB_ERR) {
    DWORD dwId = pcRequests->GetItemData(iItem);
    g_cLog.Printf("CAoA_SquadSearch_mfc::OnBtnDelete Deleting[%d]", dwId);
    g_pcComm->SendDeleteMOTD(dwId);
    pcRequests->DeleteString(iItem);
  }
#else
  HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
  CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
  CVarArray<DWORD> cIds(true);
  int iItem = 0;
  if (!(ListView_GetItemState(hList, 0, LVIS_SELECTED) & LVIS_SELECTED))
    iItem = ListView_GetNextItem(hList, 0, LVNI_SELECTED);
  LVITEM sItem;
  while (iItem != -1) {
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    ListView_GetItem(hList, &sItem);
    DWORD dwId = sItem.lParam;
    cIds.Add(dwId);
    iItem = ListView_GetNextItem(hList, iItem, LVNI_SELECTED);
  }
  for (unsigned int j = 0u; j < cIds.m_uCount; j++) {
    for (unsigned int k = 0u; k < cList.m_uCount; k++) {
      if (cList.m_pacList[k].m_sId.m_dwId == cIds.m_pacList[j])
        m_pcSquadMgr->RemoveRequest(cList.m_pacList[k].m_sId.m_dwId);
    }
  }
  ListView_DeleteAllItems(hList);
  for (unsigned int i = 0u; i < cList.m_uCount; i++) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = 0;
    sItem.lParam = cList.m_pacList[i].m_sId.m_dwId;
    CStr cText;
    cText = cList.m_pacList[i].m_cText;
    sItem.pszText = cText.GetBuffer();
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x406F50
void CAoA_SquadSearch_mfc::OnPlayersFound() {
  CVarArray<SSquadListEntry> cList = m_pcSquadMgr->GetFoundPlayers();
  FillList(cList);
}

// FUNCTION: AOA_2_8_0 0x407010
// ?OnSquadsFound@CAoA_SquadSearch_mfc@@UAEXXZ
void CAoA_SquadSearch_mfc::OnSquadsFound() {
  CVarArray<SSquadListEntry> cList = m_pcSquadMgr->GetFoundSquads();
  FillList(cList);
}

// Lists what the search has found.
// FUNCTION: AOA_2_8_0 0x4070D0
void CAoA_SquadSearch_mfc::FillList(CVarArray<SSquadListEntry> cList) {
#if AOA_VERSION >= AOA_2_8_2
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_SEARCH_RESULTS);
  pcList->ResetContent();
  if (cList.m_uCount == 0u)
    pcList->AddString("No Matches");
  else {
    for (unsigned int i = 0u; i < cList.m_uCount; i++)
      pcList->AddString(cList.m_pacList[i].m_cName.Str());
  }
#else
  HWND hList = GetDlgItem(IDC_SEARCH_RESULTS)->m_hWnd;
  ListView_DeleteAllItems(hList);
  LVITEM sItem;
  for (unsigned int i = 0u; i < cList.m_uCount; i++) {
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = 0;
    sItem.lParam = cList.m_pacList[i].m_dwId;
    sItem.pszText = (char*)(const char*)cList.m_pacList[i].m_cName;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
  if (cList.m_uCount == 0u) {
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = 0;
    sItem.iSubItem = 0;
    sItem.lParam = NO_MATCHES_ID;
    sItem.pszText = "No Matches";
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
#endif
}

// FUNCTION: AOA_2_8_0 0x407210
void CAoA_SquadSearch_mfc::SetSquad(CString strSquad) { m_strSquad = strSquad; }

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_9_2 0x407570
// FUNCTION: AOA_2_8_2 0x406910
// ?SetCurrentPrivLevel@CAoA_SquadSearch_mfc@@QAEXH@Z
void CAoA_SquadSearch_mfc::SetCurrentPrivLevel(int iRank) { m_iRank = iRank; }
#endif

// FUNCTION: AOA_2_8_0 0x407260
// ?OnRequestsChanged@CAoA_SquadSearch_mfc@@UAEXXZ
void CAoA_SquadSearch_mfc::OnRequestsChanged() {
#if AOA_VERSION >= AOA_2_8_2
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_SQUAD_MESSAGES, NULL);
#else
  HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
  ListView_DeleteAllItems(hList);
  CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
  for (unsigned int i = 0u; i < cList.m_uCount; i++) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = 0;
    sItem.lParam = cList.m_pacList[i].m_sId.m_dwId;
    CStr cText;
    cText = cList.m_pacList[i].m_cText;
    sItem.pszText = cText.GetBuffer();
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
#endif
}

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_9_2 0x4075A0
// FUNCTION: AOA_2_8_2 0x406940
// ?OnSquadMessagesArrival@CAoA_SquadSearch_mfc@@UAEXIPAUSSquadMessageRecord@@@Z
void CAoA_SquadSearch_mfc::OnSquadMessagesArrival(
    unsigned int uCount, SSquadMessageRecord* psMessages) {
  CListBox* pcRequests = (CListBox*)GetDlgItem(IDC_MESSAGES_REQUESTS);
#if AOA_VERSION >= AOA_2_9_2
  if (pcRequests == NULL) return;
#endif
  pcRequests->ResetContent();
  for (unsigned int i = 0u; i < uCount; i++) {
    int iItem = pcRequests->AddString(psMessages[i].m_acText);
    if (iItem == LB_ERR)
      g_cLog.Printf(
          "PANIC - CAoA_SquadSearch_mfc::OnSquadMessagesArrival list box "
          "isnert failed [%s]",
          psMessages[i].m_acText);
    else
      pcRequests->SetItemData(iItem, psMessages[i].m_dwId);
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x4073B0
void CAoA_SquadSearch_mfc::OnShowWindow(BOOL bShow, UINT nStatus) {
  CDialog::OnShowWindow(bShow, nStatus);
#if AOA_VERSION >= AOA_2_9_2
  CListBox* pcList = (CListBox*)GetDlgItem(IDC_SEARCH_RESULTS);
  if (pcList) pcList->ResetContent();
#elif AOA_VERSION >= AOA_2_8_2
  ((CListBox*)GetDlgItem(IDC_SEARCH_RESULTS))->ResetContent();
#else
  ((CListCtrl*)GetDlgItem(IDC_SEARCH_RESULTS))->DeleteAllItems();
#endif
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: AOA_2_8_0 0x403630
// ??1SSquadRequestEntry@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4073E0
// ??1?$CVarArray@USSquadRequestEntry@@@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x407420
// ?GetFoundPlayers@CSquadMgr@@QAE?AV?$CVarArray@USSquadListEntry@@@@XZ
// FUNCTION: AOA_2_8_0 0x407470
// ?GetRequestList@CSquadMgr@@QAE?AV?$CVarArray@USSquadRequestEntry@@@@XZ
