// Login window logic: LoginDlgProc and the CAOALoginDlg helpers.
// The original file is probably AoA_Input_Proc.cpp (its __FILE__ string is
// referenced just before this code); the name here is a placeholder.
#include "StdAfx.h"
#include <stdio.h>
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/Str.hpp"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "AoAClient.h"
#include "AoAGame.h"
#include "AoAScene.h"
#include "ClientComm.h"
#include "AOALoginDlg.h"
#include "LoginDlg.h"

// Login dialog controls (IDD 0x7f).
#define IDC_LOGIN_EMAIL         0x3f1
#define IDC_SAVE_PASSWORD       0x3f2
#define IDC_SAVE_LOGIN          0x3f3
#define IDC_LOGIN               0x3f4
#define IDC_SERVER              0x3f5
#define IDC_LOGIN_NEW           0x3f6
#define IDC_TUTORIAL_MODE       0x3f7   // "TutorialModeButton": offline login
#define IDC_SEND_PASSWORD       0x3f8
#define IDC_PASSWORD            0x3f9
#define IDC_QUIT                0x432
#define IDC_STATUS              0x434
#define IDC_CREATE_ACCOUNT      0x43e   // "CreateAccountButton"
#define IDD_ACCOUNT             0x89
// The password-reminder control's text also serves as the connect status line.
#define IDC_STATUS_LINE         IDC_SEND_PASSWORD

// Dialogs opened while logging in.
#define IDD_RELOGIN             0x65
#define IDD_NEW_ACCOUNT         0x67
#define IDD_HANDLE              0x9b
#define IDD_OFFLINE             0x9d
#define IDD_LOGIN_ERR           0x9f

// FUNCTION: 0x445ad0
void CAOALoginDlg::SetLoginWnd(HWND hWnd)
{
    g_cLog.Printf("(LoginTrace) initializing login dialog..Enter");

    if (m_hWnd != NULL && m_hDC != NULL)
        ReleaseDC(m_hWnd, m_hDC);
    m_hWnd = hWnd;

    HWND hServer = GetDlgItem(hWnd, IDC_SERVER);
    CPrefs* pPrefs = g_pGame->m_pPrefs;

    CStr cTitle;
    cTitle.Format("Ace of Angels (v%d.%d.%d Beta)",
                  g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);
    SetWindowText(m_hWnd, cTitle.Str());

    CheckDlgButton(m_hWnd, IDC_SAVE_LOGIN, pPrefs->m_bSaveLogin);
    g_cLoginInfo.Reset();
    if (pPrefs->m_bSaveLogin || g_bAutoLogin)
        g_pScene->LoadLoginInfo(&g_cLoginInfo, pPrefs->m_acLastLogin);
    FillFields();

    EnableWindow(GetDlgItem(m_hWnd, IDC_LOGIN), FALSE);
    EnableWindow(GetDlgItem(m_hWnd, IDC_CREATE_ACCOUNT), FALSE);
    SetDlgItemText(m_hWnd, IDC_STATUS, "Searching for connection to Internet...");
    SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_NEW));

    g_pGame->m_pParams->GetValue("STATION_RUNONPORT", &pPrefs->m_usPort);

    if (g_bAutoLogin)
    {
        SendMessage(m_hWnd, WM_COMMAND, IDC_LOGIN, 0);
    }
    else
    {
        g_hHostLookup = WSAAsyncGetHostByName(hWnd, WM_HOSTLOOKUP, "aoahost.com",
                                              g_acHostEnt, MAXGETHOSTSTRUCT);
        if (g_hHostLookup == 0)
            g_cLog.Printf("CAOALoginDlg::SetLoginWnd get name failed");
    }

    OSVERSIONINFO cVersion;
    cVersion.dwOSVersionInfoSize = sizeof(cVersion);
    if (!GetVersionEx(&cVersion))
    {
        MessageBox(m_hWnd, "Fatal Error: unable to detect OS version.", "Fatal Error", 0);
        FreeAppResources();
        exit(1);
    }
    if (cVersion.dwPlatformId == VER_PLATFORM_WIN32_NT && cVersion.dwMajorVersion <= 4)
    {
        MessageBox(m_hWnd,
                   "Ace of Angels is not supported on Windows NT\n"
                   "machines due to the lack of DirectX support.\n"
                   "Compatible OS's include: Windows 95, 98, ME, Win2K.",
                   "Compatability Error", 0);
        FreeAppResources();
        exit(1);
    }

    g_cLog.Printf("(LoginTrace) initializing login dialog..Exit");
}

