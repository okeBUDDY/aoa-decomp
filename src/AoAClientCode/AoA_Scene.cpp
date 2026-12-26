// D:\dv\aoa\src\AoAClientCode\AoA_Scene.cpp (ctor 0x44a730 onward).
// Only the small functions are here so far.
#include "StdAfx.h"
#include "../UtilCode/NoThrowDelete.hpp"
#include "../UtilCode/LogFile.hpp"
#include "AoAScene.h"
#include "AoAGfxChatWin.hpp"
#include "ChatMsg.h"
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
#include "../DirectXCode/DxTrails.hpp"
#include "../DirectXCode/DxTgtShipWin.hpp"
#include "../DirectXCode/DxTgtWin.hpp"
#include "../GfxCode/ExplosionHdlr.hpp"
#include "../GfxCode/GammaWin.hpp"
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
#include "../AoAIncludeCode/MusicEngine.hpp"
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
#include "AoA_SquadListWin.hpp"
#include "../AoAIncludeCode/SquadMgr.hpp"
#include "../GfxCode/ChaseView.hpp"

extern HWND g_hUpdateWnd;            // 0x5e3504

CDxTexShow*    g_pcTexShow;          // 0x5e352c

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

#define SAFE_DELETE(p) { if (p) { delete (p); (p) = NULL; } }

// FUNCTION: 0x44af20 ??1CAoAScene@@UAE@XZ
CAoAScene::~CAoAScene()
{
    SAFE_DELETE(m_pcMentor);
    if (m_pcSquadList && g_pGame && g_pGame->GetListenerList())
    {
        g_pGame->GetListenerList()->RemoveListener(m_pcSquadList);
        delete m_pcSquadList;
    }
    SAFE_DELETE(m_pcJoyWin);
    SAFE_DELETE(m_pcOptions);
    SAFE_DELETE(m_pcPilot);
    SAFE_DELETE(m_pcExplosions);
    SAFE_DELETE(m_pcKeyMgr);
    SAFE_DELETE(m_pcTgtWins);
    SAFE_DELETE(m_pcTgtWinMgr);
    g_pcGameWndMgr = NULL;
    SAFE_DELETE(m_pWndMgr);
    SAFE_DELETE(m_pcGfxWinMgr);
    SAFE_DELETE(m_pacSlots);
    SAFE_DELETE(m_pcMusic);
    SAFE_DELETE(m_pcChaseView);
    m_cEntries.Remove(-1, -1);
    SAFE_DELETE(m_pcWinMgr);
    g_pDx7Api = NULL;
    SAFE_DELETE(m_pcGfx);
}

