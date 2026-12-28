#if AOA_VERSION == AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_StationDlg.cpp"
#elif AOA_VERSION < AOA_2_9_2
#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_StationDlg.cpp"
#endif
// The station (lobby) window logic:
// D:\dv\aoa\src\AoAClientCode\AoA_StationDlg.cpp.

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// not used here, they only set the number of declarations and the place of
// CSquadMgr::GetRequestList (docs/pch.md)
#if AOA_VERSION >= AOA_2_11_1
#include <sys/stat.h>
#include <typeinfo.h>
#elif AOA_VERSION >= AOA_2_9_2
#include <tchar.h>
#endif
#include "WinTypes.hpp"

#include <hlink.h>
#include <mmsystem.h>
#include <richedit.h>
#include <windowsx.h>
// clang-format off: its place decides that of GetRequestList (docs/pch.md)
#include "Dx7Api.hpp"
#include "AOAStationDlg.h"
// clang-format on
#include "AIScript.hpp"
#include "AoAAssert.hpp"
#include "AoAClient.h"
#include "AoAGame.h"
#include "AoAScene.h"
#include "ClientComm.h"
#include "FighterAI.hpp"
#include "MotdDlg.hpp"
#include "OuterchangeDlg.hpp"
#include "ResMgr.hpp"
#include "TerrainNameTable.hpp"
#if AOA_VERSION >= AOA_2_11_1
#pragma hdrstop
#endif
#include "PlayerLoginInfo.hpp"
#include "Timer.hpp"
#if AOA_VERSION >= AOA_2_11_1
#include <errno.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#line 56 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_StationDlg.cpp"
#elif AOA_VERSION >= AOA_2_9_2
#include <search.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif

#define NOTIFY_SOUND_FILE "NotifySound.wav"
#define FLIGHT_WIDTH 1024  // of the window in flight without full screen
#define FLIGHT_HEIGHT 800
#define PASSWORD_ROOM 0x80u
#define HANDLE_ROOM 60
#define HANDLE_SELECT_ROOM 52
#define NEW_HANDLE_ROOM 100
#define MAX_HANDLES 10  // of an account
#define REPORT_LEN 0x200
#define CHAT_LINE_ROOM 40  // a line of the message list, with the end
#define LINE_END_LEN 2u    // "\r\n"
#define STATION_COLUMN_WIDTH 100
#define STATION_LIST_BACK_COLOR RGB(0, 0, 0x32)
#define STATION_LIST_TEXT_COLOR RGB(0x64, 0x64, 0xC8)
#define MAX_STATION_OBJECTS 200u
#define CONNECT_SLEEP 50u  // ms between two looks at the connection
#define MODE_CHANGE_SLEEP 100u
#define BEEP_FREQUENCY 100u
#define BEEP_TIME 100u  // ms
#define SECONDS_PER_HOUR 3600u

// Controls of the login dialog (IDC_NAME, IDC_LOGIN_BUTTON and IDC_SERVER are
// looked for in the station window, where the last two are Play and Bug
// Report).
#define IDC_NAME 0x3F1
#define IDC_LOGIN_BUTTON 0x3F4
#define IDC_SERVER 0x3F5
#define IDC_STATUS 0x3F8
// ms that the server gets for its first packet, on top of the usual ones
#define PEER_START_TIME 10000u
#define CHECKED_IMAGE 2u      // the state image of a list's box that is on
#define OUTERCHANGE_LEVEL 2u  // of an account that may use the outerchange
// what the joystick's throttle sets, as the options list it
#define THROTTLE_SETS_SPEED 0
#define THROTTLE_SETS_THRUST 1
#define PLAYER_COLUMNS 4u  // PLAYERCOL_*
#define ONLINE_COLUMN_WIDTH 50
#define IP_COLUMN_WIDTH 80
#define PLAYERS_COLUMN_WIDTH 55
#define MOTD_COLUMN_WIDTH 400
#define NAMES_COLUMN_WIDTH 150  // of the names that a search found
#define STATISTIC_COLUMN_WIDTH 152

// Dialog procedures of the station window, of the squad window and its panes.
LRESULT CALLBACK StationDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam);  // 0x45A220
BOOL CALLBACK SquadMgrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam);  // 0x45BCA0
BOOL CALLBACK RosterPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                                LPARAM lParam);  // 0x45CA80
BOOL CALLBACK FindPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam);  // 0x45D5A0
BOOL CALLBACK DispositionDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                                 LPARAM lParam);  // 0x45D9C0
BOOL CALLBACK NewSquadDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam);  // 0x45DAA0

// Switches a control of a dialog on or off.
static inline void EnableControl(HWND hDlg, int iId, BOOL bEnable) {
  HWND hCtl = GetDlgItem(hDlg, iId);
  EnableWindow(hCtl, bEnable);
}

// GLOBAL: AOA_2_8_0 0x5E36E4
CAOAStationDlg* g_pcAOAStationDlg;
#if AOA_VERSION >= AOA_2_9_2
// 0x5E71A8 of 2.9.2
CGameShip* g_pcViewShip;
#endif

// Static init 0x457230 (constructor and atexit registration in one function,
// which needs /Ob2) and the atexit destructor 0x457250.
// SYNTHETIC: AOA_2_8_0 0x457230
// $E
// SYNTHETIC: AOA_2_8_0 0x457250
// $E
// GLOBAL: AOA_2_8_0 0x5E36F0
CAOAStationDlg g_cAOAStationDlg;

// FUNCTION: AOA_2_8_0 0x457260
// ?NextSortState@SListColumn@@QAEX_N@Z
void SListColumn::NextSortState(bool bThreeState) {
  if (m_dwSort == SORT_UP)
    m_dwSort = SORT_DOWN;
  else if (!bThreeState)
    m_dwSort = SORT_UP;
  else if (m_dwSort == SORT_DOWN)
    m_dwSort = SORT_BY_ID;
  else if (m_dwSort == SORT_BY_ID)
    m_dwSort = SORT_UP;
}

inline void ClearPoint(POINT& rpt) {
  rpt.x = 0;
  rpt.y = 0;
}

inline void ClearSize(SIZE& rsize) {
  rsize.cx = 0;
  rsize.cy = 0;
}

// FUNCTION: AOA_2_8_0 0x4572A0
// ??0CAOAStationDlg@@QAE@XZ
CAOAStationDlg::CAOAStationDlg() {
  m_hSkinLib = NULL;
  m_pcTextWnd = new CRichTextWnd;
  m_pcOuterchangeDlg = new COuterchangeDlg;
  m_pcMotdDlg = new CMotdDlg;
  m_hWnd = NULL;
  m_hNotifyListWnd = NULL;
  m_hRosterListWnd = NULL;
  m_hSearchListWnd = NULL;
  m_hMOTDListWnd = NULL;
  m_dwUnusedB = 0u;
  m_dwSortColumn = PLAYERCOL_HANDLE;
  m_bInArena = false;
  m_bFillingList = false;
  m_bHasNotifyAlert = false;
  m_bHasNotifySound = false;
  ClearSize(m_sizeInit);
  ClearPoint(m_ptChatGroup);
  ClearPoint(m_ptMessages);
  ClearPoint(m_ptChatEdit);
  ClearPoint(m_ptChatEditPos);
  ClearPoint(m_ptNotifyGroup);
  ClearPoint(m_ptPlayerList);
  ClearSize(m_sizeSkin);
  m_iChatEditHeight = 0;
  m_iPlayerListHeight = 0;
  m_iListMode = PLAYERLIST_SELECTED;
  m_cColumns.SetSize(PLAYER_COLUMNS);
  m_cColumns.Fill(0u);
  m_iServer = -1;
  m_bSquadMgrActive = false;
  g_pcAOAStationDlg = this;
}

// FUNCTION: AOA_2_8_0 0x4574B0
// ??1CAOAStationDlg@@QAE@XZ
CAOAStationDlg::~CAOAStationDlg() {
  if (g_pcComm != NULL && g_pcComm->m_pcNotify != NULL)
    g_pcComm->GetAOANotify()->RemoveListener(this);
  if (g_pcWorld != NULL && g_pcWorld->GetSquadMgr() != NULL)
    g_pcWorld->GetSquadMgr()->RemoveListener(this);
  SAFE_DELETE(m_pcTextWnd);
  SAFE_DELETE(m_pcOuterchangeDlg);
  SAFE_DELETE(m_pcMotdDlg);
  DestroyWindows();
}

// FUNCTION: AOA_2_8_0 0x457610
// ?DestroyWindows@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::DestroyWindows() {
  Shutdown();
  if (m_hRosterWnd != NULL) {
    DestroyWindow(m_hRosterWnd);
    m_hRosterWnd = NULL;
  }
  if (m_hSearchWnd != NULL) {
    DestroyWindow(m_hSearchWnd);
    m_hSearchWnd = NULL;
  }
  if (m_hDispositionWnd != NULL) {
    DestroyWindow(m_hDispositionWnd);
    m_hDispositionWnd = NULL;
  }
  if (m_hNewSquadWnd != NULL) {
    DestroyWindow(m_hNewSquadWnd);
    m_hNewSquadWnd = NULL;
  }
  if (m_hSquadMgrWnd != NULL) {
    DestroyWindow(m_hSquadMgrWnd);
    m_hSquadMgrWnd = NULL;
  }
  if (m_hWnd != NULL) {
    DestroyWindow(m_hWnd);
    m_hWnd = NULL;
  }
  m_hWnd = NULL;
}

// FUNCTION: AOA_2_8_0 0x457680
// ?SetSquadMgrActive@CAOAStationDlg@@QAEX_N@Z
void CAOAStationDlg::SetSquadMgrActive(bool bActive) {
  EnableWindow(GetDlgItem(m_hWnd, IDC_BTN_SQUADMGR), bActive);
  m_bSquadMgrActive = bActive;
  g_cLog.Printf(
      "CAOAStationDlg::SetSquadMgrActive Setting IDC_BTN_SQUADMGR [%s]",
      bActive ? "TRUE" : "FALSE");
}

// FUNCTION: AOA_2_8_0 0x4576E0
// ?Shutdown@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::Shutdown() {
  if (g_pcComm != NULL) {
    if (g_pcComm->m_pcNotify != NULL)
      g_pcComm->GetAOANotify()->RemoveListener(this);
    if (g_pcComm != NULL) g_pcComm->RemoveListener(this);
  }
  if (m_pcTextWnd != NULL) m_pcTextWnd->Destroy();
  if (m_hSkinLib != NULL) {
    FreeLibrary(m_hSkinLib);
    m_hSkinLib = NULL;
  }
  g_cAOAChatDlg.Close();
  m_hNotifyListWnd = NULL;
  m_hRosterListWnd = NULL;
  m_hSearchListWnd = NULL;
  m_hMOTDListWnd = NULL;
  m_hMessageList = NULL;
  DeleteObject(m_hRosterBrush);
}

// Nothing calls it, and the linker dropped it from 2.8.0 on, but the name of
// this file in its assert still stands in front of the texts of Activate.
// Written after build 2.7.1 (0x48C790); the name is ours.
void CAOAStationDlg::Create(HINSTANCE hInstance, HWND hParent, int iShow) {
#line 279
  AOA_ASSERT(g_pcAOAStationDlg == NULL);
  g_pcAOAStationDlg = this;
  m_hWnd =
      CreateDialog(GetWindowInstance(hParent), MAKEINTRESOURCE(IDD_STATION),
                   hParent, (DLGPROC)StationDlgProc);
}

// FUNCTION: AOA_2_8_0 0x457770
// ?Activate@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::Activate() {
  m_bInArena = false;
  if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_SHOW);
  if (g_pcComm != NULL) g_pcComm->AddListener(this);
}

// FUNCTION: AOA_2_8_0 0x4577B0
// ?Show@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::Show() {
  if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_SHOW);
}

// FUNCTION: AOA_2_8_0 0x4577D0
// ?ReceiveRemoteLogData@CAOAStationDlg@@UAEXPAUSStationText@@PAVCGamePlayer@@@Z
void CAOAStationDlg::ReceiveRemoteLogData(SStationText* pMsg,
                                          CGamePlayer* pcFrom) {
  if (m_pcTextWnd != NULL && pMsg->m_sValid != 0 &&
      pMsg->m_iType == REPORT_STATION_TEXT) {
    char* pcText = pMsg->m_acText;
    pcText[MAX_STATION_TEXT] = '\0';
    m_pcTextWnd->AddText(pcText, 0, 0);
  }
}

/////////////////////////////////////////////////////////////////////////////
// StationDlgProc

// Station dialog controls used only here; the others are in AOAStationDlg.h.
#define IDC_SRV_SHOW_ALL 0x428  // players that are offline too
#define IDC_ST_FIND_COLUMN 0x477
#define IDC_ST_TEXT_ANCHOR 0x436  // where the text window sits
#define IDD_ST_ROSTER_PANE 0x85   // panes of the squad window
#define IDD_ST_DISPOSITION 0x86
#define IDD_ST_FIND_PANE 0x87
#define IDD_ST_NEW_SQUAD 0x88
#define IDD_ST_SQUAD_MGR 0xBB
#define IDB_ST_HANDLES 0x81  // loaded and freed again, unused

// Fills the station dialog when it opens: the squad windows, the text, the
// lists of players and arenas. Then the server is told that the player is in
// the station.
// FUNCTION: AOA_2_8_0 0x457810
// ?InitControls@CAOAStationDlg@@QAEXPAUHWND__@@@Z
void CAOAStationDlg::InitControls(HWND hDlg) {
  g_cLog.Printf("(LoginTrace) initializing station dialog..Begin");
  m_hWnd = hDlg;
  // the squad window and its panes
  m_hSquadMgrWnd =
      CreateDialog(GetWindowInstance(hDlg), MAKEINTRESOURCE(IDD_ST_SQUAD_MGR),
                   hDlg, SquadMgrDlgProc);
  m_hRosterWnd = CreateDialog(GetWindowInstance(m_hSquadMgrWnd),
                              MAKEINTRESOURCE(IDD_ST_ROSTER_PANE),
                              m_hSquadMgrWnd, RosterPaneDlgProc);
  m_hSearchWnd = CreateDialog(GetWindowInstance(m_hSquadMgrWnd),
                              MAKEINTRESOURCE(IDD_ST_FIND_PANE), m_hSquadMgrWnd,
                              FindPaneDlgProc);
  m_hDispositionWnd = CreateDialog(GetWindowInstance(m_hSquadMgrWnd),
                                   MAKEINTRESOURCE(IDD_ST_DISPOSITION),
                                   m_hSquadMgrWnd, DispositionDlgProc);
  m_hNewSquadWnd = CreateDialog(GetWindowInstance(m_hSquadMgrWnd),
                                MAKEINTRESOURCE(IDD_ST_NEW_SQUAD),
                                m_hSquadMgrWnd, NewSquadDlgProc);
  m_hSkinLib = LoadLibrary("riched20.dll");
  m_pcTextWnd->Create(m_hWnd);

  // which sounds are there
  FILE* pFile = fopen("NotifyAlert.wav", "rb");
  m_bHasNotifyAlert = pFile != NULL;
  if (pFile) fclose(pFile);
  pFile = fopen(NOTIFY_SOUND_FILE, "rb");
  m_bHasNotifySound = pFile != NULL;
  if (pFile) fclose(pFile);

  // the text of the station, in the place of its anchor
  RECT rc;
  GetWindowRect(GetDlgItem(m_hWnd, IDC_ST_TEXT_ANCHOR), &rc);
  POINT ptTopLeft = {rc.left, rc.top};
  POINT ptBottomRight = {rc.right, rc.bottom};
  ScreenToClient(m_hWnd, &ptTopLeft);
  ScreenToClient(m_hWnd, &ptBottomRight);
  m_pcTextWnd->Move(ptTopLeft.x, ptTopLeft.y, ptBottomRight.x - ptTopLeft.x,
                    ptBottomRight.y - ptTopLeft.y);
  m_pcTextWnd->AddText("Welcome to Ace of Angels.\n", 0, 0);
  m_pcTextWnd->AddText("Click here for the updated ", 0, 0);
  m_pcTextWnd->AddLink("Game Manual.\n");

  if (g_pcComm) g_pcComm->AddListener(this);

  // the list of players
  m_hNotifyListWnd = GetDlgItem(m_hWnd, IDC_ST_PLAYER_LIST);
#line LINE_IN(397, 400, 404)
  AOA_ASSERT(m_hNotifyListWnd);
  ListView_SetExtendedListViewStyle(m_hNotifyListWnd,
                                    LVS_EX_FULLROWSELECT | LVS_EX_CHECKBOXES);
  DeleteObject(LoadBitmap(g_hInstance, MAKEINTRESOURCE(IDB_ST_HANDLES)));
  LVCOLUMN sColumn;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.pszText = "Handle";
  sColumn.cx = STATION_COLUMN_WIDTH;
  ListView_InsertColumn(m_hNotifyListWnd, PLAYERCOL_HANDLE, &sColumn);
  sColumn.pszText = "Squad";
  sColumn.cx = STATION_COLUMN_WIDTH;
  ListView_InsertColumn(m_hNotifyListWnd, PLAYERCOL_SQUAD, &sColumn);
  sColumn.pszText = "Location";
  sColumn.cx = STATION_COLUMN_WIDTH;
  ListView_InsertColumn(m_hNotifyListWnd, PLAYERCOL_LOCATION, &sColumn);
  sColumn.pszText = "Online(m)";
  sColumn.cx = ONLINE_COLUMN_WIDTH;
  ListView_InsertColumn(m_hNotifyListWnd, PLAYERCOL_ONLINE, &sColumn);

  if (m_hWnd && m_hNotifyListWnd) {
    m_dwUnusedB = 0u;
    CAOANotify* pNotify = g_pcComm->m_pcNotify;
    if (pNotify) {
      pNotify->SetNotify(this);
      ListView_DeleteAllItems(m_hNotifyListWnd);
      for (SNotifyRecord* p = pNotify->m_psFirst; p; p = p->m_psNext)
        AddPlayer(p, PLAYERCHANGE_ALL);
    }
  }

  // the list of arenas
  HWND hServerList = GetDlgItem(m_hWnd, IDC_SRV_LIST);
#line LINE_IN(440, 443, 448)
  AOA_ASSERT(hServerList);
  ListView_SetExtendedListViewStyle(hServerList, LVS_EX_FULLROWSELECT);
  sColumn.pszText = "Server";
  sColumn.cx = STATION_COLUMN_WIDTH;
  ListView_InsertColumn(hServerList, SERVERCOL_NAME, &sColumn);
  sColumn.pszText = "IP";
  sColumn.cx = IP_COLUMN_WIDTH;
  ListView_InsertColumn(hServerList, SERVERCOL_IP, &sColumn);
  sColumn.pszText = "Players";
  sColumn.cx = PLAYERS_COLUMN_WIDTH;
  ListView_InsertColumn(hServerList, SERVERCOL_PLAYERS, &sColumn);
  CAOANotify* pArenas = g_pcComm->m_pcNotify;
  for (SArenaInfo* pcArena = pArenas->NextArena(true); pcArena;
       pcArena = pArenas->NextArena(false))
    OnArenaUpdate(pcArena, true);

  // start with everyone who is online
  Button_SetCheck(GetDlgItem(m_hWnd, IDC_SRV_SHOW_ALL), BST_UNCHECKED);
  Button_SetCheck(GetDlgItem(m_hWnd, IDC_SRV_SHOW_ONLINE), BST_UNCHECKED);
  Button_SetCheck(GetDlgItem(m_hWnd, IDC_SRV_SHOW_SELECTED), BST_UNCHECKED);
  Button_SetCheck(GetDlgItem(m_hWnd, IDC_SRV_SHOW_STATION), BST_UNCHECKED);
  m_iListMode = PLAYERLIST_ONLINE;
  ListOnlinePlayers();
  Button_SetCheck(GetDlgItem(m_hWnd, IDC_SRV_SHOW_ONLINE), BST_CHECKED);

  // what to search for
  HWND hSearchTypeWnd = GetDlgItem(m_hWnd, IDC_ST_FIND_COLUMN);
#line LINE_IN(486, 489, 493)
  AOA_ASSERT(hSearchTypeWnd);
  int iItem = ComboBox_AddString(hSearchTypeWnd, "Handle");
  ComboBox_SetItemData(hSearchTypeWnd, iItem, PLAYERCOL_HANDLE);
  ComboBox_SetCurSel(hSearchTypeWnd, iItem);
  iItem = ComboBox_AddString(hSearchTypeWnd, "Squad");
  ComboBox_SetItemData(hSearchTypeWnd, iItem, PLAYERCOL_SQUAD);

  m_psPlayer = g_pcWorld->m_acSelf[0].m_psPlayer;
  m_ahSquadCombo[SQUADCOMBO_MAIN - 1] = GetDlgItem(m_hWnd, IDC_PRF_SQUAD);
  g_pcWorld->GetSquadMgr()->AddListener(this);
  g_pcComm->AddChatListener(this);
#if AOA_VERSION >= AOA_2_9_2
#if AOA_VERSION < AOA_2_11_1
  g_cLog.Printf("<1>");
#endif
  g_pcComm->SendStationReady();
#if AOA_VERSION < AOA_2_11_1
  g_cLog.Printf("<3>");
#endif
  g_pcComm->SendRequestTCPData(g_cLoginInfo.m_cName.Str(), NULL, JOB_CHARACTER,
                               NULL);
#if AOA_VERSION < AOA_2_11_1
  g_cLog.Printf("<2>");
#endif
#elif AOA_VERSION >= AOA_2_8_2
  g_pcComm->SendStationReady();
#endif
  FillSquadCombo(m_ahSquadCombo[SQUADCOMBO_MAIN - 1]);
  EnableWindow(GetDlgItem(m_hWnd, IDC_BTN_SQUADMGR), m_bSquadMgrActive);
  EnableWindow(m_hWnd, TRUE);
  g_cLog.Printf("(LoginTrace) initializing station dialog..End");
}

