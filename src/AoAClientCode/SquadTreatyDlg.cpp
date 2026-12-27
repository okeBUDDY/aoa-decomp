// Squad treaties page of the Squads window (IDD 0xba). The original file
// name is unknown.
#include "StdAfx.h"
#include "ActiveSkin.h"
#include "SquadTreatyDlg.h"
#include "Str.hpp"
#include "ClientComm.h"
#pragma hdrstop

#define IDC_TREATY_FIND_NAME   0x476
#define IDC_TREATY_SQUAD_LIST  0x49b   // the squads found
#define IDC_TREATY_WITH_LIST   0x4fd   // active treaties
#define IDC_TREATY_TO_LIST     0x4fe   // treaties we have proposed
#define IDC_TREATY_FROM_LIST   0x4ff   // treaties offered to us
// Skin controls, named by their captions.
#define IDC_PROPOSED_PANEL     0x516   // "Treaties you have proposed"
#define IDC_OFFERED_PANEL      0x517   // "Treaties offered to you"
#define IDC_TREATY_FIND        0x53d
#define IDC_SQUADS_PANEL       0x53e
#define IDC_ACTIVE_PANEL       0x53f   // "Active Pacts and Declarations"
#define IDC_DECLARE_WAR        0x540
#define IDC_NON_AGGRESSION     0x541
#define IDC_NEUTRALITY         0x542
#define IDC_PARTNERSHIP        0x543   // "Strategic Partner"
#define IDC_ALLIANCE           0x544
#define IDC_BREAK_TREATY       0x545   // "Break"
#define IDC_REFUSE_TREATY      0x546   // beside "YES", without a caption
#define IDC_ACCEPT_TREATY      0x547   // "YES"
#define TREATY_EDIT_LEN     0x20
#define DISPID_BUTTON_CLICK 1
#define DISPID_EVENT_6      6
#define TREATY_NAME_LEN     60
#define IDR_TREATY_PROPOSE_MENU     0xbc
#define IDR_TREATY_CANCEL_MENU  0xbd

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

// Context menu commands. The original has the numbers of "Non-Aggression" and
// "Neutrality Pact" the wrong way round, here and in the two buttons.
#define ID_DECLARE_WAR     40014
#define ID_PROPOSE_NON_AGGRESSION     40015
#define ID_PROPOSE_NEUTRALITY     40016
#define ID_PROPOSE_PARTNERSHIP     40017
#define ID_PROPOSE_ALLIANCE     40018
#define ID_SQUAD_DETAILS    40019
#define ID_CANCEL_TREATY     40020

// FUNCTION: AOA_2_8_0 0x401000
CSquadTreatyDlg::CSquadTreatyDlg(CWnd* pcParent)
    : CDialog(IDD_SQUAD_TREATY, pcParent)
{
}

