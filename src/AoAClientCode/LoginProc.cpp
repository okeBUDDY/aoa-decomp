// Login window logic: LoginDlgProc and the CAOALoginDlg helpers.
// The original file is probably AoA_Input_Proc.cpp (its __FILE__ string is
// referenced just before this code); the name here is a placeholder.
#include "StdAfx.h"
#include <stdio.h>
#include <direct.h>
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/Str.hpp"
#include "../UtilCode/DataFile.hpp"
#include "../AoAIncludeCode/AoA_Notify.hpp"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "AoAClient.h"
#include "AoAGame.h"
#include "AoAScene.h"
#include "ClientComm.h"
#include "AOALoginDlg.h"
#include "AOAStationDlg.h"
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
#define IDD_UPDATE              0x9d
#define IDD_LOGIN_ERR           0x9f

// Controls of the login error dialog (IDD_LOGIN_ERR).
#define IDC_ERR_TITLE           0x402
#define IDC_ERR_OK              0x403
#define IDC_ERR_TEXT            0x404

// Controls of the "use this handle?" dialog (IDD_HANDLE).
#define IDC_HANDLE_LOGIN        0x40b
#define IDC_HANDLE_NO           0x40c
#define IDC_HANDLE_YES          0x40d

// Buttons shared by the relogin and new account dialogs.
#define IDC_ACCOUNT_CANCEL      0x443
#define IDC_ACCOUNT_OK          0x4a7

// Controls of the relogin, new account and account dialogs.
#define IDC_RELOGIN_EMAIL       0x3f3
#define IDC_NEW_ACCOUNT_FOCUS   0x473
#define IDC_NEW_ACCOUNT_EMAIL   0x475
#define IDC_ACCOUNT_EMAIL       0x43f

// Controls of the resource update dialog (IDD_UPDATE).
#define IDC_UPD_QUIT            0x40e
#define IDC_UPD_FILE            0x413
#define IDC_UPD_NEXT_FILE       0x414
#define IDC_UPD_TEXT415         0x415
#define IDC_UPD_TEXT416         0x416
#define IDC_UPD_TOTAL_PERCENT   0x417
#define IDC_UPD_FILE_PERCENT    0x418
#define IDC_UPD_RATE            0x419
#define IDC_UPD_LABEL491        0x491
#define IDC_UPD_LABEL492        0x492
#define IDC_UPD_FILE_COUNT      0x554
#define IDC_UPD_TOTAL_COUNT     0x555
#define IDC_UPD_FILE_BAR        0x556
#define IDC_UPD_TOTAL_BAR       0x557

#define WM_UPDATE               0x8000      // step the resource update dialog

// FUNCTION: 0x445960
// FUNCTION: 0x445980
CAOALoginDlg g_cAOALoginDlg;

// FUNCTION: 0x4459c0
// FUNCTION: 0x4459e0
// FUNCTION: 0x4459f0 ??1SDlgAccount@@QAE@XZ
// FUNCTION: 0x445a80 ??0SDlgAccount@@QAE@XZ
SDlgAccount g_sDlgAccount;

// Steps the resource update dialog (placeholder name).
// FUNCTION: 0x445ab0 ?RefreshUpdateWnd@@YAXXZ
void RefreshUpdateWnd()
{
    SendMessage(g_hUpdateWnd, WM_UPDATE, 1, 0);
}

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
void CAOALoginDlg::FillFields()
{
    SetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, g_cLoginInfo.m_cLogin.Str());
    SetDlgItemText(m_hWnd, IDC_PASSWORD, "");
    if (g_bAutoLogin)
    {
        if (!g_cLoginInfo.m_cPassword.IsEmpty())
            SetDlgItemText(m_hWnd, IDC_PASSWORD, g_cLoginInfo.GetPassword());
    }
    else if (g_cLoginInfo.IsSavePassword() && !g_cLoginInfo.m_cPassword.IsEmpty())
        SetDlgItemText(m_hWnd, IDC_PASSWORD, g_cLoginInfo.GetPassword());
    CheckDlgButton(m_hWnd, IDC_SAVE_PASSWORD, g_cLoginInfo.m_sFlags.m_bSavePassword);
}

