// The saved messages of the day. The obj starts at 0x4711C0.

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
#include "StdAfx.h"

#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "ClientComm.h"
#include "MotdDlg.hpp"
#include "TerrainNames.hpp"

#define MOTD_BACK_COLOR RGB(75, 75, 75)
#define MOTD_TEXT_COLOR RGB(0, 255, 64)  // green
#define IDC_MOTD_DELETE 0x443
#define IDC_MOTD_TEXT 0x473
#define IDC_MOTD_MESSAGES 0x49B
#define IDC_MOTD_READ 0x4F9
#define MOTDCOL_DATE 0
#define MOTDCOL_SUBJECT 1
#define DATE_COLUMN_WIDTH 125
#define SUBJECT_COLUMN_WIDTH 300

// GLOBAL: AOA_2_8_0 0x5E3818
CMotdTextDlg* g_pcMotdTextDlg;
// GLOBAL: AOA_2_8_0 0x5E381C
CMotdDlg* g_pcMotdDlg;

BOOL CALLBACK MotdDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK MotdTextDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                              LPARAM lParam);

inline void CMotdTextDlg::Create(HWND hParent) {
  g_pcMotdTextDlg = this;
  m_hWnd =
      CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                   MAKEINTRESOURCE(IDD_MOTD_MESSAGE), NULL, MotdTextDlgProc);
}

// FUNCTION: AOA_2_8_0 0x4711C0
// ??0CMotdDlg@@QAE@XZ
CMotdDlg::CMotdDlg() {
  m_hWnd = NULL;
  m_pcTextDlg = new CMotdTextDlg;
  m_pcUnusedText = NULL;
}

// FUNCTION: AOA_2_8_0 0x471200
// ??1CMotdDlg@@QAE@XZ
CMotdDlg::~CMotdDlg() {
  m_hWnd = NULL;
  SAFE_DELETE(m_pcTextDlg);
  SAFE_DELETE(m_pcUnusedText);
}

// FUNCTION: AOA_2_8_0 0x471250
// ?ShowMessage@CMotdDlg@@QAEXH@Z
void CMotdDlg::ShowMessage(int iUnused) {
  SSavedMotd sMotd;
  CStr cPath;
  cPath.Format("%s\\%s.motd", g_pcWorld->m_acSelf[0].m_pcPlayer->m_szName,
               g_pcWorld->m_acSelf[0].m_pcPlayer->m_szName);
  FILE* pFile = fopen(cPath.Str(), "r");
  int iSel = ListView_GetSelectionMark(GetDlgItem(m_hWnd, IDC_MOTD_MESSAGES));
  if (iSel == -1) return;
  iSel++;  // from here on counted from 1
  fseek(pFile, iSel * sizeof(SSavedMotd) - sizeof(SSavedMotd), SEEK_SET);
  fread(&sMotd, sizeof(sMotd), 1u, pFile);
  fclose(pFile);
  m_pcTextDlg->Create(m_hWnd);
  SetDlgItemText(m_pcTextDlg->m_hWnd, IDC_MOTD_TEXT, sMotd.m_acText);
  SetWindowText(m_pcTextDlg->m_hWnd, sMotd.m_acSubject);
  m_pcTextDlg->Show();
}

// Takes the selected message out of the file: reads what stands in front of it
// and behind it, and writes both again.
// FUNCTION: AOA_2_8_0 0x4713D0
// ?DeleteMessage@CMotdDlg@@QAEXXZ
void CMotdDlg::DeleteMessage() {
  int iBefore = 0;
  char* pcBefore = NULL;
  int iSel = ListView_GetSelectionMark(GetDlgItem(m_hWnd, IDC_MOTD_MESSAGES));
  if (iSel == -1) return;
  int iAfter = ListView_GetItemCount(GetDlgItem(m_hWnd, IDC_MOTD_MESSAGES));
  ListView_DeleteItem(GetDlgItem(m_hWnd, IDC_MOTD_MESSAGES), iSel);
  iSel++;  // from here on counted from 1
  iAfter -= iSel;

  CStr cPath;
  cPath.Format("%s\\%s.motd", g_pcWorld->m_acSelf[0].m_pcPlayer->m_szName,
               g_pcWorld->m_acSelf[0].m_pcPlayer->m_szName);
  FILE* pFile = fopen(cPath.Str(), "r");
  if (iSel > 1) {
    pcBefore = new char[iSel * sizeof(SSavedMotd) - sizeof(SSavedMotd)];
    iBefore = fread(pcBefore, sizeof(SSavedMotd), iSel - 1, pFile);
  }
  fseek(pFile, sizeof(SSavedMotd), SEEK_CUR);
  char* pcAfter = new char[iAfter * sizeof(SSavedMotd)];
  iAfter = fread(pcAfter, sizeof(SSavedMotd), iAfter, pFile);
  fclose(pFile);

  cPath.Format("%s\\%s.motd", g_pcWorld->m_acSelf[0].m_pcPlayer->m_szName,
               g_pcWorld->m_acSelf[0].m_pcPlayer->m_szName);
  pFile = fopen(cPath.Str(), "w");
  if (iSel > 1) fwrite(pcBefore, sizeof(SSavedMotd), iBefore, pFile);
  fwrite(pcAfter, sizeof(SSavedMotd), iAfter, pFile);
  fclose(pFile);
}

