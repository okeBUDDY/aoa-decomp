// D:\dv\aoa\src\AoAClientCode\AoA_Scene.cpp (ctor 0x44a730 onward).
// Only the small functions are here so far.
#include "StdAfx.h"
#include "../UtilCode/NoThrowDelete.hpp"
#include "../UtilCode/LogFile.hpp"
#include "AoAScene.h"
#include "AoAGfxChatWin.hpp"
#include "AoA_DamageDisp.hpp"
#include "AoA_GameInfoDisp.hpp"
#include "AoA_RadarDisp.hpp"
#include "AoA_TgtWinMgr.hpp"
#include "AoA_WeaponGroup.hpp"
#include "JoyCfgWinDx.hpp"
#include "MentorDisplay.hpp"
#include "OptionsDisplay.hpp"
#include "PointProjection.hpp"
#include "ShipSysMgrWin.hpp"
#include "TimeWinDx.hpp"
#include "UserListDx.hpp"
#include "../DirectXCode/DxMslDisplay.hpp"
#include "../DirectXCode/DxTexShow.hpp"
#include "../DirectXCode/DxTgtShipWin.hpp"
#include "../DirectXCode/DxTgtWin.hpp"
#include "../GfxCode/ExplosionHdlr.hpp"
#include "../GfxCode/GfxSlider.hpp"
#include "../GfxCode/WinMgr.hpp"
#include "AoAGame.h"
#include "AoAClient.h"
#include "ClientComm.h"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../UtilCode/Timer.hpp"
#include "../AoAIncludeCode/KeyInfo.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../DirectXCode/DxGunHeatDisplay.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "../AoAIncludeCode/AoA_Gunshot.hpp"
#include "../AoAIncludeCode/ResMgr.hpp"
#include "../AoAIncludeCode/AoA_DispMgr.hpp"
#include "../AoAIncludeCode/Joystick.hpp"
#include <math.h>
#include "../AoAAICode/AutoPilot.hpp"
#include "../AoAIncludeCode/ZoneHandler.hpp"
#include "../AoAIncludeCode/aoa_sound.hpp"
#include "../GfxCode/GfxTxtWin.hpp"
#include "AOAStationDlg.h"
#include "../DirectXCode/DxShotHit.hpp"

extern HWND g_hUpdateWnd;            // 0x5e3504

CDxTexShow*    g_pcTexShow;          // 0x5e352c

// Scene +0x160: a slider for the login info's m_f28 (placeholder name; the class starts at 0x4e9fa0).
class CSceneScale : public CGfxWinBase
{
public:
    void Set(float fValue);          // 0x4ea220

    BYTE       m_abUnk12c[4];
    CGfxSlider m_cSlider;            // +0x130
};

// CMatrix::SetAxes, expanded inline
static inline void SetAxes(CMatrix& rcMatrix, const D3DVECTOR& rvDir, const D3DVECTOR& rvRight, const D3DVECTOR& rvUp, const D3DVECTOR* pvPos)
{
    rcMatrix.m_vRight.x = rvRight.x;
    rcMatrix.m_vRight.y = rvRight.y;
    rcMatrix.m_vRight.z = rvRight.z;
    rcMatrix.m_vUp.x = rvUp.x;
    rcMatrix.m_vUp.y = rvUp.y;
    rcMatrix.m_vUp.z = rvUp.z;
    rcMatrix.m_vDir.x = rvDir.x;
    rcMatrix.m_vDir.y = rvDir.y;
    rcMatrix.m_vDir.z = rvDir.z;
    if (pvPos)
    {
        rcMatrix.m_vPos.x = pvPos->x;
        rcMatrix.m_vPos.y = pvPos->y;
        rcMatrix.m_vPos.z = pvPos->z;
    }
}

inline void CAoAScene::EndWakeupTimer()
{
    m_iWakeups--;
    if (m_uWakeupTimer && m_iWakeups <= 0)
    {
        g_cLog.Printf("System: EndWakeupTimer [%d]", m_uWakeupTimer);
        KillTimer(g_hMainWnd, m_uWakeupTimer);
        m_uWakeupTimer = 0;
        m_iWakeups = 0;
    }
}

// Frame statistics kept by the main window's obj (0x40b150).

extern CTimer*     g_pTimer;          // 0x5e350c
extern DWORD g_dwTickAhead;           // 0x5e35c4 now + 21 ms
extern DWORD g_dwPlayTime;            // 0x5e35b8 ms summed over frames
extern DWORD g_dwFps;                 // 0x5e451c
extern int   g_iSceneExit;            // 0x5e35bc nonzero ends the frame loop
extern bool  g_bDrawGfxWins;          // 0x5c6d8c
extern DWORD g_dwFrameStatA;          // 0x60781c cleared each frame
extern DWORD g_dwFrameStatB;          // 0x607820
extern CResMgr     g_cResMgr;         // 0x5e4200
extern bool  g_bTerrainLoaded;        // 0x5e35c0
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
    m_uWakeupTimer = 0;
    m_iWakeups = 0;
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

    m_pacSlots = new SSceneSlot[400];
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
    m_pcExplosions->SetSfxMgr(m_pcGfx->m_pcSfxMgr);

    m_pcUserListDx = new CUserListDx;
    m_pcWinMgr->Add(m_pcUserListDx, true);
    m_pcPointProjWin = new CPointProjWin;
    m_pcWinMgr->Add(m_pcPointProjWin, true);
    m_pcOptions = new COptionsDisplay;
    m_pcJoyWin = new CJoyCfgWin;
    m_pcWinMgr->Add(m_pcJoyWin, true);
    m_pcPointProj = new CPointProjection;
    m_pcWinMgr->Add(m_pcPointProj, true);
    m_dwUnk19c = 0;
    m_pcMslDisplay = new CDxMslDisplay;
    m_pcWinMgr->Add(m_pcMslDisplay, true);
    g_pcTexShow = new CDxTexShow;
    m_pcWinMgr->Add(g_pcTexShow, true);
    g_pcTgtShipWin = new CDxTgtShipWin;
    m_pcWinMgr->Add(g_pcTgtShipWin, true);

    CreateHud();
    m_pcUserListDx->Setup();
    m_pcUserListDx->SetChatWin(m_pcChatWin);
    m_bUnk1b4 = false;
    m_dwUnk18c = 0;
    m_pcMusic = new CMusicEngine;
    m_bUnk1b7 = false;
    m_bUnk1b8 = false;
    m_bUnk1b9 = false;
    m_pcPilot = new CAutoPilot;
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