// FUNCTION: 0x445e00
// Login button handler: connects to the station server and loops until the
// server accepts the login or the user gives up. Returns 2 to end the dialog.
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
    g_bLoginCheck0 = g_pScene->CheckLoginName(g_cLoginInfo.m_cName, false);
    g_bLoginCheck1 = g_pScene->CheckLoginName(g_cLoginInfo.m_cName, true);
    g_cLoginInfo.m_bD4 = g_bLoginCheck0;
    g_cLoginInfo.m_bD5 = g_bLoginCheck1;

    GetDlgItemText(m_hWnd, IDC_LOGIN_EMAIL, g_pGame->m_pPrefs->m_acLastLogin, 0x3c);
    g_cLoginInfo.m_cLogin = g_pGame->m_pPrefs->m_acLastLogin;

    char acPassword[256];
    GetDlgItemText(m_hWnd, IDC_PASSWORD, acPassword, 0xff);
    g_cLoginInfo.m_cPassword = acPassword;

    g_pGame->FreeResources();
    g_pScene->SaveLoginInfo();

    if (bOffline)
    {
        g_iUpdateState = UPDATE_SOUND_LIST;
        DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_UPDATE), g_hMainWnd, ResourceUpdateDlgProc, 0);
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
        pNet->m_cServer.Set(inet_addr(g_acServerHost), pPrefs->GetPort());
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

        bool bFailed = false;
        switch (iResult)
        {
        case CONNECT_PENDING:
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Connection pending...");
            Sleep(50);
            break;

        case CONNECT_NO_SERVER:
            g_cLog.Printf("No server found for login [%d] [%s]", iServer, g_acServerHost);
            // fall through
        case CONNECT_REFUSED:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_REFUSED);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN));
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Please try again...");
            bFailed = true;
            break;

        case CONNECT_BAD_LOGIN:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_BAD_LOGIN);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_EMAIL));
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Enter login information.");
            bFailed = true;
            break;

        case CONNECT_ERR20:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_ERR20);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_EMAIL));
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Enter login information.");
            bFailed = true;
            break;

        case CONNECT_TIMEOUT:
        case CONNECT_BAD_IP:
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Connection timeout.");
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_TIMEOUT);
            ShowWindow(m_hWnd, SW_RESTORE);
            SetFocus(GetDlgItem(m_hWnd, IDC_SERVER));
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Invalid server IP.");
            goto Fail;

        case CONNECT_ERR8:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_ERR8);
            ShowWindow(m_hWnd, SW_RESTORE);
            goto Fail;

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
                if (cLogin.m_acPassword[0] == '\0')
                {
                    MessageBox(m_hWnd, "Please specify a password", "Status", 0);
                    ShowWindow(m_hWnd, SW_RESTORE);
                    goto Fail;
                }
                if (!DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_HANDLE), g_hMainWnd, HandleDlgProc, 0))
                {
                    ShowWindow(m_hWnd, SW_HIDE);
                    DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
                    ShowWindow(m_hWnd, SW_RESTORE);
                    SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Handle may not contain '@'");
                    goto Fail;
                }
                g_sDlgAccount.m_cLogin = cLogin.m_acEmail;
                cLogin.m_bNewHandle = true;
                strcpy(cLogin.m_acFirstName, "D-First");
                strcpy(cLogin.m_acLastName, "D-Last");
                cMode = 1;
                ShowWindow(m_hWnd, SW_RESTORE);
                break;
            }
            else if (nAt == 1)
            {
                g_cLog.Printf("CStationServer::ReceiveStoredFromNameserver email [%s] is not an email",
                              cLogin.m_acEmail);
                ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
                ShowWindow(m_hWnd, SW_RESTORE);
                SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Cannot continue without valid login.");
                goto Fail;
            }
            else
            {
                ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
                ShowWindow(m_hWnd, SW_RESTORE);
                SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Handle may not contain '@'");
                goto Fail;
            }
        }

        case CONNECT_ERR11:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_ERR11);
            ShowWindow(m_hWnd, SW_RESTORE);
            goto Fail;

        case CONNECT_ERR17:
            ShowWindow(m_hWnd, SW_HIDE);
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_ERR17);
            ShowWindow(m_hWnd, SW_RESTORE);
            goto Fail;

        case CONNECT_NEW_ACCOUNT:
            g_sDlgAccount.m_cPassword.Empty();
            g_sDlgAccount.m_cLogin = cLogin.m_acEmail;
            cLogin.m_bRelogin = false;
            if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_NEW_ACCOUNT), g_hMainWnd, NewAccountDlgProc, 0) != 1)
            {
                ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_NEW_ACCOUNT);
                ShowWindow(m_hWnd, SW_RESTORE);
                goto Fail;
            }
            strcpy(cLogin.m_acFirstName, g_sDlgAccount.m_cFirstName.Str());
            strcpy(cLogin.m_acLastName, g_sDlgAccount.m_cLastName.Str());
            cMode = 1;
            cLogin.m_bNewAccount = true;
            break;

        case CONNECT_RELOGIN:
            g_sDlgAccount.m_cLogin.Empty();
            g_sDlgAccount.m_cPassword.Empty();
            strcpy(cLogin.m_acName, cLogin.m_acEmail);
            if (!DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_RELOGIN), g_hMainWnd, ReloginDlgProc, 0))
            {
                ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_LOGIN_ERR), g_hMainWnd, LoginErrDlgProc, CONNECT_BAD_LOGIN);
                ShowWindow(m_hWnd, SW_RESTORE);
                SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN_EMAIL));
                SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Enter login information.");
                goto Fail;
            }
            cMode = 1;
            cLogin.m_bRelogin = true;
            strcpy(cLogin.m_acEmail, g_sDlgAccount.m_cLogin.Str());
            strcpy(cLogin.m_acPassword2, g_sDlgAccount.m_cPassword.Str());
            break;

        case CONNECT_OK:
            g_pScene->SaveLoginInfo();
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Connection established...");
            g_cLog.Printf("server [%d]", iServer);
            SetDlgItemText(m_hWnd, IDC_STATUS_LINE, "Syncronizing Resources( please wait )");
            ShowWindow(m_hWnd, SW_HIDE);
            g_pScene->StartWakeupTimer();
            g_iUpdateState = UPDATE_DOWNLOAD;
            if (!g_pClientComm->m_bNotifyAutoLogin)
                DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_UPDATE), g_hMainWnd, ResourceUpdateDlgProc, 0);
            g_pClientComm->StartStation();
            goto Connected;

        default:
            g_cLog.Printf("unhandled connect result [%d]", iResult);
            break;
        }
        if (bFailed)
            return -1;
    }
