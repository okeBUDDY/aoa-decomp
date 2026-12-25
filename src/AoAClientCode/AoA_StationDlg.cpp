// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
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
#include <windowsx.h>
#include <richedit.h>
#include <hlink.h>
#include <mmsystem.h>

// Station dialog controls (names are placeholders).
#define IDC_NAME        0x3f1
#define IDC_LOGIN       0x3f4
#define IDC_SERVER      0x3f5
#define IDC_STATUS      0x3f8
#define IDC_DEVICE      0x401   // display device combo box
#define IDC_MODE        0x402   // display mode combo box

extern CTimer* g_pTimer;        // 0x5e350c

// Dialog procedures of the squad window and its panes.
BOOL CALLBACK MOTDPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);      // 0x45bca0
BOOL CALLBACK RosterPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);    // 0x45ca80
BOOL CALLBACK FindPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);      // 0x45d5a0
BOOL CALLBACK SquadNullDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);     // 0x45d9c0
BOOL CALLBACK SquadNoteDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);     // 0x45daa0

static inline void EnableDlgItem(HWND hDlg, int iId, BOOL bEnable)
{
    EnableWindow(GetDlgItem(hDlg, iId), bEnable);
}

// The same with the control in a local first, which changes the push order.
static inline void EnableControl(HWND hDlg, int iId, BOOL bEnable)
{
    HWND hCtl = GetDlgItem(hDlg, iId);
    EnableWindow(hCtl, bEnable);
}

CAOAStationDlg* g_pAOAStationDlg = NULL;

// Static init 0x457230 (constructor and atexit registration in one function,
// which needs /Ob2) and the atexit destructor 0x457250.
// FUNCTION: 0x457230
// FUNCTION: 0x457250
CAOAStationDlg g_cAOAStationDlg;    // 0x5e36f0

// From here on the original calls functions of this file that VC6 would expand
// by itself with /Ob2 (OnServerList 0x45b6f0, FindNotify 0x45f7a0).
#pragma auto_inline(off)

#define SAFE_DELETE(p) { if (p) { delete (p); (p) = NULL; } }

// FUNCTION: 0x4572a0
CAOAStationDlg::CAOAStationDlg()
{
    m_hSkinLib = NULL;
    m_pSkinWnd = new CSkinWnd;
    m_pHelper10 = new CStationHelper10;
    m_pHelper14 = new CStationHelper14;
    m_hWnd = NULL;
    m_hNotifyListWnd = NULL;
    m_hRosterListWnd = NULL;
    m_hSearchListWnd = NULL;
    m_hMOTDListWnd = NULL;
    m_dwUnk78 = 0;
    m_dwUnkf8 = 0;
    m_bInArena = false;
    m_bUnkfd = false;
    m_bHasNotifyAlert = false;
    m_bHasNotifySound = false;
    m_sizeInit.cx = 0;
    m_sizeInit.cy = 0;
    m_ptAnchor1.x = 0;
    m_ptAnchor1.y = 0;
    m_ptMessages.x = 0;
    m_ptMessages.y = 0;
    m_ptChatEdit.x = 0;
    m_ptChatEdit.y = 0;
    m_ptChatEditPos.x = 0;
    m_ptChatEditPos.y = 0;
    m_ptAnchor2.x = 0;
    m_ptAnchor2.y = 0;
    m_ptList1.x = 0;
    m_ptList1.y = 0;
    m_sizeSkin.cx = 0;
    m_sizeSkin.cy = 0;
    m_iChatEditHeight = 0;
    m_iList1Height = 0;
    m_iListMode = 1;
    m_cPairs.SetSize(4);
    m_cPairs.SetBytes();
    m_iServer = -1;
    m_bSquadMgrActive = false;
    g_pAOAStationDlg = this;
}

// FUNCTION: 0x4574b0
CAOAStationDlg::~CAOAStationDlg()
{
    if (g_pClientComm != NULL && g_pClientComm->m_pSquadMgr != NULL)
        g_pClientComm->GetSquadMgr()->RemoveListener(this);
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
            g_pClientComm->GetSquadMgr()->RemoveListener(this);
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
    g_cAOAChatDlg.Close();
    m_hNotifyListWnd = NULL;
    m_hRosterListWnd = NULL;
    m_hSearchListWnd = NULL;
    m_hMOTDListWnd = NULL;
    m_hMessageList = NULL;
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
    if (m_pSkinWnd != NULL && pMsg->m_sValid != 0 && pMsg->m_iType == 3)
    {
        char* pcText = pMsg->m_acText;
        pcText[MAX_STATION_TEXT] = '\0';
        m_pSkinWnd->AddText(pcText, 0, 0);
    }
}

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
        g_pGame->m_usLimit = 200;
        CGameObj* pObj = g_pGame->GetObject(0x80000001, 0);
        pObj->SetName(g_cLoginInfo.m_cName.Str(), true);
        g_pGame->ChangeObjectVessel(pObj, g_cLoginInfo.m_cStr8c.Str(), "AoAObjects.odb");
        g_pGame->SetUnk4a62c0(true);
        g_pScene->StartOffline();
    }
    else
    {
        if (g_pClientComm != NULL && g_pClientComm->m_pSquadMgr != NULL &&
            g_pClientComm->GetSquadMgr()->FindArena(m_iServer) != NULL)
        {
            g_pGame->m_cTerrain.Set(g_pClientComm->GetSquadMgr()->FindArena(m_iServer)->m_cTerrain.Str());
            g_pGame->m_cBackground.Set(g_pClientComm->GetSquadMgr()->FindArena(m_iServer)->m_cBackground.Str());
            g_cLog.Printf("CAOAStationDlg::LoginArena Planning to load ter[%s] back[%s]",
                          g_pClientComm->GetSquadMgr()->FindArena(m_iServer)->m_cTerrain.Str(),
                          g_pClientComm->GetSquadMgr()->FindArena(m_iServer)->m_cBackground.Str());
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
            case CONNECT_REFUSED:
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMainWnd, LoginErrDlgProc, CONNECT_REFUSED);
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_SHOW);
                SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN));
                SetDlgItemText(m_hWnd, IDC_STATUS, "Please retry again...");
                return false;
            case CONNECT_BAD_LOGIN:
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMainWnd, LoginErrDlgProc, CONNECT_BAD_LOGIN);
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
            g_pScene->ActivateGfxEngine(iDevice, iMode, bFullScreen);
        }
        else
        {
            g_pScene->Release();
            g_cAOAChatDlg.Open(g_hMainWnd);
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
        SetWindowPos(g_hMainWnd, NULL, 0, 0, g_pDx7Api->m_uWidth, g_pDx7Api->m_uHeight,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return true;
}

// FUNCTION: 0x458cc0 ?SetListMode@CAOAStationDlg@@QAEXH@Z
// Mode 0 rebuilds the list from the station; modes 1-3 list the squad
// manager's players.
void CAOAStationDlg::SetListMode(int iMode)
{
    m_iListMode = iMode;
    // Same body as FillListFromSquadMgr below, written out here: a call
    // would not be inlined (VC6 /O2 only expands functions marked inline).
    if (iMode)
    {
        if (iMode > 0 && iMode <= 3 && m_hWnd && m_hNotifyListWnd && g_pClientComm)
        {
            CSquadMgr* pMgr = g_pClientComm->m_pSquadMgr;
            if (pMgr)
            {
                ::SendMessage(m_hNotifyListWnd, LVM_DELETEALLITEMS, 0, 0);
                m_bUnkfd = true;
                for (SNotifyRecord* p = pMgr->m_pFirst; p; p = p->m_pNext)
                    AddPlayer(p, -1);
                m_bUnkfd = false;
            }
        }
    }
    else
        FillListFromStation();
}

// FUNCTION: 0x458e40
void CAOAStationDlg::FillListFromSquadMgr()
{
    if (m_hWnd && m_hNotifyListWnd && g_pClientComm)
    {
        CSquadMgr* pMgr = g_pClientComm->m_pSquadMgr;
        if (pMgr)
        {
            ::SendMessage(m_hNotifyListWnd, LVM_DELETEALLITEMS, 0, 0);
            m_bUnkfd = true;
            for (SNotifyRecord* p = pMgr->m_pFirst; p; p = p->m_pNext)
                AddPlayer(p, -1);
            m_bUnkfd = false;
        }
    }
}

// FUNCTION: 0x457e00
// Store the display device and mode picked in the station window, then free
// the game's lobby resources.
void CAOAStationDlg::Close()
{
    char acText[256];

    if (m_hWnd != NULL)
    {
        GetDlgItemText(m_hWnd, IDC_DEVICE, acText, 255);
        g_cLoginInfo.m_cDevice.Set(acText);
        GetDlgItemText(m_hWnd, IDC_MODE, acText, 255);
        g_cLoginInfo.m_cResolution.Set(acText);
        g_pGame->FreeResources();
        g_pScene->OnConnected();
    }
}

// FUNCTION: 0x457260 ?NextSortState@SStationPair@@QAEX_N@Z
void SStationPair::NextSortState(bool bThreeState)
{
    if (m_dwB == 0)
        m_dwB = 1;
    else if (!bThreeState)
        m_dwB = 0;
    else if (m_dwB == 1)
        m_dwB = 2;
    else if (m_dwB == 2)
        m_dwB = 0;
}

/////////////////////////////////////////////////////////////////////////////
// StationDlgProc

// Station dialog controls used only here (IDD 0x80; see StationDlg.cpp).
#define IDC_ST_HANDLE_LIST      0x3e8
#define IDC_ST_PLAY             0x3f4
#define IDC_ST_SERVERS          0x3f5   // opens the server dialog
#define IDC_ST_ADD_HANDLE       0x3f6
#define IDC_ST_OPTION4          0x3fa
#define IDC_ST_OPTION10         0x3fc
#define IDC_ST_SOUND            0x3ff
#define IDC_ST_OPTION3          0x400
#define IDC_ST_DIALOG_8B        0x405
#define IDC_ST_DETECT           0x406   // "<-": detect the display hardware
#define IDC_ST_GAMMA_NORMAL     0x41f
#define IDC_ST_GAMMA_P1         0x420
#define IDC_ST_GAMMA_P2         0x421
#define IDC_ST_GAMMA_M1         0x422
#define IDC_ST_GAMMA_M2         0x423
#define IDC_ST_SHOW_SELECTED    0x427
#define IDC_ST_SHOW_STATION     0x428
#define IDC_ST_SHOW_ALL         0x42a
#define IDC_ST_PLAYER_LIST      0x42b
#define IDC_ST_SHOW_SQUAD       0x42c
#define IDC_ST_FULLSCREEN       0x43d
#define IDC_ST_QUIT             0x432
#define IDC_ST_SERVER_LIST      0x441
#define IDC_ST_HANDLE           0x442
#define IDC_ST_MESSAGES         0x443
#define IDC_ST_SQUADMGR         0x464
#define IDC_ST_DIALOG_8A        0x465
#define IDC_ST_CHAT_EDIT        0x473
#define IDC_ST_NEW_PASSWORD     0x474
#define IDC_ST_CONFIRM_PASSWORD 0x475
#define IDC_ST_FIND_LIST        0x468   // find pane results
#define IDC_ST_MOTD_LIST        0x45a   // squad pane: message-of-the-day list
#define IDC_ST_ROSTER_LIST      0x45c   // squad pane: roster list
#define IDC_ST_MOTD_CHECK       0x452
#define IDC_ST_ROSTER_CHECK     0x453
#define IDC_ST_ROSTER_BTN444    0x444   // roster page buttons (placeholder names)
#define IDC_ST_ROSTER_BTN445    0x445
#define IDC_ST_ROSTER_ANCHOR    0x470   // where the roster pane sits
#define IDC_ST_FIND_BTN469      0x469   // find pane buttons (placeholder names)
#define IDC_ST_FIND_BTN46A      0x46a
#define IDC_ST_FIND_BTN46B      0x46b
#define IDC_ST_FIND_SQUADS      0x46f   // find pane: search squads (else players)
#define IDC_ST_FIND_GO          0x46d   // find pane: search
#define IDC_ST_FIND_PLAYERS     0x46e   // find pane: search players
#define IDC_ST_FIND_ANCHOR      0x471   // where the find pane sits
#define IDC_ST_FIND_EDIT        0x476
#define IDC_ST_ACCEPT_REQUEST   0x44f   // MOTD pane buttons (names by what they do)
#define IDC_ST_DENY_REQUEST     0x450
#define IDC_ST_CLEAR_REQUESTS   0x451
#define IDC_ST_RETIRE_SQUAD     0x443
#define IDC_ST_WRITE_NOTE       0x466
#define IDC_ST_LEAVE_SQUAD      0x467
#define IDC_ST_SQUAD_NAME       0x478   // roster pane: the squad's name
#define IDC_ST_FIND_COLUMN      0x477
#define IDC_ST_RADIO1           0x479
#define IDC_ST_RADIO2           0x47a
#define IDC_ST_RADIO3           0x47b
#define IDC_ST_RADIO4           0x47c
#define IDC_ST_COMMIT           0x47e
#define IDC_ST_CHANGE_PASSWORD  0x481
#define IDC_ST_MESSAGE_LIST     0x485
// Arena list controls (OnArenaUpdate; placeholder names).
#define IDC_ST_TOTAL_PLAYERS    0x429
#define IDC_ST_TOTAL_PLAYERS2   0x42d
#define IDC_ST_ARENA_PLAYERS    0x42e
#define IDC_ST_OLD_PASSWORD     0x489
#define IDC_ST_OPTION12         0x48a
#define IDC_ST_FLIGHT_CONTROL   0x48b
#define IDC_ST_OPTION14         0x48c
#define IDC_ST_RESET_HUD        0x490
#define IDC_ST_OUTERCHANGE      0x49a
// More options dialog.
#define IDC_OPT_GRAPHICS           0x3f6
#define IDC_OPT_FLAG5           0x3fb
// Note, user info and new handle dialogs.
#define IDC_NOTE_TEXT           0x473
#define IDC_NOTE_TO             0x475
#define IDC_INFO_LIST           0x47f
#define IDC_INFO_HANDLE         0x482
#define IDC_HANDLE_CREATE       0x4a7
#define IDC_ST_TEXT_ANCHOR      0x436   // where the text window sits
#define IDC_ST_HELP_LINK        0x70b   // rich-edit link to the manual

#define IDD_ST_SERVERS          0x83
#define IDD_ST_ROSTER_PANE      0x85    // panes of the squad window
#define IDD_ST_NULL_PANE        0x86
#define IDD_ST_FIND_PANE        0x87
#define IDD_ST_NOTE_PANE        0x88
#define IDD_ST_MOTD_PANE        0xbb
#define IDB_ST_HANDLES          0x81    // loaded and freed again, unused
#define IDD_ST_DIALOG_8A        0x8a
#define IDD_ST_DIALOG_8B        0x8b
#define IDD_ST_ADD_HANDLE       0x93
#define IDD_ST_OUTERCHANGE      0x67

BOOL CALLBACK ServersDlgProc(HWND, UINT, WPARAM, LPARAM);      // 0x45b4c0
BOOL CALLBACK Dialog8aProc(HWND, UINT, WPARAM, LPARAM);        // 0x45eb30
BOOL CALLBACK Dialog8bProc(HWND, UINT, WPARAM, LPARAM);        // 0x45f220
BOOL CALLBACK AddHandleDlgProc(HWND, UINT, WPARAM, LPARAM);    // 0x45f690
BOOL CALLBACK OuterchangeDlgProc(HWND, UINT, WPARAM, LPARAM);  // 0x45f8f0
int CALLBACK ComparePlayers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);   // 0x458ea0

// What the account form collects (0xe4 bytes; the strings' names are guesses).
struct SAccountInfo
{
    char m_acText0[0x40];               // +0x00 IDC_ACCOUNT_TEXT0
    char m_acText1[0x40];               // +0x40
    char m_acText2[0x40];               // +0x80
    bool m_bCheck0;                     // +0xc0
    bool m_bCheck1;                     // +0xc1
    char m_acProcessor[0x20];           // +0xc2
    char m_acVideoCard[0x20];           // +0xe2
};
extern SAccountInfo g_sAccountInfo;     // 0x5e35e0
extern DWORD g_dwInputCaps;             // 0x607c6c bit 0: a joystick is present
extern CStr g_cDlgFirstName;            // 0x5e34a0
extern CStr g_cDlgLogin;                // 0x5e34b8
extern CStr g_cDlgPassword;             // 0x5e34c4
extern CStr g_cDlgFirstName;            // 0x5e34a0
extern CStr g_cDlgPassword;             // 0x5e34c4

int  g_iStationRadio;                   // 0x5e36e8
HWND g_hStationCtl;                     // 0x5e37f0 control of the last WM_COMMAND
HWND g_hDeviceCombo;                    // 0x5e37f4
HWND g_hModeCombo;                      // 0x5e37f8
HWND g_hServersButton;                  // 0x5e37fc
HWND g_hServerList;                     // 0x5e3800

#define STATION_DEFAULT -1

