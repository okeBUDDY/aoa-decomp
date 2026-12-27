#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_StationDlg.cpp"
// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// The station (lobby) window logic: D:\dv\aoa\src\AoAClientCode\AoA_StationDlg.cpp.
#include "StdAfx.h"
#include "MyDialog.hpp"
#include "LoginDlg.h"
#include "AOAStationDlg.h"
#include "ClientComm.h"
#include "AoAGame.h"
#include "AoAClient.h"
#include "AoAScene.h"
#include "OuterchangeDlg.hpp"
#include "MotdDlg.hpp"
#include "PlayerLoginInfo.hpp"
#include "Dx7Api.hpp"
#include "Timer.hpp"
#include "AoAAssert.hpp"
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

extern CTimer* g_pcTime;        // 0x5e350c

// Dialog procedures of the squad window and its panes.
BOOL CALLBACK MOTDPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);      // 0x45bca0
BOOL CALLBACK RosterPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);    // 0x45ca80
BOOL CALLBACK FindPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);      // 0x45d5a0
BOOL CALLBACK SquadNullDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);     // 0x45d9c0
BOOL CALLBACK SquadNoteDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);     // 0x45daa0

static inline void EnableControl(HWND hDlg, int iId, BOOL bEnable)
{
    HWND hCtl = GetDlgItem(hDlg, iId);
    EnableWindow(hCtl, bEnable);
}

// GLOBAL: AOA_2_8_0 0x5e36e4
CAOAStationDlg* g_pcAOAStationDlg;

// Static init 0x457230 (constructor and atexit registration in one function,
// which needs /Ob2) and the atexit destructor 0x457250.
// SYNTHETIC: AOA_2_8_0 0x457230
// $E
// SYNTHETIC: AOA_2_8_0 0x457250
// $E
// GLOBAL: AOA_2_8_0 0x5e36f0
CAOAStationDlg g_cAOAStationDlg;

// From here on the original calls functions of this file that VC6 would expand
// by itself with /Ob2 (OnServerList 0x45b6f0, FindNotify 0x45f7a0).
#pragma auto_inline(off)

// FUNCTION: AOA_2_8_0 0x457260
// ?NextSortState@SStationPair@@QAEX_N@Z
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

#define SAFE_DELETE(p) { if (p) { delete (p); (p) = NULL; } }

inline void ClearPoint(POINT& rpt)
{
    rpt.x = 0;
    rpt.y = 0;
}

inline void ClearSize(SIZE& rsize)
{
    rsize.cx = 0;
    rsize.cy = 0;
}

// FUNCTION: AOA_2_8_0 0x4572a0
// ??0CAOAStationDlg@@QAE@XZ
CAOAStationDlg::CAOAStationDlg()
{
    m_hSkinLib = NULL;
    m_pcTextWnd = new CRichTextWnd;
    m_pcOuterchangeDlg = new COuterchangeDlg;
    m_pcMotdDlg = new CMotdDlg;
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
    ClearSize(m_sizeInit);
    ClearPoint(m_ptAnchor1);
    ClearPoint(m_ptMessages);
    ClearPoint(m_ptChatEdit);
    ClearPoint(m_ptChatEditPos);
    ClearPoint(m_ptAnchor2);
    ClearPoint(m_ptList1);
    ClearSize(m_sizeSkin);
    m_iChatEditHeight = 0;
    m_iList1Height = 0;
    m_iListMode = 1;
    m_cPairs.SetSize(4);
    m_cPairs.Fill(0);
    m_iServer = -1;
    m_bSquadMgrActive = false;
    g_pcAOAStationDlg = this;
}

// FUNCTION: AOA_2_8_0 0x4574b0
// ??1CAOAStationDlg@@QAE@XZ
CAOAStationDlg::~CAOAStationDlg()
{
    if (g_pcComm != NULL && g_pcComm->m_pSquadMgr != NULL)
        g_pcComm->GetSquadMgr()->RemoveListener(this);
    if (g_pcWorld != NULL && g_pcWorld->GetListenerList() != NULL)
        g_pcWorld->GetListenerList()->RemoveListener(this);
    SAFE_DELETE(m_pcTextWnd);
    SAFE_DELETE(m_pcOuterchangeDlg);
    SAFE_DELETE(m_pcMotdDlg);
    DestroyWindows();
}

// FUNCTION: AOA_2_8_0 0x457610
// ?DestroyWindows@CAOAStationDlg@@QAEXXZ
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

// FUNCTION: AOA_2_8_0 0x457680
// ?SetSquadMgrActive@CAOAStationDlg@@QAEX_N@Z
void CAOAStationDlg::SetSquadMgrActive(bool bActive)
{
    EnableWindow(GetDlgItem(m_hWnd, IDC_BTN_SQUADMGR), bActive);
    m_bSquadMgrActive = bActive;
    g_cLog.Printf("CAOAStationDlg::SetSquadMgrActive Setting IDC_BTN_SQUADMGR [%s]",
                  bActive ? "TRUE" : "FALSE");
}

// FUNCTION: AOA_2_8_0 0x4576e0
// ?Shutdown@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::Shutdown()
{
    if (g_pcComm != NULL)
    {
        if (g_pcComm->m_pSquadMgr != NULL)
            g_pcComm->GetSquadMgr()->RemoveListener(this);
        if (g_pcComm != NULL)
            g_pcComm->RemoveListener(this);
    }
    if (m_pcTextWnd != NULL)
        m_pcTextWnd->Destroy();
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

// FUNCTION: AOA_2_8_0 0x457770
// ?Activate@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::Activate()
{
    m_bInArena = false;
    if (m_hWnd != NULL)
        ShowWindow(m_hWnd, SW_SHOW);
    if (g_pcComm != NULL)
        g_pcComm->AddListener(this);
}

// FUNCTION: AOA_2_8_0 0x4577b0
// ?Show@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::Show()
{
    if (m_hWnd != NULL)
        ShowWindow(m_hWnd, SW_SHOW);
}

// FUNCTION: AOA_2_8_0 0x4577d0
// ?OnStationText@CAOAStationDlg@@UAEXPAUSStationText@@PAVCGamePlayer@@@Z
void CAOAStationDlg::OnStationText(SStationText* pMsg, CGamePlayer* pcFrom)
{
    if (m_pcTextWnd != NULL && pMsg->m_sValid != 0 && pMsg->m_iType == 3)
    {
        char* pcText = pMsg->m_acText;
        pcText[MAX_STATION_TEXT] = '\0';
        m_pcTextWnd->AddText(pcText, 0, 0);
    }
}

/////////////////////////////////////////////////////////////////////////////
// StationDlgProc

// Station dialog controls used only here (IDD 0x80; see StationDlg.cpp).
#define IDC_ST_HANDLE_LIST      0x3e8
#define IDC_ST_SHOW_SELECTED    0x427
#define IDC_ST_SHOW_STATION     0x428
#define IDC_ST_SHOW_ALL         0x42a
#define IDC_ST_PLAYER_LIST      0x42b
#define IDC_ST_SHOW_SQUAD       0x42c
#define IDC_ST_SERVER_LIST      0x441
#define IDC_ST_SQUADMGR         0x464
#define IDC_ST_FIND_COLUMN      0x477
#define IDC_ST_TEXT_ANCHOR      0x436   // where the text window sits
#define IDD_ST_ROSTER_PANE      0x85    // panes of the squad window
#define IDD_ST_NULL_PANE        0x86
#define IDD_ST_FIND_PANE        0x87
#define IDD_ST_NOTE_PANE        0x88
#define IDD_ST_MOTD_PANE        0xbb
#define IDB_ST_HANDLES          0x81    // loaded and freed again, unused

#line 1857
// FUNCTION: AOA_2_8_0 0x457810
// ?InitControls@CAOAStationDlg@@QAEXPAUHWND__@@@Z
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
    m_pcTextWnd->Create(m_hWnd);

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
    m_pcTextWnd->Move(ptTopLeft.x, ptTopLeft.y,
                     ptBottomRight.x - ptTopLeft.x, ptBottomRight.y - ptTopLeft.y);
    m_pcTextWnd->AddText("Welcome to Ace of Angels.\n", 0, 0);
    m_pcTextWnd->AddText("Click here for the updated ", 0, 0);
    m_pcTextWnd->AddLink("Game Manual.\n");

    if (g_pcComm)
        g_pcComm->AddListener(this);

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
        CSquadMgr* pMgr = g_pcComm->m_pSquadMgr;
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
    CSquadMgr* pArenas = g_pcComm->m_pSquadMgr;
    for (SArenaInfo* pcArena = pArenas->NextArena(true); pcArena; pcArena = pArenas->NextArena(false))
        OnArenaUpdate(pcArena, true);

    Button_SetCheck(GetDlgItem(m_hWnd, IDC_ST_SHOW_STATION), BST_UNCHECKED);
    Button_SetCheck(GetDlgItem(m_hWnd, IDC_ST_SHOW_ALL), BST_UNCHECKED);
    Button_SetCheck(GetDlgItem(m_hWnd, IDC_ST_SHOW_SELECTED), BST_UNCHECKED);
    Button_SetCheck(GetDlgItem(m_hWnd, IDC_ST_SHOW_SQUAD), BST_UNCHECKED);
    m_iListMode = 2;
    // FillListFromSquadMgr, written out as in SetListMode.
    if (m_hWnd && m_hNotifyListWnd && g_pcComm)
    {
        CSquadMgr* pMgr = g_pcComm->m_pSquadMgr;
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

    m_pPlayer = g_pcWorld->m_acSelf[0].m_pPlayer;
    m_ahSquadCombo[1] = GetDlgItem(m_hWnd, IDC_ST_SERVER_LIST);
    g_pcWorld->GetListenerList()->AddListener(this);
    g_pcComm->AddChatListener(this);
    FillSquadCombo(m_ahSquadCombo[1]);
    EnableWindow(GetDlgItem(m_hWnd, IDC_ST_SQUADMGR), m_bSquadMgrActive);
    EnableWindow(m_hWnd, TRUE);
    g_cLog.Printf("(LoginTrace) initializing station dialog..End");
}

// Store the display device and mode picked in the station window, then free
// the game's lobby resources.
inline void CAOAStationDlg::StoreDisplay()
{
    char acText[256];

    if (m_hWnd != NULL)
    {
        GetDlgItemText(m_hWnd, IDC_DEVICE, acText, 255);
        g_cLoginInfo.m_cDevice.Set(acText);
        GetDlgItemText(m_hWnd, IDC_MODE, acText, 255);
        g_cLoginInfo.m_cResolution.Set(acText);
        g_pcWorld->FreeResources();
        g_pcScene->SaveLoginInfo();
    }
}

// FUNCTION: AOA_2_8_0 0x457e00
// ?Close@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::Close()
{
    StoreDisplay();
}
#define IDC_ST_OPTION4          0x3fa
#define IDC_ST_OPTION10         0x3fc
#define IDC_ST_SOUND            0x3ff
#define IDC_ST_OPTION3          0x400
#define IDC_ST_GAMMA_NORMAL     0x41f
#define IDC_ST_GAMMA_P1         0x420
#define IDC_ST_GAMMA_P2         0x421
#define IDC_ST_GAMMA_M1         0x422
#define IDC_ST_GAMMA_M2         0x423
#define IDC_ST_OPTION12         0x48a
#define IDC_ST_OPTION14         0x48c
#define IDC_OPT_FLAG5           0x3fb

// Sorts the player list by the column of the SStationPair (name, server,
// squad, last column); a negative result keeps lParam1 above lParam2.
// FUNCTION: AOA_2_8_0 0x457e80
// ?FillDisplayCombos@CAOAStationDlg@@QAEXXZ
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
        CAoAGfx* pcGfx = g_pcScene->m_pcGfx;
        if (pcGfx)
        {
            pcGfx->InitDevice(g_hMain, iDevice, 1);
            pcGfx->EnumModes();
            CStr cMode(g_pcWorld->m_pPrefs->m_acMode);
            pcGfx->FillModeCombo(hMode, &cMode);
        }
    }
    if (::SendMessage(hMode, CB_SELECTSTRING, 0, (LPARAM)g_cLoginInfo.m_cResolution.Str()) == CB_ERR)
        ::SendMessage(hMode, CB_SETCURSEL, 0, 0);
}

