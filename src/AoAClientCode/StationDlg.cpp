// Station (lobby) dialog. The original file name is unknown.
#include "StdAfx.h"
// As the standard header <new> declares it. OnInitDialog's exception states
// need an operator delete that cannot throw, so the original included it.
void __cdecl operator delete(void* pvMem) throw();

#include "ActiveSkin.h"
#include "StationDlg.h"
#include "SquadsDlg.h"
#include "ClientComm.h"
#include "AoAClient.h"
#include "PlayerLoginInfo.hpp"

// FUNCTION: AOA_2_8_0 0x408780
CStationDlg::CStationDlg()
    : CMyDialog(0),
      m_pcChatDlg(new CStationChatDlg(NULL)),
      m_pcSquadsDlg(new CSquadsDlg(NULL))
{
}

// SYNTHETIC: AOA_2_8_0 0x408850
// ??_GCStationDlg@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x408870
// ??1CStationDlg@@UAE@XZ
// Compiler-generated: an implicit destructor has no vtable store at its start.

void CStationDlg::DoDataExchange(CDataExchange* pDX)
{
    CMyDialog::DoDataExchange(pDX);
}

// FUNCTION: AOA_2_8_0 0x408910
// ?GetMessageMap@CStationDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CStationDlg, CMyDialog)
    ON_WM_CTLCOLOR()
    ON_WM_CLOSE()
    ON_WM_TIMER()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x408920
// ?DefWindowProcA@CStationDlg@@UAEJIIJ@Z
LRESULT CStationDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = StationDlgProc(m_hWnd, message, wParam, lParam);
    if (lResult == -1)
        lResult = CMyDialog::DefWindowProc(message, wParam, lParam);
    return lResult;
}

#define IDC_STATION_SKIN    0x504   // ActiveSkin form control
#define IDC_HANDLE_LIST     0x3e8   // list view of the player's handles
#define IDC_MESSAGES        0x443
#define DISPID_SKIN_CLICK   5       // _ISkinFormEvents::Click
#define DISPID_BUTTON_CLICK 1       // _ISkinButtonEvents::Click

// Classic push buttons in the station dialog template (IDD 0x80).
#define IDC_PLAY            0x3f4
#define IDC_BUG_REPORT      0x3f5
#define IDC_ADD_HANDLE      0x3f6
#define IDC_QUIT            0x432
#define IDC_COMMIT          0x47e
#define IDC_CHANGE_PASSWORD 0x481
#define IDC_OUTERCHANGE     0x49a

// ActiveSkin buttons (SkinButton controls) drawn over them.
#define IDC_SKIN_PLAY           0x509
#define IDC_SKIN_QUIT           0x50a
#define IDC_SKIN_BUG_REPORT     0x50b
#define IDC_SKIN_LIST_MODE0     0x50c   // player list filter tabs
#define IDC_SKIN_LIST_MODE1     0x50d
#define IDC_SKIN_LIST_MODE3     0x50e
#define IDC_SKIN_RESET_HUD 0x52d  // options page
#define IDC_SKIN_PROFILE_PASSWORD 0x52f // profile page
#define IDC_SKIN_ADD_HANDLE     0x530
#define IDC_SKIN_COMMIT         0x531
#define IDC_SKIN_OUTERCHANGE    0x538