// FUNCTION: 0x459a50 ?StationDlgProc@@YGJPAUHWND__@@IIJ@Z
// Near-miss: every message and command case is written out, but the
// original is 6768 bytes to our 6544. Its switch layout and the stack slots
// it shares between the per-case locals still differ.
LRESULT CALLBACK StationDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CAoAGfx* pGfx = g_pScene->m_pcGfx;
    CPrefs* pPrefs = g_pGame->m_pPrefs;

    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        CStr cTitle;
        cTitle.Format("Ace of Angels (v%d.%d.%d Beta) : %s", g_iVersionMajor, g_iVersionMinor,
                      g_iVersionBuild, g_cLoginInfo.m_cName.Str());
        if (g_cLoginInfo.m_sFlags.m_bNewAccount)
            cTitle.Append(" : Tutorial Mode");
        SetWindowText(hWnd, cTitle.Str());
        if (g_pAOAStationDlg != NULL)
        {
            g_pAOAStationDlg->InitControls(hWnd);
            CAOAStationDlg* pDlg = g_pAOAStationDlg;
            pDlg->m_hMessageList = GetDlgItem(hWnd, IDC_ST_MESSAGE_LIST);
            if (!g_pGame->m_acSelf[0].IsChatEnabled())
            {
                EnableWindow(GetDlgItem(hWnd, IDC_ST_MESSAGE_LIST), FALSE);
                EnableWindow(GetDlgItem(hWnd, IDC_ST_CHAT_EDIT), FALSE);
            }
            RECT rc;
            GetClientRect(pDlg->m_hMessageList, &rc);
            LVCOLUMN cColumn;
            cColumn.mask = LVCF_WIDTH | LVCF_TEXT;
            cColumn.cx = rc.right - rc.left;
            cColumn.iSubItem = 0;
            cColumn.pszText = "Message";
            SendMessage(pDlg->m_hMessageList, LVM_INSERTCOLUMN, 0, (LPARAM)&cColumn);
        }
        g_hDeviceCombo = GetDlgItem(hWnd, IDC_DEVICE);
        g_hModeCombo = GetDlgItem(hWnd, IDC_MODE);
        g_hServersButton = GetDlgItem(hWnd, IDC_ST_SERVERS);
        g_hServerList = GetDlgItem(hWnd, IDC_ST_SERVER_LIST);
        SendMessage(g_hDeviceCombo, CB_ADDSTRING, 0, (LPARAM)g_cLoginInfo.m_cDevice.Str());
        SendMessage(g_hModeCombo, CB_ADDSTRING, 0, (LPARAM)g_cLoginInfo.m_cResolution.Str());
        g_pAOAStationDlg->FillDisplayCombos();
        if (!g_cLoginInfo.IsOffline())
            EnableWindow(GetDlgItem(hWnd, IDC_ST_SERVERS), TRUE);
        if (g_dwInputCaps & 1)
        {
            int i = SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_ADDSTRING, 0, (LPARAM)"Joystick");
            SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETITEMDATA, i, 0);
        }
        int i = SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_ADDSTRING, 0, (LPARAM)"Mouse");
        SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETITEMDATA, i, 1);
        i = SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_ADDSTRING, 0, (LPARAM)"Keyboard only");
        SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETITEMDATA, i, 2);
        int iSel;
        if (!(g_dwInputCaps & 1))
            iSel = !g_cLoginInfo.m_sFlags.m_bFlag11;
        else if (g_cLoginInfo.m_sFlags.m_bFlag13)
            iSel = 0;
        else
            iSel = 2 - (g_cLoginInfo.m_sFlags.m_bFlag11 != 0);
        SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETCURSEL, iSel, 0);
        g_pAOAStationDlg->MeasureLayout();
        g_pAOAStationDlg->m_pHelper14->AddPage("Messages", 0, 0);
        g_pAOAStationDlg->m_pHelper14->Select();
        return STATION_DEFAULT;
    }

    case WM_DESTROY:
        if (g_pAOAStationDlg == NULL)
            return STATION_DEFAULT;
        if (g_pAOAStationDlg->m_hWnd != NULL)
        {
            char acText[256];
            GetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_DEVICE, acText, 255);
            g_cLoginInfo.m_cDevice.Set(acText);
            GetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_MODE, acText, 255);
            g_cLoginInfo.m_cResolution.Set(acText);
            g_pGame->FreeResources();
            g_pScene->OnConnected();
        }
        g_pAOAStationDlg->Shutdown();
        return STATION_DEFAULT;

    case WM_SIZE:
        if (g_pAOAStationDlg != NULL)
            g_pAOAStationDlg->Resize();
        return STATION_DEFAULT;

    case WM_CLOSE:
        if (g_pAOAStationDlg == NULL)
            return STATION_DEFAULT;
        g_pAOAStationDlg->Shutdown();
        return STATION_DEFAULT;

    case WM_NOTIFY:
    {
        NMHDR* pHdr = (NMHDR*)lParam;
        if (pHdr->idFrom == IDC_ST_HELP_LINK && pHdr->code == WM_LBUTTONDOWN)
        {
            ENLINK* pLink = (ENLINK*)lParam;
            CStr cLink;
            g_pAOAStationDlg->m_pSkinWnd->GetTextRange(&cLink, pLink->chrg.cpMin, pLink->chrg.cpMax);
            WCHAR awUrl[128];
            MultiByteToWideChar(CP_ACP, 0, "http://www.aceofangels.com/manual/manualframes.html",
                                -1, awUrl, 128);
            IBindCtx* pBind = NULL;
            CreateBindCtx(0, &pBind);
            if (pBind != NULL)
            {
                HlinkSimpleNavigateToString(awUrl, NULL, NULL, NULL, pBind, NULL, HLNF_OPENINNEWWINDOW, 0);
                pBind->Release();
            }
        }
        if (wParam == 1000)
        {
            CAOAStationDlg* pDlg = g_pAOAStationDlg;
            NMLISTVIEW* pList = (NMLISTVIEW*)lParam;
            if (pHdr->code == LVN_COLUMNCLICK && pList->iItem == -1 && pDlg != NULL &&
                pDlg->m_hNotifyListWnd != 0)
            {
                int iColumn = pList->iSubItem;
                SStationPair& rcPair = pDlg->m_cPairs[iColumn];
                rcPair.m_dwA = iColumn;
                SendMessage(pDlg->m_hNotifyListWnd, LVM_SORTITEMS, (WPARAM)&rcPair,
                            (LPARAM)ComparePlayers);
                rcPair.NextSortState(false);
                pDlg->m_dwUnkf8 = iColumn;
            }
            pDlg = g_pAOAStationDlg;
            if (pHdr->code == LVN_ITEMCHANGED &&
                ((pList->uNewState ^ pList->uOldState) & LVIS_STATEIMAGEMASK) != 0 &&
                (pList->uOldState & LVIS_STATEIMAGEMASK) != 0)
            {
                if ((pList->uNewState >> 13) & 1)
                {
                    g_cLoginInfo.SetPlayerState(pList->lParam, 3);
                    if (pDlg->m_bHasNotifySound)
                        PlaySound("NotifySound.wav", NULL, SND_ASYNC | SND_FILENAME);
                }
                else
                    g_cLoginInfo.SetPlayerState(pList->lParam, 0);
            }
            return STATION_DEFAULT;
        }
        if (wParam == IDC_ST_PLAYER_LIST)
        {
            NMLISTVIEW* pList = (NMLISTVIEW*)lParam;
            if (pHdr->code == LVN_ITEMCHANGED && pList->iItem >= 0 &&
                (pList->uNewState & LVIS_SELECTED) && g_pAOAStationDlg != NULL)
            {
                SendMessage(GetDlgItem(hWnd, IDC_ST_SHOW_STATION), BM_SETCHECK, 0, 0);
                SendMessage(GetDlgItem(hWnd, IDC_ST_SHOW_SELECTED), BM_SETCHECK, 0, 0);
                SendMessage(GetDlgItem(hWnd, IDC_ST_SHOW_SQUAD), BM_SETCHECK, 0, 0);
                SendMessage(GetDlgItem(hWnd, IDC_ST_SHOW_ALL), BM_SETCHECK, 1, 0);
                g_pAOAStationDlg->m_iServer = pList->lParam;
                SArenaInfo* pArena = g_pClientComm->GetSquadMgr()->FindArena(pList->lParam);
                CStr cText;
                cText.Format("Arena: %s selected.", pArena->m_cName.Str());
                SetDlgItemText(hWnd, IDC_STATUS, cText.Str());
                g_pAOAStationDlg->m_iListMode = 2;
                g_pAOAStationDlg->FillListFromSquadMgr();
            }
        }
        return STATION_DEFAULT;
    }

    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
        {
            EndDialog(hWnd, 1);
            g_bQuit = true;
            return 0;
        }
        return STATION_DEFAULT;

    case WM_SIZING:
        if (g_pAOAStationDlg != NULL)
        {
            RECT* pRect = (RECT*)lParam;
            if (pRect->right - pRect->left < (int)g_pAOAStationDlg->m_sizeInit.cx)
                pRect->right = g_pAOAStationDlg->m_sizeInit.cx + pRect->left;
            if (pRect->bottom - pRect->top < (int)g_pAOAStationDlg->m_sizeInit.cy)
                pRect->bottom = g_pAOAStationDlg->m_sizeInit.cy + pRect->top;
        }
        return STATION_DEFAULT;

    case WM_COMMAND:
        break;

    default:
        return STATION_DEFAULT;
    }

    // WM_COMMAND
    g_hStationCtl = (HWND)lParam;
    SetDlgItemText(hWnd, IDC_STATUS, " ");
    int iId = LOWORD(wParam);
    short sNotify = HIWORD(wParam);
    switch (iId)
    {
    case IDC_ST_PLAY:
        if (g_pAOAStationDlg != NULL)
        {
            char acHandle[20];
            if (!g_cLoginInfo.IsOffline())
            {
                GetDlgItemText(hWnd, IDC_ST_HANDLE, acHandle, 20);
                int iServer = g_pAOAStationDlg->m_iServer;
                if (g_pClientComm->m_pSquadMgr == NULL)
                    return 0;
                if (g_pClientComm->GetSquadMgr()->FindArena(iServer) == NULL)
                    return 0;
                if (g_pGame == NULL)
                    return 0;
                if (g_pGame->m_acSelf[0].m_pPlayer == NULL)
                    return 0;
                g_pClientComm->GetSquadMgr()->FindArena(iServer);
                if (g_pGame->m_acSelf[0].m_pPlayer->m_ucLevel <
                    g_pClientComm->GetSquadMgr()->FindArena(iServer)->m_iMinLevel)
                {
                    char acMsg[256];
                    strcpy(acMsg, "This Server is restricted to Outerchange players only. We are "
                                  "still accepting applications to join the outerchange, please "
                                  "click on the 'Outerchange' button and fill out the form if you "
                                  "are interested in joining.");
                    MessageBox(hWnd, acMsg, "Access Restriction", MB_ICONHAND);
                    return 0;
                }
                g_pGame->m_iArenaMinLevel = g_pClientComm->GetSquadMgr()->FindArena(iServer)->m_iMinLevel;
                g_pGame->m_iArenaMinLevel = g_pClientComm->GetSquadMgr()->FindArena(iServer)->m_iMinLevel;
            }
            if (strcmp(acHandle, "") == 0 && !g_cLoginInfo.IsOffline())
            {
                MessageBox(hWnd, "Please select a handle first, with the \"ADD HANDLE\" button",
                           "Access Restriction", MB_ICONHAND);
                return 0;
            }
            if (sNotify == BN_CLICKED)
            {
                g_pAOAStationDlg->LoginArena(IsDlgButtonChecked(hWnd, IDC_ST_FULLSCREEN) == 0);
                return 0;
            }
        }
        break;

    case IDC_ST_SERVERS:
        if (sNotify == BN_CLICKED && g_pAOAStationDlg != NULL)
        {
            HWND hParent = g_pAOAStationDlg->m_hWnd;
            DialogBoxParam((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                           MAKEINTRESOURCE(IDD_ST_SERVERS), hParent, ServersDlgProc, 0);
            return 0;
        }
        break;

    case IDC_ST_ADD_HANDLE:
        g_cDlgLogin.Set(g_pGame->m_acSelf[0].m_pPlayer->m_acLogin);
        if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ST_ADD_HANDLE), g_hMainWnd,
                           AddHandleDlgProc, 0) == 1)
        {
            g_cLog.Printf("StationDlgProc [%s][%s]", g_cDlgFirstName.Str(), g_cDlgPassword.Str());
            g_pClientComm->UpdateAccount(g_cDlgFirstName.m_pcStr, g_cDlgPassword.m_pcStr, 0);
            return 0;
        }
        break;

    case IDC_ST_OPTION4:
    {
        bool bOn = IsDlgButtonChecked(hWnd, iId) == 1;
        g_cLoginInfo.m_sFlags.m_bFlag4 = bOn;
        pGfx->SetOption4(bOn);
        return 0;
    }
    case IDC_ST_OPTION10:
        g_cLoginInfo.m_sFlags.m_bFlag10 = IsDlgButtonChecked(hWnd, iId) == 1;
        return 0;
    case IDC_ST_SOUND:
        g_cLoginInfo.m_sFlags.m_bSound = IsDlgButtonChecked(hWnd, iId) == 1;
        return 0;
    case IDC_ST_OPTION3:
        g_cLoginInfo.m_sFlags.m_bFlag3 = IsDlgButtonChecked(hWnd, iId) == 1;
        return 0;

    case IDC_DEVICE:
        if (HIWORD(wParam) == CBN_SELCHANGE)
        {
            int iDevice = SendMessage(g_hDeviceCombo, CB_GETITEMDATA,
                                      SendMessage(g_hDeviceCombo, CB_GETCURSEL, 0, 0), 0);
            g_cLog.Printf("Device Selected: %d", iDevice);
            pGfx->InitDevice(g_hMainWnd, iDevice, true);
            pGfx->EnumModes();
            CStr cMode(pPrefs->m_acMode);
            pGfx->FillModeCombo(g_hModeCombo, &cMode);
            g_cLog.Printf("Init Done");
            return 0;
        }
        break;

    case IDC_MODE:
        if (HIWORD(wParam) == CBN_SELCHANGE)
        {
            g_pGame->ResetHud();
            SetDlgItemText(hWnd, IDC_STATUS, "Gfx mode changed (Hud is Reset).");
            return 0;
        }
        break;

    case IDC_ST_DIALOG_8B:
        DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ST_DIALOG_8B), hWnd, Dialog8bProc, 0);
        return 0;

    case IDC_ST_DETECT:
    {
        if (sNotify != BN_CLICKED)
            return 0;
        if (!IsWindowEnabled(g_hStationCtl))
            return 0;
        SetDlgItemText(hWnd, IDC_STATUS, "Detecting hardware capabilities...");
        EnableWindow(g_hStationCtl, FALSE);
        EnableWindow(g_hDeviceCombo, TRUE);
        EnableWindow(g_hModeCombo, TRUE);
        pGfx->FillDeviceCombo(g_hDeviceCombo, 0);
        SetDlgItemText(hWnd, IDC_STATUS, "Initializing device...");
        if (!pGfx->InitDevice(g_hMainWnd, 0, true))
        {
            MessageBox(hWnd, "Enable to inititalize DirectX. Please send aoa.log,\nGfxDx6.log and "
                             "Report.log files from game directory\nto support@aceofangels.com.",
                       "Init Error", MB_OK);
            FreeAppResources();
            exit(1);
        }
        CStr cMode(g_cLoginInfo.m_cResolution.m_pcStr);
        pGfx->FillModeCombo(g_hModeCombo, &cMode);
        SetDlgItemText(hWnd, IDC_STATUS, "Select Display characteristics");
        return 0;
    }

    case IDC_ST_GAMMA_NORMAL:
        goto gamma_normal;

    case IDC_ST_GAMMA_P1:
        g_cLoginInfo.m_f28 = 0.532f;
        if (g_pAOAStationDlg != NULL)
        {
            SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Increasing in-game gamma to PLUS1.");
            return 0;
        }
        break;
    case IDC_ST_GAMMA_P2:
        g_cLoginInfo.m_f28 = 0.552f;
        if (g_pAOAStationDlg != NULL)
        {
            SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Increasing in-game gamma to PLUS2.");
            return 0;
        }
        break;
    case IDC_ST_GAMMA_M1:
        g_cLoginInfo.m_f28 = 0.468f;
        if (g_pAOAStationDlg != NULL)
        {
            SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Decreasing in-game gamma to NEG1.");
            return 0;
        }
        break;
    case IDC_ST_GAMMA_M2:
        g_cLoginInfo.m_f28 = 0.418f;
        if (g_pAOAStationDlg != NULL)
        {
            SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Decreasing in-game gamma to NEG2.");
            return 0;
        }
        break;

    case IDC_ST_SHOW_SELECTED:
    case IDC_ST_SHOW_ALL:
    case IDC_ST_SHOW_SQUAD:
    {
        CAOAStationDlg* pDlg = g_pAOAStationDlg;
        if (pDlg != NULL)
        {
            pDlg->m_iListMode = iId == IDC_ST_SHOW_SELECTED ? 1 : iId == IDC_ST_SHOW_ALL ? 2 : 3;
            if (pDlg->m_hWnd && pDlg->m_hNotifyListWnd && g_pClientComm)
            {
                CSquadMgr* pMgr = g_pClientComm->m_pSquadMgr;
                if (pMgr)
                {
                    ::SendMessage(pDlg->m_hNotifyListWnd, LVM_DELETEALLITEMS, 0, 0);
                    pDlg->m_bUnkfd = true;
                    for (SNotifyRecord* p = pMgr->m_pFirst; p; p = p->m_pNext)
                        pDlg->AddPlayer(p, -1);
                    pDlg->m_bUnkfd = false;
                    return 0;
                }
            }
        }
        break;
    }

    case IDC_ST_SHOW_STATION:
        if (g_pAOAStationDlg != NULL)
        {
            g_pAOAStationDlg->m_iListMode = 0;
            g_pAOAStationDlg->FillListFromStation();
            return 0;
        }
        break;

    case IDC_ST_QUIT:
        if (sNotify == BN_CLICKED)
        {
            g_pClientComm->m_bUnk11f9 = false;
            CAOAStationDlg* pDlg = g_pAOAStationDlg;
            if (pDlg->m_hWnd != NULL)
            {
                char acText[256];
                GetDlgItemText(pDlg->m_hWnd, IDC_DEVICE, acText, 255);
                g_cLoginInfo.m_cDevice.Set(acText);
                GetDlgItemText(pDlg->m_hWnd, IDC_MODE, acText, 255);
                g_cLoginInfo.m_cResolution.Set(acText);
                g_pGame->FreeResources();
                g_pScene->OnConnected();
            }
            EndDialog(hWnd, 1);
            g_bQuit = true;
            return 0;
        }
        break;

    case IDC_ST_SERVER_LIST:
        if (HIWORD(wParam) == CBN_SELCHANGE)
        {
            g_pAOAStationDlg->OnServerList(2);
            return 0;
        }
        break;

    case IDC_ST_HANDLE:
        if (sNotify == CBN_SELCHANGE)
        {
            char acHandle[20];
            GetDlgItemText(hWnd, IDC_ST_HANDLE, acHandle, 20);
            g_cLog.Printf("StationDlgProc: switching to [%s]", acHandle);
            g_pClientComm->SwitchHandle(acHandle);
            return 0;
        }
        break;

    case IDC_ST_MESSAGES:
        if (sNotify == BN_CLICKED && g_pAOAStationDlg != NULL)
        {
            g_pAOAStationDlg->m_pHelper14->Reset();
            g_pAOAStationDlg->m_pHelper14->Show();
            return 0;
        }
        break;

    case IDC_ST_SQUADMGR:
        if (sNotify == BN_CLICKED && g_pAOAStationDlg != NULL)
        {
            g_pAOAStationDlg->ShowSquadMgr();
            ShowWindow(g_pAOAStationDlg->m_hWnd28, SW_SHOW);
            return 0;
        }
        break;

    case IDC_ST_DIALOG_8A:
        if (sNotify == BN_CLICKED && g_pAOAStationDlg != NULL)
        {
            HWND hParent = g_pAOAStationDlg->m_hWnd;
            DialogBoxParam((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                           MAKEINTRESOURCE(IDD_ST_DIALOG_8A), hParent, Dialog8aProc, 0);
            return 0;
        }
        break;

    case IDC_ST_CHAT_EDIT:
        if (sNotify == EN_CHANGE && SendDlgItemMessage(hWnd, iId, EM_GETLINECOUNT, 0, 0) > 1)
        {
            char acText[256];
            GetDlgItemText(hWnd, iId, acText, 254);
            if (strlen(acText) > 2)
            {
                acText[strlen(acText) - 2] = '\0';
                g_pClientComm->SendChat(g_pGame->m_acSelf[0].m_pPlayer->m_dwId, acText, 0);
            }
            SendDlgItemMessage(hWnd, iId, EM_SETSEL, 0, -1);
            SendDlgItemMessage(hWnd, iId, EM_REPLACESEL, 0, (LPARAM)"");
            return 0;
        }
        break;

    case IDC_ST_FIND_EDIT:
        if (sNotify == EN_CHANGE)
        {
            char* pcText = new char[0x81];
            *pcText = '\0';
            GetDlgItemText(hWnd, IDC_ST_FIND_EDIT, pcText, 0x80);
            if (pcText != NULL)
            {
                if (*pcText != '\0' && g_pAOAStationDlg != NULL)
                {
                    HWND hColumn = GetDlgItem(hWnd, IDC_ST_FIND_COLUMN);
                    int iColumn = SendMessage(hColumn, CB_GETITEMDATA,
                                              SendMessage(hColumn, CB_GETCURSEL, 0, 0), 0);
                    CAOAStationDlg* pDlg = g_pAOAStationDlg;
                    if (iColumn != -1 && iColumn == 0)
                    {
                        LVITEM cItem;
                        cItem.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
                        cItem.state = iColumn;
                        SendMessage(pDlg->m_hNotifyListWnd, LVM_SETITEMSTATE, (WPARAM)-1, (LPARAM)&cItem);
                        LVFINDINFO cFind;
                        cFind.flags = LVFI_PARTIAL;
                        cFind.psz = pcText;
                        int iItem = SendMessage(pDlg->m_hNotifyListWnd, LVM_FINDITEM, (WPARAM)-1, (LPARAM)&cFind);
                        if (iItem >= 0)
                        {
                            cItem.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
                            cItem.state = -1;
                            SendMessage(pDlg->m_hNotifyListWnd, LVM_SETITEMSTATE, iItem, (LPARAM)&cItem);
                            SendMessage(pDlg->m_hNotifyListWnd, LVM_ENSUREVISIBLE, iItem, 0);
                        }
                    }
                }
                delete pcText;
                return 0;
            }
        }
        break;

    case IDC_ST_RADIO1:
        g_iStationRadio = 1;
        return 0;
    case IDC_ST_RADIO2:
        g_iStationRadio = 2;
        return 0;
    case IDC_ST_RADIO3:
        g_iStationRadio = 3;
        return 0;
    case IDC_ST_RADIO4:
        g_iStationRadio = 4;
        break;

    case IDC_ST_COMMIT:
    {
        if (sNotify != BN_CLICKED)
            return 0;
        CStr cOld(0x80, true);
        GetDlgItemText(hWnd, IDC_ST_OLD_PASSWORD, cOld.m_pcStr, 0x1f);
        cOld.UpdateLength();
        CStr cNew(0x80, true);
        GetDlgItemText(hWnd, IDC_ST_NEW_PASSWORD, cNew.m_pcStr, 0x1f);
        cNew.UpdateLength();
        CStr cConfirm(0x80, true);
        GetDlgItemText(hWnd, IDC_ST_CONFIRM_PASSWORD, cConfirm.m_pcStr, 0x1f);
        cConfirm.UpdateLength();
        if (strcmp(cNew.Str(), cConfirm.Str()) == 0)
        {
            g_pClientComm->ChangePassword(g_pGame->m_acSelf[0].m_pPlayer->m_dwId, cOld.m_pcStr, cNew.m_pcStr);
            CAOAStationDlg* pDlg = g_pAOAStationDlg;
            g_pGame->GetListenerList()->AddListener(pDlg);
            g_pClientComm->AddChatListener(pDlg);
            EnableWindow(GetDlgItem(hWnd, IDC_ST_OLD_PASSWORD), FALSE);
            EnableWindow(GetDlgItem(hWnd, IDC_ST_NEW_PASSWORD), FALSE);
            EnableWindow(GetDlgItem(hWnd, IDC_ST_CONFIRM_PASSWORD), FALSE);
            EnableWindow(GetDlgItem(hWnd, IDC_ST_COMMIT), FALSE);
        }
        else
            MessageBox(hWnd, "You seemed to have mistyped your new password.", "Try Again", MB_OK);
        return 0;
    }

    case IDC_ST_CHANGE_PASSWORD:
        if (sNotify == BN_CLICKED)
        {
            EnableWindow(GetDlgItem(hWnd, IDC_ST_OLD_PASSWORD), TRUE);
            EnableWindow(GetDlgItem(hWnd, IDC_ST_NEW_PASSWORD), TRUE);
            EnableWindow(GetDlgItem(hWnd, IDC_ST_CONFIRM_PASSWORD), TRUE);
            EnableWindow(GetDlgItem(hWnd, IDC_ST_COMMIT), TRUE);
            return 0;
        }
        break;

    case IDC_ST_OPTION12:
        g_cLoginInfo.m_sFlags.m_bFlag12 = IsDlgButtonChecked(hWnd, iId) == 1;
        return 0;

    case IDC_ST_FLIGHT_CONTROL:
        if (HIWORD(wParam) == CBN_SELCHANGE)
        {
            int iControl = SendDlgItemMessage(hWnd, iId, CB_GETITEMDATA,
                                              SendDlgItemMessage(hWnd, iId, CB_GETCURSEL, 0, 0), 0);
            if (iControl == 0)
            {
                g_cLoginInfo.m_sFlags.m_bFlag11 = 0;
                g_cLoginInfo.m_sFlags.m_bFlag13 = 1;
                SetDlgItemText(hWnd, IDC_STATUS, "Setting flight control: Joystick.");
                return 0;
            }
            if (iControl == 1)
            {
                g_cLoginInfo.m_sFlags.m_bFlag13 = 0;
                g_cLoginInfo.m_sFlags.m_bFlag11 = 1;
                SetDlgItemText(hWnd, IDC_STATUS, "Setting flight control: Mouse.");
                MessageBox(hWnd, "In mouse flight mode, the mouse movement effects your fighters "
                                 "orientation\nto show the mouse cursor which allows manipulation "
                                 "of items on your display\nhold down the <Shift> key.",
                           "Message", MB_OK);
                return 0;
            }
            if (iControl == 2)
            {
                g_cLoginInfo.m_sFlags.m_bFlag11 = 0;
                g_cLoginInfo.m_sFlags.m_bFlag13 = 0;
                SetDlgItemText(hWnd, IDC_STATUS, "Setting flight control: Keyboard only.");
                return 0;
            }
        }
        break;

    case IDC_ST_OPTION14:
        if (HIWORD(wParam) == CBN_SELCHANGE)
        {
            g_cLoginInfo.m_sFlags.m_bFlag14 =
                SendDlgItemMessage(hWnd, iId, CB_GETITEMDATA,
                                   SendDlgItemMessage(hWnd, iId, CB_GETCURSEL, 0, 0), 0) == 1;
        }
        goto gamma_normal;

    case IDC_ST_RESET_HUD:
        if (sNotify == BN_CLICKED)
        {
            g_pGame->ResetHud();
            if (g_pAOAStationDlg != NULL)
            {
                SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Hud settings are Reset.");
                return 0;
            }
        }
        break;

    case IDC_ST_OUTERCHANGE:
        if (sNotify == BN_CLICKED)
        {
            if (g_pGame->m_acSelf[0].m_pPlayer == NULL || g_pGame->m_acSelf[0].m_pPlayer->m_ucLevel < 2)
            {
                if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ST_OUTERCHANGE), g_hMainWnd,
                                   OuterchangeDlgProc, 0) == 1)
                {
                    MessageBox(g_hMainWnd, "Your account will be considered within 24 hours",
                               "Info", MB_OK);
                    g_pClientComm->CancelAccount(&g_sAccountInfo);
                    return 0;
                }
            }
            else if (g_pAOAStationDlg != NULL)
            {
                g_pAOAStationDlg->m_pHelper10->Open("El Outerchango", 0, 0);
                g_pAOAStationDlg->m_pHelper10->Show();
                return 0;
            }
        }
        break;

    default:
        return STATION_DEFAULT;
    }
    return 0;

