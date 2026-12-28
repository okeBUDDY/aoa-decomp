// Application entry: CAoAClientApp and theApp. No __FILE__ reference survives,
// so the file name follows the AppWizard default for the AoAClient project.
// clang-format off: the headers need each other in this order
#include "StdAfx.h"
#include "LogFile.hpp"  // before anything that pulls in AoAAssert.hpp
// clang-format on
#include "AoAClient.h"
#include <process.h>
#include <stdio.h>
#include "AOAStationDlg.h"
#include "AoAMainWnd.h"
#include "AoAScene.h"
#include "Dx7Api.hpp"
#include "LoginDlg.h"
#include "StationDlg.h"
#include "Str.hpp"

#define LOG_FILES_KEPT 3  // old ones in the folder Logs
// ms from one picture to the next at least
#if AOA_VERSION >= AOA_2_9_2
#define FRAME_TIME 16
#else
#define FRAME_TIME 10
#endif
#define IDP_SOCKETS_INIT_FAILED 0x68

// CStr's inline destructor (Str.hpp); the out-of-line COMDAT copy the linker
// kept. Every EH unwind funclet that destroys a CStr calls it.
// FUNCTION: AOA_2_8_0 0x517E30
// ??1CStr@@QAE@XZ

extern CLogFile g_cReportLog;  // 0x5E41C8 ("report" log)
// Log callbacks. Both have identical bodies, so the linker folded them into
// one function at 0x448020; separate names keep the two stores as immediates.
void LogCallback(const char* pcLine);
void ReportLogCallback(const char* pcLine);

// SYNTHETIC: AOA_2_8_0 0x407A00
// $E
// SYNTHETIC: AOA_2_8_0 0x407A20
// $E
// GLOBAL: AOA_2_8_0 0x5E2D48
CAoAClientApp theApp;

/////////////////////////////////////////////////////////////////////////////

// FUNCTION: AOA_2_8_0 0x407A40
// ?_GetBaseMessageMap@CAoAClientApp@@KGPBUAFX_MSGMAP@@XZ
// FUNCTION: AOA_2_8_0 0x407A50
// ?GetMessageMap@CAoAClientApp@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CAoAClientApp, CWinApp)
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x407A30
// ??1CAoAClientApp@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x407A80
// ??_GCAoAClientApp@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x407A60
CAoAClientApp::CAoAClientApp() { m_hIcon = NULL; }
// GLOBAL: AOA_2_8_0 0x5E2E10
CStationDlg* g_pStationDlg = NULL;
// GLOBAL: AOA_2_8_0 0x5E2E14
CLoginDlg* g_pLoginDlg = NULL;

// Starts the log files and the hidden main window, then shows the login dialog.
// After a login the station dialog is opened; Run does the rest.
// FUNCTION: AOA_2_8_0 0x407AA0
// ?InitInstance@CAoAClientApp@@UAEHXZ
BOOL CAoAClientApp::InitInstance() {
  if (!AfxSocketInit()) {
    AfxMessageBox(IDP_SOCKETS_INIT_FAILED);
    return FALSE;
  }

  AfxEnableControlContainer();
#if AOA_VERSION < AOA_2_9_2
  Enable3dControls();
#endif
  SetRegistryKey("Ace of Angels");

  g_hInstance = AfxGetInstanceHandle();
  g_bQuit = false;

  g_cLog.SetFlags(LOG_OVERWRITE | LOG_MILLISEC);
  g_cLog.RotateLogs("aoa", "Logs", LOG_FILES_KEPT);
  g_cLog.m_pfnCallback = LogCallback;
  g_cLog.Printf("Entering Ace of Angels runtime client ver(%d.%d.%d).",
                g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);

  g_cReportLog.SetFlags(LOG_OVERWRITE | LOG_MILLISEC);
  g_cReportLog.RotateLogs("report", "Logs", LOG_FILES_KEPT);
  g_cReportLog.m_pfnCallback = ReportLogCallback;

  CStr cCmdLine(m_lpCmdLine);
  if (cCmdLine.Compare("autologin", false)) g_bAutoLogin = true;

  CStr cName("Ace of Angels");
  CStr cTitle;
  cTitle.Format("%s v%d.%d.%d", cName.Str(), g_iVersionMajor, g_iVersionMinor,
                g_iVersionBuild);

  CMainFrame* pMainWnd = new CMainFrame;
  m_pMainWnd = pMainWnd;
  CRect rc(-1, -1, 1, 1);
  pMainWnd->CreateEx(0u, AfxRegisterWndClass(CS_DBLCLKS), NULL,
                     WS_POPUP | WS_SYSMENU, rc, NULL, 0u, NULL);

  m_hIcon = LoadIcon("AOA_ICON");
  pMainWnd->SetIcon(m_hIcon, TRUE);
  pMainWnd->SetIcon(m_hIcon, FALSE);
  pMainWnd->SetWindowText(cTitle.m_pcStr);
  pMainWnd->ShowWindow(SW_SHOW);
  pMainWnd->SetFocus();
  pMainWnd->UpdateWindow();
  g_hMain = pMainWnd->m_hWnd;

  cTitle.Format("Ace of Angels (v%d.%d.%d Beta)", g_iVersionMajor,
                g_iVersionMinor, g_iVersionBuild);

  g_pLoginDlg = new CLoginDlg(IDD_LOGIN, pMainWnd);
  int iResult = g_pLoginDlg->DoModal();
  if (iResult && !g_bQuit) {
    g_pStationDlg = new CStationDlg;
    static_cast<CMyDialog*>(g_pStationDlg)->Create(IDD_STATION, pMainWnd);
    g_pStationDlg->SetActiveWindow();
  }

  return TRUE;
}

