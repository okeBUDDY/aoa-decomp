// The Squads window (template 0x84). The original file name is unknown.
// The class is named in log texts of 2.8.2.
// clang-format off: functions change places otherwise (docs/pch.md)
#include "StdAfx.h"
// clang-format on
#include "SquadsDlg.h"
#include "ActiveSkin.h"
#include "AoA_Notify.hpp"
#include "ClientComm.h"
#include "PlayerLoginInfo.hpp"
#include "StationDlg.h"

#define IDC_LEAVE_SQUAD 0x546
#define IDC_RETIRE_SQUAD 0x547
#define IDC_CREATE_SQUAD 0x548  // "New Squad"
#define IDC_PAGE_FRAME 0x549    // where the pages sit
#define IDC_ROSTERS 0x54A       // these three show a page each
#define IDC_DIPLOMACY 0x54B
#define IDC_SQUAD_MESSAGES 0x54C

// FUNCTION: AOA_2_8_0 0x404C10
CAoA_Squad_mfc::CAoA_Squad_mfc(CWnd* pcParent)
    : CDialog(IDD_STATION_SQUADS, pcParent),
      m_pcTreaty(new CSquadTreatyDlg(NULL)),
      m_pcRoster(new CAoA_Roster_mfc(NULL)),
      m_pcMessages(new CAoA_SquadSearch_mfc(NULL)) {
#if AOA_VERSION >= AOA_2_8_2
  m_bShowRoster = false;
  m_bSquadGone = false;
#endif
}

// CObject::operator delete (afx.inl), the out-of-line COMDAT the EH unwind
// funclets of the ctor call when a page's ctor throws.
// FUNCTION: AOA_2_8_0 0x404D20
// ??3CObject@@SGXPAX@Z

// FUNCTION: AOA_2_8_0 0x404DE0
// ?GetMessageMap@CAoA_Squad_mfc@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CAoA_Squad_mfc, CDialog)
ON_CBN_SELCHANGE(IDC_SQUAD_COMBO, OnSelChangeSquad)
ON_WM_CLOSE()
END_MESSAGE_MAP()

// SYNTHETIC: AOA_2_8_0 0x404D30
// ??_GCAoA_Squad_mfc@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x404D50
// ??1CAoA_Squad_mfc@@UAE@XZ
#if AOA_VERSION >= AOA_2_9_2
CAoA_Squad_mfc::~CAoA_Squad_mfc() {}
#endif

void CAoA_Squad_mfc::DoDataExchange(CDataExchange* pDX)  // folded into 0x4010F0
{
  CDialog::DoDataExchange(pDX);
}

void CAoA_Squad_mfc::OnSquadChanged(
    class CSquadInfo* psSquad)  // folded into 0x4010F0
{}