gamma_normal:
    g_cLoginInfo.m_f28 = 0.5f;
    if (g_pAOAStationDlg != NULL)
    {
        SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Setting in-game gamma to NORMAL.");
        return 0;
    }
    g_cLoginInfo.m_f28 = 0.5f;
    return 0;
}

// FUNCTION: 0x458af0
// Record the dialog's client rect and initial size, and where the controls
// that follow the bottom-right corner sit relative to it.
void CAOAStationDlg::MeasureLayout()
{
    RECT rcWnd;
    RECT rcSkin;

    GetClientRect(m_hWnd, &m_rcClient);
    GetWindowRect(m_hWnd, &rcWnd);
    m_sizeInit.cx = rcWnd.right - rcWnd.left;
    m_sizeInit.cy = rcWnd.bottom - rcWnd.top;
    MeasureAnchor(IDC_ST_ANCHOR1, &m_ptAnchor1, NULL);
    MeasureAnchor(IDC_ST_MESSAGE_LIST, &m_ptMessages, NULL);
    MeasureAnchor(IDC_ST_CHAT_EDIT, &m_ptChatEdit, &m_iChatEditHeight);
    MeasureAnchor(IDC_ST_ANCHOR2, &m_ptAnchor2, &m_iAnchor2Height);
    MeasureAnchor(IDC_ST_LIST1, &m_ptList1, &m_iList1Height);
    MeasureAnchor(IDC_ST_LIST1, &m_ptList1, &m_iList1Height);
    GetClientRect(m_pSkinWnd->m_hWnd, &rcSkin);
    m_sizeSkin.cx = rcSkin.right - rcSkin.left;
    m_sizeSkin.cy = rcSkin.bottom - rcSkin.top;
}

// FUNCTION: 0x458c00 ?MeasureAnchor@CAOAStationDlg@@QAEXHPAUtagPOINT@@PAH@Z
void CAOAStationDlg::MeasureAnchor(int iCtrl, POINT* pOffset, int* piHeight)
{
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
    if (piHeight)
        *piHeight = rc.bottom - rc.top;
    if (iCtrl == IDC_ST_CHAT_EDIT)
        m_ptChatEditPos = ptTopLeft;
}