// Store the display device and mode picked in the station window, then free
// the game's lobby resources.
inline void CAOAStationDlg::StoreDisplay() {
  char acText[TEXT_LEN];

  if (m_hWnd != NULL) {
    GetDlgItemText(m_hWnd, IDC_OPT_DEVICE, acText, sizeof(acText) - 1u);
    g_cLoginInfo.m_cDevice.Set(acText);
    GetDlgItemText(m_hWnd, IDC_OPT_MODE, acText, sizeof(acText) - 1u);
    g_cLoginInfo.m_cResolution.Set(acText);
    g_pcWorld->FreeResources();
    g_pcScene->SaveLoginInfo();
  }
}

// FUNCTION: AOA_2_8_0 0x457E00
// ?Close@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::Close() { StoreDisplay(); }

// Show the display options in the station window's controls: the option boxes,
// the throttle list, the gamma buttons, and the device and mode lists.
// FUNCTION: AOA_2_8_0 0x457E80
// ?FillDisplayCombos@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::FillDisplayCombos() {
  if (!m_hWnd) return;
  CheckDlgButton(m_hWnd, IDC_OPT_SOUND, g_cLoginInfo.m_sFlags.m_bSound);
  CheckDlgButton(m_hWnd, IDC_OPT_MUSIC, g_cLoginInfo.m_sFlags.m_bMusic);
  CheckDlgButton(m_hWnd, IDC_OPT_NEBULAE, g_cLoginInfo.m_sFlags.m_bNebulae);
  CheckDlgButton(m_hWnd, IDC_OPT_BILLBOARDING,
                 g_cLoginInfo.IsBillboarding() & g_cDxSettings.m_bBillboarding);
  CheckDlgButton(m_hWnd, IDC_OPT_SIMPLE_SAFE_ZONE,
                 g_cLoginInfo.m_sFlags.m_bSimpleSafeZone);
  CheckDlgButton(m_hWnd, IDC_OPT_INVERT_Y, g_cLoginInfo.IsInvertY());
  int iItem = SendDlgItemMessage(m_hWnd, IDC_OPT_THROTTLE_TRIM, CB_ADDSTRING,
                                 0u, (LPARAM) "Max Speed Change");
  SendDlgItemMessage(m_hWnd, IDC_OPT_THROTTLE_TRIM, CB_SETITEMDATA, iItem,
                     THROTTLE_SETS_SPEED);
  iItem = SendDlgItemMessage(m_hWnd, IDC_OPT_THROTTLE_TRIM, CB_ADDSTRING, 0u,
                             (LPARAM) "Fighter Thrust");
  SendDlgItemMessage(m_hWnd, IDC_OPT_THROTTLE_TRIM, CB_SETITEMDATA, iItem,
                     THROTTLE_SETS_THRUST);
  SendDlgItemMessage(m_hWnd, IDC_OPT_THROTTLE_TRIM, CB_SETCURSEL,
                     g_cLoginInfo.IsJoyThrottleTrim(), 0);

  float fGamma = g_cLoginInfo.m_fGamma;
  int iGamma;
  if (fGamma <= GAMMA_NEG2)
    iGamma = IDC_OPT_GAMMA_M2;
  else if (fGamma <= GAMMA_NEG1)
    iGamma = IDC_OPT_GAMMA_M1;
  else if (fGamma <= GAMMA_NORMAL)
    iGamma = IDC_OPT_GAMMA_NORMAL;
  else if (fGamma <= GAMMA_PLUS1)
    iGamma = IDC_OPT_GAMMA_P1;
  else
    iGamma = IDC_OPT_GAMMA_P2;
  HWND hButton = GetDlgItem(m_hWnd, iGamma);
  Button_SetCheck(hButton, BST_CHECKED);

  HWND hDevice = GetDlgItem(m_hWnd, IDC_OPT_DEVICE);
  HWND hMode = GetDlgItem(m_hWnd, IDC_OPT_MODE);
  int iDevice = ComboBox_SelectString(hDevice, 0, g_cLoginInfo.m_cDevice.Str());
  if (iDevice == CB_ERR) {
    ComboBox_SetCurSel(hDevice, 0);
  } else {
    CAOAGfx* pcGfx = g_pcScene->m_pcGfx;
    if (pcGfx) {
      pcGfx->InitDevice(g_hMain, iDevice, GFXMODE_NORMAL);
      pcGfx->EnumModes();
      CStr cMode(g_pcWorld->m_pcPrefs->m_acMode);
      pcGfx->FillModeCombo(hMode, &cMode);
    }
  }
  if (ComboBox_SelectString(hMode, 0, g_cLoginInfo.m_cResolution.Str()) ==
      CB_ERR)
    ComboBox_SetCurSel(hMode, 0);
}

#define IDLE_SCRIPT "gen_idle.scr"  // of the ships in the offline arena
// The dialog that AoA_LoginDlg.cpp shows by its number, 0x9F. No resource has
// this name, so here the player never sees it.
#define LOGIN_ERR_DIALOG "IDD_LOGIN_ERR"

// Enters the arena that is selected. Offline a small battle (from 2.9.2 on) is
// set up instead. Returns false if the server does not let the player in.
// FUNCTION: AOA_2_8_0 0x458150
// ?LoginArena@CAOAStationDlg@@QAE_N_N@Z
bool CAOAStationDlg::LoginArena(bool bFullScreen) {
  char acServer[TEXT_LEN];
  char acText[TEXT_LEN];

  if (m_hWnd == NULL) return false;

  g_cLog.Printf("(LoginTrace) processing command to enter arena");
  SetDlgItemText(m_hWnd, IDC_STATUS, "Connecting to Server...");
  g_cLog.Printf("STATUS [AoA_Main.cpp]: Requesting a connection.");

  // offline there is no server: set up the world here
  bool bOffline = g_cLoginInfo.IsOffline();
  if (bOffline) {
    g_pcWorld->SetPlayerName("Curt3");
    g_pcWorld->SetSquadName("EDefenders");
    g_pcScene->SetupWorldMode();
#if AOA_VERSION >= AOA_2_8_2
    g_pcWorld->m_ucMaxPlayers = 1u;
    g_pcWorld->m_usMaxObjects = MAX_STATION_OBJECTS;
    CGameShip* pObj = g_pcWorld->GetObject(NETID_SELF, false);
#else
    g_pcWorld->m_ucMaxPlayers = 2u;
    g_pcWorld->m_usMaxObjects = MAX_STATION_OBJECTS;
    CGameShip* pObj = g_pcWorld->GetObject(NETID_SELF | 1u, false);
#endif
    pObj->SetName(g_cLoginInfo.m_cName.Str(), SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pObj, g_cLoginInfo.m_cVessel.Str(),
                                  OBJECT_DATABASE_FILE);
    g_pcWorld->SetOffline(true);
#if AOA_VERSION >= AOA_2_9_2
    // a battle to look at: a station, freighters and three pairs of fighters
    // that fly after each other
    g_pcWorld->GetTerrainObjects()->CreateTerrainFromGfxInfo(
        (CGfxItemBase*)g_cResMgr.FindGfxObj("CTF_arena"), NULL);
    CTeam* pcGoodTeam = g_pcWorld->GetTeamHdlr()->Create("good guys", 0u);
    CTeam* pcBadTeam = g_pcWorld->GetTeamHdlr()->Create("bad guys", 0u);
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(g_pcWorld->GetSelf(), pcGoodTeam);
    CGameShip* pcStation =
        g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
    pcStation->SetName("Deep Explor", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pcStation, "base_719", OBJECT_DATABASE_FILE);
    pcStation->m_sState.SetPos(-5894.0f, 1956.0f, 24752.0f);
    pcStation->m_bImmobile = true;
    CGameShip* pcTug1 =
        g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
    pcTug1->SetName("Lady Tessa", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pcTug1, "tug_01", OBJECT_DATABASE_FILE);
    pcTug1->m_sState.SetPos(10983.0f, 520.0f, -10232.0f);
    pcTug1->m_iOwnTeamSlot = DISPSLOT_ALLIED;
    pcTug1->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcTug1, pcGoodTeam);
    CGameShip* pcTug2 =
        g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
    pcTug2->SetName("Hermione", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pcTug2, "tug_01", OBJECT_DATABASE_FILE);
    pcTug2->m_sState.SetPos(20816.0f, 8162.0f, -23482.0f);
    pcTug2->m_iOwnTeamSlot = DISPSLOT_ALLIED;
    pcTug2->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcTug2, pcGoodTeam);
    CGameShip* pcTug3 =
        g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
    pcTug3->SetName("Ocea IV", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pcTug3, "tug_01", OBJECT_DATABASE_FILE);
    pcTug3->m_sState.SetPos(14707.0f, 2179.0f, -24742.0f);
    pcTug3->m_iOwnTeamSlot = DISPSLOT_ALLIED;
    pcTug3->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcTug3, pcGoodTeam);
    g_pcViewShip =
        g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
    g_pcViewShip->SetName(g_pcWorld->GetSelf()->m_szName, SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(g_pcViewShip,
                                  g_pcWorld->GetSelf()->m_cVesselName.Str(),
                                  g_pcWorld->GetSelf()->m_cDatabaseName.Str());
    g_pcViewShip->m_iOwnTeamSlot = DISPSLOT_ALLIED;
    g_pcViewShip->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
    g_pcViewShip->m_bSolid = false;
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(g_pcViewShip, pcGoodTeam);
    CPlayer* pcWing1 = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    pcWing1->SetName("Wing1", SETNAME_TELL_VIEWS);
    pcWing1->m_bAITarget = true;
    g_pcWorld->ChangeObjectVessel(pcWing1, "Zkole", OBJECT_DATABASE_FILE);
    pcWing1->m_sState.SetPos(0, 1000.0f, 0);
    CFighterAI* pcWingAI1 = (CFighterAI*)g_pcWorld->GetAIScripts()->ObjectToAI(
        pcWing1, NULL, new CFighterAI, IDLE_SCRIPT, SCRIPT_FILE);
    pcWing1->m_iOwnTeamSlot = DISPSLOT_ALLIED;
    pcWing1->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
    // not Wing1: a slip of the original
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcTug3, pcGoodTeam);
    CPlayer* pcWing2 = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    pcWing2->SetName("Wing2", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pcWing2, "Zkole", OBJECT_DATABASE_FILE);
    pcWing2->m_sState.SetPos(0, 2000.0f, 0);
    CFighterAI* pcWingAI2 = (CFighterAI*)g_pcWorld->GetAIScripts()->ObjectToAI(
        pcWing2, NULL, new CFighterAI, IDLE_SCRIPT, SCRIPT_FILE);
    pcWing2->m_bAITarget = true;
    pcWing2->m_iOwnTeamSlot = DISPSLOT_ALLIED;
    pcWing2->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcWing2, pcGoodTeam);
    g_pcScene->SetPilotTarget(pcWing2);
    g_pcScene->SetPilotRange(1000.0f);
    CPlayer* pcWing3 = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    pcWing3->SetName("Wing3", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pcWing3, "Zkole", OBJECT_DATABASE_FILE);
    pcWing3->m_sState.SetPos(0, 3000.0f, 0);
    CFighterAI* pcWingAI3 = (CFighterAI*)g_pcWorld->GetAIScripts()->ObjectToAI(
        pcWing3, NULL, new CFighterAI, IDLE_SCRIPT, SCRIPT_FILE);
    pcWing3->m_bAITarget = true;
    pcWing3->m_iOwnTeamSlot = DISPSLOT_ALLIED;
    pcWing3->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcWing3, pcGoodTeam);
    CPlayer* pcHostile1 = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    pcHostile1->SetName("HST1", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pcHostile1, "Kafic", OBJECT_DATABASE_FILE);
    pcHostile1->m_sState.SetPos(6565.0f, 10851.0f, 174609.0f);
    pcHostile1->m_bAITarget = true;
    CFighterAI* pcHostileAI1 =
        (CFighterAI*)g_pcWorld->GetAIScripts()->ObjectToAI(
            pcHostile1, NULL, new CFighterAI, IDLE_SCRIPT, SCRIPT_FILE);
    pcHostileAI1->SetPrey(pcWing1);
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcHostile1, pcBadTeam);
    pcWingAI1->SetPrey(pcHostile1);
    CPlayer* pcHostile2 = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    pcHostile2->SetName("HST2", SETNAME_TELL_VIEWS);
    pcHostile2->m_bAITarget = true;
    g_pcWorld->ChangeObjectVessel(pcHostile2, "Kafic", OBJECT_DATABASE_FILE);
    pcHostile2->m_sState.SetPos(4249.0f, 13748.0f, 164095.0f);
    CFighterAI* pcHostileAI2 =
        (CFighterAI*)g_pcWorld->GetAIScripts()->ObjectToAI(
            pcHostile2, NULL, new CFighterAI, IDLE_SCRIPT, SCRIPT_FILE);
    pcHostileAI2->SetPrey(pcWing2);
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcHostile2, pcBadTeam);
    pcWingAI2->SetPrey(pcHostile2);
    CPlayer* pcHostile3 = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    pcHostile3->SetName("HST3", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pcHostile3, "Kafic", OBJECT_DATABASE_FILE);
    pcHostile3->m_bAITarget = true;
    pcHostile3->m_sState.SetPos(4249.0f, 13748.0f, 162095.0f);
    CFighterAI* pcHostileAI3 =
        (CFighterAI*)g_pcWorld->GetAIScripts()->ObjectToAI(
            pcHostile3, NULL, new CFighterAI, IDLE_SCRIPT, SCRIPT_FILE);
    pcHostileAI3->SetPrey(pcWing3);
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcHostile3, pcBadTeam);
    pcWingAI3->SetPrey(pcHostile3);
    CPlayer* pcHostile4 = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    pcHostile4->SetName("HST4", SETNAME_TELL_VIEWS);
    pcHostile4->m_bAITarget = true;
    g_pcWorld->ChangeObjectVessel(pcHostile4, "Kafic", OBJECT_DATABASE_FILE);
    pcHostile4->m_sState.SetPos(15660.0f, -17378.0f, -144133.0f);
    CFighterAI* pcHostileAI4 =
        (CFighterAI*)g_pcWorld->GetAIScripts()->ObjectToAI(
            pcHostile4, NULL, new CFighterAI, IDLE_SCRIPT, SCRIPT_FILE);
    pcHostileAI4->SetPrey(pcWing1);
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcHostile4, pcBadTeam);
    CPlayer* pcHostile5 = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    pcHostile5->SetName("HST7", SETNAME_TELL_VIEWS);
    pcHostile5->m_bAITarget = true;
    g_pcWorld->ChangeObjectVessel(pcHostile5, "Kafic", OBJECT_DATABASE_FILE);
    pcHostile5->m_sState.SetPos(15660.0f, -17378.0f, -144133.0f);
    CFighterAI* pcHostileAI5 =
        (CFighterAI*)g_pcWorld->GetAIScripts()->ObjectToAI(
            pcHostile5, NULL, new CFighterAI, IDLE_SCRIPT, SCRIPT_FILE);
    pcHostileAI5->SetPrey(pcWing2);
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcHostile5, pcBadTeam);
    CPlayer* pcHostile6 = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    pcHostile6->m_bAITarget = true;
    pcHostile6->SetName("HST8", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pcHostile6, "Kafic", OBJECT_DATABASE_FILE);
    pcHostile6->m_sState.SetPos(15660.0f, -17378.0f, -144133.0f);
    CFighterAI* pcHostileAI6 =
        (CFighterAI*)g_pcWorld->GetAIScripts()->ObjectToAI(
            pcHostile6, NULL, new CFighterAI, IDLE_SCRIPT, SCRIPT_FILE);
    pcHostileAI6->SetPrey(pcWing3);
    g_pcWorld->GetTeamHdlr()->ObjectToTeam(pcHostile6, pcBadTeam);
    pObj =
        g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
    pObj->SetName("Dkashi", SETNAME_TELL_VIEWS);
    g_pcWorld->ChangeObjectVessel(pObj, "ZCS", OBJECT_DATABASE_FILE);
    pObj->m_sState.SetPos(32325.0f, 7621.0f, 82027.0f);
#endif
    g_pcScene->SetupFlightMode();
  } else {
    if (g_pcComm != NULL && g_pcComm->m_pcNotify != NULL &&
        g_pcComm->GetAOANotify()->FindArena(m_iServer) != NULL) {
      g_pcWorld->m_cTerrain.Set(
          g_pcComm->GetAOANotify()->FindArena(m_iServer)->m_cTerrain.Str());
      g_pcWorld->m_cBackground.Set(
          g_pcComm->GetAOANotify()->FindArena(m_iServer)->m_cBackground.Str());
      g_cLog.Printf(
          "CAOAStationDlg::LoginArena Planning to load ter[%s] back[%s]",
          g_pcComm->GetAOANotify()->FindArena(m_iServer)->m_cTerrain.Str(),
          g_pcComm->GetAOANotify()->FindArena(m_iServer)->m_cBackground.Str());
    }
    g_pcScene->SetupWorldMode();

    // ask until the server lets us in or an error is shown
    for (;;) {
      if (m_iServer < 0) {
        MessageBox(m_hWnd, "Game server must be selected.", "Login Error",
                   MB_OK);
        return false;
      }
      int iResult = g_pcComm->RequestGameserverConnect(m_iServer);
      while (iResult == CONNECT_PENDING) {
        g_pcComm->CheckEvents();
        iResult = g_pcComm->GetState(NULL, NULL, NULL);
      }
      switch (iResult) {
        case CONNECT_OK:
          g_pcScene->SaveLoginInfo();
          SetDlgItemText(m_hWnd, IDC_STATUS, "Connection established...");
          g_pcComm->SetVessel(g_cLoginInfo.m_cVessel.Str());
          goto connected;
        case CONNECT_NO_SERVER:
          g_cLog.Printf("No server found for login [%d] [%s]", m_iServer,
                        acServer);
          // fall through
        case CONNECT_REFUSED:
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, LOGIN_ERR_DIALOG, g_hMain,
                         LoginErrDlgProc, CONNECT_REFUSED);
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_SHOW);
          SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_BUTTON));
          SetDlgItemText(m_hWnd, IDC_STATUS, "Please retry again...");
          return false;
        case CONNECT_BAD_LOGIN:
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, LOGIN_ERR_DIALOG, g_hMain,
                         LoginErrDlgProc, CONNECT_BAD_LOGIN);
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_SHOW);
          SetFocus(GetDlgItem(m_hWnd, IDC_NAME));
          SetDlgItemText(m_hWnd, IDC_STATUS, "Enter login information.");
          return false;
        case CONNECT_TIMEOUT:
        case CONNECT_BAD_IP:
          SetDlgItemText(m_hWnd, IDC_STATUS, "Connection timeout.");
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, LOGIN_ERR_DIALOG, g_hMain,
                         LoginErrDlgProc, CONNECT_TIMEOUT);
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_SHOW);
          SetFocus(GetDlgItem(m_hWnd, IDC_SERVER));
          SetDlgItemText(m_hWnd, IDC_STATUS, "Invalid server IP.");
          return false;
        case CONNECT_BAD_VERSION:
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, LOGIN_ERR_DIALOG, g_hMain,
                         LoginErrDlgProc, CONNECT_BAD_VERSION);
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_SHOW);
          return false;
        case CONNECT_NO_USER:
          g_cLog.Printf("Got no such user");
#line LINE_IN_4(832, 860, 1073, 1070)
          AOA_ASSERT(false);
          // fall through
        case CONNECT_BAD_EMAIL:
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, LOGIN_ERR_DIALOG, g_hMain,
                         LoginErrDlgProc, CONNECT_BAD_EMAIL);
          if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_SHOW);
          return false;
        case CONNECT_PENDING:
          SetDlgItemText(m_hWnd, IDC_STATUS, "Connection pending...");
          Sleep(CONNECT_SLEEP);
          continue;
        default:
          g_cLog.Printf("unhandled connect result [%d]", iResult);
          goto connected;
      }
    }
  }
