// The Squads window (template 0x84). The original file name is unknown.
#include "StdAfx.h"
#include "ActiveSkin.h"
#include "SquadsDlg.h"
#include "StationDlg.h"
#include "PlayerLoginInfo.hpp"
#include "AoA_Notify.hpp"
#include "ClientComm.h"

#define DISPID_BUTTON_CLICK 1
#define IDC_LEAVE_SQUAD     0x546
#define IDC_RETIRE_SQUAD    0x547
#define IDC_CREATE_SQUAD    0x548   // "New Squad"
#define IDC_PAGE_FRAME      0x549   // where the pages sit
#define IDC_ROSTERS         0x54a   // these three show a page each
#define IDC_DIPLOMACY       0x54b
#define IDC_MESSAGES        0x54c

// FUNCTION: AOA_2_8_0 0x404c10
CSquadsDlg::CSquadsDlg(CWnd* pcParent)
    : CDialog(IDD_STATION_SQUADS, pcParent),
      m_pcTreaty(new CSquadTreatyDlg(NULL)),
      m_pcRoster(new CSquadRosterDlg(NULL)),
      m_pcMessages(new CSquadMessagesDlg(NULL))
{
}

// CObject::operator delete (afx.inl), the out-of-line COMDAT the EH unwind
// funclets of the ctor call when a page's ctor throws.
// FUNCTION: AOA_2_8_0 0x404d20
// ??3CObject@@SGXPAX@Z

// SYNTHETIC: AOA_2_8_0 0x404d30
// ??_GCSquadsDlg@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x404d50
// ??1CSquadsDlg@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x404de0
// ?GetMessageMap@CSquadsDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CSquadsDlg, CDialog)
    ON_CBN_SELCHANGE(IDC_SQUAD_COMBO, OnSelChangeSquad)
    ON_WM_CLOSE()
END_MESSAGE_MAP()

void CSquadsDlg::DoDataExchange(CDataExchange* pDX)  // folded into 0x4010f0
{
    CDialog::DoDataExchange(pDX);
}

void CSquadsDlg::OnSquadChanged(struct SSquadData* psSquad)              // folded into 0x4010f0
{
}

// FUNCTION: AOA_2_8_0 0x404df0
BOOL CSquadsDlg::OnInitDialog()
{
    if (!g_pcAOAStationDlg)
        return FALSE;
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
    ISkinButtonPtr pMessages = GetDlgItem(IDC_MESSAGES)->GetControlUnknown();
    pMessages->raw_ApplySkin(pForm, NULL);

    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    pCombo->ResetContent();
    if (m_pdwSquads)
    {
        for (unsigned int i = 0; i < uCount; i++)
            pCombo->InsertString(i, m_pcSquadMgr->FindSquadById(m_pdwSquads[i])->GetName());
    }
    m_pcTreaty->Create(IDD_SQUAD_TREATY, this);
    m_pcRoster->Create(IDD_SQUAD_ROSTER, this);
    m_pcMessages->Create(IDD_SQUAD_MESSAGES, this);

    CRect rcPage;
    GetDlgItem(IDC_PAGE_FRAME)->GetWindowRect(&rcPage);
    ScreenToClient(&rcPage);
    m_pcTreaty->SetWindowPos(NULL, rcPage.left, rcPage.top, rcPage.right - rcPage.left,
                             rcPage.bottom - rcPage.top, SWP_NOZORDER);
    m_pcRoster->SetWindowPos(NULL, rcPage.left, rcPage.top, rcPage.right - rcPage.left,
                             rcPage.bottom - rcPage.top, SWP_NOZORDER);
    m_pcMessages->SetWindowPos(NULL, rcPage.left, rcPage.top, rcPage.right - rcPage.left,
                             rcPage.bottom - rcPage.top, SWP_NOZORDER);

    if (m_pdwSquads)
    {
        pCombo->SetCurSel(0);
        CString strSquad;
        pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
        int iRank = RANK_MEMBER;
        if (m_pcSquadMgr->FindSquad(strSquad)->GetLeader() == m_dwPlayerId)
            iRank = RANK_SQUAD_LEADER;
        else
        {
            SNotifyKey cKey;
            if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, m_dwPlayerId))
                iRank = cKey.m_bRank;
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
    return TRUE;
}