// FUNCTION: 0x458970 ?Resize@CAOAStationDlg@@QAEXXZ
// WM_SIZE: keep the measured controls at their distance from the bottom-right
// corner, and stretch the message list's one column to its new width.
void CAOAStationDlg::Resize()
{
    RECT rc;
    RECT rcList;

    GetClientRect(m_hWnd, &rc);
    int iDy = m_rcClient.top - m_rcClient.bottom + rc.bottom;
    HWND hMessages = GetDlgItem(m_hWnd, IDC_ST_MESSAGE_LIST);
    SetWindowPos(hMessages, NULL, 0, 0, rc.right - m_ptMessages.x,
                 rc.bottom - m_ptMessages.y, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
    SetWindowPos(GetDlgItem(m_hWnd, IDC_ST_ANCHOR1), NULL, 0, 0, rc.right - m_ptAnchor1.x,
                 rc.bottom - m_ptAnchor1.y, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
    SetWindowPos(GetDlgItem(m_hWnd, IDC_ST_CHAT_EDIT), NULL, m_ptChatEditPos.x,
                 m_ptChatEditPos.y + iDy, rc.right - m_ptChatEdit.x, m_iChatEditHeight,
                 SWP_NOZORDER | SWP_NOACTIVATE);
    SetWindowPos(GetDlgItem(m_hWnd, IDC_ST_ANCHOR2), NULL, 0, 0, rc.right - m_ptAnchor2.x,
                 m_iAnchor2Height, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
    SetWindowPos(GetDlgItem(m_hWnd, IDC_ST_LIST1), NULL, 0, 0, rc.right - m_ptList1.x,
                 m_iList1Height, SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
    SetWindowPos(m_pSkinWnd->m_hWnd, NULL, 0, 0, m_sizeSkin.cx, m_sizeSkin.cy + iDy,
                 SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
    GetClientRect(hMessages, &rcList);
    ListView_SetColumnWidth(hMessages, 0, rcList.right - rcList.left);
}

// FUNCTION: 0x458d40
// List every player the station has sent, from the comm object's store.
void CAOAStationDlg::FillListFromStation()
{
    if (m_hWnd && m_hNotifyListWnd && g_pClientComm)
    {
        CSquadMgr* pMgr = g_pClientComm->m_pSquadMgr;
        if (pMgr)
        {
            m_bUnkfd = true;
            ::SendMessage(m_hNotifyListWnd, LVM_DELETEALLITEMS, 0, 0);
            SNotifyRecord cRecord;
            cRecord.ClearState();
            for (bool bMore = pMgr->FillNext(&cRecord, true); bMore;
                 bMore = pMgr->FillNext(&cRecord, false))
            {
                pMgr->GetRecord(&cRecord, cRecord.m_dwId);
                AddPlayer(&cRecord, -1);
            }
            m_bUnkfd = false;
        }
    }
}

// FUNCTION: 0x457810
// Create the squad panes and fill the lists (WM_INITDIALOG).
void CAOAStationDlg::InitControls(HWND hDlg)
{
    g_cLog.Printf("(LoginTrace) initializing station dialog..Begin");
    m_hWnd = hDlg;
    m_hWnd28 = CreateDialog(GetWindowInstance(hDlg), MAKEINTRESOURCE(IDD_ST_MOTD_PANE), hDlg, MOTDPaneDlgProc);
    m_hWnd24 = CreateDialog(GetWindowInstance(m_hWnd28), MAKEINTRESOURCE(IDD_ST_ROSTER_PANE), m_hWnd28, RosterPaneDlgProc);
    m_hWnd34 = CreateDialog(GetWindowInstance(m_hWnd28), MAKEINTRESOURCE(IDD_ST_FIND_PANE), m_hWnd28, FindPaneDlgProc);
    m_hWnd2c = CreateDialog(GetWindowInstance(m_hWnd28), MAKEINTRESOURCE(IDD_ST_NULL_PANE), m_hWnd28, SquadNullDlgProc);
    m_hWnd30 = CreateDialog(GetWindowInstance(m_hWnd28), MAKEINTRESOURCE(IDD_ST_NOTE_PANE), m_hWnd28, SquadNoteDlgProc);
    m_hSkinLib = LoadLibrary("riched20.dll");
    m_pSkinWnd->Create(m_hWnd);

    FILE* pFile = fopen("NotifyAlert.wav", "rb");
    m_bHasNotifyAlert = pFile != NULL;
    if (pFile)
        fclose(pFile);
    pFile = fopen("NotifySound.wav", "rb");
    m_bHasNotifySound = pFile != NULL;
    if (pFile)
        fclose(pFile);

    RECT rc;
    GetWindowRect(GetDlgItem(m_hWnd, IDC_ST_TEXT_ANCHOR), &rc);
    POINT ptTopLeft = { rc.left, rc.top };
    POINT ptBottomRight = { rc.right, rc.bottom };
    ScreenToClient(m_hWnd, &ptTopLeft);
    ScreenToClient(m_hWnd, &ptBottomRight);
    m_pSkinWnd->Move(ptTopLeft.x, ptTopLeft.y,
                     ptBottomRight.x - ptTopLeft.x, ptBottomRight.y - ptTopLeft.y);
    m_pSkinWnd->AddText("Welcome to Ace of Angels.\n", 0, 0);
    m_pSkinWnd->AddText("Click here for the updated ", 0, 0);
    m_pSkinWnd->AddLink("Game Manual.\n");

    if (g_pClientComm)
        g_pClientComm->AddListener(this);

    m_hNotifyListWnd = GetDlgItem(m_hWnd, IDC_ST_HANDLE_LIST);
#line 397
    AOA_ASSERT(m_hNotifyListWnd);
    ListView_SetExtendedListViewStyle(m_hNotifyListWnd, LVS_EX_FULLROWSELECT | LVS_EX_CHECKBOXES);
    DeleteObject(LoadBitmap(g_hInstance, MAKEINTRESOURCE(IDB_ST_HANDLES)));
    LVCOLUMN sColumn;
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.pszText = "Handle";
    sColumn.cx = 100;
    ::SendMessage(m_hNotifyListWnd, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn);
    sColumn.pszText = "Squad";
    sColumn.cx = 100;
    ::SendMessage(m_hNotifyListWnd, LVM_INSERTCOLUMN, 1, (LPARAM)&sColumn);
    sColumn.pszText = "Location";
    sColumn.cx = 100;
    ::SendMessage(m_hNotifyListWnd, LVM_INSERTCOLUMN, 2, (LPARAM)&sColumn);
    sColumn.pszText = "Online(m)";
    sColumn.cx = 50;
    ::SendMessage(m_hNotifyListWnd, LVM_INSERTCOLUMN, 3, (LPARAM)&sColumn);

    if (m_hWnd && m_hNotifyListWnd)
    {
        m_dwUnk78 = 0;
        CSquadMgr* pMgr = g_pClientComm->m_pSquadMgr;
        if (pMgr)
        {
            pMgr->SetNotify(this);
            ::SendMessage(m_hNotifyListWnd, LVM_DELETEALLITEMS, 0, 0);
            for (SNotifyRecord* p = pMgr->m_pFirst; p; p = p->m_pNext)
                AddPlayer(p, -1);
        }
    }

    HWND hServerList = GetDlgItem(m_hWnd, IDC_ST_PLAYER_LIST);
#line 440
    AOA_ASSERT(hServerList);
    ListView_SetExtendedListViewStyle(hServerList, LVS_EX_FULLROWSELECT);
    sColumn.pszText = "Server";
    sColumn.cx = 100;
    ::SendMessage(hServerList, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn);
    sColumn.pszText = "IP";
    sColumn.cx = 80;
    ::SendMessage(hServerList, LVM_INSERTCOLUMN, 2, (LPARAM)&sColumn);
    sColumn.pszText = "Players";
    sColumn.cx = 55;
    ::SendMessage(hServerList, LVM_INSERTCOLUMN, 1, (LPARAM)&sColumn);
    CSquadMgr* pArenas = g_pClientComm->m_pSquadMgr;
    for (SArenaInfo* pcArena = pArenas->NextArena(true); pcArena; pcArena = pArenas->NextArena(false))
        OnArenaUpdate(pcArena, true);

    Button_SetCheck(GetDlgItem(m_hWnd, IDC_ST_SHOW_STATION), BST_UNCHECKED);
    Button_SetCheck(GetDlgItem(m_hWnd, IDC_ST_SHOW_ALL), BST_UNCHECKED);
    Button_SetCheck(GetDlgItem(m_hWnd, IDC_ST_SHOW_SELECTED), BST_UNCHECKED);
    Button_SetCheck(GetDlgItem(m_hWnd, IDC_ST_SHOW_SQUAD), BST_UNCHECKED);
    m_iListMode = 2;
    // FillListFromSquadMgr, written out as in SetListMode.
    if (m_hWnd && m_hNotifyListWnd && g_pClientComm)
    {
        CSquadMgr* pMgr = g_pClientComm->m_pSquadMgr;
        if (pMgr)
        {
            ::SendMessage(m_hNotifyListWnd, LVM_DELETEALLITEMS, 0, 0);
            m_bUnkfd = true;
            for (SNotifyRecord* p = pMgr->m_pFirst; p; p = p->m_pNext)
                AddPlayer(p, -1);
            m_bUnkfd = false;
        }
    }
    Button_SetCheck(GetDlgItem(m_hWnd, IDC_ST_SHOW_ALL), BST_CHECKED);

    HWND hSearchTypeWnd = GetDlgItem(m_hWnd, IDC_ST_FIND_COLUMN);
#line 486
    AOA_ASSERT(hSearchTypeWnd);
    int iItem = ComboBox_AddString(hSearchTypeWnd, "Handle");
    ComboBox_SetItemData(hSearchTypeWnd, iItem, 0);
    ComboBox_SetCurSel(hSearchTypeWnd, iItem);
    iItem = ComboBox_AddString(hSearchTypeWnd, "Squad");
    ComboBox_SetItemData(hSearchTypeWnd, iItem, 1);

    m_pPlayer = g_pGame->m_acSelf[0].m_pPlayer;
    m_ahSquadCombo[1] = GetDlgItem(m_hWnd, IDC_ST_SERVER_LIST);
    g_pGame->GetListenerList()->AddListener(this);
    g_pClientComm->AddChatListener(this);
    FillSquadCombo(m_ahSquadCombo[1]);
    EnableWindow(GetDlgItem(m_hWnd, IDC_ST_SQUADMGR), m_bSquadMgrActive);
    EnableWindow(m_hWnd, TRUE);
    g_cLog.Printf("(LoginTrace) initializing station dialog..End");
}

// FUNCTION: 0x459060
void CAOAStationDlg::ClearPlayers()
{
    if (m_hNotifyListWnd)
        ::SendMessage(m_hNotifyListWnd, LVM_DELETEALLITEMS, 0, 0);
}

// Sorts the player list by the column of the SStationPair (name, server,
// squad, last column); a negative result keeps lParam1 above lParam2.
// FUNCTION: 0x457e80
// Show the display options in the station window's controls: the option boxes,
// the throttle list, the gamma buttons, and the device and mode lists.
void CAOAStationDlg::FillDisplayCombos()
{
    if (!m_hWnd)
        return;
    CheckDlgButton(m_hWnd, IDC_ST_SOUND, g_cLoginInfo.m_sFlags.m_bSound);
    CheckDlgButton(m_hWnd, IDC_ST_OPTION3, g_cLoginInfo.m_sFlags.m_bFlag3);
    CheckDlgButton(m_hWnd, IDC_OPT_FLAG5, g_cLoginInfo.m_sFlags.m_bFlag5);
    CheckDlgButton(m_hWnd, IDC_ST_OPTION4, g_cLoginInfo.IsFlag4() & g_cDxSettings.m_bOption4);
    CheckDlgButton(m_hWnd, IDC_ST_OPTION10, g_cLoginInfo.m_sFlags.m_bFlag10);
    CheckDlgButton(m_hWnd, IDC_ST_OPTION12, g_cLoginInfo.IsInvertY());
    int iItem = SendDlgItemMessage(m_hWnd, IDC_ST_OPTION14, CB_ADDSTRING, 0, (LPARAM)"Max Speed Change");
    SendDlgItemMessage(m_hWnd, IDC_ST_OPTION14, CB_SETITEMDATA, iItem, 0);
    iItem = SendDlgItemMessage(m_hWnd, IDC_ST_OPTION14, CB_ADDSTRING, 0, (LPARAM)"Fighter Thrust");
    SendDlgItemMessage(m_hWnd, IDC_ST_OPTION14, CB_SETITEMDATA, iItem, 1);
    SendDlgItemMessage(m_hWnd, IDC_ST_OPTION14, CB_SETCURSEL, g_cLoginInfo.IsJoyThrottleTrim(), 0);

    float fGamma = g_cLoginInfo.m_f28;
    int iGamma;
    if (fGamma <= 0.418f)
        iGamma = IDC_ST_GAMMA_M2;
    else if (fGamma <= 0.468f)
        iGamma = IDC_ST_GAMMA_M1;
    else if (fGamma <= 0.5f)
        iGamma = IDC_ST_GAMMA_NORMAL;
    else if (fGamma <= 0.532f)
        iGamma = IDC_ST_GAMMA_P1;
    else
        iGamma = IDC_ST_GAMMA_P2;
    HWND hButton = GetDlgItem(m_hWnd, iGamma);
    ::SendMessage(hButton, BM_SETCHECK, BST_CHECKED, 0);

    HWND hDevice = GetDlgItem(m_hWnd, IDC_DEVICE);
    HWND hMode = GetDlgItem(m_hWnd, IDC_MODE);
    int iDevice = ::SendMessage(hDevice, CB_SELECTSTRING, 0, (LPARAM)g_cLoginInfo.m_cDevice.Str());
    if (iDevice == CB_ERR)
    {
        ::SendMessage(hDevice, CB_SETCURSEL, 0, 0);
    }
    else
    {
        CAoAGfx* pcGfx = g_pScene->m_pcGfx;
        if (pcGfx)
        {
            pcGfx->InitDevice(g_hMainWnd, iDevice, 1);
            pcGfx->EnumModes();
            CStr cMode(g_pGame->m_pPrefs->m_acMode);
            pcGfx->FillModeCombo(hMode, &cMode);
        }
    }
    if (::SendMessage(hMode, CB_SELECTSTRING, 0, (LPARAM)g_cLoginInfo.m_cResolution.Str()) == CB_ERR)
        ::SendMessage(hMode, CB_SETCURSEL, 0, 0);
}

// FUNCTION: 0x458ea0 ?ComparePlayers@@YGHJJJ@Z
int CALLBACK ComparePlayers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
    if (g_pClientComm == NULL || g_pClientComm->m_pSquadMgr == NULL)
        return -1;
    CSquadMgr* pMgr = g_pClientComm->m_pSquadMgr;
    SNotifyRecord cRecord1;
    SNotifyRecord cRecord2;
    bool bOk = pMgr->GetRecord(&cRecord1, lParam1);
    if (!bOk)
        return -1;
    bOk = pMgr->GetRecord(&cRecord2, lParam2);
    if (!bOk)
        return -1;
    SStationPair* pPair = (SStationPair*)lParamSort;
    bool bGreater = false;
    if (pPair->m_dwA == 0)
    {
        if (pPair->m_dwB == 2)
            bGreater = cRecord1.m_dwId > cRecord2.m_dwId;
        else
            bGreater = stricmp(cRecord1.m_cName.Str(), cRecord2.m_cName.Str()) > 0;
    }
    else if (pPair->m_dwA == 1)
        bGreater = (DWORD)cRecord1.m_iUnk1c > (DWORD)cRecord2.m_iUnk1c;
    else if (pPair->m_dwA == 2)
        bGreater = cRecord1.m_iUnk18 > cRecord2.m_iUnk18;
    else if (pPair->m_dwA == 3)
        bGreater = cRecord1.m_usUnk22 > cRecord2.m_usUnk22;
    if (pPair->m_dwB == 0)
        return bGreater ? 1 : -1;
    else
        return bGreater ? -1 : 1;
}

// Adds a player's row to the notify list or updates the columns that
// iWhat names (bit 1 squad, bit 2 location, bit 3 last column), then keeps
// the list sorted.
// FUNCTION: 0x459080 ?AddPlayer@CAOAStationDlg@@UAEXPAUSNotifyRecord@@H@Z
void CAOAStationDlg::AddPlayer(SNotifyRecord* pPlayer, int iWhat)
{
    if (!m_hNotifyListWnd)
        return;
    switch (m_iListMode)
    {
    case 1:
        if (pPlayer->m_iUnk18 != m_iServer)
            return;
        break;
    case 2:
        if (pPlayer->m_iUnk18 < 0)
            return;
        break;
    case 3:
        if (pPlayer->m_iUnk18 != 0)
            return;
        break;
    }
    CStr cText;
    LV_FINDINFO sFind;
    memset(&sFind, 0, sizeof(sFind));
    sFind.flags = LVFI_PARAM;
    sFind.lParam = pPlayer->GetId();
    int iItem = ListView_FindItem(m_hNotifyListWnd, -1, &sFind);
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iItem;
    sItem.iSubItem = 0;
    sItem.lParam = pPlayer->GetId();
    cText = pPlayer->m_cName;
    sItem.pszText = cText.m_pcStr;
    DWORD dwNotify = g_cLoginInfo.GetNotify(pPlayer->GetId());
    bool bAdded = false;
    if (iItem < 0)
    {
        bAdded = true;
        sItem.iItem = ListView_GetItemCount(m_hNotifyListWnd);
        sItem.iItem = ListView_InsertItem(m_hNotifyListWnd, &sItem);
        if (dwNotify)
            ListView_SetItemState(m_hNotifyListWnd, sItem.iItem, INDEXTOSTATEIMAGEMASK(2),
                                  LVIS_STATEIMAGEMASK);
        if (m_bHasNotifySound && !m_bUnkfd)
        {
            CGamePlayer* pSelf = g_pGame->m_acSelf[0].m_pPlayer;
            if (pSelf != NULL && pPlayer->GetId() != pSelf->m_dwId)
                PlaySound("NotifyAlert.wav", NULL, SND_FILENAME | SND_ASYNC);
        }
    }
    else
        ListView_SetItem(m_hNotifyListWnd, &sItem);
    bool bSorted = false;
    if (iWhat & 2)
    {
        sItem.mask = LVIF_TEXT;
        sItem.iSubItem = 1;
        SSquadData* pSquad = g_pGame->GetListenerList()->FindSquadById(pPlayer->m_iUnk1c);
        if (pSquad)
        {
            cText = pSquad->m_cName;
            sItem.pszText = cText.m_pcStr;
        }
        else
            sItem.pszText = "---";
        ListView_SetItem(m_hNotifyListWnd, &sItem);
        if (m_dwUnkf8 == 1)
        {
            SortPlayers(1);
            bSorted = true;
        }
    }
    if (iWhat & 4)
    {
        sItem.mask = LVIF_TEXT;
        sItem.iSubItem = 2;
        SArenaInfo* pArena = g_pClientComm->GetSquadMgr()->FindArena(pPlayer->m_iUnk18);
        if (pArena)
            cText = pArena->m_cName;
        else
            cText = "Offline";
        sItem.pszText = cText.m_pcStr;
        ListView_SetItem(m_hNotifyListWnd, &sItem);
        if (m_dwUnkf8 == 2)
        {
            SortPlayers(2);
            bSorted = true;
        }
        if (m_bHasNotifySound && pPlayer->m_iUnk18 != -1)
        {
            if (dwNotify == 3)
                PlaySound("NotifySound.wav", NULL, SND_FILENAME | SND_ASYNC);
            else if (dwNotify == 2)
            {
                if (pPlayer->m_iUnk18 == m_iServer)
                    PlaySound("NotifySound.wav", NULL, SND_FILENAME | SND_ASYNC);
            }
            else if (dwNotify == 1)
            {
                if (pPlayer->m_iUnk18 == 0)
                    PlaySound("NotifySound.wav", NULL, SND_FILENAME | SND_ASYNC);
            }
        }
    }
    if (iWhat & 8)
    {
        sItem.mask = LVIF_TEXT;
        sItem.iSubItem = 3;
        cText.Format("%d", pPlayer->m_usUnk22);
        sItem.pszText = cText.m_pcStr;
        ListView_SetItem(m_hNotifyListWnd, &sItem);
        if (m_dwUnkf8 == 3)
        {
            SortPlayers(3);
            bSorted = true;
        }
    }
    if (bAdded && !bSorted)
        SortPlayers(m_dwUnkf8);
}

// FUNCTION: 0x459510 ?RemovePlayer@CAOAStationDlg@@UAEXK@Z
// In the station list mode the record is fetched again and re-added (the
// list view updates the existing row); otherwise the row is dropped.
void CAOAStationDlg::RemovePlayer(DWORD dwId)
{
    if (m_hNotifyListWnd)
    {
        if (m_iListMode == 0)
        {
            SNotifyRecord cRecord;
            CSquadMgr* pMgr = g_pClientComm->m_pSquadMgr;
            pMgr->GetRecord(&cRecord, dwId);
            AddPlayer(&cRecord, -1);
        }
        else
        {
            LV_FINDINFO sFind;
            memset(&sFind, 0, sizeof(sFind));
            sFind.flags = LVFI_PARAM;
            sFind.lParam = dwId;
            int iItem = ListView_FindItem(m_hNotifyListWnd, -1, &sFind);
            if (iItem >= 0)
                ListView_DeleteItem(m_hNotifyListWnd, iItem);
        }
    }
}

// FUNCTION: 0x459600 ?OnArenaUpdate@CAOAStationDlg@@UAEXPAUSArenaInfo@@_N@Z
// Show an arena's row (name, player count, second string) in the arena list,
// adding it when new; the first one added becomes the selected server.
void CAOAStationDlg::OnArenaUpdate(SArenaInfo* pcArena, bool bNew)
{
    if (m_hWnd)
    {
        if (pcArena->m_dwId == 0)
        {
            SetDlgItemInt(m_hWnd, IDC_ST_TOTAL_PLAYERS, pcArena->m_iPlayers, FALSE);
            return;
        }
        HWND hList = GetDlgItem(m_hWnd, IDC_ST_PLAYER_LIST);
        if (hList)
        {
            CStr cText;
            LV_FINDINFO sFind;
            memset(&sFind, 0, sizeof(sFind));
            sFind.flags = LVFI_PARAM;
            sFind.lParam = pcArena->m_dwId;
            int iItem = ListView_FindItem(hList, -1, &sFind);
            LV_ITEM sItem;
            memset(&sItem, 0, sizeof(sItem));
            sItem.iSubItem = 0;
            sItem.lParam = pcArena->m_dwId;
            sItem.mask = LVIF_TEXT | LVIF_PARAM;
            sItem.iItem = iItem;
            cText = pcArena->m_cName;
            sItem.pszText = cText.m_pcStr;
            if (iItem < 0)
            {
                sItem.iItem = ListView_GetItemCount(hList);
                sItem.iItem = ListView_InsertItem(hList, &sItem);
                if (m_iServer < 0)
                {
                    ListView_SetItemState(hList, sItem.iItem, (UINT)-1, LVIS_SELECTED | LVIS_FOCUSED);
                    m_iServer = pcArena->m_dwId;
                }
            }
            else
                ListView_SetItem(hList, &sItem);
            if (pcArena->m_dwId == (DWORD)m_iServer)
                SetDlgItemInt(m_hWnd, IDC_ST_ARENA_PLAYERS, pcArena->m_iPlayers, FALSE);
            SetDlgItemInt(m_hWnd, IDC_ST_TOTAL_PLAYERS2,
                          g_pClientComm->GetSquadMgr()->GetTotalPlayers(), FALSE);
            sItem.mask = LVIF_TEXT;
            sItem.iSubItem = 2;
            cText = pcArena->m_cStr18;
            sItem.pszText = cText.m_pcStr;
            ListView_SetItem(hList, &sItem);
            sItem.mask = LVIF_TEXT;
            sItem.iSubItem = 1;
            cText.Format("%d", pcArena->m_iPlayers);
            sItem.pszText = cText.m_pcStr;
            ListView_SetItem(hList, &sItem);
        }
    }
}

// FUNCTION: 0x459860 ?RemoveItem@CAOAStationDlg@@UAEXPAUSArenaInfo@@@Z
void CAOAStationDlg::RemoveItem(SArenaInfo* pcItem)
{
    if (m_hWnd)
    {
        CStr cUnused; // with the early return, this is what leaves the original's EH frame
        if (m_iServer == (int)pcItem->m_dwId)
            m_iServer = -1;
        HWND hList = GetDlgItem(m_hWnd, IDC_ST_PLAYER_LIST);
        if (!hList)
            return;
        LV_FINDINFO sFind;
        memset(&sFind, 0, sizeof(sFind));
        sFind.flags = LVFI_PARAM;
        sFind.lParam = pcItem->m_dwId;
        int iItem = ListView_FindItem(hList, -1, &sFind);
        if (iItem >= 0)
            ListView_DeleteItem(hList, iItem);
    }
}

// FUNCTION: 0x459900 ?OnDataReceived@CAOAStationDlg@@UAEXHPBXIH@Z
// Type 6 carries the messages of the day (0x4c0-byte records): append them to
// <name>\\<name>.motd.
void CAOAStationDlg::OnDataReceived(int iArg, const void* pvData, unsigned int uSize, int iType)
{
    if (iType == 6)
    {
        g_cLog.Printf("CAOAStationDlg::OnDataReceived, Message Received continuing");
        if (uSize > 0)
            MessageBox(NULL, "You've got Messages", "Ace of Angels", MB_OK);
        g_cLog.Printf("CAOAStationDlg::OnDataReceived, Messages contained within counting...");
        unsigned int uCount = uSize / 0x4c0;
        CStr cPath;
        cPath.Format("%s\\%s.motd", g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
        g_cLog.Printf("CAOAStationDlg::OnDataReceived, Creating/Opening File");
        FILE* pFile = fopen(cPath.Str(), "a+");
        g_cLog.Printf("CAOAStationDlg::OnDataReceived, Writing to File");
        fwrite(pvData, 0x4c0, uCount, pFile);
        g_cLog.Printf("CAOAStationDlg::OnDataReceived, Closing File");
        fclose(pFile);
    }
}

// The dialog the Servers button opens (IDD 0x83) is a report box: up to 490
// characters typed into an edit, with a running count, sent to the server
// with CClientComm::SendInfo. Control names are placeholders.
#define IDC_RPT_SEND            0x40e
#define IDC_RPT_CANCEL          0x40f
#define IDC_RPT_TEXT            0x439
#define IDC_RPT_COUNT           0x43a
#define IDC_RPT_MAX             0x43b
#define RPT_MAX_CHARS           490

// FUNCTION: 0x45b4c0 ?ServersDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK ServersDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        SetDlgItemInt(hDlg, IDC_RPT_MAX, RPT_MAX_CHARS, FALSE);
        SetDlgItemInt(hDlg, IDC_RPT_COUNT, 0, FALSE);
        SendDlgItemMessage(hDlg, IDC_RPT_TEXT, EM_LIMITTEXT, RPT_MAX_CHARS, 0);
        SetFocus(GetDlgItem(hDlg, IDC_RPT_TEXT));
        break;
    case WM_CLOSE:
        return FALSE;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_RPT_TEXT:
            if (wNotify == EN_CHANGE)
            {
                int iLines = SendDlgItemMessage(hDlg, IDC_RPT_TEXT, EM_GETLINECOUNT, 0, 0);
                int iIndex = SendDlgItemMessage(hDlg, IDC_RPT_TEXT, EM_LINEINDEX, iLines - 1, 0);
                int iCount = SendDlgItemMessage(hDlg, IDC_RPT_TEXT, EM_LINELENGTH, iIndex, 0) + iIndex;
                SetDlgItemInt(hDlg, IDC_RPT_COUNT, iCount, FALSE);
            }
            break;
        case IDC_RPT_CANCEL:
            if (wNotify == BN_CLICKED)
                EndDialog(hDlg, 1);
            break;
        case IDC_RPT_SEND:
            if (wNotify == BN_CLICKED)
            {
                CStr cText(0x200, CStr::RAW_BUFFER);
                GetDlgItemText(hDlg, IDC_RPT_TEXT, cText.m_pcStr, 0x200);
                cText.UpdateLength();
                if (!cText.IsEmpty() && g_pClientComm)
                    g_pClientComm->SendInfo(cText.m_pcStr, cText.GetLength() + 1, 2);
                EndDialog(hDlg, 1);
            }
            else if (wNotify == EN_MAXTEXT)
                Beep(100, 100);
            break;
        default:
            return TRUE;
        }
        break;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hDlg, 1);
        break;
    }
    return FALSE;
}

// Squad (iArg 1) or roster combo selection: make the picked squad the active one.
// FUNCTION: 0x45b6f0
void CAOAStationDlg::OnServerList(int iArg)
{
    if (iArg == 1)
    {
        DWORD dwSquad = ::SendMessage(m_ahSquadCombo[0], CB_GETITEMDATA, ::SendMessage(m_ahSquadCombo[0], CB_GETCURSEL, 0, 0), 0);
        if (dwSquad)
        {
            if (g_pGame->GetListenerList()->FindSquadById(dwSquad))
            {
                CStr cSquad(g_pGame->GetListenerList()->FindSquadById(dwSquad)->m_cName);
                CStr cHandle(g_pGame->m_acSelf[0].m_szName);
                g_pGame->GetListenerList()->AddListener(this);
                g_pClientComm->AddChatListener(this);
                g_pGame->GetListenerList()->ChangeMySquad(cHandle.m_pcStr, cSquad.m_pcStr);
            }
        }
    }
    else
    {
        DWORD dwSquad = ::SendMessage(m_ahSquadCombo[1], CB_GETITEMDATA, ::SendMessage(m_ahSquadCombo[1], CB_GETCURSEL, 0, 0), 0);
        if (dwSquad)
        {
            CStr cSquad(g_pGame->GetListenerList()->FindSquadById(dwSquad)->m_cName);
            CStr cHandle(g_pGame->m_acSelf[0].m_szName);
            g_pGame->GetListenerList()->AddListener(this);
            g_pClientComm->AddChatListener(this);
            g_pGame->GetListenerList()->ChangeMySquad(cHandle.m_pcStr, cSquad.m_pcStr);
        }
    }
}

// FUNCTION: 0x45b970
void CAOAStationDlg::RefreshSquadCombos()
{
    FillSquadCombo(m_ahSquadCombo[0]);
    FillSquadCombo(m_ahSquadCombo[1]);
}

// FUNCTION: 0x45b990 ?FillSquadCombo@CAOAStationDlg@@QAEXPAUHWND__@@@Z
// Refill a squad combo box with the own player's squads (item data: the squad
// id) and select the player's current one; "<No Squad>" when there are none.
void CAOAStationDlg::FillSquadCombo(HWND hCombo)
{
    unsigned int uCount = 0;
    m_pdwSquads = g_pGame->m_acSelf[0].GetEligibleSquadList(&uCount);
    ::SendMessage(hCombo, CB_RESETCONTENT, 0, 0);
    if (uCount == 0)
    {
        int iItem = ::SendMessage(hCombo, CB_INSERTSTRING, 0, (LPARAM)"<No Squad>");
        ::SendMessage(hCombo, CB_SETITEMDATA, iItem, 0);
        ::SendMessage(hCombo, CB_SETCURSEL, 0, 0);
    }
    for (unsigned int i = 0; i < uCount; i++)
    {
        SSquadData* pcSquad = g_pGame->GetListenerList()->FindSquadById(m_pdwSquads[i]);
        if (pcSquad)
        {
            CStr cName(pcSquad->m_cName);
            DWORD dwId = pcSquad->m_dwId;
            int iItem = ::SendMessage(hCombo, CB_INSERTSTRING, i, (LPARAM)cName.Str());
            ::SendMessage(hCombo, CB_SETITEMDATA, iItem, dwId);
            if (pcSquad->m_dwId == m_pPlayer->m_dwUnk38)
                ::SendMessage(hCombo, CB_SETCURSEL, i, 0);
        }
    }
}

// FUNCTION: 0x45c1c0
void CAOAStationDlg::OnSquadListChanged()
{
    ShowSquadMgr();
}

// FUNCTION: 0x45b960
void CAOAStationDlg::SquadEvent12()
{
    ShowSquadMgr();
}

void CAOAStationDlg::SquadEvent13()
{
    ShowSquadMgr();
}

void CAOAStationDlg::SquadEvent15()
{
    ShowSquadMgr();
}

// FUNCTION: 0x45bb90 ?ShowSquadMgr@CAOAStationDlg@@QAEXXZ
// Near-miss (174 bytes): the original pushes the enable flag after the
// GetDlgItem call and keeps EnableWindow in ebp; the if/else on the leader
// bit with the same call in both arms gives its byte test and branch shape.
void CAOAStationDlg::ShowSquadMgr()
{
    FillSquadCombo(m_ahSquadCombo[0]);
    FillSquadCombo(m_ahSquadCombo[1]);
    DWORD dwSquad = m_pPlayer->m_dwUnk38;
    if (dwSquad)
    {
        if (m_pPlayer->m_dwFlags & 4)
            {
                HWND hItem = GetDlgItem(m_hWnd28, IDC_ST_MESSAGES);
                EnableWindow(hItem, TRUE);
            }
        else
            {
                HWND hItem = GetDlgItem(m_hWnd28, IDC_ST_MESSAGES);
                EnableWindow(hItem, FALSE);
            }
    }
    LRESULT lCheck = ::SendMessage(GetDlgItem(m_hWnd34, IDC_ST_FIND_SQUADS), BM_GETCHECK, 0, 0);
    HWND hPane = m_hWnd34;
    if (lCheck == BST_CHECKED)
    {
        {
            HWND hItem = GetDlgItem(hPane, IDC_ST_FIND_BTN469);
            EnableWindow(hItem, FALSE);
        }
        {
            HWND hItem = GetDlgItem(hPane, IDC_ST_FIND_BTN46B);
            EnableWindow(hItem, TRUE);
        }
        {
            HWND hItem = GetDlgItem(hPane, IDC_ST_FIND_BTN46A);
            EnableWindow(hItem, TRUE);
        }
    }
    else
    {
        CAOAStationDlg* pDlg = g_pAOAStationDlg;
        {
            HWND hItem = GetDlgItem(hPane, IDC_ST_FIND_BTN46A);
            EnableWindow(hItem, FALSE);
        }
        {
            HWND hItem = GetDlgItem(hPane, IDC_ST_FIND_BTN46B);
            EnableWindow(hItem, FALSE);
        }
        {
            HWND hItem = GetDlgItem(hPane, IDC_ST_FIND_BTN469);
            EnableWindow(hItem, FALSE);
        }
        if (pDlg->m_pPlayer->m_dwFlags & 4)
            {
                HWND hItem = GetDlgItem(hPane, IDC_ST_FIND_BTN469);
                EnableWindow(hItem, TRUE);
            }
    }
    UpdateSquadButtons();
    FillSquadMembers(dwSquad);
    ShowFindPane();
}

// FUNCTION: 0x45bac0
void CAOAStationDlg::SquadEvent4()
{
    EnableWindow(m_hWnd28, TRUE);
    ShowSquadMgr();
}

void CAOAStationDlg::SquadEvent5()
{
    EnableWindow(m_hWnd28, TRUE);
    ShowSquadMgr();
}

// Expel the member selected in the roster, unless it is ourselves (placeholder name).
// The message-of-the-day pane: requests, squad choice, leaving a squad.
// Near-miss: one byte, the base and index registers of the request list swap.
// FUNCTION: 0x45bca0 ?MOTDPaneDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK MOTDPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        if (g_pAOAStationDlg)
            g_pAOAStationDlg->InitMOTDPane(hDlg);
        return FALSE;
    case WM_COMMAND:
        switch (wId)
        {
        case IDC_ST_DIALOG_8A:
            switch (wNotify)
            {
            case CBN_SELCHANGE:
                g_pAOAStationDlg->OnServerList(1);
                break;
            }
            break;
        case IDC_ST_LEAVE_SQUAD:
            if (wNotify == BN_CLICKED)
            {
                CStr cName(g_pGame->m_acSelf[0].m_szName);
                DWORD dwSquad = g_pGame->m_acSelf[0].GetPlayer()->m_dwUnk38;
                if (dwSquad && g_pGame->GetListenerList()->FindSquadById(dwSquad))
                {
                    CStr cSquad(g_pGame->GetListenerList()->FindSquadById(dwSquad)->m_cName);
                    CAOAStationDlg* pDlg = g_pAOAStationDlg;
                    g_pGame->GetListenerList()->AddListener(pDlg);
                    g_pClientComm->AddChatListener(pDlg);
                    g_pGame->GetListenerList()->LeaveSquad(cName, cSquad);
                    EnableWindow(hDlg, FALSE);
                }
            }
            break;
        case IDC_ST_RETIRE_SQUAD:
            if (wNotify == BN_CLICKED)
            {
                DWORD dwSquad = g_pGame->m_acSelf[0].GetPlayer()->m_dwUnk38;
                if (dwSquad && g_pGame->GetListenerList()->FindSquadById(dwSquad))
                {
                    CStr cSquad(g_pGame->GetListenerList()->FindSquadById(dwSquad)->m_cName);
                    CAOAStationDlg* pDlg = g_pAOAStationDlg;
                    g_pGame->GetListenerList()->AddListener(pDlg);
                    g_pClientComm->AddChatListener(pDlg);
                    g_pGame->GetListenerList()->RetireSquad(cSquad);
                    EnableWindow(hDlg, FALSE);
                }
            }
            break;
        case IDC_ST_WRITE_NOTE:
            if (wNotify == BN_CLICKED)
            {
                if (g_pAOAStationDlg)
                {
                    HWND& rhNote = g_pAOAStationDlg->m_hWnd30;
                    ShowWindow(rhNote, SW_SHOW);
                    HWND hEdit = GetDlgItem(rhNote, IDC_NOTE_TEXT);
                    Edit_LimitText(hEdit, 0x20);
                    SetFocus(hEdit);
                }
            }
            break;
        case IDC_ST_ACCEPT_REQUEST:
            if (wNotify == BN_CLICKED)
            {
                g_pAOAStationDlg->AcceptRequest();
            }
            break;
        case IDC_ST_DENY_REQUEST:
            if (wNotify == BN_CLICKED)
            {
                g_pAOAStationDlg->DenyRequest();
            }
            break;
        case IDC_ST_ROSTER_CHECK:
            if (wNotify == BN_CLICKED)
            {
                g_pAOAStationDlg->DeleteRequests();
            }
            break;
        case IDC_ST_CLEAR_REQUESTS:
            if (wNotify == BN_CLICKED)
            {
                CAOAStationDlg* pDlg = g_pAOAStationDlg;
                for (unsigned int i = 0; i < pDlg->m_cEntries.m_uCount; i++)
                    g_pGame->GetListenerList()->RemoveRequest(pDlg->m_cEntries[i].m_dwUnk24);
                pDlg->UpdateSquadButtons();
            }
            break;
        case IDC_ST_MOTD_CHECK:
            if (IsDlgButtonChecked(hDlg, wId) == BST_CHECKED)
                g_pGame->GetListenerList()->DenyAllInvitesB(g_pGame->m_acSelf[0].m_szName);
            else
                g_pGame->GetListenerList()->DenyAllInvitesC(g_pGame->m_acSelf[0].m_szName);
            break;
        default:
            return TRUE;
        }
        break;
    case WM_CONTEXTMENU:
        return TRUE;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hDlg, 1);
        return FALSE;
    case WM_CLOSE:
        EndDialog(hDlg, 1);
        return FALSE;
    default:
        return FALSE;
    }
    return FALSE;
}

