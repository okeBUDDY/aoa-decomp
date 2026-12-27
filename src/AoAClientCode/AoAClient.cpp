// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// Application entry: CAoAClientApp and theApp. No __FILE__ reference survives,
// so the file name follows the AppWizard default for the AoAClient project.
#include "StdAfx.h"
#include "LogFile.hpp"     // before anything that pulls in AoAAssert.hpp
#include "AoAClient.h"
#include "AoAMainWnd.h"
#include "LoginDlg.h"
#include "AOAStationDlg.h"
#include "StationDlg.h"
#include "Str.hpp"
#include "AoAScene.h"
#include "Dx7Api.hpp"
#include <process.h>
#include <stdio.h>

#define IDP_SOCKETS_INIT_FAILED 0x68

// CStr's inline destructor (Str.hpp); the out-of-line COMDAT copy the linker
// kept. Every EH unwind funclet that destroys a CStr calls it.
// FUNCTION: AOA_2_8_0 0x517e30
// ??1CStr@@QAE@XZ

extern CLogFile g_cReportLog;               // 0x5e41c8 ("report" log)
// Log callbacks. Both have identical bodies, so the linker folded them into
// one function at 0x448020; separate names keep the two stores as immediates.
void LogCallback(const char* pcLine);
void ReportLogCallback(const char* pcLine);

// SYNTHETIC: AOA_2_8_0 0x407a00
// $E
// SYNTHETIC: AOA_2_8_0 0x407a20
// $E
// GLOBAL: AOA_2_8_0 0x5e2d48
CAoAClientApp theApp;

/////////////////////////////////////////////////////////////////////////////

// FUNCTION: AOA_2_8_0 0x407a40
// ?_GetBaseMessageMap@CAoAClientApp@@KGPBUAFX_MSGMAP@@XZ
// FUNCTION: AOA_2_8_0 0x407a50
// ?GetMessageMap@CAoAClientApp@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CAoAClientApp, CWinApp)
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x407a30
// ??1CAoAClientApp@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x407a80
// ??_GCAoAClientApp@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x407a60
CAoAClientApp::CAoAClientApp()
{
    m_hIcon = NULL;
}
// GLOBAL: AOA_2_8_0 0x5e2e10
CStationDlg* g_pStationDlg = NULL;
// GLOBAL: AOA_2_8_0 0x5e2e14
CLoginDlg* g_pLoginDlg = NULL;

// FUNCTION: AOA_2_8_0 0x407aa0
BOOL CAoAClientApp::InitInstance()
{
    if (!AfxSocketInit())
    {
        AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
        return FALSE;
    }

    AfxEnableControlContainer();
    Enable3dControls();
    SetRegistryKey("Ace of Angels");

    g_hInstance = AfxGetInstanceHandle();
    g_bQuit = false;

    g_cLog.SetFlags(5);
    g_cLog.RotateLogs("aoa", "Logs", 3);
    g_cLog.m_pfnCallback = LogCallback;
    g_cLog.Printf("Entering Ace of Angels runtime client ver(%d.%d.%d).",
                  g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);

    g_cReportLog.SetFlags(5);
    g_cReportLog.RotateLogs("report", "Logs", 3);
    g_cReportLog.m_pfnCallback = ReportLogCallback;

    CStr cCmdLine(m_lpCmdLine);
    if (cCmdLine.Compare("autologin", false))
        g_bAutoLogin = true;

    CStr cName("Ace of Angels");
    CStr cTitle;
    cTitle.Format("%s v%d.%d.%d", cName.Str(),
                  g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);

    CMainFrame* pMainWnd = new CMainFrame;
    m_pMainWnd = pMainWnd;
    CRect rc(-1, -1, 1, 1);
    pMainWnd->CreateEx(0, AfxRegisterWndClass(CS_DBLCLKS), NULL,
                       WS_POPUP | WS_SYSMENU, rc, NULL, 0, NULL);

    m_hIcon = LoadIcon("AOA_ICON");
    pMainWnd->SetIcon(m_hIcon, TRUE);
    pMainWnd->SetIcon(m_hIcon, FALSE);
    pMainWnd->SetWindowText(cTitle.m_pcStr);
    pMainWnd->ShowWindow(SW_SHOW);
    pMainWnd->SetFocus();
    pMainWnd->UpdateWindow();
    g_hMain = pMainWnd->m_hWnd;

    cTitle.Format("Ace of Angels (v%d.%d.%d Beta)",
                  g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);

    g_pLoginDlg = new CLoginDlg(IDD_LOGIN, pMainWnd);
    int nResult = g_pLoginDlg->DoModal();
    if (nResult && !g_bQuit)
    {
        g_pStationDlg = new CStationDlg;
        static_cast<CMyDialog*>(g_pStationDlg)->Create(IDD_STATION, pMainWnd);
        g_pStationDlg->SetActiveWindow();
    }

    return TRUE;
}

