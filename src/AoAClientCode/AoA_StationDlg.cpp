// The station (lobby) window logic: D:\dv\aoa\src\AoAClientCode\AoA_StationDlg.cpp.
#include "StdAfx.h"
#include "StationDlg.h"
#include "ClientComm.h"
#include "AoAGame.h"
#include "AoAClient.h"
#include "AoAScene.h"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../UtilCode/Timer.hpp"
#include "../UtilCode/AoAAssert.hpp"

// Station dialog controls (names are placeholders).
#define IDC_NAME        0x3f1
#define IDC_LOGIN       0x3f4
#define IDC_SERVER      0x3f5
#define IDC_STATUS      0x3f8
#define IDC_DEVICE      0x401   // display device combo box
#define IDC_MODE        0x402   // display mode combo box

extern CTimer* g_pTimer;        // 0x5e350c

CAOAStationDlg* g_pAOAStationDlg = NULL;

#define SAFE_DELETE(p) { if (p) { delete (p); (p) = NULL; } }

// FUNCTION: 0x4572a0
CAOAStationDlg::CAOAStationDlg()
{
    m_hSkinLib = NULL;
    m_pSkinWnd = new CSkinWnd;
    m_pHelper10 = new CStationHelper10;
    m_pHelper14 = new CStationHelper14;
    m_hWnd = NULL;
    m_dwUnk3c = 0;
    m_dwUnk40 = 0;
    m_dwUnk44 = 0;
    m_dwUnk48 = 0;
    m_dwUnk78 = 0;
    m_dwUnkf8 = 0;
    m_bInArena = false;
    m_bUnkfd = false;
    m_bUnk18 = false;
    m_bUnk19 = false;
    m_adwUnk94[0] = 0;
    m_adwUnk94[1] = 0;
    m_adwUnk94[2] = 0;
    m_adwUnk94[3] = 0;
    m_adwUnk94[4] = 0;
    m_adwUnk94[5] = 0;
    m_adwUnk94[6] = 0;
    m_adwUnk94[7] = 0;
    m_adwUnk94[8] = 0;
    m_adwUnk94[9] = 0;
    m_adwUnk94[10] = 0;
    m_adwUnk94[11] = 0;
    m_adwUnk94[12] = 0;
    m_adwUnk94[13] = 0;
    m_dwUnkd8 = 0;
    m_pTextWnd = NULL;
    m_dwUnkcc = 0;
    m_dwUnkd0 = 0;
    m_iUnk7c = 1;
    m_cPairs.SetSize(4);
    m_cPairs.Zero();
    m_iServer = -1;
    m_bSquadMgrActive = false;
    g_pAOAStationDlg = this;
}

// FUNCTION: 0x4574b0
CAOAStationDlg::~CAOAStationDlg()
{
    if (g_pClientComm != NULL && g_pClientComm->m_pSquadMgr != NULL)
        g_pClientComm->m_pSquadMgr->RemoveListener(this);
    if (g_pGame != NULL && g_pGame->GetListenerList() != NULL)
        g_pGame->GetListenerList()->RemoveListener(this);
    SAFE_DELETE(m_pSkinWnd);
    SAFE_DELETE(m_pHelper10);
    SAFE_DELETE(m_pHelper14);
    DestroyWindows();
}

// FUNCTION: 0x457610
void CAOAStationDlg::DestroyWindows()
{
    Shutdown();
    if (m_hWnd24 != NULL)
    {
        DestroyWindow(m_hWnd24);
        m_hWnd24 = NULL;
    }
    if (m_hWnd34 != NULL)
    {
        DestroyWindow(m_hWnd34);
        m_hWnd34 = NULL;
    }
    if (m_hWnd2c != NULL)
    {
        DestroyWindow(m_hWnd2c);
        m_hWnd2c = NULL;
    }
    if (m_hWnd30 != NULL)
    {
        DestroyWindow(m_hWnd30);
        m_hWnd30 = NULL;
    }
    if (m_hWnd28 != NULL)
    {
        DestroyWindow(m_hWnd28);
        m_hWnd28 = NULL;
    }
    if (m_hWnd != NULL)
    {
        DestroyWindow(m_hWnd);
        m_hWnd = NULL;
    }
    m_hWnd = NULL;
}

// FUNCTION: 0x457680
void CAOAStationDlg::SetSquadMgrActive(bool bActive)
{
    EnableWindow(GetDlgItem(m_hWnd, IDC_BTN_SQUADMGR), bActive);
    m_bSquadMgrActive = bActive;
    g_cLog.Printf("CAOAStationDlg::SetSquadMgrActive Setting IDC_BTN_SQUADMGR [%s]",
                  bActive ? "TRUE" : "FALSE");
}

