// D:\dv\aoa\src\AoAClientCode\AoA_Scene.cpp (ctor 0x44a730 onward).
// Only the small functions are here so far.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "Timer.hpp"
#include <math.h>
#include "Dx7Api.hpp"
#include "DataStream.hpp"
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
#include "SpeedDisplay.hpp"
#include "ShipSysMgrWin.hpp"
#include "TimeWinDx.hpp"
#include "UserListDx.hpp"
#include "DxMslDisplay.hpp"
#include "DxTexShow.hpp"
#include "DxTrails.hpp"
#include "DxTgtShipWin.hpp"
#include "DxTgtWin.hpp"
#include "ExplosionHdlr.hpp"
#include "GammaWin.hpp"
#include "GfxSlider.hpp"
#include "WinMgr.hpp"
#include "AoAGame.h"
#include "AoAClient.h"
#include "ClientComm.h"
#include "PlayerLoginInfo.hpp"
#include "KeyInfo.hpp"
#include "DxGunHeatDisplay.hpp"
#include "AoAAssert.hpp"
#include "AoA_Gunshot.hpp"
#include "MusicEngine.hpp"
#include "ResMgr.hpp"
#include "AoA_DispMgr.hpp"
#include "Joystick.hpp"
#include "AutoPilot.hpp"
#include "ZoneHandler.hpp"
#include "aoa_sound.hpp"
#include "GfxTxtWin.hpp"
#include "AOAStationDlg.h"
#include "DxShotHit.hpp"
#include "AoA_SquadListWin.hpp"
#include "SquadMgr.hpp"
#include "ChaseView.hpp"
#include "WinDropList.hpp"
#include "GfxWin.hpp"
#include "AoA_UsrLstWin.hpp"
#include "AoA_InfoWin.hpp"
#include "AoA_PrefChange.hpp"
#include "DataFile.hpp"
#include "TargetWindow.hpp"
#include <fstream.h>
#include "PracticeDrones.hpp"
#include "AoAScene.h"
#pragma hdrstop
#line 66 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Scene.cpp"

extern HWND g_hResDlg;            // 0x5e3504

// GLOBAL: AOA_2_8_0 0x5e3524
CAoAScene*     g_pcScene;
// GLOBAL: AOA_2_8_0 0x5e352c
CDxTexShow*    g_pcDxTexShow;
// GLOBAL: AOA_2_8_0 0x5e3530
CDxTgtShipWin* g_pcDxTgtShip;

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

extern CTimer* g_pcTime;                 // 0x5e350c
extern int g_iSceneExit;                 // 0x5e35bc nonzero ends the frame loop

extern bool g_bDrawGfxWins;              // 0x5c6d8c


extern bool g_bLoginCheck1;            // 0x5e34d1

inline CGfxTxtWin& CAoAScene::GetEntry(int iEntry)
{
    return m_cEntries[iEntry];
}

inline void CAoAScene::RecallKeymap(int iConfig)
{
    CStr cText(128);
    if (m_pcKeyMgr->RecallConfig(iConfig))
        cText.Format("Keymap[%d] Recalled.", iConfig);
    else
        cText.Format("Status (RecallKeymap) keymap[%d] not available.", iConfig);
    ShowMessage(cText);
}

// Frame statistics kept by the main window's obj (0x40b150).

extern CTimer*     g_pcTime;          // 0x5e350c
extern DWORD g_dwFps;                 // 0x5e451c
// GLOBAL: AOA_2_8_0 0x5c6d8c
bool  g_bDrawGfxWins = true;
bool  g_bUnk5c6d8d = true;             // 0x5c6d8d nothing uses it
DWORD g_dwUnused12 = 0;                // 0x5e35b4 nothing in the exe refers to it (placeholder name)
// GLOBAL: AOA_2_8_0 0x5e35b8
DWORD g_dwPlayTime = 0;                // ms summed over frames
// GLOBAL: AOA_2_8_0 0x5e35bc
int   g_iSceneExit = 0;                // nonzero ends the frame loop
extern DWORD g_dwFrameStatA;          // 0x60781c cleared each frame
extern DWORD g_dwFrameStatB;          // 0x607820
extern CResMgr     g_cResMgr;         // 0x5e4200
// GLOBAL: AOA_2_8_0 0x5e35c0
bool  g_bTerrainLoaded = false;
// GLOBAL: AOA_2_8_0 0x5e35c4
DWORD g_dwTickAhead = 0;               // now + 21 ms

// SYNTHETIC: AOA_2_8_0 0x449c80
// $E
// SYNTHETIC: AOA_2_8_0 0x449ca0
// $E
// GLOBAL: AOA_2_8_0 0x5e3538
CPracticeDrones g_cPracticeShips;
DWORD g_dwUnread10;                    // 0x5e3534 nothing in the exe refers to these three (placeholder names)
DWORD g_adwUnused1[12];                // 0x5e357c

// GLOBAL: AOA_2_8_0 0x595424
static const float s_fMaxRange = 150000.0f;
// SYNTHETIC: AOA_2_8_0 0x449cb0
// $E
// GLOBAL: AOA_2_8_0 0x5e35b0
static float s_fSeeRangeSq = s_fMaxRange * s_fMaxRange;     // not read anywhere (placeholder name)

// FUNCTION: AOA_2_8_0 0x449cd0
// ?ShowSceneMessage@@YAXPBD@Z
void ShowSceneMessage(const char* pcText)
{
    if (g_pcScene)
        g_pcScene->ShowMessage(pcText);
}

// FUNCTION: AOA_2_8_0 0x449cf0
// ?WakeupTimerProc@@YGXPAUHWND__@@IIK@Z
VOID CALLBACK WakeupTimerProc(HWND hWnd, UINT uMsg, UINT uTimer, DWORD dwTime)
{
    if (uTimer != 0x23434 || !g_pcScene)
        return;
    int eAlive = !g_pcScene->m_bUnk1b4;
    if (g_bQuit)
        return;
    if (eAlive == 0 && !g_pcScene->m_pcGfx->IsActive())
    {
        g_pcScene->Frame();
        return;
    }
    if (eAlive == 1)
    {
        g_pcComm->Poll();
        if (g_hResDlg)
            SendMessage(g_hResDlg, 0x8000, 1, 0);
        return;
    }
    g_pcComm->SendKeepAlive(0, eAlive);
}

#line 107
// FUNCTION: AOA_2_8_0 0x44a730
// ??0CAoAScene@@QAE@XZ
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
    g_pcGfx = m_pcGfx;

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
    m_pcSpeedDisplay = new CSpeedDisplay;
    m_pcWinMgr->Add(m_pcSpeedDisplay, true);
    m_dwUnk19c = 0;
    m_pcMslDisplay = new CDxMslDisplay;
    m_pcWinMgr->Add(m_pcMslDisplay, true);
    g_pcDxTexShow = new CDxTexShow;
    m_pcWinMgr->Add(g_pcDxTexShow, true);
    g_pcDxTgtShip = new CDxTgtShipWin;
    m_pcWinMgr->Add(g_pcDxTgtShip, true);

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

// FUNCTION: AOA_2_8_0 0x44aeb0
// ?GetViewTarget@CAoAScene@@QAEPAUSView@CDx7Api@@XZ
CDx7Api::SView* CAoAScene::GetViewTarget()
{
    return m_pcGfx != NULL ? &m_pcGfx->m_cView : NULL;
}

// FUNCTION: AOA_2_8_0 0x44aed0
// ?Release@CAoAScene@@QAEXXZ
void CAoAScene::Release()
{
    if (g_pcWorld != NULL)
        g_pcWorld->UnregisterWarningNotify(m_pcGfx->m_pWarning);
    if (m_pcGfx != NULL)
        m_pcGfx->Shutdown();
    SetCursor(LoadCursor(NULL, IDC_ARROW));
}

#define SAFE_DELETE(p) { if (p) { delete (p); (p) = NULL; } }

// FUNCTION: AOA_2_8_0 0x44af20
// ??1CAoAScene@@UAE@XZ
CAoAScene::~CAoAScene()
{
    SAFE_DELETE(m_pcMentor);
    if (m_pcSquadList && g_pcWorld && g_pcWorld->GetListenerList())
    {
        g_pcWorld->GetListenerList()->RemoveListener(m_pcSquadList);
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
    g_pcGfx = NULL;
    SAFE_DELETE(m_pcGfx);
}

// FUNCTION: AOA_2_8_0 0x44b350
// ?ActivateGfxEngine@CAoAScene@@QAEPAVCAoAGfx@@HH_N@Z
CAoAGfx* CAoAScene::ActivateGfxEngine(int iDevice, int iMode, bool bExclusive)
{
    SetCursor(NULL);
    g_cLog.Printf("Activating Gfx Engine");
    g_cLog.Printf("(LoginTrace) ActivateGfxEngine()..Begin");
    g_pcGfx = m_pcGfx;
    m_pcGfx->SetOption4(g_cLoginInfo.IsFlag4());
    if (!g_bTerrainLoaded)
    {
        const char* pcTerrain = g_pcWorld->m_cTerrain.Str();
        CGameShipList* pcShips = g_pcWorld->m_pShips;
        pcShips->SetTerrain((CGfxItemBase*)g_cResMgr.Load(pcTerrain), NULL);
        g_cLog.Printf("CAOAScene::ActivateGfxEngine Loading [%s]", g_pcWorld->m_cTerrain.Str());
        g_bTerrainLoaded = true;
    }
    m_pcGfx->SetUnk26e8(g_cLoginInfo.IsFlag5());
    if (bExclusive)
    {
        g_cLog.Printf("(LoginTrace) initializing device in EXCLUSIVE mode");
        CAoAGfx* pcGfx = m_pcGfx;
        pcGfx->InitDevice(g_hMain, iDevice, 2);
    }
    else
    {
        g_cLog.Printf("(LoginTrace) initializing device in NORMAL mode");
        CAoAGfx* pcGfx = m_pcGfx;
        pcGfx->InitDevice(g_hMain, iDevice, 1);
    }
    g_cLog.Printf("(LoginTrace) setting display mode (%d)", iMode);
    g_pcComm->Poll();
    m_pcGfx->SetMode(iMode);
    g_cLog.Printf("Gfx Mode Set.");

    m_pcUserListDx->SetSurface(&m_pcGfx->m_c3DSurface);
    m_pcExplosions->SetObjMgr(m_pcGfx->GetObjMgr());
    m_pcGfxWinMgr->SetGfxEngine(m_pcGfx);
    m_pcTgtWinMgr->SetGfxEngine(m_pcGfx);
    m_pcTgtWinMgr->Init(3, g_pcWorld, g_pcWorld->GetArena());
    m_pcTgtWins->Setup();
    m_pcSpeedDisplay->Setup(m_pcGfx->GetTextMgr(), m_pcGfx->GetImageMgr(), &m_pcGfx->m_c3DSurface);
    m_pcMslDisplay->Setup();
    m_pcMslDisplay->MoveTo(1, m_pcGfx->GetHeight() - 200);
    if (g_pcWorld->m_acSelf[0].m_pcSystems != 0)
        m_pcMslDisplay->SetSystems(g_pcWorld->m_acSelf[0].m_pcSystems);
    m_pcWinMgr->Unknown514980();
    g_pcDxTexShow->Show(false);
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
    m_pcSpeedDisplay->Show(true);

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
    g_pcGunShotsMgr->SetProjPlane(g_pcGfx->GetViewDist());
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
    g_pcComm->SendInfo(cInfo.m_pcStr, iLen < 490 ? iLen : 490, 0);

    CDxCenterAim* pcWarning = m_pcGfx->m_pWarning;
    pcWarning->m_pcSelf = g_pcWorld->GetSelf();
    g_pcWorld->RegisterWarningNotify(pcWarning);

    for (i = 0; i < g_pcWorld->m_usLimit; i++)
    {
        CGameShip* pcShip = g_pcWorld->GetShip(i);
        if (pcShip->m_bUnk223 && pcShip->m_pLabel != NULL && !pcShip->m_pLabel->m_cName.IsEmpty())
            m_pcGfx->AddShipLabel(pcShip->m_pcSystems, pcShip->m_pLabel);
        g_pcComm->Poll();
    }
    for (i = 0; i < g_pcWorld->m_ucGameType; i++)
    {
        CGameShip* pcShip = &g_pcWorld->m_acSelf[i];
        if (pcShip->m_bUnk223 && pcShip->m_pLabel != NULL && !pcShip->m_pLabel->m_cName.IsEmpty())
            m_pcGfx->AddShipLabel(pcShip->m_pcSystems, pcShip->m_pLabel);
        g_pcComm->Poll();
    }
    for (CGameShip* pcShip = g_pcWorld->m_pShips->m_pFirst; pcShip != NULL; pcShip = pcShip->m_pNext)
    {
        if (pcShip->m_bUnk223 && pcShip->m_pLabel != NULL && !pcShip->m_pLabel->m_cName.IsEmpty())
            m_pcGfx->AddShipLabel(pcShip->m_pcSystems, pcShip->m_pLabel);
        if (pcShip == g_pcWorld->m_pShips->GetLast())
            break;
        g_pcComm->Poll();
    }

    g_cLog.Printf("(LoginTrace) initializing interfaces");
    for (SGameIdNode* pNode = g_pcWorld->m_pIdList->m_pFirst; pNode != NULL; pNode = pNode->m_pNext)
        m_pcGfx->AddZone(pNode->m_pcBox);
    Set44f140(g_cLoginInfo.IsFlag11());
    if (g_cLoginInfo.IsNewAccount())
        m_pcMentor->Show(true);
    else
        m_pcMentor->Show(false);
    return m_pcGfx;
}

// FUNCTION: AOA_2_8_0 0x44bca0
// ?Restore@CAoAScene@@QAEXXZ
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

// FUNCTION: AOA_2_8_0 0x44be00
// ?Update44be00@CAoAScene@@QAEXXZ
void CAoAScene::Update44be00()
{
    if (!m_pcMusic->m_bReady)
        return;
    m_pcMusic->Update();
    m_pcMusic->Stop();
    if (g_pcTime->m_dwNow <= m_dwUnk18c)
        return;
    m_dwUnk18c = g_pcTime->m_dwNow + 1000;

    // the mood goes with the shields and down with the ships that are after the own one
    unsigned int uMood;
    CShipSystem* pcShields = g_pcWorld->GetSelf()->m_pcSystems->Get(4);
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
        for (unsigned int i = 0; i < g_pcWorld->m_usLimit; i++)
        {
            CGameShip* pcShip = g_pcWorld->GetShip(i);
            if (!pcShip)
            {
                g_cLog.Printf("WARNING CAOAScene::UpdateMusicEngine obj %d did not index", i);
                continue;
            }
            if (pcShip->m_bUnk223 && pcShip->m_bUnk1ed && pcShip->m_pcUnk2bc == g_pcWorld->m_acSelf && uMood > 0)
                uMood--;
        }
    }
    else
        uMood = 3;
    m_pcMusic->SetMood(uMood);
}

