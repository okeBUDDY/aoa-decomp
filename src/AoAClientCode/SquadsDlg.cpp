// The Squads window (template 0x84). The original file name is unknown.
// clang-format off: functions change places otherwise (docs/pch.md)
#include "StdAfx.h"
// clang-format on
#include "SquadsDlg.h"
#include "ActiveSkin.h"
#include "AoA_Notify.hpp"
#include "ClientComm.h"
#include "PlayerLoginInfo.hpp"
#include "StationDlg.h"

#define DISPID_BUTTON_CLICK 1
#define IDC_LEAVE_SQUAD 0x546
#define IDC_RETIRE_SQUAD 0x547
#define IDC_CREATE_SQUAD 0x548  // "New Squad"
#define IDC_PAGE_FRAME 0x549    // where the pages sit
#define IDC_ROSTERS 0x54A       // these three show a page each
#define IDC_DIPLOMACY 0x54B
#define IDC_SQUAD_MESSAGES 0x54C

// FUNCTION: AOA_2_8_0 0x404C10
CSquadsDlg::CSquadsDlg(CWnd* pcParent)
    : CDialog(IDD_STATION_SQUADS, pcParent),
      m_pcTreaty(new CSquadTreatyDlg(NULL)),
      m_pcRoster(new CSquadRosterDlg(NULL)),
      m_pcMessages(new CSquadMessagesDlg(NULL)) {
#if AOA_VERSION >= AOA_2_8_2
  m_bShowRoster = false;
  m_bSquadGone = false;
#endif
}

// CObject::operator delete (afx.inl), the out-of-line COMDAT the EH unwind
// funclets of the ctor call when a page's ctor throws.
// FUNCTION: AOA_2_8_0 0x404D20
// ??3CObject@@SGXPAX@Z

// SYNTHETIC: AOA_2_8_0 0x404D30
// ??_GCSquadsDlg@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x404D50
// ??1CSquadsDlg@@UAE@XZ
#if AOA_VERSION >= AOA_2_9_2
CSquadsDlg::~CSquadsDlg() {}
#endif

// FUNCTION: AOA_2_8_0 0x404DE0
// ?GetMessageMap@CSquadsDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CSquadsDlg, CDialog)
ON_CBN_SELCHANGE(IDC_SQUAD_COMBO, OnSelChangeSquad)
ON_WM_CLOSE()
END_MESSAGE_MAP()

void CSquadsDlg::DoDataExchange(CDataExchange* pDX)  // folded into 0x4010F0
{
  CDialog::DoDataExchange(pDX);
}

void CSquadsDlg::OnSquadChanged(
    struct SSquadData* psSquad)  // folded into 0x4010F0
{}

// FUNCTION: AOA_2_8_0 0x404DF0
BOOL CSquadsDlg::OnInitDialog() {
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
    m_pcRoster->SetRank(iRank);
    m_pcRoster->ShowSquad(strSquad);
    m_pcTreaty->SetRank(iRank);
    m_pcTreaty->ShowSquad(strSquad);
    m_pcMessages->SetRank(iRank);
    m_pcMessages->SetSquad(strSquad);
    m_pcRoster->ShowWindow(SW_HIDE);
    m_pcTreaty->ShowWindow(SW_HIDE);
    m_pcMessages->ShowWindow(SW_SHOW);
  }
#endif
  return TRUE;
}

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_9_2 0x4060D0
// ?OnSquadListArrived@CSquadsDlg@@UAEXIPAUSSquadListRecord@@@Z
// FUNCTION: AOA_2_8_2 0x405470
void CSquadsDlg::OnSquadListArrived(unsigned int uCount,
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
    m_pcRoster->SetRank(iRank);
    m_pcTreaty->SetRank(iRank);
    m_pcMessages->SetRank(iRank);
  }
}

// FUNCTION: AOA_2_9_2 0x4062A0
// ?OnRosterArrived@CSquadsDlg@@UAEXPAUSSquadRosterHeader@@PAUSSquadRosterRecord@@I@Z
// FUNCTION: AOA_2_8_2 0x4056A0
void CSquadsDlg::OnRosterArrived(SSquadRosterHeader* psSquad,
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
        m_pcRoster->SetRank(psMembers[i].m_cRank);
        m_pcTreaty->SetRank(psMembers[i].m_cRank);
        m_pcMessages->SetRank(psMembers[i].m_cRank);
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
// ?OnSquadDlgDone@CSquadsDlg@@UAEXXZ
// FUNCTION: AOA_2_8_2 0x405820
void CSquadsDlg::OnSquadDlgDone() {
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
}

// FUNCTION: AOA_2_9_2 0x406440
// ?OnSquadLeft@CSquadsDlg@@UAEXXZ
// FUNCTION: AOA_2_8_2 0x405840
void CSquadsDlg::OnSquadLeft() {
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  m_bSquadGone = true;
}

void CSquadsDlg::OnSquadDisbanded()  // folded into 0x405840
{
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  m_bSquadGone = true;
}

// FUNCTION: AOA_2_8_2 0x405860
// ?OnInviteAccepted@CSquadsDlg@@UAEXXZ
// FUNCTION: AOA_2_9_2 0x406460
// ?OnInviteAccepted@CSquadsDlg@@UAEXXZ
void CSquadsDlg::OnInviteAccepted() {
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_SQUAD_MESSAGES, NULL);
  char acSquad[NAME_LEN + 1] = "";
  GetDlgItemText(IDC_SQUAD_COMBO, acSquad, NAME_LEN);
  g_pcComm->SendGetSquadRoster(acSquad);
}

