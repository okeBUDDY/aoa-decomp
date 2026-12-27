// The Outerchange window. The obj starts at 0x47a3e0; its file name is a
// placeholder.
#include "StdAfx.h"
#include "AoAGame.h"
#include "ClientComm.h"
#include "AoAAssert.hpp"
#include "OCBankDlg.hpp"
#include "OCHangerDlg.hpp"
#include "OCStoreDlg.hpp"
#include "OuterchangeDlg.hpp"

#define IDC_OC_TAB          0x498
#define IDC_OC_PROGRESS     0x4f4
#define IDC_OC_STOP         0x4f5
#define IDC_OC_REFRESH      0x53c

#define SAFE_DELETE(p) { if (p) { delete (p); (p) = NULL; } }

// GLOBAL: AOA_2_8_0 0x5e3840
COuterchangeDlg* g_pcOuterchangeDlg;
// GLOBAL: AOA_2_8_0 0x5e3844
COCProgressDlg*  g_pcProgressDlg;

BOOL CALLBACK OuterchangeMainProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
BOOL CALLBACK OCProgressProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

inline void COCProgressDlg::Create(HWND hParent, int iReplies)
{
    m_iExpected = iReplies;
    g_pcProgressDlg = this;
    m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE), MAKEINTRESOURCE(IDD_OC_PROGRESS),
                          NULL, OCProgressProc);
    OnReply();
}

// FUNCTION: AOA_2_8_0 0x47a3e0
// ??0COuterchangeDlg@@QAE@XZ
COuterchangeDlg::COuterchangeDlg()
{
    m_hWnd = NULL;
    m_pcBank = new COCBankDlg;
    m_pcHanger = new COCHangerDlg;
    m_pcStore = new COCStoreDlg;
    m_pcProgress = new COCProgressDlg;
}

// FUNCTION: AOA_2_8_0 0x47a4d0
// ??1COuterchangeDlg@@QAE@XZ
COuterchangeDlg::~COuterchangeDlg()
{
    SetCursor(CopyCursor(m_hArrow));
    if (m_hFont)
        DeleteObject(m_hFont);
    m_hWnd = NULL;
    SAFE_DELETE(m_pcBank);
    SAFE_DELETE(m_pcHanger);
    SAFE_DELETE(m_pcStore);
    SAFE_DELETE(m_pcProgress);
}

