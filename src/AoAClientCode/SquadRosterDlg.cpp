// Squad roster dialog (IDD 0xbc). The original file name is unknown.
#include "StdAfx.h"
#include "SquadRosterDlg.h"

#define DISPID_BUTTON_CLICK 1
#define ROSTER_HANDLE_LEN   60

// FUNCTION: 0x403d30
CSquadRosterDlg::CSquadRosterDlg(CWnd* pcParent)
    : CDialog(IDD_SQUAD_ROSTER, pcParent)
{
}

// FUNCTION: 0x403db0 ??_GCSquadRosterDlg@@UAEPAXI@Z
// FUNCTION: 0x403dd0 ??1CSquadRosterDlg@@UAE@XZ

// FUNCTION: 0x403e20 ?GetMessageMap@CSquadRosterDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CSquadRosterDlg, CDialog)
END_MESSAGE_MAP()

// FUNCTION: 0x404770 ?GetEventSinkMap@CSquadRosterDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CSquadRosterDlg, CDialog)
    ON_EVENT(CSquadRosterDlg, 0x552, DISPID_BUTTON_CLICK, OnExpel, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, 0x556, DISPID_BUTTON_CLICK, OnMakeDeputy, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, 0x557, DISPID_BUTTON_CLICK, OnMakeExecutive, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, 0x555, DISPID_BUTTON_CLICK, OnMakeFlightLeader, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, 0x554, DISPID_BUTTON_CLICK, OnMakeMember, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, 0x553, DISPID_BUTTON_CLICK, OnSuspend, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, 0x558, DISPID_BUTTON_CLICK, OnClick558, VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: 0x404780
void CSquadRosterDlg::OnExpel()
{
    CWnd* pList = GetDlgItem(IDC_ROSTER_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETSELECTIONMARK, 0, 0);
    LVITEM sItem;
    char acHandle[ROSTER_HANDLE_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = ROSTER_HANDLE_LEN;
    sItem.pszText = acHandle;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        m_pcSquadMgr->ExpelMember(acHandle, m_strSquad);
    }
}

// FUNCTION: 0x404810
void CSquadRosterDlg::OnMakeDeputy()
{
    CWnd* pList = GetDlgItem(IDC_ROSTER_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETSELECTIONMARK, 0, 0);
    LVITEM sItem;
    char acHandle[ROSTER_HANDLE_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = ROSTER_HANDLE_LEN;
    sItem.pszText = acHandle;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    if (m_iRank >= RANK_EXECUTIVE_OFFICER)
    {
        m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_DEPUTY);
    }
}

// FUNCTION: 0x4048a0
void CSquadRosterDlg::OnMakeExecutive()
{
    CWnd* pList = GetDlgItem(IDC_ROSTER_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETSELECTIONMARK, 0, 0);
    LVITEM sItem;
    char acHandle[ROSTER_HANDLE_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = ROSTER_HANDLE_LEN;
    sItem.pszText = acHandle;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_EXECUTIVE_OFFICER);
    }
}

// FUNCTION: 0x404930
void CSquadRosterDlg::OnMakeFlightLeader()
{
    CWnd* pList = GetDlgItem(IDC_ROSTER_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETSELECTIONMARK, 0, 0);
    LVITEM sItem;
    char acHandle[ROSTER_HANDLE_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = ROSTER_HANDLE_LEN;
    sItem.pszText = acHandle;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    if (m_iRank >= RANK_EXECUTIVE_OFFICER)
    {
        m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_FLIGHT_LEADER);
    }
}

// FUNCTION: 0x4049c0
void CSquadRosterDlg::OnMakeMember()
{
    CWnd* pList = GetDlgItem(IDC_ROSTER_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETSELECTIONMARK, 0, 0);
    LVITEM sItem;
    char acHandle[ROSTER_HANDLE_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = ROSTER_HANDLE_LEN;
    sItem.pszText = acHandle;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    if (m_iRank >= RANK_EXECUTIVE_OFFICER)
    {
        m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_MEMBER);
    }
}

// FUNCTION: 0x404a50
void CSquadRosterDlg::OnSuspend()
{
    CWnd* pList = GetDlgItem(IDC_ROSTER_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETSELECTIONMARK, 0, 0);
    LVITEM sItem;
    char acHandle[ROSTER_HANDLE_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = ROSTER_HANDLE_LEN;
    sItem.pszText = acHandle;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    if (m_iRank >= RANK_EXECUTIVE_OFFICER)
    {
        MessageBox(acHandle);
        m_pcSquadMgr->SetMemberRank(acHandle, m_strSquad, RANK_SUSPENDED);
    }
}

// FUNCTION: 0x404af0
void CSquadRosterDlg::OnClick558()
{
    m_iRank = RANK_SQUAD_LEADER;
}

// FUNCTION: 0x404b00
void CSquadRosterDlg::SetRank(int iRank)
{
    // The original ignores the argument.
    m_iRank = RANK_SQUAD_LEADER;
}

// FUNCTION: 0x404b10
CStr CSquadRosterDlg::GetRankName(BYTE bRank)
{
    switch (bRank)
    {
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
        return CStr("Unknown Rank");
    }
}
