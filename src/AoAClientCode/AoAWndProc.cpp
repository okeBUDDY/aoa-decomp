// The game window procedure. The original file name is unknown: the code sits
// between AoA_Input_Proc.cpp and AoA_PrefChange.cpp, after the login procs.
// CMainFrame::DefWindowProc forwards here, and a return of -1 means "not handled".
#include "StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/Timer.hpp"
#include "../UtilCode/Random.hpp"
#include "../AoAIncludeCode/Params.hpp"
#include "../AoAIncludeCode/Joystick.hpp"
#include "AoAClient.h"
#include "AoAMainWnd.h"
#include "AoAGame.h"
#include "../AoAIncludeCode/AoA_Gunshot.hpp"
#include "AoAScene.h"
#include "ClientComm.h"
#include "AOAStationDlg.h"

#define WM_AOA_SOCKET   0x800a      // async socket notification for the client comm

bool g_bAppActive;                  // 0x5e3514

void InitAppResources();            // 0x4483a0

typedef char CheckScene[sizeof(CAoAScene) == 0x1c0 ? 1 : -1];
typedef char CheckClientComm[sizeof(CClientComm) == 0x12c0 ? 1 : -1];

// FUNCTION: 0x448030
LRESULT CALLBACK AoAWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
        g_hMainWnd = hWnd;
        InitAppResources();
        return 0;

    case WM_MOVE:
        if (g_pScene != NULL)
        {
            g_pScene->m_pWndMgr->OnMove(LOWORD(lParam), HIWORD(lParam));
            return 0;
        }
        break;

    case WM_ACTIVATE:
        if (g_pClientComm != NULL)
            g_pClientComm->m_hActiveWnd = hWnd;
        if (LOWORD(wParam) == WA_INACTIVE)
        {
            if (g_pScene != NULL && !g_bQuit)
            {
                g_pScene->StartWakeupTimer();
                if (g_pScene->m_pcGfx->m_bActive)
                {
                    ClipCursor(NULL);
                    ReleaseCapture();
                    return 0;
                }
            }
        }
        else
        {
            ShowWindow(g_hMainWnd, SW_RESTORE);
            if (g_pScene != NULL && !g_bQuit)
            {
                if (g_pScene->m_pcGfx->m_bActive)
                    SetCapture(g_hMainWnd);
                g_pScene->EndWakeupTimer();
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
            g_pScene->Restore();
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
        g_pScene->OnKey(message, wParam, lParam);
        return 0;

    case WM_SYSCHAR:
        return 0;

    case WM_MOUSEMOVE:
    {
        POINT pt;
        pt.x = LOWORD(lParam);
        pt.y = HIWORD(lParam);
        g_pScene->OnMouseMove(pt.x, pt.y);
    }
        return 0;

    case WM_LBUTTONDOWN:
    case WM_LBUTTONUP:
    case WM_LBUTTONDBLCLK:
    case WM_RBUTTONDOWN:
    case WM_RBUTTONUP:
    case WM_MBUTTONDOWN:
    case WM_MBUTTONUP:
        g_pScene->OnMouseButton(message);
        return 0;

    case WM_AOA_SOCKET:
        g_pClientComm->OnSocketMessage(WM_AOA_SOCKET, wParam, lParam);
        return 0;

    case WM_MOUSEWHEEL:
        g_pScene->OnMouseWheel(HIWORD(wParam));
        return 0;

    default:
        return -1;
    }
    return 0;
}

extern CTimer*   g_pTimer;          // 0x5e350c
extern CRandom*  g_pRandom;         // 0x5e34ec
extern CJoystick g_cJoystick;       // 0x607c50
extern BYTE*     g_pabPadding;      // 0x5e34f8 a block of random size that shifts the heap (placeholder name)

typedef char CheckGame[sizeof(CAoAGame) == 0xdde14 ? 1 : -1];
typedef char CheckGunshotMgr[sizeof(CGunshotMgr) == 0x3c ? 1 : -1];
typedef char CheckSound[sizeof(CSound) == 0x29c ? 1 : -1];
typedef char CheckRandom[sizeof(CRandom) == 0x228 ? 1 : -1];