extern bool g_bAppActive;       // 0x5e3514 set by the main window proc on WM_ACTIVATEAPP
void FreeAppResources();        // 0x448770

#define SAFE_DELETE(p) { if (p) { delete (p); (p) = NULL; } }

// FUNCTION: AOA_2_8_0 0x407e10
int CAoAClientApp::Run()
{
    LARGE_INTEGER liNow;
    LARGE_INTEGER liLast;
    LARGE_INTEGER liFreq;
    if (!QueryPerformanceFrequency(&liFreq))
        return -1;

    __int64 iPeriod = liFreq.QuadPart * 10 / 1000;    // 10 ms
    QueryPerformanceCounter(&liLast);

    MSG msg;
    while (!g_bQuit)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                break;
            if (g_pStationDlg && g_pStationDlg->m_hWnd &&
                IsDialogMessage(g_pStationDlg->m_hWnd, &msg))
                continue;
            if (g_cAOAChatDlg.m_hWnd && IsDialogMessage(g_cAOAChatDlg.m_hWnd, &msg))
                continue;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else if (g_bAppActive && g_cAOAStationDlg.m_bInArena)
        {
            QueryPerformanceCounter(&liNow);
            if (liNow.QuadPart - liLast.QuadPart >= iPeriod)
            {
                bool bOk = g_pcScene->Frame();
                if (!bOk && !g_bQuit && g_pcScene)
                {
                    g_pcScene->Release();
                    g_pcScene->Unlink(0);
                    SAFE_DELETE(g_pcScene);
                    g_pcScene = new CAoAScene;
                    g_pcGfx->Setup(NULL, NULL);
                    ::ShowWindow(g_hMain, SW_MINIMIZE);
                    ::InvalidateRect(NULL, NULL, TRUE);
                    g_cAOAStationDlg.Activate();
                    g_cAOAStationDlg.Show();
                    ::SetFocus(g_hMain);
                    ::SetFocus(g_cAOAStationDlg.m_hWnd);
                }
                liLast = liNow;
            }
        }
    }

    int iRet = msg.wParam;
    g_cLog.Printf("(LoginTrace) ending game loop");

    char szExe[32] = {0};
    char szArg1[32] = {0};
    char szArg2[32] = {0};
    sprintf(szExe, g_pcScene->m_szUpdateExe);
    sprintf(szArg1, g_pcScene->m_szUpdateArg1);
    sprintf(szArg2, g_pcScene->m_szUpdateArg2);

    SAFE_DELETE(g_pStationDlg);
    if (m_hIcon)
        DestroyIcon(m_hIcon);

    g_cLog.Printf("");
    g_cLog.Printf("AOA: Shutting Down.");
    FreeAppResources();
    ::ShowWindow(g_hMain, SW_HIDE);
    ::InvalidateRect(NULL, NULL, TRUE);
    SAFE_DELETE(g_pLoginDlg);
    if (m_pMainWnd && m_pMainWnd->m_hWnd)
        m_pMainWnd->DestroyWindow();

    if (szExe[0])
        _execl(szExe, szExe, szArg1, szArg2, NULL);

    return iRet;
}
