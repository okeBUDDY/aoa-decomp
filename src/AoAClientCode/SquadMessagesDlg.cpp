// Third page of the Squads window (IDD 0xc0). The original file name is
// unknown.
#include "StdAfx.h"
#include "SquadMessagesDlg.h"
#pragma hdrstop
#include "Str.hpp"
#include "ClientComm.h"
#include "AoA_Notify.hpp"
#include "PlayerLoginInfo.hpp"

#define IDC_MESSAGES_REQUESTS 0x45a
#define IDC_MESSAGES_LIST     0x468
#define IDC_MESSAGES_PLAYERS  0x46e
#define IDC_MESSAGES_SQUADS   0x46f
#define IDC_MESSAGES_NAME     0x476
#define IDC_ACCEPT_REQUEST  0x44f
#define IDC_DENY_REQUEST    0x450
#define IDC_CLEAR_REQUESTS  0x451   // "Clear All"
#define IDC_DELETE_REQUESTS 0x453   // "Clear Selected"
#define IDC_INVITE          0x469
#define IDC_SOLICIT         0x46a
#define IDC_SEARCH          0x46d
#define IDC_SQUAD_INFO      0x553
#define SQUAD_NAME_LEN     0x20

// FUNCTION: AOA_2_8_0 0x405fe0
CSquadMessagesDlg::CSquadMessagesDlg(CWnd* pcParent)
    : CDialog(IDD_SQUAD_MESSAGES, pcParent)
{
}

// SYNTHETIC: AOA_2_8_0 0x406060
// ??_GCSquadMessagesDlg@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x406080
// ??1CSquadMessagesDlg@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x4060d0
// ?_GetBaseMessageMap@CSquadMessagesDlg@@KGPBUAFX_MSGMAP@@XZ
// FUNCTION: AOA_2_8_0 0x4060e0
// ?GetMessageMap@CSquadMessagesDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CSquadMessagesDlg, CDialog)
    ON_COMMAND(IDC_INVITE, OnInvite)
    ON_COMMAND(IDC_SOLICIT, OnSolicit)
    ON_COMMAND(IDC_SQUAD_INFO, OnSquadInfo)
    ON_COMMAND(IDC_SEARCH, OnSearch)
    ON_COMMAND(IDC_ACCEPT_REQUEST, OnAcceptRequest)
    ON_COMMAND(IDC_CLEAR_REQUESTS, OnClearRequests)
    ON_COMMAND(IDC_DENY_REQUEST, OnDenyRequest)
    ON_COMMAND(IDC_DELETE_REQUESTS, OnDeleteRequests)
    ON_WM_SHOWWINDOW()
END_MESSAGE_MAP()

void CSquadMessagesDlg::DoDataExchange(CDataExchange* pDX)     // folded into 0x4010f0
{
    CDialog::DoDataExchange(pDX);
}

void CSquadMessagesDlg::SetRank(int iRank)        // folded into 0x403270
{
    m_iRank = iRank;
}

void CSquadMessagesDlg::OnSquadInfo()
{
}

// FUNCTION: AOA_2_8_0 0x4060f0
// ?OnInitDialog@CSquadMessagesDlg@@UAEHXZ
BOOL CSquadMessagesDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    CListCtrl* pcList = (CListCtrl*)GetDlgItem(IDC_MESSAGES_LIST);
    pcList->SetTextBkColor(SQUADS_BACK_COLOR);
    pcList->SetBkColor(SQUADS_BACK_COLOR);
    pcList->SetTextColor(SQUADS_TEXT_COLOR);
    CListCtrl* pcRequests = (CListCtrl*)GetDlgItem(IDC_MESSAGES_REQUESTS);
    pcRequests->SetTextBkColor(SQUADS_BACK_COLOR);
    pcRequests->SetBkColor(SQUADS_BACK_COLOR);
    pcRequests->SetTextColor(SQUADS_TEXT_COLOR);
    g_pcAOAStationDlg->GetPlayerId();
    m_pcSquadMgr = g_pcAOAStationDlg->GetSquadMgr();
    m_pcSquadMgr->AddListener(this);
    g_pcComm->AddChatListener(this);

    HWND hList = GetDlgItem(IDC_MESSAGES_LIST)->m_hWnd;
    CButton* pcPlayers = (CButton*)GetDlgItem(IDC_MESSAGES_PLAYERS);
    CButton* pcSquads = (CButton*)GetDlgItem(IDC_MESSAGES_SQUADS);
    pcPlayers->SetCheck(1);
    pcSquads->SetCheck(0);
    LVCOLUMN sColumn;
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Player";
    sColumn.cx = 150;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn);

    hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
    LVCOLUMN sColumn2;
    sColumn2.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn2.pszText = "Message";
    sColumn2.cx = 400;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn2);

    CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
    for (unsigned int i = 0; i < cList.m_uCount; i++)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = cList.m_pacList[i].m_sId.m_dwId;
        CStr cText;
        cText = cList.m_pacList[i].m_cText;
        sItem.pszText = cText.GetBuffer();
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
    return TRUE;
}