Connected:
    ;
    }
    g_pGame->FreeResources();
    return 2;
Fail:
    return -1;
}

// FUNCTION: 0x446a20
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
            g_cLoginInfo.SetNewAccount(true);
            return g_cAOALoginDlg.LoginToStation(1);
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
            g_cLoginInfo.SetSavePassword(IsDlgButtonChecked(hWnd, LOWORD(wParam)) == BST_CHECKED);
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
            pNet->m_cServer.Set(inet_addr(acOverride), pPrefs->GetPort());
        }
        else
        {
            SendMessage(hServer, CB_ADDSTRING, 0, (LPARAM)acHost);
            iSel = SendMessage(hServer, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)acHost);
            if (iSel == CB_ERR)
                g_cLog.Printf("PANIC -- LoginDlgProc Cute2, string just added, now Windows denies it exists");
            CGameNet* pNet = g_pGame->m_acSelf[0].m_pNet;
            pNet->m_cServer.Set(inet_addr(acHost), pPrefs->GetPort());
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

// The names come from the dialog's own warning, "ResourceUpdateDlgProc".
// FUNCTION: 0x447130 ?ResourceUpdateDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK ResourceUpdateDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    DWORD dwFileTotal = 0;
    DWORD dwFileDone = 0;
    DWORD dwRate = 0;
    DWORD dwTotal = 0;
    DWORD dwDone = 0;
    DWORD dwVerifyTotal = 0;
    DWORD dwVerifyDone = 0;
    int iRecvState = g_pClientComm->m_iRecvFileState;
    char acText[128];

    switch (uMsg)
    {
    case WM_CLOSE:
        g_bQuit = true;
        g_cLog.Printf("Ending update Dialog 1");
        EndDialog(hWnd, 1);
        return -1;

    case WM_DESTROY:
        g_hUpdateWnd = NULL;
        return -1;

    case WM_INITDIALOG:
        SetDlgItemText(hWnd, IDC_UPD_FILE, "Requesting List");
        SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, "Requesting List");
        SetDlgItemText(hWnd, IDC_UPD_TEXT415, "---");
        SetDlgItemText(hWnd, IDC_UPD_TEXT416, "---");
        SetDlgItemText(hWnd, IDC_UPD_TOTAL_PERCENT, "0");
        SetDlgItemText(hWnd, IDC_UPD_FILE_PERCENT, "0");
        SetDlgItemText(hWnd, IDC_UPD_RATE, "0");
        SetDlgItemText(hWnd, IDC_UPD_FILE_COUNT, "0/0");
        SetDlgItemText(hWnd, IDC_UPD_TOTAL_COUNT, "0/0");
        SetFocus(hWnd);
        g_hUpdateWnd = hWnd;
        g_pClientComm->SetRecvFileState(0);
        SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETRANGE, 0, MAKELPARAM(0, 100));
        SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETRANGE, 0, MAKELPARAM(0, 100));
        SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS, 0, 0);
        SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETPOS, 0, 0);
        return FALSE;

    case WM_UPDATE:
        switch (g_iUpdateState)
        {
        case UPDATE_DOWNLOAD:
            if (g_pClientComm->m_bNotifyAutoLogin)
            {
                g_iUpdateState = UPDATE_DONE;
                return -1;
            }
            switch (iRecvState)
            {
            case 3:
                g_pClientComm->GetUnkFcc(&dwVerifyTotal, &dwVerifyDone);
                g_pClientComm->m_bUnkee0 = false;
                if (dwVerifyTotal != 0)
                    SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS, dwVerifyDone * 100 / dwVerifyTotal, 0);
                SetDlgItemText(hWnd, IDC_UPD_FILE, "Verifying");
                SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, "Verifying");
                return -1;

            case 1:
            case 2:
                g_bTranslating = false;
                g_pClientComm->m_bUnkee0 = false;
                g_pClientComm->GetRecvProgress(&dwFileTotal, &dwFileDone, &dwRate, &dwTotal, &dwDone);
                sprintf(acText, "%.2f", dwRate * 0.001f);
                SetDlgItemText(hWnd, IDC_UPD_RATE, acText);
                if (dwTotal != 0)
                {
                    SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETPOS, dwDone * 100 / dwTotal, 0);
                    sprintf(acText, "%d%%", dwDone * 100 / dwTotal);
                    SetDlgItemText(hWnd, IDC_UPD_TOTAL_PERCENT, acText);
                }
                sprintf(acText, "%d/%d", dwDone, dwTotal);
                SetDlgItemText(hWnd, IDC_UPD_TOTAL_COUNT, acText);
                if (dwFileTotal != 0)
                {
                    SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS, dwFileDone * 100 / dwFileTotal, 0);
                    sprintf(acText, "%d%%", dwFileDone * 100 / dwFileTotal);
                    SetDlgItemText(hWnd, IDC_UPD_FILE_PERCENT, acText);
                }
                sprintf(acText, "%d/%d", dwFileDone, dwFileTotal);
                SetDlgItemText(hWnd, IDC_UPD_FILE_COUNT, acText);
                if (g_pClientComm->GetUnk10ee()[0] == '~')
                {
                    SetDlgItemText(hWnd, IDC_UPD_FILE, &g_pClientComm->m_acUnk10ee[0x18]);
                    SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, "---");
                }
                else
                {
                    SetDlgItemText(hWnd, IDC_UPD_FILE, g_pClientComm->GetUnk10ee());
                    SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, &g_pClientComm->m_acUnk10ee[0x18]);
                }
                return -1;

            case 4:
                g_iUpdateState = UPDATE_SOUND_LIST;
                g_pClientComm->m_bUnkee0 = true;
                SetDlgItemText(hWnd, IDC_UPD_FILE, "Checking Sound List");
                SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, "Checking Sound List");
                SetDlgItemText(hWnd, IDC_UPD_TEXT415, "---");
                SetDlgItemText(hWnd, IDC_UPD_TEXT416, "---");
                SetDlgItemText(hWnd, IDC_UPD_TOTAL_PERCENT, "0");
                SetDlgItemText(hWnd, IDC_UPD_FILE_PERCENT, "0");
                SetDlgItemText(hWnd, IDC_UPD_RATE, "0");
                SetDlgItemText(hWnd, IDC_UPD_FILE_COUNT, "0/0");
                SetDlgItemText(hWnd, IDC_UPD_TOTAL_COUNT, "0/0");
                SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS, 0, 0);
                SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETPOS, 0, 0);
                break;

            default:
                return -1;
            }
            // fall through
        case UPDATE_SOUND_LIST:
            if (!g_bUpdateAborted)
            {
                SetDlgItemText(hWnd, IDC_UPD_LABEL491, "Translating Sound");
                g_iUpdateState = UPDATE_SOUNDS;
                g_bTranslating = true;
                if (!g_pSound->CheckSounds("schk.dat"))
                {
                    SetDlgItemText(hWnd, IDC_UPD_FILE, "schk.dat");
                    SetDlgItemText(hWnd, IDC_UPD_LABEL492, "Progress");
                    g_pSound->TranslateSounds("schk.dat");
                }
                g_bTranslating = false;
            }
            // fall through
        case UPDATE_SOUNDS:
            if (!g_bUpdateAborted && (g_pSound->m_iSoundCount != 0 || g_bTranslating))
            {
                CStr cText;
                cText.Format("%d/%d", g_pSound->GetSoundsDone(), g_pSound->GetSoundCount());
                SetDlgItemText(hWnd, IDC_UPD_NEXT_FILE, cText);
                cText.Format("%d%%", g_pSound->GetPercent());
                SetDlgItemText(hWnd, IDC_UPD_FILE_PERCENT, cText);
                SendMessage(GetDlgItem(hWnd, IDC_UPD_FILE_BAR), PBM_SETPOS, g_pSound->GetPercent(), 0);
                if (g_pSound->GetSoundCount() != 0)
                {
                    SendMessage(GetDlgItem(hWnd, IDC_UPD_TOTAL_BAR), PBM_SETPOS,
                                g_pSound->GetSoundsDone() * 100 / g_pSound->GetSoundCount(), 0);
                    cText.Format("%d%%", g_pSound->GetSoundsDone() * 100 / g_pSound->GetSoundCount());
                    SetDlgItemText(hWnd, IDC_UPD_TOTAL_PERCENT, cText);
                }
                SetDlgItemText(hWnd, IDC_UPD_FILE, g_pSound->m_acSoundFile);
                return -1;
            }
            g_iUpdateState++;
            // fall through
        case UPDATE_THUMBNAILS:
            if (!g_bUpdateAborted)
                BreakOutThumbnails();
            g_iUpdateState++;
            // fall through
        case UPDATE_DONE:
            if (!g_bUpdateAborted)
                g_pClientComm->SendRequest5();
            g_cLog.Printf("Ending Update Dialog 0");
            EndDialog(hWnd, 0);
            return -1;

        default:
            g_cLog.Printf("WARNING ResourceUpdateDlgProc unhandled default reached [%d]", g_iUpdateState);
            return -1;
        }

    case WM_COMMAND:
        if (LOWORD(wParam) != IDC_UPD_QUIT)
            return FALSE;
        g_pClientComm->m_bUnk1131 = false;
        g_bQuit = true;
        EndDialog(hWnd, 1);
        return -1;
    }
    return FALSE;
}