// Gives the buttons their skin and lays the three pages (treaties, roster,
// messages) over the frame.
// FUNCTION: AOA_2_8_0 0x404DF0
BOOL CAoA_Squad_mfc::OnInitDialog() {
  if (!g_pcAOAStationDlg) return FALSE;
  CDialog::OnInitDialog();
  unsigned int uCount;
  m_pcSquadMgr = g_pcAOAStationDlg->GetSquadMgr();
  m_pdwSquads = g_pcAOAStationDlg->GetEligibleSquadList(&uCount);
  m_pcSquadMgr->AddListener(this);
  g_pcComm->AddChatListener(this);
  m_dwPlayerId = g_pcAOAStationDlg->GetPlayerId();

  ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
  ISkinButtonPtr pLeave = GetDlgItem(IDC_LEAVE_SQUAD)->GetControlUnknown();
  pLeave->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pRetire = GetDlgItem(IDC_RETIRE_SQUAD)->GetControlUnknown();
  pRetire->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pCreate = GetDlgItem(IDC_CREATE_SQUAD)->GetControlUnknown();
  pCreate->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pRoster = GetDlgItem(IDC_ROSTERS)->GetControlUnknown();
  pRoster->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pTreaty = GetDlgItem(IDC_DIPLOMACY)->GetControlUnknown();
  pTreaty->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pMessages =
      GetDlgItem(IDC_SQUAD_MESSAGES)->GetControlUnknown();
  pMessages->raw_ApplySkin(pForm, NULL);

  CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
  pCombo->ResetContent();
#if AOA_VERSION < AOA_2_8_2
  if (m_pdwSquads) {
    for (unsigned int i = 0u; i < uCount; i++)
      pCombo->InsertString(
          i, m_pcSquadMgr->FindSquadById(m_pdwSquads[i])->GetName());
  }
#endif
  m_pcTreaty->Create(IDD_SQUAD_TREATY, this);
  m_pcRoster->Create(IDD_SQUAD_ROSTER, this);
  m_pcMessages->Create(IDD_SQUAD_MESSAGES, this);

  CRect rcPage;
  GetDlgItem(IDC_PAGE_FRAME)->GetWindowRect(&rcPage);
  ScreenToClient(&rcPage);
  m_pcTreaty->SetWindowPos(NULL, rcPage.left, rcPage.top,
                           rcPage.right - rcPage.left,
                           rcPage.bottom - rcPage.top, SWP_NOZORDER);
  m_pcRoster->SetWindowPos(NULL, rcPage.left, rcPage.top,
                           rcPage.right - rcPage.left,
                           rcPage.bottom - rcPage.top, SWP_NOZORDER);
  m_pcMessages->SetWindowPos(NULL, rcPage.left, rcPage.top,
                             rcPage.right - rcPage.left,
                             rcPage.bottom - rcPage.top, SWP_NOZORDER);

#if AOA_VERSION >= AOA_2_8_2
  m_pcRoster->ShowWindow(SW_SHOW);
  m_pcTreaty->ShowWindow(SW_HIDE);
  m_pcMessages->ShowWindow(SW_HIDE);
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
#else
  if (m_pdwSquads) {
    pCombo->SetCurSel(0);
    CString strSquad;
    pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
    int iRank = RANK_MEMBER;
    if (m_pcSquadMgr->FindSquad(strSquad)->GetLeader() == m_dwPlayerId)
      iRank = RANK_SQUAD_LEADER;
    else {
      SNotifyKey cKey;
      if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, m_dwPlayerId))
        iRank = cKey.m_byRank;
    }
    m_pcRoster->SetCurrentPrivLevel(iRank);
    m_pcRoster->ShowSquad(strSquad);
    m_pcTreaty->SetCurrentPrivLevel(iRank);
    m_pcTreaty->ShowSquad(strSquad);
    m_pcMessages->SetCurrentPrivLevel(iRank);
    m_pcMessages->SetSquad(strSquad);
    m_pcRoster->ShowWindow(SW_HIDE);
    m_pcTreaty->ShowWindow(SW_HIDE);
    m_pcMessages->ShowWindow(SW_SHOW);
  }
#endif
  return TRUE;
}

#if AOA_VERSION >= AOA_2_8_2
// Fills the box with the player's squads and shows the one that was shown
// before, or the first one.
// FUNCTION: AOA_2_9_2 0x4060D0
// FUNCTION: AOA_2_8_2 0x405470
// ?OnSelfSquadListArrival@CAoA_Squad_mfc@@UAEXIPAUSSquadListRecord@@@Z
void CAoA_Squad_mfc::OnSelfSquadListArrival(unsigned int uCount,
                                            SSquadListRecord* psSquads) {
  if (psSquads) {
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    char acSquad[NAME_LEN + 1] = "";
    GetDlgItemText(IDC_SQUAD_COMBO, acSquad, NAME_LEN);
#if AOA_VERSION < AOA_2_9_2
    g_cLog.Printf(
        "CAoA_Squad_mfc::OnSelfSquadListArrival Show current squad as [%s]",
        acSquad);
    for (unsigned int i = 0u; i < uCount; i++)
      g_cLog.Printf("#%d name[%s] priv[%d]", i, psSquads[i].m_acName,
                    psSquads[i].m_cRank);
#endif
    pCombo->ResetContent();
    if (acSquad[0] == '\0') {
#if AOA_VERSION < AOA_2_9_2
      g_cLog.Printf(
          "CAoA_Squad_mfc::OnSelfSquadListArrival Blank detected, assuming "
          "first entry default [%s]",
          psSquads->m_acName);
#endif
      strcpy(acSquad, psSquads->m_acName);
      g_pcComm->SendGetSquadRoster(acSquad);
    }
    int iRank = RANK_MEMBER;
#if AOA_VERSION >= AOA_2_9_2
    unsigned int i;
#endif
    for (i = 0u; i < uCount; i++) {
      pCombo->InsertString(-1, psSquads[i].m_acName);
      if (!strcmp(psSquads[i].m_acName, acSquad)) iRank = psSquads[i].m_cRank;
    }
    pCombo->SelectString(-1, acSquad);
    if (m_bSquadGone) {
      m_bSquadGone = false;
      g_pcComm->SendChangeMySquad(acSquad);
    }
    m_pcRoster->ShowSquad(acSquad);
    m_pcTreaty->ShowSquad(acSquad);
    m_pcMessages->SetSquad(acSquad);
    m_pcRoster->SetCurrentPrivLevel(iRank);
    m_pcTreaty->SetCurrentPrivLevel(iRank);
    m_pcMessages->SetCurrentPrivLevel(iRank);
  }
}

