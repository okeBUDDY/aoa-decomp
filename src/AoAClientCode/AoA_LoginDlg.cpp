// Login window logic: LoginDlgProc and the CAOALoginDlg helpers.
// The file's name is in the asserts of 2.0.0 and 2.3.1; later builds have none.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: the headers need each other in this order
#include "StdAfx.h"
#include <hlink.h>
#include <windowsx.h>
#include <stdio.h>
#include <direct.h>
#include "LogFile.hpp"
// clang-format on
#include "AOALoginDlg.h"
#include "AOAStationDlg.h"
#include "AoAClient.h"
#include "AoAGame.h"
#include "AoAScene.h"
#include "AoA_Notify.hpp"
#include "ClientComm.h"
#include "DataFile.hpp"
#include "LoginDlg.h"
#include "PlayerLoginInfo.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"

#define WINDOWS_NT4 4u
#define HOST_LEN 28             // of a server's name
#define SERVER_LIST_SLEEP 100u  // ms between two looks
#define LOGIN_SLEEP 10u
#define LOGIN_RETRY_SLEEP 50u
#define BYTES_PER_KB_SHOWN 1000.0f
#define SOUND_LIST_FILE "schk.dat"
// Login dialog controls (IDD 0x7F).
#define IDC_LOGIN_EMAIL 0x3F1
#define IDC_SAVE_PASSWORD 0x3F2
#define IDC_SAVE_LOGIN 0x3F3
#define IDC_LOGIN 0x3F4
#define IDC_SERVER 0x3F5
#define IDC_PLAY_OFFLINE 0x3F6
#define IDC_TUTORIAL_MODE 0x3F7  // "Tutorial Mode": offline too
#define IDC_SEND_PASSWORD 0x3F8
#define IDC_PASSWORD 0x3F9
#define IDC_QUIT 0x432
#define IDC_LOGIN_STATUS 0x434
#define IDC_CREATE_ACCOUNT 0x43E  // "CreateAccountButton"
#define IDD_ACCOUNT 0x89
#define SIGNUP_URL_LEN 128  // room for the address of the sign-up page
// The password-reminder control's text also serves as the connect status line.
#define IDC_STATUS_LINE IDC_SEND_PASSWORD

// Dialogs opened while logging in.
#define IDD_RELOGIN 0x65
#define IDD_ACCOUNT_INFO 0x67
#define IDD_HANDLE 0x9B
#define IDD_UPDATE 0x9D
#define IDD_LOGIN_ERR 0x9F

// Controls of the login error dialog (IDD_LOGIN_ERR).
#define IDC_ERR_TITLE 0x402
#define IDC_ERR_OK 0x403
#define IDC_ERR_TEXT 0x404

// Controls of the "use this handle?" dialog (IDD_HANDLE).
#define IDC_HANDLE_LOGIN 0x40B
#define IDC_HANDLE_NO 0x40C
#define IDC_HANDLE_YES 0x40D

// Buttons shared by the relogin and new account dialogs.
#define IDC_ACCOUNT_CANCEL 0x443
#define IDC_ACCOUNT_OK 0x4A7

// Controls of the relogin, new account and account dialogs.
#define IDC_RELOGIN_EMAIL 0x3F3
#define IDC_NEW_ACCOUNT_FOCUS 0x473
#define IDC_NEW_ACCOUNT_EMAIL 0x475
#define IDC_ACCOUNT_EMAIL 0x43F
#define IDC_FORM_FIRST_NAME 0x41B

// The processors to choose from in the form for a new account
#define PROCESSOR_OTHER 0
#define PROCESSOR_PENTIUM 1
#define PROCESSOR_PENTIUM_PRO 2
#define PROCESSOR_PENTIUM_II 3
#define PROCESSOR_PENTIUM_III 4
#define PROCESSOR_K6 5
#define PROCESSOR_K6_2 6
#define PROCESSOR_K6_3 7
#define PROCESSOR_K7 8
// Where the player heard of the game, in the same form
#define HEARD_FROM_OTHER 0
#define HEARD_FROM_WEB_AD 1
#define HEARD_FROM_PRINT_AD 2
#define HEARD_FROM_FRIEND 3
#define HEARD_FROM_SEARCH_ENGINE 4
#define HEARD_FROM_REVIEW 5
#define HEARD_FROM_DRAGONCON 6
#define HEARD_FROM_CONVENTION 7
// The processor speeds to choose from in the form for a new account, in MHz
#define MIN_SPEED_CHOICE 300
#define SPEED_CHOICE_STEP 100
#define MAX_SPEED_CHOICE 9999

// Controls of the resource update dialog (IDD_UPDATE).
#define IDC_UPD_QUIT 0x40E
#define IDC_UPD_FILE 0x413
#define IDC_UPD_NEXT_FILE 0x414
// the status of the file and of its record, up to 2.3.1's dialog
#define IDC_UPD_FILE_STATUS 0x415
#define IDC_UPD_RECORD_STATUS 0x416
#define IDC_UPD_TOTAL_PERCENT 0x417
#define IDC_UPD_FILE_PERCENT 0x418
#define IDC_UPD_RATE 0x419
#define IDC_UPD_ACTION 0x491
#define IDC_UPD_RESOURCE_LABEL 0x492
#define IDC_UPD_FILE_COUNT 0x554
#define IDC_UPD_TOTAL_COUNT 0x555
#define IDC_UPD_FILE_BAR 0x556
#define IDC_UPD_TOTAL_BAR 0x557

// SYNTHETIC: AOA_2_8_0 0x445960
// $E
// SYNTHETIC: AOA_2_8_0 0x445980
// $E
// GLOBAL: AOA_2_8_0 0x5E2F80
CAOALoginDlg g_cAOALoginDlg;
// GLOBAL: AOA_2_8_0 0x5E2F90
char g_acGetHost[MAXGETHOSTSTRUCT];
// GLOBAL: AOA_2_8_0 0x5E3390
bool g_bUpdateTranslating;
// GLOBAL: AOA_2_8_0 0x5E3394
int g_iUpdateState;
// GLOBAL: AOA_2_8_0 0x5E3398
HANDLE g_hHostLookup;
// GLOBAL: AOA_2_8_0 0x5E339C
char g_szHost[MAX_PATH];

// SYNTHETIC: AOA_2_8_0 0x4459C0
// $E
// SYNTHETIC: AOA_2_8_0 0x4459E0
// $E
// FUNCTION: AOA_2_8_0 0x4459F0
// ??1SDlgAccount@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x445A80
// ??0SDlgAccount@@QAE@XZ
// GLOBAL: AOA_2_8_0 0x5E34A0
SDlgAccount g_sDlgAccount;
// GLOBAL: AOA_2_8_0 0x5E34D0
bool g_bNewLogin = false;
// GLOBAL: AOA_2_8_0 0x5E34D1
bool g_bNewVersion = false;