#line 218
// FUNCTION: AOA_2_8_0 0x458150
// ?LoginArena@CAOAStationDlg@@QAE_N_N@Z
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
        g_pcWorld->SetPlayerName("Curt3");
        g_pcWorld->SetSquadName("EDefenders");
        g_pcScene->PrepareArena();
        g_pcWorld->m_ucGameType = 2;
        g_pcWorld->m_usLimit = 200;
        CGameShip* pObj = g_pcWorld->GetObject(0x80000001, 0);
        pObj->SetName(g_cLoginInfo.m_cName.Str(), 1);
        g_pcWorld->ChangeObjectVessel(pObj, g_cLoginInfo.m_cStr8c.Str(), "AoAObjects.odb");
        g_pcWorld->SetUnk4a62c0(true);
        g_pcScene->StartOffline();
    }
    else
    {
        if (g_pcComm != NULL && g_pcComm->m_pSquadMgr != NULL &&
            g_pcComm->GetSquadMgr()->FindArena(m_iServer) != NULL)
        {
            g_pcWorld->m_cTerrain.Set(g_pcComm->GetSquadMgr()->FindArena(m_iServer)->m_cTerrain.Str());
            g_pcWorld->m_cBackground.Set(g_pcComm->GetSquadMgr()->FindArena(m_iServer)->m_cBackground.Str());
            g_cLog.Printf("CAOAStationDlg::LoginArena Planning to load ter[%s] back[%s]",
                          g_pcComm->GetSquadMgr()->FindArena(m_iServer)->m_cTerrain.Str(),
                          g_pcComm->GetSquadMgr()->FindArena(m_iServer)->m_cBackground.Str());
        }
        g_pcScene->PrepareArena();

        for (;;)
        {
            if (m_iServer < 0)
            {
                MessageBox(m_hWnd, "Game server must be selected.", "Login Error", MB_OK);
                return false;
            }
            int iResult = g_pcComm->RequestGameserverConnect(m_iServer);
            while (iResult == CONNECT_PENDING)
            {
                g_pcComm->Poll();
                iResult = g_pcComm->GetState(NULL, NULL, NULL);
            }
            switch (iResult)
            {
            case CONNECT_OK:
                g_pcScene->SaveLoginInfo();
                SetDlgItemText(m_hWnd, IDC_STATUS, "Connection established...");
                g_pcComm->SetUnkf64(g_cLoginInfo.m_cStr8c.Str());
                goto connected;
            case CONNECT_NO_SERVER:
                g_cLog.Printf("No server found for login [%d] [%s]", m_iServer, acServer);
                // fall through
            case CONNECT_REFUSED:
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMain, LoginErrDlgProc, CONNECT_REFUSED);
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_SHOW);
                SetFocus(GetDlgItem(m_hWnd, IDC_LOGIN));
                SetDlgItemText(m_hWnd, IDC_STATUS, "Please retry again...");
                return false;
            case CONNECT_BAD_LOGIN:
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMain, LoginErrDlgProc, CONNECT_BAD_LOGIN);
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
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMain, LoginErrDlgProc, CONNECT_TIMEOUT);
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_SHOW);
                SetFocus(GetDlgItem(m_hWnd, IDC_SERVER));
                SetDlgItemText(m_hWnd, IDC_STATUS, "Invalid server IP.");
                return false;
            case CONNECT_ERR8:
                if (m_hWnd != NULL)
                    ShowWindow(m_hWnd, SW_HIDE);
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMain, LoginErrDlgProc, CONNECT_ERR8);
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
                DialogBoxParam(g_hInstance, "IDD_LOGIN_ERR", g_hMain, LoginErrDlgProc, CONNECT_ERR11);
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
        g_pcWorld->GetSelf()->GetPeer()->SetTimeout(g_pcTime->Now() + 10000);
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
            g_pcScene->ActivateGfxEngine(iDevice, iMode, bFullScreen);
        }
        else
        {
            g_pcScene->Release();
            g_cAOAChatDlg.Open(g_hMain);
        }
    }

    if (g_cLoginInfo.IsSound())
    {
        g_cLog.Printf("[Init] Initializing Sound");
        g_pcSound->Init();
    }
    else
        g_cLog.Printf("[Init] Not initting sound");

    g_pcScene->SetUnk455370(g_cLoginInfo.IsFlag3());
    m_bInArena = true;
    if (g_pcComm != NULL)
        g_pcComm->RemoveListener(this);

    if (m_hWnd != NULL)
    {
        GetDlgItemText(m_hWnd, IDC_DEVICE, acText, 255);
        g_cLoginInfo.m_cDevice.Set(acText);
        GetDlgItemText(m_hWnd, IDC_MODE, acText, 255);
        g_cLoginInfo.m_cResolution.Set(acText);
        g_pcWorld->FreeResources();
        g_pcScene->SaveLoginInfo();
    }

    if (!bFullScreen)
    {
        int cx = GetSystemMetrics(SM_CXBORDER) * 2 + 1024;
        int cy = GetSystemMetrics(SM_CYBORDER) * 2 + 800;
        int x = (GetSystemMetrics(SM_CXSCREEN) - cx) >> 1;
        int y = (GetSystemMetrics(SM_CYSCREEN) - cy) >> 1;
        SetWindowPos(g_hMain, NULL, x, y, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    else if (g_pcGfx != NULL)
    {
        SetWindowPos(g_hMain, NULL, 0, 0, g_pcGfx->m_uWidth, g_pcGfx->m_uHeight,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return true;
}
#define IDC_ST_CHAT_EDIT        0x473
#define IDC_ST_MESSAGE_LIST     0x485

// FUNCTION: AOA_2_8_0 0x458970
// ?Resize@CAOAStationDlg@@QAEXXZ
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
    SetWindowPos(m_pcTextWnd->m_hWnd, NULL, 0, 0, m_sizeSkin.cx, m_sizeSkin.cy + iDy,
                 SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
    GetClientRect(hMessages, &rcList);
    ListView_SetColumnWidth(hMessages, 0, rcList.right - rcList.left);
}

// FUNCTION: AOA_2_8_0 0x458af0
// ?MeasureLayout@CAOAStationDlg@@QAEXXZ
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
    GetClientRect(m_pcTextWnd->m_hWnd, &rcSkin);
    m_sizeSkin.cx = rcSkin.right - rcSkin.left;
    m_sizeSkin.cy = rcSkin.bottom - rcSkin.top;
}

// FUNCTION: AOA_2_8_0 0x458c00
// ?MeasureAnchor@CAOAStationDlg@@QAEXHPAUtagPOINT@@PAH@Z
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

// List the squad manager's players.
inline void CAOAStationDlg::ListPlayers()
{
    if (m_hWnd && m_hNotifyListWnd && g_pcComm)
    {
        CSquadMgr* pMgr = g_pcComm->m_pSquadMgr;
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

// Mode 0 rebuilds the list from the station; modes 1-3 list the squad
// manager's players.
inline void CAOAStationDlg::ShowPlayers(int iMode)
{
    m_iListMode = iMode;
    if (iMode)
    {
        if (iMode > 0 && iMode <= 3)
            ListPlayers();
    }
    else
        FillListFromStation();
}

// FUNCTION: AOA_2_8_0 0x458cc0
// ?SetListMode@CAOAStationDlg@@QAEXH@Z
void CAOAStationDlg::SetListMode(int iMode)
{
    ShowPlayers(iMode);
}

// FUNCTION: AOA_2_8_0 0x458d40
// ?FillListFromStation@CAOAStationDlg@@QAEXXZ
// List every player the station has sent, from the comm object's store.
void CAOAStationDlg::FillListFromStation()
{
    if (m_hWnd && m_hNotifyListWnd && g_pcComm)
    {
        CSquadMgr* pMgr = g_pcComm->m_pSquadMgr;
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

// FUNCTION: AOA_2_8_0 0x458e40
// ?FillListFromSquadMgr@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::FillListFromSquadMgr()
{
    ListPlayers();
}

// FUNCTION: AOA_2_8_0 0x458ea0
// ?ComparePlayers@@YGHJJJ@Z
int CALLBACK ComparePlayers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
{
    if (g_pcComm == NULL || g_pcComm->m_pSquadMgr == NULL)
        return -1;
    CSquadMgr* pMgr = g_pcComm->m_pSquadMgr;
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

// FUNCTION: AOA_2_8_0 0x459060
// ?ClearPlayers@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::ClearPlayers()
{
    if (m_hNotifyListWnd)
        ::SendMessage(m_hNotifyListWnd, LVM_DELETEALLITEMS, 0, 0);
}

// Adds a player's row to the notify list or updates the columns that
// iWhat names (bit 1 squad, bit 2 location, bit 3 last column), then keeps
// the list sorted.
// FUNCTION: AOA_2_8_0 0x459080
// ?AddPlayer@CAOAStationDlg@@UAEXPAUSNotifyRecord@@H@Z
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
            CGamePlayer* pSelf = g_pcWorld->m_acSelf[0].m_pPlayer;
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
        SSquadData* pSquad = g_pcWorld->GetListenerList()->FindSquadById(pPlayer->m_iUnk1c);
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
        SArenaInfo* pArena = g_pcComm->GetSquadMgr()->FindArena(pPlayer->m_iUnk18);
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

// FUNCTION: AOA_2_8_0 0x459510
// ?RemovePlayer@CAOAStationDlg@@UAEXK@Z
// In the station list mode the record is fetched again and re-added (the
// list view updates the existing row); otherwise the row is dropped.
void CAOAStationDlg::RemovePlayer(DWORD dwId)
{
    if (m_hNotifyListWnd)
    {
        if (m_iListMode == 0)
        {
            SNotifyRecord cRecord;
            CSquadMgr* pMgr = g_pcComm->m_pSquadMgr;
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

// Arena list controls (OnArenaUpdate; placeholder names).
#define IDC_ST_TOTAL_PLAYERS    0x429
#define IDC_ST_TOTAL_PLAYERS2   0x42d
#define IDC_ST_ARENA_PLAYERS    0x42e

// FUNCTION: AOA_2_8_0 0x459600
// ?OnArenaUpdate@CAOAStationDlg@@UAEXPAUSArenaInfo@@_N@Z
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
                          g_pcComm->GetSquadMgr()->GetTotalPlayers(), FALSE);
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

// FUNCTION: AOA_2_8_0 0x459860
// ?RemoveItem@CAOAStationDlg@@UAEXPAUSArenaInfo@@@Z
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

// FUNCTION: AOA_2_8_0 0x459900
// ?OnDataReceived@CAOAStationDlg@@UAEXHPBXIH@Z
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
#define IDC_ST_PLAY             0x3f4
#define IDC_ST_SERVERS          0x3f5   // opens the server dialog
#define IDC_ST_ADD_HANDLE       0x3f6
#define IDC_ST_DIALOG_8B        0x405
#define IDC_ST_DETECT           0x406   // "<-": detect the display hardware
#define IDC_ST_FULLSCREEN       0x43d
#define IDC_ST_QUIT             0x432
#define IDC_ST_HANDLE           0x442
#define IDC_ST_MESSAGES         0x443
#define IDC_ST_DIALOG_8A        0x465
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
#define IDC_ST_RADIO1           0x479
#define IDC_ST_RADIO2           0x47a
#define IDC_ST_RADIO3           0x47b
#define IDC_ST_RADIO4           0x47c
#define IDC_ST_COMMIT           0x47e
#define IDC_ST_CHANGE_PASSWORD  0x481
#define IDC_ST_OLD_PASSWORD     0x489
#define IDC_ST_FLIGHT_CONTROL   0x48b
#define IDC_ST_RESET_HUD        0x490
#define IDC_ST_OUTERCHANGE      0x49a
// More options dialog.
#define IDC_OPT_GRAPHICS           0x3f6
// Note, user info and new handle dialogs.
#define IDC_NOTE_TEXT           0x473
#define IDC_NOTE_TO             0x475
#define IDC_INFO_LIST           0x47f
#define IDC_INFO_HANDLE         0x482
#define IDC_HANDLE_CREATE       0x4a7

#define IDD_ST_SERVERS          0x83
#define IDD_ST_DIALOG_8A        0x8a
#define IDD_ST_DIALOG_8B        0x8b
#define IDD_ST_ADD_HANDLE       0x93
#define IDD_ST_OUTERCHANGE      0x67

BOOL CALLBACK ServersDlgProc(HWND, UINT, WPARAM, LPARAM);      // 0x45b4c0
BOOL CALLBACK UserInfoDlgProc(HWND, UINT, WPARAM, LPARAM);        // 0x45eb30
BOOL CALLBACK OptionsDlgProc(HWND, UINT, WPARAM, LPARAM);        // 0x45f220
BOOL CALLBACK NewHandleDlgProc(HWND, UINT, WPARAM, LPARAM);    // 0x45f690
BOOL CALLBACK OuterchangeDlgProc(HWND, UINT, WPARAM, LPARAM);  // 0x45f8f0

// GLOBAL: AOA_2_8_0 0x5e35e0
SAccountInfo g_sAcctInfo;
#include "AOALoginDlg.h"
#include "Joystick.hpp"
extern CJoystick g_cJoystick;

// GLOBAL: AOA_2_8_0 0x5e36e8
int  g_eStationRadio;
// GLOBAL: AOA_2_8_0 0x5e37f0
HWND g_hStationCtl = NULL;              // control of the last WM_COMMAND
// GLOBAL: AOA_2_8_0 0x5e37f4
HWND g_hDeviceCombo = NULL;
// GLOBAL: AOA_2_8_0 0x5e37f8
HWND g_hModeCombo = NULL;
// GLOBAL: AOA_2_8_0 0x5e37fc
HWND g_hServersButton = NULL;
// GLOBAL: AOA_2_8_0 0x5e3800
HWND g_hServerList = NULL;

#define STATION_DEFAULT -1

inline void CAOAStationDlg::SetPlayerNotify(int iId)
{
    g_cLoginInfo.SetPlayerState(iId, 3);
    if (m_bHasNotifySound)
        PlaySound("NotifySound.wav", NULL, SND_ASYNC | SND_FILENAME);
}

// Whether the check box of a list view item is set, from its state bits.
static inline bool IsItemChecked(UINT uState)
{
    return (uState >> 13) & 1;
}

// Sets up the message list and its one column.
inline void CAOAStationDlg::InitMessages(HWND hWnd)
{
    m_hMessageList = GetDlgItem(hWnd, IDC_ST_MESSAGE_LIST);
    if (!g_pcWorld->m_acSelf[0].IsChatEnabled())
    {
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

// FUNCTION: AOA_2_8_0 0x459a50
// ?StationDlgProc@@YGJPAUHWND__@@IIJ@Z
LRESULT CALLBACK StationDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    CAoAGfx* pGfx = g_pcScene->m_pcGfx;
    CPrefs* pPrefs = g_pcWorld->m_pPrefs;
    WORD wNotify = HIWORD(wParam);

    switch (uMsg)
    {
    case WM_INITDIALOG:
    {
        CStr cTitle;
        cTitle.Format("Ace of Angels (v%d.%d.%d Beta) : %s", g_iVersionMajor, g_iVersionMinor,
                      g_iVersionBuild, g_cLoginInfo.m_cName.Str());
        if (g_cLoginInfo.IsNewAccount())
            cTitle += (" : Tutorial Mode");
        SetWindowText(hWnd, cTitle.Str());
        if (g_pcAOAStationDlg != NULL)
        {
            g_pcAOAStationDlg->InitControls(hWnd);
            g_pcAOAStationDlg->InitMessages(hWnd);
        }
        g_hDeviceCombo = GetDlgItem(hWnd, IDC_DEVICE);
        g_hModeCombo = GetDlgItem(hWnd, IDC_MODE);
        g_hServersButton = GetDlgItem(hWnd, IDC_ST_SERVERS);
        g_hServerList = GetDlgItem(hWnd, IDC_ST_SERVER_LIST);
        SendMessage(g_hDeviceCombo, CB_ADDSTRING, 0, (LPARAM)g_cLoginInfo.m_cDevice.Str());
        SendMessage(g_hModeCombo, CB_ADDSTRING, 0, (LPARAM)g_cLoginInfo.m_cResolution.Str());
        g_pcAOAStationDlg->FillDisplayCombos();
        if (!g_cLoginInfo.IsOffline())
            EnableWindow(GetDlgItem(hWnd, IDC_ST_SERVERS), TRUE);
        if (g_cJoystick.m_dwOptions & JOY_READY)
        {
            int i = SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_ADDSTRING, 0, (LPARAM)"Joystick");
            SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETITEMDATA, i, 0);
        }
        int i = SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_ADDSTRING, 0, (LPARAM)"Mouse");
        SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETITEMDATA, i, 1);
        i = SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_ADDSTRING, 0, (LPARAM)"Keyboard only");
        SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETITEMDATA, i, 2);
        if (g_cJoystick.m_dwOptions & JOY_READY)
        {
            if (g_cLoginInfo.IsJoystick())
                SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETCURSEL, 0, 0);
            else
                SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETCURSEL,
                                   g_cLoginInfo.IsFlag11() ? 1 : 2, 0);
        }
        else
            SendDlgItemMessage(hWnd, IDC_ST_FLIGHT_CONTROL, CB_SETCURSEL, !g_cLoginInfo.IsFlag11(), 0);
        g_pcAOAStationDlg->MeasureLayout();
        g_pcAOAStationDlg->m_pcMotdDlg->Open("Messages", 0, 0);
        g_pcAOAStationDlg->m_pcMotdDlg->Request();
        return STATION_DEFAULT;
    }

    case WM_NOTIFY:
    {
        NMHDR* pHdr = (NMHDR*)lParam;
        if (pHdr->code == EN_LINK && ((ENLINK*)lParam)->msg == WM_LBUTTONDOWN)
        {
            ENLINK* pLink = (ENLINK*)lParam;
            CStr cLink;
            g_pcAOAStationDlg->GetTextWnd()->GetTextRange(&cLink, pLink->chrg.cpMin, pLink->chrg.cpMax);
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
        switch (wParam)
        {
        case IDC_ST_PLAYER_LIST:
        {
            NMLISTVIEW* pList = (NMLISTVIEW*)lParam;
            if (pHdr->code == LVN_ITEMCHANGED && pList->iItem >= 0 &&
                (pList->uNewState & LVIS_SELECTED) && g_pcAOAStationDlg != NULL)
            {
                SendMessage(GetDlgItem(hWnd, IDC_ST_SHOW_STATION), BM_SETCHECK, 0, 0);
                SendMessage(GetDlgItem(hWnd, IDC_ST_SHOW_SELECTED), BM_SETCHECK, 0, 0);
                SendMessage(GetDlgItem(hWnd, IDC_ST_SHOW_SQUAD), BM_SETCHECK, 0, 0);
                SendMessage(GetDlgItem(hWnd, IDC_ST_SHOW_ALL), BM_SETCHECK, 1, 0);
                g_pcAOAStationDlg->SetServer(pList->lParam);
                SArenaInfo* pArena = g_pcComm->GetSquadMgr()->FindArena(pList->lParam);
                CStr cText;
                cText.Format("Arena: %s selected.", pArena->m_cName.Str());
                SetDlgItemText(hWnd, IDC_STATUS, cText.m_pcStr);
                CAOAStationDlg* pDlg = g_pcAOAStationDlg;
                pDlg->m_iListMode = 2;
                pDlg->FillListFromSquadMgr();
            }
            break;
        }
        case IDC_ST_HANDLE_LIST:
        {
            NMLISTVIEW* pList = (NMLISTVIEW*)lParam;
            if (pHdr->code == LVN_COLUMNCLICK && pList->iItem == -1 && g_pcAOAStationDlg != NULL)
                g_pcAOAStationDlg->OnColumnClick(pList->iSubItem);
            if (pHdr->code == LVN_ITEMCHANGED &&
                ((pList->uNewState ^ pList->uOldState) & LVIS_STATEIMAGEMASK) != 0 &&
                (pList->uOldState & LVIS_STATEIMAGEMASK) != 0)
            {
                if (IsItemChecked(pList->uNewState))
                    g_pcAOAStationDlg->SetPlayerNotify(pList->lParam);
                else
                    g_cLoginInfo.SetPlayerState(pList->lParam, 0);
            }
            break;
        }
        }
        break;
    }

    case WM_SIZE:
        if (g_pcAOAStationDlg != NULL)
            g_pcAOAStationDlg->Resize();
        break;

    case WM_CLOSE:
        if (g_pcAOAStationDlg == NULL)
            return STATION_DEFAULT;
        g_pcAOAStationDlg->Shutdown();
        break;

    case WM_SIZING:
        if (g_pcAOAStationDlg != NULL)
            g_pcAOAStationDlg->OnSizing((RECT*)lParam);
        break;

    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
        {
            EndDialog(hWnd, 1);
            g_bQuit = true;
            return 0;
        }
        break;

    case WM_COMMAND:
        g_hStationCtl = (HWND)lParam;
        SetDlgItemText(hWnd, IDC_STATUS, " ");
        switch (LOWORD(wParam))
        {
        case IDC_ST_QUIT:
            if (wNotify == BN_CLICKED)
            {
                g_pcComm->m_bUnk11f9 = false;
                g_pcAOAStationDlg->StoreDisplay();
                EndDialog(hWnd, 1);
                g_bQuit = true;
                return 0;
            }
            break;

        case IDC_ST_DETECT:
            if (wNotify == BN_CLICKED && IsWindowEnabled(g_hStationCtl))
            {
                SetDlgItemText(hWnd, IDC_STATUS, "Detecting hardware capabilities...");
                EnableWindow(g_hStationCtl, FALSE);
                EnableWindow(g_hDeviceCombo, TRUE);
                EnableWindow(g_hModeCombo, TRUE);
                pGfx->FillDeviceCombo(g_hDeviceCombo, 0);
                SetDlgItemText(hWnd, IDC_STATUS, "Initializing device...");
                HWND hMain = g_hMain;
                if (!pGfx->InitDevice(hMain, 0, true))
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
                break;
            }
            break;

        case IDC_ST_FLIGHT_CONTROL:
            switch (wNotify)
            {
            case CBN_SELCHANGE:
            {
                int iSel = SendDlgItemMessage(hWnd, LOWORD(wParam), CB_GETCURSEL, 0, 0);
                int iControl = SendDlgItemMessage(hWnd, LOWORD(wParam), CB_GETITEMDATA, iSel, 0);
                if (iControl == 0)
                {
                    g_cLoginInfo.SetFlag11(false);
                    g_cLoginInfo.SetJoystick(true);
                    SetDlgItemText(hWnd, IDC_STATUS, "Setting flight control: Joystick.");
                    return 0;
                }
                if (iControl == 1)
                {
                    g_cLoginInfo.SetJoystick(false);
                    g_cLoginInfo.SetFlag11(true);
                    SetDlgItemText(hWnd, IDC_STATUS, "Setting flight control: Mouse.");
                    MessageBox(hWnd, "In mouse flight mode, the mouse movement effects your fighters "
                                     "orientation\nto show the mouse cursor which allows manipulation "
                                     "of items on your display\nhold down the <Shift> key.",
                               "Message", MB_OK);
                    return 0;
                }
                if (iControl == 2)
                {
                    g_cLoginInfo.SetJoystick(false);
                    g_cLoginInfo.SetFlag11(false);
                    SetDlgItemText(hWnd, IDC_STATUS, "Setting flight control: Keyboard only.");
                    return 0;
                }
            }
            }
            break;

        case IDC_DEVICE:
            switch (wNotify)
            {
            case CBN_SELCHANGE:
            {
                int iDevice = SendMessage(g_hDeviceCombo, CB_GETITEMDATA,
                                          SendMessage(g_hDeviceCombo, CB_GETCURSEL, 0, 0), 0);
                g_cLog.Printf("Device Selected: %d", iDevice);
                pGfx->InitDevice(g_hMain, iDevice, true);
                pGfx->EnumModes();
                pGfx->FillModeCombo(g_hModeCombo, &CStr(pPrefs->m_acMode));
                g_cLog.Printf("Init Done");
                return 0;
            }
            }
            break;

        case IDC_MODE:
            switch (wNotify)
            {
            case CBN_SELCHANGE:
                g_pcWorld->ResetHud();
                SetDlgItemText(hWnd, IDC_STATUS, "Gfx mode changed (Hud is Reset).");
                return 0;
            }
            break;

        case IDC_ST_DIALOG_8B:
            DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ST_DIALOG_8B), hWnd, OptionsDlgProc, 0);
            return 0;

        case IDC_ST_SERVER_LIST:
            switch (wNotify)
            {
            case CBN_SELCHANGE:
                g_pcAOAStationDlg->OnServerList(2);
                return 0;
            }
            break;

        case IDC_ST_HANDLE:
            if (wNotify == CBN_SELCHANGE)
            {
                char acHandle[60];
                GetDlgItemText(hWnd, IDC_ST_HANDLE, acHandle, 20);
                g_cLog.Printf("StationDlgProc: switching to [%s]", acHandle);
                g_pcComm->SwitchHandle(acHandle);
                return 0;
            }
            break;

        case IDC_ST_PLAY:
            if (g_pcAOAStationDlg != NULL)
            {
                char acHandle[20];
                if (!g_cLoginInfo.IsOffline())
                {
                    GetDlgItemText(hWnd, IDC_ST_HANDLE, acHandle, 20);
                    int iServer = g_pcAOAStationDlg->m_iServer;
                    if (g_pcComm->m_pSquadMgr == NULL)
                        break;
                    if (g_pcComm->GetSquadMgr()->FindArena(iServer) == NULL)
                        break;
                    if (g_pcWorld == NULL)
                        break;
                    if (g_pcWorld->m_acSelf[0].m_pPlayer == NULL)
                        break;
                    g_pcComm->GetSquadMgr()->FindArena(iServer);
                    CSquadMgr* pMgr = g_pcComm->GetSquadMgr();
                    CGamePlayer* pPlayer = g_pcWorld->m_acSelf[0].m_pPlayer;
                    if (pMgr->FindArena(iServer)->m_iMinLevel > pPlayer->m_ucLevel)
                    {
                        char acMsg[] = "This Server is restricted to Outerchange players only. We are "
                                      "still accepting applications to join the outerchange, please "
                                      "click on the 'Outerchange' button and fill out the form if you "
                                      "are interested in joining.";
                        MessageBox(hWnd, acMsg, "Access Restriction", MB_ICONHAND);
                        return 0;
                    }
                    g_pcWorld->SetArenaMinLevel(g_pcComm->GetSquadMgr()->FindArena(iServer)->m_iMinLevel);
                    g_pcWorld->SetArenaMinLevel(g_pcComm->GetSquadMgr()->FindArena(iServer)->m_iMinLevel);
                }
                if (strcmp(acHandle, "") == 0 && !g_cLoginInfo.IsOffline())
                {
                    MessageBox(hWnd, "Please select a handle first, with the \"ADD HANDLE\" button",
                               "Access Restriction", MB_ICONHAND);
                    return 0;
                }
                if (wNotify == BN_CLICKED)
                {
                    bool bFullScreen = IsDlgButtonChecked(hWnd, IDC_ST_FULLSCREEN) == 0;
                    g_pcAOAStationDlg->LoginArena(bFullScreen);
                    return 0;
                }
            }
            break;

        case IDC_ST_SERVERS:
            if (wNotify == BN_CLICKED && g_pcAOAStationDlg != NULL)
            {
                HWND hParent = g_pcAOAStationDlg->m_hWnd;
                DialogBoxParam((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                               MAKEINTRESOURCE(IDD_ST_SERVERS), hParent, ServersDlgProc, 0);
                return 0;
            }
            break;

        case IDC_ST_SQUADMGR:
            if (wNotify == BN_CLICKED && g_pcAOAStationDlg != NULL)
            {
                g_pcAOAStationDlg->ShowSquadMgr();
                ShowWindow(g_pcAOAStationDlg->m_hWnd28, SW_SHOW);
                return 0;
            }
            break;

        case IDC_ST_CHANGE_PASSWORD:
            if (wNotify == BN_CLICKED)
            {
                EnableControl(hWnd, IDC_ST_OLD_PASSWORD, TRUE);
                EnableControl(hWnd, IDC_ST_NEW_PASSWORD, TRUE);
                EnableControl(hWnd, IDC_ST_CONFIRM_PASSWORD, TRUE);
                EnableControl(hWnd, IDC_ST_COMMIT, TRUE);
                return 0;
            }
            break;

        case IDC_ST_COMMIT:
            if (wNotify == BN_CLICKED)
            {
                CStr cOld(0x80, true);
                GetDlgItemText(hWnd, IDC_ST_OLD_PASSWORD, cOld.m_pcStr, 0x1f);
                cOld.UpdateLength();
                CStr cNew(0x80, true);
                GetDlgItemText(hWnd, IDC_ST_NEW_PASSWORD, cNew.m_pcStr, 0x1f);
                cNew.UpdateLength();
                CStr cConfirm(0x80, true);
                GetDlgItemText(hWnd, IDC_ST_CONFIRM_PASSWORD, cConfirm.m_pcStr, 0x1f);
                cConfirm.UpdateLength();
                if (strcmp(cNew.Str(), cConfirm.Str()) != 0)
                {
                    MessageBox(hWnd, "You seemed to have mistyped your new password.", "Try Again", MB_OK);
                    break;
                }
                CGamePlayer* pPlayer = g_pcWorld->m_acSelf[0].m_pPlayer;
                g_pcComm->ChangePassword(pPlayer->m_dwId, cOld.m_pcStr, cNew.m_pcStr);
                CAOAStationDlg* pDlg = g_pcAOAStationDlg;
                g_pcWorld->GetListenerList()->AddListener(pDlg);
                g_pcComm->AddChatListener(pDlg);
                EnableControl(hWnd, IDC_ST_OLD_PASSWORD, FALSE);
                EnableControl(hWnd, IDC_ST_NEW_PASSWORD, FALSE);
                EnableControl(hWnd, IDC_ST_CONFIRM_PASSWORD, FALSE);
                EnableControl(hWnd, IDC_ST_COMMIT, FALSE);
                break;
            }
            break;

        case IDC_ST_OUTERCHANGE:
            if (wNotify == BN_CLICKED)
            {
                if (g_pcWorld->m_acSelf[0].m_pPlayer == NULL || g_pcWorld->m_acSelf[0].m_pPlayer->m_ucLevel < 2)
                {
                    if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ST_OUTERCHANGE), g_hMain,
                                       OuterchangeDlgProc, 0) == 1)
                    {
                        MessageBox(g_hMain, "Your account will be considered within 24 hours",
                                   "Info", MB_OK);
                        g_pcComm->CancelAccount(&g_sAcctInfo);
                        return 0;
                    }
                }
                else if (g_pcAOAStationDlg != NULL)
                {
                    g_pcAOAStationDlg->m_pcOuterchangeDlg->Open("El Outerchango", 0, 0);
                    g_pcAOAStationDlg->m_pcOuterchangeDlg->Show();
                    return 0;
                }
            }
            break;

        case IDC_ST_MESSAGES:
            if (wNotify == BN_CLICKED && g_pcAOAStationDlg != NULL)
            {
                g_pcAOAStationDlg->m_pcMotdDlg->ListMessages();
                g_pcAOAStationDlg->m_pcMotdDlg->Show();
                return 0;
            }
            break;

        case IDC_ST_DIALOG_8A:
            if (wNotify == BN_CLICKED && g_pcAOAStationDlg != NULL)
            {
                HWND hParent = g_pcAOAStationDlg->m_hWnd;
                DialogBoxParam((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE),
                               MAKEINTRESOURCE(IDD_ST_DIALOG_8A), hParent, UserInfoDlgProc, 0);
                return 0;
            }
            break;

        case IDC_ST_FIND_EDIT:
            if (wNotify == EN_CHANGE)
            {
                char* pcText = new char[0x81];
                *pcText = '\0';
                GetDlgItemText(hWnd, IDC_ST_FIND_EDIT, pcText, 0x80);
                if (pcText != NULL)
                {
                    if (*pcText != '\0' && g_pcAOAStationDlg != NULL)
                    {
                        HWND hColumn = GetDlgItem(hWnd, IDC_ST_FIND_COLUMN);
                        int iColumn = SendMessage(hColumn, CB_GETITEMDATA,
                                                  SendMessage(hColumn, CB_GETCURSEL, 0, 0), 0);
                        if (iColumn != -1)
                            g_pcAOAStationDlg->SelectPlayer(iColumn, pcText);
                    }
                    delete pcText;
                    return 0;
                }
            }
            break;

        case IDC_ST_CHAT_EDIT:
            if (wNotify == EN_CHANGE && SendDlgItemMessage(hWnd, LOWORD(wParam), EM_GETLINECOUNT, 0, 0) > 1)
            {
                char acText[256];
                GetDlgItemText(hWnd, LOWORD(wParam), acText, 254);
                if (strlen(acText) > 2)
                {
                    acText[strlen(acText) - 2] = '\0';
                    g_pcComm->SendChat(g_pcWorld->m_acSelf[0].m_pPlayer->m_dwId, acText, 0);
                }
                SendDlgItemMessage(hWnd, LOWORD(wParam), EM_SETSEL, 0, -1);
                SendDlgItemMessage(hWnd, LOWORD(wParam), EM_REPLACESEL, 0, (LPARAM)"");
                return 0;
            }
            break;

        case IDC_ST_SOUND:
            g_cLoginInfo.SetSound(IsDlgButtonChecked(hWnd, LOWORD(wParam)) == 1);
            return 0;

        case IDC_ST_OPTION3:
            g_cLoginInfo.SetFlag3(IsDlgButtonChecked(hWnd, LOWORD(wParam)) == 1);
            return 0;

        case IDC_ST_OPTION4:
        {
            bool bOn = IsDlgButtonChecked(hWnd, LOWORD(wParam)) == 1;
            g_cLoginInfo.SetFlag4(bOn);
            g_pcScene->m_pcGfx->SetOption4(bOn);
            return 0;
        }
        case IDC_ST_OPTION10:
            g_cLoginInfo.SetFlag10(IsDlgButtonChecked(hWnd, LOWORD(wParam)) == 1);
            return 0;

        case IDC_ST_SHOW_STATION:
            if (g_pcAOAStationDlg != NULL)
            {
                g_pcAOAStationDlg->ShowPlayers(0);
                return 0;
            }
            break;

        case IDC_ST_SHOW_SELECTED:
            if (g_pcAOAStationDlg != NULL)
            {
                g_pcAOAStationDlg->ShowPlayers(1);
            }
            break;

        case IDC_ST_SHOW_ALL:
            if (g_pcAOAStationDlg != NULL)
            {
                g_pcAOAStationDlg->ShowPlayers(2);
            }
            break;

        case IDC_ST_SHOW_SQUAD:
            if (g_pcAOAStationDlg != NULL)
            {
                g_pcAOAStationDlg->ShowPlayers(3);
            }
            break;

        case IDC_ST_ADD_HANDLE:
            g_sDlgAccount.m_cLogin.Set(g_pcWorld->m_acSelf[0].m_pPlayer->m_acLogin);
            if (DialogBoxParam(g_hInstance, MAKEINTRESOURCE(IDD_ST_ADD_HANDLE), g_hMain,
                               NewHandleDlgProc, 0) == 1)
            {
                g_cLog.Printf("StationDlgProc [%s][%s]", g_sDlgAccount.m_cFirstName.Str(), g_sDlgAccount.m_cPassword.Str());
                g_pcComm->UpdateAccount(g_sDlgAccount.m_cFirstName.m_pcStr, g_sDlgAccount.m_cPassword.m_pcStr, 0);
                return 0;
            }
            break;

        case IDC_ST_OPTION12:
            g_cLoginInfo.SetInvertY(IsDlgButtonChecked(hWnd, LOWORD(wParam)) == 1);
            return 0;

        case IDC_ST_RESET_HUD:
            if (wNotify == BN_CLICKED)
            {
                g_pcWorld->ResetHud();
                if (g_pcAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Hud settings are Reset.");
                    return 0;
                }
            }
            break;

        case IDC_ST_OPTION14:
            switch (wNotify)
            {
            case CBN_SELCHANGE:
                int iSel = SendDlgItemMessage(hWnd, LOWORD(wParam), CB_GETCURSEL, 0, 0);
                g_cLoginInfo.SetJoyThrottleTrim(SendDlgItemMessage(hWnd, LOWORD(wParam), CB_GETITEMDATA, iSel, 0) == 1);
            }
            // falls through

        case IDC_ST_GAMMA_NORMAL:
            g_cLoginInfo.m_f28 = 0.5f;
            if (g_pcAOAStationDlg != NULL)
            {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Setting in-game gamma to NORMAL.");
                return 0;
            }
            break;
        case IDC_ST_GAMMA_P1:
            g_cLoginInfo.m_f28 = 0.532f;
            if (g_pcAOAStationDlg != NULL)
            {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Increasing in-game gamma to PLUS1.");
                return 0;
            }
            break;

        case IDC_ST_GAMMA_P2:
            g_cLoginInfo.m_f28 = 0.552f;
            if (g_pcAOAStationDlg != NULL)
            {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Increasing in-game gamma to PLUS2.");
                return 0;
            }
            break;

        case IDC_ST_GAMMA_M1:
            g_cLoginInfo.m_f28 = 0.468f;
            if (g_pcAOAStationDlg != NULL)
            {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Decreasing in-game gamma to NEG1.");
                return 0;
            }
            break;

        case IDC_ST_GAMMA_M2:
            g_cLoginInfo.m_f28 = 0.418f;
            if (g_pcAOAStationDlg != NULL)
            {
                SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Decreasing in-game gamma to NEG2.");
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
        if (g_pcAOAStationDlg == NULL)
            return STATION_DEFAULT;
        g_pcAOAStationDlg->StoreDisplay();
        g_pcAOAStationDlg->Shutdown();
        break;

    }
    return STATION_DEFAULT;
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

// FUNCTION: AOA_2_8_0 0x45b4c0
// ?ServersDlgProc@@YGHPAUHWND__@@IIJ@Z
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
                if (!cText.IsEmpty() && g_pcComm)
                    g_pcComm->SendInfo(cText.m_pcStr, cText.GetLength() + 1, 2);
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
// FUNCTION: AOA_2_8_0 0x45b6f0
// ?OnServerList@CAOAStationDlg@@QAEXH@Z
void CAOAStationDlg::OnServerList(int iArg)
{
    if (iArg == 1)
    {
        DWORD dwSquad = ::SendMessage(m_ahSquadCombo[0], CB_GETITEMDATA, ::SendMessage(m_ahSquadCombo[0], CB_GETCURSEL, 0, 0), 0);
        if (dwSquad)
        {
            if (g_pcWorld->GetListenerList()->FindSquadById(dwSquad))
            {
                CStr cSquad(g_pcWorld->GetListenerList()->FindSquadById(dwSquad)->m_cName);
                CStr cHandle(g_pcWorld->m_acSelf[0].m_szName);
                g_pcWorld->GetListenerList()->AddListener(this);
                g_pcComm->AddChatListener(this);
                g_pcWorld->GetListenerList()->ChangeMySquad(cHandle.m_pcStr, cSquad.m_pcStr);
            }
        }
    }
    else
    {
        DWORD dwSquad = ::SendMessage(m_ahSquadCombo[1], CB_GETITEMDATA, ::SendMessage(m_ahSquadCombo[1], CB_GETCURSEL, 0, 0), 0);
        if (dwSquad)
        {
            CStr cSquad(g_pcWorld->GetListenerList()->FindSquadById(dwSquad)->m_cName);
            CStr cHandle(g_pcWorld->m_acSelf[0].m_szName);
            g_pcWorld->GetListenerList()->AddListener(this);
            g_pcComm->AddChatListener(this);
            g_pcWorld->GetListenerList()->ChangeMySquad(cHandle.m_pcStr, cSquad.m_pcStr);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x45b960
// ?SquadEvent12@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::SquadEvent12()
{
    ShowSquadMgr();
}

// FUNCTION: AOA_2_8_0 0x45b970
// ?RefreshSquadCombos@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::RefreshSquadCombos()
{
    FillSquadCombo(m_ahSquadCombo[0]);
    FillSquadCombo(m_ahSquadCombo[1]);
}

// FUNCTION: AOA_2_8_0 0x45b990
// ?FillSquadCombo@CAOAStationDlg@@QAEXPAUHWND__@@@Z
// Refill a squad combo box with the own player's squads (item data: the squad
// id) and select the player's current one; "<No Squad>" when there are none.
void CAOAStationDlg::FillSquadCombo(HWND hCombo)
{
    unsigned int uCount = 0;
    m_pdwSquads = g_pcWorld->m_acSelf[0].GetEligibleSquadList(&uCount);
    ::SendMessage(hCombo, CB_RESETCONTENT, 0, 0);
    if (uCount == 0)
    {
        int iItem = ::SendMessage(hCombo, CB_INSERTSTRING, 0, (LPARAM)"<No Squad>");
        ::SendMessage(hCombo, CB_SETITEMDATA, iItem, 0);
        ::SendMessage(hCombo, CB_SETCURSEL, 0, 0);
    }
    for (unsigned int i = 0; i < uCount; i++)
    {
        SSquadData* pcSquad = g_pcWorld->GetListenerList()->FindSquadById(m_pdwSquads[i]);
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

// FUNCTION: AOA_2_8_0 0x45bac0
// ?SquadEvent4@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::SquadEvent4()
{
    EnableWindow(m_hWnd28, TRUE);
    ShowSquadMgr();
}

#line 3047
// FUNCTION: AOA_2_8_0 0x45bae0
// ?InitMOTDPane@CAOAStationDlg@@QAEXPAUHWND__@@@Z
void CAOAStationDlg::InitMOTDPane(HWND hPane)
{
    m_pPlayer = g_pcWorld->m_acSelf[0].m_pPlayer;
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

void CAOAStationDlg::SquadEvent13()
{
    ShowSquadMgr();
}

void CAOAStationDlg::SquadEvent15()
{
    ShowSquadMgr();
}

inline void EnableFindButtons(HWND hPane)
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

inline void DisableFindButtons(HWND hPane)
{
    CAOAStationDlg* pDlg = g_pcAOAStationDlg;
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

// FUNCTION: AOA_2_8_0 0x45bb90
// ?ShowSquadMgr@CAOAStationDlg@@QAEXXZ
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
    if (lCheck == BST_CHECKED)
    {
        EnableFindButtons(m_hWnd34);
    }
    else
    {
        DisableFindButtons(m_hWnd34);
    }
    UpdateSquadButtons();
    FillSquadMembers(dwSquad);
    ShowFindPane();
}

void CAOAStationDlg::SquadEvent5()
{
    EnableWindow(m_hWnd28, TRUE);
    ShowSquadMgr();
}

// Expel the member selected in the roster, unless it is ourselves (placeholder name).
// The message-of-the-day pane: requests, squad choice, leaving a squad.
// FUNCTION: AOA_2_8_0 0x45bca0
// ?MOTDPaneDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK MOTDPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        if (g_pcAOAStationDlg)
            g_pcAOAStationDlg->InitMOTDPane(hDlg);
        return FALSE;
    case WM_COMMAND:
        switch (wId)
        {
        case IDC_ST_DIALOG_8A:
            switch (wNotify)
            {
            case CBN_SELCHANGE:
                g_pcAOAStationDlg->OnServerList(1);
                break;
            }
            break;
        case IDC_ST_LEAVE_SQUAD:
            if (wNotify == BN_CLICKED)
            {
                CStr cName(g_pcWorld->m_acSelf[0].m_szName);
                CGameSelf& rcSelf = g_pcWorld->m_acSelf[0];
                DWORD dwSquad = rcSelf.GetPlayer()->m_dwUnk38;
                if (dwSquad && g_pcWorld->GetListenerList()->FindSquadById(dwSquad))
                {
                    CStr cSquad(g_pcWorld->GetListenerList()->FindSquadById(dwSquad)->m_cName);
                    CAOAStationDlg* pDlg = g_pcAOAStationDlg;
                    g_pcWorld->GetListenerList()->AddListener(pDlg);
                    g_pcComm->AddChatListener(pDlg);
                    g_pcWorld->GetListenerList()->LeaveSquad(cName, cSquad);
                    EnableWindow(hDlg, FALSE);
                }
            }
            break;
        case IDC_ST_RETIRE_SQUAD:
            if (wNotify == BN_CLICKED)
            {
                CGameSelf& rcSelf = g_pcWorld->m_acSelf[0];
                DWORD dwSquad = rcSelf.GetPlayer()->m_dwUnk38;
                if (dwSquad && g_pcWorld->GetListenerList()->FindSquadById(dwSquad))
                {
                    CStr cSquad(g_pcWorld->GetListenerList()->FindSquadById(dwSquad)->m_cName);
                    CAOAStationDlg* pDlg = g_pcAOAStationDlg;
                    g_pcWorld->GetListenerList()->AddListener(pDlg);
                    g_pcComm->AddChatListener(pDlg);
                    g_pcWorld->GetListenerList()->RetireSquad(cSquad);
                    EnableWindow(hDlg, FALSE);
                }
            }
            break;
        case IDC_ST_WRITE_NOTE:
            if (wNotify == BN_CLICKED)
            {
                if (g_pcAOAStationDlg)
                {
                    HWND& rhNote = g_pcAOAStationDlg->m_hWnd30;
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
                g_pcAOAStationDlg->AcceptRequest();
            }
            break;
        case IDC_ST_DENY_REQUEST:
            if (wNotify == BN_CLICKED)
            {
                g_pcAOAStationDlg->DenyRequest();
            }
            break;
        case IDC_ST_ROSTER_CHECK:
            if (wNotify == BN_CLICKED)
            {
                g_pcAOAStationDlg->DeleteRequests();
            }
            break;
        case IDC_ST_CLEAR_REQUESTS:
            if (wNotify == BN_CLICKED)
            {
                CAOAStationDlg* pDlg = g_pcAOAStationDlg;
                for (unsigned int i = 0; i < pDlg->m_cEntries.m_uCount; i++)
                    g_pcWorld->GetListenerList()->RemoveRequest(pDlg->m_cEntries[i].m_sId.m_dwUnk24);
                pDlg->UpdateSquadButtons();
            }
            break;
        case IDC_ST_MOTD_CHECK:
            if (IsDlgButtonChecked(hDlg, wId) == BST_CHECKED)
                g_pcWorld->GetListenerList()->DenyAllInvitesB(g_pcWorld->m_acSelf[0].m_szName);
            else
                g_pcWorld->GetListenerList()->DenyAllInvitesC(g_pcWorld->m_acSelf[0].m_szName);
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

// FUNCTION: AOA_2_8_0 0x45c1c0
// ?OnSquadListChanged@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnSquadListChanged()
{
    ShowSquadMgr();
}

// FUNCTION: AOA_2_8_0 0x45c1d0
// ?OnRosterBtn444@CAOAStationDlg@@QAEXXZ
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
    if (g_pcComm->GetSquadMgr()->Fetch((SNotifyRecord*)&cKey, iPlayer))
    {
        CStr cHandle(cKey.m_cName.m_pcStr);
        if (g_pcWorld->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38))
        {
            CStr cSquad(g_pcWorld->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38)->m_cName);
            if (!(cHandle == g_pcWorld->m_acSelf[0].m_szName))
            {
                g_pcWorld->GetListenerList()->AddListener(this);
                g_pcComm->AddChatListener(this);
                g_pcWorld->GetListenerList()->ExpelMember(cHandle.m_pcStr, cSquad.m_pcStr);
            }
        }
    }
}

// Hand the squad to the member selected in the roster (placeholder name).
// FUNCTION: AOA_2_8_0 0x45c3e0
// ?OnRosterBtn445@CAOAStationDlg@@QAEXXZ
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
    if (g_pcComm->GetSquadMgr()->Fetch((SNotifyRecord*)&cKey, iPlayer))
    {
        CStr cHandle(cKey.m_cName.m_pcStr);
        if (g_pcWorld->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38))
        {
            CStr cSquad(g_pcWorld->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38)->m_cName);
            if (!(cHandle == g_pcWorld->m_acSelf[0].m_szName))
            {
                g_pcWorld->GetListenerList()->AddListener(this);
                g_pcComm->AddChatListener(this);
                g_pcWorld->GetListenerList()->SetSquadLeader(cHandle.m_pcStr, cSquad.m_pcStr);
            }
        }
    }
}

#line 3398
// FUNCTION: AOA_2_8_0 0x45c5f0
// ?InitRosterPane@CAOAStationDlg@@QAEXPAUHWND__@@@Z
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
    m_pPlayer = g_pcWorld->m_acSelf[0].m_pPlayer;
    if (m_pPlayer->m_dwFlags & 0x10)
        CheckDlgButton(hPane, IDC_ST_ROSTER_CHECK, BST_CHECKED);
}

// Lists the members of a squad in the roster pane; squad 0 empties it.
// FUNCTION: AOA_2_8_0 0x45c720
// ?FillSquadMembers@CAOAStationDlg@@QAEXK@Z
void CAOAStationDlg::FillSquadMembers(DWORD dwSquad)
{
    CVarArray<DWORD> cMembers(true);
    ListView_DeleteAllItems(m_hRosterListWnd);
    if (dwSquad)
    {
        SSquadData* pSquad = g_pcWorld->GetListenerList()->FindSquadById(dwSquad);
        if (pSquad)
        {
            CStr cSquad(pSquad->m_cName);
            SetDlgItemText(m_hWnd24, IDC_ST_SQUAD_NAME, cSquad);
            cMembers = g_pcWorld->GetListenerList()->FindSquadById(dwSquad)->GetMembers();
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
                if (g_pcComm->GetSquadMgr()->Fetch((SNotifyRecord*)&cKey, cMembers.m_pacList[i]))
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
                    g_pcComm->SendRequestNotifyDetails(cMembers.m_pacList[i]);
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
// FUNCTION: AOA_2_8_0 0x45ca80
// ?RosterPaneDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK RosterPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        if (g_pcAOAStationDlg)
            g_pcAOAStationDlg->InitRosterPane(hDlg);
        return FALSE;
    case WM_COMMAND:
        switch (wId)
        {
        case IDC_ST_ROSTER_BTN444:
            if (wNotify == BN_CLICKED)
            {
                g_pcAOAStationDlg->OnRosterBtn444();
            }
            break;
        case IDC_ST_ROSTER_BTN445:
            if (wNotify == BN_CLICKED)
            {
                g_pcAOAStationDlg->OnRosterBtn445();
            }
            break;
        case IDC_ST_RADIO2:
            if (wNotify == BN_CLICKED)
            {
                g_pcAOAStationDlg->FillSquadMembers(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwUnk38);
            }
            break;
        case IDC_ST_ROSTER_CHECK:
            if (IsDlgButtonChecked(hDlg, wId) == BST_CHECKED)
            {
                if (g_pcWorld->GetListenerList()->FindSquadById(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwUnk38))
                {
                    g_pcWorld->GetListenerList()->RemovePlayerB(
                        g_pcWorld->GetListenerList()->FindSquadById(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwUnk38)->m_cName.Str());
                }
            }
            else
            {
                if (g_pcWorld->GetListenerList()->FindSquadById(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwUnk38))
                {
                    g_pcWorld->GetListenerList()->RemovePlayerC(
                        g_pcWorld->GetListenerList()->FindSquadById(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwUnk38)->m_cName.Str());
                }
            }
            break;
        }
        break;
    }
    return FALSE;
}

// Ask to join the squad selected in the find pane's results list: listen for
// the answer, then send our handle and the squad's name (placeholder name).
// FUNCTION: AOA_2_8_0 0x45cc60
// ?JoinFoundSquad@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::JoinFoundSquad()
{
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_IMAGE;
    int iSel = ::SendMessage(m_hSearchListWnd, LVM_GETSELECTIONMARK, 0, 0);
    sItem.mask = LVIF_TEXT | LVIF_PARAM;
    sItem.iItem = iSel;
    sItem.iSubItem = 0;
    ::SendMessage(m_hSearchListWnd, LVM_GETITEM, 0, (LPARAM)&sItem);
    if (sItem.lParam != -1)
    {
        DWORD dwSquad = sItem.lParam;
        CStr cHandle(g_pcWorld->m_acSelf[0].m_szName);
        if (g_pcWorld->GetListenerList()->FindSquadById(dwSquad))
        {
            CStr cSquad(g_pcWorld->GetListenerList()->FindSquadById(dwSquad)->m_cName);
            g_pcWorld->GetListenerList()->AddListener(this);
            g_pcComm->AddChatListener(this);
            g_pcWorld->GetListenerList()->SolicitInvitation(cHandle.m_pcStr, cSquad.m_pcStr);
        }
    }
}

// Invite the player selected in the find pane's results list into our squad,
// unless it is ourselves (placeholder name).
// FUNCTION: AOA_2_8_0 0x45cde0
// ?InviteFoundPlayer@CAOAStationDlg@@QAEXXZ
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
    if (iPlayer != -1 && g_pcComm->GetSquadMgr()->Fetch((SNotifyRecord*)&cKey, iPlayer))
    {
        CStr cHandle(cKey.m_cName.m_pcStr);
        if (g_pcWorld->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38))
        {
            CStr cSquad(g_pcWorld->GetListenerList()->FindSquadById(m_pPlayer->m_dwUnk38)->m_cName);
            if (!(cHandle == g_pcWorld->m_acSelf[0].m_szName))
            {
                g_pcWorld->GetListenerList()->AddListener(this);
                g_pcComm->AddChatListener(this);
                g_pcWorld->GetListenerList()->InviteToSquad(cHandle.m_pcStr, cSquad.m_pcStr);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x45cff0
// ?FindSquadByName@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::FindSquadByName()
{
    CStr cName;
    char acName[128];
    GetDlgItemText(m_hWnd34, IDC_ST_FIND_EDIT, acName, 0x20);
    cName = acName;
    g_pcWorld->GetListenerList()->AddListener(this);
    g_pcComm->AddChatListener(this);
    g_pcWorld->GetListenerList()->SearchSquadName(cName);
}

// FUNCTION: AOA_2_8_0 0x45d0d0
// ?SquadEvent7@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::SquadEvent7()
{
    CVarArray<SSquadListEntry> cList = g_pcWorld->GetListenerList()->GetSquadList();
    FillFindList(cList);
}

// FUNCTION: AOA_2_8_0 0x45d1a0
// ?FindPlayerByName@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::FindPlayerByName()
{
    CStr cName;
    char acName[128];
    GetDlgItemText(m_hWnd34, IDC_ST_FIND_EDIT, acName, 0x20);
    cName = acName;
    g_pcWorld->GetListenerList()->AddListener(this);
    g_pcComm->AddChatListener(this);
    g_pcWorld->GetListenerList()->SearchPlayerName(cName);
}

// FUNCTION: AOA_2_8_0 0x45d280
// ?SquadEvent6@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::SquadEvent6()
{
    CVarArray<SSquadListEntry> cList = g_pcWorld->GetListenerList()->GetPlayerList();
    FillFindList(cList);
}

// FUNCTION: AOA_2_8_0 0x45d350
// ?FillFindList@CAOAStationDlg@@QAEXV?$CVarArray@USSquadListEntry@@@@@Z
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

// FUNCTION: AOA_2_8_0 0x45d490
// ?ShowFindPane@CAOAStationDlg@@QAEXXZ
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
// FUNCTION: AOA_2_8_0 0x45d5a0
// ?FindPaneDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK FindPaneDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        if (g_pcAOAStationDlg)
            g_pcAOAStationDlg->InitFindPane(hDlg);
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
                CAOAStationDlg* pDlg = g_pcAOAStationDlg;
                g_pcWorld->GetListenerList()->AddListener(pDlg);
                g_pcComm->AddChatListener(pDlg);
                g_pcAOAStationDlg->InviteFoundPlayer();
            }
            break;
        case IDC_ST_FIND_BTN46A:
            if (wNotify == BN_CLICKED)
            {
                g_pcAOAStationDlg->JoinFoundSquad();
            }
            break;
        case IDC_ST_FIND_BTN46B:
            if (wNotify == BN_CLICKED)
            {
                g_pcAOAStationDlg->ShowFoundSquad();
            }
            break;
        case IDC_ST_FIND_GO:
            if (wNotify == BN_CLICKED)
            {
                if (Button_GetCheck(GetDlgItem(hDlg, IDC_ST_FIND_SQUADS)) == BST_CHECKED)
                    g_pcAOAStationDlg->FindSquadByName();
                else
                    g_pcAOAStationDlg->FindPlayerByName();
            }
            break;
        case IDC_ST_FIND_PLAYERS:
            GetDlgItem(hDlg, IDC_ST_FIND_LIST);
            SendDlgItemMessage(hDlg, IDC_ST_FIND_LIST, LVM_DELETEALLITEMS, 0, 0);
            g_pcAOAStationDlg->EnableInviteButton(hDlg);
            g_pcAOAStationDlg->ShowFindPane();
            break;
        case IDC_ST_FIND_SQUADS:
            GetDlgItem(hDlg, IDC_ST_FIND_LIST);
            SendDlgItemMessage(hDlg, IDC_ST_FIND_LIST, LVM_DELETEALLITEMS, 0, 0);
            EnableControl(hDlg, IDC_ST_FIND_BTN469, FALSE);
            EnableControl(hDlg, IDC_ST_FIND_BTN46B, TRUE);
            EnableControl(hDlg, IDC_ST_FIND_BTN46A, TRUE);
            g_pcAOAStationDlg->ShowFindPane();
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

// FUNCTION: AOA_2_8_0 0x45d9c0
// ?SquadNullDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK SquadNullDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    return FALSE;
}

// FUNCTION: AOA_2_8_0 0x45d9d0
// ?OnSquadDlgDone@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnSquadDlgDone()
{
    EnableWindow(m_hWnd30, TRUE);
    EndDialog(m_hWnd30, 1);
    ShowSquadMgr();
}

void CAOAStationDlg::OnTreatiesTo(CVarArray<struct STreaty>* pcList)
{
}

void CAOAStationDlg::OnTreatiesFrom(CVarArray<struct STreaty>* pcList)
{
}

void CAOAStationDlg::OnTreatiesWith(CVarArray<struct STreaty>* pcList)
{
}

// FUNCTION: AOA_2_8_0 0x45da00
// ?OnAlreadyLeader@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnAlreadyLeader()
{
    MessageBox(NULL, "You're already the leader of a squad.  You must Retire your current squad, or transfer leadership of your squad before you can create a new one.", "Squad Manager", MB_ICONINFORMATION);
    EnableWindow(m_hWnd30, TRUE);
}

// FUNCTION: AOA_2_8_0 0x45da30
// ?OnSquadNameTaken@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnSquadNameTaken()
{
    MessageBox(NULL, "That squad name exists.  Please choose another name.", "System", MB_ICONINFORMATION);
    EnableWindow(m_hWnd30, TRUE);
}

// FUNCTION: AOA_2_8_0 0x45da60
// ?ShowSquadNameDlg@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::ShowSquadNameDlg()
{
    ShowWindow(m_hWnd30, SW_SHOW);
    HWND hEdit = GetDlgItem(m_hWnd30, 0x473);
    ::SendMessage(hEdit, EM_LIMITTEXT, 0x20, 0);
    SetFocus(hEdit);
}

// The note dialog: writes a note to a squad member (placeholder name).
// Near-miss: the original repeats the epilogue at each return.
// FUNCTION: AOA_2_8_0 0x45daa0
// ?SquadNoteDlgProc@@YGHPAUHWND__@@IIJ@Z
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
            CAOAStationDlg* pDlg = g_pcAOAStationDlg;
            g_pcWorld->GetListenerList()->AddListener(pDlg);
            g_pcComm->AddChatListener(pDlg);
            g_pcWorld->GetListenerList()->SendSquadNote(g_cLoginInfo.m_cName.Str(), cText.Str(), " ");
            break;
        }
        case IDCANCEL:
            EndDialog(hDlg, 0);
            break;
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
                }
            }
            break;
        }
        break;
    }
    return FALSE;
}