// SYNTHETIC: AOA_2_8_0 0x401080
// ??_GCSquadTreatyDlg@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4010a0
// ??1CSquadTreatyDlg@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x4010f0
// ?DoDataExchange@CSquadTreatyDlg@@UAEXPAVCDataExchange@@@Z
// The linker keeps this copy for every dialog whose override only calls
// CDialog's (empty, inline) DoDataExchange.
void CSquadTreatyDlg::DoDataExchange(CDataExchange* pDX)
{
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
BOOL CSquadTreatyDlg::OnInitDialog()
{
    CDialog::OnInitDialog();
    ISkinFormPtr pForm = GetDlgItem(IDC_SQUADS_SKIN)->GetControlUnknown();
    ISkinPanelPtr pSquadsPanel = GetDlgItem(IDC_SQUADS_PANEL)->GetControlUnknown();
    pSquadsPanel->raw_ApplySkin(pForm, NULL);
    ISkinPanelPtr pActivePanel = GetDlgItem(IDC_ACTIVE_PANEL)->GetControlUnknown();
    pActivePanel->raw_ApplySkin(pForm, NULL);
    ISkinPanelPtr pProposedPanel = GetDlgItem(IDC_PROPOSED_PANEL)->GetControlUnknown();
    pProposedPanel->raw_ApplySkin(pForm, NULL);
    ISkinPanelPtr pOfferedPanel = GetDlgItem(IDC_OFFERED_PANEL)->GetControlUnknown();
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
    ISkinButtonPtr pNonAggression = GetDlgItem(IDC_NON_AGGRESSION)->GetControlUnknown();
    pNonAggression->raw_ApplySkin(pForm, NULL);
    ISkinButtonPtr pNeutrality = GetDlgItem(IDC_NEUTRALITY)->GetControlUnknown();
    pNeutrality->raw_ApplySkin(pForm, NULL);
    ISkinButtonPtr pPartnership = GetDlgItem(IDC_PARTNERSHIP)->GetControlUnknown();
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
    sColumn.cx = 95;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn);
    sColumn.pszText = "Treaty";
    sColumn.cx = 95;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 1, (LPARAM)&sColumn);
    hList = GetDlgItem(IDC_TREATY_TO_LIST)->m_hWnd;
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "To";
    sColumn.cx = 95;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn);
    sColumn.pszText = "Treaty";
    sColumn.cx = 95;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 1, (LPARAM)&sColumn);
    hList = GetDlgItem(IDC_TREATY_FROM_LIST)->m_hWnd;
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "From";
    sColumn.cx = 95;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn);
    sColumn.pszText = "Treaty";
    sColumn.cx = 95;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 1, (LPARAM)&sColumn);
    hList = GetDlgItem(IDC_TREATY_SQUAD_LIST)->m_hWnd;
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Squad";
    sColumn.cx = 145;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn);

    OnContextMenu(this, CPoint(100, 100));
    return TRUE;
}

// FUNCTION: AOA_2_8_0 0x401ad0
void CSquadTreatyDlg::OnTreatyProposed(CVarArray<struct STreaty>* pcList, bool bNotify)
{
    if (bNotify)
        MessageBox("Treaty has been proposed");
    m_pcSquadMgr->RequestTreatiesWith(m_strSquad);
    m_pcSquadMgr->RequestTreatiesTo(m_strSquad);
    m_pcSquadMgr->RequestTreatiesFrom(m_strSquad);
}

// FUNCTION: AOA_2_8_0 0x401b20
// ?OnTreatyAccepted@CSquadTreatyDlg@@UAEXPAV?$CVarArray@USTreaty@@@@_N@Z
void CSquadTreatyDlg::OnTreatyAccepted(CVarArray<struct STreaty>* pcList, bool bNotify)
{
    if (bNotify)
        MessageBox("Treaty will be accepted");
}

// FUNCTION: AOA_2_8_0 0x401b40
// ?OnTreatyCanceled@CSquadTreatyDlg@@UAEXPAV?$CVarArray@USTreaty@@@@_N@Z
void CSquadTreatyDlg::OnTreatyCanceled(CVarArray<struct STreaty>* pcList, bool bNotify)
{
    if (bNotify)
        MessageBox("Treaty was canceled");
}