// Controls on the three lobby pages, from the dialog template. The skin
// controls have no caption, so most names only say what kind of control
// they are (SkinPanel, SkinLabel) and which page they belong to.
// Servers page
#define IDC_SRV_PANEL1          0x514
#define IDC_SRV_PANEL2          0x515
#define IDC_SRV_SELECTED_LABEL          0x50f
#define IDC_SRV_ALL_LABEL          0x510
#define IDC_SRV_STATION_LABEL          0x511
#define IDC_SRV_LOGINS_LABEL          0x508
#define IDC_SHOW_ONLINE_SELECTED 0x427
#define IDC_SHOW_ONLINE_STATION 0x42c
#define IDC_SHOW_ONLINE_ALL     0x42a
#define IDC_PLAYER_LIST         0x42b
#define IDC_SRV_ARENA_PLAYERS           0x42e
#define IDC_SRV_TOTAL_PLAYERS2           0x42d
#define IDC_SRV_TOTAL_PLAYERS           0x429
// Options page
#define IDC_OPT_PANEL1          0x51e
#define IDC_OPT_PANEL2          0x523
#define IDC_OPT_PANEL3          0x522
#define IDC_OPT_PANEL4          0x521
#define IDC_OPT_DEVICE_LABEL          0x527
#define IDC_OPT_MODE_LABEL          0x528
#define IDC_OPT_SAFE_ZONE_LABEL          0x529
#define IDC_OPT_NEBULAE_LABEL          0x52c
#define IDC_OPT_BILLBOARDING_LABEL          0x52b
#define IDC_OPT_SOUND_LABEL          0x51f
#define IDC_OPT_MUSIC_LABEL          0x520
#define IDC_OPT_GAMMA_LABEL          0x52e
#define IDC_OPT_CONTROL_LABEL          0x524
#define IDC_OPT_THROTTLE_LABEL         0x525
#define IDC_OPT_INVERT_Y_LABEL         0x526
#define IDC_DEVICE              0x401   // display device combo box
#define IDC_MODE                0x402   // display mode combo box
#define IDC_OPT_FLIGHT_CONTROL          0x48b
#define IDC_OPT_THROTTLE_TRIM          0x48c
#define IDC_OPT_BACK            0x406   // "<-"
#define IDC_OPT_SIMPLE_SAFE_ZONE          0x3fc
#define IDC_OPT_BILLBOARDING          0x3fa
#define IDC_OPT_NEBULAE          0x3fb
#define IDC_OPT_INVERT_Y          0x48a
#define IDC_OPT_SOUND          0x3ff
#define IDC_OPT_MUSIC          0x400
#define IDC_GAMMA_M2            0x423   // "-2"
#define IDC_GAMMA_M1            0x422   // "-1"
#define IDC_GAMMA_NORMAL        0x41f   // "Normal"
#define IDC_GAMMA_P1            0x420   // "+1"
#define IDC_GAMMA_P2            0x421   // "+2"
// Profile page
#define IDC_PRF_PANEL           0x535
#define IDC_PRF_HANDLE_LABEL          0x536
#define IDC_PRF_SQUAD_LABEL          0x537
#define IDC_PRF_OLD_LABEL          0x532
#define IDC_PRF_NEW_LABEL          0x533
#define IDC_PRF_CONFIRM_LABEL          0x534
#define IDC_PRF_HANDLE          0x442
#define IDC_PRF_SQUAD          0x441
#define IDC_PRF_OLD_PASSWORD           0x489
#define IDC_PRF_NEW_PASSWORD           0x474
#define IDC_PRF_CONFIRM_PASSWORD           0x475

#define STATION_WIDTH       575
#define STATION_HEIGHT      400
#define LABEL_TEXT_LEN      32      // longest text the skin's labels get
#define LISTS_BACK_COLOR    RGB(75, 75, 75)
#define LISTS_TEXT_COLOR    RGB(0, 255, 64)
#define STATION_TIMER       0xabcd0001

// FUNCTION: AOA_2_8_0 0x408960
// ?GetEventSinkMap@CStationDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CStationDlg, CMyDialog)
    ON_EVENT(CStationDlg, IDC_STATION_SKIN, DISPID_SKIN_CLICK, OnClickSkin, VTS_DISPATCH)
    ON_EVENT(CStationDlg, IDC_SKIN_LIST_MODE0, DISPID_BUTTON_CLICK, OnClickListMode0, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_LIST_MODE1, DISPID_BUTTON_CLICK, OnClickListMode1, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_LIST_MODE3, DISPID_BUTTON_CLICK, OnClickListMode3, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_ADD_HANDLE, DISPID_BUTTON_CLICK, OnClickAddHandle, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_BUG_REPORT, DISPID_BUTTON_CLICK, OnClickBugReport, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_COMMIT, DISPID_BUTTON_CLICK, OnClickCommit, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_OUTERCHANGE, DISPID_BUTTON_CLICK, OnClickOuterchange, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_PLAY, DISPID_BUTTON_CLICK, OnClickPlay, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_QUIT, DISPID_BUTTON_CLICK, OnClickQuit, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_RESET_HUD, DISPID_BUTTON_CLICK, OnClickResetHud, VTS_NONE)
    ON_EVENT(CStationDlg, IDC_SKIN_PROFILE_PASSWORD, DISPID_BUTTON_CLICK, OnClickProfilePassword, VTS_NONE)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x408970