// Nothing calls it and the linker dropped it from 2.8.0 on; build 2.7.1 has it
// at 0x473100.
int AskLogin(int iUnused, HWND hParent, HINSTANCE hInstance) {
  return DialogBoxParam(hInstance, MAKEINTRESOURCE(IDD_LOGIN), hParent,
                        (DLGPROC)LoginDlgProc, 0);
}

// Steps the resource update dialog.
// FUNCTION: AOA_2_8_0 0x445AB0
// ?RefreshUpdateWnd@@YAXXZ
void RefreshUpdateWnd() { SendMessage(g_hResDlg, WM_UPDATE, 1u, 0); }

// FUNCTION: AOA_2_8_0 0x445AD0
void CAOALoginDlg::SetLoginWnd(HWND hWnd) {
  g_cLog.Printf("(LoginTrace) initializing login dialog..Enter");

  if (m_hWnd != NULL && m_hDC != NULL) ReleaseDC(m_hWnd, m_hDC);
  m_hWnd = hWnd;

  HWND hServer = GetDlgItem(hWnd, IDC_SERVER);
  CPrefs* pPrefs = g_pcWorld->m_pcPrefs;

  CStr cTitle;
  cTitle.Format("Ace of Angels (v%d.%d.%d Beta)", g_iVersionMajor,
                g_iVersionMinor, g_iVersionBuild);
  SetWindowText(m_hWnd, cTitle.Str());

  CheckDlgButton(m_hWnd, IDC_SAVE_LOGIN, pPrefs->m_bSaveLogin);
  g_cLoginInfo.Reset();
  if (pPrefs->m_bSaveLogin || g_bAutoLogin)
    g_pcScene->LoadLoginInfo(&g_cLoginInfo, pPrefs->m_acLastLogin);
  FillFields();

  EnableWindow(GetDlgItem(m_hWnd, IDC_LOGIN), FALSE);
  EnableWindow(GetDlgItem(m_hWnd, IDC_CREATE_ACCOUNT), FALSE);
  SetDlgItemText(m_hWnd, IDC_LOGIN_STATUS,
                 "Searching for connection to Internet...");
  SetFocus(GetDlgItem(m_hWnd, IDC_PLAY_OFFLINE));

  g_pcWorld->m_pcParams->GetValue("STATION_RUNONPORT", &pPrefs->m_usPort);

  if (g_bAutoLogin) {
    SendMessage(m_hWnd, WM_COMMAND, IDC_LOGIN, 0);
  } else {
    g_hHostLookup = WSAAsyncGetHostByName(hWnd, WM_HOSTLOOKUP, "aoahost.com",
                                          g_acGetHost, MAXGETHOSTSTRUCT);
    if (g_hHostLookup == 0)
      g_cLog.Printf("CAOALoginDlg::SetLoginWnd get name failed");
  }

  OSVERSIONINFO cVersion;
  cVersion.dwOSVersionInfoSize = sizeof(cVersion);
  if (!GetVersionEx(&cVersion)) {
    MessageBox(m_hWnd, "Fatal Error: unable to detect OS version.",
               "Fatal Error", MB_OK);
    FreeAppResources();
    exit(EXIT_FAILURE);
  }
  if (cVersion.dwPlatformId == VER_PLATFORM_WIN32_NT &&
      cVersion.dwMajorVersion <= WINDOWS_NT4) {
    MessageBox(m_hWnd,
               "Ace of Angels is not supported on Windows NT\n"
               "machines due to the lack of DirectX support.\n"
               "Compatible OS's include: Windows 95, 98, ME, Win2K.",
               "Compatability Error", MB_OK);
    FreeAppResources();
    exit(EXIT_FAILURE);
  }

  g_cLog.Printf("(LoginTrace) initializing login dialog..Exit");
}

// FUNCTION: AOA_2_8_0 0x445D50
void CAOALoginDlg::FillFields() {
  SetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, g_cLoginInfo.m_cLogin.Str());
  SetDlgItemText(m_hWnd, IDC_PASSWORD, "");
  if (g_bAutoLogin) {
    if (!g_cLoginInfo.m_cPassword.IsEmpty())
      SetDlgItemText(m_hWnd, IDC_PASSWORD, g_cLoginInfo.GetPassword());
  } else if (g_cLoginInfo.IsSavePassword() &&
             !g_cLoginInfo.m_cPassword.IsEmpty())
    SetDlgItemText(m_hWnd, IDC_PASSWORD, g_cLoginInfo.GetPassword());
  CheckDlgButton(m_hWnd, IDC_SAVE_PASSWORD,
                 g_cLoginInfo.m_sFlags.m_bSavePassword);
}