// Tells the player why the login failed; lParam is the CONNECT_* result.
// FUNCTION: 0x447900 ?LoginErrDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK LoginErrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_COMMAND:
        if (LOWORD(wParam) != IDC_ERR_OK)
            return FALSE;
        EndDialog(hDlg, 1);
        return -1;

    case WM_INITDIALOG:
        SetFocus(GetDlgItem(hDlg, IDC_ERR_OK));
        switch (lParam)
        {
        case CONNECT_ERR8:
            SetDlgItemText(hDlg, IDC_ERR_TITLE, "Incorrect version.");
            SetDlgItemText(hDlg, IDC_ERR_TEXT, "Please download newer version from www.AceOfAngels.com");
            break;
        case CONNECT_BAD_LOGIN:
            SetDlgItemText(hDlg, IDC_ERR_TITLE, "Invalid login.");
            SetDlgItemText(hDlg, IDC_ERR_TEXT, "The password did not match the login name.");
            break;
        case CONNECT_REFUSED:
            SetDlgItemText(hDlg, IDC_ERR_TITLE, "Connection refused.");
            SetDlgItemText(hDlg, IDC_ERR_TEXT, "There are currently too many online users. Please try again later.");
            break;
        case CONNECT_TIMEOUT:
            SetDlgItemText(hDlg, IDC_ERR_TITLE, "Connection timeout.");
            SetDlgItemText(hDlg, IDC_ERR_TEXT, "Please try again");
            break;
        case CONNECT_ERR11:
            SetDlgItemText(hDlg, IDC_ERR_TITLE, "Bad Email");
            SetDlgItemText(hDlg, IDC_ERR_TEXT, "The email you entered does not appear to be valid");
            break;
        case CONNECT_NEW_ACCOUNT:
            SetDlgItemText(hDlg, IDC_ERR_TITLE, "Account Cancel");
            SetDlgItemText(hDlg, IDC_ERR_TEXT, "Cannot continue without account info.");
            break;
        case CONNECT_ERR17:
            SetDlgItemText(hDlg, IDC_ERR_TITLE, "Account Creation Successful");
            SetDlgItemText(hDlg, IDC_ERR_TEXT, "Your account has been created and your password emailed to you.");
            break;
        case CONNECT_ERR20:
            SetDlgItemText(hDlg, IDC_ERR_TITLE, "Invalid Login");
            SetDlgItemText(hDlg, IDC_ERR_TEXT, "The password you entered for your email address was incorrect.");
            break;
        default:
            SetDlgItemText(hDlg, IDC_ERR_TITLE, "Unknown return code.");
            break;
        }
        return -1;
    }
    return FALSE;
}