// FUNCTION: AOA_2_9_2 0x4062A0
// FUNCTION: AOA_2_8_2 0x4056A0
// ?DoSquadRosterReturned@CAoA_Squad_mfc@@UAEXPAUSSquadRosterHeader@@PAUSSquadRosterRecord@@I@Z
void CAoA_Squad_mfc::DoSquadRosterReturned(SSquadRosterHeader* psSquad,
                                           SSquadRosterRecord* psMembers,
                                           unsigned int uCount) {
  GetDlgItem(IDC_SQUAD_COMBO);
  char acSquad[NAME_LEN + 1];
  GetDlgItemText(IDC_SQUAD_COMBO, acSquad, NAME_LEN);
  if (!strcmp(psSquad->m_acName, acSquad)) {
    for (unsigned int i = 0u; i < uCount; i++) {
      if (!strcmp(g_pcAOAStationDlg->GetPlayerName(), psMembers[i].m_acName)) {
        m_pcRoster->ShowSquad(acSquad);
        m_pcTreaty->ShowSquad(acSquad);
        m_pcMessages->SetSquad(acSquad);
        m_pcRoster->SetCurrentPrivLevel(psMembers[i].m_cRank);
        m_pcTreaty->SetCurrentPrivLevel(psMembers[i].m_cRank);
        m_pcMessages->SetCurrentPrivLevel(psMembers[i].m_cRank);
      }
    }
  }
  if (m_bShowRoster) {
    m_bShowRoster = false;
    m_pcRoster->ShowWindow(SW_SHOW);
    m_pcTreaty->ShowWindow(SW_HIDE);
    m_pcMessages->ShowWindow(SW_HIDE);
  }
}

// FUNCTION: AOA_2_9_2 0x406420
// FUNCTION: AOA_2_8_2 0x405820
// ?OnSquadDlgDone@CAoA_Squad_mfc@@UAEXXZ
void CAoA_Squad_mfc::OnSquadDlgDone() {
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
}

// FUNCTION: AOA_2_9_2 0x406440
// FUNCTION: AOA_2_8_2 0x405840
// ?OnSquadLeft@CAoA_Squad_mfc@@UAEXXZ
void CAoA_Squad_mfc::OnSquadLeft() {
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  m_bSquadGone = true;
}

void CAoA_Squad_mfc::OnSquadDisbanded()  // folded into 0x405840
{
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  m_bSquadGone = true;
}

// FUNCTION: AOA_2_8_2 0x405860
// ?OnInviteAccepted@CAoA_Squad_mfc@@UAEXXZ
// FUNCTION: AOA_2_9_2 0x406460
// ?OnInviteAccepted@CAoA_Squad_mfc@@UAEXXZ
void CAoA_Squad_mfc::OnInviteAccepted() {
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_SQUAD_MESSAGES, NULL);
  char acSquad[NAME_LEN + 1] = "";
  GetDlgItemText(IDC_SQUAD_COMBO, acSquad, NAME_LEN);
  g_pcComm->SendGetSquadRoster(acSquad);
}