connected:

  // from the dialog to the game
  if (!g_bQuit) {
#line LINE_IN_4(850, 878, 1091, 1088)
    AOA_ASSERT(g_pcWorld->GetSelf()->GetPeer());
    g_pcWorld->GetSelf()->GetPeer()->SetLastHeard(g_pcTime->Now() +
                                                  PEER_START_TIME);
    if (g_cLoginInfo.IsGraphicsMode()) {
      Sleep(MODE_CHANGE_SLEEP);
      SetDlgItemText(m_hWnd, IDC_STATUS, "Switching to graphics mode.");
      Sleep(MODE_CHANGE_SLEEP);
      if (m_hWnd != NULL) ShowWindow(m_hWnd, SW_HIDE);
      HWND hDevice = GetDlgItem(m_hWnd, IDC_OPT_DEVICE);
      int iDevice = ComboBox_GetItemData(hDevice, ComboBox_GetCurSel(hDevice));
      HWND hMode = GetDlgItem(m_hWnd, IDC_OPT_MODE);
      int iMode = ComboBox_GetItemData(hMode, ComboBox_GetCurSel(hMode));
      g_pcScene->ActivateGfxEngine(iDevice, iMode, bFullScreen);
    } else {
      g_pcScene->Release();
      g_cAOAChatDlg.Open(g_hMain);
    }
  }

  if (g_cLoginInfo.IsSound()) {
    g_cLog.Printf("[Init] Initializing Sound");
    g_pcSound->InitSound();
  } else
    g_cLog.Printf("[Init] Not initting sound");

  g_pcScene->StartMusic(g_cLoginInfo.IsMusic());
  m_bInArena = true;
  if (g_pcComm != NULL) g_pcComm->RemoveListener(this);

  StoreDisplay();

  // the window: in the middle, or all of the screen
  if (!bFullScreen) {
    int cx = GetSystemMetrics(SM_CXBORDER) * 2 + FLIGHT_WIDTH;
    int cy = GetSystemMetrics(SM_CYBORDER) * 2 + FLIGHT_HEIGHT;
    int x = (GetSystemMetrics(SM_CXSCREEN) - cx) >> 1;
    int y = (GetSystemMetrics(SM_CYSCREEN) - cy) >> 1;
    SetWindowPos(g_hMain, NULL, x, y, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
  } else if (g_pcGfx != NULL) {
    SetWindowPos(g_hMain, NULL, 0, 0, g_pcGfx->m_uWidth, g_pcGfx->m_uHeight,
                 SWP_NOZORDER | SWP_NOACTIVATE);
  }
  return true;
}
#define IDC_ST_CHAT_EDIT 0x473
#define IDC_ST_MESSAGE_LIST 0x485  // the chat, up to 2.3.1

// WM_SIZE: keep the measured controls at their distance from the bottom-right
// corner, and stretch the message list's one column to its new width.
// FUNCTION: AOA_2_8_0 0x458970
// ?Resize@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::Resize() {
  RECT rc;
  RECT rcList;

  GetClientRect(m_hWnd, &rc);
  int iDy = m_rcClient.top - m_rcClient.bottom + rc.bottom;
  HWND hMessages = GetDlgItem(m_hWnd, IDC_ST_MESSAGE_LIST);
  SetWindowPos(hMessages, NULL, 0, 0, rc.right - m_ptMessages.x,
               rc.bottom - m_ptMessages.y,
               SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
  SetWindowPos(GetDlgItem(m_hWnd, IDC_ST_CHAT_GROUP), NULL, 0, 0,
               rc.right - m_ptChatGroup.x, rc.bottom - m_ptChatGroup.y,
               SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
  SetWindowPos(GetDlgItem(m_hWnd, IDC_ST_CHAT_EDIT), NULL, m_ptChatEditPos.x,
               m_ptChatEditPos.y + iDy, rc.right - m_ptChatEdit.x,
               m_iChatEditHeight, SWP_NOZORDER | SWP_NOACTIVATE);
  SetWindowPos(GetDlgItem(m_hWnd, IDC_ST_NOTIFY_GROUP), NULL, 0, 0,
               rc.right - m_ptNotifyGroup.x, m_iNotifyGroupHeight,
               SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
  SetWindowPos(GetDlgItem(m_hWnd, IDC_ST_PLAYER_LIST), NULL, 0, 0,
               rc.right - m_ptPlayerList.x, m_iPlayerListHeight,
               SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
  SetWindowPos(m_pcTextWnd->m_hWnd, NULL, 0, 0, m_sizeSkin.cx,
               m_sizeSkin.cy + iDy, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
  GetClientRect(hMessages, &rcList);
  ListView_SetColumnWidth(hMessages, 0, rcList.right - rcList.left);
}

// Record the dialog's client rect and initial size, and where the controls
// that follow the bottom-right corner sit relative to it.
// FUNCTION: AOA_2_8_0 0x458AF0
// ?MeasureLayout@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::MeasureLayout() {
  RECT rcWnd;
  RECT rcSkin;

  GetClientRect(m_hWnd, &m_rcClient);
  GetWindowRect(m_hWnd, &rcWnd);
  m_sizeInit.cx = rcWnd.right - rcWnd.left;
  m_sizeInit.cy = rcWnd.bottom - rcWnd.top;
  MeasureAnchor(IDC_ST_CHAT_GROUP, &m_ptChatGroup, NULL);
  MeasureAnchor(IDC_ST_MESSAGE_LIST, &m_ptMessages, NULL);
  MeasureAnchor(IDC_ST_CHAT_EDIT, &m_ptChatEdit, &m_iChatEditHeight);
  MeasureAnchor(IDC_ST_NOTIFY_GROUP, &m_ptNotifyGroup, &m_iNotifyGroupHeight);
  MeasureAnchor(IDC_ST_PLAYER_LIST, &m_ptPlayerList, &m_iPlayerListHeight);
  MeasureAnchor(IDC_ST_PLAYER_LIST, &m_ptPlayerList, &m_iPlayerListHeight);
  GetClientRect(m_pcTextWnd->m_hWnd, &rcSkin);
  m_sizeSkin.cx = rcSkin.right - rcSkin.left;
  m_sizeSkin.cy = rcSkin.bottom - rcSkin.top;
}

// FUNCTION: AOA_2_8_0 0x458C00
// ?MeasureAnchor@CAOAStationDlg@@QAEXHPAUtagPOINT@@PAH@Z
void CAOAStationDlg::MeasureAnchor(int iCtrl, POINT* pOffset, int* piHeight) {
  RECT rc;
  POINT ptTopLeft;
  POINT ptBottomRight;

  HWND hItem = GetDlgItem(m_hWnd, iCtrl);
  GetWindowRect(hItem, &rc);
  ptTopLeft.x = rc.left;
  ptTopLeft.y = rc.top;
  ptBottomRight.x = rc.right;
  ptBottomRight.y = rc.bottom;
  ScreenToClient(m_hWnd, &ptTopLeft);
  ScreenToClient(m_hWnd, &ptBottomRight);
  int iX = m_rcClient.right - ptBottomRight.x + ptTopLeft.x;
  int iY = m_rcClient.bottom - ptBottomRight.y + ptTopLeft.y;
  pOffset->x = iX;
  pOffset->y = iY;
  if (piHeight) *piHeight = rc.bottom - rc.top;
  if (iCtrl == IDC_ST_CHAT_EDIT) m_ptChatEditPos = ptTopLeft;
}

// Chooses which players the list shows, and fills it.
// FUNCTION: AOA_2_8_0 0x458CC0
// ?SetListMode@CAOAStationDlg@@QAEXH@Z
void CAOAStationDlg::SetListMode(int iMode) {
  m_iListMode = iMode;
  if (iMode != PLAYERLIST_ALL) {
    if (iMode > PLAYERLIST_ALL && iMode <= PLAYERLIST_STATION)
      ListOnlinePlayers();
  } else
    ListAllPlayers();
}

// List every player the station has sent, from the comm object's store.
// FUNCTION: AOA_2_8_0 0x458D40
// ?ListAllPlayers@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::ListAllPlayers() {
  if (m_hWnd && m_hNotifyListWnd && g_pcComm) {
    CAOANotify* pNotify = g_pcComm->m_pcNotify;
    if (pNotify) {
      m_bFillingList = true;
      ListView_DeleteAllItems(m_hNotifyListWnd);
      SNotifyRecord cRecord;
      cRecord.ClearState();
      for (bool bMore = pNotify->FillNext(&cRecord, true); bMore;
           bMore = pNotify->FillNext(&cRecord, false)) {
        pNotify->GetRecord(&cRecord, cRecord.m_dwId);
        AddPlayer(&cRecord, PLAYERCHANGE_ALL);
      }
      m_bFillingList = false;
    }
  }
}

// Lists the players of the notify list that the mode lets through (AddPlayer).
// FUNCTION: AOA_2_8_0 0x458E40
// ?ListOnlinePlayers@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::ListOnlinePlayers() {
  if (m_hWnd && m_hNotifyListWnd && g_pcComm) {
    CAOANotify* pNotify = g_pcComm->m_pcNotify;
    if (pNotify) {
      ListView_DeleteAllItems(m_hNotifyListWnd);
      m_bFillingList = true;
      for (SNotifyRecord* p = pNotify->m_psFirst; p; p = p->m_psNext)
        AddPlayer(p, PLAYERCHANGE_ALL);
      m_bFillingList = false;
    }
  }
}

// Sorts the list of players by the column that was clicked.
// FUNCTION: AOA_2_8_0 0x458EA0
// ?ComparePlayers@@YGHJJJ@Z
int CALLBACK ComparePlayers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort) {
  if (g_pcComm == NULL || g_pcComm->m_pcNotify == NULL) return -1;
  CAOANotify* pNotify = g_pcComm->m_pcNotify;
  SNotifyRecord cRecord1;
  SNotifyRecord cRecord2;
  bool bOk = pNotify->GetRecord(&cRecord1, lParam1);
  if (!bOk) return -1;
  bOk = pNotify->GetRecord(&cRecord2, lParam2);
  if (!bOk) return -1;
  SListColumn* pColumn = (SListColumn*)lParamSort;
  bool bGreater = false;
  if (pColumn->m_dwColumn == PLAYERCOL_HANDLE) {
    if (pColumn->m_dwSort == SORT_BY_ID)
      bGreater = cRecord1.m_dwId > cRecord2.m_dwId;
    else
      bGreater = stricmp(cRecord1.m_cName.Str(), cRecord2.m_cName.Str()) > 0;
  } else if (pColumn->m_dwColumn == PLAYERCOL_SQUAD)
#if AOA_VERSION >= AOA_2_8_2
    bGreater = strcmp(cRecord1.m_acSquad, cRecord2.m_acSquad) > 0;
#else
    bGreater = (DWORD)cRecord1.m_iSquad > (DWORD)cRecord2.m_iSquad;
#endif
  else if (pColumn->m_dwColumn == PLAYERCOL_LOCATION)
    bGreater = cRecord1.m_iArena > cRecord2.m_iArena;
  else if (pColumn->m_dwColumn == PLAYERCOL_ONLINE)
    bGreater = cRecord1.m_usMinutesOnline > cRecord2.m_usMinutesOnline;
  if (pColumn->m_dwSort == SORT_UP)
    return bGreater ? 1 : -1;
  else
    return bGreater ? -1 : 1;
}

// FUNCTION: AOA_2_8_0 0x459060
// ?ClearPlayers@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::ClearPlayers() {
  if (m_hNotifyListWnd) ListView_DeleteAllItems(m_hNotifyListWnd);
}

// Adds a player's row to the notify list or updates the columns that
// iWhat names (PLAYERCHANGE_*), then keeps the list sorted.
// FUNCTION: AOA_2_8_0 0x459080
// ?AddPlayer@CAOAStationDlg@@UAEXPAUSNotifyRecord@@H@Z
void CAOAStationDlg::AddPlayer(SNotifyRecord* pPlayer, int iWhat) {
  if (!m_hNotifyListWnd) return;
  // is the player in the list that is shown?
  switch (m_iListMode) {
    case PLAYERLIST_SELECTED:
      if (pPlayer->m_iArena != m_iServer) return;
      break;
    case PLAYERLIST_ONLINE:
      if (pPlayer->m_iArena < 0) return;
      break;
    case PLAYERLIST_STATION:
      if (pPlayer->m_iArena != ARENA_STATION) return;
      break;
  }
#if AOA_VERSION >= AOA_2_8_2
  char acName[TEXT_LEN];
  char acText[TEXT_LEN];
#else
  CStr cText;
#endif
  // the row, a new one if there is none
  LV_FINDINFO sFind;
  memset(&sFind, 0, sizeof(sFind));
  sFind.flags = LVFI_PARAM;
  sFind.lParam = pPlayer->GetId();
  int iItem = ListView_FindItem(m_hNotifyListWnd, -1, &sFind);
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iItem;
  sItem.iSubItem = PLAYERCOL_HANDLE;
  sItem.lParam = pPlayer->GetId();
#if AOA_VERSION >= AOA_2_8_2
  strcpy(acName, pPlayer->m_cName.Str());
  sItem.pszText = acName;
#else
  cText = pPlayer->m_cName;
  sItem.pszText = cText.GetBuffer();
#endif
  DWORD dwNotify = g_cLoginInfo.GetNotify(pPlayer->GetId());
  bool bAdded = false;
  if (iItem < 0) {
    bAdded = true;
    sItem.iItem = ListView_GetItemCount(m_hNotifyListWnd);
    sItem.iItem = ListView_InsertItem(m_hNotifyListWnd, &sItem);
    if (dwNotify)
      ListView_SetItemState(m_hNotifyListWnd, sItem.iItem,
                            INDEXTOSTATEIMAGEMASK(CHECKED_IMAGE),
                            LVIS_STATEIMAGEMASK);
    if (m_bHasNotifySound && !m_bFillingList) {
      CGamePlayer* pSelf = g_pcWorld->m_acSelf[0].m_psPlayer;
      if (pSelf != NULL && pPlayer->GetId() != pSelf->m_dwId)
        PlaySound("NotifyAlert.wav", NULL, SND_FILENAME | SND_ASYNC);
    }
  } else
    ListView_SetItem(m_hNotifyListWnd, &sItem);
  bool bSorted = false;
  // the other columns, as far as they changed
  if (iWhat & PLAYERCHANGE_SQUAD) {
    sItem.mask = LVIF_TEXT;
    sItem.iSubItem = PLAYERCOL_SQUAD;
#if AOA_VERSION >= AOA_2_8_2
    sItem.pszText = pPlayer->m_acSquad;
#else
    CSquadInfo* pSquad =
        g_pcWorld->GetSquadMgr()->FindSquadById(pPlayer->m_iSquad);
    if (pSquad) {
      cText = pSquad->m_cName;
      sItem.pszText = cText.GetBuffer();
    } else
      sItem.pszText = "---";
#endif
    ListView_SetItem(m_hNotifyListWnd, &sItem);
    if (m_dwSortColumn == PLAYERCOL_SQUAD) {
      SortPlayers(PLAYERCOL_SQUAD);
      bSorted = true;
    }
  }
  if (iWhat & PLAYERCHANGE_ARENA) {
    sItem.mask = LVIF_TEXT;
    sItem.iSubItem = PLAYERCOL_LOCATION;
    SArenaInfo* pArena = g_pcComm->GetAOANotify()->FindArena(pPlayer->m_iArena);
#if AOA_VERSION >= AOA_2_8_2
    if (pArena)
      strcpy(acText, pArena->m_cName.Str());
    else
      strcpy(acText, "Offline");
    sItem.pszText = acText;
#else
    if (pArena)
      cText = pArena->m_cName;
    else
      cText = "Offline";
    sItem.pszText = cText.GetBuffer();
#endif
    ListView_SetItem(m_hNotifyListWnd, &sItem);
    if (m_dwSortColumn == PLAYERCOL_LOCATION) {
      SortPlayers(PLAYERCOL_LOCATION);
      bSorted = true;
    }
    if (m_bHasNotifySound && pPlayer->m_iArena != ARENA_OFFLINE) {
      if (dwNotify == NOTIFY_ONLINE)
        PlaySound(NOTIFY_SOUND_FILE, NULL, SND_FILENAME | SND_ASYNC);
      else if (dwNotify == NOTIFY_SELECTED) {
        if (pPlayer->m_iArena == m_iServer)
          PlaySound(NOTIFY_SOUND_FILE, NULL, SND_FILENAME | SND_ASYNC);
      } else if (dwNotify == NOTIFY_STATION) {
        if (pPlayer->m_iArena == ARENA_STATION)
          PlaySound(NOTIFY_SOUND_FILE, NULL, SND_FILENAME | SND_ASYNC);
      }
    }
  }
  if (iWhat & PLAYERCHANGE_MINUTES) {
    sItem.mask = LVIF_TEXT;
    sItem.iSubItem = PLAYERCOL_ONLINE;
#if AOA_VERSION >= AOA_2_8_2
    sprintf(acText, "%d", pPlayer->m_usMinutesOnline);
    sItem.pszText = acText;
#else
    cText.Format("%d", pPlayer->m_usMinutesOnline);
    sItem.pszText = cText.GetBuffer();
#endif
    ListView_SetItem(m_hNotifyListWnd, &sItem);
    if (m_dwSortColumn == PLAYERCOL_ONLINE) {
      SortPlayers(PLAYERCOL_ONLINE);
      bSorted = true;
    }
  }
  if (bAdded && !bSorted) SortPlayers(m_dwSortColumn);
}

// In the station list mode the record is fetched again and re-added (the
// list view updates the existing row); otherwise the row is dropped.
// FUNCTION: AOA_2_8_0 0x459510
// ?RemovePlayer@CAOAStationDlg@@UAEXK@Z
void CAOAStationDlg::RemovePlayer(DWORD dwId) {
  if (m_hNotifyListWnd) {
    if (m_iListMode == PLAYERLIST_ALL) {
      SNotifyRecord cRecord;
      CAOANotify* pNotify = g_pcComm->m_pcNotify;
      pNotify->GetRecord(&cRecord, dwId);
      AddPlayer(&cRecord, PLAYERCHANGE_ALL);
    } else {
      LV_FINDINFO sFind;
      memset(&sFind, 0, sizeof(sFind));
      sFind.flags = LVFI_PARAM;
      sFind.lParam = dwId;
      int iItem = ListView_FindItem(m_hNotifyListWnd, -1, &sFind);
      if (iItem >= 0) ListView_DeleteItem(m_hNotifyListWnd, iItem);
    }
  }
}

// Arena list controls (OnArenaUpdate).