// FUNCTION: 0x447b00 ?HandleDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK HandleDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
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

// FUNCTION: 0x447b90 ?ReloginDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK ReloginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    char acText[256];

    switch (uMsg)
    {
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_ACCOUNT_OK:
            GetDlgItemText(hWnd, IDC_RELOGIN_EMAIL, acText, 250);
            g_sDlgAccount.m_cLogin.Set(acText);
            GetDlgItemText(hWnd, IDC_PASSWORD, acText, 250);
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

// FUNCTION: 0x447c90 ?AccountDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK AccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    char acText[128];
    WORD wNotify = HIWORD(wParam);

    switch (uMsg)
    {
    case WM_INITDIALOG:
        SetFocus(GetDlgItem(hWnd, IDC_ACCOUNT_EMAIL));
        break;

    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hWnd, 0);
        // fall through
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDOK:
            if (wNotify == BN_CLICKED)
            {
                GetDlgItemText(hWnd, IDC_ACCOUNT_EMAIL, acText, 127);
                g_cLoginInfo.m_cLogin.Set(acText);
                GetDlgItemText(hWnd, IDC_PASSWORD, acText, 127);
                g_cLoginInfo.m_cPassword.Set(acText);
                EndDialog(hWnd, 1);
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

// FUNCTION: 0x447d90 ?NewAccountDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK NewAccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_ACCOUNT_OK:
            EndDialog(hWnd, 1);
            return -1;
        case IDC_ACCOUNT_CANCEL:
            EndDialog(hWnd, 0);
            return -1;
        }
        return FALSE;

    case WM_DESTROY:
        return -1;

    case WM_INITDIALOG:
        SetDlgItemText(hWnd, IDC_NEW_ACCOUNT_EMAIL, g_sDlgAccount.m_cLogin.Str());
        SetFocus(GetDlgItem(hWnd, IDC_NEW_ACCOUNT_FOCUS));
        return FALSE;
    }
    return FALSE;
}

