// The Outerchange window. The obj starts at 0x47A3E0; its file's name is ours.

// the headers below need these first
#include "StdAfx.h"

#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "ClientComm.h"
#include "OCBankDlg.hpp"
#include "OCHangerDlg.hpp"
#include "OCStoreDlg.hpp"
#include "OuterchangeDlg.hpp"
#include "TerrainNameTable.hpp"

// The pages of the window.
#define OCTAB_ACCOUNT 0
#define OCTAB_STORE 1
#define OCTAB_HANGER 2

#define IDC_OC_PROGRESS 0x4F4
#define IDC_OC_STOP 0x4F5
#define IDC_OC_REFRESH 0x53C
#define START_REPLIES 15   // that the progress window waits for
#define CHANGE_REPLIES 12  // the same after the account has changed

// GLOBAL: AOA_2_8_0 0x5E3840
COuterchangeDlg* g_pcOuterchangeDlg;
// GLOBAL: AOA_2_8_0 0x5E3844
COCProgressDlg* g_pcProgressDlg;

BOOL CALLBACK OuterchangeMainProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                  LPARAM lParam);
BOOL CALLBACK OCProgressProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                             LPARAM lParam);

inline void COCProgressDlg::Create(HWND hParent, int iReplies) {
  m_iExpected = iReplies;
  g_pcProgressDlg = this;
  m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                        MAKEINTRESOURCE(IDD_OC_PROGRESS), NULL, OCProgressProc);
  OnReply();
}

// FUNCTION: AOA_2_8_0 0x47A3E0
// ??0COuterchangeDlg@@QAE@XZ
COuterchangeDlg::COuterchangeDlg() {
  m_hWnd = NULL;
  m_pcBank = new COCBankDlg;
  m_pcHanger = new COCHangerDlg;
  m_pcStore = new COCStoreDlg;
  m_pcProgress = new COCProgressDlg;
}

// FUNCTION: AOA_2_8_0 0x47A4D0
// ??1COuterchangeDlg@@QAE@XZ
COuterchangeDlg::~COuterchangeDlg() {
  SetCursor(CopyCursor(m_hArrow));
  if (m_hFont) DeleteObject(m_hFont);
  m_hWnd = NULL;
  SAFE_DELETE(m_pcBank);
  SAFE_DELETE(m_pcHanger);
  SAFE_DELETE(m_pcStore);
  SAFE_DELETE(m_pcProgress);
}

// The account changed: ask the station for everything again.
// FUNCTION: AOA_2_8_0 0x47A590
// ?OnChanged@COuterchangeDlg@@UAEXXZ
void COuterchangeDlg::OnChanged() {
  SAFE_DELETE(m_pcProgress);
  m_pcProgress = new COCProgressDlg;
  m_pcProgress->Create(m_hWnd, CHANGE_REPLIES);
  m_pcProgress->Show();
  g_pcComm->m_pcOCHdlr->RequestCredits(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestShips(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestInventory(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 1);
  g_pcComm->m_pcOCHdlr->RequestTransactions(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestOwned(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     1);
  g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     STOREPAGE_MISSILES);
  g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     STOREPAGE_PODS);
  g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     STOREPAGE_SHIPS);
  g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     STOREPAGE_GUNS);
  g_pcComm->m_pcOCHdlr->RequestConfigItems(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestConfigs(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestMounts();
}

// FUNCTION: AOA_2_8_0 0x47A7D0
// ?Open@COuterchangeDlg@@QAEXPBDPAUHWND__@@H@Z
void COuterchangeDlg::Open(const char* pcTitle, HWND hParent, int iUnused) {
  if (!m_hWnd) {
    g_pcOuterchangeDlg = this;
    m_hWnd =
        CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                     MAKEINTRESOURCE(IDD_OC_MAIN), NULL, OuterchangeMainProc);
  }
}