// ?OnClickSkin@CStationDlg@@QAEXPAUIDispatch@@@Z
// A click on one of the skin's lobby buttons switches page or opens a window.
void CStationDlg::OnClickSkin(LPDISPATCH SkinObject)
{
    ISkinFormPtr pForm = GetDlgItem(IDC_STATION_SKIN)->GetControlUnknown();

    ISkinObjectDisp* pServers;
    ISkinObjectDisp* pOptions;
    ISkinObjectDisp* pProfile;
    ISkinObjectDisp* pSquads;
    ISkinObjectDisp* pMissions;
    ISkinObjectDisp* pMessages;
    ISkinObjectDisp* pChat;

    pForm->get_SkinObject(&pServers);
    pServers->raw_FindObject(L"ServersButton", &pServers);
    pForm->get_SkinObject(&pOptions);
    pOptions->raw_FindObject(L"OptionsButton", &pOptions);
    pForm->get_SkinObject(&pProfile);
    pProfile->raw_FindObject(L"ProfileButton", &pProfile);
    pForm->get_SkinObject(&pSquads);
    pSquads->raw_FindObject(L"SquadsButton", &pSquads);
    pForm->get_SkinObject(&pMissions);
    pMissions->raw_FindObject(L"MissionsButton", &pMissions);
    pForm->get_SkinObject(&pMessages);
    pMessages->raw_FindObject(L"MessagesButton", &pMessages);
    pForm->get_SkinObject(&pChat);
    pChat->raw_FindObject(L"ChatButton", &pChat);

    if (SkinObject == pServers)
    {
        ShowServersPage(SW_SHOW);
        ShowOptionsPage(SW_HIDE);
        ShowProfilePage(SW_HIDE);
    }
    if (SkinObject == pOptions)
    {
        ShowServersPage(SW_HIDE);
        ShowOptionsPage(SW_SHOW);
        ShowProfilePage(SW_HIDE);
    }
    if (SkinObject == pProfile)
    {
        ShowServersPage(SW_HIDE);
        ShowOptionsPage(SW_HIDE);
        ShowProfilePage(SW_SHOW);
    }
    if (SkinObject == pSquads)
    {
        HWND hHandles = GetDlgItem(IDC_HANDLE_LIST)->m_hWnd;
        if (ListView_GetItemCount(hHandles))
        {
            m_pcSquadsDlg->Create(IDD_STATION_SQUADS, this);
            m_pcSquadsDlg->ShowWindow(SW_SHOW);
        }
    }
    if (SkinObject == pMissions)
        MessageBox("Missions not yet implemented", "Ace of Angels");
    if (SkinObject == pMessages)
        SendDlgItemMessage(IDC_MESSAGES, BM_CLICK, 0, 0);
    if (SkinObject == pChat)
        m_pcChatDlg->ShowWindow(SW_SHOW);
}

