// Station (lobby) dialog. The original file name is unknown.
#include "StdAfx.h"
#include "ActiveSkin.h"
#include "StationDlg.h"
#include "ClientComm.h"
#include "AoAClient.h"

// FUNCTION: 0x408780
CStationDlg::CStationDlg()
    : CMyDialog(0),
      m_pcChatDlg(new CStationChatDlg(NULL)),
      m_pcChildB(new CStationChildB(NULL))
{
}

// FUNCTION: 0x408850 ??_GCStationDlg@@UAEPAXI@Z

// FUNCTION: 0x408870 ??1CStationDlg@@UAE@XZ
// Compiler-generated: an implicit destructor has no vtable store at its start.

// FUNCTION: 0x408910 ?GetMessageMap@CStationDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CStationDlg, CMyDialog)
    ON_WM_CTLCOLOR()
    ON_WM_CLOSE()
    ON_WM_TIMER()
END_MESSAGE_MAP()

// FUNCTION: 0x408920
LRESULT CStationDlg::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT lResult = StationDlgProc(m_hWnd, message, wParam, lParam);
    if (lResult == -1)
        lResult = CMyDialog::WindowProc(message, wParam, lParam);
    return lResult;
}

#define IDC_STATION_SKIN    0x504   // ActiveSkin form control
#define IDC_HANDLE_LIST     0x3e8   // list view of the player's handles
#define IDC_MESSAGES        0x443
#define DISPID_SKIN_CLICK   5       // _ISkinFormEvents::Click

// FUNCTION: 0x408960 ?GetEventSinkMap@CStationDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
// The original map also has dispid-1 entries for controls 0x509-0x538
// (handlers 0x40a370-0x40ae90), not written yet.
BEGIN_EVENTSINK_MAP(CStationDlg, CMyDialog)
    ON_EVENT(CStationDlg, IDC_STATION_SKIN, DISPID_SKIN_CLICK, OnClickSkin, VTS_DISPATCH)
END_EVENTSINK_MAP()

// FUNCTION: 0x408970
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
            m_pcChildB->Create(IDD_STATION_SQUADS, this);
            m_pcChildB->ShowWindow(SW_SHOW);
        }
    }
    if (SkinObject == pMissions)
        MessageBox("Missions not yet implemented", "Ace of Angels");
    if (SkinObject == pMessages)
        SendDlgItemMessage(IDC_MESSAGES, BM_CLICK, 0, 0);
    if (SkinObject == pChat)
        m_pcChatDlg->ShowWindow(SW_SHOW);
}

// FUNCTION: 0x40a840
HBRUSH CStationDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    return CDialog::OnCtlColor(pDC, pWnd, nCtlColor);
}

// FUNCTION: 0x40af90
void CStationDlg::OnClose()
{
    g_pClientComm->m_bUnk11f9 = false;
    g_pAOAStationDlg->Close();
    EndDialog(IDOK);
    g_bQuit = true;
    DeleteObject(m_hBackground);
    m_pcChatDlg->ShowWindow(SW_HIDE);
    CMyDialog::OnClose();
}

// FUNCTION: 0x40afe0
void CStationDlg::OnSetFont(CFont* pFont)
{
    LOGFONT lf;
    pFont->GetLogFont(&lf);
}

// FUNCTION: 0x40b000
void CStationDlg::OnTimer(UINT nIDEvent)
{
    CRect rc;
    GetWindowRect(&rc);
    SetWindowPos(NULL, 0, 0, rc.Width(), rc.Height() + 1, SWP_NOMOVE | SWP_NOZORDER);
    KillTimer(nIDEvent);
}

// FUNCTION: 0x4036b0 ?_QueryInterface@?$_com_ptr_t@V?$_com_IIID@UISkinForm@@$1?_GUID_972de6c1_8b09_11d2_b652_a1fd6cc34260@@3U__s_GUID@@A@@@@AAEJABQAUIUnknown@@@Z
// comip.h's _com_ptr_t<ISkinForm>::_QueryInterface<IUnknown*>, which the
// inline budget keeps out of line in OnClickSkin. The linker keeps the copy
// from an earlier obj (the squad/roster windows at 0x401000-0x403900).