// FUNCTION: AOA_2_8_0 0x4063c0
void CSquadMessagesDlg::OnInvite()
{
    if (((CButton*)GetDlgItem(IDC_MESSAGES_PLAYERS))->GetCheck())
    {
        HWND hList = GetDlgItem(IDC_MESSAGES_LIST)->m_hWnd;
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_IMAGE;
        int iItem = ::SendMessage(hList, LVM_GETSELECTIONMARK, 0, 0);
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        ::SendMessage(hList, LVM_GETITEM, 0, (LPARAM)&sItem);
        DWORD dwId = sItem.lParam;
        SNotifyKey cKey;
        if (dwId != -1 && g_pcComm->GetAOANotify()->GetFileRecord(&cKey, dwId))
        {
            CStr cHandle(cKey.m_cName);
            if (m_iRank == RANK_SQUAD_LEADER)
            {
                if (cHandle != g_cLoginInfo.m_cName)
                    m_pcSquadMgr->InviteToSquad(cHandle, m_strSquad);
            }
            else
                MessageBox("Only Squad Leaders may perform this function");
        }
    }
}

// FUNCTION: AOA_2_8_0 0x406570
void CSquadMessagesDlg::OnSolicit()
{
    if (((CButton*)GetDlgItem(IDC_MESSAGES_SQUADS))->GetCheck())
    {
        HWND hList = GetDlgItem(IDC_MESSAGES_LIST)->m_hWnd;
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_IMAGE;
        int iItem = ::SendMessage(hList, LVM_GETSELECTIONMARK, 0, 0);
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        ::SendMessage(hList, LVM_GETITEM, 0, (LPARAM)&sItem);
        DWORD dwId = sItem.lParam;
        if (dwId != -1)
        {
            CStr cHandle(g_cLoginInfo.m_cName);
            if (m_pcSquadMgr->FindSquadById(dwId))
                m_pcSquadMgr->SolicitInvitation(cHandle, m_pcSquadMgr->FindSquadById(dwId)->GetName());
        }
    }
}

// FUNCTION: AOA_2_8_0 0x406690
void CSquadMessagesDlg::OnSearch()
{
    CStr cName;
    char acName[128];
    GetDlgItemText(IDC_MESSAGES_NAME, acName, SQUAD_NAME_LEN);
    cName = acName;
    if (((CButton*)GetDlgItem(IDC_MESSAGES_PLAYERS))->GetCheck())
        m_pcSquadMgr->SearchPlayerName(cName);
    else
        m_pcSquadMgr->SearchSquadName(cName);
}

