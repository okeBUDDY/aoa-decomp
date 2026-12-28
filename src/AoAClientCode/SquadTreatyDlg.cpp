// Squad treaties page of the Squads window (IDD 0xBA). The original file
// name is unknown.
// player.h stands in front of the MFC headers, since the order of the functions
// asks for about its size there (docs/pch.md).
#include "player.h"

#include "StdAfx.h"
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here, behind those of
// MFC: the first object decides the order of the libraries
#endif

#include <fstream.h>  // not used here; its library stands behind those of MFC

#include "ActiveSkin.h"
#include "ClientComm.h"
#include "SquadTreatyDlg.h"
#include "Str.hpp"
#pragma hdrstop

#define IDC_TREATY_FIND_NAME 0x476
#define IDC_TREATY_SQUAD_LIST 0x49B  // the squads found
#define IDC_TREATY_WITH_LIST 0x4FD   // active treaties
#define IDC_TREATY_TO_LIST 0x4FE     // treaties we have proposed
#define IDC_TREATY_FROM_LIST 0x4FF   // treaties offered to us
// Skin controls, named by their captions.
#define IDC_PROPOSED_PANEL 0x516  // "Treaties you have proposed"
#define IDC_OFFERED_PANEL 0x517   // "Treaties offered to you"
#define IDC_TREATY_FIND 0x53D
#define IDC_SQUADS_PANEL 0x53E
#define IDC_ACTIVE_PANEL 0x53F  // "Active Pacts and Declarations"
#define IDC_DECLARE_WAR 0x540
#define IDC_NON_AGGRESSION 0x541
#define IDC_NEUTRALITY 0x542
#define IDC_PARTNERSHIP 0x543  // "Strategic Partner"
#define IDC_ALLIANCE 0x544
#define IDC_BREAK_TREATY 0x545   // "Break"
#define IDC_REFUSE_TREATY 0x546  // beside "YES", without a caption
#define IDC_ACCEPT_TREATY 0x547  // "YES"
#define TREATY_NAME_LEN 60
#define IDR_TREATY_PROPOSE_MENU 0xBC
#define IDR_TREATY_CANCEL_MENU 0xBD
#define TREATY_COLUMN_WIDTH 95   // of the squad and of the treaty with it
#define SQUADS_COLUMN_WIDTH 145  // of the squads that a search found

// Columns of the three treaty lists. The original gives them the wrong
// headings: the first one is called "With", "To" or "From" and holds the kind
// of the treaty, the second is called "Treaty" and holds the other squad.
#define TREATYCOL_KIND 0
#define TREATYCOL_SQUAD 1

// The kinds of treaty as the list shows them. The menu commands and buttons
// read them back from there.
#define TEXT_WAR "War"
#define TEXT_NON_AGGRESSION "Non-Aggression"
#define TEXT_NEUTRALITY "Neutrality Pact"
#define TEXT_STRATEGIC_PARTNER "Strategic Partner"
#define TEXT_ALLIANCE "Alliance"

// Context menu commands. The original has the numbers of "Non-Aggression" and
// "Neutrality Pact" the wrong way round, here and in the two buttons.
#define ID_DECLARE_WAR 40014
#define ID_PROPOSE_NON_AGGRESSION 40015
#define ID_PROPOSE_NEUTRALITY 40016
#define ID_PROPOSE_PARTNERSHIP 40017
#define ID_PROPOSE_ALLIANCE 40018
#define ID_SQUAD_DETAILS 40019
#define ID_CANCEL_TREATY 40020

#define MENU_X 100  // of the menu that the button opens
#define MENU_Y 100

// FUNCTION: AOA_2_8_0 0x401000
CSquadTreatyDlg::CSquadTreatyDlg(CWnd* pcParent)
    : CDialog(IDD_SQUAD_TREATY, pcParent) {}

// SYNTHETIC: AOA_2_8_0 0x401080
// ??_GCSquadTreatyDlg@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4010A0
// ??1CSquadTreatyDlg@@UAE@XZ
#if AOA_VERSION >= AOA_2_9_2
CSquadTreatyDlg::~CSquadTreatyDlg() { g_pcComm->RemoveChatListener(this); }
#endif

