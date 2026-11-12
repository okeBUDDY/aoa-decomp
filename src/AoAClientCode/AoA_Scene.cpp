// D:\dv\aoa\src\AoAClientCode\AoA_Scene.cpp (ctor 0x44a730 onward).
// Only the small functions are here so far.
#include "StdAfx.h"
#include "AoAScene.h"
#include "AoAGame.h"
#include "AoAClient.h"
#include "../UtilCode/Timer.hpp"
#include "../AoAIncludeCode/KeyInfo.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../UtilCode/AoAAssert.hpp"

CDxTrails*     g_pcTrails;           // 0x5e352c

// Frame statistics kept by the main window's obj (0x40b150).
class CFrameStats
{
public:
    void Tick(DWORD dwNow);
};
// AoAIncludeCode\AoA_Gunshot.cpp: shots in flight.
class CGunshotMgr
{
public:
    void Update();                    // 0x491b70
};

extern CTimer*     g_pTimer;          // 0x5e350c
extern CGunshotMgr* g_pcGunshots;     // 0x5e34fc
extern CFrameStats g_cFrameStats;     // 0x5e2e18
extern DWORD g_dwTickAhead;           // 0x5e35c4 now + 21 ms
extern DWORD g_dwPlayTime;            // 0x5e35b8 ms summed over frames
extern DWORD g_dwFps;                 // 0x5e451c
extern int   g_iSceneExit;            // 0x5e35bc nonzero ends the frame loop
extern bool  g_bDrawGfxWins;          // 0x5c6d8c
extern DWORD g_dwFrameStatA;          // 0x60781c cleared each frame
extern DWORD g_dwFrameStatB;          // 0x607820
CDxTgtShipWin* g_pcTgtShipWin;       // 0x5e3530

// FUNCTION: 0x44a730
CAoAScene::CAoAScene()
{
    memset(m_szUpdateExe, 0, sizeof(m_szUpdateExe));
    memset(m_szUpdateArg1, 0, sizeof(m_szUpdateArg1));
    memset(m_szUpdateArg2, 0, sizeof(m_szUpdateArg2));
    m_pfnUnk18 = NULL;
    m_pfnDraw = NULL;
    m_bUnk184 = false;
    m_cDwords.SetSimpleCopy(true);
    m_cDwords.SetSize(5);
    m_bUnk1b4 = false;
    m_iUnkF0 = 0x42;
    m_dwUnkF4 = 0;
    m_dwUnkF8 = 0;
    m_bUnk1b5 = false;
    m_bUnk1b6 = true;
    m_dwFpsTime = 0;
    m_dwRefreshTime = 0;
    m_dwFpsFrames = 0;
    m_dwUnkE8 = 0;
    m_iUnkFC = -1;
    m_iUnkC4 = 1;
    m_dwLastTick = 0;
    m_dwFrameTime = 0;
    m_dwFrameCount = 0;
    m_dwFps = 0;
    m_bUnk1ba = true;

    m_pacSlots = new SSceneSlot[100];
    memset(m_pacSlots, 0, 100 * sizeof(DWORD));

    m_pcGfx = new CAoAGfx;
#line 510
    AOA_ASSERT(m_pcGfx);
    g_pDx7Api = m_pcGfx;

    m_pcWinMgr = new CWinMgr;
    m_pcChaseView = new CChaseView;
#line 516
    AOA_ASSERT(m_pcChaseView);

    m_cEntries.SetSize(4);
    m_pcGfxWinMgr = new CGfxWinMgr;
    m_pcTgtWinMgr = new CTgtWinMgr;
    m_pcTgtWins = new CDxTgtWinSet;
    m_pcKeyMgr = new CKeyMgr;
    CreateViews();

    m_pWndMgr = new CGameWndMgr;
    g_pcGameWndMgr = m_pWndMgr;
    m_pWndMgr->SetUnk80(1000);

    m_pcExplosions = new CExplosionHdlr;
    m_pcExplosions->SetArg(m_pcGfx->m_dwExplosionArg);

    m_pcTimeWin = new CTimeWinDx;
    m_pcWinMgr->Add(m_pcTimeWin, 1);
    m_pcPointProjWin = new CPointProjWin;
    m_pcWinMgr->Add(m_pcPointProjWin, 1);
    m_pcOptions = new COptionsDisplay;
    m_pcFighterSelect = new CFighterSelectWin;
    m_pcWinMgr->Add(m_pcFighterSelect, 1);
    m_pcPointProj = new CPointProjection;
    m_pcWinMgr->Add(m_pcPointProj, 1);
    m_dwUnk19c = 0;
    m_pcMslDisplay = new CDxMslDisplay;
    m_pcWinMgr->Add(m_pcMslDisplay, 1);
    g_pcTrails = new CDxTrails;
    m_pcWinMgr->Add(g_pcTrails, 1);
    g_pcTgtShipWin = new CDxTgtShipWin;
    m_pcWinMgr->Add(g_pcTgtShipWin, 1);

    CreateHud();
    m_pcTimeWin->Setup();
    m_pcTimeWin->SetChatWin(m_pcChatWin);
    m_bUnk1b4 = false;
    m_dwUnk18c = 0;
    m_pcEntities = new CSceneEntityList;
    m_bUnk1b7 = false;
    m_bUnk1b8 = false;
    m_bUnk1b9 = false;
    m_pcMissileAI = new CMissileAI;
    m_pcMentor = new CMentorDisplay;
}