// FUNCTION: AOA_2_8_0 0x47a590
// ?OnChanged@COuterchangeDlg@@UAEXXZ
void COuterchangeDlg::OnChanged()
{
    SAFE_DELETE(m_pcProgress);
    m_pcProgress = new COCProgressDlg;
    m_pcProgress->Create(m_hWnd, 12);
    m_pcProgress->Show();
    g_pcComm->m_pcOCHdlr->RequestCredits(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestShips(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestInventory(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 1);
    g_pcComm->m_pcOCHdlr->RequestTransactions(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestOwned(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 1);
    g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 1);
    g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 2);
    g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 3);
    g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 4);
    g_pcComm->m_pcOCHdlr->RequestConfigItems(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestConfigs(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestMounts();
}

// FUNCTION: AOA_2_8_0 0x47a7d0
// ?Open@COuterchangeDlg@@QAEXPBDPAUHWND__@@H@Z
void COuterchangeDlg::Open(const char* pcTitle, HWND hParent, int iArg)
{
    if (!m_hWnd)
    {
        g_pcOuterchangeDlg = this;
        m_hWnd = CreateDialog((HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE), MAKEINTRESOURCE(IDD_OC_MAIN),
                              NULL, OuterchangeMainProc);
    }
}

// FUNCTION: AOA_2_8_0 0x47a810
// ?OnInitDialog@COuterchangeDlg@@QAEXPAUHWND__@@@Z
void COuterchangeDlg::OnInitDialog(HWND hWnd)
{
    TCITEM sTab;
    m_hWnd = hWnd;
    g_pcComm->m_pcOCHdlr->AddListener(this);
    m_hArrow = LoadCursor(NULL, IDC_ARROW);
    m_hWait = LoadCursor(NULL, IDC_WAIT);
    m_hTab = GetDlgItem(m_hWnd, IDC_OC_TAB);

    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "My Account";
    sTab.lParam = 1;
    TabCtrl_InsertItem(m_hTab, 0, &sTab);
    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Store";
    sTab.lParam = 2;
    TabCtrl_InsertItem(m_hTab, 1, &sTab);
    memset(&sTab, 0, sizeof(sTab));
    sTab.mask = TCIF_TEXT | TCIF_PARAM;
    sTab.pszText = "Hanger";
    sTab.lParam = 3;
    TabCtrl_InsertItem(m_hTab, 2, &sTab);

    m_pcBank->Create(NULL, m_hWnd, 0);
    m_pcBank->Show();
    m_pcHanger->Create(NULL, m_hWnd, 0);
    m_pcHanger->Hide();
    m_pcStore->Create(NULL, m_hWnd, 0);
    m_pcStore->Hide();
    SendMessage(m_hWnd, WM_SETFONT, (WPARAM)m_hFont, TRUE);

    m_pcProgress->Create(m_hWnd, 15);
    m_pcProgress->Show();
    g_pcComm->m_pcOCHdlr->RequestCredits(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestShips(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestInventory(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 1);
    g_pcComm->m_pcOCHdlr->RequestTransactions(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 1);
    g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 2);
    g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 3);
    g_pcComm->m_pcOCHdlr->RequestStore(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 4);
    g_pcComm->m_pcOCHdlr->RequestOwned(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId, 1);
    g_pcComm->m_pcOCHdlr->RequestGunList();
    g_pcComm->m_pcOCHdlr->RequestMissileList();
    g_pcComm->m_pcOCHdlr->RequestConfigItems(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestConfigs(g_pcWorld->m_acSelf[0].GetPlayer()->m_dwId);
    g_pcComm->m_pcOCHdlr->RequestMounts();
}

// FUNCTION: AOA_2_8_0 0x47ab80
// ?Show@COuterchangeDlg@@QAEXXZ
void COuterchangeDlg::Show()
{
    if (m_hWnd)
        ShowWindow(m_hWnd, SW_SHOW);
}

inline void COuterchangeDlg::OnTab()
{
    int iTab = TabCtrl_GetCurSel(m_hTab);
    if (iTab == 0)
    {
        m_pcBank->Show();
        m_pcHanger->Hide();
        m_pcStore->Hide();
    }
    else if (iTab == 1)
    {
        m_pcBank->Hide();
        m_pcHanger->Hide();
        m_pcStore->Show();
    }
    else if (iTab == 2)
    {
        m_pcBank->Hide();
        m_pcHanger->Show();
        m_pcStore->Hide();
    }
}

inline void COuterchangeDlg::OnClose()
{
    SetCursor(CopyCursor(m_hArrow));
    if (m_hFont)
        DeleteObject(m_hFont);
}

// FUNCTION: AOA_2_8_0 0x47aba0
// ?OuterchangeMainProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK OuterchangeMainProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_NOTIFY:
        if (wParam == IDC_OC_TAB && ((NMHDR*)lParam)->code == TCN_SELCHANGE && g_pcOuterchangeDlg)
            g_pcOuterchangeDlg->OnTab();
        return TRUE;
    case WM_INITDIALOG:
        if (g_pcOuterchangeDlg)
            g_pcOuterchangeDlg->OnInitDialog(hWnd);
        return FALSE;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hWnd, 1);
        return FALSE;
    case WM_COMMAND:
        if (wId == IDC_OC_REFRESH && wNotify == 0)
        {
            if (g_pcOuterchangeDlg)
                g_pcOuterchangeDlg->OnChanged();
        }
        // the original goes on into WM_CLOSE here
    case WM_CLOSE:
        if (g_pcOuterchangeDlg)
            g_pcOuterchangeDlg->OnClose();
        return FALSE;
    }
    return FALSE;
}

// FUNCTION: AOA_2_8_0 0x47ad10
// ?Detach@COCProgressDlg@@QAEXXZ
void COCProgressDlg::Detach()
{
    if (g_pcComm)
        g_pcComm->m_pcOCHdlr->RemoveListener(this);
}

// FUNCTION: AOA_2_8_0 0x47ad30
// ?OnReply@COCProgressDlg@@UAEXXZ
void COCProgressDlg::OnReply()
{
    m_iReplies++;
    SendMessage(GetDlgItem(m_hWnd, IDC_OC_PROGRESS), PBM_SETPOS, m_iReplies, 0);
    if (m_iReplies == m_iExpected)
        EndDialog(m_hWnd, 1);
}

// FUNCTION: AOA_2_8_0 0x47ad80
// ?OnStep@COCProgressDlg@@UAEXE@Z
void COCProgressDlg::OnStep(BYTE byStep)
{
    if (byStep == 3)
        OnReply();
}

inline void COCProgressDlg::OnInitDialog(HWND hWnd)
{
    m_hWnd = hWnd;
    g_pcComm->m_pcOCHdlr->AddListener(this);
    SendMessage(GetDlgItem(m_hWnd, IDC_OC_PROGRESS), PBM_SETRANGE, 0, MAKELPARAM(0, m_iExpected));
    SendMessage(GetDlgItem(m_hWnd, IDC_OC_PROGRESS), PBM_SETPOS, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x47ad90
// ?OCProgressProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK OCProgressProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    WORD wId = LOWORD(wParam);
    WORD wNotify = HIWORD(wParam);
    switch (uMsg)
    {
    case WM_INITDIALOG:
        if (g_pcProgressDlg)
            g_pcProgressDlg->OnInitDialog(hWnd);
        return FALSE;
    case WM_CLOSE:
        if (g_pcProgressDlg)
            g_pcProgressDlg->Detach();
        return FALSE;
    case WM_COMMAND:
        if (wId == IDC_OC_STOP && wNotify == 0 && g_pcProgressDlg)
            EndDialog(g_pcProgressDlg->m_hWnd, 1);
        return FALSE;
    case WM_SYSCOMMAND:
        if (wParam == SC_CLOSE)
            EndDialog(hWnd, 1);
        return FALSE;
    }
    return FALSE;
}