// The linker keeps this copy for every dialog whose override only calls
// CDialog's (empty, inline) DoDataExchange.
// FUNCTION: AOA_2_8_0 0x4010F0
// ?DoDataExchange@CSquadTreatyDlg@@UAEXPAVCDataExchange@@@Z
void CSquadTreatyDlg::DoDataExchange(CDataExchange* pDX) {
  CDialog::DoDataExchange(pDX);
}

// FUNCTION: AOA_2_8_0 0x401100
// ?GetMessageMap@CSquadTreatyDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CSquadTreatyDlg, CDialog)
ON_WM_CONTEXTMENU()
ON_WM_SHOWWINDOW()
ON_COMMAND(ID_CANCEL_TREATY, OnMenuCancelTreaty)
ON_COMMAND(ID_DECLARE_WAR, OnMenuDeclareWar)
ON_COMMAND(ID_PROPOSE_NEUTRALITY, OnMenuNeutrality)
ON_COMMAND(ID_PROPOSE_NON_AGGRESSION, OnMenuNonAggression)
ON_COMMAND(ID_PROPOSE_PARTNERSHIP, OnMenuPartnership)
ON_COMMAND(ID_PROPOSE_ALLIANCE, OnMenuAlliance)
ON_COMMAND(ID_SQUAD_DETAILS, OnSquadDetails)
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x401110
BOOL CSquadTreatyDlg::OnInitDialog() {
  CDialog::OnInitDialog();
  ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
  ISkinPanelPtr pSquadsPanel =
      GetDlgItem(IDC_SQUADS_PANEL)->GetControlUnknown();
  pSquadsPanel->raw_ApplySkin(pForm, NULL);
  ISkinPanelPtr pActivePanel =
      GetDlgItem(IDC_ACTIVE_PANEL)->GetControlUnknown();
  pActivePanel->raw_ApplySkin(pForm, NULL);
  ISkinPanelPtr pProposedPanel =
      GetDlgItem(IDC_PROPOSED_PANEL)->GetControlUnknown();
  pProposedPanel->raw_ApplySkin(pForm, NULL);
  ISkinPanelPtr pOfferedPanel =
      GetDlgItem(IDC_OFFERED_PANEL)->GetControlUnknown();
  pOfferedPanel->raw_ApplySkin(pForm, NULL);

  CListCtrl* pcSquads = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
  pcSquads->SetTextBkColor(SQUADS_BACK_COLOR);
  pcSquads->SetBkColor(SQUADS_BACK_COLOR);
  pcSquads->SetTextColor(SQUADS_TEXT_COLOR);
  CListCtrl* pcWith = (CListCtrl*)GetDlgItem(IDC_TREATY_WITH_LIST);
  pcWith->SetTextBkColor(SQUADS_BACK_COLOR);
  pcWith->SetBkColor(SQUADS_BACK_COLOR);
  pcWith->SetTextColor(SQUADS_TEXT_COLOR);
  CListCtrl* pcTo = (CListCtrl*)GetDlgItem(IDC_TREATY_TO_LIST);
  pcTo->SetTextBkColor(SQUADS_BACK_COLOR);
  pcTo->SetBkColor(SQUADS_BACK_COLOR);
  pcTo->SetTextColor(SQUADS_TEXT_COLOR);
  CListCtrl* pcFrom = (CListCtrl*)GetDlgItem(IDC_TREATY_FROM_LIST);
  pcFrom->SetTextBkColor(SQUADS_BACK_COLOR);
  pcFrom->SetBkColor(SQUADS_BACK_COLOR);
  pcFrom->SetTextColor(SQUADS_TEXT_COLOR);

  ISkinButtonPtr pFind = GetDlgItem(IDC_TREATY_FIND)->GetControlUnknown();
  pFind->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pWar = GetDlgItem(IDC_DECLARE_WAR)->GetControlUnknown();
  pWar->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pNonAggression =
      GetDlgItem(IDC_NON_AGGRESSION)->GetControlUnknown();
  pNonAggression->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pNeutrality = GetDlgItem(IDC_NEUTRALITY)->GetControlUnknown();
  pNeutrality->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pPartnership =
      GetDlgItem(IDC_PARTNERSHIP)->GetControlUnknown();
  pPartnership->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pAlliance = GetDlgItem(IDC_ALLIANCE)->GetControlUnknown();
  pAlliance->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pBreak = GetDlgItem(IDC_BREAK_TREATY)->GetControlUnknown();
  pBreak->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pAccept = GetDlgItem(IDC_ACCEPT_TREATY)->GetControlUnknown();
  pAccept->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pRefuse = GetDlgItem(IDC_REFUSE_TREATY)->GetControlUnknown();
  pRefuse->raw_ApplySkin(pForm, NULL);

  g_pcAOAStationDlg->GetPlayerId();
  m_pcSquadMgr = g_pcAOAStationDlg->GetSquadMgr();
  m_pcSquadMgr->AddListener(this);
  g_pcComm->AddChatListener(this);

  LVCOLUMN sColumn;
  HWND hList = GetDlgItem(IDC_TREATY_WITH_LIST)->m_hWnd;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "With";
  sColumn.cx = TREATY_COLUMN_WIDTH;
  ListView_InsertColumn(hList, TREATYCOL_KIND, &sColumn);
  sColumn.pszText = "Treaty";
  sColumn.cx = TREATY_COLUMN_WIDTH;
  ListView_InsertColumn(hList, TREATYCOL_SQUAD, &sColumn);
  hList = GetDlgItem(IDC_TREATY_TO_LIST)->m_hWnd;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "To";
  sColumn.cx = TREATY_COLUMN_WIDTH;
  ListView_InsertColumn(hList, TREATYCOL_KIND, &sColumn);
  sColumn.pszText = "Treaty";
  sColumn.cx = TREATY_COLUMN_WIDTH;
  ListView_InsertColumn(hList, TREATYCOL_SQUAD, &sColumn);
  hList = GetDlgItem(IDC_TREATY_FROM_LIST)->m_hWnd;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "From";
  sColumn.cx = TREATY_COLUMN_WIDTH;
  ListView_InsertColumn(hList, TREATYCOL_KIND, &sColumn);
  sColumn.pszText = "Treaty";
  sColumn.cx = TREATY_COLUMN_WIDTH;
  ListView_InsertColumn(hList, TREATYCOL_SQUAD, &sColumn);
  hList = GetDlgItem(IDC_TREATY_SQUAD_LIST)->m_hWnd;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Squad";
  sColumn.cx = SQUADS_COLUMN_WIDTH;
  ListView_InsertColumn(hList, 0, &sColumn);

  OnContextMenu(this, CPoint(MENU_X, MENU_Y));
  return TRUE;
}