// FUNCTION: AOA_2_8_0 0x445E00
// ?LoginToStation@CAOALoginDlg@@QAEJ_N@Z
// Login button handler: connects to the station server and loops until the
// server accepts the login or the user gives up. Returns LOGINPROC_CONNECTED to
// end the dialog.
LRESULT CAOALoginDlg::LoginToStation(bool bOffline) {
  g_cLog.Printf("(LoginTrace) LoginToStation(%d)", bOffline);
  ShowWindow(m_hWnd, SW_HIDE);

  CGamePlayer cLogin;
  memset(&cLogin, 0, sizeof(cLogin));
  CPrefs* pPrefs = g_pcWorld->m_pcPrefs;

  GetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, cLogin.m_acEmail,
                 sizeof(cLogin.m_acEmail));
  GetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, cLogin.m_szName,
                 sizeof(cLogin.m_szName));
  g_cLoginInfo.m_cName = cLogin.m_szName;
  GetDlgItemText(m_hWnd, IDC_PASSWORD, cLogin.m_acPassword,
                 sizeof(cLogin.m_acPassword));
  GetDlgItemText(m_hWnd, IDC_PASSWORD, cLogin.m_acPassword2,
                 sizeof(cLogin.m_acPassword2));
  g_cLoginInfo.m_cPassword = cLogin.m_acPassword;
  GetDlgItemText(m_hWnd, IDC_SERVER, g_szHost, HOST_LEN);
  pPrefs->m_cServerAddr.s_addr = inet_addr(g_szHost);

  g_cLoginInfo.m_sFlags.m_bOffline = bOffline;
  g_bNewLogin = g_pcScene->CheckLoginName(g_cLoginInfo.m_cName, false);
  g_bNewVersion = g_pcScene->CheckLoginName(g_cLoginInfo.m_cName, true);
  g_cLoginInfo.m_bNewLogin = g_bNewLogin;
  g_cLoginInfo.m_bNewVersion = g_bNewVersion;

  GetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, g_pcWorld->m_pcPrefs->m_acLastLogin,
                 EMAIL_LEN);
  g_cLoginInfo.m_cLogin = g_pcWorld->m_pcPrefs->m_acLastLogin;

  char acPassword[TEXT_LEN];
  GetDlgItemText(m_hWnd, IDC_PASSWORD, acPassword, sizeof(acPassword) - 1u);
  g_cLoginInfo.m_cPassword = acPassword;

  g_pcWorld->FreeResources();
  g_pcScene->SaveLoginInfo();

  if (bOffline) {
    g_iUpdateState = UPDATE_SOUND_LIST;
    DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_UPDATE), g_hMain,
                   ResourceUpdateDlgProc, 0);
    g_pcComm->RunOffline();
  } else {
    char cWithAccount = false;
    char acHost[NAME_LEN] = "";
    if (g_bAutoLogin) {
      in_addr cNotifyAddr = g_pcComm->m_cNotifyAddr;
      if (cNotifyAddr.s_addr != 0u) {
        strcpy(acHost, inet_ntoa(cNotifyAddr));
        g_cLog.Printf("CAOALoginDlg::LoginToStation [%s]:0x%08X", acHost,
                      g_pcComm->m_cNotifyAddr.s_addr);
      } else {
        in_addr cLastAddr = pPrefs->m_cServerAddr;
        if (cLastAddr.s_addr != 0u)
          strcpy(acHost, inet_ntoa(cLastAddr));
        else
          strcpy(acHost, STATION_ADDRESS);
      }
      strcpy(g_szHost, acHost);
      pPrefs->m_cServerAddr.s_addr = inet_addr(g_szHost);
      g_cLog.Printf("autologin [%s]", acHost);
      g_pcComm->SetServerHost(acHost);
    } else {
      GetDlgItemText(m_hWnd, IDC_SERVER, g_szHost, IP_TEXT_LEN);
      CGameNet* pNet = g_pcWorld->m_acSelf[0].m_pcNet;
      pNet->m_cServer.Set(inet_addr(g_szHost), pPrefs->GetPort());
    }

    for (;;) {
      int iServer = g_pcComm->SetLoginServer(g_szHost, pPrefs->m_usPort);
      g_pcComm->SetServerAddr(g_szHost, iServer);
      Sleep(SERVER_LIST_SLEEP);
      g_pcComm->BeginConnect();
      g_cLog.Printf("STATUS [AoA_Main.cpp]: Requesting a connection.");
      int iResult = g_pcComm->ConnectToStation(&cLogin, iServer, cWithAccount);
      while (iResult == CONNECT_PENDING) {
        g_pcComm->Poll();
        iResult = g_pcComm->GetState(NULL, NULL, NULL);
        Sleep(LOGIN_SLEEP);
      }
      g_pcComm->EndConnect();

      bool bFailed = false;
      switch (iResult) {
        case CONNECT_PENDING:
          SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Connection pending...");
          Sleep(LOGIN_RETRY_SLEEP);
          break;

        case CONNECT_NO_SERVER:
          g_cLog.Printf("No server found for login [%d] [%s]", iServer,
                        g_szHost);
          // fall through
        case CONNECT_REFUSED:
          ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                         LoginErrDlgProc, CONNECT_REFUSED);
          ShowWindow(m_hWnd, SW_RESTORE);
          SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN));
          SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Please try again...");
          bFailed = true;
          break;

        case CONNECT_BAD_LOGIN:
          ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                         LoginErrDlgProc, CONNECT_BAD_LOGIN);
          ShowWindow(m_hWnd, SW_RESTORE);
          SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_EMAIL));
          SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Enter login information.");
          bFailed = true;
          break;

        case CONNECT_BAD_PASSWORD:
          ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                         LoginErrDlgProc, CONNECT_BAD_PASSWORD);
          ShowWindow(m_hWnd, SW_RESTORE);
          SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_EMAIL));
          SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Enter login information.");
          bFailed = true;
          break;

        case CONNECT_TIMEOUT:
        case CONNECT_BAD_IP:
          SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Connection timeout.");
          ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                         LoginErrDlgProc, CONNECT_TIMEOUT);
          ShowWindow(m_hWnd, SW_RESTORE);
          SetFocus(GetDlgItem(m_hWnd, IDC_SERVER));
          SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Invalid server IP.");
          goto Fail;

        case CONNECT_BAD_VERSION:
          ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                         LoginErrDlgProc, CONNECT_BAD_VERSION);
          ShowWindow(m_hWnd, SW_RESTORE);
          goto Fail;

        case CONNECT_NO_USER: {
          ShowWindow(m_hWnd, SW_HIDE);
          strcpy(cLogin.m_szName, cLogin.m_acEmail);
#if AOA_VERSION >= AOA_2_9_2
          MessageBox(
              m_hWnd,
              "Player does not exist, please select 'create new account' "
              "to create it",
              "Status", MB_OK);
          ShowWindow(m_hWnd, SW_RESTORE);
          goto Fail;
#else
          int iAtSigns = 0;
          for (unsigned int i = 0u; i < strlen(cLogin.m_acEmail); i++) {
            if (cLogin.m_acEmail[i] == '@') iAtSigns++;
          }
          if (iAtSigns == 0) {
            if (cLogin.m_acPassword[0] == '\0') {
              MessageBox(m_hWnd, "Please specify a password", "Status", MB_OK);
              ShowWindow(m_hWnd, SW_RESTORE);
              goto Fail;
            }
            if (!DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_HANDLE),
                                g_hMain, HandleDlgProc, 0)) {
              ShowWindow(m_hWnd, SW_HIDE);
              DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR),
                             g_hMain, LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
              ShowWindow(m_hWnd, SW_RESTORE);
              SetDlgItemText(m_hWnd, IDC_STATUS_LINE,
                             "Handle may not contain '@'");
              goto Fail;
            }
            g_sDlgAccount.m_cEmail = cLogin.m_acEmail;
            cLogin.m_bNewHandle = true;
            strcpy(cLogin.m_acFirstName, "D-First");
            strcpy(cLogin.m_acLastName, "D-Last");
            cWithAccount = true;
            ShowWindow(m_hWnd, SW_RESTORE);
            break;
          } else if (iAtSigns == 1) {
            g_cLog.Printf(
                "CStationServer::ReceiveStoredFromNameserver email [%s] is not "
                "an email",
                cLogin.m_acEmail);
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                           LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE,
                           "Cannot continue without valid login.");
            goto Fail;
          } else {
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                           LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE,
                           "Handle may not contain '@'");
            goto Fail;
          }
