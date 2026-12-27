#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\OCNameSearch.cpp"
// D:\dv\aoa\src\AoAClientCode\OCNameSearch.cpp: the name search dialog the
// Outerchange bank page opens.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"
#include "OCNameSearch.hpp"

#define IDC_OC_NAME         0x473
#define IDC_OC_SEARCH       0x443
#define IDC_OC_RESULTS      0x49b
#define IDC_OC_SQUADS       0x49d       // radio buttons
#define IDC_OC_PLAYERS      0x49f

// GLOBAL: AOA_2_8_0 0x5e3838
static COCNameSearch* s_pNameSearch;

BOOL CALLBACK NameSearchDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// FUNCTION: AOA_2_8_0 0x475270
// ??0COCNameSearch@@QAE@XZ
COCNameSearch::COCNameSearch()
{
    m_hWnd = NULL;
}

// FUNCTION: AOA_2_8_0 0x475280
// ??1COCNameSearch@@QAE@XZ
COCNameSearch::~COCNameSearch()
{
    m_hWnd = NULL;
}

// FUNCTION: AOA_2_8_0 0x475290
// ?Create@COCNameSearch@@QAEXPAUHINSTANCE__@@PAUHWND__@@H@Z
void COCNameSearch::Create(HINSTANCE hInstance, HWND hParent, int iArg)
{
    s_pNameSearch = this;
    m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                          MAKEINTRESOURCE(IDD_OC_NAME_SEARCH), hParent, NameSearchDlgProc);
}

// FUNCTION: AOA_2_8_0 0x4752d0
// ?SquadEvent7@COCNameSearch@@UAEXXZ
void COCNameSearch::SquadEvent7()
{
    CVarArray<SSquadListEntry> cList = g_pcWorld->GetListenerList()->GetSquadList();
    ShowResults(cList);
}

// FUNCTION: AOA_2_8_0 0x475390
// ?OnSearch@COCNameSearch@@QAEXXZ
void COCNameSearch::OnSearch()
{
    char acName[128];
    CStr cName;
    GetDlgItemText(m_hWnd, IDC_OC_NAME, acName, 32);
    cName.Set(acName);
    if (SendMessage(GetDlgItem(m_hWnd, IDC_OC_SQUADS), BM_GETCHECK, 0, 0) == BST_CHECKED)
        g_pcWorld->GetListenerList()->SearchSquadName(cName.m_pcStr);
    else
        g_pcWorld->GetListenerList()->SearchPlayerName(cName.m_pcStr);
}

// FUNCTION: AOA_2_8_0 0x475470
// ?SquadEvent6@COCNameSearch@@UAEXXZ
void COCNameSearch::SquadEvent6()
{
    CVarArray<SSquadListEntry> cList = g_pcWorld->GetListenerList()->GetPlayerList();
    ShowResults(cList);
}

// FUNCTION: AOA_2_8_0 0x475530
// ?ShowResults@COCNameSearch@@QAEXV?$CVarArray@USSquadListEntry@@@@@Z
void COCNameSearch::ShowResults(CVarArray<SSquadListEntry> cList)
{
    LVITEM sItem;
    ListView_DeleteAllItems(m_hResultsListWnd);
    for (unsigned int i = 0; i < cList.m_uCount; i++)
    {
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = cList.m_pacList[i].m_dwId;
        sItem.pszText = (char*)(const char*)cList.m_pacList[i].m_cName;
        ListView_InsertItem(m_hResultsListWnd, &sItem);
        ListView_SetItem(m_hResultsListWnd, &sItem);
    }
    if (cList.GetCount() == 0)
    {
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = 0;
        sItem.iSubItem = 0;
        sItem.lParam = -1;
        sItem.pszText = "No Matches";
        ListView_InsertItem(m_hResultsListWnd, &sItem);
        ListView_SetItem(m_hResultsListWnd, &sItem);
    }
    return;             // the explicit return is what gives the original its EH frame
}

// FUNCTION: AOA_2_8_0 0x475670
// ?OnInitDialog@COCNameSearch@@QAEXPAUHWND__@@@Z
void COCNameSearch::OnInitDialog(HWND hWnd)
{
    m_hWnd = hWnd;
    g_pcWorld->GetListenerList()->AddListener(this);
    SendMessage(GetDlgItem(m_hWnd, IDC_OC_SQUADS), BM_SETCHECK, BST_CHECKED, 0);
    SendMessage(GetDlgItem(m_hWnd, IDC_OC_PLAYERS), BM_SETCHECK, BST_UNCHECKED, 0);
    m_hResultsListWnd = GetDlgItem(m_hWnd, IDC_OC_RESULTS);
#line 177
    AOA_ASSERT(m_hResultsListWnd);
    LVCOLUMN sColumn;
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Name";
    sColumn.cx = 350;
    ListView_InsertColumn(m_hResultsListWnd, 0, &sColumn);
}

// FUNCTION: AOA_2_8_0 0x475740
// ?NameSearchDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK NameSearchDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_NOTIFY:
        return TRUE;
    case WM_INITDIALOG:
        if (s_pNameSearch != NULL)
            s_pNameSearch->OnInitDialog(hWnd);
        return FALSE;
    case WM_CLOSE:
        return FALSE;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hWnd, 1);
        return FALSE;
    case WM_COMMAND:
        if (wId == IDCLOSE && wNotify == 0)
        {
            if (s_pNameSearch != NULL)
                CloseWindow(hWnd);
        }
        else if (wId == IDC_OC_SEARCH && wNotify == 0)
        {
            if (s_pNameSearch != NULL)
                s_pNameSearch->OnSearch();
        }
        return FALSE;
    }
    return FALSE;
}

// Compiled from headers in this file:
// TEMPLATE: AOA_2_8_0 0x403290
// ?Remove@?$CVarArray@USSquadListEntry@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4033c0
// ?Add@?$CVarArray@USSquadListEntry@@@@QAEIIPBUSSquadListEntry@@@Z

// Folded with 0x47ab80 in the exe.
void COCNameSearch::Show()
{
    if (m_hWnd)
        ShowWindow(m_hWnd, SW_SHOW);
}