// FUNCTION: AOA_2_8_0 0x45dcf0
// ?UpdateSquadButtons@CAOAStationDlg@@QAEXXZ
void CAOAStationDlg::UpdateSquadButtons()
{
    ::SendMessage(m_hMOTDListWnd, LVM_DELETEALLITEMS, 0, 0);
    m_cEntries = g_pcWorld->GetListenerList()->GetRequestList();
    for (unsigned int i = 0; i < m_cEntries.m_uCount; i++)
    {
        LVITEM sItem;
        memset(&sItem, 0, sizeof(sItem));
        sItem.mask = LVIF_TEXT | LVIF_PARAM;
        sItem.iItem = i;
        sItem.iSubItem = 0;
        sItem.lParam = m_cEntries.m_pacList[i].m_sId.m_dwUnk24;
        CStr cText;
        cText = m_cEntries.m_pacList[i].m_cStr0;
        sItem.pszText = cText.m_pcStr;
        ::SendMessage(m_hMOTDListWnd, LVM_INSERTITEM, 0, (LPARAM)&sItem);
        ::SendMessage(m_hMOTDListWnd, LVM_SETITEM, 0, (LPARAM)&sItem);
    }
}

// FUNCTION: AOA_2_8_0 0x45de60
// ?AcceptRequest@CAOAStationDlg@@QAEXXZ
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
        if (m_cEntries.m_pacList[i].m_sId.m_dwUnk24 == dwId)
        {
            switch (m_cEntries.m_pacList[i].m_sId.m_dwUnk28)
            {
            case REQUEST_NOTE:
                g_pcWorld->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_sId.m_dwUnk24);
                break;
            case REQUEST_INVITATION:
                g_pcWorld->GetListenerList()->AddListener(this);
                g_pcComm->AddChatListener(this);
                g_pcWorld->GetListenerList()->AcceptInvitation(g_pcWorld->m_acSelf[0].m_szName, m_cEntries.m_pacList[i].GetFrom());
                g_pcWorld->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_sId.m_dwUnk24);
                ShowSquadMgr();
                break;
            case REQUEST_SOLICITATION:
                g_pcWorld->GetListenerList()->AddListener(this);
                g_pcComm->AddChatListener(this);
                g_pcWorld->GetListenerList()->AcceptInvitationB(m_cEntries.m_pacList[i].GetFrom(), m_cEntries.m_pacList[i].GetSquad());
                g_pcWorld->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_sId.m_dwUnk24);
                break;
            }
        }
    }
    UpdateSquadButtons();
}