// FUNCTION: 0x445d50
// Near-miss: the original tests the flag with shr/test 1 instead of test 0x80,
// and re-checks the password pointer for NULL before Str().
void CAOALoginDlg::FillFields()
{
    SetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, g_cLoginInfo.m_cLogin.Str());
    SetDlgItemText(m_hWnd, IDC_PASSWORD, "");
    if (g_bAutoLogin)
    {
        if (!g_cLoginInfo.m_cPassword.IsEmpty())
            SetDlgItemText(m_hWnd, IDC_PASSWORD, g_cLoginInfo.m_cPassword.Str());
    }
    else if (g_cLoginInfo.m_sFlags.m_bSavePassword && !g_cLoginInfo.m_cPassword.IsEmpty())
    {
        SetDlgItemText(m_hWnd, IDC_PASSWORD, g_cLoginInfo.m_cPassword.Str());
    }
    CheckDlgButton(m_hWnd, IDC_SAVE_PASSWORD, g_cLoginInfo.m_sFlags.m_bSavePassword);
}

// FUNCTION: 0x445e00
// Login button handler: connects to the station server and loops until the
// server accepts the login or the user gives up. Returns 2 to end the dialog.
// Near-miss (711 of 3200 bytes): the code is all here, but VC6 lays out the
// switch's case blocks and the deferred else-blocks in a different order, and
// a few register choices differ. The case order below gives the closest layout;
// one other order reproduces the exact size (3200) but a worse layout.
LRESULT CAOALoginDlg::LoginToStation(bool bOffline)
{
    g_cLog.Printf("(LoginTrace) LoginToStation(%d)", bOffline);
    ShowWindow(m_hWnd, SW_HIDE);

    SStationLogin cLogin;
    memset(&cLogin, 0, sizeof(cLogin));
    CPrefs* pPrefs = g_pGame->m_pPrefs;

    GetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, cLogin.m_acEmail, sizeof(cLogin.m_acEmail));
    GetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, cLogin.m_acName, sizeof(cLogin.m_acName));
    g_cLoginInfo.m_cName = cLogin.m_acName;
    GetDlgItemText(m_hWnd, IDC_PASSWORD, cLogin.m_acPassword, sizeof(cLogin.m_acPassword));
    GetDlgItemText(m_hWnd, IDC_PASSWORD, cLogin.m_acPassword2, sizeof(cLogin.m_acPassword2));
    g_cLoginInfo.m_cPassword = cLogin.m_acPassword;
    GetDlgItemText(m_hWnd, IDC_SERVER, g_acServerHost, sizeof(g_acServerHost));
    pPrefs->m_cServerAddr.s_addr = inet_addr(g_acServerHost);

    g_cLoginInfo.m_sFlags.m_bOffline = bOffline;
    g_bLoginCheck0 = g_pScene->CheckLoginName(&g_cLoginInfo.m_cName, 0);
    g_bLoginCheck1 = g_pScene->CheckLoginName(&g_cLoginInfo.m_cName, 1);
    g_cLoginInfo.m_bD4 = g_bLoginCheck0;
    g_cLoginInfo.m_bD5 = g_bLoginCheck1;

    GetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, g_pGame->m_pPrefs->m_acLastLogin, 0x3c);
    g_cLoginInfo.m_cLogin = g_pGame->m_pPrefs->m_acLastLogin;

    char acPassword[256];
    GetDlgItemText(m_hWnd, IDC_PASSWORD, acPassword, 0xff);
    g_cLoginInfo.m_cPassword = acPassword;

    g_pGame->FreeResources();
    g_pScene->OnConnected();

    if (bOffline)
    {
        g_iOfflineLogin = 1;
        DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_OFFLINE), g_hMainWnd, OfflineDlgProc, 0);
        g_pClientComm->RunOffline();
    }
    else
    {
    char cMode = 0;
    char acHost[32] = "";
    if (g_bAutoLogin)
    {
        in_addr cNotifyAddr = g_pClientComm->m_cNotifyAddr;
        if (cNotifyAddr.s_addr != 0)
        {
            strcpy(acHost, inet_ntoa(cNotifyAddr));
            g_cLog.Printf("CAOALoginDlg::LoginToStation [%s]:0x%08X", acHost,
                          g_pClientComm->m_cNotifyAddr.s_addr);
        }
        else
        {
            in_addr cLastAddr = pPrefs->m_cServerAddr;
            if (cLastAddr.s_addr != 0)
                strcpy(acHost, inet_ntoa(cLastAddr));
            else
                strcpy(acHost, "66.154.81.18");
        }
        strcpy(g_acServerHost, acHost);
        pPrefs->m_cServerAddr.s_addr = inet_addr(g_acServerHost);
        g_cLog.Printf("autologin [%s]", acHost);
        g_pClientComm->SetServerHost(acHost);
    }
    else
    {
        GetDlgItemText(m_hWnd, IDC_SERVER, g_acServerHost, 0x12);
        CGameNet* pNet = g_pGame->m_acSelf[0].m_pNet;
        pNet->m_cServer.Set(inet_addr(g_acServerHost), pPrefs->m_usPort);
    }

    for (;;)
    {
        int iServer = g_pClientComm->SetLoginServer(g_acServerHost, pPrefs->m_usPort);
        g_pClientComm->SetServerAddr(g_acServerHost, iServer);
        Sleep(100);
        g_pClientComm->BeginConnect();
        g_cLog.Printf("STATUS [AoA_Main.cpp]: Requesting a connection.");
        int iResult = g_pClientComm->ConnectToStation(&cLogin, iServer, cMode);
        while (iResult == CONNECT_PENDING)
        {
            g_pClientComm->Poll();
            iResult = g_pClientComm->GetState(NULL, NULL, NULL);
            Sleep(10);
        }
        g_pClientComm->EndConnect();

        switch (iResult)
        {
        case CONNECT_PENDING:
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Connection pending...");
            Sleep(50);
            break;

        case CONNECT_NO_USER:
        {
            ShowWindow(m_hWnd, SW_HIDE);
            strcpy(cLogin.m_acName, cLogin.m_acEmail);
            int nAt = 0;
            for (unsigned int i = 0; i < strlen(cLogin.m_acEmail); i++)
            {
                if (cLogin.m_acEmail[i] == '@')
                    nAt++;
            }
            if (nAt == 0)
            {
                if (cLogin.m_acPassword[0] != '\0')
                {
                    if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_HANDLE), g_hMainWnd, HandleDlgProc, 0))
                    {
                        g_cDlgLogin = cLogin.m_acEmail;
                        cLogin.m_bNewHandle = true;
                        strcpy(cLogin.m_acFirstName, "D-First");
                        cMode = 1;
                        strcpy(cLogin.m_acLastName, "D-Last");
                        ShowWindow(m_hWnd, SW_RESTORE);
                        break;
                    }
                    else
                    {
                        ShowWindow(m_hWnd, SW_HIDE);
                        DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
                        ShowWindow(m_hWnd, SW_RESTORE);
                        SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Handle may not contain '@'");
                        return -1;
                    }
                }
                else
                {
                    MessageBox(m_hWnd, "Please specify a password", "Status", 0);
                    ShowWindow(m_hWnd, SW_RESTORE);
                    return -1;
                }
            }
            else if (nAt == 1)
            {
                g_cLog.Printf("CStationServer::ReceiveStoredFromNameserver email [%s] is not an email",
                              cLogin.m_acEmail);
                ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
                ShowWindow(m_hWnd, SW_RESTORE);
                SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Cannot continue without valid login.");
                return -1;
            }
            else
            {
                ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
                ShowWindow(m_hWnd, SW_RESTORE);
                SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Handle may not contain '@'");
                return -1;
            }
        }

        case CONNECT_NEW_ACCOUNT:
            g_cDlgPassword.Empty();
            g_cDlgLogin = cLogin.m_acEmail;
            cLogin.m_bRelogin = false;
            if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_NEW_ACCOUNT), g_hMainWnd, NewAccountDlgProc, 0) != 1)
            {
                ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
                ShowWindow(m_hWnd, SW_RESTORE);
                return -1;
            }
            strcpy(cLogin.m_acFirstName, g_cDlgFirstName.Str());
            cMode = 1;
            strcpy(cLogin.m_acLastName, g_cDlgLastName.Str());
            cLogin.m_bNewAccount = true;
            break;

        case CONNECT_RELOGIN:
            g_cDlgLogin.Empty();
            g_cDlgPassword.Empty();
            strcpy(cLogin.m_acName, cLogin.m_acEmail);
            if (!DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_RELOGIN), g_hMainWnd, ReloginDlgProc, 0))
            {
                ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NO_LOGIN);
                ShowWindow(m_hWnd, SW_RESTORE);
                SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_EMAIL));
                SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Enter login information.");
                return -1;
            }
            cMode = 1;
            cLogin.m_bRelogin = true;
            strcpy(cLogin.m_acEmail, g_cDlgLogin.Str());
            strcpy(cLogin.m_acPassword2, g_cDlgPassword.Str());
            break;

        default:
            g_cLog.Printf("unhandled connect result [%d]", iResult);
            break;

        case CONNECT_NO_SERVER:
            g_cLog.Printf("No server found for login [%d] [%s]", iServer, g_acServerHost);
            // fall through
        case CONNECT_BAD_LOGIN:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_BAD_LOGIN);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN));
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Please try again...");
            return -1;

        case CONNECT_NO_LOGIN:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NO_LOGIN);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_EMAIL));
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Enter login information.");
            return -1;

        case CONNECT_ERR20:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_ERR20);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_EMAIL));
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Enter login information.");
            return -1;

        case CONNECT_TIMEOUT:
        case CONNECT_BAD_IP:
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Connection timeout.");
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_TIMEOUT);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetFocus(GetDlgItem(m_hWnd, IDC_SERVER));
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Invalid server IP.");
            return -1;

        case CONNECT_ERR8:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_ERR8);
            ShowWindow(m_hWnd, SW_RESTORE);
            return -1;

        case CONNECT_ERR11:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_ERR11);
            ShowWindow(m_hWnd, SW_RESTORE);
            return -1;

        case CONNECT_ERR17:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_ERR17);
            ShowWindow(m_hWnd, SW_RESTORE);
            return -1;

        case CONNECT_OK:
            g_pScene->OnConnected();
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Connection established...");
            g_cLog.Printf("server [%d]", iServer);
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Syncronizing Resources( please wait )");
            ShowWindow(m_hWnd, SW_HIDE);
            g_pScene->Deactivate();
            g_iOfflineLogin = 0;
            if (!g_pClientComm->m_bNotifyAutoLogin)
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_OFFLINE), g_hMainWnd, OfflineDlgProc, 0);
            g_pClientComm->StartStation();
            goto Connected;
        }
    }
