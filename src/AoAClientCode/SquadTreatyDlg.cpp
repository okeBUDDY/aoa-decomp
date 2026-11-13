// Squad treaties page of the Squads window (IDD 0xba). The original file
// name is unknown.
#include "StdAfx.h"
#include "StationChildB.h"
#include "../UtilCode/Str.hpp"
#include "ClientComm.h"

#define IDC_TREATY_LIST     0x49b
#define IDC_TREATY_SQUADS   0x4fd   // squads and their treaty type
#define IDC_TREATY_LIST2    0x4ff
#define IDC_TREATY_LIST3    0x4fe
#define IDC_TREATY_NAME     0x476
#define TREATY_EDIT_LEN     0x20
#define DISPID_BUTTON_CLICK 1
#define DISPID_EVENT_6      6
#define TREATY_NAME_LEN     60
#define IDR_TREATY_MENU     0xbc
#define IDR_TREATY_SQUADS_MENU  0xbd

// Treaty types, as the server numbers them.
enum
{
    TREATY_NONE = 0,
    TREATY_WAR,
    TREATY_NON_AGGRESSION,
    TREATY_NEUTRALITY,
    TREATY_STRATEGIC_PARTNER,
    TREATY_ALLIANCE,
};

// Context menu commands.
#define ID_TREATY_40014     40014
#define ID_TREATY_40015     40015
#define ID_TREATY_40016     40016
#define ID_TREATY_40017     40017
#define ID_TREATY_40018     40018
#define ID_SQUAD_DETAILS    40019
#define ID_TREATY_40020     40020

// FUNCTION: 0x401000
CSquadTreatyDlg::CSquadTreatyDlg(CWnd* pcParent)
    : CDialog(IDD_SQUAD_TREATY, pcParent)
{
}

// FUNCTION: 0x401080 ??_GCSquadTreatyDlg@@UAEPAXI@Z
// FUNCTION: 0x4010a0 ??1CSquadTreatyDlg@@UAE@XZ

// FUNCTION: 0x4010f0 ?DoDataExchange@CSquadTreatyDlg@@UAEXPAVCDataExchange@@@Z
// The linker keeps this copy for every dialog whose override only calls
// CDialog's (empty, inline) DoDataExchange.
void CSquadTreatyDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialog::DoDataExchange(pDX);
}

// FUNCTION: 0x401100 ?GetMessageMap@CSquadTreatyDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CSquadTreatyDlg, CDialog)
    ON_WM_CONTEXTMENU()
    ON_WM_SHOWWINDOW()
    ON_COMMAND(ID_TREATY_40020, OnMenu40020)
    ON_COMMAND(ID_TREATY_40014, OnMenu40014)
    ON_COMMAND(ID_TREATY_40016, OnMenu40016)
    ON_COMMAND(ID_TREATY_40015, OnMenu40015)
    ON_COMMAND(ID_TREATY_40017, OnMenu40017)
    ON_COMMAND(ID_TREATY_40018, OnMenu40018)
    ON_COMMAND(ID_SQUAD_DETAILS, OnSquadDetails)
END_MESSAGE_MAP()