void CAoA_Squad_mfc::OnSolicitationAccepted()  // folded into 0x405860
{
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_SQUAD_MESSAGES, NULL);
  char acSquad[NAME_LEN + 1] = "";
  GetDlgItemText(IDC_SQUAD_COMBO, acSquad, NAME_LEN);
  g_pcComm->SendGetSquadRoster(acSquad);
}
#else
// Fills the box with the player's squads and shows this one on all pages.
// FUNCTION: AOA_2_8_0 0x4054A0
void CAoA_Squad_mfc::OnActiveSquad(int iSquadId) {
  unsigned int uCount;
  m_pdwSquads = g_pcAOAStationDlg->GetEligibleSquadList(&uCount);
  CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
  pCombo->ResetContent();
  if (m_pdwSquads) {
    int iRank = RANK_MEMBER;
    CString strSquad;
    for (unsigned int i = 0u; i < uCount; i++) {
      CSquadInfo* pSquad = m_pcSquadMgr->FindSquadById(m_pdwSquads[i]);
      if (pSquad) {
        int iIndex = pCombo->InsertString(i, pSquad->m_cName.Str());
        if (m_pdwSquads[i] == (DWORD)iSquadId) {
          pCombo->SetCurSel(iIndex);
          pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
          m_pcRoster->ShowSquad(strSquad);
          m_pcMessages->SetSquad(strSquad);
          if (m_pcSquadMgr->FindSquad(strSquad)->GetLeader() == m_dwPlayerId)
            iRank = RANK_SQUAD_LEADER;
          else {
            SNotifyKey cKey;
            if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, m_dwPlayerId))
              iRank = cKey.m_byRank;
          }
        }
      }
    }
    m_pcRoster->SetCurrentPrivLevel(iRank);
    m_pcTreaty->SetCurrentPrivLevel(iRank);
    m_pcTreaty->ShowSquad(strSquad);
    m_pcMessages->SetCurrentPrivLevel(iRank);
    m_pcRoster->ShowWindow(SW_HIDE);
    m_pcTreaty->ShowWindow(SW_HIDE);
    m_pcMessages->ShowWindow(SW_SHOW);
  }
}
#endif

// Another squad was picked: the pages show it, with the player's rank in
// it.
// FUNCTION: AOA_2_8_0 0x4056F0
void CAoA_Squad_mfc::OnSelChangeSquad() {
#if AOA_VERSION >= AOA_2_8_2
  m_pcRoster->ClearList();
  CString strSquad;
  CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
  pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
  g_pcComm->SendChangeMySquad(strSquad);
  m_pcTreaty->ShowSquad(strSquad);
  m_pcRoster->ShowSquad(strSquad);
  m_pcMessages->SetSquad(strSquad);
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  g_pcComm->SendGetSquadRoster(strSquad);
  g_pcComm->SendChangeMySquad(strSquad);
#else
  CString strSquad;
  CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
  pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
  g_pcComm->SendChangeMySquad("", strSquad);

  int iRank = RANK_MEMBER;
  if (m_pcSquadMgr->FindSquad(strSquad)->GetLeader() == m_dwPlayerId)
    iRank = RANK_SQUAD_LEADER;
  else {
    // GetFileRecord fills only the record's leading (key) fields.
    SNotifyKey cKey;
    if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, m_dwPlayerId))
      iRank = cKey.m_byRank;
  }

  m_pcTreaty->ShowSquad(strSquad);
  m_pcTreaty->SetCurrentPrivLevel(iRank);
  m_pcRoster->ShowSquad(strSquad);
  m_pcRoster->SetCurrentPrivLevel(iRank);
  m_pcMessages->SetCurrentPrivLevel(iRank);
  m_pcMessages->SetSquad(strSquad);
#endif
}

// FUNCTION: AOA_2_8_0 0x405880
void CAoA_Squad_mfc::OnClose() {
#if AOA_VERSION >= AOA_2_9_2
  m_pcSquadMgr->RemoveListener(this);
  g_pcComm->RemoveChatListener(this);
#endif
  DestroyWindow();
  CDialog::OnClose();
}

// The three page buttons: show the page, and let the other two buttons up.
// FUNCTION: AOA_2_8_0 0x4058A0
// ?_GetBaseEventSinkMap@CAoA_Squad_mfc@@KGPBUAFX_EVENTSINKMAP@@XZ
// FUNCTION: AOA_2_8_0 0x4058B0
// ?GetEventSinkMap@CAoA_Squad_mfc@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CAoA_Squad_mfc, CDialog)
ON_EVENT(CAoA_Squad_mfc, IDC_ROSTERS, DISPID_BUTTON_CLICK, OnRosters, VTS_NONE)
ON_EVENT(CAoA_Squad_mfc, IDC_DIPLOMACY, DISPID_BUTTON_CLICK, OnDiplomacy,
         VTS_NONE)
ON_EVENT(CAoA_Squad_mfc, IDC_SQUAD_MESSAGES, DISPID_BUTTON_CLICK, OnMessages,
         VTS_NONE)
ON_EVENT(CAoA_Squad_mfc, IDC_LEAVE_SQUAD, DISPID_BUTTON_CLICK, OnLeaveSquad,
         VTS_NONE)