#endif
        }

        case CONNECT_BAD_EMAIL:
          ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                         LoginErrDlgProc, CONNECT_BAD_EMAIL);
          ShowWindow(m_hWnd, SW_RESTORE);
          goto Fail;

        case CONNECT_ACCOUNT_CREATED:
          ShowWindow(m_hWnd, SW_HIDE);
          DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                         LoginErrDlgProc, CONNECT_ACCOUNT_CREATED);
          ShowWindow(m_hWnd, SW_RESTORE);
          goto Fail;

        case CONNECT_NEW_ACCOUNT:
          g_sDlgAccount.m_cPassword.Empty();
          g_sDlgAccount.m_cEmail = cLogin.m_acEmail;
          cLogin.m_bRelogin = false;
          if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ACCOUNT_INFO),
                             g_hMain, NewAccountDlgProc, 0) != IDOK) {
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                           LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
            ShowWindow(m_hWnd, SW_RESTORE);
            goto Fail;
          }
          strcpy(cLogin.m_acFirstName, g_sDlgAccount.m_cFirstName.Str());
          strcpy(cLogin.m_acLastName, g_sDlgAccount.m_cLastName.Str());
          cWithAccount = true;
          cLogin.m_bNewAccount = true;
          break;

        case CONNECT_RELOGIN:
          g_sDlgAccount.m_cEmail.Empty();
          g_sDlgAccount.m_cPassword.Empty();
          strcpy(cLogin.m_szName, cLogin.m_acEmail);
          if (!DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_RELOGIN),
                              g_hMain, ReloginDlgProc, 0)) {
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMain,
                           LoginErrDlgProc, CONNECT_BAD_LOGIN);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_EMAIL));
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Enter login information.");
            goto Fail;
          }
          cWithAccount = true;
          cLogin.m_bRelogin = true;
          strcpy(cLogin.m_acEmail, g_sDlgAccount.m_cEmail.Str());
          strcpy(cLogin.m_acPassword2, g_sDlgAccount.m_cPassword.Str());
          break;

        case CONNECT_OK:
          g_pcScene->SaveLoginInfo();
          SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Connection established...");
          g_cLog.Printf("server [%d]", iServer);
          SetDlgItemText(m_hWnd, IDC_STATUS_LINE,
                         "Syncronizing Resources( please wait )");
          ShowWindow(m_hWnd, SW_HIDE);
          g_pcScene->StartWakeupTimer();
          g_iUpdateState = UPDATE_DOWNLOAD;
          if (!g_pcComm->m_bNotifyAutoLogin)
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_UPDATE), g_hMain,
                           ResourceUpdateDlgProc, 0);
          g_pcComm->SendPacketBeginSerialLoad();
          goto Connected;

        default:
          g_cLog.Printf("unhandled connect result [%d]", iResult);
          break;
      }
      if (bFailed) return LOGINPROC_GO_ON;
    }
  Connected:;
  }
  g_pcWorld->FreeResources();
  return LOGINPROC_CONNECTED;
Fail:
  return LOGINPROC_GO_ON;
}

