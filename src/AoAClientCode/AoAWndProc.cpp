// The game window procedure. The original file name is unknown: the code sits
// between AoA_Input_Proc.cpp and AoA_PrefChange.cpp, after the login procs.
// CMainFrame::DefWindowProc forwards here, which handles
// itself what this one doesn't.

// the headers below need these first
#include "StdAfx.h"

#include "LogFile.hpp"
#include "Random.hpp"
#include "Timer.hpp"
#pragma hdrstop
#include "AOAStationDlg.h"
#include "AoAClient.h"
#include "AoAGame.h"
#include "AoAMainWnd.h"
#if AOA_VERSION >= AOA_2_9_2
#include "Localization.hpp"
#include "MissionProcessHdlr.hpp"
#endif
#include "AoAScene.h"
#include "AoA_Gunshot.hpp"
#include "ClientComm.h"
#include "Joystick.hpp"
#include "Params.hpp"

// Bytes of a block that only moves what is allocated behind it (its size is a
// matter of chance)
#define HEAP_SHIFT_MIN 500
#define HEAP_SHIFT_MAX 5000
#define JOYSTICK_RANGE 100     // of an axis to each side
#define JOYSTICK_DEAD_ZONE 10  // in percent

#define WM_AOA_SOCKET 0x800Au  // async socket notification for the client comm

// GLOBAL: AOA_2_8_0 0x5E34D4
HWND g_hMain;
// GLOBAL: AOA_2_8_0 0x5E34D8
HINSTANCE g_hInstance;
// 0x5E34DC nothing in the exe refers to it
DWORD g_dwUnread;
// GLOBAL: AOA_2_8_0 0x5E34E0
CFlightEngine* g_pcFlightEngine;
DWORD g_dwUnused11;  // 0x5E34E4 nothing in the exe refers to it
DWORD g_dwUnused10;  // 0x5E34E8 nothing in the exe refers to it
// GLOBAL: AOA_2_8_0 0x5E34EC
CRandom* g_pcRandom;
#if AOA_VERSION >= AOA_2_9_2
// GLOBAL: AOA_2_9_2 0x5E6DE4
CLocalization* g_pcLocalization;
// GLOBAL: AOA_2_9_2 0x5E6DF4
CMissionProcessHdlr* g_pcMissionHdlr;
#endif
// GLOBAL: AOA_2_8_0 0x5E34F0
CAOASound* g_pcSound;
#if AOA_VERSION < AOA_2_8_2
// GLOBAL: AOA_2_8_0 0x5E34F4
CAOAWorld* g_pcWorld;
#endif
// a block of random size that shifts the heap
// GLOBAL: AOA_2_8_0 0x5E34F8
BYTE* g_pabShiftHeap;
// GLOBAL: AOA_2_8_0 0x5E34FC
CGunshot* g_pcGunShotsMgr;
// GLOBAL: AOA_2_8_0 0x5E3500
CClientComm* g_pcComm;
// GLOBAL: AOA_2_8_0 0x5E3504
HWND g_hResDlg;  // the resource update dialog while it is open
int g_iUnused;   // 0x5E3508 nothing in the exe refers to it
// GLOBAL: AOA_2_8_0 0x5E350C
CTimer* g_pcTime;
// GLOBAL: AOA_2_8_0 0x5E3514
bool g_bAppActive = false;
// GLOBAL: AOA_2_8_0 0x5E3515
bool g_bQuit = false;
// GLOBAL: AOA_2_8_0 0x5E3516
bool g_bAutoLogin = false;

void InitAppResources();  // 0x4483A0

#if AOA_VERSION >= AOA_2_9_2
typedef char CheckScene[sizeof(CAOAScene) == 0x1C8u ? 1 : -1];
#elif AOA_VERSION >= AOA_2_8_2
typedef char CheckScene[sizeof(CAOAScene) == 0x1B8u ? 1 : -1];
#else
typedef char CheckScene[sizeof(CAOAScene) == 0x1C0u ? 1 : -1];
#endif
#if AOA_VERSION >= AOA_2_9_2
typedef char CheckClientComm[sizeof(CClientComm) == 0x1468u ? 1 : -1];
#else
typedef char CheckClientComm[sizeof(CClientComm) == 0x12C0u ? 1 : -1];
#endif

// What the new Win32 program of Visual C++ 6.0 has in its resources
#define MAIN_NAME_LEN 100
#define IDS_MAIN_TITLE 103
#define IDS_MAIN_CLASS 109
#define IDR_MAIN_KEYS 109