// FUNCTION: 0x401fb0 ?GetEventSinkMap@CSquadTreatyDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CSquadTreatyDlg, CDialog)
    ON_EVENT(CSquadTreatyDlg, 0x53d, DISPID_BUTTON_CLICK, OnClick53d, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, 0x504, DISPID_EVENT_6, OnEvent504, VTS_DISPATCH VTS_I4 VTS_I2 VTS_I2)
    ON_EVENT(CSquadTreatyDlg, 0x547, DISPID_BUTTON_CLICK, OnClick547, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, 0x545, DISPID_BUTTON_CLICK, OnClick545, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, 0x544, DISPID_BUTTON_CLICK, OnClick544, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, 0x542, DISPID_BUTTON_CLICK, OnClick542, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, 0x541, DISPID_BUTTON_CLICK, OnClick541, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, 0x543, DISPID_BUTTON_CLICK, OnClick543, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, 0x546, DISPID_BUTTON_CLICK, OnClick546, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, 0x540, DISPID_BUTTON_CLICK, OnClick540, VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: 0x401fc0
void CSquadTreatyDlg::OnClick53d()
{
    CStr cName;
    char acName[128];
    GetDlgItemText(IDC_TREATY_NAME, acName, TREATY_EDIT_LEN);
    cName = acName;
    m_pcSquadMgr->SearchSquadName(cName);
}

// FUNCTION: 0x402060
void CSquadTreatyDlg::OnEvent504(LPDISPATCH pItem, long lArg, short sArg1, short sArg2)
{
}

// FUNCTION: 0x401ad0
void CSquadTreatyDlg::OnTreatyProposed(int iArg, bool bNotify)
{
    if (bNotify)
        MessageBox("Treaty has been proposed");
    m_pcSquadMgr->RequestTreatiesWith(m_strSquad);
    m_pcSquadMgr->RequestTreatiesTo(m_strSquad);
    m_pcSquadMgr->RequestTreatiesFrom(m_strSquad);
}

// FUNCTION: 0x401b20
void CSquadTreatyDlg::OnTreatyAccepted(int iArg, bool bNotify)
{
    if (bNotify)
        MessageBox("Treaty will be accepted");
}

// FUNCTION: 0x401b40
void CSquadTreatyDlg::OnTreatyCanceled(int iArg, bool bNotify)
{
    if (bNotify)
        MessageBox("Treaty was canceled");
}

// FUNCTION: 0x402070 ?SquadEvent7@CSquadTreatyDlg@@UAEXXZ
// Near-miss: the original calls CVarArray::Remove(-1, -1) (0x403290) out of
// line in the by-value copy for FillSquadList; ours inlines it.
void CSquadTreatyDlg::SquadEvent7()
{
    CVarArray<SSquadListEntry> cList = m_pcSquadMgr->GetSquadList();
    FillSquadList(cList);
}

// FUNCTION: 0x402130
void CSquadTreatyDlg::FillSquadList(CVarArray<SSquadListEntry> cList)
{
    HWND hList = GetDlgItem(IDC_TREATY_LIST)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    LVITEM sItem;
    // Near-miss: the original keeps the entry pointer in ebp and reloads
    // SendMessage's address inside the loop.
    SSquadListEntry* pEntry = cList.m_pacList;
    for (unsigned int i = 0; i < cList.m_uCount; i++, pEntry++)
    {
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = pEntry->m_dwId;
        sItem.pszText = pEntry->m_cName.m_pcStr;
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

// FUNCTION: 0x401b60
void CSquadTreatyDlg::OnTreatiesTo(CVarArray<STreaty>* pcList)
{
    HWND hList = GetDlgItem(IDC_TREATY_LIST3)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    for (unsigned int i = 0; i < pcList->m_uCount; i++)
    {
        LVITEM sItem;
        char acSquad[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        char* pcKind;
        switch (pcList->m_pacList[i].m_iKind)
        {
        case TREATY_WAR:                pcKind = "War"; break;
        case TREATY_NON_AGGRESSION:     pcKind = "Non-Aggression"; break;
        case TREATY_NEUTRALITY:         pcKind = "Neutrality Pact"; break;
        case TREATY_STRATEGIC_PARTNER:  pcKind = "Strategic Partner"; break;
        case TREATY_ALLIANCE:           pcKind = "Alliance"; break;
        default:                        pcKind = ""; break;
        }
        sItem.pszText = pcKind;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);

        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 1;
        strcpy(acSquad, pcList->m_pacList[i].m_cOtherSquad.Str());
        sItem.pszText = acSquad;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: 0x401cd0
void CSquadTreatyDlg::OnTreatiesFrom(CVarArray<STreaty>* pcList)
{
    HWND hList = GetDlgItem(IDC_TREATY_LIST2)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    for (unsigned int i = 0; i < pcList->m_uCount; i++)
    {
        LVITEM sItem;
        char acSquad[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        char* pcKind;
        switch (pcList->m_pacList[i].m_iKind)
        {
        case TREATY_WAR:                pcKind = "War"; break;
        case TREATY_NON_AGGRESSION:     pcKind = "Non-Aggression"; break;
        case TREATY_NEUTRALITY:         pcKind = "Neutrality Pact"; break;
        case TREATY_STRATEGIC_PARTNER:  pcKind = "Strategic Partner"; break;
        case TREATY_ALLIANCE:           pcKind = "Alliance"; break;
        default:                        pcKind = ""; break;
        }
        sItem.pszText = pcKind;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);

        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 1;
        strcpy(acSquad, pcList->m_pacList[i].m_cOtherSquad.Str());
        sItem.pszText = acSquad;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: 0x401e40
void CSquadTreatyDlg::OnTreatiesWith(CVarArray<STreaty>* pcList)
{
    HWND hList = GetDlgItem(IDC_TREATY_SQUADS)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    for (unsigned int i = 0; i < pcList->m_uCount; i++)
    {
        LVITEM sItem;
        char acSquad[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        char* pcKind;
        switch (pcList->m_pacList[i].m_iKind)
        {
        case TREATY_WAR:                pcKind = "War"; break;
        case TREATY_NON_AGGRESSION:     pcKind = "Non-Aggression"; break;
        case TREATY_NEUTRALITY:         pcKind = "Neutrality Pact"; break;
        case TREATY_STRATEGIC_PARTNER:  pcKind = "Strategic Partner"; break;
        case TREATY_ALLIANCE:           pcKind = "Alliance"; break;
        default:                        pcKind = ""; break;
        }
        sItem.pszText = pcKind;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);

        sItem.mask = LVIF_TEXT;
        sItem.iItem = i;
        sItem.iSubItem = 1;
        strcpy(acSquad, pcList->m_pacList[i].m_cOtherSquad.Str());
        sItem.pszText = acSquad;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: 0x402830
BOOL CSquadTreatyDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
    return CDialog::OnCommand(wParam, lParam);
}

// FUNCTION: 0x402270
void CSquadTreatyDlg::OnContextMenu(CWnd* pWnd, CPoint pos)
{
    if (pWnd == GetDlgItem(IDC_TREATY_LIST))
    {
        HMENU hMenu = ::LoadMenu(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_TREATY_MENU));
        ::GetCursorPos(&pos);
        ::TrackPopupMenu(::GetSubMenu(hMenu, 0), TPM_RETURNCMD | TPM_RIGHTBUTTON,
                         pos.x, pos.y, 0, pWnd->m_hWnd, NULL);
        ::DestroyMenu(hMenu);
    }
    else if (pWnd == GetDlgItem(IDC_TREATY_SQUADS))
    {
        HMENU hMenu = ::LoadMenu(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_TREATY_SQUADS_MENU));
        ::GetCursorPos(&pos);
        ::TrackPopupMenu(::GetSubMenu(hMenu, 0), TPM_RETURNCMD | TPM_RIGHTBUTTON,
                         pos.x, pos.y, 0, pWnd->m_hWnd, NULL);
        ::DestroyMenu(hMenu);
    }
}

// FUNCTION: 0x402320
void CSquadTreatyDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CDialog::OnShowWindow(bShow, nStatus);
    ((CListCtrl*)GetDlgItem(IDC_TREATY_LIST))->DeleteAllItems();
}

// FUNCTION: 0x402350
void CSquadTreatyDlg::OnMenu40020()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_SQUADS);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    LVITEM sItem;
    char acType[TREATY_NAME_LEN];
    char acSquad[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acType;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);

    int iType;
    if (!strcmp(acType, "War"))
        iType = TREATY_WAR;
    else if (!strcmp(acType, "Non-Aggression"))
        iType = TREATY_NON_AGGRESSION;
    else if (!strcmp(acType, "Neutrality Pact"))
        iType = TREATY_NEUTRALITY;
    else if (!strcmp(acType, "Strategic Partner"))
        iType = TREATY_STRATEGIC_PARTNER;
    else
        iType = strcmp(acType, "Alliance") ? TREATY_NONE : TREATY_ALLIANCE;

    sItem.iSubItem = 1;
    sItem.pszText = acSquad;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    if (iType)
        m_pcSquadMgr->ProposeTreaty(m_strSquad, acSquad, iType);
}

// FUNCTION: 0x402540
void CSquadTreatyDlg::OnMenu40014()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    m_pcSquadMgr->TreatyAction(m_strSquad, acName, 1);
}

// FUNCTION: 0x4025d0
void CSquadTreatyDlg::OnMenu40016()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    m_pcSquadMgr->TreatyAction(m_strSquad, acName, 2);
}

// FUNCTION: 0x402660
void CSquadTreatyDlg::OnMenu40015()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    m_pcSquadMgr->TreatyAction(m_strSquad, acName, 3);
}