// FUNCTION: 0x44b350
CAoAGfx* CAoAScene::ActivateGfxEngine(int iDevice, int iMode, bool bExclusive)
{
    SetCursor(NULL);
    g_cLog.Printf("Activating Gfx Engine");
    g_cLog.Printf("(LoginTrace) ActivateGfxEngine()..Begin");
    g_pDx7Api = m_pcGfx;
    m_pcGfx->SetOption4(g_cLoginInfo.IsFlag4());
    if (!g_bTerrainLoaded)
    {
        const char* pcTerrain = g_pGame->m_cTerrain.Str();
        CGameShipList* pcShips = g_pGame->m_pShips;
        pcShips->SetTerrain((CGfxItemBase*)g_cResMgr.Load(pcTerrain), NULL);
        g_cLog.Printf("CAOAScene::ActivateGfxEngine Loading [%s]", g_pGame->m_cTerrain.Str());
        g_bTerrainLoaded = true;
    }
    m_pcGfx->m_bUnk26e8 = g_cLoginInfo.IsFlag5();
    if (bExclusive)
    {
        g_cLog.Printf("(LoginTrace) initializing device in EXCLUSIVE mode");
        m_pcGfx->InitDevice(g_hMainWnd, iDevice, 2);
    }
    else
    {
        g_cLog.Printf("(LoginTrace) initializing device in NORMAL mode");
        m_pcGfx->InitDevice(g_hMainWnd, iDevice, 1);
    }
    g_cLog.Printf("(LoginTrace) setting display mode (%d)", iMode);
    g_pClientComm->Poll();
    m_pcGfx->SetMode(iMode);
    g_cLog.Printf("Gfx Mode Set.");

    m_pcUserListDx->SetSurface(&m_pcGfx->m_c3DSurface);
    m_pcExplosions->m_pcObjMgr = m_pcGfx->m_pcObjMgr;
    m_pcGfxWinMgr->SetGfxEngine(m_pcGfx);
    m_pcTgtWinMgr->SetGfxEngine(m_pcGfx);
    m_pcTgtWinMgr->Init(3, g_pGame, g_pGame->m_pcArena);
    m_pcTgtWins->Setup();
    m_pcPointProj->Setup(m_pcGfx->m_pTextMgr, m_pcGfx->m_pImageMgr, &m_pcGfx->m_c3DSurface);
    m_pcMslDisplay->Setup();
    m_pcMslDisplay->MoveTo(1, m_pcGfx->m_uHeight - 200);
    if (g_pGame->m_acSelf[0].m_pcSystems != 0)
        m_pcMslDisplay->SetSystems(g_pGame->m_acSelf[0].m_pcSystems);
    m_pcWinMgr->Unknown514980();
    g_pcTexShow->Show(false);
    g_cDispMgr.PackColors(&m_pcGfx->m_cPrimary);
    g_cLog.Printf("Gfx mode Activated");

    if (bExclusive)
    {
        SRect rc = m_pcGfx->m_rcClip;
        ClipCursor((RECT*)&rc);
    }
    m_pWndMgr->SetCenter(m_pcGfx->m_uWidth / 2, m_pcGfx->m_uHeight / 2);
    m_pcUserListDx->MoveTo(100, 100);
    m_pcPointProjWin->MoveTo(100, 100);
    m_pcPointProjWin->Show(true);

    COptionsDisplay* pcOptions = m_pcOptions;
    m_pcWinMgr->Add(pcOptions, false);
    pcOptions->MoveTo(0, 0);
    pcOptions->SetSize(m_pcGfx->m_uWidth, m_pcGfx->m_uHeight);
    m_pcOptions->Setup(&m_pcGfx->m_c3DSurface);
    m_pcWinMgr->Add(m_pcMentor, false);
    m_pcMentor->Setup(&m_pcGfx->m_c3DSurface);
    m_pcMentor->MoveTo(100, 100);
    m_pcMentor->SetSize(300, 200);
    m_pcPointProj->Show(true);

    g_cLog.Printf("(LoginTrace) initializing windows");
    Initialize();
    m_pcGfxWinMgr->Add(m_pcGfx->m_p2c9c, false);
    m_pcGfx->m_p2c9c->MoveTo(30, 380, true);
    m_pcGfxWinMgr->SaveState();
    m_pcGfxWinMgr->HideAll();
    m_pcGfxWinMgr->Find("AoA Info Win")->Show();
    m_pcGfxWinMgr->Draw((unsigned long)m_pcGfx->m_c3DSurface.m_pTarget);
    m_pcGfxWinMgr->RestoreState();
    m_pcOptions->Show(false);

    float f = g_cLoginInfo.m_f28;
    m_pcScale->Set(f);
    f = g_pDx7Api->m_c3DSurface.m_fViewDist;
    g_pcGunshots->SetProjPlane(f);
    LoadSettings();
    m_pcWinMgr->SaveState();
    if (!m_bUnk1b4)
        m_pcWinMgr->HideAll();
    m_pcGfxWinMgr->SaveState();
    if (!m_bUnk1b4)
        m_pcGfxWinMgr->HideAll();
    m_pcGfx->Unknown43fac0(0);
    m_pcGfx->PageFlip(true);
    g_cLog.Printf("Gfx Initialization completed.");
    g_cLog.Printf("(LoginTrace) ActivateGfxEngine()..End");

    m_cDwords[0] = m_pcGfx->m_pTextMgr->CreateText("Bounty: 999999", 0, 0, 0);
    m_cDwords[1] = m_pcGfx->m_pTextMgr->CreateText("Flag: 999.99", 0, 0, 0);
    m_cDwords[2] = m_pcGfx->m_pTextMgr->CreateText("Intercept Mode", 3, 0, 0);
    m_cDwords[3] = m_pcGfx->m_pTextMgr->CreateText("<NO DAM>", 0, 0, 0);
    m_cDwords[4] = m_pcGfx->m_pTextMgr->CreateText("Vector Lock Engaged", 2, 0, 0);
    m_pcPointProjWin->SetTextMgr(m_pcGfx->m_pTextMgr);

    unsigned int i;
    for (i = 0; i < 3; i++)
    {
        CAoATgtWin* pcWin = m_pcTgtWinMgr->GetIndexedWin(i);
        SRect rc = pcWin->GetViewRect();
        if (!m_pcGfx->CheckTargetSize(rc.right - rc.left + 1, rc.bottom - rc.top + 1))
            pcWin->Enable(false);
    }

    g_cLog.Printf("(LoginTrace) creating view objects");
    CStr cInfo;
    cInfo.Format("(Gfx Info) Display(%s) Desc(%s) Count(%d)",
                 m_pcGfx->m_cDrivers.m_acNames[m_pcGfx->m_iDriver].Str(),
                 m_pcGfx->m_cDrivers.m_acDescs[m_pcGfx->m_iDriver].Str(),
                 m_pcGfx->m_cDrivers.m_uCount);
    int iLen = cInfo.m_uLength + 1;
    g_pClientComm->SendInfo(cInfo.m_pcStr, iLen < 490 ? iLen : 490, 0);

    CDxCenterAim* pcWarning = m_pcGfx->m_pWarning;
    pcWarning->m_pcSelf = g_pGame->GetSelf();
    g_pGame->RegisterWarningNotify(pcWarning);

    for (i = 0; i < g_pGame->m_usLimit; i++)
    {
        CGameShip* pcShip = g_pGame->GetShip(i);
        if (pcShip->m_bUnk223 && pcShip->m_pLabel != NULL && !pcShip->m_pLabel->m_cName.IsEmpty())
            m_pcGfx->AddShipLabel(pcShip->m_pcSystems, pcShip->m_pLabel);
        g_pClientComm->Poll();
    }
    for (i = 0; i < g_pGame->m_ucGameType; i++)
    {
        CGameShip* pcShip = &g_pGame->m_acSelf[i];
        if (pcShip->m_bUnk223 && pcShip->m_pLabel != NULL && !pcShip->m_pLabel->m_cName.IsEmpty())
            m_pcGfx->AddShipLabel(pcShip->m_pcSystems, pcShip->m_pLabel);
        g_pClientComm->Poll();
    }
    for (CGameShip* pcShip = g_pGame->m_pShips->m_pFirst; pcShip != NULL; pcShip = pcShip->m_pNext)
    {
        if (pcShip->m_bUnk223 && pcShip->m_pLabel != NULL && !pcShip->m_pLabel->m_cName.IsEmpty())
            m_pcGfx->AddShipLabel(pcShip->m_pcSystems, pcShip->m_pLabel);
        if (pcShip == g_pGame->m_pShips->GetLast())
            break;
        g_pClientComm->Poll();
    }

    g_cLog.Printf("(LoginTrace) initializing interfaces");
    for (SGameIdNode* pNode = g_pGame->m_pIdList->m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        m_pcGfx->AddZone(pNode->m_pcBox);
    Set44f140(g_cLoginInfo.IsFlag11());
    m_pcMentor->Show(g_cLoginInfo.m_sFlags.m_bNewAccount);
    return m_pcGfx;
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
        if (m_pcRefresh != NULL && m_pcRefresh->IsVisible())
            m_pcRefresh->UpdateSystems();
    }
}