// FUNCTION: AOA_2_8_0 0x45e000
// ?DenyRequest@CAOAStationDlg@@QAEXXZ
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
        if (m_cEntries.m_pacList[i].m_sId.m_dwUnk24 == dwId)
        {
            switch (m_cEntries.m_pacList[i].m_sId.m_dwUnk28)
            {
            case REQUEST_NOTE:
                g_pcWorld->GetListenerList()->AddListener(this);
                g_pcComm->AddChatListener(this);
                g_pcWorld->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_sId.m_dwUnk24);
                break;
            case REQUEST_INVITATION:
                g_pcWorld->GetListenerList()->AddListener(this);
                g_pcComm->AddChatListener(this);
                g_pcWorld->GetListenerList()->DenyAllInvites(g_pcWorld->m_acSelf[0].m_szName, m_cEntries.m_pacList[i].GetFrom());
                g_pcWorld->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_sId.m_dwUnk24);
                break;
            case REQUEST_SOLICITATION:
                g_pcWorld->GetListenerList()->AddListener(this);
                g_pcComm->AddChatListener(this);
                g_pcWorld->GetListenerList()->DenySolicitation(m_cEntries.m_pacList[i].GetFrom(), m_cEntries.m_pacList[i].GetSquad());
                g_pcWorld->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[i].m_sId.m_dwUnk24);
                break;
            }
        }
    }
    UpdateSquadButtons();
}