// FUNCTION: 0x4026f0
void CSquadTreatyDlg::OnMenu40017()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    m_pcSquadMgr->TreatyAction(m_strSquad, acName, 4);
}

// FUNCTION: 0x402780
void CSquadTreatyDlg::OnMenu40018()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
    int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
    LVITEM sItem;
    char acName[TREATY_NAME_LEN];
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.cchTextMax = TREATY_NAME_LEN;
    sItem.pszText = acName;
    ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    m_pcSquadMgr->TreatyAction(m_strSquad, acName, 5);
}

// FUNCTION: 0x402850
void CSquadTreatyDlg::OnClick547()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_LIST2);
        int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        LVITEM sItem;
        char acType[TREATY_NAME_LEN];
        char acSquad[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        sItem.cchTextMax = TREATY_NAME_LEN;
        sItem.pszText = acType;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);

        int iType;
        if (!strcmp(acType, "War"))
            iType = TREATY_WAR;
        else if (!strcmp(acType, "Non-Aggression"))
            iType = TREATY_NON_AGGRESSION;
        else if (!strcmp(acType, "Neutrality Pact"))
            iType = TREATY_NEUTRALITY;
        else if (!strcmp(acType, "Strategic Partner"))
            iType = TREATY_STRATEGIC_PARTNER;
        else
            iType = strcmp(acType, "Alliance") ? TREATY_NONE : TREATY_ALLIANCE;

        sItem.iSubItem = 1;
        sItem.pszText = acSquad;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
        if (iType)
            m_pcSquadMgr->TreatyReply(m_strSquad, acSquad, iType);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: 0x402a60