// FUNCTION: AOA_2_8_0 0x401AD0
void CSquadTreatyDlg::OnTreatyProposed(CVarArray<struct STreaty>* pcList,
                                       bool bNotify) {
  if (bNotify) MessageBox("Treaty has been proposed");
  m_pcSquadMgr->RequestTreatiesWith(m_strSquad);
  m_pcSquadMgr->RequestTreatiesTo(m_strSquad);
  m_pcSquadMgr->RequestTreatiesFrom(m_strSquad);
}

// FUNCTION: AOA_2_8_0 0x401B20
// ?OnTreatyAccepted@CSquadTreatyDlg@@UAEXPAV?$CVarArray@USTreaty@@@@_N@Z
void CSquadTreatyDlg::OnTreatyAccepted(CVarArray<struct STreaty>* pcList,
                                       bool bNotify) {
  if (bNotify) MessageBox("Treaty will be accepted");
}

// FUNCTION: AOA_2_8_0 0x401B40
// ?OnTreatyCanceled@CSquadTreatyDlg@@UAEXPAV?$CVarArray@USTreaty@@@@_N@Z
void CSquadTreatyDlg::OnTreatyCanceled(CVarArray<struct STreaty>* pcList,
                                       bool bNotify) {
  if (bNotify) MessageBox("Treaty was canceled");
}