// FUNCTION: 0x45c1d0 ?OnRosterBtn444@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::OnRosterBtn444()
{
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iSel = ::SendMessage(m_hRosterListWnd, LVM_GETSELECTIONMARK, 0, 0);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iSel;
    sItem.iSubItem = 0;
    ::SendMessage(m_hRosterListWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    int iPlayer = sItem.lParam;
    SNotifyKey cKey;
    if (g_pClientComm->GetSquadMgr()->Fetch((SNotifyRecord*)&cKey, iPlayer))
    {
        CStr cHandle(cKey.m_cName.m_pcStr);
        if (g_pGame->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38))
        {
            CStr cSquad(g_pGame->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38)->m_cName);
            if (!(cHandle == g_pGame->m_acSelf[0].m_szName))
            {
                g_pGame->GetListenerList()->AddListener(this);
                g_pClientComm->AddChatListener(this);
                g_pGame->GetListenerList()->ExpelMember(cHandle.m_pcStr, cSquad.m_pcStr);
            }
        }
    }
}

// Hand the squad to the member selected in the roster (placeholder name).
// FUNCTION: 0x45c3e0 ?OnRosterBtn445@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::OnRosterBtn445()
{
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iSel = ::SendMessage(m_hRosterListWnd, LVM_GETSELECTIONMARK, 0, 0);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iSel;
    sItem.iSubItem = 0;
    ::SendMessage(m_hRosterListWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    int iPlayer = sItem.lParam;
    SNotifyKey cKey;
    if (g_pClientComm->GetSquadMgr()->Fetch((SNotifyRecord*)&cKey, iPlayer))
    {
        CStr cHandle(cKey.m_cName.m_pcStr);
        if (g_pGame->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38))
        {
            CStr cSquad(g_pGame->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38)->m_cName);
            if (!(cHandle == g_pGame->m_acSelf[0].m_szName))
            {
                g_pGame->GetListenerList()->AddListener(this);
                g_pClientComm->AddChatListener(this);
                g_pGame->GetListenerList()->SetSquadLeader(cHandle.m_pcStr, cSquad.m_pcStr);
            }
        }
    }
}