// FUNCTION: AOA_2_8_0 0x408c80
BOOL CStationDlg::OnInitDialog()
{
    SetWindowPos(NULL, 0, 0, STATION_WIDTH, STATION_HEIGHT, SWP_NOMOVE | SWP_NOZORDER);
    RECT rcWindow;
    GetWindowRect(&rcWindow);
    m_pcChatDlg->CDialog::Create(IDD_STATION_CHAT, this);
    m_pcChatDlg->SetWindowPos(NULL, rcWindow.left, rcWindow.bottom, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
    m_pcChatDlg->ShowWindow(SW_SHOW);
    CLoginUI::Create(STATION_WIDTH, this);

    ISkinFormPtr pForm = GetDlgItem(IDC_STATION_SKIN)->GetControlUnknown();
    CListCtrl* pcHandles = (CListCtrl*)GetDlgItem(IDC_HANDLE_LIST);
    ListView_SetTextBkColor(pcHandles->m_hWnd, LISTS_BACK_COLOR);
    ListView_SetBkColor(pcHandles->m_hWnd, LISTS_BACK_COLOR);
    ListView_SetTextColor(pcHandles->m_hWnd, LISTS_TEXT_COLOR);
    CListCtrl* pcPlayers = (CListCtrl*)GetDlgItem(IDC_PLAYER_LIST);
    ListView_SetTextBkColor(pcPlayers->m_hWnd, LISTS_BACK_COLOR);
    ListView_SetBkColor(pcPlayers->m_hWnd, LISTS_BACK_COLOR);
    ListView_SetTextColor(pcPlayers->m_hWnd, LISTS_TEXT_COLOR);

    ISkinPanelPtr pSrvPanel1 = GetDlgItem(IDC_SRV_PANEL1)->GetControlUnknown();
    pSrvPanel1->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinPanelPtr pSrvPanel2 = GetDlgItem(IDC_SRV_PANEL2)->GetControlUnknown();
    pSrvPanel2->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pLoginsLabel = GetDlgItem(IDC_SRV_LOGINS_LABEL)->GetControlUnknown();
    pLoginsLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pSelectedLabel = GetDlgItem(IDC_SRV_SELECTED_LABEL)->GetControlUnknown();
    pSelectedLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pAllLabel = GetDlgItem(IDC_SRV_ALL_LABEL)->GetControlUnknown();
    pAllLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pStationLabel = GetDlgItem(IDC_SRV_STATION_LABEL)->GetControlUnknown();
    pStationLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinButtonPtr pListMode1 = GetDlgItem(IDC_SKIN_LIST_MODE1)->GetControlUnknown();
    ISkinButtonPtr pListMode3 = GetDlgItem(IDC_SKIN_LIST_MODE3)->GetControlUnknown();
    ISkinButtonPtr pListMode0 = GetDlgItem(IDC_SKIN_LIST_MODE0)->GetControlUnknown();
    pListMode1->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    pListMode3->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    pListMode0->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinButtonPtr pPlay = GetDlgItem(IDC_SKIN_PLAY)->GetControlUnknown();
    ISkinButtonPtr pBugReport = GetDlgItem(IDC_SKIN_BUG_REPORT)->GetControlUnknown();
    ISkinButtonPtr pQuit = GetDlgItem(IDC_SKIN_QUIT)->GetControlUnknown();
    pPlay->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    pBugReport->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    pQuit->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);

    ISkinPanelPtr pOptPanel1 = GetDlgItem(IDC_OPT_PANEL1)->GetControlUnknown();
    pOptPanel1->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pDeviceLabel = GetDlgItem(IDC_OPT_DEVICE_LABEL)->GetControlUnknown();
    pDeviceLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pModeLabel = GetDlgItem(IDC_OPT_MODE_LABEL)->GetControlUnknown();
    pModeLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pSafeZoneLabel = GetDlgItem(IDC_OPT_SAFE_ZONE_LABEL)->GetControlUnknown();
    pSafeZoneLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pBillboardingLabel = GetDlgItem(IDC_OPT_BILLBOARDING_LABEL)->GetControlUnknown();
    pBillboardingLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pNebulaeLabel = GetDlgItem(IDC_OPT_NEBULAE_LABEL)->GetControlUnknown();
    pNebulaeLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinButtonPtr pResetHud = GetDlgItem(IDC_SKIN_RESET_HUD)->GetControlUnknown();
    pResetHud->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pGammaLabel = GetDlgItem(IDC_OPT_GAMMA_LABEL)->GetControlUnknown();
    pGammaLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinPanelPtr pOptPanel4 = GetDlgItem(IDC_OPT_PANEL4)->GetControlUnknown();
    pOptPanel4->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pSoundLabel = GetDlgItem(IDC_OPT_SOUND_LABEL)->GetControlUnknown();
    pSoundLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pMusicLabel = GetDlgItem(IDC_OPT_MUSIC_LABEL)->GetControlUnknown();
    pMusicLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinPanelPtr pOptPanel3 = GetDlgItem(IDC_OPT_PANEL3)->GetControlUnknown();
    pOptPanel3->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pControlLabel = GetDlgItem(IDC_OPT_CONTROL_LABEL)->GetControlUnknown();
    pControlLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pInvertYLabel = GetDlgItem(IDC_OPT_INVERT_Y_LABEL)->GetControlUnknown();
    pInvertYLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pThrottleLabel = GetDlgItem(IDC_OPT_THROTTLE_LABEL)->GetControlUnknown();
    pThrottleLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);

    ISkinPanelPtr pPrfPanel = GetDlgItem(IDC_PRF_PANEL)->GetControlUnknown();
    pPrfPanel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pHandleLabel = GetDlgItem(IDC_PRF_HANDLE_LABEL)->GetControlUnknown();
    pHandleLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pSquadLabel = GetDlgItem(IDC_PRF_SQUAD_LABEL)->GetControlUnknown();
    pSquadLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pOldLabel = GetDlgItem(IDC_PRF_OLD_LABEL)->GetControlUnknown();
    pOldLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pNewLabel = GetDlgItem(IDC_PRF_NEW_LABEL)->GetControlUnknown();
    pNewLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinLabelPtr pConfirmLabel = GetDlgItem(IDC_PRF_CONFIRM_LABEL)->GetControlUnknown();
    pConfirmLabel->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinButtonPtr pProfilePassword = GetDlgItem(IDC_SKIN_PROFILE_PASSWORD)->GetControlUnknown();
    pProfilePassword->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinButtonPtr pAddHandle = GetDlgItem(IDC_SKIN_ADD_HANDLE)->GetControlUnknown();
    pAddHandle->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinButtonPtr pOuterchange = GetDlgItem(IDC_SKIN_OUTERCHANGE)->GetControlUnknown();
    pOuterchange->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);
    ISkinButtonPtr pCommit = GetDlgItem(IDC_SKIN_COMMIT)->GetControlUnknown();
    pCommit->raw_ApplySkin(pForm.GetInterfacePtr(), NULL);

    // The skin's text objects: the handle and the version.
    ISkinObjectDisp* pLoginName;
    ISkinObjectDisp* pReleaseInfo;
    pForm->get_SkinObject(&pLoginName);
    pLoginName->raw_FindObject(L"LoginName", &pLoginName);
    pForm->get_SkinObject(&pReleaseInfo);
    pReleaseInfo->raw_FindObject(L"ReleaseInfo", &pReleaseInfo);

    char acText[255];
    WCHAR awcText[LABEL_TEXT_LEN];
    strcpy(acText, g_cLoginInfo.m_cName.Str());
    for (unsigned int i = 0; i < LABEL_TEXT_LEN; i++)
    {
        if (i == LABEL_TEXT_LEN - 1)
            awcText[i] = 0;
        else
            awcText[i] = acText[i];
    }
    pLoginName->put_Text(awcText);

    CStr cVersion;
    cVersion.Format("v%d.%d.%d Beta", g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);
    memset(awcText, 0, sizeof(awcText));
    memset(acText, 0, sizeof(acText));
    strcpy(acText, cVersion.Str());
    for (i = 0; i < LABEL_TEXT_LEN; i++)
    {
        if (i == LABEL_TEXT_LEN - 1)
            awcText[i] = 0;
        else
            awcText[i] = acText[i];
    }
    pReleaseInfo->put_Text(awcText);

    ShowServersPage(SW_SHOW);
    ShowOptionsPage(SW_HIDE);
    ShowProfilePage(SW_HIDE);
    CMyDialog::OnInitDialog();
    SetTimer(STATION_TIMER, 5, NULL);
    return TRUE;
}

