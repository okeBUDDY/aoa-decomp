// The game window procedure. The original file name is unknown: the code sits
// between AoA_Input_Proc.cpp and AoA_PrefChange.cpp, after the login procs.
// CAoAMainWnd::WindowProc forwards here, and a return of -1 means "not handled".
#include "StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "AoAClient.h"
#include "AoAMainWnd.h"
#include "AoAScene.h"
#include "ClientComm.h"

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
                g_pScene->Deactivate();
                if (g_pScene->m_pcGfx->m_bCaptureMouse)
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
                if (g_pScene->m_pcGfx->m_bCaptureMouse)
                    SetCapture(g_hMainWnd);
                g_pScene->Activate();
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
        g_pScene->OnMouseMove(LOWORD(lParam), HIWORD(lParam));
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