// Show an arena's row (name, address, number of players) in the arena list,
// adding it when new; the first one added becomes the selected server.
// The entry with number 0 brings only the number of all players.
// FUNCTION: AOA_2_8_0 0x459600
// ?OnArenaUpdate@CAOAStationDlg@@UAEXPAUSArenaInfo@@_N@Z
void CAOAStationDlg::OnArenaUpdate(SArenaInfo* pcArena, bool bNew) {
  if (m_hWnd) {
    if (pcArena->m_dwId == 0u) {
      SetDlgItemInt(m_hWnd, IDC_SRV_TOTAL_PLAYERS, pcArena->m_iPlayers, FALSE);
      return;
    }
    HWND hList = GetDlgItem(m_hWnd, IDC_SRV_LIST);
    if (hList) {
      CStr cText;
      LV_FINDINFO sFind;
      memset(&sFind, 0, sizeof(sFind));
      sFind.flags = LVFI_PARAM;
      sFind.lParam = pcArena->m_dwId;
      int iItem = ListView_FindItem(hList, -1, &sFind);
      LV_ITEM sItem;
      memset(&sItem, 0, sizeof(sItem));
      sItem.iSubItem = SERVERCOL_NAME;
      sItem.lParam = pcArena->m_dwId;
      sItem.mask = LVIF_TEXT | LVIF_PARAM;
      sItem.iItem = iItem;
      cText = pcArena->m_cName;
      sItem.pszText = cText.m_pcStr;
      if (iItem < 0) {
        sItem.iItem = ListView_GetItemCount(hList);
        sItem.iItem = ListView_InsertItem(hList, &sItem);
        if (m_iServer < 0) {
          ListView_SetItemState(hList, sItem.iItem, (UINT)-1,
                                LVIS_SELECTED | LVIS_FOCUSED);
          m_iServer = pcArena->m_dwId;
        }
      } else
        ListView_SetItem(hList, &sItem);
      if (pcArena->m_dwId == (DWORD)m_iServer)
        SetDlgItemInt(m_hWnd, IDC_SRV_ARENA_PLAYERS, pcArena->m_iPlayers,
                      FALSE);
      SetDlgItemInt(m_hWnd, IDC_SRV_TOTAL_PLAYERS2,
                    g_pcComm->GetAOANotify()->GetTotalPlayers(), FALSE);
      sItem.mask = LVIF_TEXT;
      sItem.iSubItem = SERVERCOL_IP;
      cText = pcArena->m_cHost;
      sItem.pszText = cText.m_pcStr;
      ListView_SetItem(hList, &sItem);
      sItem.mask = LVIF_TEXT;
      sItem.iSubItem = SERVERCOL_PLAYERS;
      cText.Format("%d", pcArena->m_iPlayers);
      sItem.pszText = cText.m_pcStr;
      ListView_SetItem(hList, &sItem);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x459860
// ?RemoveArena@CAOAStationDlg@@UAEXPAUSArenaInfo@@@Z
void CAOAStationDlg::RemoveArena(SArenaInfo* pcArena) {
  if (m_hWnd) {
    CStr cUnused;  // with the early return, this is what leaves the original's
                   // EH frame
    if (m_iServer == (int)pcArena->m_dwId) m_iServer = -1;
    HWND hList = GetDlgItem(m_hWnd, IDC_SRV_LIST);
    if (!hList) return;
    LV_FINDINFO sFind;
    memset(&sFind, 0, sizeof(sFind));
    sFind.flags = LVFI_PARAM;
    sFind.lParam = pcArena->m_dwId;
    int iItem = ListView_FindItem(hList, -1, &sFind);
    if (iItem >= 0) ListView_DeleteItem(hList, iItem);
  }
}

// The messages of the day (SSavedMotd records): append them to
// <name>\\<name>.motd.
// FUNCTION: AOA_2_8_0 0x459900
// ?OnDataReceived@CAOAStationDlg@@UAEXHPBXIH@Z
void CAOAStationDlg::OnDataReceived(int iUnused, const void* pvData,
                                    unsigned int uSize, int iType) {
  if (iType == JOB_MOTD) {
    g_cLog.Printf(
        "CAOAStationDlg::OnDataReceived, Message Received continuing");
    if (uSize > 0u) MessageBox(NULL, "You've got Messages", GAME_TITLE, MB_OK);
    g_cLog.Printf(
        "CAOAStationDlg::OnDataReceived, Messages contained within "
        "counting...");
    unsigned int uCount = uSize / sizeof(SSavedMotd);
    CStr cPath;
    cPath.Format(MOTD_PATH, g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
    g_cLog.Printf("CAOAStationDlg::OnDataReceived, Creating/Opening File");
    FILE* pFile = fopen(cPath.Str(), "a+");
    g_cLog.Printf("CAOAStationDlg::OnDataReceived, Writing to File");
    fwrite(pvData, sizeof(SSavedMotd), uCount, pFile);
    g_cLog.Printf("CAOAStationDlg::OnDataReceived, Closing File");
    fclose(pFile);
  }
}
#define IDC_ST_OPTIONS 0x405      // "More Options...", up to 2.3.1
#define IDC_GFX_DEBUG 0x43D       // "Gfx Debug": play in a window
#define IDC_ST_PLAYER_INFO 0x465  // station window
#define IDC_ST_SQUAD_COMBO 0x465  // squad manager
#define PASSWORD_LEN 31
#define IDC_ST_FIND_LIST 0x468    // find pane results
#define IDC_ST_MOTD_LIST 0x45A    // squad pane: message-of-the-day list
#define IDC_ST_ROSTER_LIST 0x45C  // squad pane: roster list
#define IDC_ST_DENY_INVITES 0x452
#define IDC_ST_CLEAR_SELECTED 0x453      // squad manager
#define IDC_ST_DENY_SOLICITATIONS 0x453  // roster
#define IDC_ST_EXPEL_MEMBER 0x444        // roster page buttons
#define IDC_ST_SET_LEADER 0x445
#define IDC_ST_ROSTER_ANCHOR 0x470  // where the roster pane sits
#define IDC_ST_INVITE 0x469         // find pane buttons
#define IDC_ST_SOLICIT 0x46A
#define IDC_ST_SQUAD_INFO 0x46B
#define IDC_ST_FIND_SQUADS 0x46F   // find pane: search squads (else players)
#define IDC_ST_FIND_GO 0x46D       // find pane: search
#define IDC_ST_FIND_PLAYERS 0x46E  // find pane: search players
#define IDC_ST_FIND_ANCHOR 0x471   // where the find pane sits
#define IDC_ST_FIND_EDIT 0x476
#define IDC_ST_ACCEPT_REQUEST 0x44F  // of the MOTD pane, by what they do
#define IDC_ST_DENY_REQUEST 0x450
#define IDC_ST_CLEAR_REQUESTS 0x451
#define IDC_ST_RETIRE_SQUAD 0x443
#define IDC_ST_NEW_SQUAD 0x466
#define IDC_ST_LEAVE_SQUAD 0x467
#define IDC_ST_SQUAD_NAME 0x478  // roster pane, up to 2.3.1: the squad's name
#define IDC_ST_MY_SQUAD 0x47A    // roster pane, up to 2.3.1: show the own squad
// these four stand in no dialog of any build, and nothing reads their choice
#define IDC_ST_RADIO1 0x479
#define IDC_ST_RADIO2 0x47A
#define IDC_ST_RADIO3 0x47B
#define IDC_ST_RADIO4 0x47C
// the button "Reset HUD" of the options dialog is 0x48D, so nothing sends this
#define IDC_ST_RESET_HUD 0x490
// More options dialog.
#define IDC_OPT_GRAPHICS 0x3F6
// New squad, user info and new handle dialogs.
#define IDC_ST_DISPOSITION_FRAME 0x472
#define IDC_ST_FIND_DISPOSITION 0x46C  // find pane, up to 2.3.1
#define IDC_ST_NOT_THERE_474 0x474     // in no dialog of the squad window
#define IDC_NEW_SQUAD_NAME 0x473
#define IDC_NEW_SQUAD_LEADER 0x475
#define IDC_INFO_LIST 0x47F
#define IDC_INFO_HANDLE 0x482
#define IDC_NEW_HANDLE_NAME 0x442
#define IDC_NEW_HANDLE_CANCEL 0x443
#define IDC_NEW_HANDLE_EMAIL 0x473
#define IDC_NEW_HANDLE_PASSWORD 0x475
#define IDC_NEW_HANDLE_REQUEST 0x4A7

#define IDD_BUG_REPORT 0x83
#define IDD_ST_PLAYER_INFO 0x8A
#define IDD_ST_OPTIONS 0x8B
#define IDD_ST_ADD_HANDLE 0x93

BOOL CALLBACK BugReportDlgProc(HWND, UINT, WPARAM, LPARAM);    // 0x45B4C0
BOOL CALLBACK UserInfoDlgProc(HWND, UINT, WPARAM, LPARAM);     // 0x45EB30
BOOL CALLBACK OptionsDlgProc(HWND, UINT, WPARAM, LPARAM);      // 0x45F220
BOOL CALLBACK NewHandleDlgProc(HWND, UINT, WPARAM, LPARAM);    // 0x45F690
BOOL CALLBACK OuterchangeDlgProc(HWND, UINT, WPARAM, LPARAM);  // 0x45F8F0

// GLOBAL: AOA_2_8_0 0x5E35E0
SAccountInfo g_sAcctInfo;
#include "AOALoginDlg.h"
#include "Joystick.hpp"

// GLOBAL: AOA_2_8_0 0x5E36E8
int g_eStationRadio;
// GLOBAL: AOA_2_8_0 0x5E37F0
HWND g_hStationCtl = NULL;  // control of the last WM_COMMAND
// GLOBAL: AOA_2_8_0 0x5E37F4
HWND g_hDeviceCombo = NULL;
// GLOBAL: AOA_2_8_0 0x5E37F8
HWND g_hModeCombo = NULL;
// GLOBAL: AOA_2_8_0 0x5E37FC
HWND g_hBugReportButton = NULL;
// GLOBAL: AOA_2_8_0 0x5E3800
HWND g_hSquadCombo = NULL;

// Tells from now on when the player comes online, and plays the sound once.
inline void CAOAStationDlg::SetPlayerNotify(int iId) {
  g_cLoginInfo.SetNotify(iId, NOTIFY_ONLINE);
  if (m_bHasNotifySound)
    PlaySound(NOTIFY_SOUND_FILE, NULL, SND_ASYNC | SND_FILENAME);
}

// Whether the check box of a list view item is set, from its state bits.
#define CHECKED_SHIFT 13  // the bit that only CHECKED_IMAGE has

// Whether the box of a list row is checked, from the state of the row.
static inline bool IsItemChecked(UINT uState) {
  return (uState >> CHECKED_SHIFT) & 1u;
}

// Sets up the message list and its one column.
inline void CAOAStationDlg::InitMessages(HWND hWnd) {
  m_hMessageList = GetDlgItem(hWnd, IDC_ST_MESSAGE_LIST);
  if (!g_pcWorld->m_acSelf[0].IsOnline()) {
    EnableControl(hWnd, IDC_ST_MESSAGE_LIST, FALSE);
    EnableControl(hWnd, IDC_ST_CHAT_EDIT, FALSE);
  }
  RECT rc;
  GetClientRect(m_hMessageList, &rc);
  LVCOLUMN cColumn;
  cColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  cColumn.iSubItem = 0;
  cColumn.pszText = "Message";
  cColumn.cx = rc.right - rc.left;
  ListView_InsertColumn(m_hMessageList, 0, &cColumn);
}

// The station dialog: arenas, players, chat and the settings.
// FUNCTION: AOA_2_8_0 0x459A50
// ?StationDlgProc@@YGJPAUHWND__@@IIJ@Z
LRESULT CALLBACK StationDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam) {
  CAOAGfx* pGfx = g_pcScene->m_pcGfx;
  CPrefs* pPrefs = g_pcWorld->m_pcPrefs;
  WORD wNotify = HIWORD(wParam);

  switch (uMsg) {
    case WM_INITDIALOG: {
      CStr cTitle;
      cTitle.Format("Ace of Angels (v%d.%d.%d Beta) : %s", g_iVersionMajor,
                    g_iVersionMinor, g_iVersionBuild,
                    g_cLoginInfo.m_cName.Str());
      if (g_cLoginInfo.IsNewAccount()) cTitle += (" : Tutorial Mode");
      SetWindowText(hWnd, cTitle.Str());
      if (g_pcAOAStationDlg != NULL) {
        g_pcAOAStationDlg->InitControls(hWnd);
        g_pcAOAStationDlg->InitMessages(hWnd);
      }
      // the display: only what was used last, until the player asks to detect
      g_hDeviceCombo = GetDlgItem(hWnd, IDC_OPT_DEVICE);
      g_hModeCombo = GetDlgItem(hWnd, IDC_OPT_MODE);
      g_hBugReportButton = GetDlgItem(hWnd, IDC_ST_BUG_REPORT);
      g_hSquadCombo = GetDlgItem(hWnd, IDC_PRF_SQUAD);
      ComboBox_AddString(g_hDeviceCombo, g_cLoginInfo.m_cDevice.Str());
      ComboBox_AddString(g_hModeCombo, g_cLoginInfo.m_cResolution.Str());
      g_pcAOAStationDlg->FillDisplayCombos();
      if (!g_cLoginInfo.IsOffline())
        EnableWindow(GetDlgItem(hWnd, IDC_ST_BUG_REPORT), TRUE);
      // the ways to fly; without a joystick the list starts with the mouse
      if (g_cJoystick.m_dwOptions & JOY_READY) {
        int i = SendDlgItemMessage(hWnd, IDC_OPT_FLIGHT_CONTROL, CB_ADDSTRING,
                                   0u, (LPARAM) "Joystick");
        SendDlgItemMessage(hWnd, IDC_OPT_FLIGHT_CONTROL, CB_SETITEMDATA, i,
                           FLIGHT_JOYSTICK);
      }
      int i = SendDlgItemMessage(hWnd, IDC_OPT_FLIGHT_CONTROL, CB_ADDSTRING, 0u,
                                 (LPARAM) "Mouse");
      SendDlgItemMessage(hWnd, IDC_OPT_FLIGHT_CONTROL, CB_SETITEMDATA, i,
                         FLIGHT_MOUSE);
      i = SendDlgItemMessage(hWnd, IDC_OPT_FLIGHT_CONTROL, CB_ADDSTRING, 0u,
                             (LPARAM) "Keyboard only");
      SendDlgItemMessage(hWnd, IDC_OPT_FLIGHT_CONTROL, CB_SETITEMDATA, i,
                         FLIGHT_KEYBOARD);
      if (g_cJoystick.m_dwOptions & JOY_READY) {
        if (g_cLoginInfo.IsJoystick())
          SendDlgItemMessage(hWnd, IDC_OPT_FLIGHT_CONTROL, CB_SETCURSEL, 0u, 0);
        else
          SendDlgItemMessage(
              hWnd, IDC_OPT_FLIGHT_CONTROL, CB_SETCURSEL,
              g_cLoginInfo.IsMouseFlight() ? FLIGHT_MOUSE : FLIGHT_KEYBOARD, 0);
      } else
        SendDlgItemMessage(hWnd, IDC_OPT_FLIGHT_CONTROL, CB_SETCURSEL,
                           !g_cLoginInfo.IsMouseFlight(), 0);
      g_pcAOAStationDlg->MeasureLayout();
      g_pcAOAStationDlg->m_pcMotdDlg->Open("Messages", NULL, 0);
      g_pcAOAStationDlg->m_pcMotdDlg->Request();
      return STATION_DEFAULT;
    }

    case WM_NOTIFY: {
      NMHDR* pHdr = (NMHDR*)lParam;
      // every link in the text opens the manual, whatever it says
      if (pHdr->code == EN_LINK && ((ENLINK*)lParam)->msg == WM_LBUTTONDOWN) {
        ENLINK* pLink = (ENLINK*)lParam;
        CStr cLink;
        g_pcAOAStationDlg->GetTextWnd()->GetTextRange(&cLink, pLink->chrg.cpMin,
                                                      pLink->chrg.cpMax);
        WCHAR awUrl[LINE_LEN];
        MultiByteToWideChar(
            CP_ACP, 0u, "http://www.aceofangels.com/manual/manualframes.html",
            -1, awUrl, LINE_LEN);
        IBindCtx* pBind = NULL;
        CreateBindCtx(0u, &pBind);
        if (pBind != NULL) {
          HlinkSimpleNavigateToString(awUrl, NULL, NULL, NULL, pBind, NULL,
                                      HLNF_OPENINNEWWINDOW, 0u);
          pBind->Release();
        }
      }
      switch (wParam) {
        // an arena was picked: show who is in it
        case IDC_SRV_LIST: {
          NMLISTVIEW* pList = (NMLISTVIEW*)lParam;
          if (pHdr->code == LVN_ITEMCHANGED && pList->iItem >= 0 &&
              (pList->uNewState & LVIS_SELECTED) && g_pcAOAStationDlg != NULL) {
            Button_SetCheck(GetDlgItem(hWnd, IDC_SRV_SHOW_ALL), BST_UNCHECKED);
            Button_SetCheck(GetDlgItem(hWnd, IDC_SRV_SHOW_SELECTED),
                            BST_UNCHECKED);
            Button_SetCheck(GetDlgItem(hWnd, IDC_SRV_SHOW_STATION),
                            BST_UNCHECKED);
            Button_SetCheck(GetDlgItem(hWnd, IDC_SRV_SHOW_ONLINE), BST_CHECKED);
            g_pcAOAStationDlg->SetServer(pList->lParam);
            SArenaInfo* pArena =
                g_pcComm->GetAOANotify()->FindArena(pList->lParam);
            CStr cText;
            cText.Format("Arena: %s selected.", pArena->m_cName.Str());
            SetDlgItemText(hWnd, IDC_STATUS, cText);
            g_pcAOAStationDlg->SetListMode(PLAYERLIST_ONLINE);
          }
          break;
        }
        // a click on a heading sorts; a box tells who to watch for
        case IDC_ST_PLAYER_LIST: {
          NMLISTVIEW* pList = (NMLISTVIEW*)lParam;
          if (pHdr->code == LVN_COLUMNCLICK && pList->iItem == -1 &&
              g_pcAOAStationDlg != NULL)
            g_pcAOAStationDlg->OnColumnClick(pList->iSubItem);
          if (pHdr->code == LVN_ITEMCHANGED &&
              ((pList->uNewState ^ pList->uOldState) & LVIS_STATEIMAGEMASK) !=
                  0u &&
              (pList->uOldState & LVIS_STATEIMAGEMASK) != 0u) {
            if (IsItemChecked(pList->uNewState))
              g_pcAOAStationDlg->SetPlayerNotify(pList->lParam);
            else
              g_cLoginInfo.SetNotify(pList->lParam, NOTIFY_NEVER);
          }
          break;
        }
      }
      break;
    }

    case WM_SIZE:
      if (g_pcAOAStationDlg != NULL) g_pcAOAStationDlg->Resize();
      break;

    case WM_CLOSE:
      if (g_pcAOAStationDlg == NULL) return STATION_DEFAULT;
      g_pcAOAStationDlg->Shutdown();
      break;

    case WM_SIZING:
      if (g_pcAOAStationDlg != NULL) g_pcAOAStationDlg->OnSizing((RECT*)lParam);
      break;

    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) {
        EndDialog(hWnd, 1);
        g_bQuit = true;
        return 0;
      }
      break;

    case WM_COMMAND:
      g_hStationCtl = (HWND)lParam;
      SetDlgItemText(hWnd, IDC_STATUS, " ");
      switch (LOWORD(wParam)) {
        case IDC_ST_QUIT:
          if (wNotify == BN_CLICKED) {
            g_pcComm->m_bResumeFlight = false;
            g_pcAOAStationDlg->StoreDisplay();
            EndDialog(hWnd, 1);
            g_bQuit = true;
            return 0;
          }
          break;

        // fills the lists of devices and modes
        case IDC_OPT_DETECT:
          if (wNotify == BN_CLICKED && IsWindowEnabled(g_hStationCtl)) {
            SetDlgItemText(hWnd, IDC_STATUS,
                           "Detecting hardware capabilities...");
            EnableWindow(g_hStationCtl, FALSE);
            EnableWindow(g_hDeviceCombo, TRUE);
            EnableWindow(g_hModeCombo, TRUE);
            pGfx->FillDeviceCombo(g_hDeviceCombo, 0);
            SetDlgItemText(hWnd, IDC_STATUS, "Initializing device...");
            HWND hMain = g_hMain;
            if (!pGfx->InitDevice(hMain, 0, GFXMODE_NORMAL)) {
              MessageBox(hWnd,
                         "Enable to inititalize DirectX. Please send "
                         "aoa.log,\nGfxDx6.log and "
                         "Report.log files from game directory\nto "
                         "support@aceofangels.com.",
                         "Init Error", MB_OK);
              FreeAppResources();
              exit(EXIT_FAILURE);
            }
            CStr cMode(g_cLoginInfo.m_cResolution);
            pGfx->FillModeCombo(g_hModeCombo, &cMode);
            SetDlgItemText(hWnd, IDC_STATUS, "Select Display characteristics");
            break;
          }
          break;

        case IDC_OPT_FLIGHT_CONTROL:
          switch (wNotify) {
            case CBN_SELCHANGE: {
              int iSel =
                  SendDlgItemMessage(hWnd, LOWORD(wParam), CB_GETCURSEL, 0u, 0);
              int iControl = SendDlgItemMessage(hWnd, LOWORD(wParam),
                                                CB_GETITEMDATA, iSel, 0);
              if (iControl == FLIGHT_JOYSTICK) {
                g_cLoginInfo.SetMouseFlight(false);
                g_cLoginInfo.SetJoystick(true);
                SetDlgItemText(hWnd, IDC_STATUS,
                               "Setting flight control: Joystick.");
                return 0;
              }
              if (iControl == FLIGHT_MOUSE) {
                g_cLoginInfo.SetJoystick(false);
                g_cLoginInfo.SetMouseFlight(true);
                SetDlgItemText(hWnd, IDC_STATUS,
                               "Setting flight control: Mouse.");
                MessageBox(
                    hWnd,
                    "In mouse flight mode, the mouse movement effects your "
                    "fighters "
                    "orientation\nto show the mouse cursor which allows "
                    "manipulation "
                    "of items on your display\nhold down the <Shift> key.",
                    "Message", MB_OK);
                return 0;
              }
              if (iControl == FLIGHT_KEYBOARD) {
                g_cLoginInfo.SetJoystick(false);
                g_cLoginInfo.SetMouseFlight(false);
                SetDlgItemText(hWnd, IDC_STATUS,
                               "Setting flight control: Keyboard only.");
                return 0;
              }
            }
          }
          break;

        case IDC_OPT_DEVICE:
          switch (wNotify) {
            case CBN_SELCHANGE: {
              int iDevice = ComboBox_GetItemData(
                  g_hDeviceCombo, ComboBox_GetCurSel(g_hDeviceCombo));
              g_cLog.Printf("Device Selected: %d", iDevice);
              pGfx->InitDevice(g_hMain, iDevice, GFXMODE_NORMAL);
              pGfx->EnumModes();
              pGfx->FillModeCombo(g_hModeCombo, &CStr(pPrefs->m_acMode));
              g_cLog.Printf("Init Done");
              return 0;
            }
          }
          break;

        case IDC_OPT_MODE:
          switch (wNotify) {
            case CBN_SELCHANGE:
              g_pcWorld->ResetHud();
              SetDlgItemText(hWnd, IDC_STATUS,
                             "Gfx mode changed (Hud is Reset).");
              return 0;
          }
          break;

        case IDC_ST_OPTIONS:
          DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ST_OPTIONS), hWnd,
                         OptionsDlgProc, 0);
          return 0;

        case IDC_PRF_SQUAD:
          switch (wNotify) {
            case CBN_SELCHANGE:
              g_pcAOAStationDlg->OnSquadPicked(SQUADCOMBO_MAIN);
              return 0;
          }
          break;

        // another name of the same account
        case IDC_PRF_HANDLE:
          if (wNotify == CBN_SELCHANGE) {
            char acHandle[HANDLE_ROOM];
            GetDlgItemText(hWnd, IDC_PRF_HANDLE, acHandle, PLAYER_HANDLE_LEN);
            g_cLog.Printf("StationDlgProc: switching to [%s]", acHandle);
            g_pcComm->SendSwitchToAlias(acHandle);
            return 0;
          }
          break;

        // into the arena, if the player may
        case IDC_ST_PLAY:
          if (g_pcAOAStationDlg != NULL) {
            char acHandle[PLAYER_HANDLE_LEN];
            if (!g_cLoginInfo.IsOffline()) {
              GetDlgItemText(hWnd, IDC_PRF_HANDLE, acHandle, sizeof(acHandle));
              int iServer = g_pcAOAStationDlg->m_iServer;
              if (g_pcComm->m_pcNotify == NULL) break;
              if (g_pcComm->GetAOANotify()->FindArena(iServer) == NULL) break;
              if (g_pcWorld == NULL) break;
              if (g_pcWorld->GetSelf()->GetPlayer() == NULL) break;
              g_pcComm->GetAOANotify()->FindArena(iServer);
              CAOANotify* pNotify = g_pcComm->GetAOANotify();
              CGamePlayer* pPlayer = g_pcWorld->GetSelf()->GetPlayer();
              if (pNotify->FindArena(iServer)->m_iMinLevel >
                  pPlayer->m_ucLevel) {
                char acMsg[] =
                    "This Server is restricted to Outerchange players only. We "
                    "are "
                    "still accepting applications to join the outerchange, "
                    "please "
                    "click on the 'Outerchange' button and fill out the form "
                    "if you "
                    "are interested in joining.";
                MessageBox(hWnd, acMsg, "Access Restriction", MB_ICONHAND);
                return 0;
              }
              g_pcWorld->SetArenaMinLevel(
                  g_pcComm->GetAOANotify()->FindArena(iServer)->m_iMinLevel);
              g_pcWorld->SetArenaMinLevel(
                  g_pcComm->GetAOANotify()->FindArena(iServer)->m_iMinLevel);
            }
            if (strcmp(acHandle, "") == 0 && !g_cLoginInfo.IsOffline()) {
              MessageBox(hWnd,
                         "Please select a handle first, with the \"ADD "
                         "HANDLE\" button",
                         "Access Restriction", MB_ICONHAND);
              return 0;
            }
            if (wNotify == BN_CLICKED) {
              bool bFullScreen = IsDlgButtonChecked(hWnd, IDC_GFX_DEBUG) == 0u;
              g_pcAOAStationDlg->LoginArena(bFullScreen);
              return 0;
            }
          }
          break;

        case IDC_ST_BUG_REPORT:
          if (wNotify == BN_CLICKED && g_pcAOAStationDlg != NULL) {
            HWND hParent = g_pcAOAStationDlg->m_hWnd;
            DialogBoxParam((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                           MAKEINTRESOURCE(IDD_BUG_REPORT), hParent,
                           BugReportDlgProc, 0);
            return 0;
          }
          break;

        case IDC_BTN_SQUADMGR:
          if (wNotify == BN_CLICKED && g_pcAOAStationDlg != NULL) {
            g_pcAOAStationDlg->ShowSquadMgr();
            ShowWindow(g_pcAOAStationDlg->m_hSquadMgrWnd, SW_SHOW);
            return 0;
          }
          break;

        case IDC_ST_CHANGE_PASSWORD:
          if (wNotify == BN_CLICKED) {
            EnableControl(hWnd, IDC_PRF_OLD_PASSWORD, TRUE);
            EnableControl(hWnd, IDC_PRF_NEW_PASSWORD, TRUE);
            EnableControl(hWnd, IDC_PRF_CONFIRM_PASSWORD, TRUE);
            EnableControl(hWnd, IDC_ST_COMMIT, TRUE);
            return 0;
          }
          break;

        // the new password
        case IDC_ST_COMMIT:
          if (wNotify == BN_CLICKED) {
            CStr cOld(PASSWORD_ROOM, true);
            GetDlgItemText(hWnd, IDC_PRF_OLD_PASSWORD, cOld.GetBuffer(),
                           PASSWORD_LEN);
            cOld.UpdateLength();
            CStr cNew(PASSWORD_ROOM, true);
            GetDlgItemText(hWnd, IDC_PRF_NEW_PASSWORD, cNew.GetBuffer(),
                           PASSWORD_LEN);
            cNew.UpdateLength();
            CStr cConfirm(PASSWORD_ROOM, true);
            GetDlgItemText(hWnd, IDC_PRF_CONFIRM_PASSWORD, cConfirm.GetBuffer(),
                           PASSWORD_LEN);
            cConfirm.UpdateLength();
            if (strcmp(cNew.Str(), cConfirm.Str()) != 0) {
              MessageBox(hWnd, "You seemed to have mistyped your new password.",
                         "Try Again", MB_OK);
              break;
            }
            CGamePlayer* pPlayer = g_pcWorld->GetSelf()->GetPlayer();
            g_pcComm->ChangePassword(pPlayer->m_dwId, cOld, cNew);
            CAOAStationDlg* pDlg = g_pcAOAStationDlg;
            g_pcWorld->GetSquadMgr()->AddListener(pDlg);
            g_pcComm->AddChatListener(pDlg);
            EnableControl(hWnd, IDC_PRF_OLD_PASSWORD, FALSE);
            EnableControl(hWnd, IDC_PRF_NEW_PASSWORD, FALSE);
            EnableControl(hWnd, IDC_PRF_CONFIRM_PASSWORD, FALSE);
            EnableControl(hWnd, IDC_ST_COMMIT, FALSE);
            break;
          }
          break;

        // the trading part; players of a low level can only apply for it
        case IDC_ST_OUTERCHANGE:
          if (wNotify == BN_CLICKED) {
#if AOA_VERSION >= AOA_2_9_2
            if (g_pcWorld->GetSelf()->GetPlayer() != NULL &&
                g_pcAOAStationDlg != NULL) {
#else
            if (g_pcWorld->GetSelf()->GetPlayer() == NULL ||
                g_pcWorld->GetSelf()->GetPlayer()->m_ucLevel <
                    OUTERCHANGE_LEVEL) {
              if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ACCOUNT_INFO),
                                 g_hMain, OuterchangeDlgProc, 0) == IDOK) {
                MessageBox(g_hMain,
                           "Your account will be considered within 24 hours",
                           "Info", MB_OK);
                g_pcComm->CancelAccount(&g_sAcctInfo);
                return 0;
              }
            } else if (g_pcAOAStationDlg != NULL) {
#endif
              g_pcAOAStationDlg->m_pcOuterchangeDlg->Open("El Outerchango",
                                                          NULL, 0);
              g_pcAOAStationDlg->m_pcOuterchangeDlg->Show();
              return 0;
            }
          }
          break;

        case IDC_ST_MESSAGES:
          if (wNotify == BN_CLICKED && g_pcAOAStationDlg != NULL) {
            g_pcAOAStationDlg->m_pcMotdDlg->ListMessages();
            g_pcAOAStationDlg->m_pcMotdDlg->Show();
            return 0;
          }
          break;

        case IDC_ST_PLAYER_INFO:
          if (wNotify == BN_CLICKED && g_pcAOAStationDlg != NULL) {
            HWND hParent = g_pcAOAStationDlg->m_hWnd;
            DialogBoxParam((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                           MAKEINTRESOURCE(IDD_ST_PLAYER_INFO), hParent,
                           UserInfoDlgProc, 0);
            return 0;
          }
          break;

        // picks the first player who fits what was typed so far
        case IDC_ST_FIND_EDIT:
          if (wNotify == EN_CHANGE) {
            char* pcText = new char[LINE_LEN + 1];
            *pcText = '\0';
            GetDlgItemText(hWnd, IDC_ST_FIND_EDIT, pcText, LINE_LEN);
            if (pcText != NULL) {
              if (*pcText != '\0' && g_pcAOAStationDlg != NULL) {
                HWND hColumn = GetDlgItem(hWnd, IDC_ST_FIND_COLUMN);
                int iColumn =
                    ComboBox_GetItemData(hColumn, ComboBox_GetCurSel(hColumn));
                if (iColumn != -1)
                  g_pcAOAStationDlg->SelectPlayer(iColumn, pcText);
              }
              delete pcText;
              return 0;
            }
          }
          break;

        // a second line means that Enter was pressed: send the first
        case IDC_ST_CHAT_EDIT:
          if (wNotify == EN_CHANGE &&
              SendDlgItemMessage(hWnd, LOWORD(wParam), EM_GETLINECOUNT, 0u, 0) >
                  1) {
            char acText[TEXT_LEN];
            GetDlgItemText(hWnd, LOWORD(wParam), acText,
                           TEXT_LEN - LINE_END_LEN);
            if (strlen(acText) > LINE_END_LEN) {
              acText[strlen(acText) - LINE_END_LEN] = '\0';
              g_pcComm->SendChatTextToStation(
                  g_pcWorld->GetSelf()->GetPlayer()->m_dwId, acText, 0u);
            }
            SendDlgItemMessage(hWnd, LOWORD(wParam), EM_SETSEL, 0u, -1);
            SendDlgItemMessage(hWnd, LOWORD(wParam), EM_REPLACESEL, 0u,
                               (LPARAM) "");
            return 0;
          }
          break;

        case IDC_OPT_SOUND:
          g_cLoginInfo.SetSound(IsDlgButtonChecked(hWnd, LOWORD(wParam)) ==
                                BST_CHECKED);
          return 0;

        case IDC_OPT_MUSIC:
          g_cLoginInfo.SetMusic(IsDlgButtonChecked(hWnd, LOWORD(wParam)) ==
                                BST_CHECKED);
          return 0;

        case IDC_OPT_BILLBOARDING: {
          bool bOn = IsDlgButtonChecked(hWnd, LOWORD(wParam)) == BST_CHECKED;
          g_cLoginInfo.SetBillboarding(bOn);
          g_pcScene->m_pcGfx->SetBillboarding(bOn);
          return 0;
        }
        case IDC_OPT_SIMPLE_SAFE_ZONE:
          g_cLoginInfo.SetSimpleSafeZone(
              IsDlgButtonChecked(hWnd, LOWORD(wParam)) == BST_CHECKED);
          return 0;

        case IDC_SRV_SHOW_ALL:
          if (g_pcAOAStationDlg != NULL) {
            g_pcAOAStationDlg->SetListMode(PLAYERLIST_ALL);
            return 0;
          }
          break;

        case IDC_SRV_SHOW_SELECTED:
          if (g_pcAOAStationDlg != NULL) {
            g_pcAOAStationDlg->SetListMode(PLAYERLIST_SELECTED);
          }
          break;

        case IDC_SRV_SHOW_ONLINE:
          if (g_pcAOAStationDlg != NULL) {
            g_pcAOAStationDlg->SetListMode(PLAYERLIST_ONLINE);
          }
          break;

        case IDC_SRV_SHOW_STATION:
          if (g_pcAOAStationDlg != NULL) {
            g_pcAOAStationDlg->SetListMode(PLAYERLIST_STATION);
          }
          break;

        case IDC_ST_ADD_HANDLE:
          g_sDlgAccount.m_cEmail.Set(
              g_pcWorld->GetSelf()->GetPlayer()->m_acEmail);
          if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ST_ADD_HANDLE),
                             g_hMain, NewHandleDlgProc, 0) == IDOK) {
            g_cLog.Printf("StationDlgProc [%s][%s]",
                          g_sDlgAccount.m_cFirstName.Str(),
                          g_sDlgAccount.m_cPassword.Str());
            g_pcComm->SendRequestHandleAttach(g_sDlgAccount.m_cFirstName,
                                              g_sDlgAccount.m_cPassword, FALSE);
            return 0;
          }
          break;

        case IDC_OPT_INVERT_Y:
          g_cLoginInfo.SetInvertY(IsDlgButtonChecked(hWnd, LOWORD(wParam)) ==
                                  BST_CHECKED);
          return 0;

        case IDC_ST_RESET_HUD:
          if (wNotify == BN_CLICKED) {
            g_pcWorld->ResetHud();
            if (g_pcAOAStationDlg != NULL) {
              SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                             "Hud settings are Reset.");
              return 0;
            }
          }
          break;

        case IDC_OPT_THROTTLE_TRIM:
          switch (wNotify) {
            case CBN_SELCHANGE:
              int iSel =
                  SendDlgItemMessage(hWnd, LOWORD(wParam), CB_GETCURSEL, 0u, 0);
              g_cLoginInfo.SetJoyThrottleTrim(
                  SendDlgItemMessage(hWnd, LOWORD(wParam), CB_GETITEMDATA, iSel,
                                     0) == THROTTLE_SETS_THRUST);
          }
          // falls through

        case IDC_OPT_GAMMA_NORMAL:
          g_cLoginInfo.m_fGamma = GAMMA_NORMAL;
          if (g_pcAOAStationDlg != NULL) {
            SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                           "Setting in-game gamma to NORMAL.");
            return 0;
          }
          break;
        case IDC_OPT_GAMMA_P1:
          g_cLoginInfo.m_fGamma = GAMMA_PLUS1;
          if (g_pcAOAStationDlg != NULL) {
            SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                           "Increasing in-game gamma to PLUS1.");
            return 0;
          }
          break;

        case IDC_OPT_GAMMA_P2:
          g_cLoginInfo.m_fGamma = GAMMA_PLUS2;
          if (g_pcAOAStationDlg != NULL) {
            SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                           "Increasing in-game gamma to PLUS2.");
            return 0;
          }
          break;

        case IDC_OPT_GAMMA_M1:
          g_cLoginInfo.m_fGamma = GAMMA_NEG1;
          if (g_pcAOAStationDlg != NULL) {
            SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                           "Decreasing in-game gamma to NEG1.");
            return 0;
          }
          break;

        case IDC_OPT_GAMMA_M2:
          g_cLoginInfo.m_fGamma = GAMMA_NEG2;
          if (g_pcAOAStationDlg != NULL) {
            SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                           "Decreasing in-game gamma to NEG2.");
            return 0;
          }
          break;

        case IDC_ST_RADIO1:
          g_eStationRadio = 1;
          return 0;

        case IDC_ST_RADIO2:
          g_eStationRadio = 2;
          return 0;

        case IDC_ST_RADIO3:
          g_eStationRadio = 3;
          return 0;

        case IDC_ST_RADIO4:
          g_eStationRadio = 4;
          break;

        default:
          return STATION_DEFAULT;
      }
      return 0;

    case WM_DESTROY:
      if (g_pcAOAStationDlg == NULL) return STATION_DEFAULT;
      g_pcAOAStationDlg->StoreDisplay();
      g_pcAOAStationDlg->Shutdown();
      break;
  }
  return STATION_DEFAULT;
}