extern CJoystick g_cJoystick;
extern bool  g_bAppActive;            // 0x5e3514         // 0x607c50
extern int   g_iJoyMode;              // 0x5e2f78 0 analog, 1 digital
extern float g_fLookX;                // 0x5e35d4 mouse-look offset still to apply
extern float g_fLookY;                // 0x5e35d8
extern float g_fDriftX;               // 0x5e3934 angle the mouse look recentres by
extern float g_fDriftY;               // 0x5e3938
static float s_fChaseDist;            // 0x5e35c8

#define ROUND(f) ((int)((f) < 0 ? (f) - 0.5 : (f) + 0.5))

// FUNCTION: 0x44c090
bool CAoAScene::UpdateActiveEntityList()
{
    (this->*m_pfnUnk18)();
    g_pClientComm->Poll();
    m_dwUnkE8 = 0;
    memset(m_pacSlots, 0, 100 * sizeof(DWORD));

    CGameSelf* pcSelf = g_pGame->GetSelf();
    CGameShipLabel* pcLabel = pcSelf->m_pLabel;
    if (pcLabel != NULL)
    {
        CGameShip* pcTarget = pcSelf->m_pTarget;
        if (pcTarget != NULL && (!pcTarget->m_bUnk223 || pcTarget->m_bDead))
        {
            g_pGame->SetTarget(pcSelf, NULL, false);
            pcTarget = NULL;
        }
        CArenaInfo* pcArena = g_pGame->m_pcArena;
        pcArena->SetSize(m_pcMap->m_iNear * 10, m_pcMap->m_iFar * 10);

        if (pcSelf->m_bChaseTarget && pcTarget != NULL)
        {
            pcTarget->Update(m_dwFrameTime);
            m_pcChaseView->m_vTarget = pcTarget->m_pLabel->m_cModel.m_cFrame.m_vPos;
            m_pcChaseView->Update(g_pTimer->m_dwNow);
            CMatrix cMatrix(true);
            cMatrix.SetAxes(*m_pcChaseView->m_pvDir, *m_pcChaseView->m_pvRight,
                            *m_pcChaseView->m_pvUp, NULL);
            D3DVECTOR vEye;
            if (m_iUnkC4 == 1)
                vEye = *m_pcChaseView->m_pvPos;
            else
            {
                vEye = *m_pcChaseView->m_pvPos - m_pcChaseView->m_vTarget;
                pcTarget->m_pLabel->m_cModel.GetFrame()->Transform(&vEye);
                vEye += m_pcChaseView->m_vTarget;
                cMatrix.SetFrame(pcTarget->m_pLabel->m_cModel.GetFrame());
            }
            cMatrix.SetPos(&vEye);
            pcLabel->m_cModel.SetMatrix(&cMatrix, 1);
            pcSelf->Update2(g_pTimer->m_dwNow);
            m_pcGfx->SetCamera(pcLabel->GetWorldFrame(),
                               g_cFrameStats.m_dwTime);
            pcTarget->Project(pcSelf, &m_pcGfx->m_cView, 0);
            if (g_pGame->m_pcArena->HasShip(pcTarget->m_dwNetId))
                pcTarget->m_pLabel->m_cModel.DrawLabel(&pcLabel->m_cModel,
                    (int)(m_pcGfx->m_c3DSurface.m_fViewDist + 0.5f), &m_pcGfx->m_ptCenter);
            if (pcArena->IsVisible(pcTarget))
            {
                m_pacSlots[m_dwUnkE8].m_pShip = pcTarget;
                AddEntity(&pcTarget->m_sState);
                m_dwUnkE8++;
            }
        }
        else
        {
            int iDx = m_pWndMgr->m_iCursorX - (m_pcGfx->m_uWidth >> 1);
            int iDy = (m_pcGfx->m_uHeight >> 1) - m_pWndMgr->m_iCursorY;
            if (g_cLoginInfo.IsInvertY())
                iDy = -iDy;
            float fDx = (float)iDx;
            float fDy = (float)iDy;
            if (fDx > 250.0f)
                fDx = 250.0f;
            else if (fDx < -250.0f)
                fDx = -250.0f;
            if (fDy > 250.0f)
                fDy = 250.0f;
            else if (fDy < -250.0f)
                fDy = -250.0f;

            CFrame& rcFrame = pcLabel->m_cModel.m_cFrame;
            CVector vLook(rcFrame.m_vRight * fDx + rcFrame.m_vUp * fDy + rcFrame.m_vDir * 512.0f);
            vLook.Normalize();

            bool bKeys = false;
            float fTurnX = pcSelf->m_sState.m_usTurnRateX * fDx * 0.004f;
            float fTurnY = pcSelf->m_sState.m_usTurnRateY * fDy * 0.004f;
            if (m_bUnk1b5 && !m_bUnk1b6)
            {
                bKeys = m_pcKeyMgr->IsDown(6) | m_pcKeyMgr->IsDown(7) |
                        m_pcKeyMgr->IsDown(4) | m_pcKeyMgr->IsDown(5);
                if (!bKeys)
                {
                    if (!(pcSelf->m_sState.m_dwControls & SHIP_CTRL_LOCK_Y))
                    {
                        g_fLookY = fDy > 0.0f ? fDy : -fDy;
                        pcSelf->m_sState.m_fTurnY = fTurnY;
                    }
                    if (!(pcSelf->m_sState.m_dwControls & SHIP_CTRL_LOCK_X))
                    {
                        g_fLookX = fDx > 0.0f ? fDx : -fDx;
                        pcSelf->m_sState.m_fTurnX = fTurnX;
                    }
                }
                else
                {
                    g_fLookX = 0.0f;
                    g_fLookY = 0.0f;
                    m_pWndMgr->SetCenter(m_pcGfx->m_uWidth >> 1, m_pcGfx->m_uHeight >> 1);
                }
                if (m_pcPilot->m_pTarget != NULL)
                {
                    CGameWndMgr* pcWnd = m_pWndMgr;
                    if (max(pcWnd->m_iCursorX, pcWnd->m_iLastX) - min(pcWnd->m_iCursorX, pcWnd->m_iLastX) > 50 ||
                        max(pcWnd->m_iCursorY, pcWnd->m_iLastY) - min(pcWnd->m_iCursorY, pcWnd->m_iLastY) > 50)
                        SetPilotTarget(0);
                }
            }
            pcSelf->Update(m_dwFrameTime);
            if (m_bUnk1b5 && !m_bUnk1b6 && !bKeys && (g_fLookY > 0.0f || g_fLookX > 0.0f))
            {
                int iDriftX = ROUND(tan(g_fDriftX) * 512.0f);
                int iDriftY = ROUND(tan(g_fDriftY) * 512.0f);
                if (g_cLoginInfo.IsInvertY())
                    iDriftY = -iDriftY;
                g_fLookX -= iDriftX;
                g_fLookY -= iDriftY;
                int x, y;
                if ((iDriftX > 0 ? iDriftX : -iDriftX) < 1)
                    x = m_pcGfx->m_uWidth >> 1;
                else
                    x = m_pWndMgr->m_iCursorX - ROUND(iDriftX);
                if ((iDriftY > 0 ? iDriftY : -iDriftY) < 1)
                    y = m_pcGfx->m_uHeight >> 1;
                else
                    y = m_pWndMgr->m_iCursorY + ROUND(iDriftY);
                m_pWndMgr->SetCenter(x, y);
            }
            m_pcGfx->SetCamera(pcLabel->m_cModel.GetFrame(), g_cFrameStats.m_dwTime);
            pcLabel->Unknown4f9320(0);
        }

        CShipModel* pcModel = &pcLabel->m_cModel;
        pcSelf->m_dwFps = m_dwFps;
        pcSelf->m_dwPing = pcSelf->m_pNet->GetPing();
        CDx7Api::SView* pView = &m_pcGfx->m_cView;
        pcSelf->Project(pcSelf, pView, 1);
        CShipSystem* pcShields = pcSelf->m_pcSystems->Get(4);
        if (pcShields != NULL)
            pcSelf->m_iShields = (int)pcShields->m_fLevel;

        if (pcSelf->m_bInSafeZone)
        {
            if (!m_bUnk1b7)
            {
                ShowMessage("Entering Safe Zone");
                pcSelf->m_sState.m_dwControls &= ~0x40;
                g_pGame->OnEnterSafeZone(pcSelf);
            }
            m_bUnk1b7 = true;
        }
        else
        {
            if (m_bUnk1b7)
                ShowMessage("Leaving Safe Zone");
            m_bUnk1b7 = false;
        }
        if (pcSelf->m_bInHeatZone)
        {
            if (!m_bUnk1b8)
                ShowMessage("Entering Heat Zone!");
            m_bUnk1b8 = true;
        }
        else
        {
            if (m_bUnk1b8)
                ShowMessage("Leaving Heat Zone!");
            m_bUnk1b8 = false;
        }
        if (pcSelf->m_bInRadiationZone)
        {
            if (!m_bUnk1b9)
                ShowMessage("Entering Radiation Zone!");
            m_bUnk1b9 = true;
        }
        else
        {
            if (m_bUnk1b9)
                ShowMessage("Leaving Radiation Zone!");
            m_bUnk1b9 = false;
        }

        int i;
        if (g_pGame->m_pcArena != NULL)
        {
            for (i = 0; i < g_pGame->m_pcArena->m_ucEntries; i++)
            {
                if (!g_pGame->m_pcArena->IsTargetable(g_pGame->m_pcArena->GetEntry(i), 0))
                    g_pGame->m_pcArena->ResetEntry(1, 0, i);
            }
        }

        if (pcSelf->m_pcSystems != NULL && m_bUnk1b4)
        {
            CShipSystem* pcShields2 = pcSelf->m_pcSystems->Get(4);
            CShipSystem* pcHull = pcSelf->m_pcSystems->Get(0x15);
            if (pcHull == NULL)
                g_cLog.Printf("WARNING -- CAOAScene::UpdateActiveEntityList No internal hull");
            else if (pcShields2 == NULL)
                g_cLog.Printf("WARNING -- CAOAScene::UpdateActiveEntityList No shields 2");
            else if (pcHull->m_fLevel <= 0.5f)
                g_pGame->Eject(pcSelf, g_pGame->Lookup439e30(pcSelf->m_dwUnk2c8));
        }
        pcSelf->m_pcSystems->Update();

        int iCount = g_pGame->m_ucGameType;
        for (i = 1; i <= iCount; i++)
        {
            CGameSelf* pcShip = &g_pGame->m_acSelf[i];
            if (pcShip->m_bUnk223 && pcShip != pcTarget)
            {
                DWORD dwId = pcShip->m_dwNetId;
                pcShip->Update(m_dwFrameTime);
                if (pcShip->m_bDead)
                    g_pGame->RemoveSelf((BYTE)pcShip->m_dwNetId);
                else if (pcShip->m_bUnk223)
                {
                    pcShip->Project(pcSelf, pView, 0);
                    if (g_pGame->m_pcArena->HasShip(dwId))
                        pcShip->m_pLabel->m_cModel.DrawLabel(pcModel,
                            (int)(m_pcGfx->m_c3DSurface.m_fViewDist + 0.5f), &m_pcGfx->m_ptCenter);
                    if (pcArena->IsVisible(pcShip))
                    {
                        m_pacSlots[m_dwUnkE8].m_pShip = pcShip;
                        AddEntity(&pcShip->m_sState);
                        m_dwUnkE8++;
                    }
                }
            }
        }

        int iLimit = g_pGame->m_usLimit;
        for (i = 0; i <= iLimit; i++)
        {
            CGameShip* pcShip = g_pGame->GetShipAt(i);
            if (pcShip->m_bUnk223 && pcShip != pcTarget)
            {
                if (pcShip->m_bDead)
                    g_pGame->RemoveShip((unsigned short)pcShip->m_dwNetId);
                else
                {
                    DWORD dwId = pcShip->m_dwNetId;
                    pcShip->Update(m_dwFrameTime);
                    if (pcShip->m_bUnk223)
                    {
                        pcShip->Project(pcSelf, pView, 0);
                        if (g_pGame->m_pcArena->HasShip(dwId) || pcShip->m_bUnk1ed)
                            pcShip->m_pLabel->m_cModel.DrawLabel(pcModel,
                                (int)(m_pcGfx->m_c3DSurface.m_fViewDist + 0.5f), &m_pcGfx->m_ptCenter);
                        if (pcShip->m_pLabel != NULL && pcArena->IsVisible(pcShip))
                        {
                            m_pacSlots[m_dwUnkE8].m_pShip = pcShip;
                            AddEntity(&pcShip->m_sState);
                            m_dwUnkE8++;
                        }
                    }
                }
            }
        }

        CGameShip* pcLock = m_pcPilot->m_pTarget;
        if (pcLock != NULL)
        {
            if (pcLock->m_bUnk223 && pcLock->m_bUnk2d5)
                m_pcPilot->Update(g_pGame->GetSelf());
            else
                SetPilotTarget(0);
        }

        g_pGame->Update4b23d0();
        g_pGame->Update4b3030(m_dwFrameTime, pView);
        g_pGame->Update4a7b40(0);
        g_pGame->Update4a5bc0(g_pGame->GetSelf());
        g_pcGunshots->Advance(g_cFrameStats.m_dwTime);
        if (!m_pcOptions->m_bVisible && m_pcGfx->m_bActive)
        {
            m_pcGfx->DrawRadar(pView);
            m_pcGfx->DrawArena(g_pGame->m_pcArena, pView);
            CGameShip* pcFocus = g_pGame->m_pcArena->GetFocusShip();
            if (g_pcTgtShipWin != NULL && pcFocus != NULL && pcFocus->m_pcSystems != NULL)
                g_pcTgtShipWin->SetShip(pcFocus->m_pcSystems, (CGfxObj*)pcFocus->m_pLabel, false);
        }
        Update44f560();
        m_pcMentor->m_pcText->Update();
    }
    Update44be00();
    if (g_pGame->m_bTrackTerrain)
        g_pGame->UpdateTerrain();

    // Joystick.
    if (!(g_cJoystick.m_dwOptions & 1))
        return true;
    if (!g_bAppActive)
        return true;
    g_cJoystick.Poll();
    if (m_pcKeyMgr != NULL)
        m_pcKeyMgr->SetJoyState(&g_cJoystick.m_sState);
    if (m_bUnk1b5)
        return true;
    if (g_pGame->m_bUnkddb5c)
        return true;
    if (!g_cLoginInfo.IsJoystick())
        return true;

    CGameSelf* pcPlayer = g_pGame->GetSelf();
    if (g_iJoyMode == 0)
    {
        float fSens = 0.5f;
        if (m_pcJoyWin != NULL)
            fSens = m_pcJoyWin->GetCurve();
        DWORD dwControls = pcPlayer->m_sState.m_dwControls;
        float fLin = (0.25f - fSens) * -4.0f;
        float fSq = 1.0f - fLin;
        if (!(dwControls & SHIP_CTRL_LOCK_Y))
        {
            float f = (float)g_cJoystick.m_lY / (float)g_cJoystick.m_iRangeY;
            float fAbs = f > 0.0f ? f : -f;
            float fOut = fAbs * fLin + f * f * fSq;
            if (g_cJoystick.m_lY < 0)
                fOut = -fOut;
            fOut = g_cJoystick.m_iRangeY * fOut;
            if (g_cLoginInfo.IsInvertY())
                fOut = -fOut;
            pcPlayer->m_sState.m_fTurnY = fOut;
        }
        if (!(dwControls & SHIP_CTRL_LOCK_X))
        {
            float f = (float)g_cJoystick.m_lX / (float)g_cJoystick.m_iRangeX;
            float fAbs = f > 0.0f ? f : -f;
            float fOut = fAbs * fLin + f * f * fSq;
            if (g_cJoystick.m_lX < 0)
                fOut = -fOut;
            pcPlayer->m_sState.m_fTurnX = g_cJoystick.m_iRangeX * fOut;
        }
        if (!(dwControls & SHIP_CTRL_LOCK_Z))
        {
            float f = (float)g_cJoystick.m_lZ / (float)g_cJoystick.m_iRangeZ;
            float fAbs = f > 0.0f ? f : -f;
            float fOut = fAbs * fLin + f * f * fSq;
            if (g_cJoystick.m_lZ < 0)
                fOut = -fOut;
            pcPlayer->m_sState.m_fTurnZ = g_cJoystick.m_iRangeZ * fOut;
        }
        if (m_pcPilot->m_pTarget != NULL)
        {
            int iDead = g_cJoystick.m_iRangeX / 4;
            long lX = g_cJoystick.m_lX;
            long lY = g_cJoystick.m_lY;
            if ((lX > 0 ? lX : -lX) > iDead || (lY > 0 ? lY : -lY) > iDead)
                SetPilotTarget(0);
        }
    }
    else if (g_iJoyMode == 1)
    {
        pcPlayer->m_sState.m_fTurnY = 0.0f;
        pcPlayer->m_sState.m_fTurnX = 0.0f;
        pcPlayer->m_sState.m_fTurnZ = 0.0f;
        int iDead = g_cJoystick.m_iRangeX / 10;
        if (g_cJoystick.m_lX > iDead)
            pcPlayer->m_sState.m_dwControls = (pcPlayer->m_sState.m_dwControls & ~0x100) | 0x200;
        else if (g_cJoystick.m_lX < -iDead)
            pcPlayer->m_sState.m_dwControls = (pcPlayer->m_sState.m_dwControls & ~0x200) | 0x100;
        else
            pcPlayer->m_sState.m_dwControls &= ~0x300;
        if (g_cJoystick.m_lY > iDead)
            pcPlayer->m_sState.m_dwControls = (pcPlayer->m_sState.m_dwControls & ~0x400) | 0x800;
        else if (g_cJoystick.m_lY < -iDead)
            pcPlayer->m_sState.m_dwControls = (pcPlayer->m_sState.m_dwControls & ~0x800) | 0x400;
        else
            pcPlayer->m_sState.m_dwControls &= ~0xc00;
    }

    if (g_pGame->GetSelf()->m_bChaseTarget)
    {
        if (!m_pcKeyMgr->m_bUnk1150)
        {
            m_pcChaseView->TurnPitch(-(g_cJoystick.m_lY * 1.57f / g_cJoystick.m_iRangeY), 0);
            m_pcChaseView->TurnYaw(-(g_cJoystick.m_lX * 1.57f / g_cJoystick.m_iRangeX), 0);
            m_pcChaseView->TurnRoll(g_cJoystick.m_lZ * 1.57f / g_cJoystick.m_iRangeZ, 0);
            CChaseView* pcView = m_pcChaseView;
            float fDist = (pcView->m_sRange.m_fMax - pcView->m_sRange.m_fMin) *
                          (g_cJoystick.m_lThrottle / 10 * 10) /
                          g_cJoystick.m_iRangeThrottle + pcView->m_sRange.m_fMin;
            if (s_fChaseDist != fDist)
                pcView->m_fDist = fDist;
            s_fChaseDist = fDist;
            m_iUnkFC = -1;
        }
        if (g_pGame->GetSelf()->m_bChaseTarget)
            return true;
    }

    CGameSelf* pcMe = g_pGame->GetSelf();
    if (g_cLoginInfo.IsJoyThrottleTrim())
    {
        int iPos = g_cJoystick.m_lThrottle - (g_cJoystick.m_iRangeThrottle >> 1);
        static int s_iLastTrim = iPos;
        if (iPos != s_iLastTrim)
        {
            s_iLastTrim = iPos;
            if ((iPos > 0 ? iPos : -iPos) > g_cJoystick.m_iRangeThrottle / 10)
            {
                if (iPos < 0)
                    pcMe->m_sState.m_dwControls = (pcMe->m_sState.m_dwControls & ~0x20) | 1;
                else
                    pcMe->m_sState.m_dwControls = (pcMe->m_sState.m_dwControls & ~1) | 0x20;
            }
            else
                pcMe->m_sState.m_dwControls &= ~0x21;
        }
    }
    else if (!g_pGame->m_bUnkddb48)
    {
        long lThrottle = g_cJoystick.m_lThrottle;
        float fMax = (float)pcMe->m_pcSystems->m_sLimits.m_usMaxSpeed;
        float fRange = (float)g_cJoystick.m_iRangeThrottle;
        float fK = (30000.0f - fMax) / (fRange * fRange * fRange);
        float fPos = (int)((fRange - lThrottle) * 0.1f) * 10.0f;
        float fThrottle = fMax + fPos * fPos * fPos * fK;
        double dThrottle = fThrottle < 0.0f ? fThrottle - 0.5 : fThrottle + 0.5;
        if (m_iUnkFC >= 0 && m_iUnkFC != lThrottle)
            pcMe->m_sState.m_sThrottle = (short)dThrottle;
        if (m_iUnkFC >= 0 || lThrottle != 0)
            m_iUnkFC = lThrottle;
    }
    return true;
}