// GUESS: the next three are not in the exe, the linker dropped them. Known
// from: the places of CreateWindowExA and RegisterClassA among the exe's
// imports, and by the order of its import table seven more of USER32.dll that
// were dropped with them, and the name of COMCTL32.dll without an import. Made
// up: the rest. A new Win32 program of Visual C++ calls just seven that the exe
// doesn't import, the ones below.
HWND MakeGameWindow() {
  char acClass[MAIN_NAME_LEN], acTitle[MAIN_NAME_LEN];
  LoadString(g_hInstance, IDS_MAIN_CLASS, acClass, MAIN_NAME_LEN);
  LoadString(g_hInstance, IDS_MAIN_TITLE, acTitle, MAIN_NAME_LEN);
  WNDCLASS sOldClass;
  memset(&sOldClass, 0, sizeof(sOldClass));
  sOldClass.lpfnWndProc = AoAWndProc;
  sOldClass.hInstance = g_hInstance;
  sOldClass.lpszClassName = acClass;
  WNDCLASSEX sClass;
  memset(&sClass, 0, sizeof(sClass));
  sClass.cbSize = sizeof(sClass);
  sClass.lpfnWndProc = AoAWndProc;
  sClass.hInstance = g_hInstance;
  sClass.lpszClassName = acClass;
  InitCommonControls();
  if (!RegisterClassEx(&sClass)) RegisterClass(&sOldClass);
  return CreateWindow(acClass, acTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, 0,
                      CW_USEDEFAULT, 0, NULL, NULL, g_hInstance, NULL);
}

bool TranslateKeys(MSG* psMsg) {
  HACCEL hKeys = LoadAccelerators(g_hInstance, MAKEINTRESOURCE(IDR_MAIN_KEYS));
  return TranslateAccelerator(psMsg->hwnd, hKeys, psMsg) != 0;
}

void PaintGameWindow(HWND hWnd) {
  PAINTSTRUCT sPaint;
  if (!BeginPaint(hWnd, &sPaint)) PostQuitMessage(0);
  EndPaint(hWnd, &sPaint);
}

// Empty in the original. The exe has them here, joined with other empty
// functions at 0x448020.
void LogCallback(const char* pcLine) {}

void ReportLogCallback(const char* pcLine) {}

// FUNCTION: AOA_2_8_0 0x448030
LRESULT CALLBACK AoAWndProc(HWND hWnd, UINT message, WPARAM wParam,
                            LPARAM lParam) {
  switch (message) {
    case WM_CREATE:
      g_hMain = hWnd;
      InitAppResources();
      return 0;

    case WM_MOVE:
      if (g_pcScene != NULL) {
        g_pcScene->m_pcWndMgr->OnMove(LOWORD(lParam), HIWORD(lParam));
        return 0;
      }
      break;

    case WM_ACTIVATE:
      if (g_pcComm != NULL) g_pcComm->m_hActiveWnd = hWnd;
      if (LOWORD(wParam) == WA_INACTIVE) {
        if (g_pcScene != NULL && !g_bQuit) {
          g_pcScene->StartWakeupTimer();
          if (g_pcScene->m_pcGfx->m_bActive) {
            ClipCursor(NULL);
            ReleaseCapture();
            return 0;
          }
        }
      } else {
        ShowWindow(g_hMain, SW_RESTORE);
        if (g_pcScene != NULL && !g_bQuit) {
          if (g_pcScene->m_pcGfx->m_bActive) SetCapture(g_hMain);
          g_pcScene->EndWakeupTimer();
          return 0;
        }
      }
      break;

    case WM_CLOSE:
      g_bQuit = true;
      return 0;

    case WM_ACTIVATEAPP:
      g_bAppActive = wParam != 0u;
      if (!g_bQuit && g_bAppActive == true) {
        g_pcScene->Restore();
        return 0;
      }
      break;

    case WM_SETCURSOR:
      return TRUE;

    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_CHAR:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
      g_pcScene->OnKey(message, wParam, lParam);
      return 0;

    case WM_SYSCHAR:
      return 0;

    case WM_MOUSEMOVE: {
      POINT pt;
      pt.x = LOWORD(lParam);
      pt.y = HIWORD(lParam);
      g_pcScene->OnMouseMove(pt.x, pt.y);
    }
      return 0;

    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_LBUTTONDBLCLK:
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
    case WM_MBUTTONDOWN:
    case WM_MBUTTONUP:
      g_pcScene->OnMouseButton(message);
      return 0;

    case WM_AOA_SOCKET:
      g_pcComm->DoWMCommand(WM_AOA_SOCKET, wParam, lParam);
      return 0;

    case WM_MOUSEWHEEL:
      g_pcScene->OnMouseWheel(HIWORD(wParam));
      return 0;

    default:
      return WNDPROC_NOT_HANDLED;
  }
  return 0;
}

extern CInputDx g_cJoystick;  // 0x607C50

#if AOA_VERSION >= AOA_2_9_2
typedef char CheckGame[sizeof(CAOAWorld) == 0xDF1F0u ? 1 : -1];
#elif AOA_VERSION >= AOA_2_8_2
typedef char CheckGame[sizeof(CAOAWorld) == 0xDEEE4u ? 1 : -1];
#else
typedef char CheckGame[sizeof(CAOAWorld) == 0xDDE14u ? 1 : -1];
#endif
typedef char CheckGunshotMgr[sizeof(CGunshot) == 0x3Cu ? 1 : -1];
#if AOA_VERSION >= AOA_2_9_2
typedef char CheckSound[sizeof(CAOASound) == 0x2A4u ? 1 : -1];
#else
typedef char CheckSound[sizeof(CAOASound) == 0x29Cu ? 1 : -1];
#endif
typedef char CheckRandom[sizeof(CRandom) == 0x228u ? 1 : -1];