// FUNCTION: AOA_2_8_0 0x40a370
// ?OnClickListMode0@CStationDlg@@QAEXXZ
// The three list-mode tabs act as radio buttons: pick the mode, release the others.
void CStationDlg::OnClickListMode0()
{
    if (g_pcAOAStationDlg)
        g_pcAOAStationDlg->SetListMode(0);
    ISkinFormPtr pForm = GetDlgItem(IDC_STATION_SKIN)->GetControlUnknown();
    ISkinButtonPtr pMode1 = GetDlgItem(IDC_SKIN_LIST_MODE1)->GetControlUnknown();
    pMode1->put_Pressed(0);
    ISkinButtonPtr pMode3 = GetDlgItem(IDC_SKIN_LIST_MODE3)->GetControlUnknown();
    pMode3->put_Pressed(0);
}

// FUNCTION: AOA_2_8_0 0x40a540
void CStationDlg::OnClickListMode1()
{
    if (g_pcAOAStationDlg)
        g_pcAOAStationDlg->SetListMode(1);
    ISkinButtonPtr pMode0 = GetDlgItem(IDC_SKIN_LIST_MODE0)->GetControlUnknown();
    pMode0->put_Enabled(0);
    ISkinButtonPtr pMode3 = GetDlgItem(IDC_SKIN_LIST_MODE3)->GetControlUnknown();
    pMode3->put_Enabled(0);
}