// Lists the treaties that the squad has offered to others.
// FUNCTION: AOA_2_8_0 0x401B60
void CSquadTreatyDlg::OnTreatiesTo(CVarArray<STreaty>* pcList) {
  HWND hList = GetDlgItem(IDC_TREATY_TO_LIST)->m_hWnd;
  ListView_DeleteAllItems(hList);
  for (unsigned int i = 0u; i < pcList->m_uCount; i++) {
    LVITEM sItem;
    char acSquad[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = TREATYCOL_KIND;
    char* pcKind;
    switch (pcList->m_pacList[i].m_iKind) {
      case TREATY_WAR:
        pcKind = TEXT_WAR;
        break;
      case TREATY_NON_AGGRESSION:
        pcKind = TEXT_NON_AGGRESSION;
        break;
      case TREATY_NEUTRALITY:
        pcKind = TEXT_NEUTRALITY;
        break;
      case TREATY_STRATEGIC_PARTNER:
        pcKind = TEXT_STRATEGIC_PARTNER;
        break;
      case TREATY_ALLIANCE:
        pcKind = TEXT_ALLIANCE;
        break;
      default:
        pcKind = "";
        break;
    }
    sItem.pszText = pcKind;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);

    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = TREATYCOL_SQUAD;
    strcpy(acSquad, pcList->m_pacList[i].m_cOtherSquad.Str());
    sItem.pszText = acSquad;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
}

// FUNCTION: AOA_2_8_0 0x401CD0
void CSquadTreatyDlg::OnTreatiesFrom(CVarArray<STreaty>* pcList) {
  HWND hList = GetDlgItem(IDC_TREATY_FROM_LIST)->m_hWnd;
  ListView_DeleteAllItems(hList);
  for (unsigned int i = 0u; i < pcList->m_uCount; i++) {
    LVITEM sItem;
    char acSquad[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = TREATYCOL_KIND;
    char* pcKind;
    switch (pcList->m_pacList[i].m_iKind) {
      case TREATY_WAR:
        pcKind = TEXT_WAR;
        break;
      case TREATY_NON_AGGRESSION:
        pcKind = TEXT_NON_AGGRESSION;
        break;
      case TREATY_NEUTRALITY:
        pcKind = TEXT_NEUTRALITY;
        break;
      case TREATY_STRATEGIC_PARTNER:
        pcKind = TEXT_STRATEGIC_PARTNER;
        break;
      case TREATY_ALLIANCE:
        pcKind = TEXT_ALLIANCE;
        break;
      default:
        pcKind = "";
        break;
    }
    sItem.pszText = pcKind;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);

    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = TREATYCOL_SQUAD;
    strcpy(acSquad, pcList->m_pacList[i].m_cOtherSquad.Str());
    sItem.pszText = acSquad;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
}

// FUNCTION: AOA_2_8_0 0x401E40
void CSquadTreatyDlg::OnTreatiesWith(CVarArray<STreaty>* pcList) {
  HWND hList = GetDlgItem(IDC_TREATY_WITH_LIST)->m_hWnd;
  ListView_DeleteAllItems(hList);
  for (unsigned int i = 0u; i < pcList->m_uCount; i++) {
    LVITEM sItem;
    char acSquad[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = TREATYCOL_KIND;
    char* pcKind;
    switch (pcList->m_pacList[i].m_iKind) {
      case TREATY_WAR:
        pcKind = TEXT_WAR;
        break;
      case TREATY_NON_AGGRESSION:
        pcKind = TEXT_NON_AGGRESSION;
        break;
      case TREATY_NEUTRALITY:
        pcKind = TEXT_NEUTRALITY;
        break;
      case TREATY_STRATEGIC_PARTNER:
        pcKind = TEXT_STRATEGIC_PARTNER;
        break;
      case TREATY_ALLIANCE:
        pcKind = TEXT_ALLIANCE;
        break;
      default:
        pcKind = "";
        break;
    }
    sItem.pszText = pcKind;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);

    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = TREATYCOL_SQUAD;
    strcpy(acSquad, pcList->m_pacList[i].m_cOtherSquad.Str());
    sItem.pszText = acSquad;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
}

// FUNCTION: AOA_2_8_0 0x401FB0
// ?GetEventSinkMap@CSquadTreatyDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CSquadTreatyDlg, CDialog)
ON_EVENT(CSquadTreatyDlg, IDC_TREATY_FIND, DISPID_BUTTON_CLICK, OnFind,
         VTS_NONE)
ON_EVENT(CSquadTreatyDlg, IDC_SQUADS_SKIN, DISPID_SKIN_DBLCLICK, OnSkinDblClick,
         VTS_DISPATCH VTS_I4 VTS_I2 VTS_I2)
ON_EVENT(CSquadTreatyDlg, IDC_ACCEPT_TREATY, DISPID_BUTTON_CLICK,
         OnAcceptTreaty, VTS_NONE)
ON_EVENT(CSquadTreatyDlg, IDC_BREAK_TREATY, DISPID_BUTTON_CLICK, OnBreakTreaty,
         VTS_NONE)
ON_EVENT(CSquadTreatyDlg, IDC_ALLIANCE, DISPID_BUTTON_CLICK, OnAlliance,
         VTS_NONE)
ON_EVENT(CSquadTreatyDlg, IDC_NEUTRALITY, DISPID_BUTTON_CLICK, OnNeutrality,
         VTS_NONE)
ON_EVENT(CSquadTreatyDlg, IDC_NON_AGGRESSION, DISPID_BUTTON_CLICK,
         OnNonAggression, VTS_NONE)
ON_EVENT(CSquadTreatyDlg, IDC_PARTNERSHIP, DISPID_BUTTON_CLICK, OnPartnership,
         VTS_NONE)
ON_EVENT(CSquadTreatyDlg, IDC_REFUSE_TREATY, DISPID_BUTTON_CLICK,
         OnRefuseTreaty, VTS_NONE)
ON_EVENT(CSquadTreatyDlg, IDC_DECLARE_WAR, DISPID_BUTTON_CLICK, OnDeclareWar,
         VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x401FC0
void CSquadTreatyDlg::OnFind() {
  CStr cName;
  char acName[LINE_LEN];
  GetDlgItemText(IDC_TREATY_FIND_NAME, acName, NAME_LEN);
  cName = acName;
  m_pcSquadMgr->SearchSquadName(cName);
}

// FUNCTION: AOA_2_8_0 0x402060
void CSquadTreatyDlg::OnSkinDblClick(LPDISPATCH pItem, long, short, short) {}

// FUNCTION: AOA_2_8_0 0x402070
// ?OnSquadsFound@CSquadTreatyDlg@@UAEXXZ
void CSquadTreatyDlg::OnSquadsFound() {
  CVarArray<SSquadListEntry> cList = m_pcSquadMgr->GetFoundSquads();
  FillSquadList(cList);
}

// FUNCTION: AOA_2_8_0 0x402130
// ?FillSquadList@CSquadTreatyDlg@@QAEXV?$CVarArray@USSquadListEntry@@@@@Z
void CSquadTreatyDlg::FillSquadList(CVarArray<SSquadListEntry> cList) {
  HWND hList = GetDlgItem(IDC_TREATY_SQUAD_LIST)->m_hWnd;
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
}

// FUNCTION: AOA_2_8_0 0x402270
void CSquadTreatyDlg::OnContextMenu(CWnd* pWnd, CPoint pos) {
  if (pWnd == GetDlgItem(IDC_TREATY_SQUAD_LIST)) {
    HMENU hMenu = ::LoadMenu(AfxGetInstanceHandle(),
                             MAKEINTRESOURCE(IDR_TREATY_PROPOSE_MENU));
    ::GetCursorPos(&pos);
    ::TrackPopupMenu(::GetSubMenu(hMenu, 0), TPM_RETURNCMD | TPM_RIGHTBUTTON,
                     pos.x, pos.y, 0, pWnd->m_hWnd, NULL);
    ::DestroyMenu(hMenu);
  } else if (pWnd == GetDlgItem(IDC_TREATY_WITH_LIST)) {
    HMENU hMenu = ::LoadMenu(AfxGetInstanceHandle(),
                             MAKEINTRESOURCE(IDR_TREATY_CANCEL_MENU));
    ::GetCursorPos(&pos);
    ::TrackPopupMenu(::GetSubMenu(hMenu, 0), TPM_RETURNCMD | TPM_RIGHTBUTTON,
                     pos.x, pos.y, 0, pWnd->m_hWnd, NULL);
    ::DestroyMenu(hMenu);
  }
}

// FUNCTION: AOA_2_8_0 0x402320
void CSquadTreatyDlg::OnShowWindow(BOOL bShow, UINT nStatus) {
  CDialog::OnShowWindow(bShow, nStatus);
  ((CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST))->DeleteAllItems();
}

// Cancels the selected treaty. The only one of these that doesn't ask for the
// rank.
// FUNCTION: AOA_2_8_0 0x402350
void CSquadTreatyDlg::OnMenuCancelTreaty() {
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_WITH_LIST);
  int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
  LVITEM sItem;
  char acKind[TREATY_NAME_LEN];
  char acSquad[TREATY_NAME_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT;
  sItem.iItem = iItem;
  sItem.iSubItem = TREATYCOL_KIND;
  sItem.cchTextMax = TREATY_NAME_LEN;
  sItem.pszText = acKind;
  pList->GetItem(&sItem);

  int iKind;
  if (!strcmp(acKind, TEXT_WAR))
    iKind = TREATY_WAR;
  else if (!strcmp(acKind, TEXT_NON_AGGRESSION))
    iKind = TREATY_NON_AGGRESSION;
  else if (!strcmp(acKind, TEXT_NEUTRALITY))
    iKind = TREATY_NEUTRALITY;
  else if (!strcmp(acKind, TEXT_STRATEGIC_PARTNER))
    iKind = TREATY_STRATEGIC_PARTNER;
  else
    iKind = strcmp(acKind, TEXT_ALLIANCE) ? TREATY_NONE : TREATY_ALLIANCE;

  sItem.iSubItem = TREATYCOL_SQUAD;
  sItem.pszText = acSquad;
  pList->GetItem(&sItem);
  if (iKind) m_pcSquadMgr->CancelTreaty(m_strSquad, acSquad, iKind);
}

// FUNCTION: AOA_2_8_0 0x402540
void CSquadTreatyDlg::OnMenuDeclareWar() {
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
  int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
  LVITEM sItem;
  char acName[TREATY_NAME_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iItem;
  sItem.iSubItem = 0;
  sItem.cchTextMax = TREATY_NAME_LEN;
  sItem.pszText = acName;
  pList->GetItem(&sItem);
  m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_WAR);
}

// FUNCTION: AOA_2_8_0 0x4025D0
void CSquadTreatyDlg::OnMenuNeutrality() {
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
  int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
  LVITEM sItem;
  char acName[TREATY_NAME_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iItem;
  sItem.iSubItem = 0;
  sItem.cchTextMax = TREATY_NAME_LEN;
  sItem.pszText = acName;
  pList->GetItem(&sItem);
  m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_NON_AGGRESSION);
}

// FUNCTION: AOA_2_8_0 0x402660
void CSquadTreatyDlg::OnMenuNonAggression() {
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
  int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
  LVITEM sItem;
  char acName[TREATY_NAME_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iItem;
  sItem.iSubItem = 0;
  sItem.cchTextMax = TREATY_NAME_LEN;
  sItem.pszText = acName;
  pList->GetItem(&sItem);
  m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_NEUTRALITY);
}

// FUNCTION: AOA_2_8_0 0x4026F0
void CSquadTreatyDlg::OnMenuPartnership() {
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
  int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
  LVITEM sItem;
  char acName[TREATY_NAME_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iItem;
  sItem.iSubItem = 0;
  sItem.cchTextMax = TREATY_NAME_LEN;
  sItem.pszText = acName;
  pList->GetItem(&sItem);
  m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_STRATEGIC_PARTNER);
}

// FUNCTION: AOA_2_8_0 0x402780
void CSquadTreatyDlg::OnMenuAlliance() {
  CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
  int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
  LVITEM sItem;
  char acName[TREATY_NAME_LEN];
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iItem;
  sItem.iSubItem = 0;
  sItem.cchTextMax = TREATY_NAME_LEN;
  sItem.pszText = acName;
  pList->GetItem(&sItem);
  m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_ALLIANCE);
}

// FUNCTION: AOA_2_8_0 0x402810
void CSquadTreatyDlg::OnSquadDetails() {
  MessageBox("Detailed Squad information is unavailable at this time",
             "Squad Details");
}

// FUNCTION: AOA_2_8_0 0x402830
BOOL CSquadTreatyDlg::OnCommand(WPARAM wParam, LPARAM lParam) {
  return CDialog::OnCommand(wParam, lParam);
}

// Accepts the selected offer of another squad.
// FUNCTION: AOA_2_8_0 0x402850
void CSquadTreatyDlg::OnAcceptTreaty() {
  if (m_iRank == RANK_SQUAD_LEADER) {
    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_FROM_LIST);
    int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
    LVITEM sItem;
    char acKind[TREATY_NAME_LEN];
    char acSquad[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = TREATYCOL_KIND;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acKind;
    pList->GetItem(&sItem);

    int iKind;
    if (!strcmp(acKind, TEXT_WAR))
      iKind = TREATY_WAR;
    else if (!strcmp(acKind, TEXT_NON_AGGRESSION))
      iKind = TREATY_NON_AGGRESSION;
    else if (!strcmp(acKind, TEXT_NEUTRALITY))
      iKind = TREATY_NEUTRALITY;
    else if (!strcmp(acKind, TEXT_STRATEGIC_PARTNER))
      iKind = TREATY_STRATEGIC_PARTNER;
    else
      iKind = strcmp(acKind, TEXT_ALLIANCE) ? TREATY_NONE : TREATY_ALLIANCE;

    sItem.iSubItem = TREATYCOL_SQUAD;
    sItem.pszText = acSquad;
    pList->GetItem(&sItem);
    if (iKind) m_pcSquadMgr->AcceptTreaty(m_strSquad, acSquad, iKind);
  } else
    MessageBox(LEADERS_ONLY_TEXT);
}

// Ends the selected treaty.
// FUNCTION: AOA_2_8_0 0x402A60
void CSquadTreatyDlg::OnBreakTreaty() {
  if (m_iRank == RANK_SQUAD_LEADER) {
    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_WITH_LIST);
    int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
    LVITEM sItem;
    char acKind[TREATY_NAME_LEN];
    char acSquad[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = TREATYCOL_KIND;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acKind;
    pList->GetItem(&sItem);

    int iKind;
    if (!strcmp(acKind, TEXT_WAR))
      iKind = TREATY_WAR;
    else if (!strcmp(acKind, TEXT_NON_AGGRESSION))
      iKind = TREATY_NON_AGGRESSION;
    else if (!strcmp(acKind, TEXT_NEUTRALITY))
      iKind = TREATY_NEUTRALITY;
    else if (!strcmp(acKind, TEXT_STRATEGIC_PARTNER))
      iKind = TREATY_STRATEGIC_PARTNER;
    else
      iKind = strcmp(acKind, TEXT_ALLIANCE) ? TREATY_NONE : TREATY_ALLIANCE;

    sItem.iSubItem = TREATYCOL_SQUAD;
    sItem.pszText = acSquad;
    pList->GetItem(&sItem);
    if (iKind) m_pcSquadMgr->CancelTreaty(m_strSquad, acSquad, iKind);
  } else
    MessageBox(LEADERS_ONLY_TEXT);
}

// FUNCTION: AOA_2_8_0 0x402C70
void CSquadTreatyDlg::OnAlliance() {
  if (m_iRank == RANK_SQUAD_LEADER) {
    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
    int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    pList->GetItem(&sItem);
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_ALLIANCE);
  } else
    MessageBox(LEADERS_ONLY_TEXT);
}

// FUNCTION: AOA_2_8_0 0x402D10
void CSquadTreatyDlg::OnNeutrality() {
  if (m_iRank == RANK_SQUAD_LEADER) {
    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
    int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    pList->GetItem(&sItem);
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_NON_AGGRESSION);
  } else
    MessageBox(LEADERS_ONLY_TEXT);
}

// FUNCTION: AOA_2_8_0 0x402DB0
void CSquadTreatyDlg::OnNonAggression() {
  if (m_iRank == RANK_SQUAD_LEADER) {
    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
    int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    pList->GetItem(&sItem);
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_NEUTRALITY);
  } else
    MessageBox(LEADERS_ONLY_TEXT);
}