Connected:
    ;
    }
    g_pGame->FreeResources();
    return 2;
}

// FUNCTION: 0x446a20
// Near-miss: the logic and block layout match; what is left is register
// allocation (the remember-password bitfield store and the Set() argument pushes).
LRESULT CALLBACK LoginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CPrefs* pPrefs;
    WORD wNotify = HIWORD(wParam);
    if (g_pGame != NULL)
        pPrefs = g_pGame->m_pPrefs;

    switch (uMsg)
    {
    case WM_INITDIALOG:
        g_cAOALoginDlg.SetLoginWnd(hWnd);
        return -1;

    case WM_CLOSE:
        return 0;

    case WM_DESTROY:
        if (g_cAOALoginDlg.m_hDC != NULL)
        {
            DeleteDC(g_cAOALoginDlg.m_hDC);
            g_cAOALoginDlg.m_hDC = NULL;
        }
        if (g_cAOALoginDlg.m_hBitmap != NULL)
        {
            DeleteObject(g_cAOALoginDlg.m_hBitmap);
            g_cAOALoginDlg.m_hBitmap = NULL;
            return -1;
        }
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_QUIT:
            g_pGame->FreeResources();
            if (g_cAOALoginDlg.m_hDC != NULL)
            {
                DeleteDC(g_cAOALoginDlg.m_hDC);
                g_cAOALoginDlg.m_hDC = NULL;
            }
            if (g_cAOALoginDlg.m_hBitmap != NULL)
            {
                DeleteObject(g_cAOALoginDlg.m_hBitmap);
                g_cAOALoginDlg.m_hBitmap = NULL;
            }
            g_bQuit = true;
            EndDialog(hWnd, 0);
            return -1;

        case IDC_CREATE_ACCOUNT:
        {
            HWND hParent = GetParent(hWnd);
            if (DialogBoxParam((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                               MAKEINTRESOURCE(IDD_ACCOUNT), hParent,
                               AccountDlgProc, 0) != IDOK)
                break;
            if (g_cLoginInfo.m_cName.IsEmpty() || g_cLoginInfo.m_cPassword.IsEmpty())
            {
                MessageBox(hWnd, "Please enter non-blank fields", "Status", 0);
                return -1;
            }
            SetDlgItemText(hWnd, IDC_LOGIN_EMAIL, g_cLoginInfo.m_cLogin.Str());
            SetDlgItemText(hWnd, IDC_PASSWORD, g_cLoginInfo.m_cPassword.Str());
            SetDlgItemText(hWnd, IDC_STATUS, "Press 'Login' to connect to game...");
            return g_cAOALoginDlg.LoginToStation(0);
        }

        case IDC_LOGIN:
            return g_cAOALoginDlg.LoginToStation(0);

        case IDC_SEND_PASSWORD:
        {
            char acEmail[60];
            char acText[256];
            GetDlgItemText(hWnd, IDC_LOGIN_EMAIL, acEmail, 59);
            sprintf(acText, "Request password for email account \"%s\"?", acEmail);
            if (MessageBox(hWnd, acText, "Status", MB_OKCANCEL) != IDOK)
                break;
            g_pClientComm->RequestPassword(acEmail);
            MessageBox(hWnd, "Password sent", "Status", 0);
            return -1;
        }

        case IDC_TUTORIAL_MODE:
            g_cLoginInfo.m_sFlags.m_bNewAccount = 1;
            // fall through
        case IDC_LOGIN_NEW:
            return g_cAOALoginDlg.LoginToStation(1);

        case IDC_LOGIN_EMAIL:
        {
            if (wNotify != EN_KILLFOCUS)
                break;
            char acText[256];
            GetDlgItemText(hWnd, LOWORD(wParam), acText, 128);
            g_cLoginInfo.Reset();
            g_cLoginInfo.m_cLogin.Set(acText);
            if (g_pScene->LoadLoginInfo(&g_cLoginInfo, acText))
            {
                g_cAOALoginDlg.FillFields();
                return -1;
            }
            SetDlgItemText(hWnd, IDC_PASSWORD, "");
            return -1;
        }

        case IDC_SAVE_LOGIN:
            pPrefs->m_bSaveLogin = IsDlgButtonChecked(hWnd, LOWORD(wParam)) == BST_CHECKED;
            return -1;

        case IDC_SAVE_PASSWORD:
            g_cLoginInfo.m_sFlags.m_bSavePassword = IsDlgButtonChecked(hWnd, LOWORD(wParam)) == BST_CHECKED;
            return -1;

        case IDC_SERVER:
        {
            if (wNotify != CBN_KILLFOCUS)
                break;
            char acText[256];
            HWND hServer = GetDlgItem(hWnd, IDC_SERVER);
            GetDlgItemText(hWnd, IDC_SERVER, acText, 28);
            if (SendMessage(hServer, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)acText) != CB_ERR)
                break;
            SendMessage(hServer, CB_ADDSTRING, 0, (LPARAM)acText);
            return -1;
        }
        }
        break;

    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
        {
            EndDialog(hWnd, 0);
            g_bQuit = true;
        }
        break;

    case WM_HOSTLOOKUP:
    {
        UINT uError = (DWORD)lParam >> 16;
        if (uError != 0)
        {
            g_cLog.Printf("PANIC LoginDlgProc error [%d]", uError);
            return -1;
        }

        char acOverride[32] = "";
        char acHost[32];
        strcpy(acHost, inet_ntoa(*(in_addr*)((hostent*)g_acHostEnt)->h_addr_list[0]));
        HWND hServer = GetDlgItem(hWnd, IDC_SERVER);
        g_pClientComm->SetServerHost(acHost);
        in_addr cSaved = pPrefs->m_cServerAddr;
        if (cSaved.s_addr != inet_addr(acHost))
            strcpy(acOverride, inet_ntoa(cSaved));

        int iSel;
        if (acOverride[0] != '\0')
        {
            SendMessage(hServer, CB_ADDSTRING, 0, (LPARAM)acOverride);
            SendMessage(hServer, CB_ADDSTRING, 0, (LPARAM)acHost);
            iSel = SendMessage(hServer, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)acHost);
            if (iSel == CB_ERR)
                g_cLog.Printf("PANIC -- LoginDlgProc Cute, string just added, now Windows denies it exists");
            CGameNet* pNet = g_pGame->m_acSelf[0].m_pNet;
            pNet->m_cServer.Set(inet_addr(acOverride), pPrefs->m_usPort);
        }
        else
        {
            SendMessage(hServer, CB_ADDSTRING, 0, (LPARAM)acHost);
            iSel = SendMessage(hServer, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)acHost);
            if (iSel == CB_ERR)
                g_cLog.Printf("PANIC -- LoginDlgProc Cute2, string just added, now Windows denies it exists");
            CGameNet* pNet = g_pGame->m_acSelf[0].m_pNet;
            pNet->m_cServer.Set(inet_addr(acHost), pPrefs->m_usPort);
        }
        SendMessage(hServer, CB_SETCURSEL, iSel, 0);
        SetDlgItemText(hWnd, IDC_STATUS, "Connection to Internet established...");
        EnableWindow(GetDlgItem(hWnd, IDC_LOGIN), TRUE);
        EnableWindow(GetDlgItem(hWnd, IDC_CREATE_ACCOUNT), TRUE);
        SetFocus(GetDlgItem(hWnd, IDC_LOGIN));
        return -1;
    }
    }
    return -1;
}