// FUNCTION: AOA_2_8_0 0x406760
// ?OnAcceptRequest@CSquadMessagesDlg@@QAEXXZ
void CSquadMessagesDlg::OnAcceptRequest()
{
    HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
    CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iItem = ::SendMessage(hList, LVM_GETSELECTIONMARK, 0, 0);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    ::SendMessage(hList, LVM_GETITEM, 0, (LPARAM)&sItem);
    DWORD dwId = sItem.lParam;
    for (unsigned int j = 0; j < cList.m_uCount; j++)
    {
        if (cList.m_pacList[j].m_sId.m_dwId == dwId)
        {
            switch (cList.m_pacList[j].m_sId.m_dwKind)
            {
            case REQUEST_NOTE:
                m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
                break;
            case REQUEST_INVITATION:
                m_pcSquadMgr->AcceptInvitation(g_cLoginInfo.m_cName.Str(), cList.m_pacList[j].GetFrom());
                m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
                break;
            case REQUEST_SOLICITATION:
                m_pcSquadMgr->AcceptSolicitation(cList.m_pacList[j].GetFrom(), cList.m_pacList[j].GetSquad());
                m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
                break;
            }
        }
    }
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    for (unsigned int i = 0; i < cList.m_uCount; i++)
    {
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
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: AOA_2_8_0 0x4069c0
void CSquadMessagesDlg::OnClearRequests()
{
    HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
    for (unsigned int i = 0; i < cList.m_uCount; i++)
        m_pcSquadMgr->RemoveRequest(cList.m_pacList[i].m_sId.m_dwId);
}

// FUNCTION: AOA_2_8_0 0x406a80
// ?OnDenyRequest@CSquadMessagesDlg@@QAEXXZ
void CSquadMessagesDlg::OnDenyRequest()
{
    HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
    CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iItem = ::SendMessage(hList, LVM_GETSELECTIONMARK, 0, 0);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    ::SendMessage(hList, LVM_GETITEM, 0, (LPARAM)&sItem);
    DWORD dwId = sItem.lParam;
    for (unsigned int j = 0; j < cList.m_uCount; j++)
    {
        if (cList.m_pacList[j].m_sId.m_dwId == dwId)
        {
            switch (cList.m_pacList[j].m_sId.m_dwKind)
            {
            case REQUEST_NOTE:
                m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
                break;
            case REQUEST_INVITATION:
                m_pcSquadMgr->DenyInvite(g_cLoginInfo.m_cName.Str(), cList.m_pacList[j].GetFrom());
                m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
                break;
            case REQUEST_SOLICITATION:
                m_pcSquadMgr->DenySolicitation(cList.m_pacList[j].GetFrom(), cList.m_pacList[j].GetSquad());
                m_pcSquadMgr->RemoveRequest(cList.m_pacList[j].m_sId.m_dwId);
                break;
            }
        }
    }
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    for (unsigned int i = 0; i < cList.m_uCount; i++)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = cList.m_pacList[i].m_sId.m_dwId;
        CStr cText;
        cText = cList.m_pacList[i].m_cText;
        sItem.pszText = cText.GetBuffer();
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: AOA_2_8_0 0x406cc0
// ?OnDeleteRequests@CSquadMessagesDlg@@QAEXXZ
void CSquadMessagesDlg::OnDeleteRequests()
{
    HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
    CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
    CVarArray<DWORD> cIds(true);
    int iItem = 0;
    if (!(::SendMessage(hList, LVM_GETITEMSTATE, 0, LVIS_SELECTED) & LVIS_SELECTED))
        iItem = ::SendMessage(hList, LVM_GETNEXTITEM, 0, LVNI_SELECTED);
    LVITEM sItem;
    while (iItem != -1)
    {
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        ::SendMessage(hList, LVM_GETITEM, 0, (LPARAM)&sItem);
        DWORD dwId = sItem.lParam;
        cIds.Add(dwId);
        iItem = ::SendMessage(hList, LVM_GETNEXTITEM, iItem, LVNI_SELECTED);
    }
    for (unsigned int j = 0; j < cIds.m_uCount; j++)
    {
        for (unsigned int k = 0; k < cList.m_uCount; k++)
        {
            if (cList.m_pacList[k].m_sId.m_dwId == cIds.m_pacList[j])
                m_pcSquadMgr->RemoveRequest(cList.m_pacList[k].m_sId.m_dwId);
        }
    }
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    for (unsigned int i = 0; i < cList.m_uCount; i++)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = cList.m_pacList[i].m_sId.m_dwId;
        CStr cText;
        cText = cList.m_pacList[i].m_cText;
        sItem.pszText = cText.GetBuffer();
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: AOA_2_8_0 0x406f50
void CSquadMessagesDlg::OnPlayersFound()
{
    CVarArray<SSquadListEntry> cList = m_pcSquadMgr->GetPlayerList();
    FillList(cList);
}

// FUNCTION: AOA_2_8_0 0x407010
// ?OnSquadsFound@CSquadMessagesDlg@@UAEXXZ
void CSquadMessagesDlg::OnSquadsFound()
{
    CVarArray<SSquadListEntry> cList = m_pcSquadMgr->GetSquadList();
    FillList(cList);
}

// FUNCTION: AOA_2_8_0 0x4070d0
void CSquadMessagesDlg::FillList(CVarArray<SSquadListEntry> cList)
{
    HWND hList = GetDlgItem(IDC_MESSAGES_LIST)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    LVITEM sItem;
    for (unsigned int i = 0; i < cList.m_uCount; i++)
    {
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = cList.m_pacList[i].m_dwId;
        sItem.pszText = (char*)(const char*)cList.m_pacList[i].m_cName;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
    if (cList.m_uCount == 0)
    {
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = 0;
        sItem.iSubItem = 0;
        sItem.lParam = -1;
        sItem.pszText = "No Matches";
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: AOA_2_8_0 0x407210
void CSquadMessagesDlg::SetSquad(CString strSquad)
{
    m_strSquad = strSquad;
}

// FUNCTION: AOA_2_8_0 0x407260
// ?OnRequestsChanged@CSquadMessagesDlg@@UAEXXZ
void CSquadMessagesDlg::OnRequestsChanged()
{
    HWND hList = GetDlgItem(IDC_MESSAGES_REQUESTS)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    CVarArray<SSquadRequestEntry> cList = m_pcSquadMgr->GetRequestList();
    for (unsigned int i = 0; i < cList.m_uCount; i++)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = cList.m_pacList[i].m_sId.m_dwId;
        CStr cText;
        cText = cList.m_pacList[i].m_cText;
        sItem.pszText = cText.GetBuffer();
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: AOA_2_8_0 0x4073b0
void CSquadMessagesDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CDialog::OnShowWindow(bShow, nStatus);
    ((CListCtrl*)GetDlgItem(IDC_MESSAGES_LIST))->DeleteAllItems();
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: AOA_2_8_0 0x403630
// ??1SSquadRequestEntry@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4073e0
// ??1?$CVarArray@USSquadRequestEntry@@@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x407420
// ?GetPlayerList@CSquadMgr@@QAE?AV?$CVarArray@USSquadListEntry@@@@XZ
// FUNCTION: AOA_2_8_0 0x407470
// ?GetRequestList@CSquadMgr@@QAE?AV?$CVarArray@USSquadRequestEntry@@@@XZ