// Fills the list with the date and subject of each saved message.
// FUNCTION: AOA_2_8_0 0x4715C0
// ?ListMessages@CMotdDlg@@QAEXXZ
void CMotdDlg::ListMessages() {
  SSavedMotd asMotds[MAX_SAVED_MOTDS];
  CStr cPath;
  cPath.Format("%s\\%s.motd", g_pcWorld->m_acSelf[0].m_pcPlayer->m_szName,
               g_pcWorld->m_acSelf[0].m_pcPlayer->m_szName);
  FILE* pFile = fopen(cPath.Str(), "r");
  if (pFile == NULL) return;
  // The original never closes the file here.
  m_uMessages = fread(asMotds, sizeof(SSavedMotd), MAX_SAVED_MOTDS, pFile);
  HWND hList = GetDlgItem(m_hWnd, IDC_MOTD_MESSAGES);
  ListView_DeleteAllItems(hList);
  for (unsigned int i = 0u; i < m_uMessages; i++) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = i;
    sItem.iSubItem = MOTDCOL_DATE;
    sItem.pszText = asMotds[i].m_acDate;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
    sItem.iSubItem = MOTDCOL_SUBJECT;
    sItem.pszText = asMotds[i].m_acSubject;
    ListView_InsertItem(hList, &sItem);
    ListView_SetItem(hList, &sItem);
  }
}

// FUNCTION: AOA_2_8_0 0x471770
// ?Request@CMotdDlg@@QAEXXZ
void CMotdDlg::Request() {
  g_pcComm->SendRequestTCPData(NULL, NULL, JOB_MOTD, NULL);
}

// The linker merged this with COuterchangeDlg::Show at 0x47AB80.
void CMotdDlg::Show() {
  if (m_hWnd) ShowWindow(m_hWnd, SW_SHOW);
}

// FUNCTION: AOA_2_8_0 0x471790
// ?Open@CMotdDlg@@QAEXPBDPAUHWND__@@H@Z
void CMotdDlg::Open(const char* pcTitle, HWND hParent, int iUnused) {
  if (!m_hWnd) {
    g_pcMotdDlg = this;
    m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                          MAKEINTRESOURCE(IDD_MOTD_LIST), NULL, MotdDlgProc);
  }
}

// FUNCTION: AOA_2_8_0 0x4717D0
// ?OnInitDialog@CMotdDlg@@QAEXPAUHWND__@@@Z
void CMotdDlg::OnInitDialog(HWND hWnd) {
  LVCOLUMN sColumn;
  m_hWnd = hWnd;
  g_pcComm->m_pcOCHdlr->AddListener(this);
  m_pcTextDlg->Create(m_hWnd);
  HWND hList = GetDlgItem(m_hWnd, IDC_MOTD_MESSAGES);
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Date";
  sColumn.cx = DATE_COLUMN_WIDTH;
  ListView_InsertColumn(hList, MOTDCOL_DATE, &sColumn);
  sColumn.pszText = "Subject";
  sColumn.cx = SUBJECT_COLUMN_WIDTH;
  ListView_InsertColumn(hList, MOTDCOL_SUBJECT, &sColumn);
  ListView_SetBkColor(hList, MOTD_BACK_COLOR);
  ListView_SetTextBkColor(hList, MOTD_BACK_COLOR);
  ListView_SetTextColor(hList, MOTD_TEXT_COLOR);
  ListMessages();
}

// FUNCTION: AOA_2_8_0 0x4718C0
// ?MotdDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK MotdDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      if (g_pcMotdDlg) g_pcMotdDlg->OnInitDialog(hWnd);
      return FALSE;
    case WM_COMMAND:
      if (wId == IDC_MOTD_DELETE) {
        if (wNotify == BN_CLICKED) g_pcMotdDlg->DeleteMessage();
      } else if (wId == IDC_MOTD_READ) {
        if (wNotify == BN_CLICKED) g_pcMotdDlg->ShowMessage(0);
      }
      return FALSE;
    case WM_CLOSE:
      return FALSE;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 1);
      return FALSE;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x471960
// ?MotdTextDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK MotdTextDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                              LPARAM lParam) {
  switch (uMsg) {
    case WM_INITDIALOG:
    case WM_CLOSE:
    case WM_COMMAND:
      return FALSE;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 1);
      return FALSE;
  }
  return FALSE;
}