void CSquadTreatyDlg::OnClick545()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_SQUADS);
        int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        LVITEM sItem;
        char acType[TREATY_NAME_LEN];
        char acSquad[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        sItem.cchTextMax = TREATY_NAME_LEN;
        sItem.pszText = acType;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);

        int iType;
        if (!strcmp(acType, "War"))
            iType = TREATY_WAR;
        else if (!strcmp(acType, "Non-Aggression"))
            iType = TREATY_NON_AGGRESSION;
        else if (!strcmp(acType, "Neutrality Pact"))
            iType = TREATY_NEUTRALITY;
        else if (!strcmp(acType, "Strategic Partner"))
            iType = TREATY_STRATEGIC_PARTNER;
        else
            iType = strcmp(acType, "Alliance") ? TREATY_NONE : TREATY_ALLIANCE;

        sItem.iSubItem = 1;
        sItem.pszText = acSquad;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
        if (iType)
            m_pcSquadMgr->ProposeTreaty(m_strSquad, acSquad, iType);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: 0x402c70
void CSquadTreatyDlg::OnClick544()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
        int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        LVITEM sItem;
        char acName[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        sItem.cchTextMax = TREATY_NAME_LEN;
        sItem.pszText = acName;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
        m_pcSquadMgr->TreatyAction(m_strSquad, acName, 5);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: 0x402d10
void CSquadTreatyDlg::OnClick542()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
        int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        LVITEM sItem;
        char acName[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        sItem.cchTextMax = TREATY_NAME_LEN;
        sItem.pszText = acName;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
        m_pcSquadMgr->TreatyAction(m_strSquad, acName, 2);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: 0x402db0
void CSquadTreatyDlg::OnClick541()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
        int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        LVITEM sItem;
        char acName[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        sItem.cchTextMax = TREATY_NAME_LEN;
        sItem.pszText = acName;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
        m_pcSquadMgr->TreatyAction(m_strSquad, acName, 3);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: 0x402e50
void CSquadTreatyDlg::OnClick543()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
        int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        LVITEM sItem;
        char acName[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        sItem.cchTextMax = TREATY_NAME_LEN;
        sItem.pszText = acName;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
        m_pcSquadMgr->TreatyAction(m_strSquad, acName, 4);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: 0x402ef0
void CSquadTreatyDlg::OnClick546()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_LIST2);
        int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        LVITEM sItem;
        char acType[TREATY_NAME_LEN];
        char acSquad[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        sItem.cchTextMax = TREATY_NAME_LEN;
        sItem.pszText = acType;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);

        int iType;
        if (!strcmp(acType, "War"))
            iType = TREATY_WAR;
        else if (!strcmp(acType, "Non-Aggression"))
            iType = TREATY_NON_AGGRESSION;
        else if (!strcmp(acType, "Neutrality Pact"))
            iType = TREATY_NEUTRALITY;
        else if (!strcmp(acType, "Strategic Partner"))
            iType = TREATY_STRATEGIC_PARTNER;
        else
            iType = strcmp(acType, "Alliance") ? TREATY_NONE : TREATY_ALLIANCE;

        sItem.iSubItem = 1;
        sItem.pszText = acSquad;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
        if (iType)
            m_pcSquadMgr->ProposeTreaty(m_strSquad, acSquad, iType);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: 0x4031a0
void CSquadTreatyDlg::ShowSquad(CString strSquad)
{
    HWND hList = GetDlgItem(IDC_TREATY_LIST3)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    hList = GetDlgItem(IDC_TREATY_LIST2)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    hList = GetDlgItem(IDC_TREATY_SQUADS)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    m_strSquad = strSquad;
    m_pcSquadMgr->RequestTreatiesWith(m_strSquad);
    m_pcSquadMgr->RequestTreatiesTo(m_strSquad);
    m_pcSquadMgr->RequestTreatiesFrom(m_strSquad);
}

// FUNCTION: 0x403270
void CSquadTreatyDlg::SetRank(int iRank)
{
    m_iRank = iRank;
}

// FUNCTION: 0x403100
void CSquadTreatyDlg::OnClick540()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_LIST);
        int iItem = ::SendMessage(pList->m_hWnd, LVM_GETNEXTITEM, (WPARAM)-1, LVNI_SELECTED);
        LVITEM sItem;
        char acName[TREATY_NAME_LEN];
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        sItem.cchTextMax = TREATY_NAME_LEN;
        sItem.pszText = acName;
        ::SendMessage(pList->m_hWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
        m_pcSquadMgr->TreatyAction(m_strSquad, acName, 1);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: 0x402810
void CSquadTreatyDlg::OnSquadDetails()
{
    MessageBox("Detailed Squad information is unavailable at this time", "Squad Details");
}
