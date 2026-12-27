// The game window procedure. The original file name is unknown: the code sits
// between AoA_Input_Proc.cpp and AoA_PrefChange.cpp, after the login procs.
// CMainFrame::DefWindowProc forwards here, and a return of -1 means "not handled".
#include "StdAfx.h"
#include "LogFile.hpp"
#include "Timer.hpp"
#include "Random.hpp"
#pragma hdrstop
#include "Params.hpp"
#include "Joystick.hpp"
#include "AoAClient.h"
#include "AoAMainWnd.h"
#include "AoAGame.h"
#include "AoA_Gunshot.hpp"
#include "AoAScene.h"
#include "ClientComm.h"
#include "AOAStationDlg.h"

#define WM_AOA_SOCKET   0x800a      // async socket notification for the client comm

// GLOBAL: AOA_2_8_0 0x5e34d4
HWND           g_hMain;
// GLOBAL: AOA_2_8_0 0x5e34d8
HINSTANCE      g_hInstance;
DWORD          g_dwUnread;            // 0x5e34dc nothing in the exe refers to it (placeholder name)
// GLOBAL: AOA_2_8_0 0x5e34e0
CFlightEngine* g_pcFlightEngine;
DWORD          g_dwUnused11;          // 0x5e34e4 the same
DWORD          g_dwUnused10;          // 0x5e34e8 the same
// GLOBAL: AOA_2_8_0 0x5e34ec
CRandom*       g_pcRandom;
// GLOBAL: AOA_2_8_0 0x5e34f0
CAOASound*        g_pcSound;
// GLOBAL: AOA_2_8_0 0x5e34f4
CAOAWorld*      g_pcWorld;
// GLOBAL: AOA_2_8_0 0x5e34f8
BYTE*          g_pabShiftHeap;         // a block of random size that shifts the heap (placeholder name)
// GLOBAL: AOA_2_8_0 0x5e34fc
CGunshotMgr*   g_pcGunShotsMgr;
// GLOBAL: AOA_2_8_0 0x5e3500
CClientComm*   g_pcComm;
// GLOBAL: AOA_2_8_0 0x5e3504
HWND           g_hResDlg;         // the resource update dialog while it is open
int            g_iUnused;             // 0x5e3508 the same
// GLOBAL: AOA_2_8_0 0x5e350c
CTimer*        g_pcTime;
// GLOBAL: AOA_2_8_0 0x5e3514
bool           g_bAppActive = false;
// GLOBAL: AOA_2_8_0 0x5e3515
bool           g_bQuit = false;
// GLOBAL: AOA_2_8_0 0x5e3516
bool           g_bAutoLogin = false;

void InitAppResources();            // 0x4483a0

typedef char CheckScene[sizeof(CAOAScene) == 0x1c0 ? 1 : -1];
typedef char CheckClientComm[sizeof(CClientComm) == 0x12c0 ? 1 : -1];

// FUNCTION: AOA_2_8_0 0x448030
LRESULT CALLBACK AoAWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        g_hMain = hWnd;
        InitAppResources();
        return 0;

    case WM_MOVE:
        if (g_pcScene != NULL)
        {
            g_pcScene->m_pWndMgr->OnMove(LOWORD(lParam), HIWORD(lParam));
            return 0;
        }
        break;

    case WM_ACTIVATE:
        if (g_pcComm != NULL)
            g_pcComm->m_hActiveWnd = hWnd;
        if (LOWORD(wParam) == WA_INACTIVE)
        {
            if (g_pcScene != NULL && !g_bQuit)
            {
                g_pcScene->StartWakeupTimer();
                if (g_pcScene->m_pcGfx->m_bActive)
                {
                    ClipCursor(NULL);
                    ReleaseCapture();
                    return 0;
                }
            }
        }
        else
        {
            ShowWindow(g_hMain, SW_RESTORE);
            if (g_pcScene != NULL && !g_bQuit)
            {
                if (g_pcScene->m_pcGfx->m_bActive)
                    SetCapture(g_hMain);
                g_pcScene->EndWakeupTimer();
                return 0;
            }
        }
        break;

    case WM_CLOSE:
        g_bQuit = true;
        return 0;

    case WM_ACTIVATEAPP:
        g_bAppActive = wParam != 0;
        if (!g_bQuit && g_bAppActive == true)
        {
            g_pcScene->Restore();
            return 0;
        }
        break;

    case WM_SETCURSOR:
        return 1;

    case WM_KEYDOWN:
    case WM_KEYUP:
    case WM_CHAR:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
        g_pcScene->OnKey(message, wParam, lParam);
        return 0;

    case WM_SYSCHAR:
        return 0;

    case WM_MOUSEMOVE:
    {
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
        return -1;
    }
    return 0;
}