// FUNCTION: 0x44aeb0
CDx7Api::SView* CAoAScene::GetViewTarget()
{
    return m_pcGfx != NULL ? &m_pcGfx->m_cView : NULL;
}

// FUNCTION: 0x44aed0
void CAoAScene::Release()
{
    if (g_pGame != NULL)
        g_pGame->UnregisterWarningNotify(m_pcGfx->m_pWarning);
    if (m_pcGfx != NULL)
        m_pcGfx->Shutdown();
    SetCursor(LoadCursor(NULL, IDC_ARROW));
}

// FUNCTION: 0x44bfc0
void CAoAScene::UpdateTime()
{
    DWORD dwNow = g_pTimer->Now();
    if (m_dwLastTick == 0)
    {
        m_dwLastTick = dwNow;
        return;
    }
    g_dwTickAhead = dwNow + 21;
    m_dwFrameTime = m_dwLastTick ? dwNow - m_dwLastTick : 0;
    g_dwPlayTime += m_dwFrameTime;
    g_cFrameStats.Tick(dwNow);
    m_dwLastTick = dwNow;
    if (dwNow >= m_dwFpsTime + 2000)
    {
        g_dwFps = m_dwFps = (m_dwFrameCount * 1000 - m_dwFpsFrames * 1000) / (dwNow - m_dwFpsTime);
        m_dwFpsTime = dwNow;
        m_dwFpsFrames = m_dwFrameCount;
    }
    if (dwNow >= m_dwRefreshTime + 1500)
    {
        m_dwRefreshTime = dwNow;
        if (m_pcRefresh != NULL && m_pcRefresh->m_bShown)
            m_pcRefresh->Refresh();
    }
}