// The Bug Report button's dialog (IDD 0x83): up to 490 characters, with a
// running count, sent to the station with CClientComm::SendReportLogData.
#define IDC_RPT_SEND 0x40E
#define IDC_RPT_CANCEL 0x40F
#define IDC_RPT_TEXT 0x439
#define IDC_RPT_COUNT 0x43A
#define IDC_RPT_MAX 0x43B
#define RPT_MAX_CHARS 490u

// The dialog for a bug report, which is sent to the server. It counts the
// characters while the player writes.
// FUNCTION: AOA_2_8_0 0x45B4C0
// ?BugReportDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK BugReportDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                               LPARAM lParam) {
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      SetDlgItemInt(hDlg, IDC_RPT_MAX, RPT_MAX_CHARS, FALSE);
      SetDlgItemInt(hDlg, IDC_RPT_COUNT, 0u, FALSE);
      SendDlgItemMessage(hDlg, IDC_RPT_TEXT, EM_LIMITTEXT, RPT_MAX_CHARS, 0);
      SetFocus(GetDlgItem(hDlg, IDC_RPT_TEXT));
      break;
    case WM_CLOSE:
      return FALSE;
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_RPT_TEXT:
          if (wNotify == EN_CHANGE) {
            int iLines =
                SendDlgItemMessage(hDlg, IDC_RPT_TEXT, EM_GETLINECOUNT, 0u, 0);
            int iIndex = SendDlgItemMessage(hDlg, IDC_RPT_TEXT, EM_LINEINDEX,
                                            iLines - 1, 0);
            int iCount = SendDlgItemMessage(hDlg, IDC_RPT_TEXT, EM_LINELENGTH,
                                            iIndex, 0) +
                         iIndex;
            SetDlgItemInt(hDlg, IDC_RPT_COUNT, iCount, FALSE);
          }
          break;
        case IDC_RPT_CANCEL:
          if (wNotify == BN_CLICKED) EndDialog(hDlg, 1);
          break;
        case IDC_RPT_SEND:
          if (wNotify == BN_CLICKED) {
            CStr cText(REPORT_LEN, CStr::RAW_BUFFER);
            GetDlgItemText(hDlg, IDC_RPT_TEXT, cText.m_pcStr, REPORT_LEN);
            cText.UpdateLength();
            if (!cText.IsEmpty() && g_pcComm)
              g_pcComm->SendReportLogData(cText.m_pcStr, cText.GetLength() + 1u,
                                          REPORT_BUG);
            EndDialog(hDlg, 1);
          } else if (wNotify == EN_MAXTEXT)
            Beep(BEEP_FREQUENCY, BEEP_TIME);
          break;
        default:
          return TRUE;
      }
      break;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hDlg, 1);
      break;
  }
  return FALSE;
}

// A squad was picked in combo box iCombo (1 in the squad manager, 2 in the
// station window): make it the active one.
// FUNCTION: AOA_2_8_0 0x45B6F0
// ?OnSquadPicked@CAOAStationDlg@@QAEXH@Z
void CAOAStationDlg::OnSquadPicked(int iCombo) {
  if (iCombo == SQUADCOMBO_PANE) {
    DWORD dwSquad = ComboBox_GetItemData(
        m_ahSquadCombo[SQUADCOMBO_PANE - 1],
        ComboBox_GetCurSel(m_ahSquadCombo[SQUADCOMBO_PANE - 1]));
    if (dwSquad) {
      if (g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)) {
        CStr cSquad(g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)->m_cName);
        CStr cHandle(g_pcWorld->m_acSelf[0].m_szName);
        g_pcWorld->GetSquadMgr()->AddListener(this);
        g_pcComm->AddChatListener(this);
        g_pcWorld->GetSquadMgr()->ChangeMySquad(cHandle.m_pcStr,
                                                cSquad.m_pcStr);
      }
    }
  } else {
    DWORD dwSquad = ComboBox_GetItemData(
        m_ahSquadCombo[SQUADCOMBO_MAIN - 1],
        ComboBox_GetCurSel(m_ahSquadCombo[SQUADCOMBO_MAIN - 1]));
    if (dwSquad) {
      CStr cSquad(g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)->m_cName);
      CStr cHandle(g_pcWorld->m_acSelf[0].m_szName);
      g_pcWorld->GetSquadMgr()->AddListener(this);
      g_pcComm->AddChatListener(this);
      g_pcWorld->GetSquadMgr()->ChangeMySquad(cHandle.m_pcStr, cSquad.m_pcStr);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x45B960
// ?OnOwnSquadChanged@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnOwnSquadChanged() { ShowSquadMgr(); }

// FUNCTION: AOA_2_8_0 0x45B970
// ?RefreshSquadCombos@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::RefreshSquadCombos() {
  FillSquadCombo(m_ahSquadCombo[SQUADCOMBO_PANE - 1]);
  FillSquadCombo(m_ahSquadCombo[SQUADCOMBO_MAIN - 1]);
}