// FUNCTION: AOA_2_8_0 0x44bfc0
// ?UpdateTime@CAoAScene@@QAEXXZ
void CAoAScene::UpdateTime()
{
    DWORD dwNow = g_pcTime->Now();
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
// GLOBAL: AOA_2_8_0 0x5e35c8
static float s_fChaseDist = 0.0f;

#define ABS(v) ((v) > 0 ? (v) : -(v))
#define ROUND(f) ((int)((f) >= 0 ? (f) + 0.5 : (f) - 0.5))


// Moves the view and the ships, and lists the ships in sight.
inline void CAoAScene::UpdateShips(CGameSelf* pcSelf, CGfxObj* pcLabel)
{
    CGameShip* pcTarget = pcSelf->m_pTarget;
    if (pcTarget != NULL && (!pcTarget->m_bUnk223 || pcTarget->m_bDead))
    {
        g_pcWorld->SetTarget(pcSelf, NULL, false);
        pcTarget = NULL;
    }
    CRangeDisplay* pcMap = m_pcMap;
    CArenaInfo* pcArena = g_pcWorld->GetArena();
    pcArena->SetSize(pcMap->m_iNear * 10, pcMap->m_iFar * 10);

    if (pcSelf->m_bChaseTarget && pcTarget != NULL)
    {
        pcTarget->Update(m_dwFrameTime);
        m_pcChaseView->m_vTarget = pcTarget->m_pLabel->m_cNode.m_cFrame.m_vPos;
        m_pcChaseView->Update(g_pcTime->m_dwNow);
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
            pcTarget->m_pLabel->m_cNode.GetMatrix()->Transform(&vEye);
            vEye += m_pcChaseView->m_vTarget;
            cMatrix.SetFrame(pcTarget->m_pLabel->m_cNode.GetMatrix());
        }
        cMatrix.SetPos(&vEye);
        pcLabel->m_cNode.SetMatrix(&cMatrix, 1);
        pcSelf->Update2(g_pcTime->m_dwNow);
        m_pcGfx->SetCamera(pcLabel->GetWorldMatrix(),
                           g_cFrameStats.m_dwTime);
        pcTarget->Project(pcSelf, &m_pcGfx->m_cView, false);
        if (g_pcWorld->m_pcArena->HasShip(pcTarget->m_dwNetId))
            pcTarget->m_pLabel->Project(&pcLabel->m_cNode,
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

        CVector vLook(pcLabel->m_cNode.m_cFrame.m_vRight * fDx + pcLabel->m_cNode.m_cFrame.m_vUp * fDy +
                      pcLabel->m_cNode.m_cFrame.m_vDir * 512.0f);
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
        m_pcGfx->SetCamera(pcLabel->m_cNode.GetMatrix(), g_cFrameStats.m_dwTime);
        pcLabel->SetEnabled(0);
    }

    CGfxKtx* pcModel = &pcLabel->m_cNode;
    pcSelf->m_dwFps = m_dwFps;
    pcSelf->m_dwPing = pcSelf->m_pNet->GetPing();
    CDx7Api::SView* pView = &m_pcGfx->m_cView;
    pcSelf->Project(pcSelf, pView, true);
    CShipSystem* pcShields = pcSelf->GetSystems()->Get(4);
    if (pcShields != NULL)
        pcSelf->m_iShields = (int)pcShields->m_fLevel;

    if (pcSelf->m_bInSafeZone)
    {
        if (!m_bUnk1b7)
        {
            ShowMessage("Entering Safe Zone");
            pcSelf->m_sState.m_dwControls &= ~0x40;
            g_pcWorld->OnEnterSafeZone(pcSelf);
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
    if (g_pcWorld->m_pcArena != NULL)
    {
        for (i = 0; i < g_pcWorld->m_pcArena->m_ucEntries; i++)
        {
            CArenaInfo* pcInfo = g_pcWorld->m_pcArena;
            if (!pcInfo->IsTargetable(pcInfo->GetEntry(i), 0))
                g_pcWorld->m_pcArena->ResetEntry(1, 0, i);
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
            g_pcWorld->DoHaveDiedTrivia(pcSelf, g_pcWorld->FindSelfByNetId(pcSelf->GetUnk2c8()));
    }
    pcSelf->m_pcSystems->Update();

    int iCount = g_pcWorld->m_ucGameType;
    for (i = 1; i <= iCount; i++)
    {
        CGameSelf* pcShip = &g_pcWorld->m_acSelf[i];
        if (pcShip->m_bUnk223 && pcShip != pcTarget)
        {
            DWORD dwId = pcShip->m_dwNetId;
            pcShip->Update(m_dwFrameTime);
            if (pcShip->m_bDead)
                g_pcWorld->RemoveSelf((BYTE)pcShip->m_dwNetId);
            else if (pcShip->m_bUnk223)
            {
                pcShip->Project(pcSelf, pView, false);
                if (g_pcWorld->m_pcArena->HasShip(dwId))
                    pcShip->m_pLabel->Project(pcModel,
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

    int iLimit = g_pcWorld->m_usLimit;
    for (i = 0; i <= iLimit; i++)
    {
        CGameShip* pcShip = g_pcWorld->GetShip(i);
        if (!pcShip->m_bUnk223 || pcShip == pcTarget)
            continue;
        if (pcShip->m_bDead)
            g_pcWorld->RemoveShip((unsigned short)pcShip->m_dwNetId);
        else
        {
            DWORD dwId = pcShip->m_dwNetId;
            pcShip->Update(m_dwFrameTime);
            if (pcShip->m_bUnk223)
            {
                pcShip->Project(pcSelf, pView, false);
                if (g_pcWorld->m_pcArena->HasShip(dwId) || pcShip->m_bUnk1ed)
                    pcShip->m_pLabel->Project(pcModel,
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
            m_pcPilot->Update(g_pcWorld->GetSelf());
        else
            SetPilotTarget(0);
    }

    g_pcWorld->UpdateTimers();
    g_pcWorld->UpdateActiveTerrain(m_dwFrameTime, pView);
    g_pcWorld->Update4a7b40(0);
    g_pcWorld->Update4a5bc0(g_pcWorld->GetSelf());
    g_pcGunShotsMgr->Advance(g_cFrameStats.m_dwTime);
    if (!m_pcOptions->m_bVisible && m_pcGfx->m_bActive)
    {
        m_pcGfx->UpdateView(pView);
        m_pcGfx->DrawArena(g_pcWorld->m_pcArena, pView);
        CGameShip* pcFocus = g_pcWorld->m_pcArena->GetFocusShip();
        if (g_pcDxTgtShip != NULL && pcFocus != NULL && pcFocus->m_pcSystems != NULL)
            g_pcDxTgtShip->SetShip(pcFocus->m_pcSystems, (CGfxObj*)pcFocus->m_pLabel, false);
    }
    Update44f560();
    m_pcMentor->m_pcText->Update();
}

// FUNCTION: AOA_2_8_0 0x44c090
// ?UpdateActiveEntityList@CAoAScene@@QAE_NXZ
bool CAoAScene::UpdateActiveEntityList()
{
    (this->*m_pfnUnk18)();
    g_pcComm->Poll();
    m_dwUnkE8 = 0;
    memset(m_pacSlots, 0, 100 * sizeof(DWORD));

    CGameSelf* pcSelf = g_pcWorld->GetSelf();
    CGfxObj* pcLabel = pcSelf->m_pLabel;
    if (pcLabel != NULL)
        UpdateShips(pcSelf, pcLabel);
    Update44be00();
    if (g_pcWorld->m_bTrackTerrain)
        g_pcWorld->UpdateTerrain();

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
    if (g_pcWorld->m_bUnkddb5c)
        return true;
    if (!g_cLoginInfo.IsJoystick())
        return true;

    CGameSelf* pcPlayer = g_pcWorld->GetSelf();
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
                pcPlayer->m_sState.m_fTurnY = -fOut;
            else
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
        SShipState* psState = &g_pcWorld->GetSelf()->m_sState;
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

    if (g_pcWorld->GetSelf()->m_bChaseTarget)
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
        if (g_pcWorld->GetSelf()->m_bChaseTarget)
            return true;
    }

    CGameSelf* pcMe = g_pcWorld->GetSelf();
    SFlightLimits* psLimits = pcMe->m_pcSystems->GetLimits();
    if (g_cLoginInfo.IsJoyThrottleTrim())
    {
        int iRange = g_cJoystick.m_iRangeThrottle;
        int iDead = iRange / 10;
        int iPos = g_cJoystick.m_lThrottle - (iRange >> 1);
        static int s_iOldTrimPos = iPos;
        if (iPos != s_iOldTrimPos)
        {
            s_iOldTrimPos = iPos;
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
    else if (!g_pcWorld->m_bUnkddb48)
    {
        float fMax = (float)psLimits->m_usMaxSpeed;
        float fRange = (float)g_cJoystick.m_iRangeThrottle;
        float fK = (30000.0f - fMax) / (fRange * fRange * fRange);
        fRange = (int)((fRange - g_cJoystick.GetThrottle()) / 10.0f) * 10.0f;
        float fThrottle = fMax + (fRange * fRange * fRange) * fK;
        double dThrottle = fThrottle >= 0.0f ? fThrottle + 0.5 : fThrottle - 0.5;
        if (m_iUnkFC >= 0 && m_iUnkFC != g_cJoystick.GetThrottle())
            pcMe->m_sState.m_sThrottle = (short)dThrottle;
        if (m_iUnkFC >= 0 || g_cJoystick.GetThrottle() != 0)
            m_iUnkFC = g_cJoystick.GetThrottle();
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x44d410
// ?Frame@CAoAScene@@QAE_NXZ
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
        g_pcGunShotsMgr->Update();
        g_pcWorld->Update();
        m_pcWinMgr->Update(g_pcTime->m_dwNow);
        m_pcOptions->Tick(g_pcTime->m_dwNow);
        if (m_pcOptions->m_bVisible)
        {
            m_pcOptions->Update((DWORD*)&g_pcGfx->m_cView);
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
                m_pcUserListDx->Update(g_pcTime->m_dwNow);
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

// FUNCTION: AOA_2_8_0 0x44d690
// ?DrawFlight@CAoAScene@@QAEXXZ
void CAoAScene::DrawFlight()
{
    if (g_pcWorld->GetSelf()->m_bInSafeZone)
    {
        for (int i = 0; i < g_pcWorld->GetArena()->GetEntryCount(); i++)
            g_pcWorld->GetArena()->SetPercentLock(0.0f, i);
    }
    else
        g_pcWorld->GetArena()->UpdateLocks();

    if (IsUnk1ba())
        GetTgtWinMgr()->Update();
    else
        m_pcTgtWins->Update();

    if (!m_pcGfx->IsActive())
        m_pcGfx->GetTrails()->Update(g_pcGfx->GetView());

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
        m_pcExplosions->Update(g_pcGfx->GetView());
        m_pcGfx->ExtendRange(m_pcExplosions->GetNearest(), m_pcExplosions->GetFarthest());
        m_pcGfx->ShowCounter(g_dwPlayTime, m_dwFrameCount, m_dwFps);

        // the texts
        CStr cText;
        cText.Format("Bounty: %.1f", g_pcWorld->GetSelf()->m_fBounty);
        {
            g_pcGfx->GetTextMgr()->PlaceText(0, m_cDwords[0], cText, 0xff00ff00, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, 17), false, 2);
        }
        if (g_pcWorld->GetSelf()->GetFlag())
        {
            cText.Format("Flag: %.1f", g_pcWorld->GetSelf()->GetUnk1c4() / 1000.0f);
            g_pcGfx->GetTextMgr()->PlaceText(0, m_cDwords[1], cText, 0xffff0000, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, 30), false, 2);
        }
        if (m_pcPilot->m_bUnk60)
        {
            g_pcGfx->GetTextMgr()->PlaceText(0, m_cDwords[2], NULL, 0xffff0000, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, (m_pcGfx->m_uHeight >> 1) - 85), false, 2);
        }
        else if ((g_pcWorld->GetSelf()->m_sState.m_dwControls & 2) == 2)
        {
            g_pcGfx->GetTextMgr()->PlaceText(0, m_cDwords[4], NULL, 0xff637de7, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, 35), false, 2);
        }
        if (g_pcWorld->GetSelf()->m_bInvulnerable)
        {
            g_pcGfx->GetTextMgr()->PlaceText(0, m_cDwords[3], NULL, 0xffff0000, 16, &SScreenPoint(m_pcGfx->m_uWidth >> 1, (m_pcGfx->m_uHeight >> 1) - 100), false, 2);
        }

        GetPointProjWin()->Update(g_pcTime->GetNow());
        m_pcGfx->ClearPicture(m_pcGfx->GetUnk26e8());
        piDevice->BeginScene();
        if (m_pcGfx->GetUnk26e8())
            m_pcGfx->DrawBackground(0);
        m_pcGfx->DrawStars(0);
        m_pcGfx->DrawWorld(0);
        GetSpeedDisplay()->Draw(piDevice, 0);
        GetMslDisplay()->Update();
        GetMslDisplay()->Draw();
        m_pcGfx->DrawHud(0);
        GetUserListDx()->Update(g_pcTime->GetNow());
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

    CGameShip* pcSelf = g_pcWorld->GetSelf();
    CShipVector vVel(pcSelf->m_sState.GetVelocity().x, pcSelf->m_sState.GetVelocity().y, pcSelf->m_sState.GetVelocity().z);
    GetSpeedDisplay()->SetSpeed((int)(vVel.GetLen() / 10.0f),
                            (WORD)pcSelf->m_sState.m_sThrottle / 10);
}

// FUNCTION: AOA_2_8_0 0x44dde0
// ?StationGameLoop@CAoAScene@@QAEXXZ
void CAoAScene::StationGameLoop()
{
    if (m_pcGfx->m_bActive)
        m_pcGfx->Clear();
    if (!g_pcWorld->m_bUnkddb5d && g_dwPlayTime > 30000)
    {
        g_cLog.Printf("Status (StationGameLoop) forcing game into flight loop.");
        StartOffline();
    }
}

// FUNCTION: AOA_2_8_0 0x44de30
// ?StartOffline@CAoAScene@@QAE_NXZ
bool CAoAScene::StartOffline()
{
    g_cLog.Printf("(LoginTrace) SetupFlightMode()..Begin");
    g_cLog.Printf("ENTER [CAOAScene::SetupFlightMode]");
    m_bUnk1b4 = true;
    g_pcComm->SetNextEvent(9);
    m_pfnUnk18 = &CAoAScene::Fn44f730;
    CGamePlayer* pcPlayer = g_pcWorld->GetSelf()->m_pPlayer;
    if (pcPlayer)
        g_pcWorld->GetSelf()->m_sState.SetPos(pcPlayer->m_fX, pcPlayer->m_fY, pcPlayer->m_fZ);
    else
    {
        g_cLog.Printf("PANIC CAOAScene::SetupFlightMode playerinfo NULL");
        g_pcWorld->GetSelf()->m_sState.SetPos(0.0f, 0.0f, 0.0f);
    }
    if (m_pcGfx->m_bActive)
        m_pcGfx->ResetProjection();
    g_pcWorld->m_pcArena->ResetWindows();
    g_pcSound->StartStreams();
    for (SGameIdNode* psZone = g_pcWorld->m_pIdList->m_pFirst; psZone; psZone = psZone->m_pNext)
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
    if (!g_pcGfx->m_bActive)
        m_pcChatWin->AddListener((IChatLineNotify*)&g_cAOAChatDlg);
    g_cLog.Printf("(LoginTrace) SetupFlightMode()..End");
    return true;
}
// FUNCTION: AOA_2_8_0 0x44e040
// ?PrepareArena@CAoAScene@@QAE_NXZ
bool CAoAScene::PrepareArena()
{
    g_cLog.Printf("[CAOAScene::SetupWorldMode]");
    g_iSceneExit = 0;
    g_cLog.Printf("(LoginTrace) SetupWorldMode().. Begin");
    m_pfnDraw = &CAoAScene::StationGameLoop;
    if (m_bUnk1b4)
        g_cLog.Printf("CAOAScene::SetupWorldMode m_bFlightModeActive <TRUE>");
    else
    {
        g_cLog.Printf("CAOAScene::SetupWorldMode m_bFlightModeActive <FALSE>");
        if (!g_cLoginInfo.GetNameStr().IsEmpty())
            CreateDirectory(g_cLoginInfo.GetName(), NULL);
        CDataFile cFile;
        CStr cPath;
        if (!g_cLoginInfo.GetNameStr().IsEmpty())
        {
            cPath.Format("%s\\%s.prf", g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
            cFile.Open(cPath, 5);
            g_cLog.Printf("CAOAScene::SetupWorldMode [%s]", cPath);
        }
        if (!cFile.IsLoaded() || !cFile.GetSize())
        {
            cFile.Open("aoadefaults.prf", 5);
            g_cLog.Printf("CAOAScene::SetupWorldMode not valid..using aoadefaults.prf");
        }
        if (cFile.IsLoaded() && cFile.GetSize())
        {
            g_cLog.Printf("CAOAScene::SetupWorldMode initting");
            m_cPrefs.Read(cFile.m_cData);
            LoadSettings();
        }
        else
        {
            g_cLog.Printf("CAOAScene::SetupWorldMode STILL not valid");
            ResetHudDisplays();
        }
        m_pcKeyMgr->RestoreDefaults();
        SetDefaultKeys();
        LoadKeymaps();
        RecallKeymap(0);
        if (m_pcGfx->IsActive())
        {
            m_pcGfxWinMgr->SaveState();
            m_pcGfxWinMgr->HideAll();
            m_pcGfxWinMgr->Find("AoA Info Win")->Show();
            m_pcWinMgr->SaveState();
            m_pcWinMgr->HideAll();
            m_pcGfx->ClearPicture(false);
        }
    }
    m_bUnk1b4 = false;
    m_pfnUnk18 = &CAoAScene::Fn44f730;
    g_cLog.Printf("(LoginTrace) SetupWorldMode().. End");
    return true;
}

// FUNCTION: AOA_2_8_0 0x44e370
// ?OnEvent1@CAoAScene@@UAEXPAVCGameShip@@@Z
void CAoAScene::OnEvent1(CGameShip* pcShip)
{
    m_pcGfx->AddShip(pcShip);
}

// FUNCTION: AOA_2_8_0 0x44e390
// ?OnEvent2@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent2(CGameShip* pcShip, bool bSelf)
{
    if (!bSelf)
        m_pcGfx->AddShip(pcShip);
    if (pcShip->m_dwNetId & 0xff)
        m_pcUserListDx->AddPlayer(pcShip, bSelf);
}

// FUNCTION: AOA_2_8_0 0x44e3d0
// ?OnEvent6@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent6(CGameShip* pcShip, bool bSelf)
{
    m_pcGfx->UpdateShipName(pcShip);
    if (pcShip->Unknown3())
        m_pcUserListDx->Refresh(pcShip);
}

// FUNCTION: AOA_2_8_0 0x44e400
// ?OnEvent4@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent4(CGameShip* pcShip, bool bSelf)
{
    CStr cText;
    cText.Format("%s entering scene", pcShip->m_szName);
    ShowChat(0, NULL, cText.m_pcStr);
    if (bSelf)
        m_pcUserListDx->ShowDetails(((CGameSelf*)pcShip)->m_pPlayer->m_dwUnk97 >= 2);
    m_pcUserListDx->Refresh(pcShip);
}

// FUNCTION: AOA_2_8_0 0x44e4b0
// ?OnEvent7@CAoAScene@@UAEXPAVCGameShip@@@Z
void CAoAScene::OnEvent7(CGameShip* pcShip)
{
    m_pcGfx->RemoveShip(pcShip);
    if (g_pcWorld->GetArena()->HasShip(pcShip->GetNetId()))
    {
        CArenaInfo* pcArena = g_pcWorld->m_pcArena;
        pcArena->SetWindowTarget(pcArena->FindWindow(pcShip->GetNetId()), 0);
    }
    m_pcTgtWinMgr->Drop(pcShip);
    m_pcTgtWins->RemoveShip(pcShip);
    if (pcShip->Unknown3() || pcShip->m_bUnk1d5)
        m_pcUserListDx->RemovePlayer(pcShip);
}

// FUNCTION: AOA_2_8_0 0x44e550
// ?OnEvent8@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent8(CGameShip* pcShip, bool bSelf)
{
    m_pcGfx->RemoveShip(pcShip);
    m_pcTgtWinMgr->Drop(pcShip);
    m_pcTgtWins->RemoveShip(pcShip);
    m_pcUserListDx->RemovePlayer(pcShip);
    for (BYTE i = 0; i < 3; i++)
        if (g_pcWorld->m_pcArena->GetWindowTarget(i) == pcShip->m_dwNetId)
            g_pcWorld->m_pcArena->SetWindowTarget(i, 0);
    CStr cText;
    cText.Format("%s leaving scene", pcShip->m_szName);
    ShowChat(0, NULL, cText.m_pcStr);
}

#line 1593
// FUNCTION: AOA_2_8_0 0x44e640
// ?OnEvent9@CAoAScene@@UAEXPAVCGameShip@@_N@Z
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

// FUNCTION: AOA_2_8_0 0x44e800
// ?OnEvent10@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent10(CGameShip* pcShip, bool bSelf)
{
    CGfxObj* pcLabel = pcShip->m_pLabel;
    if (m_pcGfx && m_pcGfx->m_bActive && !bSelf && pcLabel)
        m_pcGfx->AddShipLabel(pcShip->m_pcSystems, pcLabel);
}

// FUNCTION: AOA_2_8_0 0x44e840
// ?OnEvent11@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent11(CGameShip* pcShip, bool bSelf)
{
    if (g_iSceneExit || g_bQuit)
        return;
    CGfxObj* pcLabel = pcShip->m_pLabel;
    if (!pcLabel || pcLabel->m_fRadius >= 1500.0f)
        return;
    CStr cText;
    cText.Format("Exploding (%s)", pcLabel->m_cName.Str());
    ShowMessage(cText.m_pcStr);
    g_cLog.Printf("Exploding (%s)", pcLabel->m_cName.Str());
    if (pcShip->m_bUnk1ed)
    {
        if (!pcShip->m_bUnk1ee)
            m_pcExplosions->ExplodeMissile((CGfxObj*)pcLabel, g_pcTime->m_dwNow);
    }
    else
    {
        switch (pcShip->m_iUnk1d8)
        {
        case 1:
            m_pcExplosions->ExplodeMine((CGfxObj*)pcLabel, g_pcTime->m_dwNow);
            break;
        default:
            m_pcExplosions->ExplodeFighter((CGfxObj*)pcLabel, g_pcTime->m_dwNow);
            break;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x44e990
// ?OnEvent12@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent12(CGameShip* pcShip, bool bSelf)
{
    if (bSelf)
    {
        g_cLog.Printf("CAOAScene::OnKtxParamChange initting controls for[%s]", pcShip->m_szName);
        InitPlayerShipControl(pcShip);
    }
}

// FUNCTION: AOA_2_8_0 0x44e9d0
// ?OnEvent13@CAoAScene@@UAEXPAVCGameShip@@_N@Z
void CAoAScene::OnEvent13(CGameShip* pcShip, bool bSelf)
{
    CGameShip* pcTarget = ((CGameSelf*)pcShip)->m_pTarget;
    if (!pcTarget)
        return;
    CVector vRight(1.0f, 0.0f, 0.0f);
    CVector vUp(0.0f, 1.0f, 0.0f);
    CVector vDir(0.0f, 0.0f, 1.0f);
    m_pcChaseView->SetView(&vDir, &vUp, &vRight);
    float fRadius = pcTarget->m_pLabel->m_fRadius;
    m_pcChaseView->SetDist(fRadius * 3.0f, true);
    m_pcChaseView->m_vTarget = pcTarget->m_pLabel->m_cNode.m_cFrame.m_vPos;
    m_pcChaseView->m_sRange.Set(fRadius + 10.0f, fRadius * 20.0f);
    CMatrix cMatrix;
    m_pcChaseView->Update(g_pcTime->m_dwNow);
    SetAxes(cMatrix, *m_pcChaseView->m_pvDir, *m_pcChaseView->m_pvRight, *m_pcChaseView->m_pvUp, m_pcChaseView->m_pvPos);
    pcShip->m_pLabel->m_cNode.SetMatrix(&cMatrix, true);
}

// the exit code of the last message
// SYNTHETIC: AOA_2_8_0 0x44eca0
// $E
// FUNCTION: AOA_2_8_0 0x44eb70
// ?ShowMessage@CAoAScene@@QAEXPBD@Z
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

// FUNCTION: AOA_2_8_0 0x44ecc0
// ?ShowChat@CAoAScene@@QAEXHPAVCTargetFilter@@PBD@Z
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

#line 2603
// FUNCTION: AOA_2_8_0 0x44ee80
// ?InitPlayerShipControl@CAoAScene@@QAEXPAVCGameShip@@@Z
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
    g_pcWorld->m_dwSavedThrottle = (unsigned short)pcObject->m_sState.m_sThrottle;
    if (!(pcObject->m_sState.m_dwControls & 0x8000))
    {
        DWORD dwThrottle = g_pcWorld->m_dwSavedThrottle;
        g_pcWorld->m_bUnkddb48 = false;
        pcObject->m_sState.m_sThrottle = (short)dwThrottle;
    }
    else
        pcObject->m_sState.m_sThrottle = 30000;
    m_iUnkFC = -1;
}

// where a direction is left on the radar's round parts: front to the side, side to the back
#define SCAN_ABS(val) ((val) > 0.0f ? (val) : -(val))

// FUNCTION: AOA_2_8_0 0x44ef80
// ?AddEntity@CAoAScene@@QAEXPAUSShipState@@@Z
void CAoAScene::AddEntity(SShipState* psState)
{
    bool bFront = true;
    SShipState& rsSelf = g_pcWorld->GetSelf()->m_sState;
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

// FUNCTION: AOA_2_8_0 0x44f140
// ?Set44f140@CAoAScene@@QAEX_N@Z
void CAoAScene::Set44f140(bool bArg)
{
    m_bUnk1b5 = bArg;
    g_cLoginInfo.m_sFlags.m_bFlag11 = bArg;
    g_cLoginInfo.m_sFlags.m_bFlag13 = (BYTE)!bArg & (BYTE)g_cJoystick.m_dwOptions;
    if (bArg)
    {
        m_bUnk1b6 = (m_pcKeyMgr->m_byModifiers & ~0x40) == 0x10;
        m_pWndMgr->SetCenter(m_pcGfx->m_uWidth >> 1, m_pcGfx->m_uHeight >> 1);
        ShowMessage("Switching to flight using mouse.");
    }
    else
    {
        m_bUnk1b6 = true;
        g_pcWorld->GetSelf()->m_sState.m_fTurnX = 0;
        g_pcWorld->GetSelf()->m_sState.m_fTurnY = 0;
        g_pcWorld->SetSelfGunState(-1, false);
        ShowMessage("Switching to flight using joystick.");
    }
}

// Template instantiations emitted in this obj. The linker folds identical
// instances, so these addresses serve every CVarArray of a 4-byte POD type.
// TEMPLATE: AOA_2_8_0 0x4837b0
// ??1?$CVarArray@K@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x42b590
// ?Add@?$CVarArray@I@@QAEIIPBI@Z

// FUNCTION: AOA_2_8_0 0x44f230
// ?SetUnk1b6@CAoAScene@@QAEX_N@Z
void CAoAScene::SetUnk1b6(bool bOn)
{
    bool bWas = m_bUnk1b6;
    if (bWas == bOn)
        return;
    if (bOn)
    {
        if (!bWas)
        {
            g_pcWorld->GetSelf()->m_sState.m_fTurnX = 0;
            g_pcWorld->GetSelf()->m_sState.m_fTurnY = 0;
            g_pcWorld->SetSelfGunState(-1, false);
        }
        m_bUnk1b6 = true;
        return;
    }
    if (bWas)
        m_pWndMgr->SetCenter(m_pcGfx->m_uWidth >> 1, m_pcGfx->m_uHeight >> 1);
    m_bUnk1b6 = false;
}

// FUNCTION: AOA_2_8_0 0x44f2c0
// ?OnMouseButton@CAoAScene@@QAEXI@Z
void CAoAScene::OnMouseButton(UINT uMsg)
{
    m_pWndMgr->OnButton(uMsg);
    if (m_bUnk1b5 && !m_bUnk1b6)
    {
        if (m_pWndMgr->m_sLeft.m_bPressed)
        {
            if (!SetPilotTarget(0))
                g_pcWorld->SetSelfGunState(-1, true);
        }
        else
            g_pcWorld->SetSelfGunState(-1, false);
        if (m_pWndMgr->m_sRight.m_bPressed)
            g_pcWorld->LaunchActiveMissiles(g_pcWorld->GetSelf());
        if (m_pWndMgr->m_sMiddle.m_bPressed)
        {
            CGameShip* pcShip = m_pcGfx->GetPickedShip();
            if (pcShip)
            {
                g_pcWorld->m_pcArena->FindWindow(pcShip->m_dwNetId);
                g_pcWorld->m_pcArena->SetWindowTarget(g_pcWorld->m_pcArena->m_cWindow, pcShip->m_dwNetId);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x44f390
// ?OnMouseWheel@CAoAScene@@QAEXI@Z
void CAoAScene::OnMouseWheel(unsigned int uDelta)
{
    m_pWndMgr->OnWheel((short)uDelta);
    if (m_bUnk1b5 && !m_bUnk1b6)
    {
        int iWheel = m_pWndMgr->m_iWheel;
        if (iWheel > 0)
            g_pcWorld->m_pcArena->ResetEntry(1, 4, 0xff);
        else if (iWheel < 0)
            g_pcWorld->m_pcArena->ResetEntry(0, 4, 0xff);
    }
}

// FUNCTION: AOA_2_8_0 0x44f410
// ?OnMouseMove@CAoAScene@@QAEXHH@Z
void CAoAScene::OnMouseMove(int x, int y)
{
    m_pWndMgr->SetCursor(x, y);
}

// FUNCTION: AOA_2_8_0 0x44f430
// ?OnKey@CAoAScene@@QAEXIIJ@Z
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

// GLOBAL: AOA_2_8_0 0x5e35cc
static DWORD s_dwNextRosterRefresh = 0;

// FUNCTION: AOA_2_8_0 0x44f560
// ?Update44f560@CAoAScene@@QAEXXZ
void CAoAScene::Update44f560()
{
    if (g_pcTime->m_dwNow >= s_dwNextRosterRefresh)
    {
        s_dwNextRosterRefresh = g_pcTime->m_dwNow + 2500;
        if (m_pcUserListDx->m_bVisible)
        {
            for (unsigned int i = 0; i < g_pcWorld->m_ucGameType; i++)
            {
                CGameSelf* pcSelf = &g_pcWorld->m_acSelf[i];
                if (pcSelf->m_bUnk223)
                    m_pcUserListDx->Refresh(pcSelf);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x44f5e0
// ?Fn44f5e0@CAoAScene@@QAEXXZ
void CAoAScene::Fn44f5e0()
{
    if (m_pcRefresh && m_pcRefresh->IsVisible())
        m_pcRefresh->UpdateSystems();
}

// FUNCTION: AOA_2_8_0 0x44f600
// ?SetupDamageWindow@CAoAScene@@QAEXPAVCGameShip@@@Z
void CAoAScene::SetupDamageWindow(CGameShip* pcShip)
{
    if (!pcShip)
    {
        g_cLog.Printf("WARNING: CAOAScene:: NULL passed for pcObject");
        return;
    }
    if (pcShip != g_pcWorld->GetSelf())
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

// GLOBAL: AOA_2_8_0 0x5c6d8e
static bool s_bShipFlag = true;      // the flag a double click gives a ship (placeholder name)
// GLOBAL: AOA_2_8_0 0x5e35d0
static bool s_bPicked = false;       // a click has chosen a ship, until the mouse changes (placeholder name)

// FUNCTION: AOA_2_8_0 0x44f730
// ?Fn44f730@CAoAScene@@QAEXXZ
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
            CArenaInfo* pcArena = g_pcWorld->m_pcArena;
            pcArena->m_cWindow = (char)m_pcTgtWinMgr->GetFocusedWin();
        }
    }
    if (!pcWin)
    {
        CGameShip* pcShip = m_pcGfx->FindShipAt(m_pWndMgr->GetX(), m_pWndMgr->GetY());
        if (pcShip)
        {
            if (m_pWndMgr->IsHeld(8))
            {
                m_pcGfx->SetShipFlag(pcShip, s_bShipFlag);
                s_bPicked = true;
            }
            if (m_pWndMgr->IsHeld(1))
            {
                g_pcWorld->m_pcArena->SetWindowTarget(g_pcWorld->m_pcArena->m_cWindow, pcShip->m_dwNetId);
                s_bPicked = true;
            }
        }
    }
    if (m_pWndMgr->IsHeld(4) && pcWin)
        pcWin->SendToBack();
}

// The rest is from the first half (AoA_Scene.cpp); it is here for RecallKeymap.
// FUNCTION: AOA_2_8_0 0x44f950
// ?CreateHud@CAoAScene@@QAEXXZ
void CAoAScene::CreateHud()
{
    m_pcChatWin = new CGfxChatWin;
    m_pcChatWin->SetText("Chat Window");
    m_pcGfxWinMgr->Add(m_pcChatWin, true);

    m_pcUserList = new CUserListWin;
    m_pcUserList->SetText("User List");
    m_pcGfxWinMgr->Add(m_pcUserList, true);
    m_pcUserList->Hide();

    m_pcShipSysWin = new CShipSysMgrWin;
    m_pcGfxWinMgr->Add(m_pcShipSysWin, true);
    m_pcShipSysWin->SetText("Ship Systems");

    m_pcRadar = new CRadarDisplay;
    m_pcRadar->SetText("Radar Display");
    m_pcGfxWinMgr->Add(m_pcRadar, true);

    m_pcMap = new CRangeDisplay;
    m_pcMap->SetText("Range Display");
    m_pcGfxWinMgr->Add(m_pcMap, true);

    m_pcWeaponGroups = new CWeaponGroupDisp;
    m_pcWeaponGroups->SetText("Weapons Group Display");
    m_pcGfxWinMgr->Add(m_pcWeaponGroups, true);

    m_pcTextPages = new CGameInfoDisp;
    m_pcTextPages->SetText("Game Info Display");
    m_pcGfxWinMgr->Add(m_pcTextPages, true);
    m_pcTextPages->LoadNotes("AoANotes.txt");
    m_pcTextPages->LoadContact("AoAContact.txt");
    m_pcTextPages->LoadTutorial("AoATutorial.txt");
    m_pcTextPages->ShowTutorial();

    m_pcRefresh = new CDamageDisp;
    m_pcRefresh->SetText("Damage Display");
    m_pcGfxWinMgr->Add(m_pcRefresh, true);

    m_pcUnk168 = new CGfxWinBase;
    m_pcUnk168->SetText("Player Ship Display");
    m_pcGfxWinMgr->Add(m_pcUnk168, true);
    m_pcUnk168->SetBorder(1, 1, &SGfxColor(40, 40, 55, 255));
    m_pcUnk168->Hide();

    m_pcSquadList = new CSquadListWin;
    m_pcSquadList->SetText("Squad List");
    m_pcGfxWinMgr->Add(m_pcSquadList, true);
    m_pcSquadList->Hide();

    m_pcScale = new CGammaWin;
    m_pcScale->SetText("Gamma Control");
    m_pcGfxWinMgr->Add(m_pcScale, true);
    m_pcScale->SetScreenPos(400, 100, true);
    m_pcScale->SetSize(200, 50, true);
}

// FUNCTION: AOA_2_8_0 0x44fdb0
// ?Initialize@CAoAScene@@QAE_NXZ
bool CAoAScene::Initialize()
{
    g_cLog.Printf("ENTER [CAOAScene::Initialize]");
    m_cVersion.Format("Ace of Angels v%d.%d.%d\n", g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);
    m_rcVersion.SetPos(m_pcGfx->m_uWidth - 201, m_pcGfx->GetHeight() - m_pcGfx->GetAppFont()->GetSize());
    m_rcVersion.SetSize(200, m_pcGfx->GetAppFont()->GetSize());
    if (m_pcSquadList)
        g_pcWorld->GetListenerList()->AddListener(m_pcSquadList);
    for (unsigned int i = 0; i < m_cEntries.GetCount(); i++)
        m_pcGfxWinMgr->Add(&m_cEntries[i], false);
    ShowChat(0, NULL, "Welcome to the Ace of Angels Beta Test.");
    m_pcUserList->AddPlayer(g_pcWorld->GetSelf());
    m_pcShipSysWin->SetMouseHdlr(m_pWndMgr);
    m_pcRadar->SetArena(g_pcWorld->m_pcArena);
    CRadarDisplay* pcRadar = m_pcRadar;
    m_cInput.m_sFrontRadius = pcRadar->GetUnk1c8();
    m_cInput.m_sUnk0e = pcRadar->GetUnk1d0();
    m_cInput.m_sSideRadius = pcRadar->GetSideRadius();
    m_cInput.m_sFrontX = pcRadar->m_ptFront.x;
    m_cInput.m_sFrontY = pcRadar->m_ptFront.y;
    m_cInput.m_sSideX = pcRadar->m_ptSide.x;
    m_cInput.m_sSideY = pcRadar->m_ptSide.y;
    m_pcRefresh->Show();

    GetEntry(3).SetText("Ahmed Info Win");
    GetEntry(3).SetUnk14c(1);
    GetEntry(3).SetTextColor(SGfxColor(0x40, 0x7f, 0xaf, 0xff));
    GetEntry(3).ClearBackColor();
    GetEntry(3).SetFont("Verdana", 8, 5);
    GetEntry(3).SetUnk12c1(false);
    GetEntry(3).SetBorder(1, 1, &SGfxColor(0xff, 0, 0, 0xff));
    GetEntry(3).Hide();
    GetEntry(3).SetScreenPos(300, 200, true);
    GetEntry(3).SetSize(200, 80, true);
    GetEntry(3).SetRow(0, "Ahmed's Debug:")->SetColor(0xff);

    GetEntry(1).SetText("AoA Debug");
    GetEntry(1).SetBorder(2, 2, &SGfxColor(0x9f, 0x7f, 0, 0xff));
    GetEntry(1).SetPadding(2, 2);
    GetEntry(1).SetTextColor(SGfxColor(0x40, 0x7f, 0xaf, 0xff));
    GetEntry(1).SetBackColor(SGfxColor(0, 0, 0, 0xff));

    GetEntry(2).SetText("Arena Info Win");
    GetEntry(2).SetUnk14c(3);
    GetEntry(2).SetTextColor(SGfxColor(0xbb, 0xbb, 0));
    GetEntry(2).SetUnk7c(2, 0);
    GetEntry(2).ClearBackColor();
    GetEntry(2).SetCanFocus(false);
    GetEntry(2).SetUnk12c1(true);
    GetEntry(2).SetTimed(true, 4000);
    GetEntry(2).SetUnk12c2(false);

    GetEntry(0).SetText("Player Info");
    GetEntry(0).SetUnk14c(2);
    GetEntry(0).ClearBackColor();

    InitPlayerShipControl(g_pcWorld->GetSelf());

    CInfoWin* pcInfo = new CInfoWin;
    pcInfo->SetText("AoA Info Win");
    m_pcGfxWinMgr->Add(pcInfo, true);
    pcInfo->SetScreenPos((m_pcGfx->m_uWidth - pcInfo->GetWidth()) / 2, (m_pcGfx->m_uHeight - pcInfo->GetHeight()) / 2, true);
    m_pcJoyWin->Setup();
    m_pcJoyWin->MoveTo(m_pcGfx->m_uWidth - 150, 200);
    ResetHudDisplays();
    GetEntry(2).BringToFront();
    m_pcTextPages->BringToFront();
    g_cLog.Printf("EXIT [CAOAScene::Initialize]");
    return true;
}

// FUNCTION: AOA_2_8_0 0x450410
// ?ResetHudDisplays@CAoAScene@@QAEXXZ
void CAoAScene::ResetHudDisplays()
{
    if (!m_pcGfx || !m_pcGfx->m_bActive)
        return;
    g_cLog.Printf("[CAOAScene::ResetHudDisplays]");
    CPrefs* pcPrefs = g_pcWorld->m_pPrefs;
    CGfxWinBase* pcWin;

    m_pcRefresh->SetVisible(false);
    if ((pcPrefs->m_asOptions[2].m_rcWin.left | pcPrefs->m_asOptions[2].m_rcWin.top | pcPrefs->m_asOptions[2].m_rcWin.right | pcPrefs->m_asOptions[2].m_rcWin.bottom) == 0)
        m_pcRefresh->SetScreenPos(10, 170, true);
    else
        m_pcRefresh->SetRect((RECT*)&pcPrefs->m_asOptions[2].m_rcWin);

    m_pcShipSysWin->SetVisible(false);
    if ((pcPrefs->m_asOptions[4].m_rcWin.left | pcPrefs->m_asOptions[4].m_rcWin.top | pcPrefs->m_asOptions[4].m_rcWin.right | pcPrefs->m_asOptions[4].m_rcWin.bottom) == 0)
    {
        m_pcShipSysWin->SetSize(250, m_pcShipSysWin->GetNeededHeight(), true);
        m_pcShipSysWin->SetScreenPos(m_pcGfx->m_uWidth - 260, 0, true);
    }
    else
        m_pcShipSysWin->SetRect((RECT*)&pcPrefs->m_asOptions[4].m_rcWin);

    m_pcChatWin->SetVisible(pcPrefs->m_asOptions[0].m_bOn);
    if ((pcPrefs->m_asOptions[0].m_rcWin.left | pcPrefs->m_asOptions[0].m_rcWin.top | pcPrefs->m_asOptions[0].m_rcWin.right | pcPrefs->m_asOptions[0].m_rcWin.bottom) == 0)
    {
        m_pcChatWin->SetSize(300, 150, true);
        m_pcChatWin->SetScreenPos(10, 20, true);
    }
    else
        m_pcChatWin->SetRect((RECT*)&pcPrefs->m_asOptions[0].m_rcWin);

    m_pcUserList->SetVisible(false);
    if ((pcPrefs->m_asOptions[1].m_rcWin.left | pcPrefs->m_asOptions[1].m_rcWin.top | pcPrefs->m_asOptions[1].m_rcWin.right | pcPrefs->m_asOptions[1].m_rcWin.bottom) == 0)
    {
        m_pcUserList->SetScreenPos(m_pcGfx->m_uWidth - m_pcUserList->GetWidth() - 10, m_pcGfx->GetHeight() - m_pcUserList->GetHeight() - 130, true);
        CGfxWin* pcTimeWin = m_pcUserListDx;
        pcTimeWin->MoveTo(m_pcGfx->m_uWidth - pcTimeWin->GetWidth() - 10, m_pcGfx->m_uHeight - pcTimeWin->GetHeight() - 130);
    }
    else
    {
        m_pcUserList->SetRect((RECT*)&pcPrefs->m_asOptions[1].m_rcWin);
        m_pcUserListDx->MoveTo(pcPrefs->m_asOptions[1].m_rcWin);
    }
    m_pcPointProjWin->MoveTo(m_pcGfx->m_uWidth - 120, m_pcGfx->m_uHeight - 50);

    CRadarDisplay* pcRadar = m_pcRadar;
    pcRadar->SetVisible(pcPrefs->m_asOptions[11].m_bOn);
    if ((pcPrefs->m_asOptions[11].m_rcWin.left | pcPrefs->m_asOptions[11].m_rcWin.top | pcPrefs->m_asOptions[11].m_rcWin.right | pcPrefs->m_asOptions[11].m_rcWin.bottom) == 0)
        pcRadar->SetScreenPos((m_pcGfx->m_uWidth - pcRadar->GetWidth()) / 2 + 5, m_pcGfx->m_uHeight - pcRadar->GetHeight() - 17, true);
    else
        pcRadar->SetScreenPos(pcPrefs->m_asOptions[11].m_rcWin.left, pcPrefs->m_asOptions[11].m_rcWin.top, true);

    CRangeDisplay* pcRange = m_pcMap;
    pcRange->SetVisible(pcPrefs->m_asOptions[12].m_bOn);
    if ((pcPrefs->m_asOptions[12].m_rcWin.left | pcPrefs->m_asOptions[12].m_rcWin.top | pcPrefs->m_asOptions[12].m_rcWin.right | pcPrefs->m_asOptions[12].m_rcWin.bottom) == 0)
        pcRange->SetScreenPos(m_pcRadar->m_rcHit.left + m_pcMap->m_iUnk19c - pcRange->GetWidth() - 5,
                              ((m_pcRadar->GetHeight() - m_pcMap->GetHeight()) >> 1) + m_pcRadar->m_rcHit.top, true);
    else
        pcRange->SetScreenPos(pcPrefs->m_asOptions[12].m_rcWin.left, pcPrefs->m_asOptions[12].m_rcWin.top, true);

    pcWin = m_pcWeaponGroups;
    pcWin->SetVisible(pcPrefs->m_asOptions[15].m_bOn);
    if ((pcPrefs->m_asOptions[15].m_rcWin.left | pcPrefs->m_asOptions[15].m_rcWin.top | pcPrefs->m_asOptions[15].m_rcWin.right | pcPrefs->m_asOptions[15].m_rcWin.bottom) == 0)
        pcWin->SetScreenPos(m_pcRefresh->m_rcWin.left, m_pcRefresh->m_rcWin.bottom + 10, true);
    else
        pcWin->SetRect((RECT*)&pcPrefs->m_asOptions[15].m_rcWin);

    pcWin = m_pcTextPages;
    if (pcPrefs->m_asOptions[14].m_rcWin.IsNull())
        pcWin->SetScreenPos((m_pcGfx->m_uWidth - pcWin->GetWidth()) / 2, (m_pcGfx->m_uHeight - pcWin->GetHeight()) / 2, true);
    else
        pcWin->SetRect((RECT*)&pcPrefs->m_asOptions[14].m_rcWin);

    m_cEntries[1].SetVisible(pcPrefs->m_asOptions[3].m_bOn);
    if ((pcPrefs->m_asOptions[3].m_rcWin.left | pcPrefs->m_asOptions[3].m_rcWin.top | pcPrefs->m_asOptions[3].m_rcWin.right | pcPrefs->m_asOptions[3].m_rcWin.bottom) == 0)
    {
        m_cEntries[1].SetScreenPos(0, g_pcGfx->m_uHeight - 100, true);
        m_cEntries[1].SetSize(g_pcGfx->m_uWidth / 2, 100, true);
    }
    else
        m_cEntries[1].SetRect((RECT*)&pcPrefs->m_asOptions[3].m_rcWin);

    m_cEntries[2].SetScreenPos(m_pcGfx->m_uWidth / 2 - 200, 100, true);
    m_cEntries[2].SetSize(400, 60, true);

    POINT* pptCenter = &m_pcGfx->m_ptCenter;
    CGfxWinBase* pcTgt0 = m_pcTgtWinMgr->GetIndexedWin(0);
    pcTgt0->SetVisible(pcPrefs->m_asOptions[8].m_bOn);
    if ((pcPrefs->m_asOptions[8].m_rcWin.left | pcPrefs->m_asOptions[8].m_rcWin.top | pcPrefs->m_asOptions[8].m_rcWin.right | pcPrefs->m_asOptions[8].m_rcWin.bottom) == 0)
        pcTgt0->SetScreenPos(pptCenter->x - pcTgt0->GetWidth() - 110, m_pcGfx->m_uHeight - 100, true);
    else
        pcTgt0->SetScreenPos(pcPrefs->m_asOptions[8].m_rcWin.left, pcPrefs->m_asOptions[8].m_rcWin.top, true);
    CGfxWin* pcTgtWin = &m_pcTgtWins->m_acWins[0];
    pcTgtWin->MoveTo(pptCenter->x - pcTgtWin->GetWidth() - 85, m_pcGfx->m_uHeight - pcTgtWin->GetHeight() - 10);

    CGfxWinBase* pcTgt1 = m_pcTgtWinMgr->GetIndexedWin(1);
    pcTgt1->SetVisible(pcPrefs->m_asOptions[9].m_bOn);
    if ((pcPrefs->m_asOptions[9].m_rcWin.left | pcPrefs->m_asOptions[9].m_rcWin.top | pcPrefs->m_asOptions[9].m_rcWin.right | pcPrefs->m_asOptions[9].m_rcWin.bottom) == 0)
        pcTgt1->SetScreenPos(pptCenter->x - (pcTgt1->GetWidth() >> 1), m_pcGfx->m_uHeight - 200, true);
    else
        pcTgt1->SetScreenPos(pcPrefs->m_asOptions[9].m_rcWin.left, pcPrefs->m_asOptions[9].m_rcWin.top, true);
    CGfxWin* pcTgtWin1 = &m_pcTgtWins->m_acWins[1];
    pcTgtWin1->MoveTo(pptCenter->x - (pcTgtWin1->GetWidth() >> 1), m_pcGfx->m_uHeight - pcTgtWin1->GetHeight() - 115);

    CGfxWinBase* pcTgt2 = m_pcTgtWinMgr->GetIndexedWin(2);
    pcTgt2->SetVisible(pcPrefs->m_asOptions[10].m_bOn);
    if ((pcPrefs->m_asOptions[10].m_rcWin.left | pcPrefs->m_asOptions[10].m_rcWin.top | pcPrefs->m_asOptions[10].m_rcWin.right | pcPrefs->m_asOptions[10].m_rcWin.bottom) == 0)
        pcTgt2->SetScreenPos(pptCenter->x + 85, m_pcGfx->m_uHeight - 100, true);
    else
        pcTgt2->SetScreenPos(pcPrefs->m_asOptions[10].m_rcWin.left, pcPrefs->m_asOptions[10].m_rcWin.top, true);
    CGfxWin* pcTgtWin2 = &m_pcTgtWins->m_acWins[2];
    pcTgtWin2->MoveTo(pptCenter->x + 85, m_pcGfx->m_uHeight - pcTgtWin2->GetHeight() - 10);

    m_cEntries[0].SetVisible(false);
    if (pcPrefs->m_asOptions[7].m_rcWin.IsNull())
    {
        m_cEntries[0].SetScreenPos(m_pcGfx->m_uWidth - 260, 0, true);
        m_cEntries[0].SetSize(260, 80, true);
    }
    else
        m_cEntries[0].SetRect((RECT*)&pcPrefs->m_asOptions[7].m_rcWin);

    m_pcUnk168->SetSize(100, 100, true);
    m_pcUnk168->SetScreenPos(m_pcGfx->m_uWidth - m_pcUnk168->GetWidth(), m_pcGfx->m_uHeight - m_pcUnk168->GetHeight() - 40, true);
    m_pcUnk168->SetScreenPos(110, 220, true);
    m_pcGfx->m_p2c9c->SetScreenPos(30, 380, true);
    if (g_bLoginCheck1)
        m_pcTextPages->Show();
    else
        m_pcTextPages->Hide();
    m_pcUnk168->Hide();
    m_pcSquadList->Hide();
}

// Tells the server and ends the frame loop.
inline void CAoAScene::EndGame()
{
    g_pcComm->SendImQuitting(0, 0);
    if (g_pcWorld)
        g_pcWorld->UnregisterWarningNotify(m_pcGfx->m_pWarning);
    if (m_pcGfx)
        m_pcGfx->Shutdown();
    SetCursor(LoadCursor(NULL, IDC_ARROW));
    g_bQuit = true;
    g_iSceneExit = 1;
}

// FUNCTION: AOA_2_8_0 0x450db0
// ?Quit@CAoAScene@@QAEXXZ
void CAoAScene::Quit()
{
    m_bUnk184 = true;
    SaveSettings();
    if (g_pcComm->m_bUnk11f9)
    {
        strcpy(m_szUpdateExe, "renexe.exe");
        strcpy(m_szUpdateArg1, "AoAClient.ex_");
        strcpy(m_szUpdateArg2, "AoAClient.exe");
        EndGame();
    }
    else
        EndGame();
}

inline void CAoAScene::GetConfigName(CStr& rcName, const char* pcWindows)
{
    rcName.Empty();
    if (m_pcGfx && m_pcGfx->m_bActive && pcWindows)
    {
        rcName.Format("Hud%s_%dx%d", pcWindows, m_pcGfx->GetWidth(), m_pcGfx->GetHeight());
        g_cLog.Printf("ConfigName (%s)", rcName.Str());
    }
}

#line 320
// FUNCTION: AOA_2_8_0 0x450f00
// ?SaveSettings@CAoAScene@@QAEXXZ
void CAoAScene::SaveSettings()
{
    if (m_pcGfx->IsActive() && m_bUnk1b4)
    {
        CStr cName;
        CDataStream* pcStream;
        GetConfigName(cName, "Win");
        pcStream = m_cPrefs.GetStream(cName, true);
#line 3843 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Scene.cpp"
        AOA_ASSERT(pcStream);
        pcStream->Alloc(0x10000);
        m_pcGfxWinMgr->Write(*pcStream);
        GetConfigName(cName, "TgtWin");
        pcStream = m_cPrefs.GetStream(cName, true);
#line 3849
        AOA_ASSERT(pcStream);
        pcStream->Alloc(0x10000);
        m_pcTgtWinMgr->Write(*pcStream);
        GetConfigName(cName, "DxTgtWin");
        pcStream = m_cPrefs.GetStream(cName, true);
#line 3855
        AOA_ASSERT(pcStream);
        pcStream->Alloc(0x10000);
        m_pcTgtWins->Write(pcStream);
        GetConfigName(cName, "NewWin");
        pcStream = m_cPrefs.GetStream(cName, true);
        pcStream->Alloc(0x10000);
        m_pcWinMgr->Remove(m_pcOptions);
        m_pcWinMgr->Write(pcStream);
        m_pcWinMgr->Add(m_pcOptions, false);
        pcStream = m_cPrefs.GetStream("DispConfig", true);
        pcStream->Alloc(0x10000);
        g_cDispMgr.Write(*pcStream);
        pcStream = m_cPrefs.GetStream("TgtVisRange", true);
        pcStream->Alloc(0x400);
        pcStream->Write((uint32)g_pcWorld->GetArena()->GetSizeX());
        pcStream->Write((uint32)g_pcWorld->GetArena()->GetSizeY());
    }
    CDataFile cFile;
    CStr cPath;
    cPath.Format("%s\\%s.prf", g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
    cFile.Load(cPath.m_pcStr, FILE_WRITE | FILE_BINARY);
    if (cFile.IsLoaded())
    {
        CDataStream cStream(0x100000);
        m_cPrefs.Write(cStream);
        cFile.Write(cStream.GetBuffer(0), cStream.GetWritten());
    }
    SaveLoginInfo();
}


// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x451600
// ?Empty@CStr@@QAEXXZ
// FUNCTION: AOA_2_8_0 0x451620
// ?GetBuffer@CDataStream@@QAEPADJ@Z
// FUNCTION: AOA_2_8_0 0x4516e0
// ??0CDataStream@@QAE@I@Z
// FUNCTION: AOA_2_8_0 0x451800
// ??1CDataStream@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4518b0
// ?Free@CDataStream@@QAEXXZ

// The keys a new player starts with.
// FUNCTION: AOA_2_8_0 0x451910
// ?SetDefaultKeys@CAoAScene@@QAEXXZ
void CAoAScene::SetDefaultKeys()
{
    g_cLog.Printf("Loading default keymap");
    m_pcKeyMgr->UseDefaults(true);
    m_cInput.AddKeys(m_pcKeyMgr);
    m_pcKeyMgr->AddCharKey(0x67, "Comm mode toggle", VK_INSERT, 0x40);
    m_pcKeyMgr->AddCharKey(0xa4, "Focus last group comm window", VK_DELETE, 0x40);
    m_pcKeyMgr->AddCharKey(0xa6, "Toggle options display", VK_ESCAPE, 0);
    m_pcKeyMgr->AddCharKey(0xb0, "Toggle flight using mouse", 'M', 6);
    m_pcKeyMgr->AddCharKey(0xb1, "Toggle Mentor", VK_F2, 0);
    m_pcKeyMgr->AddCharKey(0xb2, "Toggle Joystick Curve window", VK_F3, 0);
    m_pcKeyMgr->AddCharKey(0xb3, "Enter Key", VK_RETURN, 0);
    m_pcKeyMgr->AddCharKey(0xc1, "Toggle ship system targetting win", 0xc0, 0);
    m_pcKeyMgr->AddCharKey(0x78, "Comm focus lock mode toggle", VK_SCROLL, 0);
    m_pcKeyMgr->AddCharKey(0x16, "ceKeyGfxTest1", 'B', 0);
    m_pcKeyMgr->AddCharKey(0xa8, "TestKey 1", '1', 0x10);
    m_pcKeyMgr->AddCharKey(0xa9, "TestKey 2", '2', 0x10);
    m_pcKeyMgr->AddCharKey(0xaa, "TestKey 3", '3', 0x10);
    m_pcKeyMgr->AddCharKey(0xab, "TestKey 4", '4', 0x10);
    m_pcKeyMgr->AddCharKey(0xac, "TestKey 5", '5', 0x10);
    m_pcKeyMgr->AddCharKey(0xb4, "Screen capture to file", VK_F5, 0);
    m_pcKeyMgr->AddCharKey(0xad, "Intercept Target", 'I', 0);
    m_pcKeyMgr->AddCharKey(0xae, "Open chat window to last incoming private", VK_DELETE, 0x46);
    m_pcKeyMgr->AddCharKey(0x9e, "Spectate primary target (toggle)", VK_F7, 0);
    m_pcKeyMgr->AddCharKey(0x9f, "Spectate mode chase view fixed/relative toggle", VK_F8, 0);
    m_pcKeyMgr->AddCharKey(0x68, "Release selection focus", VK_ESCAPE, 0);
    m_pcKeyMgr->AddCharKey(0x69, "Move display Up", VK_UP, 0x41);
    m_pcKeyMgr->AddCharKey(0x6a, "Move display Down", VK_DOWN, 0x41);
    m_pcKeyMgr->AddCharKey(0x6b, "Move display Left", VK_LEFT, 0x41);
    m_pcKeyMgr->AddCharKey(0x6c, "Move display Right", VK_RIGHT, 0x41);
    m_pcKeyMgr->AddCharKey(0x6d, "Increase vertical size of window", VK_UP, 0x46);
    m_pcKeyMgr->AddCharKey(0x6e, "Decrease vertical size of window", VK_DOWN, 0x46);
    m_pcKeyMgr->AddCharKey(0x6f, "Increase horizontal size of window", VK_RIGHT, 0x46);
    m_pcKeyMgr->AddCharKey(0x70, "Decrease horizontal size of window", VK_LEFT, 0x46);
    m_pcKeyMgr->AddCharKey(0x71, "Hide selected display", 'X', 1);
    m_pcKeyMgr->AddCharKey(0x72, "Scroll display Up", VK_UP, 0x50);
    m_pcKeyMgr->AddCharKey(0x73, "Scroll display Down", VK_DOWN, 0x50);
    m_pcKeyMgr->AddCharKey(0x74, "Scroll display PageUp", VK_PRIOR, 0x40);
    m_pcKeyMgr->AddCharKey(0x75, "Scroll display PageDown", VK_NEXT, 0x40);
    m_pcKeyMgr->AddCharKey(0x76, "Scroll display to top", VK_HOME, 0x40);
    m_pcKeyMgr->AddCharKey(0x77, "Scroll display to bottom", VK_END, 0x40);
    m_pcKeyMgr->AddCharKey(0x92, "Help display visible toggle", VK_F1, 0);
    m_pcKeyMgr->AddCharKey(0x5a, "Show AoA Logo", VK_F1, 7);
    m_pcKeyMgr->AddCharKey(0x65, "Arena messages visible toggle", 'A', 1);
    m_pcKeyMgr->AddCharKey(0x61, "Comm display visible toggle", 'C', 1);
    m_pcKeyMgr->AddCharKey(0x66, "Damage display visible toggle", 'D', 1);
    m_pcKeyMgr->AddCharKey(0x62, "Debug display visible toggle", 'D', 3);
    m_pcKeyMgr->AddCharKey(0x64, "Connection information visible toggle", 'I', 1);
    m_pcKeyMgr->AddCharKey(0x5c, "Keyboard configuration visible toggle", 'K', 1);
    m_pcKeyMgr->AddCharKey(0x7d, "Range display visible toggle", 'G', 1);
    m_pcKeyMgr->AddCharKey(0x7c, "Radar display visible toggle", 'R', 1);
    m_pcKeyMgr->AddCharKey(0x4c, "System manager visible toggle", 'S', 1);
    m_pcKeyMgr->AddCharKey(0x60, "User list visible toggle", 'U', 1);
    m_pcKeyMgr->AddCharKey(0xaf, "Time display visible toggle", 'T', 7);
    m_pcKeyMgr->AddCharKey(0x80, "Target visible toggle (all)", 'T', 1);
    m_pcKeyMgr->AddCharKey(0x5d, "Target display 1 visible toggle", '1', 1);
    m_pcKeyMgr->AddCharKey(0x5e, "Target display 2 visible toggle", '2', 1);
    m_pcKeyMgr->AddCharKey(0x5f, "Target display 3 visible toggle", '3', 1);
    m_pcKeyMgr->AddCharKey(0x82, "Target Under Reticle", 'Y', 0);
    m_pcKeyMgr->AddButtonKey(0x82, "JBtn-Target Under Reticle", 4, 0, 2);
    m_pcKeyMgr->AddButtonKey(0xad, "JBtn-Intercept Target", 4, 6, 0);
    m_pcKeyMgr->AddCharKey(0xb5, "Cycle center reticule shapes", 'Y', 1);
    m_pcKeyMgr->AddCharKey(0xb6, "Cycle capship sub-targets", 0xdd, 0);
    m_pcKeyMgr->AddHatKey(0x1b, "Focus Forward", 0, 0x01, 0, 0);
    m_pcKeyMgr->AddHatKey(0x1c, "Focus Backwards", 0, 0x10, 0, 0);
    m_pcKeyMgr->AddHatKey(0x27, "Hat-Cycle Hostile Forward", 0, 0x04, 0, 0);
    m_pcKeyMgr->AddHatKey(0x28, "Hat-Cycle Hostile Reverse", 0, 0x40, 0, 0);
    m_pcKeyMgr->AddHatKey(0x1f, "Hat-Cycle Allied Forward", 0, 0x04, 6, 0);
    m_pcKeyMgr->AddHatKey(0x20, "Hat-Cycle Allied Reverse", 0, 0x40, 6, 0);
    m_pcKeyMgr->AddCharKey(0x4d, "Space background visible toggle", VK_F2, 1);
    m_pcKeyMgr->AddCharKey(0x4e, "Stars visible toggle", VK_F3, 1);
    m_pcKeyMgr->AddCharKey(0x4f, "Movement cue grid visible toggle", VK_F4, 1);
    m_pcKeyMgr->AddCharKey(0x51, "Center target sight visible toggle", 'L', 1);
    m_pcKeyMgr->AddCharKey(0x52, "Save fighter system settings (1)", VK_F9, 6);
    m_pcKeyMgr->AddCharKey(0x53, "Save fighter system settings (2)", VK_F10, 6);
    m_pcKeyMgr->AddCharKey(0x54, "Save fighter system settings (3)", VK_F11, 6);
    m_pcKeyMgr->AddCharKey(0x55, "Save fighter system settings (4)", VK_F12, 6);
    m_pcKeyMgr->AddCharKey(0x56, "Recall fighter system settings (1)", VK_F9, 0);
    m_pcKeyMgr->AddCharKey(0x57, "Recall fighter system settings (2)", VK_F10, 0);
    m_pcKeyMgr->AddCharKey(0x58, "Recall fighter system settings (3)", VK_F11, 0);
    m_pcKeyMgr->AddCharKey(0x59, "Recall fighter system settings (4)", VK_F12, 0);
    m_pcKeyMgr->AddCharKey(0x7b, "Reset to default keymap", 'K', 0x16);
    m_pcKeyMgr->AddCharKey(0x83, "Save keymap (1)", VK_F1, 0x16);
    m_pcKeyMgr->AddCharKey(0x84, "Save keymap (2)", VK_F2, 0x16);
    m_pcKeyMgr->AddCharKey(0x85, "Save keymap (3)", VK_F3, 0x16);
    m_pcKeyMgr->AddCharKey(0x86, "Save keymap (4)", VK_F4, 0x16);
    m_pcKeyMgr->AddCharKey(0x87, "Recall keymap (1)", VK_F1, 0x10);
    m_pcKeyMgr->AddCharKey(0x88, "Recall keymap (2)", VK_F2, 0x10);
    m_pcKeyMgr->AddCharKey(0x89, "Recall keymap (3)", VK_F3, 0x10);
    m_pcKeyMgr->AddCharKey(0x8a, "Recall keymap (4)", VK_F4, 0x10);
    m_pcKeyMgr->AddCharKey(0x7e, "Reset Hud displays", 'H', 0x16);
    m_pcKeyMgr->AddCharKey(0x81, "Reset fighter systems", 'S', 0x16);
    m_pcKeyMgr->AddCharKey(0x9c, "Cycle next available missile", 0xbe, 0);
    m_pcKeyMgr->AddCharKey(0x9d, "Cycle prev available missile", 0xbc, 0);
    CStr cText;
    for (unsigned int i = 0; i <= 8; i++)
    {
        cText.Format("Activate rack (%d)", i + 1);
        m_pcKeyMgr->AddCharKey(0xb7 + i, cText.m_pcStr, VK_NUMPAD1 + i, 0);
    }
    m_pcKeyMgr->AddCharKey(0xc0, "Activate rack (10)", VK_NUMPAD0, 0);
    m_pcKeyMgr->AddCharKey(0x91, "Weapon Config visible toggle", 'W', 1);
    m_pcKeyMgr->AddCharKey(0x99, "Player Ship visible toggle", 'H', 1);
    m_pcKeyMgr->AddCharKey(0x9a, "Target display ship visible toggle", 'J', 1);
    m_pcKeyMgr->AddCharKey(0xa0, "Eject (n/a)", 'E', 1);
    m_pcKeyMgr->AddCharKey(0x5b, "Quit Game (no prompt)", 'Q', 1);
    if (m_pcWeaponGroups)
        m_pcWeaponGroups->SetKeys(m_pcKeyMgr);
    m_pcKeyMgr->Restore();
    if (m_pcChatWin)
    {
        // follow the state of the key that locks the chat
        CKeyInfo cKey;
        cKey.m_sData.sDevice = 0x78;
        CKeyInfo* pcKey = m_pcKeyMgr->Find(cKey, 8);
        if (pcKey)
        {
            g_cLog.Printf("Match Key VK_SCROLL(%d) key(%d) desc(%s)", VK_SCROLL, pcKey->GetChar(), pcKey);
            m_pcChatWin->SetScrollLock(GetKeyState(pcKey->GetChar()) & 1);
        }
    }
    m_pcKeyMgr->UseDefaults(false);
    m_pcKeyMgr->RestoreDefaults();
    g_cLog.Printf("Default keymap loaded successfully");
    ShowMessage("Default keymap loaded.");
}

// Names the groups of actions and asks for the keys the scene acts on.
// FUNCTION: AOA_2_8_0 0x452380
// ?CreateViews@CAoAScene@@QAEXXZ
void CAoAScene::CreateViews()
{
    m_pcKeyMgr->SetActionName(0x00, "General");
    m_pcKeyMgr->SetActionName(0x01, "Movement");
    m_pcKeyMgr->SetActionName(0x02, "Hud");
    m_pcKeyMgr->SetActionName(0x04, "Targetting");
    m_pcKeyMgr->SetActionName(0x08, "Comm");
    m_pcKeyMgr->SetActionName(0x10, "Weapons");
    m_pcKeyMgr->SetActionName(0x20, "Configurations");
    m_cInput.SetNotifies(m_pcKeyMgr);
    m_pcKeyMgr->SetNotify(0x08, 0x67, this);
    m_pcKeyMgr->SetNotify(0x08, 0xa4, this);
    m_pcKeyMgr->SetNotify(0x08, 0x78, this);
    m_pcKeyMgr->SetNotify(0x08, 0xae, this);
    m_pcKeyMgr->SetNotify(0x22, 0xa6, this);
    m_pcKeyMgr->SetNotify(0x20, 0xb0, this);
    m_pcKeyMgr->SetNotify(0x02, 0xb1, this);
    m_pcKeyMgr->SetNotify(0x02, 0xb2, this);
    m_pcKeyMgr->SetNotify(0x00, 0xb3, this);
    m_pcKeyMgr->SetNotify(0x06, 0xc1, this);
    m_pcKeyMgr->SetNotify(0x00, 0x16, this);
    m_pcKeyMgr->SetNotify(0x00, 0xa8, this);
    m_pcKeyMgr->SetNotify(0x00, 0xa9, this);
    m_pcKeyMgr->SetNotify(0x00, 0xaa, this);
    m_pcKeyMgr->SetNotify(0x00, 0xab, this);
    m_pcKeyMgr->SetNotify(0x00, 0xac, this);
    m_pcKeyMgr->SetNotify(0x20, 0xb4, this);
    m_pcKeyMgr->SetNotify(0x05, 0xad, this);
    m_pcKeyMgr->SetNotify(0x02, 0x68, this);
    m_pcKeyMgr->SetNotify(0x02, 0x69, this);
    m_pcKeyMgr->SetNotify(0x02, 0x6a, this);
    m_pcKeyMgr->SetNotify(0x02, 0x6b, this);
    m_pcKeyMgr->SetNotify(0x02, 0x6c, this);
    m_pcKeyMgr->SetNotify(0x02, 0x6d, this);
    m_pcKeyMgr->SetNotify(0x02, 0x6e, this);
    m_pcKeyMgr->SetNotify(0x02, 0x6f, this);
    m_pcKeyMgr->SetNotify(0x02, 0x70, this);
    m_pcKeyMgr->SetNotify(0x02, 0x71, this);
    m_pcKeyMgr->SetNotify(0x02, 0x72, this);
    m_pcKeyMgr->SetNotify(0x02, 0x73, this);
    m_pcKeyMgr->SetNotify(0x02, 0x74, this);
    m_pcKeyMgr->SetNotify(0x02, 0x75, this);
    m_pcKeyMgr->SetNotify(0x02, 0x76, this);
    m_pcKeyMgr->SetNotify(0x02, 0x77, this);
    m_pcKeyMgr->SetNotify(0x02, 0x5a, this);
    m_pcKeyMgr->SetNotify(0x02, 0x65, this);
    m_pcKeyMgr->SetNotify(0x0a, 0x61, this);
    m_pcKeyMgr->SetNotify(0x02, 0x66, this);
    m_pcKeyMgr->SetNotify(0x02, 0x62, this);
    m_pcKeyMgr->SetNotify(0x02, 0x64, this);
    m_pcKeyMgr->SetNotify(0x02, 0x5c, this);
    m_pcKeyMgr->SetNotify(0x02, 0x4c, this);
    m_pcKeyMgr->SetNotify(0x02, 0x60, this);
    m_pcKeyMgr->SetNotify(0x02, 0x9b, this);
    m_pcKeyMgr->SetNotify(0x02, 0xaf, this);
    m_pcKeyMgr->SetNotify(0x06, 0x80, this);
    m_pcKeyMgr->SetNotify(0x06, 0x5d, this);
    m_pcKeyMgr->SetNotify(0x06, 0x5e, this);
    m_pcKeyMgr->SetNotify(0x06, 0x5f, this);
    m_pcKeyMgr->SetNotify(0x04, 0x82, this);
    m_pcKeyMgr->SetNotify(0x02, 0xb5, this);
    m_pcKeyMgr->SetNotify(0x04, 0xb6, this);
    m_pcKeyMgr->SetNotify(0x04, 0x9e, this);
    m_pcKeyMgr->SetNotify(0x04, 0x9f, this);
    m_pcKeyMgr->SetNotify(0x02, 0x4d, this);
    m_pcKeyMgr->SetNotify(0x02, 0x4e, this);
    m_pcKeyMgr->SetNotify(0x02, 0x4f, this);
    m_pcKeyMgr->SetNotify(0x02, 0x51, this);
    m_pcKeyMgr->SetNotify(0x20, 0x56, this);
    m_pcKeyMgr->SetNotify(0x20, 0x52, this);
    m_pcKeyMgr->SetNotify(0x20, 0x57, this);
    m_pcKeyMgr->SetNotify(0x20, 0x53, this);
    m_pcKeyMgr->SetNotify(0x20, 0x58, this);
    m_pcKeyMgr->SetNotify(0x20, 0x54, this);
    m_pcKeyMgr->SetNotify(0x20, 0x59, this);
    m_pcKeyMgr->SetNotify(0x20, 0x55, this);
    m_pcKeyMgr->SetNotify(0x20, 0x7b, this);
    m_pcKeyMgr->SetNotify(0x20, 0x83, this);
    m_pcKeyMgr->SetNotify(0x20, 0x84, this);
    m_pcKeyMgr->SetNotify(0x20, 0x85, this);
    m_pcKeyMgr->SetNotify(0x20, 0x86, this);
    m_pcKeyMgr->SetNotify(0x20, 0x87, this);
    m_pcKeyMgr->SetNotify(0x20, 0x88, this);
    m_pcKeyMgr->SetNotify(0x20, 0x89, this);
    m_pcKeyMgr->SetNotify(0x20, 0x8a, this);
    m_pcKeyMgr->SetNotify(0x06, 0x7c, this);
    m_pcKeyMgr->SetNotify(0x06, 0x7d, this);
    m_pcKeyMgr->SetNotify(0x20, 0x7e, this);
    m_pcKeyMgr->SetNotify(0x20, 0x81, this);
    m_pcKeyMgr->SetNotify(0x10, 0x9c, this);
    m_pcKeyMgr->SetNotify(0x10, 0x9d, this);
    m_pcKeyMgr->SetNotify(0x10, 0x8b, this);
    m_pcKeyMgr->SetNotify(0x10, 0x8c, this);
    m_pcKeyMgr->SetNotify(0x10, 0x8d, this);
    m_pcKeyMgr->SetNotify(0x10, 0x8e, this);
    m_pcKeyMgr->SetNotify(0x10, 0x8f, this);
    m_pcKeyMgr->SetNotify(0x10, 0x90, this);
    m_pcKeyMgr->SetNotify(0x12, 0x91, this);
    m_pcKeyMgr->SetNotify(0x02, 0x92, this);
    m_pcKeyMgr->SetNotify(0x10, 0x93, this);
    m_pcKeyMgr->SetNotify(0x10, 0x94, this);
    m_pcKeyMgr->SetNotify(0x10, 0x95, this);
    m_pcKeyMgr->SetNotify(0x10, 0x96, this);
    m_pcKeyMgr->SetNotify(0x10, 0x97, this);
    m_pcKeyMgr->SetNotify(0x10, 0x98, this);
    for (unsigned int i = 0; i <= 9; i++)
        m_pcKeyMgr->SetNotify(0x10, 0xb7 + i, this);
    m_pcKeyMgr->SetNotify(0x02, 0x99, this);
    m_pcKeyMgr->SetNotify(0x06, 0x9a, this);
    m_pcKeyMgr->SetNotify(0x00, 0xa0, this);
    m_pcKeyMgr->SetNotify(0x20, 0x5b, this);
}

// FUNCTION: AOA_2_8_0 0x452b00
// ?OnKeyUp@CAoAScene@@UAEXPAVCKeyInfo@@@Z
void CAoAScene::OnKeyUp(CKeyInfo* pcKey)
{
    if (m_pcOptions->m_bVisible)
        return;
    switch (pcKey->GetAction())
    {
    case 0x5b:
        Quit();
        break;
    case 0x8b:
    case 0x8c:
    case 0x8d:
    case 0x8e:
    case 0x8f:
    case 0x90:
        {
            int iGroup = pcKey->GetAction() - 0x8b;
            m_pcWeaponGroups->SelectGroup(iGroup);
            g_pcWorld->SetSelfGunState(iGroup, false);
        }
        break;
    case 0xc1:
        if (g_pcDxTgtShip)
        {
            g_cLog.Printf("HUD Toggle Ship system targeting display (off).");
            g_pcDxTgtShip->Show(false);
        }
        break;
    }
}

// Saves the ship's settings as configuration iConfig.
void CAoAScene::StoreShipSettings(int iConfig)
{
    CObjectSystems* pcSystems = g_pcWorld->GetSelf()->GetSystems();
    if (pcSystems)
    {
        CStr cText(128);
        pcSystems->StoreConfig(iConfig);
        cText.Format("Store Ship Settings [%d: %s]", iConfig + 1, pcSystems->GetNamedConfig(iConfig)->GetName().Str());
        ShowMessage(cText.m_pcStr);
    }
    SaveShipSettings();
}

// FUNCTION: AOA_2_8_0 0x452d50
// ?RecallShipSettings@CAoAScene@@QAE_NH@Z
bool CAoAScene::RecallShipSettings(int iConfig)
{
    CObjectSystems* pcSystems = g_pcWorld->GetSelf()->GetSystems();
    if (pcSystems != NULL)
    {
        CStr cText(128);
        if (pcSystems->RecallConfig(iConfig))
        {
            cText.Format("Recall Ship Settings [%d]", iConfig + 1);
            ShowMessage(cText.m_pcStr);
            if (m_pcShipSysWin != NULL)
            {
                m_pcShipSysWin->LinkToObject(g_pcWorld->GetSelf());
            }
            return true;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x452e80
// ?SaveShipSettings@CAoAScene@@QAE_NXZ
bool CAoAScene::SaveShipSettings()
{
    CObjectSystems* pcSystems = g_pcWorld->GetSelf()->GetSystems();
    if (!pcSystems)
        return false;
    if (pcSystems->GetTypeNamePtr()->IsEmpty())
    {
        g_cLog.Printf("ERROR: Invalid empty ship name.");
        return false;
    }
    if (IsStrEmpty(g_cLoginInfo.m_cName))
    {
        g_cLog.Printf("ERROR: Invalid empty player name.");
        return false;
    }
    CStr cPath;
    cPath.Format("%s\\%s.shs", g_cLoginInfo.GetName(), pcSystems->GetTypeNamePtr()->Str());
    CDataStream cStream;
    cStream.Alloc(0x4000);
    if (pcSystems->WriteConfig(cStream))
    {
        CreateDirectory(g_cLoginInfo.GetName(), NULL);
        fstream cFile(cPath.Str(), ios::out | ios::binary);
        if (((filebuf*)cFile.ios::rdbuf())->fd() == -1)
        {
            g_cLog.Printf("ERROR unable to create output file");
            cPath += (" - ERROR creating file!");
            ShowMessage(cPath);
            return false;
        }
        cFile.clear();
        cFile.write(cStream.GetBuffer(0), cStream.GetWritten());
        cFile.flush();
        cFile.close();
        cPath += (" - saved.");
        return true;
    }
    return false;
}

#line 4350
// FUNCTION: AOA_2_8_0 0x4532f0
// ?LoadShipSettings@CAoAScene@@QAE_NXZ
bool CAoAScene::LoadShipSettings()
{
    CObjectSystems* pcSystems = g_pcWorld->GetSelf()->GetSystems();
    if (!pcSystems)
        return false;
    if (pcSystems->GetTypeNamePtr()->IsEmpty())
    {
        g_cLog.Printf("ERROR: Invalid empty ship name.");
        return false;
    }
    if (g_cLoginInfo.m_cName.IsEmpty())
    {
        g_cLog.Printf("ERROR: Invalid empty player name.");
        return false;
    }
    CStr cPath;
#line 4416 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Scene.cpp"
    AOA_ASSERT(g_pcWorld);
    cPath.Format("%s\\%s.shs", g_cLoginInfo.GetName(), pcSystems->GetTypeNamePtr()->Str());
    CDataFile cFile(cPath.m_pcStr, FILE_READ | FILE_BINARY | FILE_LOAD);
    if (cFile.IsLoaded() && cFile.GetSize())
    {
        pcSystems->ReadConfig(cFile.m_cData);
        RecallShipSettings(0);
        if (m_pcWeaponGroups)
            m_pcWeaponGroups->LinkToObject(g_pcWorld->GetSelf());
        cPath += (" - loaded.");
        ShowMessage(cPath);
        return true;
    }
    g_cLog.Printf("Status (LoadShipSettings) Ship settings not available.");
    return false;
}

// FUNCTION: AOA_2_8_0 0x453580
// ?SaveKeymap@CAoAScene@@QAEXH@Z
void CAoAScene::SaveKeymap(int iConfig)
{
    m_pcKeyMgr->StoreConfig(iConfig);
    SaveKeymaps();
    CStr cText(128);
    cText.Format("Keymap[%d] Saved.", iConfig);
    ShowMessage(cText);
}

// FUNCTION: AOA_2_8_0 0x453680
// ?SaveKeymaps@CAoAScene@@QAE_NXZ
bool CAoAScene::SaveKeymaps()
{
    if (g_cLoginInfo.m_cName.IsEmpty())
    {
        g_cLog.Printf("ERROR: Invalid empty player name.");
        return false;
    }
    CDataStream cStream;
    cStream.Alloc(0x20000);
    GetKeyMgr()->Write(cStream);
    CStr cPath;
    cPath.Format("%s\\%s.kmp", g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
    CreateDirectory(g_cLoginInfo.GetNameStr().Str(), NULL);
    CDataFile cFile;
    if (cFile.Load(cPath, FILE_WRITE | FILE_BINARY) != 2)
    {
        g_cLog.Printf("ERROR unable to create output file");
        return false;
    }
    cFile.Write(cStream.GetBuffer(0), cStream.GetWritten());
    return true;
}

#line 4467
// FUNCTION: AOA_2_8_0 0x4539d0
// ?LoadKeymaps@CAoAScene@@QAE_NXZ
bool CAoAScene::LoadKeymaps()
{
    if (g_cLoginInfo.m_cName.IsEmpty())
    {
        g_cLog.Printf("ERROR: Invalid empty player name.");
        return false;
    }
    CStr cPath;
#line 4513 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Scene.cpp"
    AOA_ASSERT(g_pcWorld);
    cPath.Format("%s\\%s.kmp", g_cLoginInfo.GetName(), g_cLoginInfo.GetName());
    CDataFile cFile;
    cFile.Open(cPath.Str(), FILE_READ | FILE_BINARY);
    if (!cFile.IsLoaded() || !cFile.GetSize())
    {
        bool bLoaded = false;
        for (int i = 0; i < 4; i++)
        {
            cPath.Format("%s\\%s%d.kmp", g_cLoginInfo.m_cName.Str(), g_cLoginInfo.m_cName.Str(), i);
            if (cFile.Open(cPath.Str(), FILE_READ | FILE_BINARY) == 2)
                bLoaded |= m_pcKeyMgr->ReadOld(cFile.m_cData, i);
        }
        if (!bLoaded)
        {
            g_cLog.Printf("Custom keymap configuration is not saved.");
            return false;
        }
    }
    else if (!m_pcKeyMgr->Read(cFile.m_cData))
    {
            g_cLog.Printf("ERROR: Unable to load keymap");
            return false;
    }
    g_cLog.Printf("Custom keymaps loaded.");
    return true;
}

// FUNCTION: AOA_2_8_0 0x453be0
// ?OnKeyDown@CAoAScene@@UAEXPAVCKeyInfo@@@Z
void CAoAScene::OnKeyDown(CKeyInfo* pcKey)
{
    int iHeld = pcKey->m_sData.iHeldTime;
    bool bFirst = iHeld == 0;
    if (m_pcOptions->IsVisible())
        return;
    if (!bFirst)
        goto Held;
    switch (pcKey->GetAction())
    {
    case 0xa8:
    case 0xa9:
    case 0xaa:
    case 0xab:
    case 0xac:
        g_bDrawGfxWins = !g_bDrawGfxWins;
        break;
    case 0xc1:
        if (g_pcDxTgtShip)
        {
            g_cLog.Printf("HUD Toggle Ship system targeting display (on).");
            g_pcDxTgtShip->Show(true);
        }
        break;
    case 0xb0:
        Set44f140(!m_bUnk1b5);
        break;
    case 0xb4:
        {
            CStr cName;
            GetNextLogName(cName, "AoAImg.tga", "Capture Images");
            m_pcGfx->CaptureScreenImage(cName.m_pcStr);
        }
        break;
    case 0xb1:
        if (g_cLoginInfo.IsNewAccount() && g_cLoginInfo.IsOffline())
        {
            if (!g_pcWorld->GetSelf()->m_bInSafeZone && !m_pcMentor->IsVisible())
                ShowMessage("You must be in a Safe Zone to enter Mentor Mode");
            else
            {
                m_pcMentor->Show(!m_pcMentor->IsVisible());
                g_pcWorld->SetMentorMode(!m_pcMentor->IsVisible());
            }
        }
        break;
    case 0xb5:
        m_pcGfx->m_dwUnk4690 = (m_pcGfx->m_dwUnk4690 - 1) & 1;
        g_cLoginInfo.m_uB8 = m_pcGfx->m_dwUnk4690;
        break;
    case 0xb6:
        g_pcWorld->m_pcArena->GetWindow(g_pcWorld->m_pcArena->GetCurWindow())->SelectNext(true);
        break;
    case 0xb2:
        m_pcJoyWin->Show(!m_pcJoyWin->IsVisible());
        break;
    case 0xb3:
        m_pcMentor->OnKey(m_pcKeyMgr);
        break;
    case 0xad:
        g_pcWorld->UnDockObject(g_pcWorld->GetSelf());
        SetPilotTarget(g_pcWorld->m_pcArena->GetFocusShip());
        if (g_pcWorld->m_pcArena->GetFocusShip() && g_pcWorld->GetArena()->GetFocusShip()->m_iUnk1d8 == 0xb)
            m_pcPilot->SetUnk04(100.0f);
        else
            m_pcPilot->SetUnk04(5000.0f);
        break;
    case 0xae:
        m_pcChatWin->ReplyToLast();
        break;
    case 0xa6:
        if (!m_pcGfxWinMgr->m_pcFocus && !m_pcWinMgr->GetActiveWin())
        {
            m_pcOptions->Show(true);
            m_pcOptions->SelectFighter(g_pcWorld->GetSelf()->m_pcSystems->m_cTypeName.m_pcStr, 0);
        }
        break;
    case 0x9e:
        g_pcWorld->SetTarget(g_pcWorld->GetSelf(), g_pcWorld->GetArena()->GetFocusShip(), !g_pcWorld->GetSelf()->m_bChaseTarget);
        break;
    case 0x9f:
        m_iUnkC4 = !m_iUnkC4;
        break;
    case 0x9c:
        g_pcWorld->GetSelf()->m_pcSystems->CycleMissiles(true);
        break;
    case 0x9d:
        g_pcWorld->GetSelf()->m_pcSystems->CycleMissiles(false);
        break;
    case 0x78:
        m_pcChatWin->ToggleScrollLock();
        break;
    case 0x80:
        m_pcTgtWinMgr->ToggleWindows();
        break;
    case 0x4d:
        m_pcGfx->m_bUnk26e8 = !m_pcGfx->m_bUnk26e8;
        break;
    case 0x4e:
        m_pcGfx->m_bUnk26ea = !m_pcGfx->m_bUnk26ea;
        break;
    case 0x4f:
        m_pcGfx->m_bUnk26e9 = !m_pcGfx->m_bUnk26e9;
        break;
    case 0x51:
        m_pcGfx->SetUnk26eb(!m_pcGfx->m_bUnk26eb);
        break;
    case 0x7b:
        m_pcKeyMgr->RestoreDefaults();
        break;
    case 0x52:
        StoreShipSettings(0);
        break;
    case 0x53:
        StoreShipSettings(1);
        break;
    case 0x54:
        StoreShipSettings(2);
        break;
    case 0x55:
        StoreShipSettings(3);
        break;
    case 0x56:
        RecallShipSettings(0);
        break;
    case 0x57:
        RecallShipSettings(1);
        break;
    case 0x58:
        RecallShipSettings(2);
        break;
    case 0x59:
        RecallShipSettings(3);
        break;
    case 0x83:
        SaveKeymap(0);
        break;
    case 0x84:
        SaveKeymap(1);
        break;
    case 0x85:
        SaveKeymap(2);
        break;
    case 0x86:
        SaveKeymap(3);
        break;
    case 0x87:
        RecallKeymap(0);
        break;
    case 0x88:
        RecallKeymap(1);
        break;
    case 0x89:
        RecallKeymap(2);
        break;
    case 0x8a:
        RecallKeymap(3);
        break;
    case 0x5a:
        m_pcGfxWinMgr->Find("AoA Info Win")->Show();
        break;
    case 0x5c:
        m_pcOptions->ShowControls();
        break;
    case 0x5d:
        m_pcTgtWinMgr->GetIndexedWin(0)->ToggleVisible();
        break;
    case 0x5e:
        m_pcTgtWinMgr->GetIndexedWin(1)->ToggleVisible();
        break;
    case 0x5f:
        m_pcTgtWinMgr->GetIndexedWin(2)->ToggleVisible();
        break;
    case 0x4c:
        m_pcShipSysWin->ToggleVisible();
        break;
    case 0x60:
        ((CGfxWin*)m_pcUserListDx)->ToggleShow();
        break;
    case 0xaf:
        ((CGfxWin*)m_pcPointProjWin)->ToggleShow();
        break;
    case 0x66:
        m_pcRefresh->ToggleVisible();
        break;
    case 0x61:
        m_pcChatWin->ToggleVisible();
        break;
    case 0x65:
        m_cEntries[2].ToggleVisible();
        break;
    case 0x7c:
        m_pcRadar->ToggleVisible();
        break;
    case 0x7d:
        m_pcMap->ToggleVisible();
        break;
    case 0x67:
        m_pcChatWin->ToggleFocus();
        break;
    case 0xa4:
        m_pcChatWin->ToggleLast();
        break;
    case 0x7e:
        g_pcWorld->ResetHud();
        ResetHudDisplays();
        break;
    case 0x91:
        m_pcWeaponGroups->ToggleVisible();
        break;
    case 0x8b:
    case 0x8c:
    case 0x8d:
    case 0x8e:
    case 0x8f:
    case 0x90:
        if (!SetPilotTarget(NULL))
        {
            int iGroup = pcKey->GetAction() - 0x8b;
            m_pcWeaponGroups->SelectGroup(iGroup);
            g_pcWorld->SetSelfGunState(iGroup, true);
        }
        break;
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
    case 0x97:
    case 0x98:
        m_pcWeaponGroups->SetGroup(pcKey->GetAction() - 0x93);
        break;
    case 0xb7:
    case 0xb8:
    case 0xb9:
    case 0xba:
    case 0xbb:
    case 0xbc:
    case 0xbd:
    case 0xbe:
    case 0xbf:
    case 0xc0:
        if (m_pcMslDisplay)
            m_pcMslDisplay->ToggleMount(pcKey->GetAction() - 0xb7);
        break;
    case 0x92:
        g_pcWorld->m_bUnkddd90 = true;
        m_pcTextPages->ToggleVisible();
        break;
    case 0x9a:
        {
            CAoATgtWin* pcWin = m_pcTgtWinMgr->GetCurWin();
            if (pcWin)
                pcWin->Enable(!pcWin->m_bView);
        }
        break;
    }
Held:
    if (pcKey->GetAction() == 0x82)
    {
        CGameShip* pcShip = m_pcGfx->GetPickedShip();
        if (pcShip)
        {
            g_pcWorld->m_pcArena->FindWindow(pcShip->m_dwNetId);
            g_pcWorld->m_pcArena->SetWindowTarget(g_pcWorld->m_pcArena->GetCurWindow(), pcShip->m_dwNetId);
        }
    }
    CGfxWinBase* pcActive = m_pcGfxWinMgr->m_pcFocus;
    if (pcActive && !m_pcOptions->IsVisible())
    {
        switch (pcKey->GetAction())
        {
        case 0x68:
            g_cLog.Printf("ActiveWin(%s)", pcActive->m_cText.Str());
            pcActive->Unfocus(true);
            break;
        case 0x69:
            pcActive->MoveTo(0, -10, true);
            break;
        case 0x6a:
            pcActive->MoveTo(0, 10, true);
            break;
        case 0x6b:
            pcActive->MoveTo(-10, 0, true);
            break;
        case 0x6c:
            pcActive->MoveTo(10, 0, true);
            break;
        case 0x6d:
            pcActive->MoveTo(0, -10, true);
            pcActive->SetSize(pcActive->GetWidth(), pcActive->GetHeight() + 10, true);
            break;
        case 0x6e:
            pcActive->MoveTo(0, 10, true);
            pcActive->SetSize(pcActive->GetWidth(), pcActive->GetHeight() - 10, true);
            break;
        case 0x6f:
            pcActive->SetSize(pcActive->GetWidth() + 10, pcActive->GetHeight(), true);
            break;
        case 0x70:
            pcActive->SetSize(pcActive->GetWidth() - 10, pcActive->GetHeight(), true);
            break;
        case 0x71:
            pcActive->Hide();
            break;
        case 0x72:
        case 0x74:
            pcActive->Unknown28();
            break;
        case 0x73:
        case 0x75:
            pcActive->Unknown29();
            break;
        case 0x76:
            pcActive->Unknown30();
            break;
        case 0x77:
            pcActive->Unknown31();
            break;
        }
    }
}

// Asks for the timer that keeps the scene going while the window is not active.
// FUNCTION: AOA_2_8_0 0x454c30
// ?StartWakeupTimer@CAoAScene@@QAEXXZ
void CAoAScene::StartWakeupTimer()
{
    if (m_uWakeupTimer == 0 && m_iWakeups <= 0)
    {
        m_iWakeups = 0;
        m_uWakeupTimer = SetTimer(g_hMain, 0x23434, m_iUnkF0, WakeupTimerProc);
        if (m_uWakeupTimer == 0)
            g_cLog.Printf("System Error: Unable to activate wakeup timer!");
    }
    if (m_uWakeupTimer != 0)
    {
        m_iWakeups++;
        g_cLog.Printf("System: wakeup timer [%d] ref count [%d]", m_uWakeupTimer, m_iWakeups);
    }
}

// FUNCTION: AOA_2_8_0 0x454cc0
// ?EndWakeupTimer@CAoAScene@@QAEXXZ
void CAoAScene::EndWakeupTimer()
{
    m_iWakeups--;
    if (m_uWakeupTimer && m_iWakeups <= 0)
    {
        g_cLog.Printf("System: EndWakeupTimer [%d]", m_uWakeupTimer);
        KillTimer(g_hMain, m_uWakeupTimer);
        m_uWakeupTimer = 0;
        m_iWakeups = 0;
    }
}

// FUNCTION: AOA_2_8_0 0x454d20
// ?Unknown454d20@CAoAScene@@QAEXXZ
void CAoAScene::Unknown454d20()
{
    m_cEntries[2].SetTimed(false, -1);
    ShowMessage("Server Not Responding");
}

// FUNCTION: AOA_2_8_0 0x454d50
// ?Unknown454d50@CAoAScene@@QAEXXZ
void CAoAScene::Unknown454d50()
{
    m_cEntries[2].SetTimed(true, -1);
}

// Puts the windows and displays back as SaveSettings left them.
// FUNCTION: AOA_2_8_0 0x454d70
// ?LoadSettings@CAoAScene@@QAEXXZ
void CAoAScene::LoadSettings()
{
    if (!m_pcGfx || !m_pcGfx->m_bActive)
        return;
    CStr cName;
    CDataStream* pcStream;
    GetConfigName(cName, "Win");
    pcStream = m_cPrefs.GetStream(cName, false);
    bool bReset = false;
    if (pcStream && pcStream->m_uBufSize)
    {
        m_pcGfxWinMgr->Read(*pcStream);
        if (m_pcUserList)
            m_pcUserList->SetVisible(false);
    }
    else
        bReset = true;
    GetConfigName(cName, "TgtWin");
    pcStream = m_cPrefs.GetStream(cName, false);
    if (pcStream && pcStream->m_uBufSize)
        m_pcTgtWinMgr->Read(*pcStream);
    else
        bReset = true;
    GetConfigName(cName, "DxTgtWin");
    pcStream = m_cPrefs.GetStream(cName, false);
    if (pcStream && pcStream->m_uBufSize)
        m_pcTgtWins->Read(pcStream);
    else
        bReset = true;
    GetConfigName(cName, "NewWin");
    pcStream = m_cPrefs.GetStream(cName, false);
    if (pcStream && pcStream->m_uBufSize)
        m_pcWinMgr->Read(pcStream);
    if (bReset)
        ResetHudDisplays();
    pcStream = m_cPrefs.GetStream("DispConfig", false);
    if (pcStream && pcStream->m_uBufSize)
    {
        g_cDispMgr.Read(*pcStream);
        if (m_pcRadar)
            m_pcRadar->UpdateBtns();
    }
    pcStream = m_cPrefs.GetStream("TgtVisRange", false);
    if (pcStream && pcStream->m_uBufSize)
    {
        uint32 uSizeX;
        uint32 uSizeY;
        pcStream->Read(uSizeX);
        pcStream->Read(uSizeY);
        if (m_pcMap)
            m_pcMap->SetRange(uSizeX / 10, uSizeY / 10);
    }
    if (g_bLoginCheck1)
        m_pcTextPages->Show();
    else
        m_pcTextPages->Hide();
    m_cEntries[3].Hide();
}

// FUNCTION: AOA_2_8_0 0x455230
// ?Fn455230@CAoAScene@@QAEXPBD00@Z
void CAoAScene::Fn455230(const char* pcExe, const char* pcArg1, const char* pcArg2)
{
    strcpy(m_szUpdateExe, pcExe);
    strcpy(m_szUpdateArg1, pcArg1);
    strcpy(m_szUpdateArg2, pcArg2);
    EndGame();
}

// FUNCTION: AOA_2_8_0 0x455320
// ?SetMusicMood@CAoAScene@@QAEXH@Z
void CAoAScene::SetMusicMood(int iMood)
{
    if (iMood < 0 || iMood >= 12)
    {
        g_cLog.Printf("WARNING CAOAScene::SetMusicMood [%d] is out of range", iMood);
        return;
    }
    m_pcMusic->SetMood(iMood);
    m_dwUnk18c = g_pcTime->m_dwNow + 4000;
}

// FUNCTION: AOA_2_8_0 0x455370
// ?SetUnk455370@CAoAScene@@QAEX_N@Z
void CAoAScene::SetUnk455370(bool bArg)
{
    if (bArg && !m_pcMusic->m_bReady)
    {
        m_pcMusic->Init(100000, 250000, 60000);
        m_pcMusic->SetMood(5);
    }
}

// GLOBAL: AOA_2_8_0 0x5e35d1
static bool s_bHadControl2 = false;       // bit 1 of the own ship's controls before the pilot flew
// GLOBAL: AOA_2_8_0 0x5e35d4
float g_fLookX = 0.0f;                   // mouse-look offset still to apply
// GLOBAL: AOA_2_8_0 0x5e35d8
float g_fLookY = 0.0f;

// Makes the pilot fly to pcTarget, or gives the controls back; returns whether it flew.
// FUNCTION: AOA_2_8_0 0x4553b0
// ?SetPilotTarget@CAoAScene@@QAE_NPAVCGameShip@@@Z
bool CAoAScene::SetPilotTarget(CGameShip* pcTarget)
{
    bool bWasOn = m_pcPilot->m_pTarget != NULL;
    if (!pcTarget && !bWasOn)
        return false;
    if (pcTarget && m_pcPilot->m_pTarget != pcTarget && !m_pcPilot->m_bUnk60)
    {
        SShipState* psState = g_pcWorld->GetSelf()->GetState();
        if (!g_pcWorld->m_bUnkddb48 && !m_pcPilot->m_pTarget)
            g_pcWorld->m_dwSavedThrottle = (WORD)psState->m_sThrottle;
        s_bHadControl2 = (psState->m_dwControls >> 1) & 1;
        m_pcPilot->SetTarget(pcTarget);
    }
    else
    {
        SShipState* psState = g_pcWorld->GetSelf()->GetState();
        if (s_bHadControl2)
            psState->m_dwControls |= 2;
        else
            psState->m_dwControls &= ~2;
        psState->m_dwControls &= ~0x8d;
        m_pcPilot->SetTarget(NULL);
        psState->m_vUnk0e8.x = psState->m_vUnk054.x;
        psState->m_vUnk0e8.y = psState->m_vUnk054.y;
        psState->m_vUnk0e8.z = psState->m_vUnk054.z;
        if (!(psState->m_dwControls & 0x8000))
        {
            g_pcWorld->m_dwLockedThrottle = 30000;
            psState->m_sThrottle = (short)g_pcWorld->UnlockThrottle();
        }
    }
    return bWasOn;
}

// FUNCTION: AOA_2_8_0 0x4554d0
// ?Fn4554d0@CAoAScene@@QAEXM@Z
void CAoAScene::Fn4554d0(float fArg)
{
    m_pcPilot->SetUnk04(fArg);
}

// FUNCTION: AOA_2_8_0 0x4554f0
// ?IsPilotOn@CAoAScene@@QAE_NXZ
bool CAoAScene::IsPilotOn()
{
    return m_pcPilot->m_pTarget ? true : false;
}

// FUNCTION: AOA_2_8_0 0x455500
// ?CheckLoginName@CAoAScene@@QAE_NABVCStr@@_N@Z
bool CAoAScene::CheckLoginName(const CStr& rcName, bool bVersion)
{
    if (IsStrEmpty(rcName) || rcName == "---")
        return false;
    CDataFile cFile;
    CStr cPath;
    if (!IsStrEmpty(rcName))
    {
        cPath.Format("%s\\%s_.lgn", rcName.Str(), rcName.Str());
        cFile.Open(cPath.m_pcStr, FILE_READ | FILE_BINARY);
    }
    if (cFile.IsLoaded() && cFile.m_uSize)
    {
    if (bVersion)
    {
        CPlayerLoginInfo cInfo;
        if (cInfo.Read(cFile.m_cData)
            && (cInfo.m_uVersionMajor < (unsigned int)g_iVersionMajor
                || cInfo.m_uVersionMinor < (unsigned int)g_iVersionMinor
                || cInfo.m_uVersionBuild < (unsigned int)g_iVersionBuild))
            return true;
    }
    }
    else
        return true;
    return false;
}

// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x455840
// ??1CPlayerLoginInfo@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x455950
// ?SaveLoginInfo@CAoAScene@@QAEXXZ
void CAoAScene::SaveLoginInfo()
{
    if (IsStrEmpty(g_cLoginInfo.GetLoginStr()) || g_cLoginInfo.GetLoginStr() == "---")
        return;
    CreateDirectory(g_cLoginInfo.GetLogin(), NULL);
    CDataFile cFile;
    CStr cPath;
    cPath.Format("%s\\%s_.lgn", g_cLoginInfo.GetLogin(), g_cLoginInfo.GetLogin());
    cFile.Load(cPath.m_pcStr, FILE_WRITE | FILE_BINARY);
    if (!cFile.IsLoaded())
    {
        g_cLog.Printf("WARNING: Unable to create player login info file.");
        return;
    }
    CDataStream cStream;
    cStream.Alloc(0x20000);
    g_cLoginInfo.Write(cStream);
    cFile.Write(cStream.GetBuffer(0), cStream.GetWritten());
}

#define DATAFILE_READ   5

// FUNCTION: AOA_2_8_0 0x455c10
// ?LoadLoginInfo@CAoAScene@@QAE_NPAVCPlayerLoginInfo@@PBD@Z
bool CAoAScene::LoadLoginInfo(CPlayerLoginInfo* pcInfo, const char* pcLogin)
{
    CDataFile cFile;
    CStr cPath;
    cPath.Format("%s\\%s_.lgn", pcLogin, pcLogin);
    cFile.Open(cPath.m_pcStr, DATAFILE_READ);
    if (cFile.m_bLoaded && cFile.m_uSize)
    {
        bool bResult = pcInfo->Read(cFile.m_cData);
        return bResult;
    }
    return false;
}

// Compiled from the headers.
// TEMPLATE: AOA_2_8_0 0x456550
// ?GetNamedConfig@?$CMultiConfig@VCSystemConfig@@I@@QAEPAU?$SMultiConfig@VCSystemConfig@@I@@H@Z
// TEMPLATE: AOA_2_8_0 0x456590
// ?StoreConfig@?$CMultiConfig@VCSystemConfig@@I@@QAEXH@Z
// TEMPLATE: AOA_2_8_0 0x456600
// ?RecallConfig@?$CMultiConfig@VCKeyList@@I@@QAE_NH@Z
// FUNCTION: AOA_2_8_0 0x454c00
// ??0CStr@@QAE@I@Z
// TEMPLATE: AOA_2_8_0 0x456b00
// ?AddNode@?$CLinkIDList@U?$SMultiConfig@VCSystemConfig@@I@@I@@QAEPAV?$CLinkIDNode@U?$SMultiConfig@VCSystemConfig@@I@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x456cb0
// ??_G?$CLinkIDNode@U?$SMultiConfig@VCSystemConfig@@I@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595590
// class CLinkIDNode<SMultiConfig<CSystemConfig, unsigned int>, unsigned int>
// TEMPLATE: AOA_2_8_0 0x456de0
// ??1?$SMultiConfig@VCSystemConfig@@I@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x456e60
// ?AddNode@?$CLinkIDList@U?$SMultiConfig@VCKeyList@@I@@I@@QAEPAV?$CLinkIDNode@U?$SMultiConfig@VCKeyList@@I@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x457010
// ??_G?$CLinkIDNode@U?$SMultiConfig@VCKeyList@@I@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595598
// class CLinkIDNode<SMultiConfig<CKeyList, unsigned int>, unsigned int>
// TEMPLATE: AOA_2_8_0 0x457140
// ??1?$SMultiConfig@VCKeyList@@I@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x456aa0
// ?GetOrMakeConfig@?$CMultiConfig@VCKeyList@@I@@QAEPAVCKeyList@@I@Z

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: AOA_2_8_0 0x403880
// ??_H@YGXPAXIHP6EX0@Z@Z
// FUNCTION: AOA_2_8_0 0x414150
// ??1CKeyInfo@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x44ae10
// ??_GCAoAScene@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x456030
// ??_G?$CPtrDNode@V?$CClassViewOf@VCAoAGame@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x595588
// class CPtrDNode<CClassViewOf<CAoAGame>>
// TEMPLATE: AOA_2_8_0 0x456160
// ?Add@?$CVarArray@VCGfxTxtWin@@@@QAEIIPBVCGfxTxtWin@@@Z
// SYNTHETIC: AOA_2_8_0 0x4568d0
// ??_ECGfxTxtWin@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x44ae70
// ??_GCGameView@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x44ae90
// ??_GCDxTgtWinSet@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x44d350
// ??H@YA?AU_D3DVECTOR@@ABU0@0@Z
// FUNCTION: AOA_2_8_0 0x44d3b0
// ??D@YA?AU_D3DVECTOR@@ABU0@M@Z
// FUNCTION: AOA_2_8_0 0x44dda0
// ?Normalize@CVector@@QAEMXZ
// FUNCTION: AOA_2_8_0 0x450ca0
// ?SetPos@CMatrix@@QAEXPBU_D3DVECTOR@@@Z
// FUNCTION: AOA_2_8_0 0x450cc0
// ?SetFrame@CMatrix@@QAEAAV1@PAVCFrame@@@Z