// The ship and item pictures packed in images.aoa; '~' ends the list.
extern const char* g_apcThumbnails[];           // 0x5c5e68

// Unpack the thumbnail pictures from images.aoa into the images folder,
// skipping the ones already there with the right checksum.
// FUNCTION: 0x447e30 ?BreakOutThumbnails@@YAXXZ
void BreakOutThumbnails()
{
    CDataFile cFile;
    CDataHdlr cImages("images.aoa", 0);
    char acPath[256];
    unsigned int uSize;
    char* pcData;
    FILE* pFile;

    _mkdir("images");
    if (!cImages.m_bOpen)
    {
        g_cLog.Printf("PANIC BreakOutThumbnails() could not open images");
        return;
    }
    for (int i = 0; g_apcThumbnails[i][0] != '~'; i++)
    {
        sprintf(acPath, "images\\%s", g_apcThumbnails[i]);
        if (cFile.Load(acPath, 5) == 2)
        {
            if (cImages.GetEntryCrc(g_apcThumbnails[i]) != cFile.GetCrc())
            {
                pcData = cImages.GetEntry(g_apcThumbnails[i], &uSize);
                if (pcData)
                {
                    pFile = fopen(acPath, "wb");
                    if (pFile)
                    {
                        fwrite(pcData, uSize, 1, pFile);
                        fclose(pFile);
                    }
                    delete pcData;
                }
            }
            cFile.Close();
        }
        else
        {
            pcData = cImages.GetEntry(g_apcThumbnails[i], &uSize);
            if (pcData)
            {
                pFile = fopen(acPath, "wb");
                if (pFile)
                {
                    fwrite(pcData, uSize, 1, pFile);
                    fclose(pFile);
                }
                delete pcData;
            }
        }
    }
}