// FUNCTION: 0x44b350 ?ActivateGfxEngine@CAoAScene@@QAEPAVCAoAGfx@@HH_N@Z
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
    m_pcGfx->SetUnk26e8(g_cLoginInfo.IsFlag5());
    if (bExclusive)
    {
        g_cLog.Printf("(LoginTrace) initializing device in EXCLUSIVE mode");
        CAoAGfx* pcGfx = m_pcGfx;
        pcGfx->InitDevice(g_hMainWnd, iDevice, 2);
    }
    else
    {
        g_cLog.Printf("(LoginTrace) initializing device in NORMAL mode");
        CAoAGfx* pcGfx = m_pcGfx;
        pcGfx->InitDevice(g_hMainWnd, iDevice, 1);
    }
    g_cLog.Printf("(LoginTrace) setting display mode (%d)", iMode);
    g_pClientComm->Poll();
    m_pcGfx->SetMode(iMode);
    g_cLog.Printf("Gfx Mode Set.");

    m_pcUserListDx->SetSurface(&m_pcGfx->m_c3DSurface);
    m_pcExplosions->SetObjMgr(m_pcGfx->GetObjMgr());
    m_pcGfxWinMgr->SetGfxEngine(m_pcGfx);
    m_pcTgtWinMgr->SetGfxEngine(m_pcGfx);
    m_pcTgtWinMgr->Init(3, g_pGame, g_pGame->GetArena());
    m_pcTgtWins->Setup();
    m_pcPointProj->Setup(m_pcGfx->GetTextMgr(), m_pcGfx->GetImageMgr(), &m_pcGfx->m_c3DSurface);
    m_pcMslDisplay->Setup();
    m_pcMslDisplay->MoveTo(1, m_pcGfx->GetHeight() - 200);
    if (g_pGame->m_acSelf[0].m_pcSystems != 0)
        m_pcMslDisplay->SetSystems(g_pGame->m_acSelf[0].m_pcSystems);
    m_pcWinMgr->Unknown514980();
    g_pcTexShow->Show(false);
    g_cDispMgr.PackColors(&m_pcGfx->m_cPrimary);
    g_cLog.Printf("Gfx mode Activated");

    if (bExclusive)
    {
        SRect& rcClip = m_pcGfx->m_rcClip;
        int iLeft = rcClip.left, iTop = rcClip.top, iRight = rcClip.right, iBottom = rcClip.bottom;
        RECT rc;
        rc.left = iLeft;
        rc.top = iTop;
        rc.right = iRight;
        rc.bottom = iBottom;
        ClipCursor(&rc);
    }
    m_pWndMgr->SetCenter(m_pcGfx->m_uWidth / 2, m_pcGfx->m_uHeight / 2);
    m_pcUserListDx->MoveTo(100, 100);
    m_pcPointProjWin->MoveTo(100, 100);
    m_pcPointProjWin->Show(true);

    COptionsDisplay* pcOptions = m_pcOptions;
    m_pcWinMgr->Add(pcOptions, false);
    pcOptions->MoveTo(0, 0);
    pcOptions->SetSize(m_pcGfx->GetWidth(), m_pcGfx->GetHeight());
    m_pcOptions->Setup(&m_pcGfx->m_c3DSurface);
    m_pcWinMgr->Add(m_pcMentor, false);
    m_pcMentor->Setup(&m_pcGfx->m_c3DSurface);
    m_pcMentor->MoveTo(100, 100);
    m_pcMentor->SetSize(300, 200);
    m_pcPointProj->Show(true);

    g_cLog.Printf("(LoginTrace) initializing windows");
    Initialize();
    m_pcGfxWinMgr->Add(m_pcGfx->GetGunHeatDisplay(), false);
    m_pcGfx->GetGunHeatDisplay()->SetScreenPos(30, 380, true);
    m_pcGfxWinMgr->SaveState();
    m_pcGfxWinMgr->HideAll();
    m_pcGfxWinMgr->Find("AoA Info Win")->Show();
    m_pcGfxWinMgr->Draw((unsigned long)m_pcGfx->GetTarget());
    m_pcGfxWinMgr->RestoreState();
    m_pcOptions->Show(false);

    m_pcScale->Set(g_cLoginInfo.GetF28());
    g_pcGunshots->SetProjPlane(g_pDx7Api->GetViewDist());
    LoadSettings();
    m_pcWinMgr->SaveState();
    if (!m_bUnk1b4)
        m_pcWinMgr->HideAll();
    m_pcGfxWinMgr->SaveState();
    if (!m_bUnk1b4)
        m_pcGfxWinMgr->HideAll();
    m_pcGfx->ClearPicture(0);
    m_pcGfx->PageFlip(true);
    g_cLog.Printf("Gfx Initialization completed.");
    g_cLog.Printf("(LoginTrace) ActivateGfxEngine()..End");

    m_cDwords[0] = m_pcGfx->GetTextMgr()->CreateText("Bounty: 999999", 0, 0, 0);
    m_cDwords[1] = m_pcGfx->GetTextMgr()->CreateText("Flag: 999.99", 0, 0, 0);
    m_cDwords[2] = m_pcGfx->GetTextMgr()->CreateText("Intercept Mode", 3, 0, 0);
    m_cDwords[3] = m_pcGfx->GetTextMgr()->CreateText("<NO DAM>", 0, 0, 0);
    m_cDwords[4] = m_pcGfx->GetTextMgr()->CreateText("Vector Lock Engaged", 2, 0, 0);
    m_pcPointProjWin->SetTextMgr(m_pcGfx->GetTextMgr());

    unsigned int i;
    for (i = 0; i < 3; i++)
    {
        CAoATgtWin* pcWin = m_pcTgtWinMgr->GetIndexedWin(i);
        SRect rc = pcWin->GetViewRect();
        if (!m_pcGfx->AddPreRenderItem(rc.GetWidth(), rc.GetHeight()))
            pcWin->Enable(false);
    }

    g_cLog.Printf("(LoginTrace) creating view objects");
    CStr cInfo;
    cInfo.Format("(Gfx Info) Display(%s) Desc(%s) Count(%d)",
                 m_pcGfx->GetDriverName(),
                 m_pcGfx->GetDriverDesc(),
                 m_pcGfx->GetDriverCount());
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
    if (g_cLoginInfo.IsNewAccount())
        m_pcMentor->Show(true);
    else
        m_pcMentor->Show(false);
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

#define ABS(v) ((v) > 0 ? (v) : -(v))
#define ROUND(f) ((int)((f) >= 0 ? (f) + 0.5 : (f) - 0.5))

// Flight-input flags (0x5e3904). Only the bits seen so far.
struct SFlightInput
{
    DWORD m_dwUnk0 : 11;
    DWORD m_bMouse : 1;             // bit 11 flying with the mouse
    DWORD m_dwUnk12 : 1;
    DWORD m_bJoystick : 1;          // bit 13 flying with the joystick

    bool IsJoystick() const { return m_bJoystick; }
};
extern SFlightInput g_sFlightInput;  // 0x5e3904