// FUNCTION: AOA_2_8_0 0x446A20
LRESULT CALLBACK LoginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                              LPARAM lParam) {
  CPrefs* pPrefs;
  WORD wNotify = HIWORD(wParam);
  if (g_pcWorld != NULL) pPrefs = g_pcWorld->m_pcPrefs;

  switch (uMsg) {
    case WM_INITDIALOG:
      g_cAOALoginDlg.SetLoginWnd(hWnd);
      return LOGINPROC_GO_ON;

    case WM_CLOSE:
      return 0;

    case WM_DESTROY:
      if (g_cAOALoginDlg.m_hDC != NULL) {
        DeleteDC(g_cAOALoginDlg.m_hDC);
        g_cAOALoginDlg.m_hDC = NULL;
      }
      if (g_cAOALoginDlg.m_hBitmap != NULL) {
        DeleteObject(g_cAOALoginDlg.m_hBitmap);
        g_cAOALoginDlg.m_hBitmap = NULL;
        return LOGINPROC_GO_ON;
      }
      break;

    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_QUIT:
          g_pcWorld->FreeResources();
          if (g_cAOALoginDlg.m_hDC != NULL) {
            DeleteDC(g_cAOALoginDlg.m_hDC);
            g_cAOALoginDlg.m_hDC = NULL;
          }
          if (g_cAOALoginDlg.m_hBitmap != NULL) {
            DeleteObject(g_cAOALoginDlg.m_hBitmap);
            g_cAOALoginDlg.m_hBitmap = NULL;
          }
          g_bQuit = true;
          EndDialog(hWnd, 0);
          return LOGINPROC_GO_ON;

        case IDC_LOGIN:
          return g_cAOALoginDlg.LoginToStation(false);

        case IDC_CREATE_ACCOUNT: {
          HWND hParent = GetParent(hWnd);
#if AOA_VERSION >= AOA_2_9_2
          // accounts are made on the web page now
          WCHAR awUrl[SIGNUP_URL_LEN];
          MultiByteToWideChar(CP_ACP, 0u,
                              "http://www.aceofangels.com/cgi-local/"
                              "wrapit_nolinks.pl?file='players/signup.html'",
                              -1, awUrl, SIGNUP_URL_LEN);
          IBindCtx* pBind = NULL;
          CreateBindCtx(0u, &pBind);
          if (pBind != NULL) {
            HlinkSimpleNavigateToString(awUrl, NULL, NULL, NULL, pBind, NULL,
                                        HLNF_OPENINNEWWINDOW, 0u);
            pBind->Release();
          }
          return LOGINPROC_GO_ON;
#else
          if (DialogBoxParam((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                             MAKEINTRESOURCE(IDD_ACCOUNT), hParent,
                             AccountDlgProc, 0) != IDOK)
            break;
          if (g_cLoginInfo.m_cName.IsEmpty() ||
              g_cLoginInfo.m_cPassword.IsEmpty()) {
            MessageBox(hWnd, "Please enter non-blank fields", "Status", MB_OK);
            return LOGINPROC_GO_ON;
          }
          SetDlgItemText(hWnd, IDC_LOGIN_EMAIL, g_cLoginInfo.m_cLogin.Str());
          SetDlgItemText(hWnd, IDC_PASSWORD, g_cLoginInfo.m_cPassword.Str());
          SetDlgItemText(hWnd, IDC_LOGIN_STATUS,
                         "Press 'Login' to connect to game...");
          return g_cAOALoginDlg.LoginToStation(false);
#endif
        }

        case IDC_SEND_PASSWORD: {
          char acEmail[EMAIL_LEN];
          char acText[TEXT_LEN];
          GetDlgItemText(hWnd, IDC_LOGIN_EMAIL, acEmail, sizeof(acEmail) - 1u);
          sprintf(acText, "Request password for email account \"%s\"?",
                  acEmail);
          if (MessageBox(hWnd, acText, "Status", MB_OKCANCEL) != IDOK) break;
          g_pcComm->SendRequestPassword(acEmail);
          MessageBox(hWnd, "Password sent", "Status", MB_OK);
          return LOGINPROC_GO_ON;
        }

        case IDC_TUTORIAL_MODE:
          g_cLoginInfo.SetNewAccount(true);
          return g_cAOALoginDlg.LoginToStation(true);
        case IDC_PLAY_OFFLINE:
          return g_cAOALoginDlg.LoginToStation(true);

        case IDC_LOGIN_EMAIL: {
          if (wNotify != EN_KILLFOCUS) break;
          char acText[TEXT_LEN];
          GetDlgItemText(hWnd, LOWORD(wParam), acText, LINE_LEN);
          g_cLoginInfo.Reset();
          g_cLoginInfo.m_cLogin.Set(acText);
          if (g_pcScene->LoadLoginInfo(&g_cLoginInfo, acText)) {
            g_cAOALoginDlg.FillFields();
            return LOGINPROC_GO_ON;
          }
          SetDlgItemText(hWnd, IDC_PASSWORD, "");
          return LOGINPROC_GO_ON;
        }

        case IDC_SAVE_LOGIN:
          pPrefs->m_bSaveLogin =
              IsDlgButtonChecked(hWnd, LOWORD(wParam)) == BST_CHECKED;
          return LOGINPROC_GO_ON;

        case IDC_SAVE_PASSWORD:
          g_cLoginInfo.SetSavePassword(
              IsDlgButtonChecked(hWnd, LOWORD(wParam)) == BST_CHECKED);
          return LOGINPROC_GO_ON;

        case IDC_SERVER: {
          if (wNotify != CBN_KILLFOCUS) break;
          char acText[TEXT_LEN];
          HWND hServer = GetDlgItem(hWnd, IDC_SERVER);
          GetDlgItemText(hWnd, IDC_SERVER, acText, HOST_LEN);
          if (ComboBox_FindStringExact(hServer, -1, acText) != CB_ERR) break;
          ComboBox_AddString(hServer, acText);
          return LOGINPROC_GO_ON;
        }
      }
      break;

    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) {
        EndDialog(hWnd, 0);
        g_bQuit = true;
      }
      break;

    // The address of the game's server has come in. An address that was saved
    // before is offered next to it
    case WM_HOSTLOOKUP: {
      UINT uError = WSAGETASYNCERROR((DWORD)lParam);
      if (uError != 0u) {
        g_cLog.Printf("PANIC LoginDlgProc error [%d]", uError);
        return LOGINPROC_GO_ON;
      }

      char acOverride[NAME_LEN] = "";
      char acHost[NAME_LEN];
      strcpy(acHost,
             inet_ntoa(*(in_addr*)((hostent*)g_acGetHost)->h_addr_list[0]));
      HWND hServer = GetDlgItem(hWnd, IDC_SERVER);
      g_pcComm->SetServerHost(acHost);
      in_addr cSaved = pPrefs->m_cServerAddr;
      if (cSaved.s_addr != inet_addr(acHost))
        strcpy(acOverride, inet_ntoa(cSaved));

      int iSel;
      if (acOverride[0] != '\0') {
        ComboBox_AddString(hServer, acOverride);
        ComboBox_AddString(hServer, acHost);
        iSel = ComboBox_FindStringExact(hServer, -1, acHost);
        if (iSel == CB_ERR)
          g_cLog.Printf(
              "PANIC -- LoginDlgProc Cute, string just added, now Windows "
              "denies it exists");
        CGameNet* pNet = g_pcWorld->m_acSelf[0].m_pcNet;
        pNet->m_cServer.Set(inet_addr(acOverride), pPrefs->GetPort());
      } else {
        ComboBox_AddString(hServer, acHost);
        iSel = ComboBox_FindStringExact(hServer, -1, acHost);
        if (iSel == CB_ERR)
          g_cLog.Printf(
              "PANIC -- LoginDlgProc Cute2, string just added, now Windows "
              "denies it exists");
        CGameNet* pNet = g_pcWorld->m_acSelf[0].m_pcNet;
        pNet->m_cServer.Set(inet_addr(acHost), pPrefs->GetPort());
      }
      ComboBox_SetCurSel(hServer, iSel);
      SetDlgItemText(hWnd, IDC_LOGIN_STATUS,
                     "Connection to Internet established...");
      EnableWindow(GetDlgItem(hWnd, IDC_LOGIN), TRUE);
      EnableWindow(GetDlgItem(hWnd, IDC_CREATE_ACCOUNT), TRUE);
      SetFocus(GetDlgItem(hWnd, IDC_LOGIN));
      return LOGINPROC_GO_ON;
    }
  }
  return LOGINPROC_GO_ON;
}

static inline void AddChoice(HWND hList, const char* pcText, int iValue) {
  int iIndex = ComboBox_AddString(hList, pcText);
  ComboBox_SetItemData(hList, iIndex, iValue);
}

// Fills in the form for a new account. Nothing calls it and the linker dropped
// it from 2.8.0 on, when accounts moved to the web page; build 2.7.1 has it at
// 0x475068, in the form's dialog function.
void FillAccountForm(HWND hWnd, HWND hProcessor, HWND hSpeed, HWND hHeardFrom) {
  AddChoice(hProcessor, "Other", PROCESSOR_OTHER);
  AddChoice(hProcessor, "Pentium", PROCESSOR_PENTIUM);
  AddChoice(hProcessor, "Pentium Pro", PROCESSOR_PENTIUM_PRO);
  AddChoice(hProcessor, "Pentium II", PROCESSOR_PENTIUM_II);
  AddChoice(hProcessor, "Pentium III", PROCESSOR_PENTIUM_III);
  AddChoice(hProcessor, "AMD K6", PROCESSOR_K6);
  AddChoice(hProcessor, "AMD K6-2", PROCESSOR_K6_2);
  AddChoice(hProcessor, "AMD K6_3", PROCESSOR_K6_3);
  AddChoice(hProcessor, "AMD K7", PROCESSOR_K7);
  ComboBox_SetCurSel(hProcessor, g_cLoginInfo.m_iProcessor);

  AddChoice(hSpeed, "< 300", MIN_SPEED_CHOICE);
  AddChoice(hSpeed, "< 400", 400);
  AddChoice(hSpeed, "< 500", 500);
  AddChoice(hSpeed, "< 600", 600);
  AddChoice(hSpeed, "< 700", 700);
  AddChoice(hSpeed, "< 800", 800);
  AddChoice(hSpeed, "< 900", 900);
  AddChoice(hSpeed, "< 1000", 1000);
  AddChoice(hSpeed, "> 1000", MAX_SPEED_CHOICE);
  ComboBox_SetCurSel(hSpeed, (g_cLoginInfo.m_uProcessorMHz - MIN_SPEED_CHOICE) /
                                 SPEED_CHOICE_STEP);

  AddChoice(hHeardFrom, "Other Source", HEARD_FROM_OTHER);
  AddChoice(hHeardFrom, "Web Add", HEARD_FROM_WEB_AD);
  AddChoice(hHeardFrom, "Print Add", HEARD_FROM_PRINT_AD);
  AddChoice(hHeardFrom, "Friend", HEARD_FROM_FRIEND);
  AddChoice(hHeardFrom, "Search Engine", HEARD_FROM_SEARCH_ENGINE);
  AddChoice(hHeardFrom, "Online Review", HEARD_FROM_REVIEW);
  AddChoice(hHeardFrom, "DragonCon", HEARD_FROM_DRAGONCON);
  AddChoice(hHeardFrom, "Other Convention", HEARD_FROM_CONVENTION);
  ComboBox_SetCurSel(hHeardFrom, g_cLoginInfo.m_iHeardFrom);

  TIME_ZONE_INFORMATION sZone;
  memset(&sZone, 0, sizeof(sZone));
  GetTimeZoneInformation(&sZone);
  g_cLoginInfo.m_iTimeZoneBias = sZone.Bias;
  SetFocus(GetDlgItem(hWnd, IDC_FORM_FIRST_NAME));
}