// FUNCTION: AOA_2_8_0 0x401b60
void CSquadTreatyDlg::OnTreatiesTo(CVarArray<STreaty>* pcList)
{
    HWND hList = GetDlgItem(IDC_TREATY_TO_LIST)->m_hWnd;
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

// FUNCTION: AOA_2_8_0 0x401cd0
void CSquadTreatyDlg::OnTreatiesFrom(CVarArray<STreaty>* pcList)
{
    HWND hList = GetDlgItem(IDC_TREATY_FROM_LIST)->m_hWnd;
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

// FUNCTION: AOA_2_8_0 0x401e40
void CSquadTreatyDlg::OnTreatiesWith(CVarArray<STreaty>* pcList)
{
    HWND hList = GetDlgItem(IDC_TREATY_WITH_LIST)->m_hWnd;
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

// FUNCTION: AOA_2_8_0 0x401fb0
// ?GetEventSinkMap@CSquadTreatyDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CSquadTreatyDlg, CDialog)
    ON_EVENT(CSquadTreatyDlg, IDC_TREATY_FIND, DISPID_BUTTON_CLICK, OnFind, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, IDC_SQUADS_SKIN, DISPID_EVENT_6, OnSkinEvent, VTS_DISPATCH VTS_I4 VTS_I2 VTS_I2)
    ON_EVENT(CSquadTreatyDlg, IDC_ACCEPT_TREATY, DISPID_BUTTON_CLICK, OnAcceptTreaty, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, IDC_BREAK_TREATY, DISPID_BUTTON_CLICK, OnBreakTreaty, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, IDC_ALLIANCE, DISPID_BUTTON_CLICK, OnAlliance, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, IDC_NEUTRALITY, DISPID_BUTTON_CLICK, OnNeutrality, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, IDC_NON_AGGRESSION, DISPID_BUTTON_CLICK, OnNonAggression, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, IDC_PARTNERSHIP, DISPID_BUTTON_CLICK, OnPartnership, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, IDC_REFUSE_TREATY, DISPID_BUTTON_CLICK, OnRefuseTreaty, VTS_NONE)
    ON_EVENT(CSquadTreatyDlg, IDC_DECLARE_WAR, DISPID_BUTTON_CLICK, OnDeclareWar, VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x401fc0
void CSquadTreatyDlg::OnFind()
{
    CStr cName;
    char acName[128];
    GetDlgItemText(IDC_TREATY_FIND_NAME, acName, TREATY_EDIT_LEN);
    cName = acName;
    m_pcSquadMgr->SearchSquadName(cName);
}

// FUNCTION: AOA_2_8_0 0x402060
void CSquadTreatyDlg::OnSkinEvent(LPDISPATCH pItem, long lArg, short sArg1, short sArg2)
{
}

// FUNCTION: AOA_2_8_0 0x402070
// ?OnSquadsFound@CSquadTreatyDlg@@UAEXXZ
void CSquadTreatyDlg::OnSquadsFound()
{
    CVarArray<SSquadListEntry> cList = m_pcSquadMgr->GetSquadList();
    FillSquadList(cList);
}

// FUNCTION: AOA_2_8_0 0x402130
// ?FillSquadList@CSquadTreatyDlg@@QAEXV?$CVarArray@USSquadListEntry@@@@@Z
void CSquadTreatyDlg::FillSquadList(CVarArray<SSquadListEntry> cList)
{
    HWND hList = GetDlgItem(IDC_TREATY_SQUAD_LIST)->m_hWnd;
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

// FUNCTION: AOA_2_8_0 0x402270
void CSquadTreatyDlg::OnContextMenu(CWnd* pWnd, CPoint pos)
{
    if (pWnd == GetDlgItem(IDC_TREATY_SQUAD_LIST))
    {
        HMENU hMenu = ::LoadMenu(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_TREATY_PROPOSE_MENU));
        ::GetCursorPos(&pos);
        ::TrackPopupMenu(::GetSubMenu(hMenu, 0), TPM_RETURNCMD | TPM_RIGHTBUTTON,
                         pos.x, pos.y, 0, pWnd->m_hWnd, NULL);
        ::DestroyMenu(hMenu);
    }
    else if (pWnd == GetDlgItem(IDC_TREATY_WITH_LIST))
    {
        HMENU hMenu = ::LoadMenu(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_TREATY_CANCEL_MENU));
        ::GetCursorPos(&pos);
        ::TrackPopupMenu(::GetSubMenu(hMenu, 0), TPM_RETURNCMD | TPM_RIGHTBUTTON,
                         pos.x, pos.y, 0, pWnd->m_hWnd, NULL);
        ::DestroyMenu(hMenu);
    }
}

// FUNCTION: AOA_2_8_0 0x402320
void CSquadTreatyDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
    CDialog::OnShowWindow(bShow, nStatus);
    ((CListCtrl*)GetDlgItem(IDC_TREATY_SQUAD_LIST))->DeleteAllItems();
}

// FUNCTION: AOA_2_8_0 0x402350
void CSquadTreatyDlg::OnMenuCancelTreaty()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_WITH_LIST);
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
        m_pcSquadMgr->CancelTreaty(m_strSquad, acSquad, iType);
}

// FUNCTION: AOA_2_8_0 0x402540
void CSquadTreatyDlg::OnMenuDeclareWar()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_WAR);
}

// FUNCTION: AOA_2_8_0 0x4025d0
void CSquadTreatyDlg::OnMenuNeutrality()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_NON_AGGRESSION);
}

// FUNCTION: AOA_2_8_0 0x402660
void CSquadTreatyDlg::OnMenuNonAggression()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_NEUTRALITY);
}