// FUNCTION: 0x4576e0
void CAOAStationDlg::Shutdown()
{
    if (g_pClientComm != NULL)
    {
        if (g_pClientComm->m_pSquadMgr != NULL)
            g_pClientComm->m_pSquadMgr->RemoveListener(this);
        if (g_pClientComm != NULL)
            g_pClientComm->RemoveListener(this);
    }
    if (m_pSkinWnd != NULL)
        m_pSkinWnd->Destroy();
    if (m_hSkinLib != NULL)
    {
        FreeLibrary(m_hSkinLib);
        m_hSkinLib = NULL;
    }
    g_cAoAChatDlg.Close();
    m_dwUnk3c = 0;
    m_dwUnk40 = 0;
    m_dwUnk44 = 0;
    m_dwUnk48 = 0;
    m_dwUnk54 = 0;
    DeleteObject(m_hFont);
}

// FUNCTION: 0x457770
void CAOAStationDlg::Activate()
{
    m_bInArena = false;
    if (m_hWnd != NULL)
        ShowWindow(m_hWnd, SW_SHOW);
    if (g_pClientComm != NULL)
        g_pClientComm->AddListener(this);
}

// FUNCTION: 0x4577b0
void CAOAStationDlg::Show()
{
    if (m_hWnd != NULL)
        ShowWindow(m_hWnd, SW_SHOW);
}

// FUNCTION: 0x4577d0
void CAOAStationDlg::OnStationText(SStationText* pMsg, int iUnused)
{
    if (m_pTextWnd != NULL && pMsg->m_sValid != 0 && pMsg->m_iType == 3)
    {
        char* pcText = pMsg->m_acText;
        pcText[MAX_STATION_TEXT] = '\0';
        m_pTextWnd->AddText(pcText, 0, 0);
    }
}

// Connect results from CClientComm::RequestGameserverConnect / GetState.
enum
{
    CONNECT_OK = 0,
    CONNECT_NO_SERVER = 3,
    CONNECT_BAD_LOGIN = 4,
    CONNECT_NO_LOGIN = 5,
    CONNECT_TIMEOUT = 6,
    CONNECT_BAD_IP = 7,
    CONNECT_ERR8 = 8,
    CONNECT_NO_USER = 9,
    CONNECT_PENDING = 10,
    CONNECT_ERR11 = 11
};

// FUNCTION: 0x458150
bool CAOAStationDlg::LoginArena(bool bFullScreen)
{
    char acServer[256];
    char acText[256];

    if (m_hWnd == NULL)
        return false;

    g_cLog.Printf("(LoginTrace) processing command to enter arena");
    SetDlgItemText(m_hWnd, IDC_STATUS, "Connecting to Server...");
    g_cLog.Printf("STATUS [AoA_Main.cpp]: Requesting a connection.");

    if (g_cLoginInfo.IsOffline())
    {
        g_pGame->SetPlayerName("Curt3");
        g_pGame->SetSquadName("EDefenders");
        g_pScene->PrepareArena();
        g_pGame->m_ucGameType = 2;
        g_pGame->m_sLimit = 200;
        CGameObj* pObj = g_pGame->GetObject(0x80000001, 0);
        pObj->SetName(g_cLoginInfo.m_cName.Str(), true);
        g_pGame->LoadObjects(pObj, g_cLoginInfo.m_cStr8c.Str(), "AoAObjects.odb");
        g_pGame->SetUnk4a62c0(true);
        g_pScene->StartOffline();
    }
    else
    {
        if (g_pClientComm != NULL && g_pClientComm->m_pSquadMgr != NULL &&
            g_pClientComm->m_pSquadMgr->FindArena(m_iServer) != NULL)
        {
            g_pGame->m_cTerrain.Set(g_pClientComm->m_pSquadMgr->FindArena(m_iServer)->m_cTerrain.Str());
            g_pGame->m_cBackground.Set(g_pClientComm->m_pSquadMgr->FindArena(m_iServer)->m_cBackground.Str());
            g_cLog.Printf("CAOAStationDlg::LoginArena Planning to load ter[%s] back[%s]",
                          g_pClientComm->m_pSquadMgr->FindArena(m_iServer)->m_cTerrain.Str(),
                          g_pClientComm->m_pSquadMgr->FindArena(m_iServer)->m_cBackground.Str());
        }
        g_pScene->PrepareArena();

        for (;;)
        {
            if (m_iServer < 0)
            {
                MessageBox(m_hWnd, "Game server must be selected.", "Login Error", MB_OK);
                return false;
            }
            int iResult = g_pClientComm->RequestGameserverConnect(m_iServer);
            while (iResult == CONNECT_PENDING)
            {
                g_pClientComm->Poll();
                iResult = g_pClientComm->GetState(NULL, NULL, NULL);
            }
            switch (iResult)
            {
            case CONNECT_OK:
                g_pScene->OnConnected();
                SetDlgItemText(m_hWnd, IDC_STATUS, "Connection established...");
                g_pClientComm->SetUnkf64(g_cLoginInfo.m_cStr8c.Str());
                goto connected;
            case CONNECT_NO_SERVER:
                g_cLog.Printf("No server found for login [%d] [%s]", m_iServer, acServer);
                // fall through
            case CONNECT_BAD_LOGIN:
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMainWnd, LoginErrDlgProc, CONNECT_BAD_LOGIN);
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_SHOW);
                SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN));
                SetDlgItemText(m_hWnd, IDC_STATUS, "Please retry again...");
                return false;
            case CONNECT_NO_LOGIN:
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMainWnd, LoginErrDlgProc, CONNECT_NO_LOGIN);
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_SHOW);
                SetFocus(GetDlgItem(m_hWnd, IDC_NAME));
                SetDlgItemText(m_hWnd, IDC_STATUS, "Enter login information.");
                return false;
            case CONNECT_TIMEOUT:
            case CONNECT_BAD_IP:
                SetDlgItemText(m_hWnd, IDC_STATUS, "Connection timeout.");
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMainWnd, LoginErrDlgProc, CONNECT_TIMEOUT);
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_SHOW);
                SetFocus(GetDlgItem(m_hWnd, IDC_SERVER));
                SetDlgItemText(m_hWnd, IDC_STATUS, "Invalid server IP.");
                return false;
            case CONNECT_ERR8:
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMainWnd, LoginErrDlgProc, CONNECT_ERR8);
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_SHOW);
                return false;
            case CONNECT_NO_USER:
                g_cLog.Printf("Got no such user");