// Moves the view and the ships, and lists the ships in sight.
inline void CAoAScene::UpdateShips(CGameSelf* pcSelf, CGameShipLabel* pcLabel)
{
    CGameShip* pcTarget = pcSelf->m_pTarget;
    if (pcTarget != NULL && (!pcTarget->m_bUnk223 || pcTarget->m_bDead))
    {
        g_pGame->SetTarget(pcSelf, NULL, false);
        pcTarget = NULL;
    }
    CRangeDisplay* pcMap = m_pcMap;
    CArenaInfo* pcArena = g_pGame->GetArena();
    pcArena->SetSize(pcMap->m_iNear * 10, pcMap->m_iFar * 10);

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
            const D3DVECTOR& rvPos = *m_pcChaseView->m_pvPos;
            vEye = rvPos - m_pcChaseView->m_vTarget;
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
            pcTarget->m_pLabel->DrawLabel(&pcLabel->m_cModel,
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

        CVector vLook(pcLabel->m_cModel.m_cFrame.m_vRight * fDx + pcLabel->m_cModel.m_cFrame.m_vUp * fDy +
                      pcLabel->m_cModel.m_cFrame.m_vDir * 512.0f);
        vLook.Normalize();

        bool bKeys = false;
        float fTurnX = pcSelf->m_sState.m_usTurnRateX * fDx * 0.004f;
        float fTurnY = pcSelf->m_sState.m_usTurnRateY * fDy * 0.004f;
        if (m_bUnk1b5 && !m_bUnk1b6)
        {
            bKeys = m_pcKeyMgr->IsDown(6);
            bKeys |= m_pcKeyMgr->IsDown(7);
            bKeys |= m_pcKeyMgr->IsDown(4);
            bKeys |= m_pcKeyMgr->IsDown(5);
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
                if (ABS(m_pWndMgr->GetMoveX()) > 50 || ABS(m_pWndMgr->GetMoveY()) > 50)
                    SetPilotTarget(0);
            }
        }
        pcSelf->Update(m_dwFrameTime);
        if (m_bUnk1b5 && !m_bUnk1b6 && !bKeys && (g_fLookY > 0.0f || g_fLookX > 0.0f))
        {
            int iDriftX = ROUND(tanf(g_fDriftX) * 512.0f);
            int iDriftY = ROUND(tanf(g_fDriftY) * 512.0f);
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
    CShipSystem* pcShields = pcSelf->GetSystems()->Get(4);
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
            CArenaInfo* pcInfo = g_pGame->m_pcArena;
            if (!pcInfo->IsTargetable(pcInfo->GetEntry(i), 0))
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
            g_pGame->Eject(pcSelf, g_pGame->Lookup439e30(pcSelf->GetUnk2c8()));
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
                    pcShip->m_pLabel->DrawLabel(pcModel,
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
        if (!pcShip->m_bUnk223 || pcShip == pcTarget)
            continue;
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
                    pcShip->m_pLabel->DrawLabel(pcModel,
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
        m_pcGfx->UpdateView(pView);
        m_pcGfx->DrawArena(g_pGame->m_pcArena, pView);
        CGameShip* pcFocus = g_pGame->m_pcArena->GetFocusShip();
        if (g_pcTgtShipWin != NULL && pcFocus != NULL && pcFocus->m_pcSystems != NULL)
            g_pcTgtShipWin->SetShip(pcFocus->m_pcSystems, (CGfxObj*)pcFocus->m_pLabel, false);
    }
    Update44f560();
    m_pcMentor->m_pcText->Update();
}

// NEAR MISS: 10 bytes, only registers: dwControls is in ebx and lPos in edx in the exe, here in edx and edi. dwControls
// weighs 7 and lPos 6 (weights.py). With m_fTurnY stored in both ways of IsInvertY() the weights turn, but then the 0
// loses ebp; a second test of lPos around the store of m_fTurnX brings it back (0 bytes on a copy, both ways the same).
// FUNCTION: 0x44c090 ?UpdateActiveEntityList@CAoAScene@@QAE_NXZ
bool CAoAScene::UpdateActiveEntityList()
{
    (this->*m_pfnUnk18)();
    g_pClientComm->Poll();
    m_dwUnkE8 = 0;
    memset(m_pacSlots, 0, 100 * sizeof(DWORD));

    CGameSelf* pcSelf = g_pGame->GetSelf();
    CGameShipLabel* pcLabel = pcSelf->m_pLabel;
    if (pcLabel != NULL)
        UpdateShips(pcSelf, pcLabel);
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
    if (!g_sFlightInput.IsJoystick())
        return true;

    CGameSelf* pcPlayer = g_pGame->GetSelf();
    if (g_iJoyMode == 0)
    {
        float fSens = m_pcJoyWin != NULL ? m_pcJoyWin->GetCurve() : 0.5f;
        DWORD dwControls = pcPlayer->m_sState.m_dwControls;
        float fLin = (0.25f - fSens) * -4.0f;
        float fSq = 1.0f - fLin;
        if (!(dwControls & SHIP_CTRL_LOCK_Y))
        {
            long lPos = g_cJoystick.m_lY;
            float f = (float)lPos / (float)g_cJoystick.m_iRangeY;
            float fAbs = f > 0.0f ? f : -f;
            float fOut = fAbs * fLin + f * f * fSq;
            if (lPos < 0)
                fOut = -fOut;
            fOut = g_cJoystick.m_iRangeY * fOut;
            if (g_cLoginInfo.IsInvertY())
                fOut = -fOut;
            pcPlayer->m_sState.m_fTurnY = fOut;
        }
        if (!(dwControls & SHIP_CTRL_LOCK_X))
        {
            long lPos = g_cJoystick.m_lX;
            float f = (float)lPos / (float)g_cJoystick.m_iRangeX;
            float fAbs = f > 0.0f ? f : -f;
            float fOut = fAbs * fLin + f * f * fSq;
            if (lPos < 0)
                fOut = -fOut;
            pcPlayer->m_sState.m_fTurnX = g_cJoystick.m_iRangeX * fOut;
        }
        if (!(dwControls & SHIP_CTRL_LOCK_Z))
        {
            long lPos = g_cJoystick.m_lZ;
            float f = (float)lPos / (float)g_cJoystick.m_iRangeZ;
            float fAbs = f > 0.0f ? f : -f;
            float fOut = fAbs * fLin + f * f * fSq;
            if (lPos < 0)
                fOut = -fOut;
            pcPlayer->m_sState.m_fTurnZ = g_cJoystick.m_iRangeZ * fOut;
        }
        if (m_pcPilot->m_pTarget != NULL)
        {
            int iDead = g_cJoystick.m_iRangeX / 4;
            if (ABS(g_cJoystick.m_lX) > iDead || ABS(g_cJoystick.m_lY) > iDead)
                SetPilotTarget(0);
        }
    }
    else if (g_iJoyMode == 1)
    {
        SShipState* psState = &g_pGame->GetSelf()->m_sState;
        psState->m_fTurnY = 0.0f;
        psState->m_fTurnX = 0.0f;
        psState->m_fTurnZ = 0.0f;
        int iDead = g_cJoystick.m_iRangeX / 10;
        if (g_cJoystick.m_lX > iDead)
            psState->m_dwControls = (psState->m_dwControls & ~0x100) | 0x200;
        else if (g_cJoystick.m_lX < -iDead)
            psState->m_dwControls = (psState->m_dwControls & ~0x200) | 0x100;
        else
            psState->m_dwControls &= ~0x300;
        if (g_cJoystick.m_lY > iDead)
            psState->m_dwControls = (psState->m_dwControls & ~0x400) | 0x800;
        else if (g_cJoystick.m_lY < -iDead)
            psState->m_dwControls = (psState->m_dwControls & ~0x800) | 0x400;
        else
            psState->m_dwControls &= ~0xc00;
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
    SFlightLimits* psLimits = pcMe->m_pcSystems->GetLimits();
    if (g_cLoginInfo.IsJoyThrottleTrim())
    {
        int iRange = g_cJoystick.m_iRangeThrottle;
        int iDead = iRange / 10;
        int iPos = g_cJoystick.m_lThrottle - (iRange >> 1);
        static int s_iLastTrim = iPos;
        if (iPos != s_iLastTrim)
        {
            s_iLastTrim = iPos;
            if ((iPos > 0 ? iPos : -iPos) > iDead)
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
        float fMax = (float)psLimits->m_usMaxSpeed;
        float fRange = (float)g_cJoystick.m_iRangeThrottle;
        float fK = (30000.0f - fMax) / (fRange * fRange * fRange);
        fRange = (int)((fRange - g_cJoystick.GetThrottle()) * 0.1f) * 10.0f;
        float fThrottle = fMax + (fRange * fRange * fRange) * fK;
        double dThrottle = fThrottle >= 0.0f ? fThrottle + 0.5 : fThrottle - 0.5;
        if (m_iUnkFC >= 0 && m_iUnkFC != g_cJoystick.GetThrottle())
            pcMe->m_sState.m_sThrottle = (short)dThrottle;
        if (m_iUnkFC >= 0 || g_cJoystick.GetThrottle() != 0)
            m_iUnkFC = g_cJoystick.GetThrottle();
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
                m_pcGfx->DrawCursor(m_pWndMgr->GetX(), m_pWndMgr->GetY(), 0);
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
                    m_pcGfx->DrawCursor(m_pWndMgr->GetX(), m_pWndMgr->GetY(), 0);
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
// FUNCTION: 0x42b590 ?Add@?$CVarArray@I@@QAEIIPBI@Z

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
void CAoAScene::OnEvent7(CGameShip* pcShip)
{
    m_pcGfx->RemoveShip(pcShip);
    if (g_pGame->GetArena()->HasShip(pcShip->GetNetId()))
    {
        CArenaInfo* pcArena = g_pGame->m_pcArena;
        pcArena->SetWindowTarget(pcArena->FindWindow(pcShip->GetNetId()), 0);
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
void CAoAScene::InitPlayerShipControl(CGameShip* pcObject)
{
#line 2715
    AOA_ASSERT(pcObject);
    SetupDamageWindow(pcObject);
    g_cLog.Printf("CAOAScene::InitPlayerShipControls [%s][0x%08X]", pcObject->m_szName, pcObject->m_dwNetId);
    if (g_cJoystick.m_dwOptions & 1)
    {
        g_cJoystick.SetRange(pcObject->m_sState.m_usTurnRateX, pcObject->m_sState.m_usTurnRateY,
                             pcObject->m_sState.m_usTurnRateZ, 0xf0);
        g_cJoystick.SetDeadZone(8);
    }
    g_pGame->m_dwSavedThrottle = (unsigned short)pcObject->m_sState.m_sThrottle;
    if (!(pcObject->m_sState.m_dwControls & 0x8000))
    {
        DWORD dwThrottle = g_pGame->m_dwSavedThrottle;
        g_pGame->m_bUnkddb48 = false;
        pcObject->m_sState.m_sThrottle = (short)dwThrottle;
    }
    else
        pcObject->m_sState.m_sThrottle = 30000;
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

static const float s_fMaxRange = 150000.0f;
// FUNCTION: 0x449cb0
static float s_fMaxRangeSq = s_fMaxRange * s_fMaxRange;     // 0x5e35b0 not read anywhere (placeholder name)

// FUNCTION: 0x449cd0 ?ShowSceneMessage@@YAXPBD@Z
void ShowSceneMessage(const char* pcText)
{
    if (g_pScene)
        g_pScene->ShowMessage(pcText);
}

// the exit code of the last message
// FUNCTION: 0x44eca0
// FUNCTION: 0x44eb70 ?ShowMessage@CAoAScene@@QAEXPBD@Z
void CAoAScene::ShowMessage(const char* pcText)
{
    static CStr s_cLastMessage(0x80);
    if (!m_cEntries[2].IsVisible())
    {
        m_cEntries[2].Clear();
        s_cLastMessage.Empty();
    }
    if (strcmp(s_cLastMessage.Str(), pcText ? pcText : "") != 0)
    {
        m_cEntries[2].Printf(pcText);
        m_cEntries[2].NewLine();
        m_cEntries[2].Unfocus(true);
        s_cLastMessage.Set(pcText);
    }
    m_cEntries[2].Show();
}

// FUNCTION: 0x44ecc0 ?ShowChat@CAoAScene@@QAEXHPAVCTargetFilter@@PBD@Z
void CAoAScene::ShowChat(int iFrom, CTargetFilter* pcTarget, const char* pcText)
{
    SChatMsg sMsg;
    if (pcTarget)
        sMsg.m_cTarget = *pcTarget;
    else
        sMsg.m_cTarget.SetFlag40(true);
    unsigned int uLength = strlen(pcText);
    char* pcLine = new char[uLength + 1];
    pcLine[uLength] = '\0';
    for (unsigned int i = 0; i < uLength; i++)
    {
        // never true: a char is signed
        if (pcText[i] == 0xa9)
            pcLine[i] = '%';
        else
            pcLine[i] = pcText[i];
    }
    g_cLog.Printf("CAOAScene::MessageFrom [%s]", pcLine);
    m_pcChatWin->Receive(iFrom, &sMsg, pcLine);
    if (pcLine)
        delete [] pcLine;
}

// FUNCTION: 0x44be00 ?Update44be00@CAoAScene@@QAEXXZ
void CAoAScene::Update44be00()
{
    if (!m_pcMusic->m_bReady)
        return;
    m_pcMusic->Update();
    m_pcMusic->Stop();
    if (g_pTimer->m_dwNow <= m_dwUnk18c)
        return;
    m_dwUnk18c = g_pTimer->m_dwNow + 1000;

    // the mood goes with the shields and down with the ships that are after the own one
    unsigned int uMood;
    CShipSystem* pcShields = g_pGame->GetSelf()->m_pcSystems->Get(4);
    if (pcShields)
    {
        float fShields = pcShields->m_fLevel / pcShields->m_fMax;
        if (fShields < 0.1f)
            uMood = 0;
        else if (fShields < 0.2f)
            uMood = 1;
        else if (fShields < 0.3f)
            uMood = 2;
        else if (fShields < 0.4f)
            uMood = 3;
        else if (fShields < 0.6f)
            uMood = 4;
        else if (fShields < 0.8f)
            uMood = 7;
        else
            uMood = 8;
        for (unsigned int i = 0; i < g_pGame->m_usLimit; i++)
        {
            CGameShip* pcShip = g_pGame->GetShip(i);
            if (!pcShip)
            {
                g_cLog.Printf("WARNING CAOAScene::UpdateMusicEngine obj %d did not index", i);
                continue;
            }
            if (pcShip->m_bUnk223 && pcShip->m_bUnk1ed && pcShip->m_pcUnk2bc == g_pGame->m_acSelf && uMood > 0)
                uMood--;
        }
    }
    else
        uMood = 3;
    m_pcMusic->SetMood(uMood);
}

struct SScreenPoint : public POINT
{
    SScreenPoint(int iX, int iY) { x = iX; y = iY; }
};

// The length with y and z squared and added first (placeholder name)
struct CShipVector : public CVector
{
    CShipVector(float fX, float fY, float fZ) : CVector(fX, fY, fZ) {}
    float GetSquare() const { return (x * x) + ((float)(y * y) + (float)(z * z)); }
    float GetLen() const { return sqrtf(GetSquare()); }
};

// FUNCTION: 0x44d690 ?DrawFlight@CAoAScene@@QAEXXZ
void CAoAScene::DrawFlight()
{
    if (g_pGame->GetSelf()->m_bInSafeZone)
    {
        for (int i = 0; i < g_pGame->GetArena()->GetEntryCount(); i++)
            g_pGame->GetArena()->SetPercentLock(0.0f, i);
    }
    else
        g_pGame->GetArena()->UpdateLocks();

    if (IsUnk1ba())
        GetTgtWinMgr()->Update();
    else
        m_pcTgtWins->Update();

    if (!m_pcGfx->IsActive())
        m_pcGfx->GetTrails()->Update(g_pDx7Api->GetView());

    if (m_pcGfx->IsActive() && !m_pcOptions->IsVisible())
    {
        IDirect3DDevice7* piDevice = m_pcGfx->GetDev();
        // the pictures of the target windows
        unsigned int i;
        if (IsUnk1ba())
        {
            for (i = 0; i < 3; i++)
            {
                CAoATgtWin* pcWin = GetTgtWinMgr()->GetIndexedWin(i);
                SGfxElem4424e0* psView = m_pcGfx->GetUnk2af0(i);
                if (!psView)
                    pcWin->Enable(false);
                else if (pcWin && pcWin->m_bView && pcWin->m_bViewDirty && pcWin->m_pcTarget && pcWin->IsVisible())
                {
                    SRect rcView = pcWin->GetViewRect();
                    CGameShip* pcTarget = pcWin->m_pcTarget;
                    psView->m_pcItem = (CGfxItemBase*)pcTarget->GetLabel();
                    CDxMesh::ToD3DInverse(&psView->m_sMatrix, pcWin->GetView());
                    psView->MoveTo(pcWin->m_rcHit.left + rcView.left, pcWin->m_rcHit.top + rcView.top);
                }
                else
                    psView->m_pcItem = NULL;
            }
        }
        else
        {
            for (i = 0; i < CDxTgtWinSet::WIN_COUNT; i++)
            {
                CDxTgtWin* pcWin = m_pcTgtWins->GetWin(i);
                SGfxElem4424e0* psView = m_pcGfx->GetUnk2af0(i);
                if (!psView)
                    pcWin->SetView(false);
                else if (pcWin && pcWin->m_bView && pcWin->m_bViewDirty && pcWin->m_pcTarget && pcWin->IsVisible())
                {
                    SRect* prcView = pcWin->GetViewRect();
                    CGameShip* pcTarget = pcWin->m_pcTarget;
                    psView->m_pcItem = (CGfxItemBase*)pcTarget->GetLabel();
                    CDxMesh::ToD3DInverse(&psView->m_sMatrix, pcWin->GetView());
                    psView->MoveTo(pcWin->m_sScreen.left + prcView->left, pcWin->m_sScreen.top + prcView->top);
                }
                else
                    psView->m_pcItem = NULL;
            }
        }
        m_pcGfx->UpdateRenderElements(true);
        m_pcExplosions->Update(g_pDx7Api->GetView());
        m_pcGfx->ExtendRange(m_pcExplosions->GetNearest(), m_pcExplosions->GetFarthest());
        m_pcGfx->ShowCounter(g_dwPlayTime, m_dwFrameCount, m_dwFps);

        // the texts
        CStr cText;
        cText.Format("Bounty: %.1f", g_pGame->GetSelf()->m_fBounty);
        {
            g_pDx7Api->GetTextMgr()->PlaceText(0, m_cDwords[0], cText, 0xff00ff00, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, 17), false, 2);
        }
        if (g_pGame->GetSelf()->GetFlag())
        {
            cText.Format("Flag: %.1f", g_pGame->GetSelf()->GetUnk1c4() * 0.001f);
            g_pDx7Api->GetTextMgr()->PlaceText(0, m_cDwords[1], cText, 0xffff0000, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, 30), false, 2);
        }
        if (m_pcPilot->m_bUnk60)
        {
            g_pDx7Api->GetTextMgr()->PlaceText(0, m_cDwords[2], NULL, 0xffff0000, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, (m_pcGfx->m_uHeight >> 1) - 85), false, 2);
        }
        else if ((g_pGame->GetSelf()->m_sState.m_dwControls & 2) == 2)
        {
            g_pDx7Api->GetTextMgr()->PlaceText(0, m_cDwords[4], NULL, 0xff637de7, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, 35), false, 2);
        }
        if (g_pGame->GetSelf()->m_bInvulnerable)
        {
            g_pDx7Api->GetTextMgr()->PlaceText(0, m_cDwords[3], NULL, 0xffff0000, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, (m_pcGfx->m_uHeight >> 1) - 100), false, 2);
        }

        GetPointProjWin()->Update(g_pTimer->GetNow());
        m_pcGfx->ClearPicture(m_pcGfx->GetUnk26e8());
        piDevice->BeginScene();
        if (m_pcGfx->GetUnk26e8())
            m_pcGfx->DrawBackground(0);
        m_pcGfx->DrawStars(0);
        m_pcGfx->DrawWorld(0);
        GetPointProj()->Draw(piDevice, 0);
        GetMslDisplay()->Update();
        GetMslDisplay()->Draw();
        m_pcGfx->DrawHud(0);
        GetUserListDx()->Update(g_pTimer->GetNow());
        GetUserListDx()->Draw(piDevice);
        m_pcOptions->Render(piDevice, 0);
        if (!IsUnk1ba())
            m_pcTgtWins->Draw();
        m_pcGfx->DrawPreRendered(0);
        if (!g_bDrawGfxWins && GetWndMgr()->m_bShowCursor && m_bUnk1b6)
            m_pcGfx->DrawCursor(GetWndMgr()->GetX(), GetWndMgr()->GetY(), 0);
        piDevice->EndScene();
        GetShipSysWin()->Unknown430750(NULL);
        if (g_bDrawGfxWins && IsUnk1ba())
            GetTgtWinMgr()->Draw((unsigned long)m_pcGfx->GetTarget());
    }

    CGameShip* pcSelf = g_pGame->GetSelf();
    CShipVector vVel(pcSelf->m_sState.GetVelocity().x, pcSelf->m_sState.GetVelocity().y, pcSelf->m_sState.GetVelocity().z);
    GetPointProj()->SetSpeed((int)(vVel.GetLen() * 0.1f),
                            (WORD)pcSelf->m_sState.m_sThrottle / 10);
}

// where a direction is left on the radar's round parts: front to the side, side to the back
#define SCAN_ABS(val) ((val) > 0.0f ? (val) : -(val))

// FUNCTION: 0x44ef80 ?AddEntity@CAoAScene@@QAEXPAUSShipState@@@Z
void CAoAScene::AddEntity(SShipState* psState)
{
    bool bFront = true;
    SShipState& rsSelf = g_pGame->GetSelf()->m_sState;
    float fDz = psState->m_vPos.z - rsSelf.m_vPos.z;
    float fDy = psState->m_vPos.y - rsSelf.m_vPos.y;
    float fDx = psState->m_vPos.x - rsSelf.m_vPos.x;
    float fZ = fDx * rsSelf.m_aafAxis[0][2] + fDy * rsSelf.m_aafAxis[1][2] + fDz * rsSelf.m_aafAxis[2][2];
    float fX = fDx * rsSelf.m_aafAxis[0][0] + fDy * rsSelf.m_aafAxis[1][0] + fDz * rsSelf.m_aafAxis[2][0];
    float fY = -(fDx * rsSelf.m_aafAxis[0][1] + fDy * rsSelf.m_aafAxis[1][1] + fDz * rsSelf.m_aafAxis[2][1]);
    float fSq = fX * fX;
    fSq += fY * fY;
    float fLen = (float)sqrt(fSq);
    float fAngle = (float)atan(fLen / fZ);
    fAngle = SCAN_ABS(fAngle);
    float fRadius;
    if (fZ >= 0.0f)
        fRadius = (fAngle / 1.5707964f) * m_cInput.m_sFrontRadius;
    else if (fAngle < 0.78539816f)
    {
        fRadius = (fAngle / 0.78539816f) * m_cInput.m_sSideRadius;
        bFront = false;
    }
    else
        fRadius = ((0.78539816f - (fAngle - 0.78539816f)) / 0.78539816f) * m_cInput.m_sUnk0e + m_cInput.m_sFrontRadius;
    float fScale = fRadius / fLen;
    fScale = SCAN_ABS(fScale);
    if (bFront)
    {
        m_pacSlots[m_dwUnkE8].m_wX = (short)(fX * fScale) + m_cInput.m_sFrontX;
        m_pacSlots[m_dwUnkE8].m_wY = (short)(fY * fScale) + m_cInput.m_sFrontY;
    }
    else
    {
        m_pacSlots[m_dwUnkE8].m_wX = (short)(fX * fScale) + m_cInput.m_sSideX;
        m_pacSlots[m_dwUnkE8].m_wY = (short)(fY * fScale) + m_cInput.m_sSideY;
    }
}

static bool s_bShipFlag = true;      // 0x5c6d8e the flag a double click gives a ship (placeholder name)
static bool s_bPicked = false;       // 0x5e35d0 a click has chosen a ship, until the mouse changes (placeholder name)

// FUNCTION: 0x44f730 ?Fn44f730@CAoAScene@@QAEXXZ
void CAoAScene::Fn44f730()
{
    if (!m_pcGfx->m_bActive || !m_bUnk1b6)
        return;
    if (m_pWndMgr->m_sLeft.m_bPressed)
        s_bShipFlag = true;
    if (m_pWndMgr->m_sRight.m_bPressed)
        s_bShipFlag = !s_bShipFlag;
    if (s_bPicked == true && m_pWndMgr->m_bChanged)
        s_bPicked = false;

    if (m_pcOptions->m_bVisible)
    {
        m_pcOptions->OnMouse(m_pWndMgr);
        return;
    }
    if (m_pcWinMgr->OnMouse(m_pWndMgr))
        return;
    if (!m_bUnk1ba && m_pcTgtWins->OnMouse(m_pWndMgr))
        return;
    if (!s_bPicked && m_pWndMgr->m_pcGrabWin)
    {
        m_pWndMgr->m_pcGrabWin->Unknown6(m_pWndMgr);
        return;
    }
    CGfxWinBase* pcWin = NULL;
    if (!s_bPicked)
    {
        pcWin = m_pcGfxWinMgr->MouseHit(m_pWndMgr);
        if (!pcWin)
        {
            if ((m_pWndMgr->m_sLeft.m_bPressed || m_pWndMgr->m_sRight.m_bPressed) && m_pcGfxWinMgr->m_pcFocus)
                m_pcGfxWinMgr->m_pcFocus->Unfocus(false);
            pcWin = m_pcTgtWinMgr->MouseHit(m_pWndMgr);
        }
        if (pcWin && m_pWndMgr->IsHeld(1))
            {
            CArenaInfo* pcArena = g_pGame->m_pcArena;
            pcArena->m_cWindow = (char)m_pcTgtWinMgr->GetFocusedWin();
        }
    }
    if (!pcWin)
    {
        CGameShip* pcShip = m_pcGfx->PickShip(m_pWndMgr->GetX(), m_pWndMgr->GetY());
        if (pcShip)
        {
            if (m_pWndMgr->IsHeld(8))
            {
                m_pcGfx->SetShipFlag(pcShip, s_bShipFlag);
                s_bPicked = true;
            }
            if (m_pWndMgr->IsHeld(1))
            {
                g_pGame->m_pcArena->SetWindowTarget(g_pGame->m_pcArena->m_cWindow, pcShip->m_dwNetId);
                s_bPicked = true;
            }
        }
    }
    if (m_pWndMgr->IsHeld(4) && pcWin)
        pcWin->SendToBack();
}

// FUNCTION: 0x44f5e0 ?Fn44f5e0@CAoAScene@@QAEXXZ
void CAoAScene::Fn44f5e0()
{
    if (m_pcRefresh && m_pcRefresh->IsVisible())
        m_pcRefresh->UpdateSystems();
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: 0x403880 ??_H@YGXPAXIHP6EX0@Z@Z
// FUNCTION: 0x414150 ??1CKeyInfo@@QAE@XZ
// FUNCTION: 0x44ae10 ??_GCAoAScene@@UAEPAXI@Z
// FUNCTION: 0x456030 ??_G?$CPtrDNode@V?$CClassViewOf@VCAoAGame@@@@@@UAEPAXI@Z
// FUNCTION: 0x456160 ?Add@?$CVarArray@VCGfxTxtWin@@@@QAEIIPBVCGfxTxtWin@@@Z
// FUNCTION: 0x4568d0 ??_ECGfxTxtWin@@UAEPAXI@Z
// FUNCTION: 0x44ae70 ??_GCGameView@@UAEPAXI@Z
// FUNCTION: 0x44ae90 ??_GCDxTgtWinSet@@UAEPAXI@Z
// FUNCTION: 0x44d3b0 ??D@YA?AU_D3DVECTOR@@ABU0@M@Z
// FUNCTION: 0x44dda0 ?Normalize@CVector@@QAEMXZ