void CSquadsDlg::OnSolicitationAccepted()  // folded into 0x405860
{
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_OWN_SQUADS, NULL);
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_SQUAD_MESSAGES, NULL);
  char acSquad[NAME_LEN + 1] = "";
  GetDlgItemText(IDC_SQUAD_COMBO, acSquad, NAME_LEN);
  g_pcComm->SendGetSquadRoster(acSquad);
}
#else
// FUNCTION: AOA_2_8_0 0x4054A0
void CSquadsDlg::OnActiveSquad(int iSquadId) {
  unsigned int uCount;
  m_pdwSquads = g_pcAOAStationDlg->GetEligibleSquadList(&uCount);
  CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
  pCombo->ResetContent();
  if (m_pdwSquads) {
    int iRank = RANK_MEMBER;
    CString strSquad;
    for (unsigned int i = 0u; i < uCount; i++) {
      SSquadData* pSquad = m_pcSquadMgr->FindSquadById(m_pdwSquads[i]);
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
    m_pcRoster->SetRank(iRank);
    m_pcTreaty->SetRank(iRank);
    m_pcTreaty->ShowSquad(strSquad);
    m_pcMessages->SetRank(iRank);
    m_pcRoster->ShowWindow(SW_HIDE);
    m_pcTreaty->ShowWindow(SW_HIDE);
    m_pcMessages->ShowWindow(SW_SHOW);
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x4056F0
void CSquadsDlg::OnSelChangeSquad() {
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
  m_pcTreaty->SetRank(iRank);
  m_pcRoster->ShowSquad(strSquad);
  m_pcRoster->SetRank(iRank);
  m_pcMessages->SetRank(iRank);
  m_pcMessages->SetSquad(strSquad);
#endif
}

// FUNCTION: AOA_2_8_0 0x405880
void CSquadsDlg::OnClose() {
#if AOA_VERSION >= AOA_2_9_2
  m_pcSquadMgr->RemoveListener(this);
  g_pcComm->RemoveChatListener(this);
#endif
  DestroyWindow();
  CDialog::OnClose();
}

// The three page buttons: show the page, and let the other two buttons up.
// FUNCTION: AOA_2_8_0 0x4058A0
// ?_GetBaseEventSinkMap@CSquadsDlg@@KGPBUAFX_EVENTSINKMAP@@XZ
// FUNCTION: AOA_2_8_0 0x4058B0
// ?GetEventSinkMap@CSquadsDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CSquadsDlg, CDialog)
ON_EVENT(CSquadsDlg, IDC_ROSTERS, DISPID_BUTTON_CLICK, OnRosters, VTS_NONE)
ON_EVENT(CSquadsDlg, IDC_DIPLOMACY, DISPID_BUTTON_CLICK, OnDiplomacy, VTS_NONE)
ON_EVENT(CSquadsDlg, IDC_SQUAD_MESSAGES, DISPID_BUTTON_CLICK, OnMessages,
         VTS_NONE)
ON_EVENT(CSquadsDlg, IDC_LEAVE_SQUAD, DISPID_BUTTON_CLICK, OnLeaveSquad,
         VTS_NONE)
ON_EVENT(CSquadsDlg, IDC_CREATE_SQUAD, DISPID_BUTTON_CLICK, OnCreateSquad,
         VTS_NONE)
ON_EVENT(CSquadsDlg, IDC_RETIRE_SQUAD, DISPID_BUTTON_CLICK, OnRetireSquad,
         VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x4058C0
void CSquadsDlg::OnRosters() {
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
void CSquadsDlg::OnDiplomacy() {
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
void CSquadsDlg::OnDiplomacy() {}
#endif

// FUNCTION: AOA_2_8_0 0x405C60
void CSquadsDlg::OnMessages() {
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
void CSquadsDlg::OnLeaveSquad() {
  CString strSquad;
  CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
  pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
  if (MessageBox("Leave Current Squad, are you sure?", "warning",
                 MB_OKCANCEL) != IDCANCEL)
    m_pcSquadMgr->LeaveSquad(g_cLoginInfo.m_cName.Str(), strSquad);
}

// FUNCTION: AOA_2_8_0 0x405EF0
void CSquadsDlg::OnCreateSquad() {
  if (g_pcAOAStationDlg) g_pcAOAStationDlg->ShowSquadNameDlg();
}

// FUNCTION: AOA_2_8_0 0x405F00
void CSquadsDlg::OnRetireSquad() {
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
// ??C?$auto_ptr@VCSquadMessagesDlg@@@std@@QBEPAVCSquadMessagesDlg@@XZ