// FUNCTION: AOA_2_8_0 0x4026f0
void CSquadTreatyDlg::OnMenuPartnership()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_STRATEGIC_PARTNER);
}

// FUNCTION: AOA_2_8_0 0x402780
void CSquadTreatyDlg::OnMenuAlliance()
{
    CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
    m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_ALLIANCE);
}

// FUNCTION: AOA_2_8_0 0x402810
void CSquadTreatyDlg::OnSquadDetails()
{
    MessageBox("Detailed Squad information is unavailable at this time", "Squad Details");
}

// FUNCTION: AOA_2_8_0 0x402830
BOOL CSquadTreatyDlg::OnCommand(WPARAM wParam, LPARAM lParam)
{
    return CDialog::OnCommand(wParam, lParam);
}

// FUNCTION: AOA_2_8_0 0x402850
void CSquadTreatyDlg::OnAcceptTreaty()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_FROM_LIST);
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
            m_pcSquadMgr->AcceptTreaty(m_strSquad, acSquad, iType);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: AOA_2_8_0 0x402a60
void CSquadTreatyDlg::OnBreakTreaty()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_WITH_LIST);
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
            m_pcSquadMgr->CancelTreaty(m_strSquad, acSquad, iType);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: AOA_2_8_0 0x402c70
void CSquadTreatyDlg::OnAlliance()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
        m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_ALLIANCE);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: AOA_2_8_0 0x402d10
void CSquadTreatyDlg::OnNeutrality()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
        m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_NON_AGGRESSION);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: AOA_2_8_0 0x402db0
void CSquadTreatyDlg::OnNonAggression()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
        m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_NEUTRALITY);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: AOA_2_8_0 0x402e50
void CSquadTreatyDlg::OnPartnership()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
        m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_STRATEGIC_PARTNER);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: AOA_2_8_0 0x402ef0
// ?OnRefuseTreaty@CSquadTreatyDlg@@QAEXXZ
void CSquadTreatyDlg::OnRefuseTreaty()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_FROM_LIST);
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
            m_pcSquadMgr->CancelTreaty(m_strSquad, acSquad, iType);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: AOA_2_8_0 0x403100
void CSquadTreatyDlg::OnDeclareWar()
{
    if (m_iRank == RANK_SQUAD_LEADER)
    {
        CWnd* pList = GetDlgItem(IDC_TREATY_SQUAD_LIST);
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
        m_pcSquadMgr->ProposeTreaty(m_strSquad, acName, TREATY_WAR);
    }
    else
        MessageBox("Only Squad Leaders may perform this function");
}

// FUNCTION: AOA_2_8_0 0x4031a0
void CSquadTreatyDlg::ShowSquad(CString strSquad)
{
    HWND hList = GetDlgItem(IDC_TREATY_TO_LIST)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    hList = GetDlgItem(IDC_TREATY_FROM_LIST)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    hList = GetDlgItem(IDC_TREATY_WITH_LIST)->m_hWnd;
    ::SendMessage(hList, LVM_DELETEALLITEMS, 0, 0);
    m_strSquad = strSquad;
    m_pcSquadMgr->RequestTreatiesWith(m_strSquad);
    m_pcSquadMgr->RequestTreatiesTo(m_strSquad);
    m_pcSquadMgr->RequestTreatiesFrom(m_strSquad);
}

// FUNCTION: AOA_2_8_0 0x403270
void CSquadTreatyDlg::SetRank(int iRank)
{
    m_iRank = iRank;
}

// Out-of-line copies of inline code from this obj:
// FUNCTION: AOA_2_8_0 0x4038b0
// ?GetSquadList@CSquadMgr@@QAE?AV?$CVarArray@USSquadListEntry@@@@XZ
// TEMPLATE: AOA_2_8_0 0x403730
// ?_QueryInterface@?$_com_ptr_t@V?$_com_IIID@UISkinPanel@@$1?_GUID_53fa8d46_2cdd_11d3_9dd0_d3cd4078982a@@3U__s_GUID@@A@@@@AAEJABQAUIUnknown@@@Z
// FUNCTION: AOA_2_8_0 0x403870
// ?OnRequestDone@IChatListener@@UAEXU?$SIDQueueNode@USStationRequest@@@@@Z