// Ask to join the squad selected in the find pane's results list: listen for
// the answer, then send our handle and the squad's name (placeholder name).
// FUNCTION: 0x45cc60
void CAOAStationDlg::JoinFoundSquad()
{
    LVITEM sItem;
    DWORD dwSquad;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iSel = ::SendMessage(m_hSearchListWnd, LVM_GETSELECTIONMARK, 0, 0);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iSel;
    sItem.iSubItem = 0;
    ::SendMessage(m_hSearchListWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    dwSquad = sItem.lParam;
    if (dwSquad != -1)
    {
        CStr cHandle(g_pGame->m_acSelf[0].m_szName);
        SSquadData* pSquad = g_pGame->GetListenerList()->FindSquadById(dwSquad);
        if (pSquad)
        {
            CStr cSquad(g_pGame->GetListenerList()->FindSquadById(dwSquad)->m_cName);
            g_pGame->GetListenerList()->AddListener(this);
            g_pClientComm->AddChatListener(this);
            g_pGame->GetListenerList()->SolicitInvitation(cHandle.m_pcStr, cSquad.m_pcStr);
        }
    }
}

// Invite the player selected in the find pane's results list into our squad,
// unless it is ourselves (placeholder name).
// FUNCTION: 0x45cde0
void CAOAStationDlg::InviteFoundPlayer()
{
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iSel = ::SendMessage(m_hSearchListWnd, LVM_GETSELECTIONMARK, 0, 0);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iSel;
    sItem.iSubItem = 0;
    ::SendMessage(m_hSearchListWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    int iPlayer = sItem.lParam;
    SNotifyKey cKey;
    if (iPlayer != -1 && g_pClientComm->GetSquadMgr()->Fetch((SNotifyRecord*)&cKey, iPlayer))
    {
        CStr cHandle(cKey.m_cName.m_pcStr);
        if (g_pGame->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38))
        {
            CStr cSquad(g_pGame->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38)->m_cName);
            if (!(cHandle == g_pGame->m_acSelf[0].m_szName))
            {
                g_pGame->GetListenerList()->AddListener(this);
                g_pClientComm->AddChatListener(this);
                g_pGame->GetListenerList()->InviteToSquad(cHandle.m_pcStr, cSquad.m_pcStr);
            }
        }
    }
}

// FUNCTION: 0x45cff0 ?FindSquadByName@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::FindSquadByName()
{
    CStr cName;
    char acName[128];
    GetDlgItemText(m_hWnd34, IDC_ST_FIND_EDIT, acName, 0x20);
    cName = acName;
    g_pGame->GetListenerList()->AddListener(this);
    g_pClientComm->AddChatListener(this);
    g_pGame->GetListenerList()->SearchSquadName(cName);
}

// FUNCTION: 0x45d0d0 ?SquadEvent7@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::SquadEvent7()
{
    CVarArray<SSquadListEntry> cList = g_pGame->GetListenerList()->GetSquadList();
    FillFindList(cList);
}

// FUNCTION: 0x45d1a0 ?FindPlayerByName@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::FindPlayerByName()
{
    CStr cName;
    char acName[128];
    GetDlgItemText(m_hWnd34, IDC_ST_FIND_EDIT, acName, 0x20);
    cName = acName;
    g_pGame->GetListenerList()->AddListener(this);
    g_pClientComm->AddChatListener(this);
    g_pGame->GetListenerList()->SearchPlayerName(cName);
}

// FUNCTION: 0x45d280 ?SquadEvent6@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::SquadEvent6()
{
    CVarArray<SSquadListEntry> cList = g_pGame->GetListenerList()->GetPlayerList();
    FillFindList(cList);
}

// FUNCTION: 0x45d350 ?FillFindList@CAOAStationDlg@@QAEXV?$CVarArray@USSquadListEntry@@@@@Z
void CAOAStationDlg::FillFindList(CVarArray<SSquadListEntry> cList)
{
    ::SendMessage(m_hSearchListWnd, LVM_DELETEALLITEMS, 0, 0);
    for (unsigned int i = 0; i < cList.m_uCount; i++)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = cList.m_pacList[i].m_dwId;
        sItem.pszText = (char*)cList.m_pacList[i].GetName();
        ::SendMessage(m_hSearchListWnd, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(m_hSearchListWnd, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
    if (cList.m_uCount == 0)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = 0;
        sItem.iSubItem = 0;
        sItem.lParam = -1;
        sItem.pszText = "No Matches";
        ::SendMessage(m_hSearchListWnd, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(m_hSearchListWnd, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
    return;
}

// FUNCTION: 0x45d490
void CAOAStationDlg::ShowFindPane()
{
    m_hSearchListWnd = GetDlgItem(m_hWnd34, IDC_ST_FIND_LIST);
    if (m_hSearchListWnd)
    {
        ::SendMessage(m_hSearchListWnd, LVM_DELETECOLUMN, 0, 0);
        LVCOLUMN sCol;
        sCol.mask = LVCF_TEXT | LVCF_WIDTH;
        sCol.pszText = ::SendMessage(GetDlgItem(m_hWnd34, IDC_ST_FIND_SQUADS), BM_GETCHECK, 0, 0) == BST_CHECKED
            ? "Squad" : "Player";
        sCol.cx = 150;
        ::SendMessage(m_hSearchListWnd, LVM_INSERTCOLUMN, 0, (LPARAM)&sCol);
        RECT rc;
        GetWindowRect(GetDlgItem(m_hWnd28, IDC_ST_FIND_ANCHOR), &rc);
        POINT ptTopLeft = { rc.left, rc.top };
        POINT ptBottomRight = { rc.right, rc.bottom };
        ScreenToClient(m_hWnd28, &ptTopLeft);
        ScreenToClient(m_hWnd28, &ptBottomRight);
        MoveWindow(m_hWnd34, ptTopLeft.x, ptTopLeft.y,
                   ptBottomRight.x - ptTopLeft.x, ptBottomRight.y - ptTopLeft.y, TRUE);
        ShowWindow(m_hWnd34, SW_SHOW);
    }
}

// The find pane's buttons for a player search: only a leader may invite.
inline void CAOAStationDlg::EnableInviteButton(HWND hPane)
{
    EnableControl(hPane, IDC_ST_FIND_BTN46A, FALSE);
    EnableControl(hPane, IDC_ST_FIND_BTN46B, FALSE);
    EnableControl(hPane, IDC_ST_FIND_BTN469, FALSE);
    if (m_pPlayer->m_dwFlags & 4)
        EnableControl(hPane, IDC_ST_FIND_BTN469, TRUE);
}

// Set up the find pane for a player search.
inline void CAOAStationDlg::InitFindPane(HWND hPane)
{
    Button_SetCheck(GetDlgItem(hPane, IDC_ST_FIND_PLAYERS), TRUE);
    Button_SetCheck(GetDlgItem(hPane, IDC_ST_FIND_SQUADS), FALSE);
    EnableInviteButton(hPane);
    m_hSearchListWnd = GetDlgItem(hPane, IDC_ST_FIND_LIST);
#line 3280
    AOA_ASSERT(m_hSearchListWnd);
    LVCOLUMN sCol;
    sCol.mask = LVCF_TEXT | LVCF_WIDTH;
    sCol.pszText = "Player";
    sCol.cx = 150;
    ListView_InsertColumn(m_hSearchListWnd, 0, &sCol);
}

// Show the members of the squad selected in the find pane.
inline void CAOAStationDlg::ShowFoundSquad()
{
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iSel = ListView_GetSelectionMark(m_hSearchListWnd);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iSel;
    sItem.iSubItem = 0;
    ListView_GetItem(m_hSearchListWnd, &sItem);
    if (sItem.lParam != -1)
        FillSquadMembers(sItem.lParam);
}

// The find pane: search for players or squads and act on the one selected.
// FUNCTION: 0x45d5a0 ?FindPaneDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK FindPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        if (g_pAOAStationDlg)
            g_pAOAStationDlg->InitFindPane(hDlg);
        break;
    case WM_COMMAND:
        switch (wId)
        {
        case IDC_ST_FIND_EDIT:
            // Enter in the edit box: keep the first line and press the search button
            if (wNotify == EN_CHANGE)
            {
                if (SendDlgItemMessage(hDlg, wId, EM_GETLINECOUNT, 0, 0) > 1)
                {
                    char acLine[0x20];
                    int iLength = SendDlgItemMessage(hDlg, wId, EM_LINELENGTH, 0, 0);
                    SendDlgItemMessage(hDlg, wId, EM_GETLINE, 0, (LPARAM)acLine);
                    acLine[iLength] = 0;
                    SendDlgItemMessage(hDlg, wId, EM_SETSEL, 0, -1);
                    SendDlgItemMessage(hDlg, wId, EM_REPLACESEL, 0, (LPARAM)acLine);
                    SendDlgItemMessage(hDlg, IDC_ST_FIND_GO, BM_CLICK, 0, 0);
                }
            }
            break;
        case IDC_ST_FIND_BTN469:
            if (wNotify == BN_CLICKED)
            {
                CAOAStationDlg* pDlg = g_pAOAStationDlg;
                g_pGame->GetListenerList()->AddListener(pDlg);
                g_pClientComm->AddChatListener(pDlg);
                g_pAOAStationDlg->InviteFoundPlayer();
            }
            break;
        case IDC_ST_FIND_BTN46A:
            if (wNotify == BN_CLICKED)
            {
                g_pAOAStationDlg->JoinFoundSquad();
            }
            break;
        case IDC_ST_FIND_BTN46B:
            if (wNotify == BN_CLICKED)
            {
                g_pAOAStationDlg->ShowFoundSquad();
            }
            break;
        case IDC_ST_FIND_GO:
            if (wNotify == BN_CLICKED)
            {
                if (Button_GetCheck(GetDlgItem(hDlg, IDC_ST_FIND_SQUADS)) == BST_CHECKED)
                    g_pAOAStationDlg->FindSquadByName();
                else
                    g_pAOAStationDlg->FindPlayerByName();
            }
            break;
        case IDC_ST_FIND_PLAYERS:
            GetDlgItem(hDlg, IDC_ST_FIND_LIST);
            SendDlgItemMessage(hDlg, IDC_ST_FIND_LIST, LVM_DELETEALLITEMS, 0, 0);
            g_pAOAStationDlg->EnableInviteButton(hDlg);
            g_pAOAStationDlg->ShowFindPane();
            break;
        case IDC_ST_FIND_SQUADS:
            GetDlgItem(hDlg, IDC_ST_FIND_LIST);
            SendDlgItemMessage(hDlg, IDC_ST_FIND_LIST, LVM_DELETEALLITEMS, 0, 0);
            EnableControl(hDlg, IDC_ST_FIND_BTN469, FALSE);
            EnableControl(hDlg, IDC_ST_FIND_BTN46B, TRUE);
            EnableControl(hDlg, IDC_ST_FIND_BTN46A, TRUE);
            g_pAOAStationDlg->ShowFindPane();
            break;
        case 0x46c:      // nothing to do; seven entries like these make a plain jump table
            return FALSE;
        case 0x470:
            return FALSE;
        case 0x471:
            return FALSE;
        case 0x472:
            return FALSE;
        case 0x473:
            return FALSE;
        case 0x474:
            return FALSE;
        case 0x475:
            return FALSE;
        }
        break;
    }
    return FALSE;
}

// FUNCTION: 0x45c5f0
void CAOAStationDlg::InitRosterPane(HWND hPane)
{
    m_hFont = CreateSolidBrush(RGB(0, 0, 0x32));
    RECT rc;
    GetWindowRect(GetDlgItem(m_hWnd28, IDC_ST_ROSTER_ANCHOR), &rc);
    POINT ptTopLeft = { rc.left, rc.top };
    POINT ptBottomRight = { rc.right, rc.bottom };
    ScreenToClient(m_hWnd28, &ptTopLeft);
    ScreenToClient(m_hWnd28, &ptBottomRight);
    MoveWindow(hPane, ptTopLeft.x, ptTopLeft.y,
               ptBottomRight.x - ptTopLeft.x, ptBottomRight.y - ptTopLeft.y, TRUE);
    ShowWindow(hPane, SW_SHOW);
    m_hRosterListWnd = GetDlgItem(hPane, IDC_ST_ROSTER_LIST);
#line 2906
    AOA_ASSERT(m_hRosterListWnd);
    LVCOLUMN sCol;
    sCol.mask = LVCF_TEXT | LVCF_WIDTH;
    sCol.pszText = "Handle";
    sCol.cx = 100;
    ::SendMessage(m_hRosterListWnd, LVM_INSERTCOLUMN, 0, (LPARAM)&sCol);
    m_pPlayer = g_pGame->m_acSelf[0].m_pPlayer;
    if (m_pPlayer->m_dwFlags & 0x10)
        CheckDlgButton(hPane, IDC_ST_ROSTER_CHECK, BST_CHECKED);
}

// Lists the members of a squad in the roster pane; squad 0 empties it.
// FUNCTION: 0x45c720 ?FillSquadMembers@CAOAStationDlg@@QAEXK@Z
void CAOAStationDlg::FillSquadMembers(DWORD dwSquad)
{
    CVarArray<DWORD> cMembers(true);
    ListView_DeleteAllItems(m_hRosterListWnd);
    if (dwSquad)
    {
        SSquadData* pSquad = g_pGame->GetListenerList()->FindSquadById(dwSquad);
        if (pSquad)
        {
            CStr cSquad(pSquad->m_cName);
            SetDlgItemText(m_hWnd24, IDC_ST_SQUAD_NAME, cSquad);
            cMembers = g_pGame->GetListenerList()->FindSquadById(dwSquad)->GetMembers();
            if (m_pPlayer->m_dwFlags & 4)
            {
                HWND hCtl = GetDlgItem(m_hWnd24, IDC_ST_ROSTER_BTN444);
                EnableWindow(hCtl, TRUE);
                hCtl = GetDlgItem(m_hWnd24, IDC_ST_ROSTER_BTN445);
                EnableWindow(hCtl, TRUE);
                hCtl = GetDlgItem(m_hWnd24, IDC_ST_ROSTER_CHECK);
                EnableWindow(hCtl, TRUE);
                ShowWindow(hCtl, SW_SHOW);
            }
            else
            {
                HWND hCtl = GetDlgItem(m_hWnd24, IDC_ST_ROSTER_BTN444);
                EnableWindow(hCtl, FALSE);
                hCtl = GetDlgItem(m_hWnd24, IDC_ST_ROSTER_BTN445);
                EnableWindow(hCtl, FALSE);
                hCtl = GetDlgItem(m_hWnd24, IDC_ST_ROSTER_CHECK);
                EnableWindow(hCtl, FALSE);
                ShowWindow(hCtl, SW_HIDE);
            }
            for (unsigned int i = 0; i < cMembers.m_uCount; i++)
            {
                SNotifyKey cKey;
                if (g_pClientComm->GetSquadMgr()->Fetch((SNotifyRecord*)&cKey, cMembers.m_pacList[i]))
                {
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
                }
                else
                {
                    g_pClientComm->SendRequestNotifyDetails(cMembers.m_pacList[i]);
                    g_cLog.Printf("CAOAStationDlg::ShowRosterWindow Did not find [%d]> %ld, requesting",
                                  i, cMembers.m_pacList[i]);
                }
            }
        }
    }
    else
    {
        SetDlgItemText(m_hWnd24, IDC_ST_SQUAD_NAME, "No Active Squad");
        HWND hCtl = GetDlgItem(m_hWnd24, IDC_ST_ROSTER_BTN444);
        EnableWindow(hCtl, FALSE);
        hCtl = GetDlgItem(m_hWnd24, IDC_ST_ROSTER_BTN445);
        EnableWindow(hCtl, FALSE);
        hCtl = GetDlgItem(m_hWnd24, IDC_ST_ROSTER_CHECK);
        EnableWindow(hCtl, FALSE);
        ShowWindow(hCtl, SW_HIDE);
    }
}

// Squad pane, roster page (placeholder name). The check box 0x453 adds or
// removes the own squad from a squad-manager list; which list is not known.
// Near miss (37 bytes): the original keeps the WM_INITDIALOG path free of the
// esi save and puts the shared return before it; the source shape for that
// is not found yet.
// FUNCTION: 0x45ca80
BOOL CALLBACK RosterPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        if (g_pAOAStationDlg)
            g_pAOAStationDlg->InitRosterPane(hDlg);
        return FALSE;
    case WM_COMMAND:
        switch (wId)
        {
        case IDC_ST_ROSTER_BTN444:
            if (wNotify == BN_CLICKED)
            {
                g_pAOAStationDlg->OnRosterBtn444();
            }
            break;
        case IDC_ST_ROSTER_BTN445:
            if (wNotify == BN_CLICKED)
            {
                g_pAOAStationDlg->OnRosterBtn445();
            }
            break;
        case IDC_ST_RADIO2:
            if (wNotify == BN_CLICKED)
            {
                g_pAOAStationDlg->FillSquadMembers(g_pGame->m_acSelf[0].GetPlayer()->m_dwUnk38);
            }
            break;
        case IDC_ST_ROSTER_CHECK:
            if (IsDlgButtonChecked(hDlg, wId) == BST_CHECKED)
            {
                if (g_pGame->GetListenerList()->FindSquadById(g_pGame->m_acSelf[0].GetPlayer()->m_dwUnk38))
                {
                    g_pGame->GetListenerList()->RemovePlayerB(
                        g_pGame->GetListenerList()->FindSquadById(g_pGame->m_acSelf[0].GetPlayer()->m_dwUnk38)->m_cName.Str());
                }
            }
            else
            {
                if (g_pGame->GetListenerList()->FindSquadById(g_pGame->m_acSelf[0].GetPlayer()->m_dwUnk38))
                {
                    g_pGame->GetListenerList()->RemovePlayerC(
                        g_pGame->GetListenerList()->FindSquadById(g_pGame->m_acSelf[0].GetPlayer()->m_dwUnk38)->m_cName.Str());
                }
            }
            break;
        }
        break;
    }
    return FALSE;
}