// The name is from the dialog's own warning.
// FUNCTION: AOA_2_8_0 0x447130
// ?ResourceUpdateDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK ResourceUpdateDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                    LPARAM lParam) {
  DWORD dwFileTotal = 0u;
  DWORD dwFileDone = 0u;
  DWORD dwRate = 0u;
  DWORD dwTotal = 0u;
  DWORD dwDone = 0u;
  DWORD dwVerifyTotal = 0u;
  DWORD dwVerifyDone = 0u;
  int iRecvState = g_pcComm->m_iRecvFileState;
  char acText[LINE_LEN];

  switch (uMsg) {
    case WM_CLOSE:
      g_bQuit = true;
      g_cLog.Printf("Ending update Dialog 1");
      EndDialog(hWnd, 1);
      return -1;

    case WM_DESTROY:
      g_hResDlg = NULL;
      return -1;

    case WM_INITDIALOG:
      SetDlgItemText(hWnd, IDC_UPD_FILE, "Requesting List");
      SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, "Requesting List");
      SetDlgItemText(hWnd, IDC_UPD_FILE_STATUS, "---");
      SetDlgItemText(hWnd, IDC_UPD_RECORD_STATUS, "---");
      SetDlgItemText(hWnd, IDC_UPD_TOTAL_PERCENT, "0");
      SetDlgItemText(hWnd, IDC_UPD_FILE_PERCENT, "0");
      SetDlgItemText(hWnd, IDC_UPD_RATE, "0");
      SetDlgItemText(hWnd, IDC_UPD_FILE_COUNT, "0/0");
      SetDlgItemText(hWnd, IDC_UPD_TOTAL_COUNT, "0/0");
      SetFocus(hWnd);
      g_hResDlg = hWnd;
      g_pcComm->SetRecvFileState(ceRecvFileStateRequesting);
      SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETRANGE, 0u,
                  MAKELPARAM(0, FULL_PERCENT));
      SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETRANGE, 0u,
                  MAKELPARAM(0, FULL_PERCENT));
      SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS, 0u, 0);
      SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETPOS, 0u, 0);
      return FALSE;

    case WM_UPDATE:
      switch (g_iUpdateState) {
        case UPDATE_DOWNLOAD:
          if (g_pcComm->m_bNotifyAutoLogin) {
            g_iUpdateState = UPDATE_DONE;
            return -1;
          }
          switch (iRecvState) {
            case ceRecvFileStateVerifying:
              g_pcComm->GetVerifyProgress(&dwVerifyTotal, &dwVerifyDone);
              g_pcComm->m_bPingStation = false;
              if (dwVerifyTotal != 0u)
                SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS,
                            dwVerifyDone * FULL_PERCENT / dwVerifyTotal, 0);
              SetDlgItemText(hWnd, IDC_UPD_FILE, "Verifying");
              SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, "Verifying");
              return -1;

            case ceRecvFileStateRequested:
            case ceRecvFileStateReceiving:
              g_bUpdateTranslating = false;
              g_pcComm->m_bPingStation = false;
              g_pcComm->GetRecvProgress(&dwFileTotal, &dwFileDone, &dwRate,
                                        &dwTotal, &dwDone);
              sprintf(acText, "%.2f", dwRate / BYTES_PER_KB_SHOWN);
              SetDlgItemText(hWnd, IDC_UPD_RATE, acText);
              if (dwTotal != 0u) {
                SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETPOS,
                            dwDone * FULL_PERCENT / dwTotal, 0);
                sprintf(acText, "%d%%", dwDone * FULL_PERCENT / dwTotal);
                SetDlgItemText(hWnd, IDC_UPD_TOTAL_PERCENT, acText);
              }
              sprintf(acText, "%d/%d", dwDone, dwTotal);
              SetDlgItemText(hWnd, IDC_UPD_TOTAL_COUNT, acText);
              if (dwFileTotal != 0u) {
                SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS,
                            dwFileDone * FULL_PERCENT / dwFileTotal, 0);
                sprintf(acText, "%d%%",
                        dwFileDone * FULL_PERCENT / dwFileTotal);
                SetDlgItemText(hWnd, IDC_UPD_FILE_PERCENT, acText);
              }
              sprintf(acText, "%d/%d", dwFileDone, dwFileTotal);
              SetDlgItemText(hWnd, IDC_UPD_FILE_COUNT, acText);
              if (g_pcComm->GetDataFileText()[0] == '~') {
                SetDlgItemText(hWnd, IDC_UPD_FILE, g_pcComm->m_acLocalFile);
                SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, "---");
              } else {
                SetDlgItemText(hWnd, IDC_UPD_FILE, g_pcComm->GetDataFileText());
                SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE,
                               g_pcComm->m_acLocalFile);
              }
              return -1;

            case ceRecvFileStateDone:
              g_iUpdateState = UPDATE_SOUND_LIST;
              g_pcComm->m_bPingStation = true;
              SetDlgItemText(hWnd, IDC_UPD_FILE, "Checking Sound List");
              SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, "Checking Sound List");
              SetDlgItemText(hWnd, IDC_UPD_FILE_STATUS, "---");
              SetDlgItemText(hWnd, IDC_UPD_RECORD_STATUS, "---");
              SetDlgItemText(hWnd, IDC_UPD_TOTAL_PERCENT, "0");
              SetDlgItemText(hWnd, IDC_UPD_FILE_PERCENT, "0");
              SetDlgItemText(hWnd, IDC_UPD_RATE, "0");
              SetDlgItemText(hWnd, IDC_UPD_FILE_COUNT, "0/0");
              SetDlgItemText(hWnd, IDC_UPD_TOTAL_COUNT, "0/0");
              SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS, 0u,
                          0);
              SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETPOS, 0u,
                          0);
              break;

            default:
              return -1;
          }
          // fall through
        case UPDATE_SOUND_LIST:
          if (!g_bUpdateAborted) {
            SetDlgItemText(hWnd, IDC_UPD_ACTION, "Translating Sound");
            g_iUpdateState = UPDATE_SOUNDS;
            g_bUpdateTranslating = true;
            if (!g_pcSound->IsSFXCurrent(SOUND_LIST_FILE)) {
              SetDlgItemText(hWnd, IDC_UPD_FILE, SOUND_LIST_FILE);
              SetDlgItemText(hWnd, IDC_UPD_RESOURCE_LABEL, "Progress");
              g_pcSound->MakeSFXCurrent(SOUND_LIST_FILE);
            }
            g_bUpdateTranslating = false;
          }
          // fall through
        case UPDATE_SOUNDS:
          if (!g_bUpdateAborted &&
              (g_pcSound->m_iSoundCount != 0 || g_bUpdateTranslating)) {
            CStr cText;
            cText.Format("%d/%d", g_pcSound->GetSoundsDone(),
                         g_pcSound->GetSoundCount());
            SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, cText);
            cText.Format("%d%%", g_pcSound->GetPercent());
            SetDlgItemText(hWnd, IDC_UPD_FILE_PERCENT, cText);
            SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS,
                        g_pcSound->GetPercent(), 0);
            if (g_pcSound->GetSoundCount() != 0) {
              SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETPOS,
                          g_pcSound->GetSoundsDone() * FULL_PERCENT /
                              g_pcSound->GetSoundCount(),
                          0);
              cText.Format("%d%%", g_pcSound->GetSoundsDone() * FULL_PERCENT /
                                       g_pcSound->GetSoundCount());
              SetDlgItemText(hWnd, IDC_UPD_TOTAL_PERCENT, cText);
            }
            SetDlgItemText(hWnd, IDC_UPD_FILE, g_pcSound->m_acSoundFile);
            return -1;
          }
          g_iUpdateState++;
          // fall through
        case UPDATE_THUMBNAILS:
          if (!g_bUpdateAborted) BreakOutThumbnails();
          g_iUpdateState++;
          // fall through
        case UPDATE_DONE:
          if (!g_bUpdateAborted) g_pcComm->RequestGameServers();
          g_cLog.Printf("Ending Update Dialog 0");
          EndDialog(hWnd, 0);
          return -1;

        default:
          g_cLog.Printf(
              "WARNING ResourceUpdateDlgProc unhandled default reached [%d]",
              g_iUpdateState);
          return -1;
      }

    case WM_COMMAND:
      if (LOWORD(wParam) != IDC_UPD_QUIT) return FALSE;
      g_pcComm->m_bFilletArchives = false;
      g_bQuit = true;
      EndDialog(hWnd, 1);
      return -1;
  }
  return FALSE;
}