// FUNCTION: AOA_2_8_0 0x45e1c0
// ?DeleteRequests@CAOAStationDlg@@QAEXXZ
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
            if (m_cEntries.m_pacList[j].m_sId.m_dwUnk24 == cIds[i])
                g_pcWorld->GetListenerList()->RemoveRequest(m_cEntries.m_pacList[j].m_sId.m_dwUnk24);
        }
    }
    UpdateSquadButtons();
}

// The own player's statistics, name and value in two columns.
// FUNCTION: AOA_2_8_0 0x45e310
// ?InitUserInfo@CAOAStationDlg@@QAEXPAUHWND__@@@Z
void CAOAStationDlg::InitUserInfo(HWND hDlg)
{
    SetDlgItemText(hDlg, IDC_INFO_HANDLE, m_pPlayer->m_szName);
    if (!g_pcWorld->m_acSelf[0].IsChatEnabled())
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
    int iAccuracy;
    if (m_pPlayer->m_dwUnk3c != 0)
    {
        iAccuracy = (int)m_pPlayer->m_dwUnk40 / ((int)m_pPlayer->m_dwUnk3c / 100);
    }
    else
    {
        iAccuracy = 0;
    }
    itoa(iAccuracy, acValue, 10);
    cValues.Add(acValue);
    int iHours = m_pPlayer->m_dwSecondsPlayed / 3600;
    itoa(iHours, acValue, 10);
    cValues.Add(acValue);

    for (unsigned int i = 0; i < cNames.GetCount(); i++)
    {
        LVITEM sName;
        memset(&sName, 0, sizeof(sName));
        sName.mask = LVIF_TEXT;
        sName.iItem = i;
        sName.iSubItem = 0;
        CStr cText(cNames.GetList()[i]);
        sName.pszText = cText.m_pcStr;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sName);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sName);
        LVITEM sValue;
        memset(&sValue, 0, sizeof(sValue));
        sValue.mask = LVIF_TEXT;
        sValue.iItem = i;
        sValue.iSubItem = 1;
        cText = cValues.GetList()[i];
        sValue.pszText = cText.m_pcStr;
        ::SendMessage(hList, LVM_INSERTITEM, 0, (LPARAM)&sValue);
        ::SendMessage(hList, LVM_SETITEM, 0, (LPARAM)&sValue);
    }
}