// FUNCTION: AOA_2_8_0 0x402E50
void CSquadTreatyDlg::OnPartnership() {
  if (m_iRank == RANK_SQUAD_LEADER) {
    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
    int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    pList->GetItem(&sItem);
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_STRATEGIC_PARTNER);
  } else
    MessageBox(LEADERS_ONLY_TEXT);
}

// Turns the selected offer of another squad down.
// FUNCTION: AOA_2_8_0 0x402EF0
// ?OnRefuseTreaty@CSquadTreatyDlg@@QAEXXZ
void CSquadTreatyDlg::OnRefuseTreaty() {
  if (m_iRank == RANK_SQUAD_LEADER) {
    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_FROM_LIST);
    int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
    LVITEM sItem;
    char acKind[TREATY_NAME_LEN];
    char acSquad[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = TREATYCOL_KIND;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acKind;
    pList->GetItem(&sItem);

    int iKind;
    if (!strcmp(acKind, TEXT_WAR))
      iKind = TREATY_WAR;
    else if (!strcmp(acKind, TEXT_NON_AGGRESSION))
      iKind = TREATY_NON_AGGRESSION;
    else if (!strcmp(acKind, TEXT_NEUTRALITY))
      iKind = TREATY_NEUTRALITY;
    else if (!strcmp(acKind, TEXT_STRATEGIC_PARTNER))
      iKind = TREATY_STRATEGIC_PARTNER;
    else
      iKind = strcmp(acKind, TEXT_ALLIANCE) ? TREATY_NONE : TREATY_ALLIANCE;

    sItem.iSubItem = TREATYCOL_SQUAD;
    sItem.pszText = acSquad;
    pList->GetItem(&sItem);
    if (iKind) m_pcSquadMgr->CancelTreaty(m_strSquad, acSquad, iKind);
  } else
    MessageBox(LEADERS_ONLY_TEXT);
}