// 0x5E3514 set by the main window proc on WM_ACTIVATEAPP
extern bool g_bAppActive;

// The main loop. While the player is in an arena, the time between two messages
// goes to the scene, one frame per FRAME_TIME. When a frame ends the scene, a
// new one is made and the station dialog comes back. After the loop everything
// is freed, and an updater that the server has named is started.
// FUNCTION: AOA_2_8_0 0x407E10
// ?Run@CAoAClientApp@@UAEHXZ
int CAoAClientApp::Run() {
#if AOA_VERSION >= AOA_2_9_2
  MSG msg;
  msg.wParam = 0u;
#endif
  LARGE_INTEGER liNow;
  LARGE_INTEGER liLast;
  LARGE_INTEGER liFreq;
  if (!QueryPerformanceFrequency(&liFreq)) return -1;

  __int64 iPeriod = liFreq.QuadPart * FRAME_TIME / MS_PER_SECOND;
  QueryPerformanceCounter(&liLast);

#if AOA_VERSION < AOA_2_9_2
  MSG msg;
#endif
  while (!g_bQuit) {
    if (PeekMessage(&msg, NULL, 0u, 0u, PM_REMOVE)) {
      if (msg.message == WM_QUIT) break;
      if (g_pStationDlg && g_pStationDlg->m_hWnd &&
          IsDialogMessage(g_pStationDlg->m_hWnd, &msg))
        continue;
      if (g_cAOAChatDlg.m_hWnd && IsDialogMessage(g_cAOAChatDlg.m_hWnd, &msg))
        continue;
      TranslateMessage(&msg);
      DispatchMessage(&msg);
    } else if (g_bAppActive && g_cAOAStationDlg.m_bInArena) {
      QueryPerformanceCounter(&liNow);
      if (liNow.QuadPart - liLast.QuadPart >= iPeriod) {
        bool bOk = g_pcScene->Frame();
        if (!bOk && !g_bQuit && g_pcScene) {
          g_pcScene->Release();
          g_pcScene->Unlink(0u);
          SAFE_DELETE(g_pcScene);
          g_pcScene = new CAOAScene;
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

  int iExitCode = msg.wParam;
  g_cLog.Printf("(LoginTrace) ending game loop");

  char szExe[NAME_LEN] = {0};
  char szPackedExe[NAME_LEN] = {0};
  char szTarget[NAME_LEN] = {0};
  sprintf(szExe, g_pcScene->m_szUpdateExe);
  sprintf(szPackedExe, g_pcScene->m_szUpdatePackedExe);
  sprintf(szTarget, g_pcScene->m_szUpdateTarget);

  SAFE_DELETE(g_pStationDlg);
  if (m_hIcon) DestroyIcon(m_hIcon);

  g_cLog.Printf("");
  g_cLog.Printf("AOA: Shutting Down.");
  FreeAppResources();
  ::ShowWindow(g_hMain, SW_HIDE);
  ::InvalidateRect(NULL, NULL, TRUE);
  SAFE_DELETE(g_pLoginDlg);
  if (m_pMainWnd && m_pMainWnd->m_hWnd) m_pMainWnd->DestroyWindow();

  if (szExe[0]) _execl(szExe, szExe, szPackedExe, szTarget, NULL);

  return iExitCode;
}