// FUNCTION: 0x44d410
bool CAoAScene::Frame()
{
    if (g_bQuit || m_bUnk184)
        return false;

    UpdateTime();
    m_cTimerC8.SetMenuShown(m_pcOptions->m_bShown);
    if (!m_pcOptions->m_bShown)
        m_pcGfx->m_pTextMgr->Unknown5534a0(0);
    if (!ProcessInput())
        return false;

    if (m_dwFrameTime > 0)
    {
        g_dwFrameStatA = 0;
        g_dwFrameStatB = 0;
        g_pcGunshots->Update();
        g_pGame->Update();
        m_pcWinMgr->Update(g_pTimer->m_dwNow);
        m_pcOptions->Update(g_pTimer->m_dwNow);
        if (m_pcOptions->m_bShown)
        {
            m_pcOptions->Prepare(&g_pDx7Api->m_cView);
            if (g_bQuit)
                return true;
            IDirect3DDevice7* piDevice = m_pcGfx->m_c3DSurface.m_pDevice;
            m_pcOptions->Render(piDevice, 1);
            piDevice->BeginScene();
            m_pcGfx->m_pTextMgr->Draw(piDevice);
            if (m_pWndMgr->m_bShowCursor && m_bUnk1b6)
                m_pcGfx->DrawCursor(m_pWndMgr->m_iCursorX, m_pWndMgr->m_iCursorY, 0);
            piDevice->EndScene();
        }
        else
        {
            m_pcWinMgr->Draw();
            (this->*m_pfnDraw)();
            if (m_pcGfx->m_bActive)
            {
                m_pcMentor->Update();
                if (g_bDrawGfxWins)
                    m_pcGfxWinMgr->SetTarget(m_pcGfx->m_c3DSurface.m_pTarget);
                IDirect3DDevice7* piDevice = m_pcGfx->m_c3DSurface.m_pDevice;
                piDevice->BeginScene();
                m_pcTimeWin->Update(g_pTimer->m_dwNow);
                m_pcTimeWin->Draw(piDevice);
                m_pcFighterSelect->Draw();
                m_pcWinMgr->DrawOverlays();
                m_pcMentor->Draw(piDevice, 0);
                if (m_pWndMgr->m_bShowCursor && m_bUnk1b6)
                    m_pcGfx->DrawCursor(m_pWndMgr->m_iCursorX, m_pWndMgr->m_iCursorY, 0);
                piDevice->EndScene();
            }
            m_dwFrameCount++;
        }
        if (m_pcGfx->m_bActive)
            m_pcGfx->PageFlip(1);
    }
    m_pWndMgr->Tick();
    return g_iSceneExit == 0;
}

// FUNCTION: 0x44ae40
CSceneLink::~CSceneLink()
{
    if (m_pcOwner != NULL)
    {
        OnDetach(m_pcOwner->m_dwUnk38);
        m_pcOwner->Remove(this);
    }
}

// FUNCTION: 0x44bca0
void CAoAScene::Restore()
{
    g_cLog.Printf("(LoginTrace) Restore()..Begin");
    if (m_pcGfx != NULL && m_pcGfx->m_bActive)
    {
        m_pcGfx->ResetSurfaces();
        m_pcTimeWin->Restore();
    }
    m_pcKeyMgr->Restore();
    if (m_pcChatWin != NULL)
    {
        // sync the chat window with the Scroll Lock light
        CKeyInfo cKey(0);
        cKey.m_sData.sDevice = 0x78;
        CKeyInfo* pcFound = m_pcKeyMgr->Find(&cKey, 8);
        if (pcFound != NULL)
        {
            // the key code goes through a char/int union (the original reads
            // it back as a whole int and masks it)
            union { char c; int i; } uKey;
            uKey.c = pcFound->m_sData.cKey;
            g_cLog.Printf("Match Key VK_SCROLL(%d) key(%d) desc(%s)", VK_SCROLL,
                          uKey.i & 0xff, pcFound);
            uKey.c = pcFound->m_sData.cKey;
            m_pcChatWin->SetScrollLock(GetKeyState(uKey.i & 0xff) & 1);
        }
    }
    SetCursor(NULL);
    g_cLog.Printf("[CAOAScene::Restore] completed...");
    g_cLog.Printf("(LoginTrace) Restore()..End");
}

// Template instantiations emitted in this obj. The linker folds identical
// instances, so these addresses serve every CVarArray of a 4-byte POD type.
// FUNCTION: 0x4837b0 ??1?$CVarArray@K@@QAE@XZ
// FUNCTION: 0x42b590 ?Add@?$CVarArray@K@@QAEIIPBK@Z