// FUNCTION: 0x45bae0
void CAOAStationDlg::InitMOTDPane(HWND hPane)
{
    m_pPlayer = g_pGame->m_acSelf[0].m_pPlayer;
    m_hMOTDListWnd = GetDlgItem(hPane, IDC_ST_MOTD_LIST);
#line 2558
    AOA_ASSERT(m_hMOTDListWnd);
    LVCOLUMN sCol;
    sCol.mask = LVCF_TEXT | LVCF_WIDTH;
    sCol.pszText = "Message";
    sCol.cx = 400;
    ::SendMessage(m_hMOTDListWnd, LVM_INSERTCOLUMN, 0, (LPARAM)&sCol);
    m_ahSquadCombo[0] = GetDlgItem(hPane, IDC_ST_DIALOG_8A);
    if (m_pPlayer->m_dwFlags & 8)
        CheckDlgButton(hPane, IDC_ST_MOTD_CHECK, BST_CHECKED);
}

// FUNCTION: 0x45d9c0
BOOL CALLBACK SquadNullDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    return FALSE;
}

// FUNCTION: 0x45d9d0
void CAOAStationDlg::OnSquadDlgDone()
{
    EnableWindow(m_hWnd30, TRUE);
    EndDialog(m_hWnd30, 1);
    ShowSquadMgr();
}

// FUNCTION: 0x45da00
void CAOAStationDlg::OnAlreadyLeader()
{
    MessageBox(NULL, "You're already the leader of a squad.  You must Retire your current squad, or transfer leadership of your squad before you can create a new one.", "Squad Manager", MB_ICONINFORMATION);
    EnableWindow(m_hWnd30, TRUE);
}

// FUNCTION: 0x45da30
void CAOAStationDlg::OnSquadNameTaken()
{
    MessageBox(NULL, "That squad name exists.  Please choose another name.", "System", MB_ICONINFORMATION);
    EnableWindow(m_hWnd30, TRUE);
}

// FUNCTION: 0x45da60
void CAOAStationDlg::ShowSquadNameDlg()
{
    ShowWindow(m_hWnd30, SW_SHOW);
    HWND hEdit = GetDlgItem(m_hWnd30, 0x473);
    ::SendMessage(hEdit, EM_LIMITTEXT, 0x20, 0);
    SetFocus(hEdit);
}

// The note dialog: writes a note to a squad member (placeholder name).
// Near-miss: the original repeats the epilogue at each return.
// FUNCTION: 0x45daa0
BOOL CALLBACK SquadNoteDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        SetDlgItemText(hDlg, IDC_NOTE_TO, g_cLoginInfo.m_cName.Str());
        return FALSE;
    case WM_COMMAND:
        switch (wId)
        {
        case IDOK:
        {
            EnableWindow(hDlg, FALSE);
            CStr cText(0x80, CStr::RAW_BUFFER);
            GetDlgItemText(hDlg, IDC_NOTE_TEXT, cText.m_pcStr, 0x1f);
            cText.UpdateLength();
            CAOAStationDlg* pDlg = g_pAOAStationDlg;
            g_pGame->GetListenerList()->AddListener(pDlg);
            g_pClientComm->AddChatListener(pDlg);
            g_pGame->GetListenerList()->SendSquadNote(g_cLoginInfo.m_cName.Str(), cText.Str(), " ");
            break;
        }
        case IDCANCEL:
            EndDialog(hDlg, 0);
            return FALSE;
        case IDC_NOTE_TEXT:
            if (wNotify == EN_CHANGE)
            {
                // Enter presses the OK button.
                if (SendDlgItemMessage(hDlg, IDC_NOTE_TEXT, EM_GETLINECOUNT, 0, 0) > 1)
                {
                    char acLine[32];
                    int iLength = SendDlgItemMessage(hDlg, IDC_NOTE_TEXT, EM_LINELENGTH, 0, 0);
                    SendDlgItemMessage(hDlg, IDC_NOTE_TEXT, EM_GETLINE, 0, (LPARAM)acLine);
                    acLine[iLength] = 0;
                    SendDlgItemMessage(hDlg, IDC_NOTE_TEXT, EM_SETSEL, 0, -1);
                    SendDlgItemMessage(hDlg, IDC_NOTE_TEXT, EM_REPLACESEL, 0, (LPARAM)acLine);
                    SendDlgItemMessage(hDlg, IDOK, BM_CLICK, 0, 0);
                    return FALSE;
                }
            }
            break;
        }
        break;
    }
    return FALSE;
}

// FUNCTION: 0x45dcf0
void CAOAStationDlg::UpdateSquadButtons()
{
    ::SendMessage(m_hMOTDListWnd, LVM_DELETEALLITEMS, 0, 0);
    m_cEntries = g_pGame->GetListenerList()->GetRequestList();
    for (unsigned int i = 0; i < m_cEntries.m_uCount; i++)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = m_cEntries.m_pacList[i].m_dwUnk24;
        CStr cText;
        cText = m_cEntries.m_pacList[i].m_cStr0;
        sItem.pszText = cText.m_pcStr;
        ::SendMessage(m_hMOTDListWnd, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(m_hMOTDListWnd, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: 0x45de60
void CAOAStationDlg::AcceptRequest()
{
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iSel = ::SendMessage(m_hMOTDListWnd, LVM_GETSELECTIONMARK, 0, 0);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iSel;
    sItem.iSubItem = 0;
    ::SendMessage(m_hMOTDListWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    DWORD dwId = sItem.lParam;
    for (unsigned int i = 0; i < m_cEntries.m_uCount; i++)
    {
        if (m_cEntries.m_pacList[i].m_dwUnk24 == dwId)
        {
            switch (m_cEntries.m_pacList[i].m_dwUnk28)
            {
            case REQUEST_NOTE:
                g_pGame->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_dwUnk24);
                break;
            case REQUEST_INVITATION:
                g_pGame->GetListenerList()->AddListener(this);
                g_pClientComm->AddChatListener(this);
                g_pGame->GetListenerList()->AcceptInvitation(g_pGame->m_acSelf[0].m_szName, m_cEntries.m_pacList[i].GetFrom());
                g_pGame->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_dwUnk24);
                ShowSquadMgr();
                break;
            case REQUEST_SOLICITATION:
                g_pGame->GetListenerList()->AddListener(this);
                g_pClientComm->AddChatListener(this);
                g_pGame->GetListenerList()->AcceptInvitationB(m_cEntries.m_pacList[i].GetFrom(), m_cEntries.m_pacList[i].GetSquad());
                g_pGame->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_dwUnk24);
                break;
            }
        }
    }
    UpdateSquadButtons();
}

// FUNCTION: 0x45e000
void CAOAStationDlg::DenyRequest()
{
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iSel = ::SendMessage(m_hMOTDListWnd, LVM_GETSELECTIONMARK, 0, 0);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iSel;
    sItem.iSubItem = 0;
    ::SendMessage(m_hMOTDListWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    DWORD dwId = sItem.lParam;
    for (unsigned int i = 0; i < m_cEntries.m_uCount; i++)
    {
        if (m_cEntries.m_pacList[i].m_dwUnk24 == dwId)
        {
            switch (m_cEntries.m_pacList[i].m_dwUnk28)
            {
            case REQUEST_NOTE:
                g_pGame->GetListenerList()->AddListener(this);
                g_pClientComm->AddChatListener(this);
                g_pGame->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_dwUnk24);
                break;
            case REQUEST_INVITATION:
                g_pGame->GetListenerList()->AddListener(this);
                g_pClientComm->AddChatListener(this);
                g_pGame->GetListenerList()->DenyAllInvites(g_pGame->m_acSelf[0].m_szName, m_cEntries.m_pacList[i].GetFrom());
                g_pGame->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_dwUnk24);
                break;
            case REQUEST_SOLICITATION:
                g_pGame->GetListenerList()->AddListener(this);
                g_pClientComm->AddChatListener(this);
                g_pGame->GetListenerList()->DenySolicitation(m_cEntries.m_pacList[i].GetFrom(), m_cEntries.m_pacList[i].GetSquad());
                g_pGame->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_dwUnk24);
                break;
            }
        }
    }
    UpdateSquadButtons();
}

// FUNCTION: 0x45e1c0 ?DeleteRequests@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::DeleteRequests()
{
    CVarArray<DWORD> cIds(true);
    int iItem = 0;
    if ((::SendMessage(m_hMOTDListWnd, LVM_GETITEMSTATE, 0, LVIS_SELECTED) & LVIS_SELECTED) == 0)
        iItem = ::SendMessage(m_hMOTDListWnd, LVM_GETNEXTITEM, 0, LVNI_SELECTED);
    while (iItem != -1)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = iItem;
        sItem.iSubItem = 0;
        ::SendMessage(m_hMOTDListWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
        cIds.Add(sItem.lParam);
        iItem = ::SendMessage(m_hMOTDListWnd, LVM_GETNEXTITEM, iItem, LVNI_SELECTED);
    }
    for (unsigned int i = 0; i < cIds.GetCount(); i++)
    {
        for (unsigned int j = 0; j < m_cEntries.m_uCount; j++)
        {
            if (m_cEntries.m_pacList[j].m_dwUnk24 == cIds[i])
                g_pGame->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[j].m_dwUnk24);
        }
    }
    UpdateSquadButtons();
}

// The own player's statistics, name and value in two columns.
// FUNCTION: 0x45e310
void CAOAStationDlg::InitUserInfo(HWND hDlg)
{
    SetDlgItemText(hDlg, IDC_INFO_HANDLE, m_pPlayer->m_szName);
    if (!g_pGame->m_acSelf[0].IsChatEnabled())
    {
        HWND hItem = GetDlgItem(hDlg, IDC_ST_CHANGE_PASSWORD);
        EnableWindow(hItem, FALSE);
    }
    HWND hList = GetDlgItem(hDlg, IDC_INFO_LIST);
    LVCOLUMN sColumn;
    sColumn.mask = LVCF_WIDTH | LVCF_TEXT;
    sColumn.iSubItem = 0;
    sColumn.pszText = "Statistic";
    sColumn.cx = 0x98;
    ::SendMessage(hList, LVM_INSERTCOLUMN, 0, (LPARAM)&sColumn);
    sColumn.iSubItem = 1;
    sColumn.pszText = "Value";
    ::SendMessage(hList, LVM_INSERTCOLUMN, 1, (LPARAM)&sColumn);

    CVarArray<CStr> cNames;
    CVarArray<CStr> cValues;
    char acValue[20];
    cNames.Add("Score");
    cNames.Add("Rating");
    cNames.Add("Kills");
    cNames.Add("Deaths");
    cNames.Add("Shots Fired");
    cNames.Add("Shots Connected");
    cNames.Add("Shot Percentage");
    cNames.Add("Hours Played");
    itoa(m_pPlayer->GetScore(), acValue, 10);
    cValues.Add(acValue);
    int iRating = (int)m_pPlayer->GetRating();
    itoa(iRating, acValue, 10);
    cValues.Add(acValue);
    itoa(m_pPlayer->GetKills(), acValue, 10);
    cValues.Add(acValue);
    itoa(m_pPlayer->GetDeaths(), acValue, 10);
    cValues.Add(acValue);
    itoa(m_pPlayer->GetShotsFired(), acValue, 10);
    cValues.Add(acValue);
    itoa(m_pPlayer->GetShotsHit(), acValue, 10);
    cValues.Add(acValue);
    int iAccuracy = m_pPlayer->m_dwUnk3c ? (int)m_pPlayer->m_dwUnk40 / ((int)m_pPlayer->m_dwUnk3c / 100) : 0;
    itoa(iAccuracy, acValue, 10);
    cValues.Add(acValue);
    int iHours = m_pPlayer->m_dwSecondsPlayed / 3600;
    itoa(iHours, acValue, 10);
    cValues.Add(acValue);

    for (unsigned int i = 0; i < cNames.m_uCount; i++)
    {
        LVITEM sName;
        memset(&sName, 0, sizeof(sName));
        sName.mask = LVIF_TEXT;
        sName.iItem = i;
        sName.iSubItem = 0;
        CStr cText(cNames.m_pacList[i]);
        sName.pszText = cText.m_pcStr;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sName);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sName);
        LVITEM sValue;
        memset(&sValue, 0, sizeof(sValue));
        sValue.mask = LVIF_TEXT;
        sValue.iItem = i;
        sValue.iSubItem = 1;
        cText = cValues.m_pacList[i];
        sValue.pszText = cText.m_pcStr;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sValue);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sValue);
    }
}