// FUNCTION: 0x44d410
bool CAoAScene::Frame()
{
    if (g_bQuit || m_bUnk184)
        return false;

    UpdateTime();
    m_cInput.SetMenuShown(m_pcOptions->m_bVisible);
    if (!m_pcOptions->m_bVisible)
        m_pcGfx->m_pTextMgr->SetLayer(0);
    if (!UpdateActiveEntityList())
        return false;

    if (m_dwFrameTime > 0)
    {
        g_dwFrameStatA = 0;
        g_dwFrameStatB = 0;
        g_pcGunshots->Update();
        g_pGame->Update();
        m_pcWinMgr->Update(g_pTimer->m_dwNow);
        m_pcOptions->Tick(g_pTimer->m_dwNow);
        if (m_pcOptions->m_bVisible)
        {
            m_pcOptions->Update((DWORD*)&g_pDx7Api->m_cView);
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
                    m_pcGfxWinMgr->Draw((unsigned long)m_pcGfx->m_c3DSurface.m_pTarget);
                IDirect3DDevice7* piDevice = m_pcGfx->m_c3DSurface.m_pDevice;
                piDevice->BeginScene();
                m_pcUserListDx->Update(g_pTimer->m_dwNow);
                m_pcUserListDx->Draw(piDevice);
                m_pcJoyWin->Draw();
                m_pcWinMgr->DrawOverlays();
                m_pcMentor->Draw(piDevice, 0);
                if (m_pWndMgr->m_bShowCursor && m_bUnk1b6)
                    m_pcGfx->DrawCursor(m_pWndMgr->m_iCursorX, m_pWndMgr->m_iCursorY, 0);
                piDevice->EndScene();
            }
            m_dwFrameCount++;
        }
        if (m_pcGfx->m_bActive)
            m_pcGfx->PageFlip(true);
    }
    m_pWndMgr->Tick();
    return g_iSceneExit == 0;
}

