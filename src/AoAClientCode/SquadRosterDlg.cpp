// Squad roster dialog (IDD 0xbc). The original file name is unknown.
#include "StdAfx.h"
#include "ActiveSkin.h"
#include "SquadRosterDlg.h"
#include "ClientComm.h"
#include "AoA_Notify.hpp"

#define DISPID_BUTTON_CLICK 1
// Skin controls, named by their captions.
#define IDC_INFO_PANEL          0x550
#define IDC_LIST_PANEL          0x551
#define IDC_KICK                0x552
#define IDC_SUSPEND             0x553
#define IDC_MAKE_MEMBER         0x554
#define IDC_MAKE_FLIGHT_LEADER  0x555
#define IDC_MAKE_DEPUTY         0x556
#define IDC_MAKE_EXECUTIVE      0x557
#define IDC_TRANSFER_LEADER     0x558   // "Transfer Wingleader Status"
#define ROSTER_HANDLE_LEN   60

// FUNCTION: AOA_2_8_0 0x403d30
CSquadRosterDlg::CSquadRosterDlg(CWnd* pcParent)
    : CDialog(IDD_SQUAD_ROSTER, pcParent)
{
}

void CSquadRosterDlg::DoDataExchange(CDataExchange* pDX)
{
}

// SYNTHETIC: AOA_2_8_0 0x403db0
// ??_GCSquadRosterDlg@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x403dd0
// ??1CSquadRosterDlg@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x403e20
// ?GetMessageMap@CSquadRosterDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CSquadRosterDlg, CDialog)
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x403e30
void CSquadRosterDlg::ShowSquad(CString strSquad)
{
    CVarArray<DWORD> cMembers(true);
    HWND hList = GetDlgItem(IDC_ROSTER_LIST)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    m_strSquad = strSquad;
    DWORD dwSquad = m_pcSquadMgr->FindSquad(strSquad)->GetId();
    cMembers = m_pcSquadMgr->FindSquadById(dwSquad)->GetMembers();

    CStr cRank;
    for (unsigned int i = 0; i < cMembers.m_uCount; i++)
    {
        SNotifyKey cKey;
        if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, cMembers.m_pacList[i]))
        {
            CStr cHandle(cKey.m_cName);
            DWORD dwId = cKey.m_dwId;
            if (dwId == m_pcSquadMgr->FindSquad(m_strSquad)->GetLeader())
                cRank = "Squad Leader";
            else
                cRank = GetRankName(cKey.m_bRank);

            LVITEM sItem;
            memset(&sItem, 0, sizeof(sItem));
            sItem.mask = LVIF_TEXT | LVIF_PARAM;
            sItem.iItem = i;
            sItem.iSubItem = 0;
            sItem.lParam = cMembers.m_pacList[i];
            sItem.pszText = cHandle.GetBuffer();
            ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
            ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);

            sItem.mask = LVIF_TEXT;
            sItem.iItem = i;
            sItem.iSubItem = 1;
            sItem.pszText = cRank.GetBuffer();
            ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
            ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
        }
        else
        {
            g_pcComm->SendRequestNotifyDetails(cMembers.m_pacList[i]);
            g_cLog.Printf("CAOAStationDlg::ShowRosterWindow Did not find [%d]> %ld, requesting",
                          i, cMembers.m_pacList[i]);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4041a0
BOOL CSquadRosterDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    m_pcSquadMgr = g_pcAOAStationDlg->GetSquadMgr();
    m_pcSquadMgr->AddListener(this);
    g_pcComm->AddChatListener(this);

    HWND hList = GetDlgItem(IDC_ROSTER_LIST)->m_hWnd;
    LVCOLUMN sColumn;
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Handle";
    sColumn.cx = 80;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn);
    sColumn.pszText = "Rank";
    sColumn.cx = 130;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 1, (LPARAM)&sColumn);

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
    ISkinButtonPtr pFlightLeader = GetDlgItem(IDC_MAKE_FLIGHT_LEADER)->GetControlUnknown();
    pFlightLeader->raw_ApplySkin(pForm, NULL);
    ISkinButtonPtr pDeputy = GetDlgItem(IDC_MAKE_DEPUTY)->GetControlUnknown();
    pDeputy->raw_ApplySkin(pForm, NULL);
    ISkinButtonPtr pExecutive = GetDlgItem(IDC_MAKE_EXECUTIVE)->GetControlUnknown();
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
// ?GetEventSinkMap@CSquadRosterDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CSquadRosterDlg, CDialog)
    ON_EVENT(CSquadRosterDlg, IDC_KICK, DISPID_BUTTON_CLICK, OnKick, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, IDC_MAKE_DEPUTY, DISPID_BUTTON_CLICK, OnMakeDeputy, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, IDC_MAKE_EXECUTIVE, DISPID_BUTTON_CLICK, OnMakeExecutive, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, IDC_MAKE_FLIGHT_LEADER, DISPID_BUTTON_CLICK, OnMakeFlightLeader, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, IDC_MAKE_MEMBER, DISPID_BUTTON_CLICK, OnMakeMember, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, IDC_SUSPEND, DISPID_BUTTON_CLICK, OnSuspend, VTS_NONE)
    ON_EVENT(CSquadRosterDlg, IDC_TRANSFER_LEADER, DISPID_BUTTON_CLICK, OnTransferLeader, VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x404780
void CSquadRosterDlg::OnKick()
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

// FUNCTION: AOA_2_8_0 0x404810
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

// FUNCTION: AOA_2_8_0 0x4048a0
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

// FUNCTION: AOA_2_8_0 0x404930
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

// FUNCTION: AOA_2_8_0 0x4049c0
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

// FUNCTION: AOA_2_8_0 0x404a50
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

// FUNCTION: AOA_2_8_0 0x404af0
void CSquadRosterDlg::OnTransferLeader()
{
    m_iRank = RANK_SQUAD_LEADER;
}

// FUNCTION: AOA_2_8_0 0x404b00
void CSquadRosterDlg::SetRank(int iRank)
{
    // The original ignores the argument.
    m_iRank = RANK_SQUAD_LEADER;
}

// FUNCTION: AOA_2_8_0 0x404b10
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