// FUNCTION: AOA_2_8_0 0x4483A0
// ?InitAppResources@@YAXXZ
void InitAppResources() {
  g_cLog.Printf("(LoginTrace) InitAppResources()... Enter");
  g_pcTime = new CTimer;
#if AOA_VERSION < AOA_2_9_2
  g_pcScene = new CAOAScene;
#endif
  g_pcRandom = new CRandom;
#if AOA_VERSION >= AOA_2_9_2
  g_pcLocalization = new CLocalization(0u);
#endif
  g_pabShiftHeap =
      new BYTE[g_pcRandom->RandRange(HEAP_SHIFT_MIN, HEAP_SHIFT_MAX)];
  g_pcWorld = new CAOAWorld;
  g_pcWorld->Init();
#if AOA_VERSION >= AOA_2_9_2
  g_pcScene = new CAOAScene;
#endif

  g_pcFlightEngine = new CFlightEngine;
  CFlightEngine::SCorrection sCorrection;
  g_pcWorld->GetParams()->GetValue("ROTATIONALCORRECTIONCONSTANT",
                                   &sCorrection.m_fRotation);
  g_pcWorld->GetParams()->GetValue("POSITIONALCORRECTIONCONSTANT",
                                   &sCorrection.m_fPosition);
  g_pcWorld->GetParams()->GetValue("MAXPOSITIONALERRORUNTILJUMP",
                                   &sCorrection.m_fMaxPosError);
  g_pcWorld->GetParams()->GetValue("SKEWREDUCTIONDIVISOR",
                                   &sCorrection.m_fSkewDivisor);
  g_pcFlightEngine->SetCorrection(sCorrection);

  g_pcComm = new CClientComm;
  g_pcComm->Init(0u);
  g_pcComm->m_bAcceptPackets = true;
  g_pcComm->AddChatListener(g_pcWorld);
  g_pcScene->SetLinker(g_pcWorld, 0u);

  g_pcSound = new CAOASound(g_hInstance);
  g_pcGunShotsMgr = new CGunshot;
  g_pcGunShotsMgr->LoadParams();
#if AOA_VERSION >= AOA_2_9_2
  g_pcMissionHdlr = new CMissionProcessHdlr;
#endif

  g_cJoystick.SetWindow(g_hMain, g_hInstance);
  bool bResult = g_cJoystick.Init(JOYSTICK_RANGE, JOYSTICK_DEAD_ZONE);
  if (bResult != 1)
    g_cLog.Printf("ERROR: Joystick initialization failed : %x", bResult);
  else
    g_cLog.Printf("STATUS: Joystick initialized.");
  g_cJoystick.Enable();
  g_cLog.Printf("(LoginTrace) InitAppResources()... Exit");
}

// FUNCTION: AOA_2_8_0 0x448770
// ?FreeAppResources@@YAXXZ
void FreeAppResources() {
  g_cLog.Printf("ENTER [FreeAppResources]");
  ClipCursor(NULL);
  ReleaseCapture();
  g_cAOAStationDlg.DestroyWindows();
  if (g_pcScene) g_pcScene->Release();
  g_bQuit = true;
  if (!g_pcWorld) {
    g_cLog.Printf("EXIT WARNING: World is already destroyed!");
    exit(0);
  }
#if AOA_VERSION >= AOA_2_9_2
  SAFE_DELETE(g_pcMissionHdlr);
#endif
  g_cLog.Printf("[FreeAppResources] Test 0");
  SAFE_DELETE(g_pcWorld);
  g_cLog.Printf("[FreeAppResources] Test 1");
  SAFE_DELETE(g_pcGunShotsMgr);
  g_cLog.Printf("[FreeAppResources] Test 2");
  SAFE_DELETE(g_pcSound);
  g_cLog.Printf("[FreeAppResources] Test 3");
  SAFE_DELETE(g_pcComm);
  g_cLog.Printf("[FreeAppResources] Test 5");
  SAFE_DELETE(g_pcFlightEngine);
  g_cLog.Printf("[FreeAppResources] Test 6");
  SAFE_DELETE(g_pcTime);
  g_cJoystick.Free();
  g_cLog.Printf("[FreeAppResources] Test 7");
  SAFE_DELETE(g_pcScene);
  g_cLog.Printf("[FreeAppResources] Test 8");
  SAFE_DELETE(g_pcRandom);
#if AOA_VERSION >= AOA_2_9_2
  SAFE_DELETE(g_pcLocalization);
#endif
  SAFE_DELETE(g_pabShiftHeap);
  g_cLog.Printf("EXIT [FreeAppResources]");
}

// Random.hpp's generator constructor, not expanded in InitAppResources.
// FUNCTION: AOA_2_8_0 0x448960
// ??0CRandomGen@@QAE@J@Z