// FUNCTION: 0x44bca0
void CAoAScene::Restore()
{
    g_cLog.Printf("(LoginTrace) Restore()..Begin");
    if (m_pcGfx != NULL && m_pcGfx->m_bActive)
    {
        m_pcGfx->ResetSurfaces();
        m_pcUserListDx->Restore();
    }
    m_pcKeyMgr->Restore();
    if (m_pcChatWin != NULL)
    {
        // sync the chat window with the Scroll Lock light
        CKeyInfo cKey(0);
        cKey.m_sData.sDevice = 0x78;
        CKeyInfo* pcFound = m_pcKeyMgr->Find(cKey, 8);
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

// FUNCTION: 0x44f230
void CAoAScene::SetUnk1b6(bool bOn)
{
    bool bWas = m_bUnk1b6;
    if (bWas == bOn)
        return;
    if (bOn)
    {
        if (!bWas)
        {
            g_pGame->GetSelf()->m_sState.m_fTurnX = 0;
            g_pGame->GetSelf()->m_sState.m_fTurnY = 0;
            g_pGame->SelectGunGroup(-1, false);
        }
        m_bUnk1b6 = true;
        return;
    }
    if (bWas)
        m_pWndMgr->SetCenter(m_pcGfx->m_uWidth >> 1, m_pcGfx->m_uHeight >> 1);
    m_bUnk1b6 = false;
}

// FUNCTION: 0x44f390
void CAoAScene::OnMouseWheel(unsigned int uDelta)
{
    m_pWndMgr->OnWheel((short)uDelta);
    if (m_bUnk1b5 && !m_bUnk1b6)
    {
        int iWheel = m_pWndMgr->m_iWheel;
        if (iWheel > 0)
            g_pGame->m_pcArena->ResetEntry(1, 4, 0xff);
        else if (iWheel < 0)
            g_pGame->m_pcArena->ResetEntry(0, 4, 0xff);
    }
}

// FUNCTION: 0x44f2c0
void CAoAScene::OnMouseButton(UINT uMsg)
{
    m_pWndMgr->OnButton(uMsg);
    if (m_bUnk1b5 && !m_bUnk1b6)
    {
        if (m_pWndMgr->m_sLeft.m_bPressed)
        {
            if (!SetPilotTarget(0))
                g_pGame->SelectGunGroup(-1, true);
        }
        else
            g_pGame->SelectGunGroup(-1, false);
        if (m_pWndMgr->m_sRight.m_bPressed)
            g_pGame->LaunchActiveMissiles(g_pGame->GetSelf());
        if (m_pWndMgr->m_sMiddle.m_bPressed)
        {
            CGameShip* pcShip = m_pcGfx->GetPickedShip();
            if (pcShip)
            {
                g_pGame->m_pcArena->FindWindow(pcShip->m_dwNetId);
                g_pGame->m_pcArena->SetWindowTarget(g_pGame->m_pcArena->m_cWindow, pcShip->m_dwNetId);
            }
        }
    }
}

// FUNCTION: 0x44f410
void CAoAScene::OnMouseMove(int x, int y)
{
    m_pWndMgr->SetCursor(x, y);
}

static DWORD s_dwNextRosterRefresh;   // 0x5e35cc

// FUNCTION: 0x44f560
void CAoAScene::Update44f560()
{
    if (g_pTimer->m_dwNow >= s_dwNextRosterRefresh)
    {
        s_dwNextRosterRefresh = g_pTimer->m_dwNow + 2500;
        if (m_pcUserListDx->m_bVisible)
        {
            for (unsigned int i = 0; i < g_pGame->m_ucGameType; i++)
            {
                CGameSelf* pcSelf = &g_pGame->m_acSelf[i];
                if (pcSelf->m_bUnk223)
                    m_pcUserListDx->Refresh(pcSelf);
            }
        }
    }
}

// Flight-input flags (0x5e3904). Only the bits seen so far.
struct SFlightInput
{
    DWORD m_dwUnk0 : 11;
    DWORD m_bMouse : 1;             // bit 11 flying with the mouse
    DWORD m_dwUnk12 : 1;
    DWORD m_bJoystick : 1;          // bit 13 flying with the joystick
};
extern SFlightInput g_sFlightInput;  // 0x5e3904

// FUNCTION: 0x44f140 ?Set44f140@CAoAScene@@QAEX_N@Z
void CAoAScene::Set44f140(bool bArg)
{
    m_bUnk1b5 = bArg;
    g_sFlightInput.m_bMouse = bArg;
    g_sFlightInput.m_bJoystick = (BYTE)!bArg & (BYTE)g_cJoystick.m_dwOptions;
    if (bArg)
    {
        m_bUnk1b6 = (m_pcKeyMgr->m_byModifiers & ~0x40) == 0x10;
        m_pWndMgr->SetCenter(m_pcGfx->m_uWidth >> 1, m_pcGfx->m_uHeight >> 1);
        ShowMessage("Switching to flight using mouse.");
    }
    else
    {
        m_bUnk1b6 = true;
        g_pGame->GetSelf()->m_sState.m_fTurnX = 0;
        g_pGame->GetSelf()->m_sState.m_fTurnY = 0;
        g_pGame->SelectGunGroup(-1, false);
        ShowMessage("Switching to flight using joystick.");
    }
}

// FUNCTION: 0x44f430
void CAoAScene::OnKey(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    if (m_pfnDraw != &CAoAScene::DrawFlight)
        return;
    m_pcKeyMgr->OnMessage(uMsg, wParam, lParam);
    if (m_bUnk1b5 && !m_pcOptions->m_bVisible)
        SetUnk1b6((m_pcKeyMgr->m_byModifiers & ~0x40) == 0x10);
    if (!m_pcWinMgr->OnKey(m_pcKeyMgr) && !m_pcGfxWinMgr->SetKeyMgr(m_pcKeyMgr))
        m_pcKeyMgr->Unknown4ba990();
    m_pcKeyMgr->Unknown4baa60();
}

// FUNCTION: 0x44dde0 ?StationGameLoop@CAoAScene@@QAEXXZ
void CAoAScene::StationGameLoop()
{
    if (m_pcGfx->m_bActive)
        m_pcGfx->Clear();
    if (!g_pGame->m_bUnkddb5d && g_dwPlayTime > 30000)
    {
        g_cLog.Printf("Status (StationGameLoop) forcing game into flight loop.");
        StartOffline();
    }
}

// FUNCTION: 0x44de30 ?StartOffline@CAoAScene@@QAE_NXZ
bool CAoAScene::StartOffline()
{
    g_cLog.Printf("(LoginTrace) SetupFlightMode()..Begin");
    g_cLog.Printf("ENTER [CAOAScene::SetupFlightMode]");
    m_bUnk1b4 = true;
    g_pClientComm->SetNextEvent(9);
    m_pfnUnk18 = &CAoAScene::Fn44f730;
    CGamePlayer* pcPlayer = g_pGame->GetSelf()->m_pPlayer;
    if (pcPlayer)
        g_pGame->GetSelf()->m_sState.SetPos(pcPlayer->m_fX, pcPlayer->m_fY, pcPlayer->m_fZ);
    else
    {
        g_cLog.Printf("PANIC CAOAScene::SetupFlightMode playerinfo NULL");
        g_pGame->GetSelf()->m_sState.SetPos(0.0f, 0.0f, 0.0f);
    }
    if (m_pcGfx->m_bActive)
        m_pcGfx->ResetProjection();
    g_pGame->m_pcArena->ResetWindows();
    g_pSound->StartStreams();
    for (SGameIdNode* psZone = g_pGame->m_pIdList->m_pFirst; psZone; psZone = psZone->m_pNext)
        m_pcGfx->AddZone(psZone->m_pcBox);
    m_pcGfxWinMgr->RestoreState();
    m_cEntries[1].Hide();
    m_pcRadar->Show();
    m_pcMap->Show();
    m_pcScale->SetVisible(false);
    m_pcGfx->m_p2c9c->SetVisible(true);
    m_pcWinMgr->RestoreState();
    m_pcOptions->Show(false);
    m_pfnDraw = &CAoAScene::DrawFlight;
    EndWakeupTimer();
    m_cEntries[3].Hide();
    if (!g_pDx7Api->m_bActive)
        m_pcChatWin->AddListener((IChatLineNotify*)&g_cAOAChatDlg);
    g_cLog.Printf("(LoginTrace) SetupFlightMode()..End");
    return true;
}

// FUNCTION: 0x44e370 ?OnEvent1@CAoAScene@@UAEXPAVCGameShip@@@Z
void CAoAScene::OnEvent1(CGameShip* pcShip)
{
    m_pcGfx->AddShip(pcShip);
}

// FUNCTION: 0x44e390 ?OnEvent2@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent2(CGameShip* pcShip, bool bSelf)
{
    if (!bSelf)
        m_pcGfx->AddShip(pcShip);
    if (pcShip->m_dwNetId & 0xff)
        m_pcUserListDx->AddPlayer(pcShip, bSelf);
}

// FUNCTION: 0x44e3d0 ?OnEvent6@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent6(CGameShip* pcShip, bool bSelf)
{
    m_pcGfx->UpdateShipName(pcShip);
    if (pcShip->Unknown3())
        m_pcUserListDx->Refresh(pcShip);
}

// FUNCTION: 0x44e400 ?OnEvent4@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent4(CGameShip* pcShip, bool bSelf)
{
    CStr cText;
    cText.Format("%s entering scene", pcShip->m_szName);
    ShowChat(0, NULL, cText.m_pcStr);
    if (bSelf)
        m_pcUserListDx->ShowDetails(((CGameSelf*)pcShip)->m_pPlayer->m_dwUnk97 >= 2);
    m_pcUserListDx->Refresh(pcShip);
}

// FUNCTION: 0x44e4b0 ?OnEvent7@CAoAScene@@UAEXPAVCGameShip@@@Z
// Near miss: the ship's vtable goes through eax in the exe, edx here (2 bytes).
void CAoAScene::OnEvent7(CGameShip* pcShip)
{
    m_pcGfx->RemoveShip(pcShip);
    if (g_pGame->m_pcArena->HasShip(pcShip->m_dwNetId))
    {
        CArenaInfo* pcArena = g_pGame->m_pcArena;
        pcArena->SetWindowTarget(pcArena->FindWindow(pcShip->m_dwNetId), 0);
    }
    m_pcTgtWinMgr->Drop(pcShip);
    m_pcTgtWins->RemoveShip(pcShip);
    if (pcShip->Unknown3() || pcShip->m_bUnk1d5)
        m_pcUserListDx->RemovePlayer(pcShip);
}

// FUNCTION: 0x44e550 ?OnEvent8@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent8(CGameShip* pcShip, bool bSelf)
{
    m_pcGfx->RemoveShip(pcShip);
    m_pcTgtWinMgr->Drop(pcShip);
    m_pcTgtWins->RemoveShip(pcShip);
    m_pcUserListDx->RemovePlayer(pcShip);
    for (BYTE i = 0; i < 3; i++)
        if (g_pGame->m_pcArena->GetWindowTarget(i) == pcShip->m_dwNetId)
            g_pGame->m_pcArena->SetWindowTarget(i, 0);
    CStr cText;
    cText.Format("%s leaving scene", pcShip->m_szName);
    ShowChat(0, NULL, cText.m_pcStr);
}

// FUNCTION: 0x44e640 ?OnEvent9@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent9(CGameShip* pcObject, bool bSelf)
{
#line 2497
    AOA_ASSERT(pcObject);
    if (bSelf)
    {
        g_cLog.Printf("(LoginTrace) initializing player vessel(%s)..Begin", pcObject->m_pcSystems->GetTypeNamePtr()->Str());
        LoadShipSettings();
        InitPlayerShipControl(pcObject);
        if (m_pcShipSysWin)
            m_pcShipSysWin->LinkToObject(pcObject);
        if (m_pcWeaponGroups)
            m_pcWeaponGroups->LinkToObject(pcObject);
        if (m_pcRefresh)
            m_pcRefresh->SetObject(pcObject->m_pcSystems);
        CObjectSystems* pcSystems = pcObject->m_pcSystems;
        if (pcSystems->m_uUnk17c == 2)
            g_cLoginInfo.m_cStr8c = pcSystems->m_cTypeName.m_pcStr;
        m_pcOptions->SelectFighter(pcSystems->m_cTypeName.m_pcStr, 1);
        if (m_pcGfx->m_bActive)
            m_pcMslDisplay->SetSystems(pcSystems);
        g_cLog.Printf("(LoginTrace) initializing player vessel..End");
    }
    else
    {
        if (!pcObject->m_bUnk1ec)
        {
            m_pcTgtWinMgr->Refresh(pcObject);
            m_pcTgtWins->UpdateShip(pcObject);
        }
        if (pcObject->m_bUnk1d5)
            m_pcUserListDx->AddPlayer(pcObject, false);
    }
    if (m_pcGfx)
        m_pcGfx->SetupShip(pcObject, bSelf);
    if (pcObject->Unknown3() && (WORD)pcObject->m_dwNetId)
        m_pcUserListDx->Refresh(pcObject);
    m_iUnkFC = -1;
}

// FUNCTION: 0x44e800 ?OnEvent10@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent10(CGameShip* pcShip, bool bSelf)
{
    CGameShipLabel* pcLabel = pcShip->m_pLabel;
    if (m_pcGfx && m_pcGfx->m_bActive && !bSelf && pcLabel)
        m_pcGfx->AddShipLabel(pcShip->m_pcSystems, pcLabel);
}

// FUNCTION: 0x44e840 ?OnEvent11@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent11(CGameShip* pcShip, bool bSelf)
{
    if (g_iSceneExit || g_bQuit)
        return;
    CGameShipLabel* pcLabel = pcShip->m_pLabel;
    if (!pcLabel || pcLabel->m_fUnk164 >= 1500.0f)
        return;
    CStr cText;
    cText.Format("Exploding (%s)", pcLabel->m_cName.Str());
    ShowMessage(cText.m_pcStr);
    g_cLog.Printf("Exploding (%s)", pcLabel->m_cName.Str());
    if (pcShip->m_bUnk1ed)
    {
        if (!pcShip->m_bUnk1ee)
            m_pcExplosions->ExplodeMissile((CGfxObj*)pcLabel, g_pTimer->m_dwNow);
    }
    else
    {
        switch (pcShip->m_iUnk1d8)
        {
        case 1:
            m_pcExplosions->ExplodeMine((CGfxObj*)pcLabel, g_pTimer->m_dwNow);
            break;
        default:
            m_pcExplosions->ExplodeFighter((CGfxObj*)pcLabel, g_pTimer->m_dwNow);
            break;
        }
    }
}

// FUNCTION: 0x44e990 ?OnEvent12@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent12(CGameShip* pcShip, bool bSelf)
{
    if (bSelf)
    {
        g_cLog.Printf("CAOAScene::OnKtxParamChange initting controls for[%s]", pcShip->m_szName);
        InitPlayerShipControl(pcShip);
    }
}

// FUNCTION: 0x44e9d0 ?OnEvent13@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent13(CGameShip* pcShip, bool bSelf)
{
    CGameShip* pcTarget = ((CGameSelf*)pcShip)->m_pTarget;
    if (!pcTarget)
        return;
    CVector vRight(1.0f, 0.0f, 0.0f);
    CVector vUp(0.0f, 1.0f, 0.0f);
    CVector vDir(0.0f, 0.0f, 1.0f);
    m_pcChaseView->SetView(&vDir, &vUp, &vRight);
    float fRadius = pcTarget->m_pLabel->m_fUnk164;
    m_pcChaseView->SetDist(fRadius * 3.0f, true);
    m_pcChaseView->m_vTarget = pcTarget->m_pLabel->m_cModel.m_cFrame.m_vPos;
    m_pcChaseView->m_sRange.Set(fRadius + 10.0f, fRadius * 20.0f);
    CMatrix cMatrix;
    m_pcChaseView->Update(g_pTimer->m_dwNow);
    SetAxes(cMatrix, *m_pcChaseView->m_pvDir, *m_pcChaseView->m_pvRight, *m_pcChaseView->m_pvUp, m_pcChaseView->m_pvPos);
    pcShip->m_pLabel->m_cModel.SetMatrix(&cMatrix, true);
}

// FUNCTION: 0x44ee80
void CAoAScene::InitPlayerShipControl(CGameShip* pcShip)
{
#line 2715
    AOA_ASSERT(pcShip);
    SetupDamageWindow(pcShip);
    g_cLog.Printf("CAOAScene::InitPlayerShipControls [%s][0x%08X]", pcShip->m_szName, pcShip->m_dwNetId);
    if (g_cJoystick.m_dwOptions & 1)
    {
        g_cJoystick.SetRange(pcShip->m_sState.m_usTurnRateX, pcShip->m_sState.m_usTurnRateY,
                             pcShip->m_sState.m_usTurnRateZ, 0xf0);
        g_cJoystick.SetDeadZone(8);
    }
    g_pGame->m_dwSavedThrottle = (unsigned short)pcShip->m_sState.m_sThrottle;
    if (!(pcShip->m_sState.m_dwControls & 0x8000))
    {
        DWORD dwThrottle = g_pGame->m_dwSavedThrottle;
        g_pGame->m_bUnkddb48 = false;
        pcShip->m_sState.m_sThrottle = (short)dwThrottle;
    }
    else
        pcShip->m_sState.m_sThrottle = 30000;
    m_iUnkFC = -1;
}

// FUNCTION: 0x44f600
void CAoAScene::SetupDamageWindow(CGameShip* pcShip)
{
    if (!pcShip)
    {
        g_cLog.Printf("WARNING: CAOAScene:: NULL passed for pcObject");
        return;
    }
    if (pcShip != g_pGame->GetSelf())
    {
        g_cLog.Printf("CAOAScene::SetupDamageWindow   PANIC ----- !!!!!!!!! ------- told to set up for [%s]", pcShip->m_szName);
        return;
    }
    CObjectSystems* pcSystems = pcShip->m_pcSystems;
    if (!pcSystems)
    {
        g_cLog.Printf("WARNING: CAOAScene:: No System Manager found");
        return;
    }
    g_cLog.Printf("CAOAScene::SetupDamageWindow Setting it up for [%s]", pcShip->m_szName);
    CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode;
    pcSystems->m_f88 = 0.1f;
    pcSystems->m_f80 = pcSystems->m_f84 = 50.0f;
    pcSystems->m_f8c = 0;
    pcSystems->FindByName("Hull");
    for (; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->m_pcItem;
        pcSystem->m_fLevel = pcSystem->GetMax();
        if (pcSystem->m_f70 != 0.0f)
            pcSystem->m_b96 = true;
    }
    m_pcRefresh->SetObject(pcShip->m_pcSystems);
    if (m_pcRefresh && m_pcRefresh->IsVisible())
        m_pcRefresh->UpdateSystems();
}

// FUNCTION: 0x449cf0 ?WakeupTimerProc@@YGXPAUHWND__@@IIK@Z
VOID CALLBACK WakeupTimerProc(HWND hWnd, UINT uMsg, UINT uTimer, DWORD dwTime)
{
    if (uTimer != 0x23434 || !g_pScene)
        return;
    int eAlive = !g_pScene->m_bUnk1b4;
    if (g_bQuit)
        return;
    if (eAlive == 0 && !g_pScene->m_pcGfx->IsActive())
    {
        g_pScene->Frame();
        return;
    }
    if (eAlive == 1)
    {
        g_pClientComm->Poll();
        if (g_hUpdateWnd)
            SendMessage(g_hUpdateWnd, 0x8000, 1, 0);
        return;
    }
    g_pClientComm->SendKeepAlive(0, eAlive);
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: 0x403880 ??_H@YGXPAXIHP6EX0@Z@Z
// FUNCTION: 0x414150 ??1CKeyInfo@@QAE@XZ
// FUNCTION: 0x44ae10 ??_GCAoAScene@@UAEPAXI@Z