// FUNCTION: AOA_2_8_0 0x403100
void CSquadTreatyDlg::OnDeclareWar() {
  if (m_iRank == RANK_SQUAD_LEADER) {
    CListCtrl* pList = (CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST);
    int iItem = pList->GetNextItem(-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    pList->GetItem(&sItem);
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_WAR);
  } else
    MessageBox(LEADERS_ONLY_TEXT);
}

// FUNCTION: AOA_2_8_0 0x4031A0
void CSquadTreatyDlg::ShowSquad(CString strSquad) {
  HWND hList = GetDlgItem(IDC_TREATY_TO_LIST)->m_hWnd;
  ListView_DeleteAllItems(hList);
  hList = GetDlgItem(IDC_TREATY_FROM_LIST)->m_hWnd;
  ListView_DeleteAllItems(hList);
  hList = GetDlgItem(IDC_TREATY_WITH_LIST)->m_hWnd;
  ListView_DeleteAllItems(hList);
  m_strSquad = strSquad;
  m_pcSquadMgr->RequestTreatiesWith(m_strSquad);
  m_pcSquadMgr->RequestTreatiesTo(m_strSquad);
  m_pcSquadMgr->RequestTreatiesFrom(m_strSquad);
}

// FUNCTION: AOA_2_8_0 0x403270
void CSquadTreatyDlg::SetCurrentPrivLevel(int iRank) { m_iRank = iRank; }

// Out-of-line copies of inline code from this obj:
// FUNCTION: AOA_2_8_0 0x4038B0
// ?GetFoundSquads@CSquadMgr@@QAE?AV?$CVarArray@USSquadListEntry@@@@XZ
// TEMPLATE: AOA_2_8_0 0x403730
// ?_QueryInterface@?$_com_ptr_t@V?$_com_IIID@UISkinPanel@@$1?_GUID_53fa8d46_2cdd_11d3_9dd0_d3cd4078982a@@3U__s_GUID@@A@@@@AAEJABQAUIUnknown@@@Z
// FUNCTION: AOA_2_8_0 0x403870
// ?OnRequestDone@IChatListener@@UAEXU?$SIDQueueNode@USStationRequest@@@@@Z
// FUNCTION: AOA_2_9_2 0x401BB0
// ?OnUnusedAttribute@IChatListener@@UAEXUSAttributeKind@@@Z
// TEMPLATE: AOA_2_9_2 0x401960
// ??1?$_com_ptr_t@V?$_com_IIID@UISkinPanel@@$1?_GUID_53fa8d46_2cdd_11d3_9dd0_d3cd4078982a@@3U__s_GUID@@A@@@@QAE@XZ