#line 832
                AOA_ASSERT(false);
                // fall through
            case CONNECT_ERR11:
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMainWnd, LoginErrDlgProc, CONNECT_ERR11);
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_SHOW);
                return false;
            case CONNECT_PENDING:
                SetDlgItemText(m_hWnd, IDC_STATUS, "Connection pending...");
                Sleep(50);
                continue;
            default:
                g_cLog.Printf("unhandled connect result [%d]", iResult);
                goto connected;
            }
        }
    }
connected:

    if (!g_bQuit)
    {
#line 850
        AOA_ASSERT(g_pcWorld->GetSelf()->GetPeer());
        g_pcWorld->GetSelf()->GetPeer()->SetTimeout(g_pTimer->Now() + 10000);
        if (g_cLoginInfo.IsGraphicsMode())
        {
            Sleep(100);
            SetDlgItemText(m_hWnd, IDC_STATUS, "Switching to graphics mode.");
            Sleep(100);
            if (m_hWnd != NULL)
                ShowWindow(m_hWnd, SW_HIDE);
            HWND hDevice = GetDlgItem(m_hWnd, IDC_DEVICE);
            int iDevice = SendMessage(hDevice, CB_GETITEMDATA, SendMessage(hDevice, CB_GETCURSEL, 0, 0), 0);
            HWND hMode = GetDlgItem(m_hWnd, IDC_MODE);
            int iMode = SendMessage(hMode, CB_GETITEMDATA, SendMessage(hMode, CB_GETCURSEL, 0, 0), 0);
            g_pScene->EnterGraphicsMode(iDevice, iMode, bFullScreen);
        }
        else
        {
            g_pScene->Release();
            g_cAoAChatDlg.Open(g_hMainWnd);
        }
    }

    if (g_cLoginInfo.IsSound())
    {
        g_cLog.Printf("[Init] Initializing Sound");
        g_pSound->Init();
    }
    else
        g_cLog.Printf("[Init] Not initting sound");

    g_pScene->SetUnk455370(g_cLoginInfo.IsFlag3());
    m_bInArena = true;
    if (g_pClientComm != NULL)
        g_pClientComm->RemoveListener(this);

    if (m_hWnd != NULL)
    {
        GetDlgItemText(m_hWnd, IDC_DEVICE, acText, 255);
        g_cLoginInfo.m_cDevice.Set(acText);
        GetDlgItemText(m_hWnd, IDC_MODE, acText, 255);
        g_cLoginInfo.m_cResolution.Set(acText);
        g_pGame->FreeResources();
        g_pScene->OnConnected();
    }

    if (!bFullScreen)
    {
        int cx = GetSystemMetrics(SM_CXBORDER) * 2 + 1024;
        int cy = GetSystemMetrics(SM_CYBORDER) * 2 + 800;
        int x = (GetSystemMetrics(SM_CXSCREEN) - cx) >> 1;
        int y = (GetSystemMetrics(SM_CYSCREEN) - cy) >> 1;
        SetWindowPos(g_hMainWnd, NULL, x, y, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    else if (g_pDx7Api != NULL)
    {
        SetWindowPos(g_hMainWnd, NULL, 0, 0, g_pDx7Api->m_iWidth, g_pDx7Api->m_iHeight,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return true;
}