// Refill a squad combo box with the own player's squads (item data: the squad
// id) and select the player's current one; "<No Squad>" when there are none.
// FUNCTION: AOA_2_8_0 0x45B990
// ?FillSquadCombo@CAOAStationDlg@@QAEXPAUHWND__@@@Z
void CAOAStationDlg::FillSquadCombo(HWND hCombo) {
  unsigned int uCount = 0u;
  m_pdwSquads = g_pcWorld->m_acSelf[0].GetEligibleSquadList(&uCount);
  ComboBox_ResetContent(hCombo);
  if (uCount == 0u) {
    int iItem = ComboBox_InsertString(hCombo, 0, "<No Squad>");
    ComboBox_SetItemData(hCombo, iItem, 0);
    ComboBox_SetCurSel(hCombo, 0);
  }
  for (unsigned int i = 0u; i < uCount; i++) {
    CSquadInfo* pcSquad =
        g_pcWorld->GetSquadMgr()->FindSquadById(m_pdwSquads[i]);
    if (pcSquad) {
      CStr cName(pcSquad->m_cName);
      DWORD dwId = pcSquad->m_dwId;
      int iItem = ComboBox_InsertString(hCombo, i, cName.Str());
      ComboBox_SetItemData(hCombo, iItem, dwId);
      if (pcSquad->m_dwId == m_psPlayer->m_dwSquad)
        ComboBox_SetCurSel(hCombo, i);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x45BAC0
// ?OnSquadLeft@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnSquadLeft() {
  EnableWindow(m_hSquadMgrWnd, TRUE);
  ShowSquadMgr();
}

// FUNCTION: AOA_2_8_0 0x45BAE0
// ?InitSquadMgr@CAOAStationDlg@@QAEXPAUHWND__@@@Z
void CAOAStationDlg::InitSquadMgr(HWND hPane) {
  m_psPlayer = g_pcWorld->GetSelf()->GetPlayer();
  m_hMOTDListWnd = GetDlgItem(hPane, IDC_ST_MOTD_LIST);
#line LINE_IN_4(2558, 2582, 2803, 2800)
  AOA_ASSERT(m_hMOTDListWnd);
  LVCOLUMN sCol;
  sCol.mask = LVCF_TEXT | LVCF_WIDTH;
  sCol.pszText = "Message";
  sCol.cx = MOTD_COLUMN_WIDTH;
  ListView_InsertColumn(m_hMOTDListWnd, 0, &sCol);
  m_ahSquadCombo[SQUADCOMBO_PANE - 1] = GetDlgItem(hPane, IDC_ST_SQUAD_COMBO);
  if ((m_psPlayer->m_dwFlags & PLAYER_DENIES_INVITES) != 0u)
    CheckDlgButton(hPane, IDC_ST_DENY_INVITES, BST_CHECKED);
}

void CAOAStationDlg::OnRequestsChanged() { ShowSquadMgr(); }

void CAOAStationDlg::OnLeaderChanged() { ShowSquadMgr(); }

// The buttons of the search pane while it shows squads.
inline void EnableSquadButtons(HWND hPane) {
  {
    HWND hItem = GetDlgItem(hPane, IDC_ST_INVITE);
    EnableWindow(hItem, FALSE);
  }
  {
    HWND hItem = GetDlgItem(hPane, IDC_ST_SQUAD_INFO);
    EnableWindow(hItem, TRUE);
  }
  {
    HWND hItem = GetDlgItem(hPane, IDC_ST_SOLICIT);
    EnableWindow(hItem, TRUE);
  }
}

// The same while it shows players; only the leader of a squad can invite.
inline void EnablePlayerButtons(HWND hPane) {
  CAOAStationDlg* pDlg = g_pcAOAStationDlg;
  {
    HWND hItem = GetDlgItem(hPane, IDC_ST_SOLICIT);
    EnableWindow(hItem, FALSE);
  }
  {
    HWND hItem = GetDlgItem(hPane, IDC_ST_SQUAD_INFO);
    EnableWindow(hItem, FALSE);
  }
  {
    HWND hItem = GetDlgItem(hPane, IDC_ST_INVITE);
    EnableWindow(hItem, FALSE);
  }
  if (pDlg->m_psPlayer->m_dwFlags & PLAYER_SQUAD_LEADER) {
    HWND hItem = GetDlgItem(hPane, IDC_ST_INVITE);
    EnableWindow(hItem, TRUE);
  }
}

// FUNCTION: AOA_2_8_0 0x45BB90
// ?ShowSquadMgr@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::ShowSquadMgr() {
  FillSquadCombo(m_ahSquadCombo[SQUADCOMBO_PANE - 1]);
  FillSquadCombo(m_ahSquadCombo[SQUADCOMBO_MAIN - 1]);
  DWORD dwSquad = m_psPlayer->m_dwSquad;
  if (dwSquad) {
    if (m_psPlayer->m_dwFlags & PLAYER_SQUAD_LEADER) {
      HWND hItem = GetDlgItem(m_hSquadMgrWnd, IDC_ST_RETIRE_SQUAD);
      EnableWindow(hItem, TRUE);
    } else {
      HWND hItem = GetDlgItem(m_hSquadMgrWnd, IDC_ST_RETIRE_SQUAD);
      EnableWindow(hItem, FALSE);
    }
  }
  LRESULT lCheck =
      Button_GetCheck(GetDlgItem(m_hSearchWnd, IDC_ST_FIND_SQUADS));
  if (lCheck == BST_CHECKED) {
    EnableSquadButtons(m_hSearchWnd);
  } else {
    EnablePlayerButtons(m_hSearchWnd);
  }
  FillRequestList();
  ShowRosterWindow(dwSquad);
  ShowFindPane();
}

void CAOAStationDlg::OnSquadDisbanded() {
  EnableWindow(m_hSquadMgrWnd, TRUE);
  ShowSquadMgr();
}

// The squad window: requests, squad choice, leaving a squad.
// FUNCTION: AOA_2_8_0 0x45BCA0
// ?SquadMgrDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK SquadMgrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      if (g_pcAOAStationDlg) g_pcAOAStationDlg->InitSquadMgr(hDlg);
      return FALSE;
    case WM_COMMAND:
      switch (wId) {
        case IDC_ST_SQUAD_COMBO:
          switch (wNotify) {
            case CBN_SELCHANGE:
              g_pcAOAStationDlg->OnSquadPicked(SQUADCOMBO_PANE);
              break;
          }
          break;
        case IDC_ST_LEAVE_SQUAD:
          if (wNotify == BN_CLICKED) {
            CStr cName(g_pcWorld->m_acSelf[0].m_szName);
            CPlayer& rcSelf = g_pcWorld->m_acSelf[0];
            DWORD dwSquad = rcSelf.GetPlayer()->m_dwSquad;
            if (dwSquad && g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)) {
              CStr cSquad(
                  g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)->m_cName);
              CAOAStationDlg* pDlg = g_pcAOAStationDlg;
              g_pcWorld->GetSquadMgr()->AddListener(pDlg);
              g_pcComm->AddChatListener(pDlg);
              g_pcWorld->GetSquadMgr()->LeaveSquad(cName, cSquad);
              EnableWindow(hDlg, FALSE);
            }
          }
          break;
        case IDC_ST_RETIRE_SQUAD:
          if (wNotify == BN_CLICKED) {
            CPlayer& rcSelf = g_pcWorld->m_acSelf[0];
            DWORD dwSquad = rcSelf.GetPlayer()->m_dwSquad;
            if (dwSquad && g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)) {
              CStr cSquad(
                  g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)->m_cName);
              CAOAStationDlg* pDlg = g_pcAOAStationDlg;
              g_pcWorld->GetSquadMgr()->AddListener(pDlg);
              g_pcComm->AddChatListener(pDlg);
              g_pcWorld->GetSquadMgr()->RetireSquad(cSquad);
              EnableWindow(hDlg, FALSE);
            }
          }
          break;
        case IDC_ST_NEW_SQUAD:
          if (wNotify == BN_CLICKED) {
            if (g_pcAOAStationDlg) {
              HWND& rhNewSquad = g_pcAOAStationDlg->m_hNewSquadWnd;
              ShowWindow(rhNewSquad, SW_SHOW);
              HWND hEdit = GetDlgItem(rhNewSquad, IDC_NEW_SQUAD_NAME);
              Edit_LimitText(hEdit, NAME_LEN);
              SetFocus(hEdit);
            }
          }
          break;
        case IDC_ST_ACCEPT_REQUEST:
          if (wNotify == BN_CLICKED) {
            g_pcAOAStationDlg->AcceptRequest();
          }
          break;
        case IDC_ST_DENY_REQUEST:
          if (wNotify == BN_CLICKED) {
            g_pcAOAStationDlg->DenyRequest();
          }
          break;
        case IDC_ST_CLEAR_SELECTED:
          if (wNotify == BN_CLICKED) {
            g_pcAOAStationDlg->DeleteRequests();
          }
          break;
        case IDC_ST_CLEAR_REQUESTS:
          if (wNotify == BN_CLICKED) {
            CAOAStationDlg* pDlg = g_pcAOAStationDlg;
            for (unsigned int i = 0u; i < pDlg->m_cRequests.m_uCount; i++)
              g_pcWorld->GetSquadMgr()->RemoveRequest(
                  pDlg->m_cRequests[i].m_sId.m_dwId);
            pDlg->FillRequestList();
          }
          break;
        case IDC_ST_DENY_INVITES:
          if (IsDlgButtonChecked(hDlg, wId) == BST_CHECKED)
            g_pcWorld->GetSquadMgr()->DenyAllInvites(
                g_pcWorld->m_acSelf[0].m_szName);
          else
            g_pcWorld->GetSquadMgr()->UndenyAllInvites(
                g_pcWorld->m_acSelf[0].m_szName);
          break;
        default:
          return TRUE;
      }
      break;
    case WM_CONTEXTMENU:
      return TRUE;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hDlg, 1);
      return FALSE;
    case WM_CLOSE:
      EndDialog(hDlg, 1);
      return FALSE;
    default:
      return FALSE;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x45C1C0
// ?OnSquadListChanged@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnSquadListChanged() { ShowSquadMgr(); }

// FUNCTION: AOA_2_8_0 0x45C1D0
// ?ExpelSelectedMember@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::ExpelSelectedMember() {
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iSel = ListView_GetSelectionMark(m_hRosterListWnd);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iSel;
  sItem.iSubItem = 0;
  ListView_GetItem(m_hRosterListWnd, &sItem);
  int iPlayer = sItem.lParam;
  SNotifyKey cKey;
  if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, iPlayer)) {
    CStr cHandle(cKey.m_cName.m_pcStr);
    if (g_pcWorld->GetSquadMgr()->FindSquadById(m_psPlayer->m_dwSquad)) {
      CStr cSquad(g_pcWorld->GetSquadMgr()
                      ->FindSquadById(m_psPlayer->m_dwSquad)
                      ->m_cName);
      if (!(cHandle == g_pcWorld->m_acSelf[0].m_szName)) {
        g_pcWorld->GetSquadMgr()->AddListener(this);
        g_pcComm->AddChatListener(this);
        g_pcWorld->GetSquadMgr()->ExpelMember(cHandle.m_pcStr, cSquad.m_pcStr);
      }
    }
  }
}

// Hand the squad to the member selected in the roster.
// FUNCTION: AOA_2_8_0 0x45C3E0
// ?SetSelectedLeader@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::SetSelectedLeader() {
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iSel = ListView_GetSelectionMark(m_hRosterListWnd);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iSel;
  sItem.iSubItem = 0;
  ListView_GetItem(m_hRosterListWnd, &sItem);
  int iPlayer = sItem.lParam;
  SNotifyKey cKey;
  if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey, iPlayer)) {
    CStr cHandle(cKey.m_cName.m_pcStr);
    if (g_pcWorld->GetSquadMgr()->FindSquadById(m_psPlayer->m_dwSquad)) {
      CStr cSquad(g_pcWorld->GetSquadMgr()
                      ->FindSquadById(m_psPlayer->m_dwSquad)
                      ->m_cName);
      if (!(cHandle == g_pcWorld->m_acSelf[0].m_szName)) {
        g_pcWorld->GetSquadMgr()->AddListener(this);
        g_pcComm->AddChatListener(this);
        g_pcWorld->GetSquadMgr()->SetSquadLeader(cHandle.m_pcStr,
                                                 cSquad.m_pcStr);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x45C5F0
// ?InitRosterPane@CAOAStationDlg@@QAEXPAUHWND__@@@Z
void CAOAStationDlg::InitRosterPane(HWND hPane) {
  m_hRosterBrush = CreateSolidBrush(STATION_LIST_BACK_COLOR);
  RECT rc;
  GetWindowRect(GetDlgItem(m_hSquadMgrWnd, IDC_ST_ROSTER_ANCHOR), &rc);
  POINT ptTopLeft = {rc.left, rc.top};
  POINT ptBottomRight = {rc.right, rc.bottom};
  ScreenToClient(m_hSquadMgrWnd, &ptTopLeft);
  ScreenToClient(m_hSquadMgrWnd, &ptBottomRight);
  MoveWindow(hPane, ptTopLeft.x, ptTopLeft.y, ptBottomRight.x - ptTopLeft.x,
             ptBottomRight.y - ptTopLeft.y, TRUE);
  ShowWindow(hPane, SW_SHOW);
  m_hRosterListWnd = GetDlgItem(hPane, IDC_ST_ROSTER_LIST);
#line LINE_IN_4(2906, 2930, 3151, 3148)
  AOA_ASSERT(m_hRosterListWnd);
  LVCOLUMN sCol;
  sCol.mask = LVCF_TEXT | LVCF_WIDTH;
  sCol.pszText = "Handle";
  sCol.cx = STATION_COLUMN_WIDTH;
  ListView_InsertColumn(m_hRosterListWnd, 0, &sCol);
  m_psPlayer = g_pcWorld->m_acSelf[0].m_psPlayer;
  if (m_psPlayer->m_dwFlags & PLAYER_DENIES_SOLICITATIONS)
    CheckDlgButton(hPane, IDC_ST_DENY_SOLICITATIONS, BST_CHECKED);
}

// Lists the members of a squad in the roster pane; squad 0 empties it.
// FUNCTION: AOA_2_8_0 0x45C720
// ?ShowRosterWindow@CAOAStationDlg@@QAEXK@Z
void CAOAStationDlg::ShowRosterWindow(DWORD dwSquad) {
  CVarArray<DWORD> cMembers(true);
  ListView_DeleteAllItems(m_hRosterListWnd);
  if (dwSquad) {
    CSquadInfo* pSquad = g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad);
    if (pSquad) {
      CStr cSquad(pSquad->m_cName);
      SetDlgItemText(m_hRosterWnd, IDC_ST_SQUAD_NAME, cSquad);
      cMembers = g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)->GetMembers();
      if (m_psPlayer->m_dwFlags & PLAYER_SQUAD_LEADER) {
        HWND hCtl = GetDlgItem(m_hRosterWnd, IDC_ST_EXPEL_MEMBER);
        EnableWindow(hCtl, TRUE);
        hCtl = GetDlgItem(m_hRosterWnd, IDC_ST_SET_LEADER);
        EnableWindow(hCtl, TRUE);
        hCtl = GetDlgItem(m_hRosterWnd, IDC_ST_DENY_SOLICITATIONS);
        EnableWindow(hCtl, TRUE);
        ShowWindow(hCtl, SW_SHOW);
      } else {
        HWND hCtl = GetDlgItem(m_hRosterWnd, IDC_ST_EXPEL_MEMBER);
        EnableWindow(hCtl, FALSE);
        hCtl = GetDlgItem(m_hRosterWnd, IDC_ST_SET_LEADER);
        EnableWindow(hCtl, FALSE);
        hCtl = GetDlgItem(m_hRosterWnd, IDC_ST_DENY_SOLICITATIONS);
        EnableWindow(hCtl, FALSE);
        ShowWindow(hCtl, SW_HIDE);
      }
      for (unsigned int i = 0u; i < cMembers.m_uCount; i++) {
        SNotifyKey cKey;
        if (g_pcComm->GetAOANotify()->GetFileRecord(&cKey,
                                                    cMembers.m_pacList[i])) {
          CStr cName(cKey.m_cName.m_pcStr);
          LVITEM sItem;
          memset(&sItem, 0, sizeof(sItem));
          sItem.mask = LVIF_TEXT | LVIF_PARAM;
          sItem.iItem = i;
          sItem.iSubItem = 0;
          sItem.lParam = cMembers.m_pacList[i];
          sItem.pszText = cName.m_pcStr;
          ListView_InsertItem(m_hRosterListWnd, &sItem);
          ListView_SetItem(m_hRosterListWnd, &sItem);
        } else {
          g_pcComm->SendRequestNotifyDetails(cMembers.m_pacList[i]);
          g_cLog.Printf(
              "CAOAStationDlg::ShowRosterWindow Did not find [%d]> %ld, "
              "requesting",
              i, cMembers.m_pacList[i]);
        }
      }
    }
  } else {
    SetDlgItemText(m_hRosterWnd, IDC_ST_SQUAD_NAME, "No Active Squad");
    HWND hCtl = GetDlgItem(m_hRosterWnd, IDC_ST_EXPEL_MEMBER);
    EnableWindow(hCtl, FALSE);
    hCtl = GetDlgItem(m_hRosterWnd, IDC_ST_SET_LEADER);
    EnableWindow(hCtl, FALSE);
    hCtl = GetDlgItem(m_hRosterWnd, IDC_ST_DENY_SOLICITATIONS);
    EnableWindow(hCtl, FALSE);
    ShowWindow(hCtl, SW_HIDE);
  }
}

// Nothing calls these two, and the linker dropped them from 2.8.0 on.
// SetBkColor still stands in their place among the exe's imports. Written after
// build 2.7.1 (0x492F50 and 0x492F70); the names are ours.
void CAOAStationDlg::HideRosterWindow() { ShowWindow(m_hRosterWnd, SW_HIDE); }

// The colors of the roster's controls (WM_CTLCOLOR..).
HBRUSH CAOAStationDlg::SetRosterColors(HDC hDC) {
  SetBkColor(hDC, STATION_LIST_BACK_COLOR);
  SetTextColor(hDC, STATION_LIST_TEXT_COLOR);
  return m_hRosterBrush;
}

// Squad pane, roster page. Its check box makes the own squad
// deny all requests to join, or take them again.
// FUNCTION: AOA_2_8_0 0x45CA80
// ?RosterPaneDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK RosterPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                                LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      if (g_pcAOAStationDlg) g_pcAOAStationDlg->InitRosterPane(hDlg);
      return FALSE;
    case WM_COMMAND:
      switch (wId) {
        case IDC_ST_EXPEL_MEMBER:
          if (wNotify == BN_CLICKED) {
            g_pcAOAStationDlg->ExpelSelectedMember();
          }
          break;
        case IDC_ST_SET_LEADER:
          if (wNotify == BN_CLICKED) {
            g_pcAOAStationDlg->SetSelectedLeader();
          }
          break;
        case IDC_ST_MY_SQUAD:
          if (wNotify == BN_CLICKED) {
            g_pcAOAStationDlg->ShowRosterWindow(
                g_pcWorld->m_acSelf[0].GetPlayer()->m_dwSquad);
          }
          break;
        case IDC_ST_DENY_SOLICITATIONS:
          if (IsDlgButtonChecked(hDlg, wId) == BST_CHECKED) {
            if (g_pcWorld->GetSquadMgr()->FindSquadById(
                    g_pcWorld->m_acSelf[0].GetPlayer()->m_dwSquad)) {
              g_pcWorld->GetSquadMgr()->DenyAllSolicitations(
                  g_pcWorld->GetSquadMgr()
                      ->FindSquadById(
                          g_pcWorld->m_acSelf[0].GetPlayer()->m_dwSquad)
                      ->m_cName.Str());
            }
          } else {
            if (g_pcWorld->GetSquadMgr()->FindSquadById(
                    g_pcWorld->m_acSelf[0].GetPlayer()->m_dwSquad)) {
              g_pcWorld->GetSquadMgr()->UndenyAllSolicitations(
                  g_pcWorld->GetSquadMgr()
                      ->FindSquadById(
                          g_pcWorld->m_acSelf[0].GetPlayer()->m_dwSquad)
                      ->m_cName.Str());
            }
          }
          break;
      }
      break;
  }
  return FALSE;
}

// Ask to join the squad selected in the find pane's results list: listen for
// the answer, then send our handle and the squad's name.
// FUNCTION: AOA_2_8_0 0x45CC60
// ?JoinFoundSquad@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::JoinFoundSquad() {
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iSel = ListView_GetSelectionMark(m_hSearchListWnd);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iSel;
  sItem.iSubItem = 0;
  ListView_GetItem(m_hSearchListWnd, &sItem);
  if (sItem.lParam != NO_MATCHES_ID) {
    DWORD dwSquad = sItem.lParam;
    CStr cHandle(g_pcWorld->m_acSelf[0].m_szName);
    if (g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)) {
      CStr cSquad(g_pcWorld->GetSquadMgr()->FindSquadById(dwSquad)->m_cName);
      g_pcWorld->GetSquadMgr()->AddListener(this);
      g_pcComm->AddChatListener(this);
      g_pcWorld->GetSquadMgr()->SolicitInvitation(cHandle.m_pcStr,
                                                  cSquad.m_pcStr);
    }
  }
}

// Invite the player selected in the find pane's results list into our squad,
// unless it is ourselves.
// FUNCTION: AOA_2_8_0 0x45CDE0
// ?InviteFoundPlayer@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::InviteFoundPlayer() {
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iSel = ListView_GetSelectionMark(m_hSearchListWnd);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iSel;
  sItem.iSubItem = 0;
  ListView_GetItem(m_hSearchListWnd, &sItem);
  int iPlayer = sItem.lParam;
  SNotifyKey cKey;
  if (iPlayer != NO_MATCHES_ID &&
      g_pcComm->GetAOANotify()->GetFileRecord(&cKey, iPlayer)) {
    CStr cHandle(cKey.m_cName.m_pcStr);
    if (g_pcWorld->GetSquadMgr()->FindSquadById(m_psPlayer->m_dwSquad)) {
      CStr cSquad(g_pcWorld->GetSquadMgr()
                      ->FindSquadById(m_psPlayer->m_dwSquad)
                      ->m_cName);
      if (!(cHandle == g_pcWorld->m_acSelf[0].m_szName)) {
        g_pcWorld->GetSquadMgr()->AddListener(this);
        g_pcComm->AddChatListener(this);
        g_pcWorld->GetSquadMgr()->InviteToSquad(cHandle.m_pcStr,
                                                cSquad.m_pcStr);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x45CFF0
// ?FindSquadByName@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::FindSquadByName() {
  CStr cName;
  char acName[LINE_LEN];
  GetDlgItemText(m_hSearchWnd, IDC_ST_FIND_EDIT, acName, NAME_LEN);
  cName = acName;
  g_pcWorld->GetSquadMgr()->AddListener(this);
  g_pcComm->AddChatListener(this);
  g_pcWorld->GetSquadMgr()->SearchSquadName(cName);
}

// FUNCTION: AOA_2_8_0 0x45D0D0
// ?OnSquadsFound@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnSquadsFound() {
  CVarArray<SSquadListEntry> cList = g_pcWorld->GetSquadMgr()->GetFoundSquads();
  FillFindList(cList);
}

// FUNCTION: AOA_2_8_0 0x45D1A0
// ?FindPlayerByName@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::FindPlayerByName() {
  CStr cName;
  char acName[LINE_LEN];
  GetDlgItemText(m_hSearchWnd, IDC_ST_FIND_EDIT, acName, NAME_LEN);
  cName = acName;
  g_pcWorld->GetSquadMgr()->AddListener(this);
  g_pcComm->AddChatListener(this);
  g_pcWorld->GetSquadMgr()->SearchPlayerName(cName);
}

// FUNCTION: AOA_2_8_0 0x45D280
// ?OnPlayersFound@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnPlayersFound() {
  CVarArray<SSquadListEntry> cList =
      g_pcWorld->GetSquadMgr()->GetFoundPlayers();
  FillFindList(cList);
}

// FUNCTION: AOA_2_8_0 0x45D350
// ?FillFindList@CAOAStationDlg@@QAEXV?$CVarArray@USSquadListEntry@@@@@Z
void CAOAStationDlg::FillFindList(CVarArray<SSquadListEntry> cList) {
  ListView_DeleteAllItems(m_hSearchListWnd);
  for (unsigned int i = 0u; i < cList.m_uCount; i++) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = 0;
    sItem.lParam = cList[i].m_dwId;
    sItem.pszText = (char*)cList[i].GetName();
    ListView_InsertItem(m_hSearchListWnd, &sItem);
    ListView_SetItem(m_hSearchListWnd, &sItem);
  }
  if (cList.m_uCount == 0u) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = 0;
    sItem.iSubItem = 0;
    sItem.lParam = NO_MATCHES_ID;
    sItem.pszText = "No Matches";
    ListView_InsertItem(m_hSearchListWnd, &sItem);
    ListView_SetItem(m_hSearchListWnd, &sItem);
  }