// Tells the player why the login failed; lParam is the CONNECT_* result.
// FUNCTION: AOA_2_8_0 0x447900
// ?LoginErrDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK LoginErrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam) {
  switch (uMsg) {
    case WM_COMMAND:
      if (LOWORD(wParam) != IDC_ERR_OK) return FALSE;
      EndDialog(hDlg, 1);
      return -1;

    case WM_INITDIALOG:
      SetFocus(GetDlgItem(hDlg, IDC_ERR_OK));
      switch (lParam) {
        case CONNECT_BAD_VERSION:
          SetDlgItemText(hDlg, IDC_ERR_TITLE, "Incorrect version.");
          SetDlgItemText(
              hDlg, IDC_ERR_TEXT,
              "Please download newer version from www.AceOfAngels.com");
          break;
        case CONNECT_BAD_LOGIN:
          SetDlgItemText(hDlg, IDC_ERR_TITLE, "Invalid login.");
          SetDlgItemText(hDlg, IDC_ERR_TEXT,
                         "The password did not match the login name.");
          break;
        case CONNECT_REFUSED:
          SetDlgItemText(hDlg, IDC_ERR_TITLE, "Connection refused.");
          SetDlgItemText(hDlg, IDC_ERR_TEXT,
                         "There are currently too many online users. Please "
                         "try again later.");
          break;
        case CONNECT_TIMEOUT:
          SetDlgItemText(hDlg, IDC_ERR_TITLE, "Connection timeout.");
          SetDlgItemText(hDlg, IDC_ERR_TEXT, "Please try again");
          break;
        case CONNECT_BAD_EMAIL:
          SetDlgItemText(hDlg, IDC_ERR_TITLE, "Bad Email");
          SetDlgItemText(hDlg, IDC_ERR_TEXT,
                         "The email you entered does not appear to be valid");
          break;
        case CONNECT_NEW_ACCOUNT:
          SetDlgItemText(hDlg, IDC_ERR_TITLE, "Account Cancel");
          SetDlgItemText(hDlg, IDC_ERR_TEXT,
                         "Cannot continue without account info.");
          break;
        case CONNECT_ACCOUNT_CREATED:
          SetDlgItemText(hDlg, IDC_ERR_TITLE, "Account Creation Successful");
          SetDlgItemText(hDlg, IDC_ERR_TEXT,
                         "Your account has been created and your password "
                         "emailed to you.");
          break;
        case CONNECT_BAD_PASSWORD:
          SetDlgItemText(hDlg, IDC_ERR_TITLE, "Invalid Login");
          SetDlgItemText(
              hDlg, IDC_ERR_TEXT,
              "The password you entered for your email address was incorrect.");
          break;
        default:
          SetDlgItemText(hDlg, IDC_ERR_TITLE, "Unknown return code.");
          break;
      }
      return -1;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x447B00
// ?HandleDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK HandleDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                            LPARAM lParam) {
  switch (uMsg) {
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_HANDLE_YES:
          EndDialog(hWnd, 1);
          return -1;
        case IDC_HANDLE_NO:
          EndDialog(hWnd, 0);
          return -1;
      }
      return FALSE;

    case WM_INITDIALOG:
      SetFocus(GetDlgItem(hWnd, IDC_HANDLE_YES));
      SetDlgItemText(hWnd, IDC_HANDLE_LOGIN, g_cLoginInfo.m_cLogin.Str());
      return FALSE;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x447B90
// ?ReloginDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK ReloginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                             LPARAM lParam) {
  char acText[TEXT_LEN];

  switch (uMsg) {
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_ACCOUNT_OK:
          GetDlgItemText(hWnd, IDC_RELOGIN_EMAIL, acText, EDIT_TEXT_MAX);
          g_sDlgAccount.m_cEmail.Set(acText);
          GetDlgItemText(hWnd, IDC_PASSWORD, acText, EDIT_TEXT_MAX);
          g_sDlgAccount.m_cPassword.Set(acText);
          EndDialog(hWnd, 1);
          break;
        case IDC_ACCOUNT_CANCEL:
          EndDialog(hWnd, 0);
          return -1;
        default:
          return FALSE;
      }
      // fall through

    case WM_DESTROY:
      return -1;

    case WM_INITDIALOG:
      SetFocus(GetDlgItem(hWnd, IDC_RELOGIN_EMAIL));
      return FALSE;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x447C90
// ?AccountDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK AccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                             LPARAM lParam) {
  char acText[LINE_LEN];
  WORD wNotify = HIWORD(wParam);

  switch (uMsg) {
    case WM_INITDIALOG:
      SetFocus(GetDlgItem(hWnd, IDC_ACCOUNT_EMAIL));
      break;

    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 0);
      // fall through
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDOK:
          if (wNotify == BN_CLICKED) {
            GetDlgItemText(hWnd, IDC_ACCOUNT_EMAIL, acText,
                           sizeof(acText) - 1u);
            g_cLoginInfo.m_cLogin.Set(acText);
            GetDlgItemText(hWnd, IDC_PASSWORD, acText, sizeof(acText) - 1u);
            g_cLoginInfo.m_cPassword.Set(acText);
            EndDialog(hWnd, IDOK);
          }
          return -1;
        case IDCANCEL:
          EndDialog(hWnd, 0);
          return -1;
      }
      break;
  }
  return FALSE;
}

