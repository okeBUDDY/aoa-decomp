#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\OCNameSearch.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\OCNameSearch.cpp"
#endif
// D:\dv\aoa\src\AoAClientCode\OCNameSearch.cpp: the name search dialog the
// Outerchange bank page opens.

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
#include "Str.hpp"
#include "WinTypes.hpp"

#include <windowsx.h>
#include "AoAGame.h"
#include "OCNameSearch.hpp"
#include "TerrainNames.hpp"

#define IDC_OC_NAME 0x473
#define IDC_OC_SEARCH 0x443
#define IDC_OC_RESULTS 0x49B
#define IDC_OC_SQUADS 0x49D  // radio buttons
#define IDC_OC_PLAYERS 0x49F
#define RESULT_COLUMN_WIDTH 350

// GLOBAL: AOA_2_8_0 0x5E3838
static COCNameSearch* s_pNameSearch;

BOOL CALLBACK NameSearchDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam);

// FUNCTION: AOA_2_8_0 0x475270
// ??0COCNameSearch@@QAE@XZ
COCNameSearch::COCNameSearch() { m_hWnd = NULL; }

// FUNCTION: AOA_2_8_0 0x475280
// ??1COCNameSearch@@QAE@XZ
COCNameSearch::~COCNameSearch() { m_hWnd = NULL; }

// FUNCTION: AOA_2_8_0 0x475290
// ?Create@COCNameSearch@@QAEXPAUHINSTANCE__@@PAUHWND__@@H@Z
void COCNameSearch::Create(HINSTANCE hInstance, HWND hParent, int iUnused) {
  s_pNameSearch = this;
  m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                        MAKEINTRESOURCE(IDD_OC_NAME_SEARCH), hParent,
                        NameSearchDlgProc);
}

// FUNCTION: AOA_2_8_0 0x4752D0
// ?OnSquadsFound@COCNameSearch@@UAEXXZ
void COCNameSearch::OnSquadsFound() {
  CVarArray<SSquadListEntry> cList = g_pcWorld->GetSquadMgr()->GetFoundSquads();
  ShowResults(cList);
}

// FUNCTION: AOA_2_8_0 0x475390
// ?OnSearch@COCNameSearch@@QAEXXZ
void COCNameSearch::OnSearch() {
  char acName[LINE_LEN];
  CStr cName;
  GetDlgItemText(m_hWnd, IDC_OC_NAME, acName, NAME_LEN);
  cName.Set(acName);
  if (Button_GetCheck(GetDlgItem(m_hWnd, IDC_OC_SQUADS)) == BST_CHECKED)
    g_pcWorld->GetSquadMgr()->SearchSquadName(cName.m_pcStr);
  else
    g_pcWorld->GetSquadMgr()->SearchPlayerName(cName.m_pcStr);
}

// FUNCTION: AOA_2_8_0 0x475470
// ?OnPlayersFound@COCNameSearch@@UAEXXZ
void COCNameSearch::OnPlayersFound() {
  CVarArray<SSquadListEntry> cList =
      g_pcWorld->GetSquadMgr()->GetFoundPlayers();
  ShowResults(cList);
}

// FUNCTION: AOA_2_8_0 0x475530
// ?ShowResults@COCNameSearch@@QAEXV?$CVarArray@USSquadListEntry@@@@@Z
void COCNameSearch::ShowResults(CVarArray<SSquadListEntry> cList) {
  LVITEM sItem;
  ListView_DeleteAllItems(m_hResultsListWnd);
  for (unsigned int i = 0u; i < cList.m_uCount; i++) {
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = 0;
    sItem.lParam = cList[i].m_dwId;
    sItem.pszText = (char*)(const char*)cList[i].m_cName;
    ListView_InsertItem(m_hResultsListWnd, &sItem);
    ListView_SetItem(m_hResultsListWnd, &sItem);
  }
  if (cList.GetCount() == 0u) {
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = 0;
    sItem.iSubItem = 0;
    sItem.lParam = NO_MATCHES_ID;
    sItem.pszText = "No Matches";
    ListView_InsertItem(m_hResultsListWnd, &sItem);
    ListView_SetItem(m_hResultsListWnd, &sItem);
  }
#if AOA_VERSION < AOA_2_8_2
  return;  // the explicit return is what gives the original its EH frame
#endif
}

// FUNCTION: AOA_2_8_0 0x475670
// ?OnInitDialog@COCNameSearch@@QAEXPAUHWND__@@@Z
void COCNameSearch::OnInitDialog(HWND hWnd) {
  m_hWnd = hWnd;
  g_pcWorld->GetSquadMgr()->AddListener(this);
  Button_SetCheck(GetDlgItem(m_hWnd, IDC_OC_SQUADS), BST_CHECKED);
  Button_SetCheck(GetDlgItem(m_hWnd, IDC_OC_PLAYERS), BST_UNCHECKED);
  m_hResultsListWnd = GetDlgItem(m_hWnd, IDC_OC_RESULTS);
#line 177
  AOA_ASSERT(m_hResultsListWnd);
  LVCOLUMN sColumn;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Name";
  sColumn.cx = RESULT_COLUMN_WIDTH;
  ListView_InsertColumn(m_hResultsListWnd, 0, &sColumn);
}

// FUNCTION: AOA_2_8_0 0x475740
// ?NameSearchDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK NameSearchDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_NOTIFY:
      return TRUE;
    case WM_INITDIALOG:
      if (s_pNameSearch != NULL) s_pNameSearch->OnInitDialog(hWnd);
      return FALSE;
    case WM_CLOSE:
      return FALSE;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 1);
      return FALSE;
    case WM_COMMAND:
      if (wId == IDCLOSE && wNotify == BN_CLICKED) {
        if (s_pNameSearch != NULL) CloseWindow(hWnd);
      } else if (wId == IDC_OC_SEARCH && wNotify == BN_CLICKED) {
        if (s_pNameSearch != NULL) s_pNameSearch->OnSearch();
      }
      return FALSE;
  }
  return FALSE;
}

// Compiled from headers in this file:
// TEMPLATE: AOA_2_8_0 0x403290
// ?Remove@?$CVarArray@USSquadListEntry@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4033C0
// ?Add@?$CVarArray@USSquadListEntry@@@@QAEIIPBUSSquadListEntry@@@Z

// Folded with 0x47AB80 in the exe.
void COCNameSearch::Show() {
  if (m_hWnd) ShowWindow(m_hWnd, SW_SHOW);
}