// FUNCTION: 0x45eaf0
void CAOAStationDlg::OnPasswordChanged()
{
    if (g_pClientComm->m_bPasswordChanged)
        MessageBox(NULL, "Your password has been changed.", "Success", MB_OK);
    else
        MessageBox(NULL, "Your password was not changed.", "Failure", MB_OK);
}

// The user info dialog (placeholder name).
// Near-miss: the original does not share the last two CStr destructors of the two exits.
// FUNCTION: 0x45eb30 ?UserInfoDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK UserInfoDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        g_pAOAStationDlg->InitUserInfo(hDlg);
        break;
    case WM_CLOSE:
        return FALSE;
    case WM_COMMAND:
        switch (wId)
        {
        case IDC_ST_COMMIT:
            if (wNotify == BN_CLICKED)
            {
                CStr cOld(0x80);
                GetDlgItemText(hDlg, IDC_ST_OLD_PASSWORD, cOld.GetBuffer(), 0x1f);
                cOld.UpdateLength();
                CStr cNew(0x80);
                GetDlgItemText(hDlg, IDC_ST_NEW_PASSWORD, cNew.GetBuffer(), 0x1f);
                cNew.UpdateLength();
                CStr cConfirm(0x80);
                GetDlgItemText(hDlg, IDC_ST_CONFIRM_PASSWORD, cConfirm.GetBuffer(), 0x1f);
                cConfirm.UpdateLength();
                if (strcmp(cNew.Str(), cConfirm.Str()) != 0)
                {
                    MessageBox(hDlg, "You seemed to have mistyped your new password.", "Try Again", MB_OK);
                    return FALSE;
                }
                g_pClientComm->ChangePassword(g_pGame->m_acSelf[0].GetPlayer()->m_dwId, cOld.GetBuffer(), cNew.GetBuffer());
                CAOAStationDlg* pDlg = g_pAOAStationDlg;
                g_pGame->GetListenerList()->AddListener(pDlg);
                g_pClientComm->AddChatListener(pDlg);
                HWND hItem = GetDlgItem(hDlg, IDC_ST_OLD_PASSWORD);
                EnableWindow(hItem, FALSE);
                hItem = GetDlgItem(hDlg, IDC_ST_NEW_PASSWORD);
                EnableWindow(hItem, FALSE);
                hItem = GetDlgItem(hDlg, IDC_ST_CONFIRM_PASSWORD);
                EnableWindow(hItem, FALSE);
                hItem = GetDlgItem(hDlg, IDC_ST_COMMIT);
                EnableWindow(hItem, FALSE);
            }
            break;
        case IDC_ST_CHANGE_PASSWORD:
            if (wNotify == BN_CLICKED)
            {
                HWND hItem = GetDlgItem(hDlg, IDC_ST_OLD_PASSWORD);
                EnableWindow(hItem, TRUE);
                hItem = GetDlgItem(hDlg, IDC_ST_NEW_PASSWORD);
                EnableWindow(hItem, TRUE);
                hItem = GetDlgItem(hDlg, IDC_ST_CONFIRM_PASSWORD);
                EnableWindow(hItem, TRUE);
                hItem = GetDlgItem(hDlg, IDC_ST_COMMIT);
                EnableWindow(hItem, TRUE);
            }
            break;
        default:
            return TRUE;
        }
        break;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hDlg, 1);
        break;
    }
    return FALSE;
}

// New chat text: append it to the message list in lines of 39 characters.
// FUNCTION: 0x45ee90 ?OnChatText@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnChatText()
{
    m_hMessageList = GetDlgItem(m_hWnd, IDC_ST_MESSAGE_LIST);
    char* pcText = g_pClientComm->GetChatText();
    char acLine[40] = "";
    int iLines = strlen(pcText) / 39 + 1;
    for (int i = 0; i < iLines; i++)
    {
        int iLength;
        if (i == iLines - 1)
            iLength = strlen(pcText) - (iLines - 1) * 39;
        else
            iLength = 39;
        for (int j = 0; j < iLength; j++)
            acLine[j] = pcText[i * 39 + j];
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT;
        sItem.iItem = ::SendMessage(m_hMessageList, LVM_GETITEMCOUNT, 0, 0);
        sItem.iSubItem = 0;
        sItem.pszText = acLine;
        ::SendMessage(m_hMessageList, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(m_hMessageList, LVM_SETITEM, 0, (LPARAM)&sItem);
        ::SendMessage(m_hMessageList, LVM_ENSUREVISIBLE, sItem.iItem, 0);
        memset(acLine, 0, 39);
    }
}

// Fill the handle combo and select the current handle when it is listed.
// FUNCTION: 0x45f000
void CAOAStationDlg::OnHandleList(char (*pacHandles)[0x20])
{
    char acSelect[52];
    HWND hCombo = GetDlgItem(m_hWnd, IDC_ST_HANDLE);
    ::SendMessage(hCombo, CB_RESETCONTENT, 0, 0);
    bool bFound = false;
    for (int i = 0; i < 10; i++)
    {
        if (pacHandles[i][0])
        {
            ::SendMessage(hCombo, CB_INSERTSTRING, 0, (LPARAM)pacHandles[i]);
            if (strcmp(pacHandles[i], g_pGame->m_acSelf[0].m_pPlayer->m_szName) == 0)
                bFound = true;
            strcpy(acSelect, pacHandles[i]);
        }
    }
    if (g_pGame->m_acSelf[0].m_pPlayer->m_szName[0] && bFound)
        strcpy(acSelect, g_pGame->m_acSelf[0].m_pPlayer->m_szName);
    ::SendMessage(hCombo, CB_SELECTSTRING, -1, (LPARAM)acSelect);
}

// FUNCTION: 0x45f150
void CAOAStationDlg::OnHandleMissing(const char* pcHandle, const char* pcPassword)
{
    char acText[256];
    sprintf(acText, "Handle \"%s\" does not exist, so you wish to have it created and attached to your account?", pcHandle);
    char* pcNewHandle = new char[100];
    char* pcNewPassword = new char[100];
    strcpy(pcNewHandle, pcHandle);
    strcpy(pcNewPassword, pcPassword);
    if (MessageBox(m_hWnd, acText, "Message", MB_OKCANCEL) == IDOK)
        g_pClientComm->UpdateAccount(pcNewHandle, pcNewPassword, 1);
    delete pcNewHandle;
    delete pcNewPassword;
}

// The more-options dialog (placeholder name). The gamma buttons are only
// looked for among the combo box's notifications, so they never work here.
// Near-miss: uMsg and wNotify sit in each other's registers (edx and ecx).
// FUNCTION: 0x45f220 ?OptionsDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK OptionsDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        CheckDlgButton(hDlg, IDC_OPT_GRAPHICS, g_cLoginInfo.IsGraphicsMode());
        CheckDlgButton(hDlg, IDC_ST_OPTION12, g_cLoginInfo.IsInvertY());
        CheckDlgButton(hDlg, IDC_OPT_FLAG5, g_cLoginInfo.IsFlag5());
        int iItem = SendDlgItemMessage(hDlg, IDC_ST_OPTION14, CB_ADDSTRING, 0, (LPARAM)"Max Speed Change");
        SendDlgItemMessage(hDlg, IDC_ST_OPTION14, CB_SETITEMDATA, iItem, 0);
        iItem = SendDlgItemMessage(hDlg, IDC_ST_OPTION14, CB_ADDSTRING, 0, (LPARAM)"Fighter Thrust");
        SendDlgItemMessage(hDlg, IDC_ST_OPTION14, CB_SETITEMDATA, iItem, 1);
        SendDlgItemMessage(hDlg, IDC_ST_OPTION14, CB_SETCURSEL, g_cLoginInfo.IsJoyThrottleTrim(), 0);
        float fGamma = g_cLoginInfo.m_f28;
        WORD wGamma;
        if (fGamma <= 0.418f)
            wGamma = IDC_ST_GAMMA_M2;
        else if (fGamma <= 0.468f)
            wGamma = IDC_ST_GAMMA_M1;
        else if (fGamma <= 0.5f)
            wGamma = IDC_ST_GAMMA_NORMAL;
        else if (fGamma <= 0.532f)
            wGamma = IDC_ST_GAMMA_P1;
        else
            wGamma = IDC_ST_GAMMA_P2;
        HWND hButton = GetDlgItem(hDlg, wGamma);
        ::SendMessage(hButton, BM_SETCHECK, BST_CHECKED, 0);
        SetFocus(GetDlgItem(hDlg, IDOK));
        return FALSE;
    }
    case WM_CLOSE:
        return FALSE;
    case WM_COMMAND:
        switch (wId)
        {
        case IDC_OPT_FLAG5:
        {
            bool bOn = IsDlgButtonChecked(hDlg, IDC_OPT_FLAG5) == 1;
            g_cLoginInfo.m_sFlags.m_bFlag5 = bOn;
            g_pScene->m_pcGfx->m_bUnk26e8 = bOn;
            return FALSE;
        }
        case IDC_OPT_GRAPHICS:
        {
            bool bOn = IsDlgButtonChecked(hDlg, IDC_OPT_GRAPHICS) == 1;
            g_cLoginInfo.m_sFlags.m_bGraphicsMode = bOn;
            return FALSE;
        }
        case IDOK:
            if (wNotify == BN_CLICKED)
            {
                EndDialog(hDlg, 1);
                return FALSE;
            }
            break;
        case IDC_ST_OPTION12:
        {
            bool bOn = IsDlgButtonChecked(hDlg, IDC_ST_OPTION12) == 1;
            g_cLoginInfo.m_sFlags.m_bFlag12 = bOn;
            return FALSE;
        }
        case IDC_ST_RESET_HUD:
            if (wNotify == BN_CLICKED)
            {
                g_pGame->ResetHud();
                if (g_pAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Hud settings are Reset.");
                    return FALSE;
                }
            }
            break;
        case IDC_ST_OPTION14:
            switch (wNotify)
            {
            case IDC_ST_GAMMA_P1:
                g_cLoginInfo.m_f28 = 0.532f;
                if (g_pAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Increasing in-game gamma to PLUS1.");
                    return FALSE;
                }
                break;
            case IDC_ST_GAMMA_NORMAL:
                g_cLoginInfo.m_f28 = 0.5f;
                if (g_pAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Setting in-game gamma to NORMAL.");
                    return FALSE;
                }
                break;
            case CBN_SELCHANGE:
            {
                int iItem = SendDlgItemMessage(hDlg, IDC_ST_OPTION14, CB_GETCURSEL, 0, 0);
                bool bOn = SendDlgItemMessage(hDlg, IDC_ST_OPTION14, CB_GETITEMDATA, iItem, 0) == 1;
                g_cLoginInfo.m_sFlags.m_bFlag14 = bOn;
                return FALSE;
            }
            case IDC_ST_GAMMA_P2:
                g_cLoginInfo.m_f28 = 0.552f;
                if (g_pAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Increasing in-game gamma to PLUS2.");
                    return FALSE;
                }
                break;
            case IDC_ST_GAMMA_M2:
                g_cLoginInfo.m_f28 = 0.418f;
                if (g_pAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Decreasing in-game gamma to NEG2.");
                    return FALSE;
                }
                break;
            case IDC_ST_GAMMA_M1:
                g_cLoginInfo.m_f28 = 0.468f;
                if (g_pAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pAOAStationDlg->m_hWnd, IDC_STATUS, "Decreasing in-game gamma to NEG1.");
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
        if (wParam == SC_CLOSE)
            EndDialog(hDlg, 1);
        break;
    }
    return FALSE;
}

// Asks for the new handle's password (placeholder name).
// Near-miss: one pop and xor swapped at one return.
// FUNCTION: 0x45f690
BOOL CALLBACK NewHandleDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    char acText[256];
    switch (uMsg)
    {
    case WM_INITDIALOG:
        SetDlgItemText(hDlg, IDC_ST_CHAT_EDIT, g_cDlgLogin.Str());
        return FALSE;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_ST_MESSAGES:
            EndDialog(hDlg, 0);
            return FALSE;
        case IDC_HANDLE_CREATE:
            GetDlgItemText(hDlg, IDC_ST_HANDLE, acText, 250);
            g_cDlgFirstName.Set(acText);
            GetDlgItemText(hDlg, IDC_ST_CONFIRM_PASSWORD, acText, 250);
            g_cDlgPassword.Set(acText);
            EndDialog(hDlg, 1);
            return FALSE;
        }
        return TRUE;
    case WM_DESTROY:
        return TRUE;
    }
    return FALSE;
}

    // FUNCTION: 0x45f7a0 ?FindNotify@CPlayerLoginInfo@@QAEHK_N@Z
int CPlayerLoginInfo::FindNotify(DWORD dwId, bool bAdd)
{
    int iIndex = -1;
    for (int i = 0; i < (int)m_cRecords8.m_uCount; i++)
    {
        if (m_cRecords8.m_pacList[i].m_dwA == dwId)
        {
            iIndex = i;
            break;
        }
    }
    if (bAdd && iIndex < 0)
    {
        iIndex = m_cRecords8.Add(1, NULL);
        m_cRecords8.m_pacList[iIndex].m_dwA = dwId;
    }
    return iIndex;
}

#define IDC_ACCOUNT_TEXT0   0x473
#define IDC_ACCOUNT_TEXT1   0x474
#define IDC_ACCOUNT_TEXT2   0x475
#define IDC_ACCOUNT_CPU     0x4f7
#define IDC_ACCOUNT_CHECK0  0x4f8
#define IDC_ACCOUNT_CHECK1  0x4f9
#define IDC_ACCOUNT_VIDEO   0x4fd
#define IDC_ACCOUNT_SEND    0x4a7

// Asks for the player's details and computer; fills g_sAccountInfo.
// FUNCTION: 0x45f8f0 ?OuterchangeDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK OuterchangeDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        SetFocus(GetDlgItem(hDlg, IDC_ACCOUNT_TEXT0));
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
        Button_SetCheck(GetDlgItem(hDlg, IDC_ACCOUNT_CHECK0), TRUE);
        return FALSE;
    }
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_ST_MESSAGES:
            EndDialog(hDlg, 0);
            return TRUE;
        case IDC_ACCOUNT_SEND:
            GetDlgItemText(hDlg, IDC_ACCOUNT_TEXT0, g_sAccountInfo.m_acText0, 0x40);
            GetDlgItemText(hDlg, IDC_ACCOUNT_TEXT1, g_sAccountInfo.m_acText1, 0x40);
            GetDlgItemText(hDlg, IDC_ACCOUNT_TEXT2, g_sAccountInfo.m_acText2, 0x40);
            g_sAccountInfo.m_bCheck0 = IsDlgButtonChecked(hDlg, IDC_ACCOUNT_CHECK0) == BST_CHECKED;
            g_sAccountInfo.m_bCheck1 = IsDlgButtonChecked(hDlg, IDC_ACCOUNT_CHECK1) == BST_CHECKED;
            GetDlgItemText(hDlg, IDC_ACCOUNT_CPU, g_sAccountInfo.m_acProcessor, 0x1f);
            GetDlgItemText(hDlg, IDC_ACCOUNT_VIDEO, g_sAccountInfo.m_acVideoCard, 0x1f);
            EndDialog(hDlg, 1);
            return TRUE;
        }
        return FALSE;
    case WM_DESTROY:
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: 0x45fb50 ?GetPlayerId@CAOAStationDlg@@QAEHXZ
int CAOAStationDlg::GetPlayerId()
{
    return g_pGame->m_acSelf[0].m_pPlayer->m_dwId;
}

// FUNCTION: 0x45fb70 ?GetSquadMgr@CAOAStationDlg@@QAEPAVCGameListenerList@@XZ
CGameListenerList* CAOAStationDlg::GetSquadMgr()
{
    return g_pGame->GetListenerList();
}

// FUNCTION: 0x45fb80 ?GetEligibleSquadList@CAOAStationDlg@@QAEPAKPAI@Z
DWORD* CAOAStationDlg::GetEligibleSquadList(unsigned int* puEntries)
{
    return g_pGame->m_acSelf[0].GetEligibleSquadList(puEntries);
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: 0x4db0a0 ?Add@?$CVarArray@USStationPair@@@@QAEIIPBUSStationPair@@@Z
// FUNCTION: 0x4c82e0 ??1?$CVarArray@USSquadListEntry@@@@QAE@XZ
// FUNCTION: 0x45fba0 ?Remove@?$CVarArray@USStationEntry@@@@QAEXJJ@Z
// FUNCTION: 0x4074c0 ?Add@?$CVarArray@USStationEntry@@@@QAEIIPBUSStationEntry@@@Z
// FUNCTION: 0x45fd20 ?Add@?$CVarArray@VCStr@@@@QAEIIPBVCStr@@@Z
// FUNCTION: 0x407730 ??0SStationEntry@@QAE@XZ
// FUNCTION: 0x4035c0 ??_ESSquadListEntry@@QAEPAXI@Z