// FUNCTION: AOA_2_8_0 0x4054a0
void CSquadsDlg::OnActiveSquad(int iSquadId)
{
    unsigned int uCount;
    m_pdwSquads = g_pcAOAStationDlg->GetEligibleSquadList(&uCount);
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    pCombo->ResetContent();
    if (m_pdwSquads)
    {
        int iRank = RANK_MEMBER;
        CString strSquad;
        for (unsigned int i = 0; i < uCount; i++)
        {
            SSquadData* pSquad = m_pcSquadMgr->FindSquadById(m_pdwSquads[i]);
            if (pSquad)
            {
                int iIndex = pCombo->InsertString(i, pSquad->m_cName.Str());
                if (m_pdwSquads[i] == (DWORD)iSquadId)
                {
                    pCombo->SetCurSel(iIndex);
                    pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
                    m_pcRoster->ShowSquad(strSquad);
                    m_pcMessages->SetSquad(strSquad);
                    if (m_pcSquadMgr->FindSquad(strSquad)->GetLeader() == m_dwPlayerId)
                        iRank = RANK_SQUAD_LEADER;
                    else
                    {
                        SNotifyKey cKey;
                        if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, m_dwPlayerId))
                            iRank = cKey.m_bRank;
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

// FUNCTION: AOA_2_8_0 0x4056f0
void CSquadsDlg::OnSelChangeSquad()
{
    CString strSquad;
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
    g_pcComm->SendChangeMySquad("", strSquad);

    int iRank = RANK_MEMBER;
    if (m_pcSquadMgr->FindSquad(strSquad)->GetLeader() == m_dwPlayerId)
        iRank = RANK_SQUAD_LEADER;
    else
    {
        // GetFileRecord fills only the record's leading (key) fields.
        SNotifyKey cKey;
        if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, m_dwPlayerId))
            iRank = cKey.m_bRank;
    }

    m_pcTreaty->ShowSquad(strSquad);
    m_pcTreaty->SetRank(iRank);
    m_pcRoster->ShowSquad(strSquad);
    m_pcRoster->SetRank(iRank);
    m_pcMessages->SetRank(iRank);
    m_pcMessages->SetSquad(strSquad);
}

// FUNCTION: AOA_2_8_0 0x405880
void CSquadsDlg::OnClose()
{
    DestroyWindow();
    CDialog::OnClose();
}

// The three page buttons: show the page, and let the other two buttons up.
// FUNCTION: AOA_2_8_0 0x4058a0
// ?_GetBaseEventSinkMap@CSquadsDlg@@KGPBUAFX_EVENTSINKMAP@@XZ
// FUNCTION: AOA_2_8_0 0x4058b0
// ?GetEventSinkMap@CSquadsDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CSquadsDlg, CDialog)
    ON_EVENT(CSquadsDlg, IDC_ROSTERS, DISPID_BUTTON_CLICK, OnRosters, VTS_NONE)
    ON_EVENT(CSquadsDlg, IDC_DIPLOMACY, DISPID_BUTTON_CLICK, OnDiplomacy, VTS_NONE)
    ON_EVENT(CSquadsDlg, IDC_MESSAGES, DISPID_BUTTON_CLICK, OnMessages, VTS_NONE)
    ON_EVENT(CSquadsDlg, IDC_LEAVE_SQUAD, DISPID_BUTTON_CLICK, OnLeaveSquad, VTS_NONE)
    ON_EVENT(CSquadsDlg, IDC_CREATE_SQUAD, DISPID_BUTTON_CLICK, OnCreateSquad, VTS_NONE)
    ON_EVENT(CSquadsDlg, IDC_RETIRE_SQUAD, DISPID_BUTTON_CLICK, OnRetireSquad, VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x4058c0
void CSquadsDlg::OnRosters()
{
    ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
    ISkinButtonPtr pFirst = GetDlgItem(IDC_MESSAGES)->GetControlUnknown();
    pFirst->raw_ApplySkin(pForm, NULL);
    ISkinButtonPtr pSecond = GetDlgItem(IDC_DIPLOMACY)->GetControlUnknown();
    pSecond->raw_ApplySkin(pForm, NULL);
    pFirst->put_Pressed(0);
    pSecond->put_Pressed(0);
    m_pcRoster->ShowWindow(SW_SHOW);
    m_pcTreaty->ShowWindow(SW_HIDE);
    m_pcMessages->ShowWindow(SW_HIDE);
}

// FUNCTION: AOA_2_8_0 0x405a90
void CSquadsDlg::OnDiplomacy()
{
    ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
    ISkinButtonPtr pFirst = GetDlgItem(IDC_MESSAGES)->GetControlUnknown();
    pFirst->raw_ApplySkin(pForm, NULL);
    ISkinButtonPtr pSecond = GetDlgItem(IDC_ROSTERS)->GetControlUnknown();
    pSecond->raw_ApplySkin(pForm, NULL);
    pFirst->put_Pressed(0);
    pSecond->put_Pressed(0);
    m_pcRoster->ShowWindow(SW_HIDE);
    m_pcTreaty->ShowWindow(SW_SHOW);
    m_pcMessages->ShowWindow(SW_HIDE);
}

// FUNCTION: AOA_2_8_0 0x405c60
void CSquadsDlg::OnMessages()
{
    ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
    ISkinButtonPtr pFirst = GetDlgItem(IDC_DIPLOMACY)->GetControlUnknown();
    pFirst->raw_ApplySkin(pForm, NULL);
    ISkinButtonPtr pSecond = GetDlgItem(IDC_ROSTERS)->GetControlUnknown();
    pSecond->raw_ApplySkin(pForm, NULL);
    pFirst->put_Pressed(0);
    pSecond->put_Pressed(0);
    m_pcRoster->ShowWindow(SW_HIDE);
    m_pcTreaty->ShowWindow(SW_HIDE);
    m_pcMessages->ShowWindow(SW_SHOW);
}

// FUNCTION: AOA_2_8_0 0x405e30
void CSquadsDlg::OnLeaveSquad()
{
    CString strSquad;
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
    if (MessageBox("Leave Current Squad, are you sure?", "warning", MB_OKCANCEL) != IDCANCEL)
        m_pcSquadMgr->LeaveSquad(g_cLoginInfo.m_cName.Str(), strSquad);
}

// FUNCTION: AOA_2_8_0 0x405ef0
void CSquadsDlg::OnCreateSquad()
{
    if (g_pcAOAStationDlg)
        g_pcAOAStationDlg->ShowSquadNameDlg();
}

// FUNCTION: AOA_2_8_0 0x405f00
void CSquadsDlg::OnRetireSquad()
{
    CString strSquad;
    CComboBox* pCombo = (CComboBox*)GetDlgItem(IDC_SQUAD_COMBO);
    pCombo->GetLBText(pCombo->GetCurSel(), strSquad);
    if (MessageBox("Retire squad, are you sure?", "warning", MB_OKCANCEL) != IDCANCEL &&
        m_pcSquadMgr->FindSquad(strSquad)->GetLeader() == m_dwPlayerId)
    {
        m_pcSquadMgr->RetireSquad(strSquad);
    }
}
// TEMPLATE: AOA_2_8_0 0x405fd0
// ??C?$auto_ptr@VCSquadMessagesDlg@@@std@@QBEPAVCSquadMessagesDlg@@XZ