// FUNCTION: AOA_2_8_0 0x45eaf0
// ?OnPasswordChanged@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnPasswordChanged()
{
    if (g_pcComm->m_bPasswordChanged)
        MessageBox(NULL, "Your password has been changed.", "Success", MB_OK);
    else
        MessageBox(NULL, "Your password was not changed.", "Failure", MB_OK);
}

// The user info dialog (placeholder name).
// Near-miss: the original does not share the last two CStr destructors of the two exits.
// FUNCTION: AOA_2_8_0 0x45eb30
// ?UserInfoDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK UserInfoDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        g_pcAOAStationDlg->InitUserInfo(hDlg);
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
                    break;
                }
                g_pcComm->ChangePassword(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, cOld.GetBuffer(), cNew.GetBuffer());
                CAOAStationDlg* pDlg = g_pcAOAStationDlg;
                g_pcWorld->GetListenerList()->AddListener(pDlg);
                g_pcComm->AddChatListener(pDlg);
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
        return FALSE;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hDlg, 1);
        break;
    }
    return FALSE;
}

// New chat text: append it to the message list in lines of 39 characters.
// FUNCTION: AOA_2_8_0 0x45ee90
// ?OnChatText@CAOAStationDlg@@UAEXXZ
void CAOAStationDlg::OnChatText()
{
    m_hMessageList = GetDlgItem(m_hWnd, IDC_ST_MESSAGE_LIST);
    char* pcText = g_pcComm->GetChatText();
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
// FUNCTION: AOA_2_8_0 0x45f000
// ?OnHandleList@CAOAStationDlg@@UAEXPAY0CA@D@Z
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
            if (strcmp(pacHandles[i], g_pcWorld->m_acSelf[0].m_pPlayer->m_szName) == 0)
                bFound = true;
            strcpy(acSelect, pacHandles[i]);
        }
    }
    if (g_pcWorld->m_acSelf[0].m_pPlayer->m_szName[0] && bFound)
        strcpy(acSelect, g_pcWorld->m_acSelf[0].m_pPlayer->m_szName);
    ::SendMessage(hCombo, CB_SELECTSTRING, -1, (LPARAM)acSelect);
}