ON_EVENT(CAoA_Squad_mfc, IDC_CREATE_SQUAD, DISPID_BUTTON_CLICK, OnCreateSquad,
         VTS_NONE)
ON_EVENT(CAoA_Squad_mfc, IDC_RETIRE_SQUAD, DISPID_BUTTON_CLICK, OnRetireSquad,
         VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x4058C0
void CAoA_Squad_mfc::OnRosters() {
  ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
  ISkinButtonPtr pMessages =
      GetDlgItem(IDC_SQUAD_MESSAGES)->GetControlUnknown();
  pMessages->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pTreaty = GetDlgItem(IDC_DIPLOMACY)->GetControlUnknown();
  pTreaty->raw_ApplySkin(pForm, NULL);
  pMessages->put_Pressed(VARIANT_FALSE);
  pTreaty->put_Pressed(VARIANT_FALSE);
#if AOA_VERSION >= AOA_2_8_2
  char acSquad[NAME_LEN + 1] = "";
  GetDlgItemText(IDC_SQUAD_COMBO, acSquad, NAME_LEN);
  if (acSquad[0] != '\0') g_pcComm->SendGetSquadRoster(acSquad);
#endif
  m_pcRoster->ShowWindow(SW_SHOW);
  m_pcTreaty->ShowWindow(SW_HIDE);
  m_pcMessages->ShowWindow(SW_HIDE);
}

#if AOA_VERSION < AOA_2_8_2
// FUNCTION: AOA_2_8_0 0x405A90
void CAoA_Squad_mfc::OnDiplomacy() {
  ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
  ISkinButtonPtr pMessages =
      GetDlgItem(IDC_SQUAD_MESSAGES)->GetControlUnknown();
  pMessages->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pRoster = GetDlgItem(IDC_ROSTERS)->GetControlUnknown();
  pRoster->raw_ApplySkin(pForm, NULL);
  pMessages->put_Pressed(VARIANT_FALSE);
  pRoster->put_Pressed(VARIANT_FALSE);
  m_pcRoster->ShowWindow(SW_HIDE);
  m_pcTreaty->ShowWindow(SW_SHOW);
  m_pcMessages->ShowWindow(SW_HIDE);
}
#else
// The empty functions of all files share one place.
void CAoA_Squad_mfc::OnDiplomacy() {}
#endif

// FUNCTION: AOA_2_8_0 0x405C60
void CAoA_Squad_mfc::OnMessages() {
  ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
  ISkinButtonPtr pTreaty = GetDlgItem(IDC_DIPLOMACY)->GetControlUnknown();
  pTreaty->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pRoster = GetDlgItem(IDC_ROSTERS)->GetControlUnknown();
  pRoster->raw_ApplySkin(pForm, NULL);
  pTreaty->put_Pressed(VARIANT_FALSE);
  pRoster->put_Pressed(VARIANT_FALSE);
  m_pcRoster->ShowWindow(SW_HIDE);
  m_pcTreaty->ShowWindow(SW_HIDE);
  m_pcMessages->ShowWindow(SW_SHOW);
}

// FUNCTION: AOA_2_8_0 0x405E30
void CAoA_Squad_mfc::OnLeaveSquad() {
  CString strSquad;
  CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
  pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
  if (MessageBox("Leave Current Squad, are you sure?", "warning",
                 MB_OKCANCEL) != IDCANCEL)
    m_pcSquadMgr->LeaveSquad(g_cLoginInfo.m_cName.Str(), strSquad);
}

// FUNCTION: AOA_2_8_0 0x405EF0
void CAoA_Squad_mfc::OnCreateSquad() {
  if (g_pcAOAStationDlg) g_pcAOAStationDlg->ShowSquadNameDlg();
}

// FUNCTION: AOA_2_8_0 0x405F00
void CAoA_Squad_mfc::OnRetireSquad() {
  CString strSquad;
  CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
  pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
  if (MessageBox("Retire squad, are you sure?", "warning", MB_OKCANCEL) !=
#if AOA_VERSION >= AOA_2_8_2
      IDCANCEL) {
#else
          IDCANCEL &&
      m_pcSquadMgr->FindSquad(strSquad)->GetLeader() == m_dwPlayerId) {
#endif
    m_pcSquadMgr->RetireSquad(strSquad);
  }
}
// TEMPLATE: AOA_2_8_0 0x405FD0
// ??C?$auto_ptr@VCAoA_SquadSearch_mfc@@@std@@QBEPAVCAoA_SquadSearch_mfc@@XZ
