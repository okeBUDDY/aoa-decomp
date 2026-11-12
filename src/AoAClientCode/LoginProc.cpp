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
#define IDC_CREATE_ACCOUNT      0x3f7
#define IDC_SEND_PASSWORD       0x3f8
#define IDC_PASSWORD            0x3f9
#define IDC_QUIT                0x432
#define IDC_STATUS              0x434
#define IDC_ACCOUNT             0x43e
#define IDD_ACCOUNT             0x89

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
    EnableWindow(GetDlgItem(m_hWnd, IDC_ACCOUNT), FALSE);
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

        case IDC_ACCOUNT:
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
            return g_cAOALoginDlg.Login(0);
        }

        case IDC_LOGIN:
            return g_cAOALoginDlg.Login(0);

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

        case IDC_CREATE_ACCOUNT:
            g_cLoginInfo.m_sFlags.m_bNewAccount = 1;
            // fall through
        case IDC_LOGIN_NEW:
            return g_cAOALoginDlg.Login(1);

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
            CGameNet* pNet = g_pGame->m_pNet;
            pNet->m_cServer.Set(inet_addr(acOverride), pPrefs->m_usPort);
        }
        else
        {
            SendMessage(hServer, CB_ADDSTRING, 0, (LPARAM)acHost);
            iSel = SendMessage(hServer, CB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)acHost);
            if (iSel == CB_ERR)
                g_cLog.Printf("PANIC -- LoginDlgProc Cute2, string just added, now Windows denies it exists");
            CGameNet* pNet = g_pGame->m_pNet;
            pNet->m_cServer.Set(inet_addr(acHost), pPrefs->m_usPort);
        }
        SendMessage(hServer, CB_SETCURSEL, iSel, 0);
        SetDlgItemText(hWnd, IDC_STATUS, "Connection to Internet established...");
        EnableWindow(GetDlgItem(hWnd, IDC_LOGIN), TRUE);
        EnableWindow(GetDlgItem(hWnd, IDC_ACCOUNT), TRUE);
        SetFocus(GetDlgItem(hWnd, IDC_LOGIN));
        return -1;
    }
    }
    return -1;
}