extern CInputDx g_cJoystick;       // 0x607c50

typedef char CheckGame[sizeof(CAOAWorld) == 0xdde14 ? 1 : -1];
typedef char CheckGunshotMgr[sizeof(CGunshotMgr) == 0x3c ? 1 : -1];
typedef char CheckSound[sizeof(CAOASound) == 0x29c ? 1 : -1];
typedef char CheckRandom[sizeof(CRandom) == 0x228 ? 1 : -1];

// FUNCTION: AOA_2_8_0 0x4483a0
// ?InitAppResources@@YAXXZ
void InitAppResources()
{
    g_cLog.Printf("(LoginTrace) InitAppResources()... Enter");
    g_pcTime = new CTimer;
    g_pcScene = new CAOAScene;
    g_pcRandom = new CRandom;
    g_pabShiftHeap = new BYTE[g_pcRandom->RandRange(500, 5000)];
    g_pcWorld = new CAOAWorld;
    g_pcWorld->Init();

    g_pcFlightEngine = new CFlightEngine;
    CFlightEngine::SCorrection sCorrection;
    g_pcWorld->GetParams()->GetValue("ROTATIONALCORRECTIONCONSTANT", &sCorrection.m_fRotation);
    g_pcWorld->GetParams()->GetValue("POSITIONALCORRECTIONCONSTANT", &sCorrection.m_fPosition);
    g_pcWorld->GetParams()->GetValue("MAXPOSITIONALERRORUNTILJUMP", &sCorrection.m_fMaxPosError);
    g_pcWorld->GetParams()->GetValue("SKEWREDUCTIONDIVISOR", &sCorrection.m_fSkewDivisor);
    g_pcFlightEngine->SetCorrection(sCorrection);

    g_pcComm = new CClientComm;
    g_pcComm->Init(0);
    g_pcComm->m_bAcceptPackets = true;
    g_pcComm->AddChatListener(g_pcWorld);
    g_pcScene->SetLinker(g_pcWorld, 0);

    g_pcSound = new CAOASound(g_hInstance);
    g_pcGunShotsMgr = new CGunshotMgr;
    g_pcGunShotsMgr->LoadParams();

    g_cJoystick.SetWindow(g_hMain, g_hInstance);
    bool byResult = g_cJoystick.Init(100, 10);
    if (byResult != 1)
        g_cLog.Printf("ERROR: Joystick initialization failed : %x", byResult);
    else
        g_cLog.Printf("STATUS: Joystick initialized.");
    g_cJoystick.Enable();
    g_cLog.Printf("(LoginTrace) InitAppResources()... Exit");
}

#define SAFE_DELETE(p)  if (p) { delete p; p = NULL; }

// FUNCTION: AOA_2_8_0 0x448770
// ?FreeAppResources@@YAXXZ
void FreeAppResources()
{
    g_cLog.Printf("ENTER [FreeAppResources]");
    ClipCursor(NULL);
    ReleaseCapture();
    g_cAOAStationDlg.DestroyWindows();
    if (g_pcScene)
        g_pcScene->Release();
    g_bQuit = true;
    if (!g_pcWorld)
    {
        g_cLog.Printf("EXIT WARNING: World is already destroyed!");
        exit(0);
    }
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
    SAFE_DELETE(g_pabShiftHeap);
    g_cLog.Printf("EXIT [FreeAppResources]");
}

// Random.hpp's generator constructor, not expanded in InitAppResources.
// FUNCTION: AOA_2_8_0 0x448960
// ??0CRandomGen@@QAE@J@Z

// Empty in the original, folded with 0x448020.
void LogCallback(const char* pcLine)
{
}

void ReportLogCallback(const char* pcLine)
{
}