// FUNCTION: AOA_2_8_0 0x40a6c0
void CStationDlg::OnClickListMode3()
{
    if (g_pcAOAStationDlg)
        g_pcAOAStationDlg->SetListMode(3);
    ISkinButtonPtr pMode1 = GetDlgItem(IDC_SKIN_LIST_MODE1)->GetControlUnknown();
    pMode1->put_Enabled(0);
    ISkinButtonPtr pMode0 = GetDlgItem(IDC_SKIN_LIST_MODE0)->GetControlUnknown();
    pMode0->put_Enabled(0);
}

// FUNCTION: AOA_2_8_0 0x40a840
HBRUSH CStationDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

// FUNCTION: AOA_2_8_0 0x40a860
void CStationDlg::ShowServersPage(int nCmdShow)
{
    CWnd* pWnd;
    pWnd = GetDlgItem(IDC_SRV_PANEL1);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SRV_PANEL2);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SRV_SELECTED_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SRV_ALL_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SRV_STATION_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SRV_LOGINS_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SKIN_PLAY);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SKIN_BUG_REPORT);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SKIN_QUIT);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SHOW_ONLINE_SELECTED);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SHOW_ONLINE_STATION);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SHOW_ONLINE_ALL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_HANDLE_LIST);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PLAYER_LIST);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SRV_ARENA_PLAYERS);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SRV_TOTAL_PLAYERS2);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SRV_TOTAL_PLAYERS);
    pWnd->ShowWindow(nCmdShow);
}

// FUNCTION: AOA_2_8_0 0x40a9c0
void CStationDlg::ShowOptionsPage(int nCmdShow)
{
    CWnd* pWnd;
    pWnd = GetDlgItem(IDC_OPT_PANEL1);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_PANEL2);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_PANEL3);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_PANEL4);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_DEVICE_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_MODE_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_SAFE_ZONE_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_NEBULAE_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_BILLBOARDING_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_SOUND_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_MUSIC_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_GAMMA_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_CONTROL_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_THROTTLE_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_INVERT_Y_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SKIN_RESET_HUD);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_DEVICE);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_MODE);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_FLIGHT_CONTROL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_THROTTLE_TRIM);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_BACK);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_SIMPLE_SAFE_ZONE);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_BILLBOARDING);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_NEBULAE);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_INVERT_Y);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_SOUND);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_OPT_MUSIC);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_GAMMA_M2);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_GAMMA_M1);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_GAMMA_NORMAL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_GAMMA_P1);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_GAMMA_P2);
    pWnd->ShowWindow(nCmdShow);
}

// FUNCTION: AOA_2_8_0 0x40ac50
void CStationDlg::ShowProfilePage(int nCmdShow)
{
    CWnd* pWnd;
    pWnd = GetDlgItem(IDC_PRF_PANEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_HANDLE_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_SQUAD_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_OLD_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_NEW_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_CONFIRM_LABEL);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SKIN_PROFILE_PASSWORD);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SKIN_ADD_HANDLE);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SKIN_OUTERCHANGE);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_SKIN_COMMIT);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_HANDLE);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_SQUAD);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_OLD_PASSWORD);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_NEW_PASSWORD);
    pWnd->ShowWindow(nCmdShow);
    pWnd = GetDlgItem(IDC_PRF_CONFIRM_PASSWORD);
    pWnd->ShowWindow(nCmdShow);
}

// FUNCTION: AOA_2_8_0 0x40ad90
void CStationDlg::OnClickAddHandle()
{
    if (!g_cLoginInfo.IsOffline())
        SendDlgItemMessage(IDC_ADD_HANDLE, BM_CLICK, 0, 0);
    else
        MessageBox("Not Available Offline", "Ace of Angels");
}