#if AOA_VERSION < AOA_2_8_2
  return;
#endif
}

// Puts the pane for searching into its place in the squad window.
// FUNCTION: AOA_2_8_0 0x45D490
// ?ShowFindPane@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::ShowFindPane() {
  m_hSearchListWnd = GetDlgItem(m_hSearchWnd, IDC_ST_FIND_LIST);
  if (m_hSearchListWnd) {
    ListView_DeleteColumn(m_hSearchListWnd, 0);
    LVCOLUMN sCol;
    sCol.mask = LVCF_TEXT | LVCF_WIDTH;
    sCol.pszText = Button_GetCheck(GetDlgItem(
                       m_hSearchWnd, IDC_ST_FIND_SQUADS)) == BST_CHECKED
                       ? "Squad"
                       : "Player";
    sCol.cx = NAMES_COLUMN_WIDTH;
    ListView_InsertColumn(m_hSearchListWnd, 0, &sCol);
    RECT rc;
    GetWindowRect(GetDlgItem(m_hSquadMgrWnd, IDC_ST_FIND_ANCHOR), &rc);
    POINT ptTopLeft = {rc.left, rc.top};
    POINT ptBottomRight = {rc.right, rc.bottom};
    ScreenToClient(m_hSquadMgrWnd, &ptTopLeft);
    ScreenToClient(m_hSquadMgrWnd, &ptBottomRight);
    MoveWindow(m_hSearchWnd, ptTopLeft.x, ptTopLeft.y,
               ptBottomRight.x - ptTopLeft.x, ptBottomRight.y - ptTopLeft.y,
               TRUE);
    ShowWindow(m_hSearchWnd, SW_SHOW);
  }
}

// The find pane's buttons for a player search: only a leader may invite.
inline void CAOAStationDlg::EnableInviteButton(HWND hPane) {
  EnableControl(hPane, IDC_ST_SOLICIT, FALSE);
  EnableControl(hPane, IDC_ST_SQUAD_INFO, FALSE);
  EnableControl(hPane, IDC_ST_INVITE, FALSE);
  if (m_psPlayer->m_dwFlags & PLAYER_SQUAD_LEADER)
    EnableControl(hPane, IDC_ST_INVITE, TRUE);
}

// Set up the find pane for a player search.
inline void CAOAStationDlg::InitFindPane(HWND hPane) {
  Button_SetCheck(GetDlgItem(hPane, IDC_ST_FIND_PLAYERS), BST_CHECKED);
  Button_SetCheck(GetDlgItem(hPane, IDC_ST_FIND_SQUADS), BST_UNCHECKED);
  EnableInviteButton(hPane);
  m_hSearchListWnd = GetDlgItem(hPane, IDC_ST_FIND_LIST);
#line LINE_IN_4(3280, 3304, 3525, 3522)
  AOA_ASSERT(m_hSearchListWnd);
  LVCOLUMN sCol;
  sCol.mask = LVCF_TEXT | LVCF_WIDTH;
  sCol.pszText = "Player";
  sCol.cx = NAMES_COLUMN_WIDTH;
  ListView_InsertColumn(m_hSearchListWnd, 0, &sCol);
}

// Show the members of the squad selected in the find pane.
inline void CAOAStationDlg::ShowFoundSquad() {
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iSel = ListView_GetSelectionMark(m_hSearchListWnd);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iSel;
  sItem.iSubItem = 0;
  ListView_GetItem(m_hSearchListWnd, &sItem);
  if (sItem.lParam != NO_MATCHES_ID) ShowRosterWindow(sItem.lParam);
}

// The find pane: search for players or squads and act on the one selected.
// FUNCTION: AOA_2_8_0 0x45D5A0
// ?FindPaneDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK FindPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      if (g_pcAOAStationDlg) g_pcAOAStationDlg->InitFindPane(hDlg);
      break;
    case WM_COMMAND:
      switch (wId) {
        case IDC_ST_FIND_EDIT:
          // Enter in the edit box: keep the first line and press the search
          // button
          if (wNotify == EN_CHANGE) {
            if (SendDlgItemMessage(hDlg, wId, EM_GETLINECOUNT, 0u, 0) > 1) {
              char acLine[NAME_LEN];
              int iLength = SendDlgItemMessage(hDlg, wId, EM_LINELENGTH, 0u, 0);
              SendDlgItemMessage(hDlg, wId, EM_GETLINE, 0u, (LPARAM)acLine);
              acLine[iLength] = 0;
              SendDlgItemMessage(hDlg, wId, EM_SETSEL, 0u, -1);
              SendDlgItemMessage(hDlg, wId, EM_REPLACESEL, 0u, (LPARAM)acLine);
              SendDlgItemMessage(hDlg, IDC_ST_FIND_GO, BM_CLICK, 0u, 0);
            }
          }
          break;
        case IDC_ST_INVITE:
          if (wNotify == BN_CLICKED) {
            CAOAStationDlg* pDlg = g_pcAOAStationDlg;
            g_pcWorld->GetSquadMgr()->AddListener(pDlg);
            g_pcComm->AddChatListener(pDlg);
            g_pcAOAStationDlg->InviteFoundPlayer();
          }
          break;
        case IDC_ST_SOLICIT:
          if (wNotify == BN_CLICKED) {
            g_pcAOAStationDlg->JoinFoundSquad();
          }
          break;
        case IDC_ST_SQUAD_INFO:
          if (wNotify == BN_CLICKED) {
            g_pcAOAStationDlg->ShowFoundSquad();
          }
          break;
        case IDC_ST_FIND_GO:
          if (wNotify == BN_CLICKED) {
            if (Button_GetCheck(GetDlgItem(hDlg, IDC_ST_FIND_SQUADS)) ==
                BST_CHECKED)
              g_pcAOAStationDlg->FindSquadByName();
            else
              g_pcAOAStationDlg->FindPlayerByName();
          }
          break;
        case IDC_ST_FIND_PLAYERS:
          GetDlgItem(hDlg, IDC_ST_FIND_LIST);
          SendDlgItemMessage(hDlg, IDC_ST_FIND_LIST, LVM_DELETEALLITEMS, 0u, 0);
          g_pcAOAStationDlg->EnableInviteButton(hDlg);
          g_pcAOAStationDlg->ShowFindPane();
          break;
        case IDC_ST_FIND_SQUADS:
          GetDlgItem(hDlg, IDC_ST_FIND_LIST);
          SendDlgItemMessage(hDlg, IDC_ST_FIND_LIST, LVM_DELETEALLITEMS, 0u, 0);
          EnableControl(hDlg, IDC_ST_INVITE, FALSE);
          EnableControl(hDlg, IDC_ST_SQUAD_INFO, TRUE);
          EnableControl(hDlg, IDC_ST_SOLICIT, TRUE);
          g_pcAOAStationDlg->ShowFindPane();
          break;
        case IDC_ST_FIND_DISPOSITION:
          return FALSE;
        case IDC_ST_ROSTER_ANCHOR:
          return FALSE;
        case IDC_ST_FIND_ANCHOR:
          return FALSE;
        case IDC_ST_DISPOSITION_FRAME:
          return FALSE;
        case IDC_NEW_SQUAD_NAME:
          return FALSE;
        case IDC_ST_NOT_THERE_474:
          return FALSE;
        case IDC_NEW_SQUAD_LEADER:
          return FALSE;
      }
      break;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x45D9C0
// ?DispositionDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK DispositionDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                                 LPARAM lParam) {
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x45D9D0
// ?OnSquadDlgDone@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnSquadDlgDone() {
  EnableWindow(m_hNewSquadWnd, TRUE);
  EndDialog(m_hNewSquadWnd, 1);
  ShowSquadMgr();
}

void CAOAStationDlg::OnTreatiesTo(CVarArray<struct STreaty>* pcList) {}

void CAOAStationDlg::OnTreatiesFrom(CVarArray<struct STreaty>* pcList) {}

void CAOAStationDlg::OnTreatiesWith(CVarArray<struct STreaty>* pcList) {}

// FUNCTION: AOA_2_8_0 0x45DA00
// ?OnAlreadyLeader@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnAlreadyLeader() {
  MessageBox(NULL,
             "You're already the leader of a squad.  You must Retire your "
             "current squad, or transfer leadership of your squad before you "
             "can create a new one.",
             "Squad Manager", MB_ICONINFORMATION);
  EnableWindow(m_hNewSquadWnd, TRUE);
}

// FUNCTION: AOA_2_8_0 0x45DA30
// ?OnSquadNameTaken@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnSquadNameTaken() {
  MessageBox(NULL, "That squad name exists.  Please choose another name.",
             "System", MB_ICONINFORMATION);
  EnableWindow(m_hNewSquadWnd, TRUE);
}

// FUNCTION: AOA_2_8_0 0x45DA60
// ?ShowSquadNameDlg@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::ShowSquadNameDlg() {
  ShowWindow(m_hNewSquadWnd, SW_SHOW);
  HWND hEdit = GetDlgItem(m_hNewSquadWnd, IDC_NEW_SQUAD_NAME);
  Edit_LimitText(hEdit, NAME_LEN);
  SetFocus(hEdit);
}

// The dialog for a new squad: its name, with the own handle as leader.
// FUNCTION: AOA_2_8_0 0x45DAA0
// ?NewSquadDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK NewSquadDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      SetDlgItemText(hDlg, IDC_NEW_SQUAD_LEADER, g_cLoginInfo.m_cName.Str());
      return FALSE;
    case WM_COMMAND:
      switch (wId) {
        case IDOK: {
#if AOA_VERSION >= AOA_2_8_2
          char acName[NAME_LEN];
          GetDlgItemText(hDlg, IDC_NEW_SQUAD_NAME, acName, NAME_LEN - 1);
          g_pcWorld->GetSquadMgr()->CreateSquad(g_cLoginInfo.m_cName.Str(),
                                                acName, " ");
          EndDialog(hDlg, 1);
          break;
#else
          EnableWindow(hDlg, FALSE);
          CStr cText(LINE_LEN, CStr::RAW_BUFFER);
          GetDlgItemText(hDlg, IDC_NEW_SQUAD_NAME, cText.m_pcStr, NAME_LEN - 1);
          cText.UpdateLength();
          CAOAStationDlg* pDlg = g_pcAOAStationDlg;
          g_pcWorld->GetSquadMgr()->AddListener(pDlg);
          g_pcComm->AddChatListener(pDlg);
          g_pcWorld->GetSquadMgr()->CreateSquad(g_cLoginInfo.m_cName.Str(),
                                                cText.Str(), " ");
          break;
#endif
        }
        case IDCANCEL:
          EndDialog(hDlg, 0);
          break;
#if AOA_VERSION < AOA_2_8_2
        case IDC_NEW_SQUAD_NAME:
          if (wNotify == EN_CHANGE) {
            // Enter presses the OK button.
            if (SendDlgItemMessage(hDlg, IDC_NEW_SQUAD_NAME, EM_GETLINECOUNT,
                                   0u, 0) > 1) {
              char acLine[NAME_LEN];
              int iLength = SendDlgItemMessage(hDlg, IDC_NEW_SQUAD_NAME,
                                               EM_LINELENGTH, 0u, 0);
              SendDlgItemMessage(hDlg, IDC_NEW_SQUAD_NAME, EM_GETLINE, 0u,
                                 (LPARAM)acLine);
              acLine[iLength] = 0;
              SendDlgItemMessage(hDlg, IDC_NEW_SQUAD_NAME, EM_SETSEL, 0u, -1);
              SendDlgItemMessage(hDlg, IDC_NEW_SQUAD_NAME, EM_REPLACESEL, 0u,
                                 (LPARAM)acLine);
              SendDlgItemMessage(hDlg, IDOK, BM_CLICK, 0u, 0);
            }
          }
          break;
#endif
      }
      break;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_2 0x45E4C0
// ?GetRequestList@CSquadMgr@@QAE?AV?$CVarArray@USSquadRequestEntry@@@@XZ

// FUNCTION: AOA_2_8_0 0x45DCF0
// ?FillRequestList@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::FillRequestList() {
  ListView_DeleteAllItems(m_hMOTDListWnd);
  m_cRequests = g_pcWorld->GetSquadMgr()->GetRequestList();
  for (unsigned int i = 0u; i < m_cRequests.m_uCount; i++) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = i;
    sItem.iSubItem = 0;
    sItem.lParam = m_cRequests.m_pacList[i].m_sId.m_dwId;
    CStr cText;
    cText = m_cRequests.m_pacList[i].m_cText;
    sItem.pszText = cText.m_pcStr;
    ListView_InsertItem(m_hMOTDListWnd, &sItem);
    ListView_SetItem(m_hMOTDListWnd, &sItem);
  }
}

// Accepts what is selected in the list: an invitation to us, or a player who
// wants to join our squad. A note is only removed.
// FUNCTION: AOA_2_8_0 0x45DE60
// ?AcceptRequest@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::AcceptRequest() {
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iSel = ListView_GetSelectionMark(m_hMOTDListWnd);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iSel;
  sItem.iSubItem = 0;
  ListView_GetItem(m_hMOTDListWnd, &sItem);
  DWORD dwId = sItem.lParam;
  for (unsigned int i = 0u; i < m_cRequests.m_uCount; i++) {
    if (m_cRequests.m_pacList[i].m_sId.m_dwId == dwId) {
      switch (m_cRequests.m_pacList[i].m_sId.m_dwKind) {
        case REQUEST_NOTE:
          g_pcWorld->GetSquadMgr()->RemoveRequest(
              m_cRequests.m_pacList[i].m_sId.m_dwId);
          break;
        case REQUEST_INVITATION:
          g_pcWorld->GetSquadMgr()->AddListener(this);
          g_pcComm->AddChatListener(this);
          g_pcWorld->GetSquadMgr()->AcceptInvitation(
              g_pcWorld->m_acSelf[0].m_szName,
              m_cRequests.m_pacList[i].GetFrom());
          g_pcWorld->GetSquadMgr()->RemoveRequest(
              m_cRequests.m_pacList[i].m_sId.m_dwId);
          ShowSquadMgr();
          break;
        case REQUEST_SOLICITATION:
          g_pcWorld->GetSquadMgr()->AddListener(this);
          g_pcComm->AddChatListener(this);
          g_pcWorld->GetSquadMgr()->AcceptSolicitation(
              m_cRequests.m_pacList[i].GetFrom(),
              m_cRequests.m_pacList[i].GetSquad());
          g_pcWorld->GetSquadMgr()->RemoveRequest(
              m_cRequests.m_pacList[i].m_sId.m_dwId);
          break;
      }
    }
  }
  FillRequestList();
}

// Like AcceptRequest, but tells the other side no.
// FUNCTION: AOA_2_8_0 0x45E000
// ?DenyRequest@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::DenyRequest() {
  LVITEM sItem;
  memset(&sItem, 0, sizeof(sItem));
  sItem.mask = LVIF_IMAGE;
  int iSel = ListView_GetSelectionMark(m_hMOTDListWnd);
  sItem.mask = LVIF_TEXT | LVIF_PARAM;
  sItem.iItem = iSel;
  sItem.iSubItem = 0;
  ListView_GetItem(m_hMOTDListWnd, &sItem);
  DWORD dwId = sItem.lParam;
  for (unsigned int i = 0u; i < m_cRequests.m_uCount; i++) {
    if (m_cRequests.m_pacList[i].m_sId.m_dwId == dwId) {
      switch (m_cRequests.m_pacList[i].m_sId.m_dwKind) {
        case REQUEST_NOTE:
          g_pcWorld->GetSquadMgr()->AddListener(this);
          g_pcComm->AddChatListener(this);
          g_pcWorld->GetSquadMgr()->RemoveRequest(
              m_cRequests.m_pacList[i].m_sId.m_dwId);
          break;
        case REQUEST_INVITATION:
          g_pcWorld->GetSquadMgr()->AddListener(this);
          g_pcComm->AddChatListener(this);
          g_pcWorld->GetSquadMgr()->DenyInvite(
              g_pcWorld->m_acSelf[0].m_szName,
              m_cRequests.m_pacList[i].GetFrom());
          g_pcWorld->GetSquadMgr()->RemoveRequest(
              m_cRequests.m_pacList[i].m_sId.m_dwId);
          break;
        case REQUEST_SOLICITATION:
          g_pcWorld->GetSquadMgr()->AddListener(this);
          g_pcComm->AddChatListener(this);
          g_pcWorld->GetSquadMgr()->DenySolicitation(
              m_cRequests.m_pacList[i].GetFrom(),
              m_cRequests.m_pacList[i].GetSquad());
          g_pcWorld->GetSquadMgr()->RemoveRequest(
              m_cRequests.m_pacList[i].m_sId.m_dwId);
          break;
      }
    }
  }
  FillRequestList();
}

// Removes all selected requests without an answer. The numbers are gathered
// first, since removing changes the list.
// FUNCTION: AOA_2_8_0 0x45E1C0
// ?DeleteRequests@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::DeleteRequests() {
  CVarArray<DWORD> cIds(true);
  int iItem = 0;
  if ((ListView_GetItemState(m_hMOTDListWnd, 0, LVIS_SELECTED) &
       LVIS_SELECTED) == 0u)
    iItem = ListView_GetNextItem(m_hMOTDListWnd, 0, LVNI_SELECTED);
  while (iItem != -1) {
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    ListView_GetItem(m_hMOTDListWnd, &sItem);
    cIds.Add(sItem.lParam);
    iItem = ListView_GetNextItem(m_hMOTDListWnd, iItem, LVNI_SELECTED);
  }
  for (unsigned int i = 0u; i < cIds.GetCount(); i++) {
    for (unsigned int j = 0u; j < m_cRequests.m_uCount; j++) {
      if (m_cRequests.m_pacList[j].m_sId.m_dwId == cIds[i])
        g_pcWorld->GetSquadMgr()->RemoveRequest(
            m_cRequests.m_pacList[j].m_sId.m_dwId);
    }
  }
  FillRequestList();
}

// The own player's statistics, name and value in two columns.
// FUNCTION: AOA_2_8_0 0x45E310
// ?InitUserInfo@CAOAStationDlg@@QAEXPAUHWND__@@@Z
void CAOAStationDlg::InitUserInfo(HWND hDlg) {
  SetDlgItemText(hDlg, IDC_INFO_HANDLE, m_psPlayer->m_szName);
  if (!g_pcWorld->m_acSelf[0].IsOnline()) {
    HWND hItem = GetDlgItem(hDlg, IDC_ST_CHANGE_PASSWORD);
    EnableWindow(hItem, FALSE);
  }
  HWND hList = GetDlgItem(hDlg, IDC_INFO_LIST);
  LVCOLUMN sColumn;
  sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
  sColumn.iSubItem = 0;
  sColumn.pszText = "Statistic";
  sColumn.cx = STATISTIC_COLUMN_WIDTH;
  ListView_InsertColumn(hList, 0, &sColumn);
  sColumn.iSubItem = 1;
  sColumn.pszText = "Value";
  ListView_InsertColumn(hList, 1, &sColumn);

  CVarArray<CStr> cNames;
  CVarArray<CStr> cValues;
  char acValue[PLAYER_HANDLE_LEN];
  cNames.Add("Score");
  cNames.Add("Rating");
  cNames.Add("Kills");
  cNames.Add("Deaths");
  cNames.Add("Shots Fired");
  cNames.Add("Shots Connected");
  cNames.Add("Shot Percentage");
  cNames.Add("Hours Played");
  itoa(m_psPlayer->GetScore(), acValue, DECIMAL_RADIX);
  cValues.Add(acValue);
  int iRating = (int)m_psPlayer->GetRating();
  itoa(iRating, acValue, DECIMAL_RADIX);
  cValues.Add(acValue);
  itoa(m_psPlayer->GetKills(), acValue, DECIMAL_RADIX);
  cValues.Add(acValue);
  itoa(m_psPlayer->GetDeaths(), acValue, DECIMAL_RADIX);
  cValues.Add(acValue);
  itoa(m_psPlayer->GetShotsFired(), acValue, DECIMAL_RADIX);
  cValues.Add(acValue);
  itoa(m_psPlayer->GetShotsHit(), acValue, DECIMAL_RADIX);
  cValues.Add(acValue);
  int iAccuracy;
  if (m_psPlayer->GetShotsFired() != 0u) {
    iAccuracy = (int)m_psPlayer->m_dwShotsHit /
                ((int)m_psPlayer->m_dwShotsFired / FULL_PERCENT);
  } else {
    iAccuracy = 0;
  }
  itoa(iAccuracy, acValue, DECIMAL_RADIX);
  cValues.Add(acValue);
  int iHours = m_psPlayer->m_dwSecondsPlayed / SECONDS_PER_HOUR;
  itoa(iHours, acValue, DECIMAL_RADIX);
  cValues.Add(acValue);

  for (unsigned int i = 0u; i < cNames.GetCount(); i++) {
    LVITEM sName;
    memset(&sName, 0, sizeof(sName));
    sName.mask = LVIF_TEXT;
    sName.iItem = i;
    sName.iSubItem = 0;
    CStr cText(cNames.GetList()[i]);
    sName.pszText = cText.m_pcStr;
    ListView_InsertItem(hList, &sName);
    ListView_SetItem(hList, &sName);
    LVITEM sValue;
    memset(&sValue, 0, sizeof(sValue));
    sValue.mask = LVIF_TEXT;
    sValue.iItem = i;
    sValue.iSubItem = 1;
    cText = cValues.GetList()[i];
    sValue.pszText = cText.m_pcStr;
    ListView_InsertItem(hList, &sValue);
    ListView_SetItem(hList, &sValue);
  }
}