// FUNCTION: AOA_2_8_0 0x447D90
// ?NewAccountDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK NewAccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam) {
  switch (uMsg) {
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_ACCOUNT_OK:
          EndDialog(hWnd, IDOK);
          return -1;
        case IDC_ACCOUNT_CANCEL:
          EndDialog(hWnd, 0);
          return -1;
      }
      return FALSE;

    case WM_DESTROY:
      return -1;

    case WM_INITDIALOG:
      SetDlgItemText(hWnd, IDC_NEW_ACCOUNT_EMAIL, g_sDlgAccount.m_cEmail.Str());
      SetFocus(GetDlgItem(hWnd, IDC_NEW_ACCOUNT_FOCUS));
      return FALSE;
  }
  return FALSE;
}

// The ship and item pictures that the update takes out of images.aoa; "~" ends
// the list.
// GLOBAL: AOA_2_8_0 0x5C5E68
const char* g_apcThumbnails[] = {
    "eagle.bmp",
    "grathven.bmp",
    "janhavari.bmp",
    "kafic.bmp",
    "mkulat.bmp",
    "ngoc.bmp",
    "vasachovo.bmp",
    "zkole.bmp",
    "naroch.bmp",
    "type_1.bmp",
    "type_2.bmp",
    "type_3.bmp",
    "vrakstat.bmp",
    "natak.bmp",
    "drop_mine_a.bmp",
    "drop_mine_b.bmp",
    "drop_mine_c.bmp",
    "transport.bmp",
    "energy_module.bmp",
    "gun.bmp",
    "cannon.bmp",
    "gravity_booster.bmp",
    "shield_booster.bmp",
    "repair_points.bmp",
    "chaff.bmp",
    "decoy.bmp",
    "ecm_booster.bmp",
    "fuel.bmp",
    "drop_turret.bmp",
    "entangle.bmp",
    "nuke.bmp",
    "shield_reinforce.bmp",
    "ym.bmp",
    "vermok.bmp",
    "shrike.bmp",
    "dafusha.bmp",
    "tekan.bmp",
    "yagari.bmp",
    "dasibaz.bmp",
    "~",
};

// Unpack the thumbnail pictures from images.aoa into the images folder,
// skipping the ones already there with the right checksum.
// FUNCTION: AOA_2_8_0 0x447E30
// ?BreakOutThumbnails@@YAXXZ
void BreakOutThumbnails() {
  CDataFile cFile;
  CDataHandler cImages("images.aoa", 0);
  char acPath[TEXT_LEN];
  unsigned int uSize;
  char* pcData;
  FILE* pFile;

  _mkdir("images");
  if (!cImages.m_bOpen) {
    g_cLog.Printf("PANIC BreakOutThumbnails() could not open images");
    return;
  }
  for (int i = 0; g_apcThumbnails[i][0] != '~'; i++) {
    sprintf(acPath, "images\\%s", g_apcThumbnails[i]);
    if (cFile.Open(acPath, FILE_READ | FILE_BINARY) == DATAFILE_OK) {
#if AOA_VERSION >= AOA_2_8_2
      if (cImages.GetEntryCrc(g_apcThumbnails[i]) !=
          CalcFileCrc16(cFile.GetFile())) {
#else
      if (cImages.GetEntryCrc(g_apcThumbnails[i]) != cFile.GetCrc()) {
#endif
        pcData = cImages.GetEntry(g_apcThumbnails[i], &uSize);
        if (pcData) {
          pFile = fopen(acPath, "wb");
          if (pFile) {
            fwrite(pcData, uSize, 1u, pFile);
            fclose(pFile);
          }
          delete pcData;
        }
      }
      cFile.Close();
    } else {
      pcData = cImages.GetEntry(g_apcThumbnails[i], &uSize);
      if (pcData) {
        pFile = fopen(acPath, "wb");
        if (pFile) {
          fwrite(pcData, uSize, 1u, pFile);
          fclose(pFile);
        }
        delete pcData;
      }
    }
  }
}

// Asks whether to open the web page for new accounts. Nothing calls it and the
// linker dropped it from 2.8.0 on; build 2.7.1 has it at 0x476580.
BOOL CALLBACK SignupDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                            LPARAM lParam) {
  switch (uMsg) {
    case WM_INITDIALOG:
      SetFocus(GetDlgItem(hWnd, IDC_ACCOUNT_OK));
      break;

    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) EndDialog(hWnd, 0);
      // fall through
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_ACCOUNT_CANCEL:
          EndDialog(hWnd, IDCANCEL);
          return -1;

        case IDC_ACCOUNT_OK: {
          WCHAR awUrl[SIGNUP_URL_LEN];
          MultiByteToWideChar(
              CP_ACP, 0u, "http://www.aceofangels.com/players/newaccount.html",
              -1, awUrl, SIGNUP_URL_LEN);
          IBindCtx* pBind = NULL;
          CreateBindCtx(0u, &pBind);
          if (pBind != NULL) {
            HlinkSimpleNavigateToString(awUrl, NULL, NULL, NULL, pBind, NULL,
                                        HLNF_OPENINNEWWINDOW, 0u);
            pBind->Release();
          }
          EndDialog(hWnd, IDOK);
          return -1;
        }
      }
      break;
  }
  return FALSE;
}