// FUNCTION: AOA_2_8_0 0x40adc0
void CStationDlg::OnClickBugReport()
{
    if (!g_cLoginInfo.IsOffline())
        SendDlgItemMessage(IDC_BUG_REPORT, BM_CLICK, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x40ade0
void CStationDlg::OnClickCommit()
{
    if (!g_cLoginInfo.IsOffline())
        SendDlgItemMessage(IDC_COMMIT, BM_CLICK, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x40ae00
void CStationDlg::OnClickOuterchange()
{
    if (!g_cLoginInfo.IsOffline())
        SendDlgItemMessage(IDC_OUTERCHANGE, BM_CLICK, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x40ae20
void CStationDlg::OnClickPlay()
{
    m_pcChatDlg->ShowWindow(SW_HIDE);
    SendDlgItemMessage(IDC_PLAY, BM_CLICK, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x40ae50
void CStationDlg::OnClickQuit()
{
    SendDlgItemMessage(IDC_QUIT, BM_CLICK, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x40ae70
void CStationDlg::OnClickResetHud()
{
    SendDlgItemMessage(IDC_CHANGE_PASSWORD, BM_CLICK, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x40ae90
void CStationDlg::OnClickProfilePassword()
{
    ISkinButtonPtr pButton = GetDlgItem(IDC_SKIN_PROFILE_PASSWORD)->GetControlUnknown();
    if (!g_cLoginInfo.IsOffline())
    {
        SendDlgItemMessage(IDC_CHANGE_PASSWORD, BM_CLICK, 0, 0);
        pButton->put_Pressed(1);
    }
}

// FUNCTION: AOA_2_8_0 0x40af90
void CStationDlg::OnClose()
{
    g_pcComm->m_bResumeFlight = false;
    g_pcAOAStationDlg->Close();
    EndDialog(IDOK);
    g_bQuit = true;
    DeleteObject(m_hFont);
    m_pcChatDlg->ShowWindow(SW_HIDE);
    CMyDialog::OnClose();
}

// FUNCTION: AOA_2_8_0 0x40afe0
void CStationDlg::OnSetFont(CFont* pFont)
{
    LOGFONT lf;
    pFont->GetLogFont(&lf);
}

// FUNCTION: AOA_2_8_0 0x40b000
void CStationDlg::OnTimer(UINT nIDEvent)
{
    CRect rc;
    GetWindowRect(&rc);
    SetWindowPos(NULL, 0, 0, rc.Width(), rc.Height() + 1, SWP_NOMOVE | SWP_NOZORDER);
    KillTimer(nIDEvent);
}

// TEMPLATE: AOA_2_8_0 0x40b060
// ??1?$auto_ptr@VCStationChatDlg@@@std@@QAE@XZ
// the destructor of <memory>'s auto_ptr, kept out of line for the constructor's unwind
// funclets; the linker folds every auto_ptr<dialog> instance into this copy.

// TEMPLATE: AOA_2_8_0 0x4036b0
// ?_QueryInterface@?$_com_ptr_t@V?$_com_IIID@UISkinForm@@$1?_GUID_972de6c1_8b09_11d2_b652_a1fd6cc34260@@3U__s_GUID@@A@@@@AAEJABQAUIUnknown@@@Z
// comip.h's _com_ptr_t<ISkinForm>::_QueryInterface<IUnknown*>, which the
// inline budget keeps out of line in OnClickSkin. The linker keeps the copy
// from an earlier obj (the squad/roster windows at 0x401000-0x403900).

// Compiled from headers in this file:
// TEMPLATE: AOA_2_8_0 0x4037b0
// ?_QueryInterface@?$_com_ptr_t@V?$_com_IIID@UISkinButton@@$1?_GUID_53fa8d40_2cdd_11d3_9dd0_d3cd4078982a@@3U__s_GUID@@A@@@@AAEJABQAUIUnknown@@@Z

// emitted here from headers
// TEMPLATE: AOA_2_8_0 0x40b080
// ?_QueryInterface@?$_com_ptr_t@V?$_com_IIID@UISkinLabel@@$1?_GUID_53fa8d49_2cdd_11d3_9dd0_d3cd4078982a@@3U__s_GUID@@A@@@@AAEJABQAUIUnknown@@@Z