// FUNCTION: AOA_2_8_0 0x45EAF0
// ?OnPasswordChanged@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnPasswordChanged() {
  if (g_pcComm->m_bPasswordChanged)
    MessageBox(NULL, "Your password has been changed.", "Success", MB_OK);
  else
    MessageBox(NULL, "Your password was not changed.", "Failure", MB_OK);
}

// The user info dialog.
// FUNCTION: AOA_2_8_0 0x45EB30
// ?UserInfoDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK UserInfoDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG:
      g_pcAOAStationDlg->InitUserInfo(hDlg);
      break;
    case WM_CLOSE:
      return FALSE;
    case WM_COMMAND:
      switch (wId) {
        case IDC_ST_COMMIT:
          if (wNotify == BN_CLICKED) {
            CStr cOld(PASSWORD_ROOM);
            GetDlgItemText(hDlg, IDC_PRF_OLD_PASSWORD, cOld.GetBuffer(),
                           PASSWORD_LEN);
            cOld.UpdateLength();
            CStr cNew(PASSWORD_ROOM);
            GetDlgItemText(hDlg, IDC_PRF_NEW_PASSWORD, cNew.GetBuffer(),
                           PASSWORD_LEN);
            cNew.UpdateLength();
            CStr cConfirm(PASSWORD_ROOM);
            GetDlgItemText(hDlg, IDC_PRF_CONFIRM_PASSWORD, cConfirm.GetBuffer(),
                           PASSWORD_LEN);
            cConfirm.UpdateLength();
            if (strcmp(cNew.Str(), cConfirm.Str()) != 0) {
              MessageBox(hDlg, "You seemed to have mistyped your new password.",
                         "Try Again", MB_OK);
              break;
            }
            g_pcComm->ChangePassword(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId,
                                     cOld.GetBuffer(), cNew.GetBuffer());
            CAOAStationDlg* pDlg = g_pcAOAStationDlg;
            g_pcWorld->GetSquadMgr()->AddListener(pDlg);
            g_pcComm->AddChatListener(pDlg);
            EnableControl(hDlg, IDC_PRF_OLD_PASSWORD, FALSE);
            EnableControl(hDlg, IDC_PRF_NEW_PASSWORD, FALSE);
            EnableControl(hDlg, IDC_PRF_CONFIRM_PASSWORD, FALSE);
            EnableControl(hDlg, IDC_ST_COMMIT, FALSE);
          }
          break;
        case IDC_ST_CHANGE_PASSWORD:
          if (wNotify == BN_CLICKED) {
            EnableControl(hDlg, IDC_PRF_OLD_PASSWORD, TRUE);
            EnableControl(hDlg, IDC_PRF_NEW_PASSWORD, TRUE);
            EnableControl(hDlg, IDC_PRF_CONFIRM_PASSWORD, TRUE);
            EnableControl(hDlg, IDC_ST_COMMIT, TRUE);
          }
          break;
        default:
          return TRUE;
      }
      return FALSE;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hDlg, 1);
      break;
  }
  return FALSE;
}

// New chat text: append it to the message list in lines of 39 characters.
// FUNCTION: AOA_2_8_0 0x45EE90
// ?OnChatText@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnChatText() {
  m_hMessageList = GetDlgItem(m_hWnd, IDC_ST_MESSAGE_LIST);
  char* pcText = g_pcComm->GetChatText();
  char acLine[CHAT_LINE_ROOM] = "";
  int iLines = strlen(pcText) / (CHAT_LINE_ROOM - 1u) + 1u;
  for (int i = 0; i < iLines; i++) {
    int iLength;
    if (i == iLines - 1)
      iLength = strlen(pcText) - (iLines - 1) * (CHAT_LINE_ROOM - 1);
    else
      iLength = CHAT_LINE_ROOM - 1;
    for (int j = 0; j < iLength; j++)
      acLine[j] = pcText[i * (CHAT_LINE_ROOM - 1) + j];
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = ListView_GetItemCount(m_hMessageList);
    sItem.iSubItem = 0;
    sItem.pszText = acLine;
    ListView_InsertItem(m_hMessageList, &sItem);
    ListView_SetItem(m_hMessageList, &sItem);
    ListView_EnsureVisible(m_hMessageList, sItem.iItem, 0);
    memset(acLine, 0, sizeof(acLine) - 1u);
  }
}

// Fill the handle combo and select the current handle when it is listed.
// FUNCTION: AOA_2_8_0 0x45F000
// ?OnHandleList@CAOAStationDlg@@UAEXPAY0CA@D@Z
void CAOAStationDlg::OnHandleList(char (*pacHandles)[NAME_LEN]) {
  char acSelect[HANDLE_SELECT_ROOM];
#if AOA_VERSION >= AOA_2_8_2
  g_cLog.Printf("Got aliases!");
#endif
  HWND hCombo = GetDlgItem(m_hWnd, IDC_PRF_HANDLE);
  ComboBox_ResetContent(hCombo);
  bool bFound = false;
  for (int i = 0; i < MAX_HANDLES; i++) {
    if (pacHandles[i][0]) {
      ComboBox_InsertString(hCombo, 0, pacHandles[i]);
      if (strcmp(pacHandles[i], g_pcWorld->m_acSelf[0].m_psPlayer->m_szName) ==
          0)
        bFound = true;
      strcpy(acSelect, pacHandles[i]);
    }
  }
  if (g_pcWorld->m_acSelf[0].m_psPlayer->m_szName[0] && bFound)
    strcpy(acSelect, g_pcWorld->m_acSelf[0].m_psPlayer->m_szName);
  ComboBox_SelectString(hCombo, -1, acSelect);
}

// FUNCTION: AOA_2_8_0 0x45F120
// ?StationMessageBox@CAOAStationDlg@@UAEXPBD@Z
void CAOAStationDlg::StationMessageBox(const char* pcText) {
  if (!g_pcScene->m_bFlightModeActive)
    MessageBox(m_hWnd, pcText, "Message", MB_OK);
}

// FUNCTION: AOA_2_8_0 0x45F150
// ?OnHandleMissing@CAOAStationDlg@@UAEXPBD0@Z
void CAOAStationDlg::OnHandleMissing(const char* pcHandle,
                                     const char* pcPassword) {
  char acText[TEXT_LEN];
  sprintf(acText,
          "Handle \"%s\" does not exist, so you wish to have it created and "
          "attached to your account?",
          pcHandle);
  char* pcNewHandle = new char[NEW_HANDLE_ROOM];
  char* pcNewPassword = new char[NEW_HANDLE_ROOM];
  strcpy(pcNewHandle, pcHandle);
  strcpy(pcNewPassword, pcPassword);
  if (MessageBox(m_hWnd, acText, "Message", MB_OKCANCEL) == IDOK)
    g_pcComm->SendRequestHandleAttach(pcNewHandle, pcNewPassword, TRUE);
  delete pcNewHandle;
  delete pcNewPassword;
}

// The more-options dialog. The gamma buttons are only looked for among the
// combo box's notifications, so they never work here.
// FUNCTION: AOA_2_8_0 0x45F220
// ?OptionsDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK OptionsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                             LPARAM lParam) {
  WORD wId = LOWORD(wParam);
  WORD wNotify = HIWORD(wParam);
  switch (uMsg) {
    case WM_INITDIALOG: {
      CheckDlgButton(hDlg, IDC_OPT_GRAPHICS, g_cLoginInfo.IsGraphicsMode());
      CheckDlgButton(hDlg, IDC_OPT_INVERT_Y, g_cLoginInfo.IsInvertY());
      CheckDlgButton(hDlg, IDC_OPT_NEBULAE, g_cLoginInfo.IsNebulae());
      int iItem = SendDlgItemMessage(hDlg, IDC_OPT_THROTTLE_TRIM, CB_ADDSTRING,
                                     0u, (LPARAM) "Max Speed Change");
      SendDlgItemMessage(hDlg, IDC_OPT_THROTTLE_TRIM, CB_SETITEMDATA, iItem,
                         THROTTLE_SETS_SPEED);
      iItem = SendDlgItemMessage(hDlg, IDC_OPT_THROTTLE_TRIM, CB_ADDSTRING, 0u,
                                 (LPARAM) "Fighter Thrust");
      SendDlgItemMessage(hDlg, IDC_OPT_THROTTLE_TRIM, CB_SETITEMDATA, iItem,
                         THROTTLE_SETS_THRUST);
      SendDlgItemMessage(hDlg, IDC_OPT_THROTTLE_TRIM, CB_SETCURSEL,
                         g_cLoginInfo.IsJoyThrottleTrim(), 0);
      float fGamma = g_cLoginInfo.m_fGamma;
      WORD wGamma;
      if (fGamma <= GAMMA_NEG2)
        wGamma = IDC_OPT_GAMMA_M2;
      else if (fGamma <= GAMMA_NEG1)
        wGamma = IDC_OPT_GAMMA_M1;
      else if (fGamma <= GAMMA_NORMAL)
        wGamma = IDC_OPT_GAMMA_NORMAL;
      else if (fGamma <= GAMMA_PLUS1)
        wGamma = IDC_OPT_GAMMA_P1;
      else
        wGamma = IDC_OPT_GAMMA_P2;
      HWND hButton = GetDlgItem(hDlg, wGamma);
      Button_SetCheck(hButton, BST_CHECKED);
      SetFocus(GetDlgItem(hDlg, IDOK));
      return FALSE;
    }
    case WM_CLOSE:
      return FALSE;
    case WM_COMMAND:
      switch (wId) {
        case IDC_OPT_NEBULAE: {
          bool bOn = IsDlgButtonChecked(hDlg, IDC_OPT_NEBULAE) == BST_CHECKED;
          g_cLoginInfo.m_sFlags.m_bNebulae = bOn;
          g_pcScene->m_pcGfx->m_bNebulae = bOn;
          return FALSE;
        }
        case IDC_OPT_GRAPHICS: {
          bool bOn = IsDlgButtonChecked(hDlg, IDC_OPT_GRAPHICS) == BST_CHECKED;
          g_cLoginInfo.m_sFlags.m_bGraphicsMode = bOn;
          return FALSE;
        }
        case IDOK:
          if (wNotify == BN_CLICKED) {
            EndDialog(hDlg, 1);
            return FALSE;
          }
          break;
        case IDC_OPT_INVERT_Y: {
          bool bOn = IsDlgButtonChecked(hDlg, IDC_OPT_INVERT_Y) == BST_CHECKED;
          g_cLoginInfo.m_sFlags.m_bInvertY = bOn;
          return FALSE;
        }
        case IDC_ST_RESET_HUD:
          if (wNotify == BN_CLICKED) {
            g_pcWorld->ResetHud();
            if (g_pcAOAStationDlg != NULL) {
              SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                             "Hud settings are Reset.");
              return FALSE;
            }
          }
          break;
        case IDC_OPT_THROTTLE_TRIM:
          // a slip of the original: the IDs of the gamma buttons are looked for
          // in the notification code, so they never fit
          switch (HIWORD(wParam)) {
            case IDC_OPT_GAMMA_P1:
              g_cLoginInfo.m_fGamma = GAMMA_PLUS1;
              if (g_pcAOAStationDlg != NULL) {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                               "Increasing in-game gamma to PLUS1.");
                return FALSE;
              }
              break;
            case IDC_OPT_GAMMA_NORMAL:
              g_cLoginInfo.m_fGamma = GAMMA_NORMAL;
              if (g_pcAOAStationDlg != NULL) {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                               "Setting in-game gamma to NORMAL.");
                return FALSE;
              }
              break;
            case CBN_SELCHANGE: {
              int iItem = SendDlgItemMessage(hDlg, IDC_OPT_THROTTLE_TRIM,
                                             CB_GETCURSEL, 0u, 0);
              g_cLoginInfo.m_sFlags.m_bJoyThrottleTrim =
                  SendDlgItemMessage(hDlg, IDC_OPT_THROTTLE_TRIM,
                                     CB_GETITEMDATA, iItem,
                                     0) == THROTTLE_SETS_THRUST
                      ? true
                      : false;

              return FALSE;
            }
            case IDC_OPT_GAMMA_P2:
              g_cLoginInfo.m_fGamma = GAMMA_PLUS2;
              if (g_pcAOAStationDlg != NULL) {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                               "Increasing in-game gamma to PLUS2.");
                return FALSE;
              }
              break;
            case IDC_OPT_GAMMA_M2:
              g_cLoginInfo.m_fGamma = GAMMA_NEG2;
              if (g_pcAOAStationDlg != NULL) {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                               "Decreasing in-game gamma to NEG2.");
                return FALSE;
              }
              break;
            case IDC_OPT_GAMMA_M1:
              g_cLoginInfo.m_fGamma = GAMMA_NEG1;
              if (g_pcAOAStationDlg != NULL) {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS,
                               "Decreasing in-game gamma to NEG1.");
                return FALSE;
              }
              break;
          }
          break;
        default:
          return TRUE;
      }
      break;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hDlg, 1);
      break;
  }
  return FALSE;
}

// Asks for the new handle's password.
// FUNCTION: AOA_2_8_0 0x45F690
// ?NewHandleDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK NewHandleDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                               LPARAM lParam) {
  char acText[TEXT_LEN];
  switch (uMsg) {
    case WM_INITDIALOG:
      SetDlgItemText(hDlg, IDC_NEW_HANDLE_EMAIL, g_sDlgAccount.m_cEmail.Str());
      return FALSE;
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_NEW_HANDLE_CANCEL:
          EndDialog(hDlg, 0);
          break;
        case IDC_NEW_HANDLE_REQUEST:
          GetDlgItemText(hDlg, IDC_NEW_HANDLE_NAME, acText, EDIT_TEXT_MAX);
          g_sDlgAccount.m_cFirstName.Set(acText);
          GetDlgItemText(hDlg, IDC_NEW_HANDLE_PASSWORD, acText, EDIT_TEXT_MAX);
          g_sDlgAccount.m_cPassword.Set(acText);
          EndDialog(hDlg, IDOK);
          break;
        default:
          return TRUE;
      }
      return FALSE;
    case WM_DESTROY:
      return TRUE;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x45F7A0
// ?FindNotify@CPlayerLoginInfo@@QAEHK_N@Z
int CPlayerLoginInfo::FindNotify(DWORD dwId, bool bAdd) {
  int iIndex = -1;
  for (int i = 0; i < (int)m_cNotifies.GetCount(); i++) {
    if (m_cNotifies.m_pacList[i].m_dwId == dwId) {
      iIndex = i;
      break;
    }
  }
  if (bAdd && iIndex < 0) {
    iIndex = m_cNotifies.Add(1u, NULL);
    m_cNotifies.m_pacList[iIndex].m_dwId = dwId;
  }
  return iIndex;
}

#define IDC_ACCOUNT_FIRST_NAME 0x473
#define IDC_ACCOUNT_LAST_NAME 0x474
#define IDC_ACCOUNT_CPU 0x4F7
#define IDC_ACCOUNT_NOTIFY_UPDATES 0x4F8
#define IDC_ACCOUNT_NOTIFY_EVENTS 0x4F9
#define IDC_ACCOUNT_VIDEO 0x4FD
#define IDC_ACCOUNT_SEND 0x4A7

// Asks for the player's details and computer; fills g_sAcctInfo.
// FUNCTION: AOA_2_8_0 0x45F8F0
// ?OuterchangeDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK OuterchangeDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                                 LPARAM lParam) {
  switch (uMsg) {
    case WM_INITDIALOG: {
      SetFocus(GetDlgItem(hDlg, IDC_ACCOUNT_FIRST_NAME));
      HWND hCombo = GetDlgItem(hDlg, IDC_ACCOUNT_CPU);
      ComboBox_AddString(hCombo, "Pentium II");
      ComboBox_AddString(hCombo, "Pentium III");
      ComboBox_AddString(hCombo, "Pentium IV");
      ComboBox_AddString(hCombo, "Athalon");
      ComboBox_AddString(hCombo, "Duron");
      ComboBox_AddString(hCombo, "Other");
      hCombo = GetDlgItem(hDlg, IDC_ACCOUNT_VIDEO);
      ComboBox_AddString(hCombo, "Generic 8MB");
      ComboBox_AddString(hCombo, "Generic 16MB");
      ComboBox_AddString(hCombo, "Generic 32MB");
      ComboBox_AddString(hCombo, "Voodoo 2");
      ComboBox_AddString(hCombo, "Voodoo 3");
      ComboBox_AddString(hCombo, "Voodoo 5");
      ComboBox_AddString(hCombo, "GeForce");
      ComboBox_AddString(hCombo, "TNT 2");
      ComboBox_AddString(hCombo, "Matrox G200");
      ComboBox_AddString(hCombo, "Matrox G400/450");
      ComboBox_AddString(hCombo, "ATI");
      ComboBox_AddString(hCombo, "Other");
      Button_SetCheck(GetDlgItem(hDlg, IDC_ACCOUNT_NOTIFY_UPDATES),
                      BST_CHECKED);
      return FALSE;
    }
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_ACCOUNT_CANCEL:
          EndDialog(hDlg, 0);
          return TRUE;
        case IDC_ACCOUNT_SEND:
          GetDlgItemText(hDlg, IDC_ACCOUNT_FIRST_NAME,
                         g_sAcctInfo.m_acFirstName,
                         sizeof(g_sAcctInfo.m_acFirstName));
          GetDlgItemText(hDlg, IDC_ACCOUNT_LAST_NAME, g_sAcctInfo.m_acLastName,
                         sizeof(g_sAcctInfo.m_acLastName));
          GetDlgItemText(hDlg, IDC_NEW_ACCOUNT_EMAIL, g_sAcctInfo.m_acEmail,
                         sizeof(g_sAcctInfo.m_acEmail));
          g_sAcctInfo.m_bNotifyUpdates =
              IsDlgButtonChecked(hDlg, IDC_ACCOUNT_NOTIFY_UPDATES) ==
              BST_CHECKED;
          g_sAcctInfo.m_bNotifyEvents =
              IsDlgButtonChecked(hDlg, IDC_ACCOUNT_NOTIFY_EVENTS) ==
              BST_CHECKED;
          GetDlgItemText(hDlg, IDC_ACCOUNT_CPU, g_sAcctInfo.m_acProcessor,
                         sizeof(g_sAcctInfo.m_acProcessor) - 1u);
          GetDlgItemText(hDlg, IDC_ACCOUNT_VIDEO, g_sAcctInfo.m_acVideoCard,
                         sizeof(g_sAcctInfo.m_acVideoCard) - 1u);
          EndDialog(hDlg, IDOK);
          return TRUE;
      }
      return FALSE;
    case WM_DESTROY:
      return TRUE;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x45FB50
// ?GetPlayerId@CAOAStationDlg@@QAEHXZ
int CAOAStationDlg::GetPlayerId() {
  return g_pcWorld->m_acSelf[0].m_psPlayer->m_dwId;
}

#if AOA_VERSION >= AOA_2_8_2
// FUNCTION: AOA_2_9_2 0x45E3A0
// FUNCTION: AOA_2_8_2 0x45E790
// ?GetPlayerName@CAOAStationDlg@@QAEPBDXZ
const char* CAOAStationDlg::GetPlayerName() {
  return g_pcWorld->m_acSelf[0].m_psPlayer->m_szName;
}
#endif

// FUNCTION: AOA_2_8_0 0x45FB70
// ?GetSquadMgr@CAOAStationDlg@@QAEPAVCSquadMgr@@XZ
CSquadMgr* CAOAStationDlg::GetSquadMgr() { return g_pcWorld->GetSquadMgr(); }

// FUNCTION: AOA_2_8_0 0x45FB80
// ?GetEligibleSquadList@CAOAStationDlg@@QAEPAKPAI@Z
DWORD* CAOAStationDlg::GetEligibleSquadList(unsigned int* puEntries) {
  return g_pcWorld->m_acSelf[0].GetEligibleSquadList(puEntries);
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// TEMPLATE: AOA_2_8_0 0x4DB0A0
// ?Add@?$CVarArray@USListColumn@@@@QAEIIPBUSListColumn@@@Z
// TEMPLATE: AOA_2_8_0 0x4C82E0
// ??1?$CVarArray@USSquadListEntry@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x45FBA0
// ?Remove@?$CVarArray@USSquadRequestEntry@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4074C0
// ?Add@?$CVarArray@USSquadRequestEntry@@@@QAEIIPBUSSquadRequestEntry@@@Z
// TEMPLATE: AOA_2_8_0 0x45FD20
// ?Add@?$CVarArray@VCStr@@@@QAEIIPBVCStr@@@Z
// FUNCTION: AOA_2_8_0 0x407730
// ??0SSquadRequestEntry@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4035C0
// ??_ESSquadListEntry@@QAEPAXI@Z

// only in 2.9.2 at a place of their own
// SYNTHETIC: AOA_2_9_2 0x4019D0
// ??_ESSquadRequestEntry@@QAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x45C800
// ?GetRequestList@CSquadMgr@@QAE?AV?$CVarArray@USSquadRequestEntry@@@@XZ