// FUNCTION: AOA_2_8_0 0x45f120
// ?StationMessageBox@CAOAStationDlg@@UAEXPBD@Z
void CAOAStationDlg::StationMessageBox(const char* pcText)
{
    if (!g_pcScene->m_bUnk1b4)
        MessageBox(m_hWnd, pcText, "Message", MB_OK);
}

// FUNCTION: AOA_2_8_0 0x45f150
// ?OnHandleMissing@CAOAStationDlg@@UAEXPBD0@Z
void CAOAStationDlg::OnHandleMissing(const char* pcHandle, const char* pcPassword)
{
    char acText[256];
    sprintf(acText, "Handle \"%s\" does not exist, so you wish to have it created and attached to your account?", pcHandle);
    char* pcNewHandle = new char[100];
    char* pcNewPassword = new char[100];
    strcpy(pcNewHandle, pcHandle);
    strcpy(pcNewPassword, pcPassword);
    if (MessageBox(m_hWnd, acText, "Message", MB_OKCANCEL) == IDOK)
        g_pcComm->UpdateAccount(pcNewHandle, pcNewPassword, 1);
    delete pcNewHandle;
    delete pcNewPassword;
}

// The more-options dialog (placeholder name). The gamma buttons are only
// looked for among the combo box's notifications, so they never work here.
// Near-miss: uMsg and wNotify sit in each other's registers (edx and ecx).
// FUNCTION: AOA_2_8_0 0x45f220
// ?OptionsDlgProc@@YGHPAUHWND__@@IIJ@Z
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
            g_pcScene->m_pcGfx->m_bUnk26e8 = bOn;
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
                g_pcWorld->ResetHud();
                if (g_pcAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Hud settings are Reset.");
                    return FALSE;
                }
            }
            break;
        case IDC_ST_OPTION14:
            switch (HIWORD(wParam))
            {
            case IDC_ST_GAMMA_P1:
                g_cLoginInfo.m_f28 = 0.532f;
                if (g_pcAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Increasing in-game gamma to PLUS1.");
                    return FALSE;
                }
                break;
            case IDC_ST_GAMMA_NORMAL:
                g_cLoginInfo.m_f28 = 0.5f;
                if (g_pcAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Setting in-game gamma to NORMAL.");
                    return FALSE;
                }
                break;
            case CBN_SELCHANGE:
            {
                int iItem = SendDlgItemMessage(hDlg, IDC_ST_OPTION14, CB_GETCURSEL, 0, 0);
                g_cLoginInfo.m_sFlags.m_bFlag14 =
                    SendDlgItemMessage(hDlg, IDC_ST_OPTION14, CB_GETITEMDATA, iItem, 0) == 1 ? true : false;

                return FALSE;
            }
            case IDC_ST_GAMMA_P2:
                g_cLoginInfo.m_f28 = 0.552f;
                if (g_pcAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Increasing in-game gamma to PLUS2.");
                    return FALSE;
                }
                break;
            case IDC_ST_GAMMA_M2:
                g_cLoginInfo.m_f28 = 0.418f;
                if (g_pcAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Decreasing in-game gamma to NEG2.");
                    return FALSE;
                }
                break;
            case IDC_ST_GAMMA_M1:
                g_cLoginInfo.m_f28 = 0.468f;
                if (g_pcAOAStationDlg != NULL)
                {
                    SetDlgItemText(g_pcAOAStationDlg->m_hWnd, IDC_STATUS, "Decreasing in-game gamma to NEG1.");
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
// FUNCTION: AOA_2_8_0 0x45f690
// ?NewHandleDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK NewHandleDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    char acText[256];
    switch (uMsg)
    {
    case WM_INITDIALOG:
        SetDlgItemText(hDlg, IDC_ST_CHAT_EDIT, g_sDlgAccount.m_cLogin.Str());
        return FALSE;
    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDC_ST_MESSAGES:
            EndDialog(hDlg, 0);
            break;
        case IDC_HANDLE_CREATE:
            GetDlgItemText(hDlg, IDC_ST_HANDLE, acText, 250);
            g_sDlgAccount.m_cFirstName.Set(acText);
            GetDlgItemText(hDlg, IDC_ST_CONFIRM_PASSWORD, acText, 250);
            g_sDlgAccount.m_cPassword.Set(acText);
            EndDialog(hDlg, 1);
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

    // FUNCTION: AOA_2_8_0 0x45f7a0
    // ?FindNotify@CPlayerLoginInfo@@QAEHK_N@Z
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

// Asks for the player's details and computer; fills g_sAcctInfo.
// FUNCTION: AOA_2_8_0 0x45f8f0
// ?OuterchangeDlgProc@@YGHPAUHWND__@@IIJ@Z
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
            GetDlgItemText(hDlg, IDC_ACCOUNT_TEXT0, g_sAcctInfo.m_acText0, 0x40);
            GetDlgItemText(hDlg, IDC_ACCOUNT_TEXT1, g_sAcctInfo.m_acText1, 0x40);
            GetDlgItemText(hDlg, IDC_ACCOUNT_TEXT2, g_sAcctInfo.m_acText2, 0x40);
            g_sAcctInfo.m_bCheck0 = IsDlgButtonChecked(hDlg, IDC_ACCOUNT_CHECK0) == BST_CHECKED;
            g_sAcctInfo.m_bCheck1 = IsDlgButtonChecked(hDlg, IDC_ACCOUNT_CHECK1) == BST_CHECKED;
            GetDlgItemText(hDlg, IDC_ACCOUNT_CPU, g_sAcctInfo.m_acProcessor, 0x1f);
            GetDlgItemText(hDlg, IDC_ACCOUNT_VIDEO, g_sAcctInfo.m_acVideoCard, 0x1f);
            EndDialog(hDlg, 1);
            return TRUE;
        }
        return FALSE;
    case WM_DESTROY:
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: AOA_2_8_0 0x45fb50
// ?GetPlayerId@CAOAStationDlg@@QAEHXZ
int CAOAStationDlg::GetPlayerId()
{
    return g_pcWorld->m_acSelf[0].m_pPlayer->m_dwId;
}

// FUNCTION: AOA_2_8_0 0x45fb70
// ?GetSquadMgr@CAOAStationDlg@@QAEPAVCGameListenerList@@XZ
CGameListenerList* CAOAStationDlg::GetSquadMgr()
{
    return g_pcWorld->GetListenerList();
}

// FUNCTION: AOA_2_8_0 0x45fb80
// ?GetEligibleSquadList@CAOAStationDlg@@QAEPAKPAI@Z
DWORD* CAOAStationDlg::GetEligibleSquadList(unsigned int* puEntries)
{
    return g_pcWorld->m_acSelf[0].GetEligibleSquadList(puEntries);
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// TEMPLATE: AOA_2_8_0 0x4db0a0
// ?Add@?$CVarArray@USStationPair@@@@QAEIIPBUSStationPair@@@Z
// TEMPLATE: AOA_2_8_0 0x4c82e0
// ??1?$CVarArray@USSquadListEntry@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x45fba0
// ?Remove@?$CVarArray@USStationEntry@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4074c0
// ?Add@?$CVarArray@USStationEntry@@@@QAEIIPBUSStationEntry@@@Z
// TEMPLATE: AOA_2_8_0 0x45fd20
// ?Add@?$CVarArray@VCStr@@@@QAEIIPBVCStr@@@Z
// FUNCTION: AOA_2_8_0 0x407730
// ??0SStationEntry@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4035c0
// ??_ESSquadListEntry@@QAEPAXI@Z