// FUNCTION: 0x4483a0 ?InitAppResources@@YAXXZ
void InitAppResources()
{
    g_cLog.Printf("(LoginTrace) InitAppResources()... Enter");
    g_pTimer = new CTimer;
    g_pScene = new CAoAScene;
    g_pRandom = new CRandom;
    g_pabPadding = new BYTE[g_pRandom->RandRange(500, 5000)];
    g_pGame = new CAoAGame;
    g_pGame->Init();

    g_pcFlightEngine = new CFlightEngine;
    CFlightEngine::SCorrection sCorrection;
    g_pGame->GetParams()->GetValue("ROTATIONALCORRECTIONCONSTANT", &sCorrection.m_fRotation);
    g_pGame->GetParams()->GetValue("POSITIONALCORRECTIONCONSTANT", &sCorrection.m_fPosition);
    g_pGame->GetParams()->GetValue("MAXPOSITIONALERRORUNTILJUMP", &sCorrection.m_fMaxPosError);
    g_pGame->GetParams()->GetValue("SKEWREDUCTIONDIVISOR", &sCorrection.m_fSkewDivisor);
    g_pcFlightEngine->SetCorrection(sCorrection);

    g_pClientComm = new CClientComm;
    g_pClientComm->Init(0);
    g_pClientComm->m_bUnkf20 = true;
    g_pClientComm->AddChatListener(g_pGame);
    g_pScene->SetLinker(g_pGame, 0);

    g_pSound = new CSound(g_hInstance);
    g_pcGunshots = new CGunshotMgr;
    g_pcGunshots->LoadParams();

    g_cJoystick.SetWindow(g_hMainWnd, g_hInstance);
    bool byResult = g_cJoystick.Init(100, 10);
    if (byResult != 1)
        g_cLog.Printf("ERROR: Joystick initialization failed : %x", byResult);
    else
        g_cLog.Printf("STATUS: Joystick initialized.");
    g_cJoystick.Enable();
    g_cLog.Printf("(LoginTrace) InitAppResources()... Exit");
}

#define SAFE_DELETE(p)  if (p) { delete p; p = NULL; }

// FUNCTION: 0x448770 ?FreeAppResources@@YAXXZ
void FreeAppResources()
{
    g_cLog.Printf("ENTER [FreeAppResources]");
    ClipCursor(NULL);
    ReleaseCapture();
    g_cAOAStationDlg.DestroyWindows();
    if (g_pScene)
        g_pScene->Release();
    g_bQuit = true;
    if (!g_pGame)
    {
        g_cLog.Printf("EXIT WARNING: World is already destroyed!");
        exit(0);
    }
    g_cLog.Printf("[FreeAppResources] Test 0");
    SAFE_DELETE(g_pGame);
    g_cLog.Printf("[FreeAppResources] Test 1");
    SAFE_DELETE(g_pcGunshots);
    g_cLog.Printf("[FreeAppResources] Test 2");
    SAFE_DELETE(g_pSound);
    g_cLog.Printf("[FreeAppResources] Test 3");
    SAFE_DELETE(g_pClientComm);
    g_cLog.Printf("[FreeAppResources] Test 5");
    SAFE_DELETE(g_pcFlightEngine);
    g_cLog.Printf("[FreeAppResources] Test 6");
    SAFE_DELETE(g_pTimer);
    g_cJoystick.Free();
    g_cLog.Printf("[FreeAppResources] Test 7");
    SAFE_DELETE(g_pScene);
    g_cLog.Printf("[FreeAppResources] Test 8");
    SAFE_DELETE(g_pRandom);
    SAFE_DELETE(g_pabPadding);
    g_cLog.Printf("EXIT [FreeAppResources]");
}

// Random.hpp's generator constructor, not expanded in InitAppResources.
// FUNCTION: 0x448960 ??0CRandomGen@@QAE@J@Z