// Sets up the tabs with their pages and asks the server for all that they show.
// FUNCTION: AOA_2_8_0 0x47A810
// ?OnInitDialog@COuterchangeDlg@@QAEXPAUHWND__@@@Z
void COuterchangeDlg::OnInitDialog(HWND hWnd) {
  TCITEM sTab;
  m_hWnd = hWnd;
  g_pcComm->m_pcOCHdlr->AddListener(this);
  m_hArrow = LoadCursor(NULL, IDC_ARROW);
  m_hWait = LoadCursor(NULL, IDC_WAIT);
  m_hTab = GetDlgItem(m_hWnd, IDC_OC_TAB);

  memset(&sTab, 0, sizeof(sTab));
  sTab.mask = TCIF_TEXT | TCIF_PARAM;
  sTab.pszText = "My Account";
  sTab.lParam = OCTAB_ACCOUNT + 1;
  TabCtrl_InsertItem(m_hTab, OCTAB_ACCOUNT, &sTab);
  memset(&sTab, 0, sizeof(sTab));
  sTab.mask = TCIF_TEXT | TCIF_PARAM;
  sTab.pszText = "Store";
  sTab.lParam = OCTAB_STORE + 1;
  TabCtrl_InsertItem(m_hTab, OCTAB_STORE, &sTab);
  memset(&sTab, 0, sizeof(sTab));
  sTab.mask = TCIF_TEXT | TCIF_PARAM;
  sTab.pszText = "Hanger";
  sTab.lParam = OCTAB_HANGER + 1;
  TabCtrl_InsertItem(m_hTab, OCTAB_HANGER, &sTab);

  m_pcBank->Create(NULL, m_hWnd, 0);
  m_pcBank->Show();
  m_pcHanger->Create(NULL, m_hWnd, 0);
  m_pcHanger->Hide();
  m_pcStore->Create(NULL, m_hWnd, 0);
  m_pcStore->Hide();
  SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_hFont, TRUE);

  m_pcProgress->Create(m_hWnd, START_REPLIES);
  m_pcProgress->Show();
  g_pcComm->m_pcOCHdlr->RequestCredits(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestShips(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestInventory(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 1);
  g_pcComm->m_pcOCHdlr->RequestTransactions(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     STOREPAGE_MISSILES);
  g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     STOREPAGE_PODS);
  g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     STOREPAGE_SHIPS);
  g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     STOREPAGE_GUNS);
  g_pcComm->m_pcOCHdlr->RequestOwned(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     1);
  g_pcComm->m_pcOCHdlr->RequestGunList();
  g_pcComm->m_pcOCHdlr->RequestMissileList();
  g_pcComm->m_pcOCHdlr->RequestConfigItems(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestConfigs(
      g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
  g_pcComm->m_pcOCHdlr->RequestMounts();
}

// FUNCTION: AOA_2_8_0 0x47AB80
// ?Show@COuterchangeDlg@@QAEXXZ
void COuterchangeDlg::Show() {
  if (m_hWnd) ShowWindow(m_hWnd, SW_SHOW);
}

// Shows the page of the tab that is picked.
inline void COuterchangeDlg::OnTab() {
  int iTab = TabCtrl_GetCurSel(m_hTab);
  if (iTab == OCTAB_ACCOUNT) {
    m_pcBank->Show();
    m_pcHanger->Hide();
    m_pcStore->Hide();
  } else if (iTab == OCTAB_STORE) {
    m_pcBank->Hide();
    m_pcHanger->Hide();
    m_pcStore->Show();
  } else if (iTab == OCTAB_HANGER) {
    m_pcBank->Hide();
    m_pcHanger->Show();
    m_pcStore->Hide();
  }
}

inline void COuterchangeDlg::OnClose() {
  SetCursor(CopyCursor(m_hArrow));
  if (m_hFont) DeleteObject(m_hFont);
}

// FUNCTION: AOA_2_8_0 0x47ABA0
// ?OuterchangeMainProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK OuterchangeMainProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                  LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_NOTIFY:
      if (wParam == IDC_OC_TAB && ((NMHDR*)lParam)->code == TCN_SELCHANGE &&
          g_pcOuterchangeDlg)
        g_pcOuterchangeDlg->OnTab();
      return TRUE;
    case WM_INITDIALOG:
      if (g_pcOuterchangeDlg) g_pcOuterchangeDlg->OnInitDialog(hWnd);
      return FALSE;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 1);
      return FALSE;
    case WM_COMMAND:
      if (wId == IDC_OC_REFRESH && wNotify == BN_CLICKED) {
        if (g_pcOuterchangeDlg) g_pcOuterchangeDlg->OnChanged();
      }
      // the original goes on into WM_CLOSE here
    case WM_CLOSE:
      if (g_pcOuterchangeDlg) g_pcOuterchangeDlg->OnClose();
      return FALSE;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x47AD10
// ?Detach@COCProgressDlg@@QAEXXZ
void COCProgressDlg::Detach() {
  if (g_pcComm) g_pcComm->m_pcOCHdlr->RemoveListener(this);
}

// FUNCTION: AOA_2_8_0 0x47AD30
// ?OnReply@COCProgressDlg@@UAEXXZ
void COCProgressDlg::OnReply() {
  m_iReplies++;
  SendMessage(GetDlgItem(m_hWnd, IDC_OC_PROGRESS), PBM_SETPOS, m_iReplies, 0);
  if (m_iReplies == m_iExpected) EndDialog(m_hWnd, 1);
}

// FUNCTION: AOA_2_8_0 0x47AD80
// ?OnStep@COCProgressDlg@@UAEXE@Z
void COCProgressDlg::OnStep(BYTE byStep) {
  if (byStep == LOADSTEP_START) OnReply();
}

inline void COCProgressDlg::OnInitDialog(HWND hWnd) {
  m_hWnd = hWnd;
  g_pcComm->m_pcOCHdlr->AddListener(this);
  SendMessage(GetDlgItem(m_hWnd, IDC_OC_PROGRESS), PBM_SETRANGE, 0u,
              MAKELPARAM(0, m_iExpected));
  SendMessage(GetDlgItem(m_hWnd, IDC_OC_PROGRESS), PBM_SETPOS, 0u, 0);
}

// FUNCTION: AOA_2_8_0 0x47AD90
// ?OCProgressProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK OCProgressProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                             LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      if (g_pcProgressDlg) g_pcProgressDlg->OnInitDialog(hWnd);
      return FALSE;
    case WM_CLOSE:
      if (g_pcProgressDlg) g_pcProgressDlg->Detach();
      return FALSE;
    case WM_COMMAND:
      if (wId == IDC_OC_STOP && wNotify == BN_CLICKED && g_pcProgressDlg)
        EndDialog(g_pcProgressDlg->m_hWnd, 1);
      return FALSE;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 1);
      return FALSE;
  }
  return FALSE;
}
