// The second half of the scene, 0x44fdb0-0x457228 (AoA_Scene.cpp in the
// original; apart here so that two threads can write it).
#define DATASTREAM_FLAT_FREE
#include "StdAfx.h"
#include "../UtilCode/NoThrowDelete.hpp"
#include "../UtilCode/LogFile.hpp"
#include "../GfxCode/WinMgr.hpp"
#include "../GfxCode/WinDropList.hpp"
#include "AoAScene.h"
#include "AoAGfxChatWin.hpp"
#include "AoAGame.h"
#include "AoAClient.h"
#include "AOAStationDlg.h"
#include "ClientComm.h"
#include "../GfxCode/GfxTxtWin.hpp"
#include "../GfxCode/GfxWin.hpp"
#include "../GfxCode/GammaWin.hpp"
#include "AoA_UsrLstWin.hpp"
#include "AoA_SquadListWin.hpp"
#include "AoA_RadarDisp.hpp"
#include "AoA_InfoWin.hpp"
#include "ShipSysMgrWin.hpp"
#include "TimeWinDx.hpp"
#include "UserListDx.hpp"
#include "JoyCfgWinDx.hpp"
#include "AoA_DamageDisp.hpp"
#include "AoA_GameInfoDisp.hpp"
#include "AoA_TgtWinMgr.hpp"
#include "MentorDisplay.hpp"
#include "OptionsDisplay.hpp"
#include "../DirectXCode/DxGunHeatDisplay.hpp"
#include "../DirectXCode/DxMslDisplay.hpp"
#include "../DirectXCode/DxTgtShipWin.hpp"
#include "../DirectXCode/DxTgtWin.hpp"
#include "AoA_WeaponGroup.hpp"
#include "AoA_PrefChange.hpp"
#include "../UtilCode/DataFile.hpp"
#include "../AoAIncludeCode/AoA_DispMgr.hpp"
#include "../AoAIncludeCode/TargetWindow.hpp"
#include "../AoAAICode/AutoPilot.hpp"
#include "../UtilCode/Timer.hpp"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include <fstream.h>

#define g_pcWorld g_pGame                // its name in the assert text
extern CTimer* g_pTimer;                 // 0x5e350c
extern int g_iSceneExit;                 // 0x5e35bc nonzero ends the frame loop

extern bool g_bDrawGfxWins;              // 0x5c6d8c
extern DWORD g_dwUnk5e3900;              // 0x5e3900 the scene's copy of CAoAGfx::m_dwUnk4690

// Flight-input flags (0x5e3904). Only the bits used here.
struct SFlightInput
{
    bool GetUnk8() const { return m_bUnk8; }
    bool GetUnk15() const { return m_bUnk15; }

    DWORD m_dwUnk0 : 8;
    DWORD m_bUnk8 : 1;               // bit 8
    DWORD m_dwUnk9 : 6;
    DWORD m_bUnk15 : 1;              // bit 15
};
extern SFlightInput g_sFlightInput;      // 0x5e3904

extern bool g_bLoginCheck1;            // 0x5e34d1

// FUNCTION: 0x44fdb0 ?Initialize@CAoAScene@@QAE_NXZ
// NEAR MISS: 36 bytes, the registers while the "AoA Info Win" is centred.
bool CAoAScene::Initialize()
{
    g_cLog.Printf("ENTER [CAOAScene::Initialize]");
    m_cVersion.Format("Ace of Angels v%d.%d.%d\n", g_iVersionMajor, g_iVersionMinor, g_iVersionBuild);
    m_rcVersion.SetPos(m_pcGfx->m_uWidth - 201, m_pcGfx->GetHeight() - m_pcGfx->GetAppFont()->m_iSize);
    m_rcVersion.SetSize(200, m_pcGfx->GetAppFont()->m_iSize);
    if (m_pcSquadList)
        g_pGame->GetListenerList()->AddListener(m_pcSquadList);
    for (unsigned int i = 0; i < m_cEntries.GetCount(); i++)
        m_pcGfxWinMgr->Add(&m_cEntries[i], false);
    ShowChat(0, NULL, "Welcome to the Ace of Angels Beta Test.");
    m_pcUserList->AddPlayer(g_pGame->GetSelf());
    m_pcShipSysWin->SetMouseHdlr(m_pWndMgr);
    m_pcRadar->SetArena(g_pGame->m_pcArena);
    CRadarDisplay* pcRadar = m_pcRadar;
    m_cInput.m_sFrontRadius = pcRadar->GetUnk1c8();
    m_cInput.m_sUnk0e = pcRadar->GetUnk1d0();
    m_cInput.m_sSideRadius = pcRadar->GetSideRadius();
    m_cInput.m_sFrontX = pcRadar->m_ptFront.x;
    m_cInput.m_sFrontY = pcRadar->m_ptFront.y;
    m_cInput.m_sSideX = pcRadar->m_ptSide.x;
    m_cInput.m_sSideY = pcRadar->m_ptSide.y;
    m_pcRefresh->Show();

    m_cEntries[3].SetText("Ahmed Info Win");
    m_cEntries[3].SetUnk14c(1);
    m_cEntries[3].SetTextColor(SGfxColor(0x40, 0x7f, 0xaf, 0xff));
    m_cEntries[3].ClearBackColor();
    m_cEntries[3].SetFont("Verdana", 8, 5);
    m_cEntries[3].SetUnk12c1(false);
    m_cEntries[3].SetBorder(1, 1, &SGfxColor(0xff, 0, 0, 0xff));
    m_cEntries[3].Hide();
    m_cEntries[3].SetScreenPos(300, 200, true);
    m_cEntries[3].SetSize(200, 80, true);
    m_cEntries[3].SetRow(0, "Ahmed's Debug:")->SetColor(0xff);

    m_cEntries[1].SetText("AoA Debug");
    m_cEntries[1].SetBorder(2, 2, &SGfxColor(0x9f, 0x7f, 0, 0xff));
    m_cEntries[1].SetPadding(2, 2);
    m_cEntries[1].SetTextColor(SGfxColor(0x40, 0x7f, 0xaf, 0xff));
    m_cEntries[1].SetBackColor(SGfxColor(0, 0, 0, 0xff));

    m_cEntries[2].SetText("Arena Info Win");
    m_cEntries[2].SetUnk14c(3);
    m_cEntries[2].SetTextColor(SGfxColor(0xbb, 0xbb, 0));
    m_cEntries[2].SetUnk7c(2, 0);
    m_cEntries[2].ClearBackColor();
    m_cEntries[2].SetCanFocus(false);
    m_cEntries[2].SetUnk12c1(true);
    m_cEntries[2].SetTimed(true, 4000);
    m_cEntries[2].SetUnk12c2(false);

    m_cEntries[0].SetText("Player Info");
    m_cEntries[0].SetUnk14c(2);
    m_cEntries[0].ClearBackColor();

    InitPlayerShipControl(g_pGame->GetSelf());

    CInfoWin* pcInfo = new CInfoWin;
    pcInfo->SetText("AoA Info Win");
    m_pcGfxWinMgr->Add(pcInfo, true);
    pcInfo->SetScreenPos((m_pcGfx->m_uWidth - pcInfo->GetWidth()) / 2, (m_pcGfx->m_uHeight - pcInfo->GetHeight()) / 2, true);
    m_pcJoyWin->Setup();
    m_pcJoyWin->MoveTo(m_pcGfx->m_uWidth - 150, 200);
    ResetHudDisplays();
    m_cEntries[2].BringToFront();
    m_pcTextPages->BringToFront();
    g_cLog.Printf("EXIT [CAOAScene::Initialize]");
    return true;
}

// FUNCTION: 0x450410 ?ResetHudDisplays@CAoAScene@@QAEXXZ
void CAoAScene::ResetHudDisplays()
{
    if (!m_pcGfx || !m_pcGfx->m_bActive)
        return;
    g_cLog.Printf("[CAOAScene::ResetHudDisplays]");
    CPrefs* pcPrefs = g_pGame->m_pPrefs;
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
        m_cEntries[1].SetScreenPos(0, g_pDx7Api->m_uHeight - 100, true);
        m_cEntries[1].SetSize(g_pDx7Api->m_uWidth / 2, 100, true);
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
    g_pClientComm->SendImQuitting(0, 0);
    if (g_pGame)
        g_pGame->UnregisterWarningNotify(m_pcGfx->m_pWarning);
    if (m_pcGfx)
        m_pcGfx->Shutdown();
    SetCursor(LoadCursor(NULL, IDC_ARROW));
    g_bQuit = true;
    g_iSceneExit = 1;
}

// FUNCTION: 0x450db0 ?Quit@CAoAScene@@QAEXXZ
void CAoAScene::Quit()
{
    m_bUnk184 = true;
    SaveSettings();
    if (g_pClientComm->m_bUnk11f9)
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
    CAoAGfx* pcGfx = m_pcGfx;
    if (pcGfx && pcGfx->m_bActive && pcWindows)
    {
        rcName.Format("Hud%s_%dx%d", pcWindows, m_pcGfx->GetWidth(), m_pcGfx->GetHeight());
        g_cLog.Printf("ConfigName (%s)", rcName.Str());
    }
}

// FUNCTION: 0x450f00 ?SaveSettings@CAoAScene@@QAEXXZ
void CAoAScene::SaveSettings()
{
    if (m_pcGfx->IsActive() && m_bUnk1b4)
    {
        CStr cName;
        CDataStream* pcStream;
        GetConfigName(cName, "Win");
        pcStream = m_cPrefs.GetStream(cName, true);
#line 3843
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
        pcStream->Write((uint32)g_pGame->GetArena()->GetSizeX());
        pcStream->Write((uint32)g_pGame->GetArena()->GetSizeY());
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

// The rest is from the first half (AoA_Scene.cpp); it is here for RecallKeymap.
// FUNCTION: 0x44f950 ?CreateHud@CAoAScene@@QAEXXZ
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

// FUNCTION: 0x44e040 ?PrepareArena@CAoAScene@@QAE_NXZ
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

#include "../UtilCode/LinkListFind.hpp"
#include "../UtilCode/LinkListAddNode.hpp"

// Compiled from the headers.
// FUNCTION: 0x451600 ?Empty@CStr@@QAEXXZ
// FUNCTION: 0x451620 ?GetBuffer@CDataStream@@QAEPADJ@Z
// FUNCTION: 0x4516e0 ??0CDataStream@@QAE@I@Z
// FUNCTION: 0x451800 ??1CDataStream@@QAE@XZ
// FUNCTION: 0x4518b0 ?Free@CDataStream@@QAEXXZ

#pragma auto_inline(off)
// The keys a new player starts with.
// FUNCTION: 0x451910 ?SetDefaultKeys@CAoAScene@@QAEXXZ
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
// FUNCTION: 0x452380 ?CreateViews@CAoAScene@@QAEXXZ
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

// FUNCTION: 0x452b00 ?OnKeyUp@CAoAScene@@UAEXPAVCKeyInfo@@@Z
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
            g_pGame->SetSelfGunState(iGroup, false);
        }
        break;
    case 0xc1:
        if (g_pcTgtShipWin)
        {
            g_cLog.Printf("HUD Toggle Ship system targeting display (off).");
            g_pcTgtShipWin->Show(false);
        }
        break;
    }
}

// FUNCTION: 0x452d50 ?RecallShipSettings@CAoAScene@@QAE_NH@Z
bool CAoAScene::RecallShipSettings(int iConfig)
{
    CObjectSystems* pcSystems = g_pGame->GetSelf()->GetSystems();
    if (pcSystems)
    {
        CStr cText(128);
        if (pcSystems->RecallConfig(iConfig))
        {
            cText.Format("Recall Ship Settings [%d]", iConfig + 1);
            ShowMessage(cText.m_pcStr);
            if (m_pcShipSysWin)
                m_pcShipSysWin->LinkToObject(g_pGame->GetSelf());
            return true;
        }
    }
    return false;
}

#pragma auto_inline(on)
// FUNCTION: 0x452e80 ?SaveShipSettings@CAoAScene@@QAE_NXZ
bool CAoAScene::SaveShipSettings()
{
    CObjectSystems* pcSystems = g_pGame->GetSelf()->GetSystems();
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

// FUNCTION: 0x4532f0 ?LoadShipSettings@CAoAScene@@QAE_NXZ
bool CAoAScene::LoadShipSettings()
{
    CObjectSystems* pcSystems = g_pGame->GetSelf()->GetSystems();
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
#line 4416
    AOA_ASSERT(g_pcWorld);
    cPath.Format("%s\\%s.shs", g_cLoginInfo.GetName(), pcSystems->GetTypeNamePtr()->Str());
    CDataFile cFile(cPath.m_pcStr, FILE_READ | FILE_BINARY | FILE_LOAD);
    if (cFile.IsLoaded() && cFile.GetSize())
    {
        pcSystems->ReadConfig(cFile.m_cData);
        RecallShipSettings(0);
        if (m_pcWeaponGroups)
            m_pcWeaponGroups->LinkToObject(g_pGame->GetSelf());
        cPath += (" - loaded.");
        ShowMessage(cPath);
        return true;
    }
    g_cLog.Printf("Status (LoadShipSettings) Ship settings not available.");
    return false;
}

// FUNCTION: 0x453580 ?SaveKeymap@CAoAScene@@QAEXH@Z
void CAoAScene::SaveKeymap(int iConfig)
{
    m_pcKeyMgr->StoreConfig(iConfig);
    SaveKeymaps();
    CStr cText(128);
    cText.Format("Keymap[%d] Saved.", iConfig);
    ShowMessage(cText);
}

// FUNCTION: 0x453680 ?SaveKeymaps@CAoAScene@@QAE_NXZ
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

// FUNCTION: 0x4539d0 ?LoadKeymaps@CAoAScene@@QAE_NXZ
bool CAoAScene::LoadKeymaps()
{
    if (g_cLoginInfo.m_cName.IsEmpty())
    {
        g_cLog.Printf("ERROR: Invalid empty player name.");
        return false;
    }
    CStr cPath;
#line 4513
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

// Saves the ship's settings as configuration iConfig.
inline void CAoAScene::StoreShipSettings(int iConfig)
{
    CObjectSystems* pcSystems = g_pGame->GetSelf()->GetSystems();
    if (pcSystems)
    {
        CStr cText(128);
        pcSystems->StoreConfig(iConfig);
        cText.Format("Store Ship Settings [%d: %s]", iConfig + 1, pcSystems->GetNamedConfig(iConfig)->GetName().Str());
        ShowMessage(cText.m_pcStr);
    }
    SaveShipSettings();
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

// FUNCTION: 0x453be0 ?OnKeyDown@CAoAScene@@UAEXPAVCKeyInfo@@@Z
// NEAR MISS: the exe has the destructor of the text expanded in RecallKeymap(2), where
// ours is a call; one more inline call somewhere before it would do that.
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
        if (g_pcTgtShipWin)
        {
            g_cLog.Printf("HUD Toggle Ship system targeting display (on).");
            g_pcTgtShipWin->Show(true);
        }
        break;
    case 0xb0:
        Set44f140(!m_bUnk1b5);
        break;
    case 0xb4:
        {
            CStr cName;
            GetNextLogName(cName, "AoAImg.tga", "Capture Images");
            m_pcGfx->CaptureScreen(cName.m_pcStr);
        }
        break;
    case 0xb1:
        if (g_sFlightInput.GetUnk15() && g_sFlightInput.GetUnk8())
        {
            if (!g_pGame->GetSelf()->m_bInSafeZone && !m_pcMentor->IsVisible())
                ShowMessage("You must be in a Safe Zone to enter Mentor Mode");
            else
            {
                m_pcMentor->Show(!m_pcMentor->IsVisible());
                g_pGame->SetMentorMode(!m_pcMentor->IsVisible());
            }
        }
        break;
    case 0xb5:
        m_pcGfx->m_dwUnk4690 = (m_pcGfx->m_dwUnk4690 - 1) & 1;
        g_dwUnk5e3900 = m_pcGfx->m_dwUnk4690;
        break;
    case 0xb6:
        g_pGame->m_pcArena->GetWindow(g_pGame->m_pcArena->GetCurWindow())->SelectNext(true);
        break;
    case 0xb2:
        m_pcJoyWin->Show(!m_pcJoyWin->IsVisible());
        break;
    case 0xb3:
        m_pcMentor->OnKey(m_pcKeyMgr);
        break;
    case 0xad:
        g_pGame->UnDockObject(g_pGame->GetSelf());
        SetPilotTarget(g_pGame->m_pcArena->GetFocusShip());
        if (g_pGame->m_pcArena->GetFocusShip() && g_pGame->m_pcArena->GetFocusShip()->m_iUnk1d8 == 0xb)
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
            m_pcOptions->SelectFighter(g_pGame->GetSelf()->m_pcSystems->m_cTypeName.m_pcStr, 0);
        }
        break;
    case 0x9e:
        g_pGame->SetTarget(g_pGame->GetSelf(), g_pGame->GetArena()->GetFocusShip(), !g_pGame->GetSelf()->m_bChaseTarget);
        break;
    case 0x9f:
        m_iUnkC4 = !m_iUnkC4;
        break;
    case 0x9c:
        g_pGame->GetSelf()->m_pcSystems->CycleMissiles(true);
        break;
    case 0x9d:
        g_pGame->GetSelf()->m_pcSystems->CycleMissiles(false);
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
        g_pGame->ResetHud();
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
            g_pGame->SetSelfGunState(iGroup, true);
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
        g_pGame->m_bUnkddd90 = true;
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
            g_pGame->m_pcArena->FindWindow(pcShip->m_dwNetId);
            g_pGame->m_pcArena->SetWindowTarget(g_pGame->GetArena()->GetCurWindow(), pcShip->m_dwNetId);
        }
    }
    CGfxWinBase* pcActive = m_pcGfxWinMgr->m_pcFocus;
    if (pcActive && !m_pcOptions->IsVisible())
    {
        switch (pcKey->GetAction())
        {
        case 0x68:
            g_cLog.Printf("ActiveWin(%s)", pcActive->GetText().Str());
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
// FUNCTION: 0x454c30 ?StartWakeupTimer@CAoAScene@@QAEXXZ
void CAoAScene::StartWakeupTimer()
{
    if (m_uWakeupTimer == 0 && m_iWakeups <= 0)
    {
        m_iWakeups = 0;
        m_uWakeupTimer = SetTimer(g_hMainWnd, 0x23434, m_iUnkF0, WakeupTimerProc);
        if (m_uWakeupTimer == 0)
            g_cLog.Printf("System Error: Unable to activate wakeup timer!");
    }
    if (m_uWakeupTimer != 0)
    {
        m_iWakeups++;
        g_cLog.Printf("System: wakeup timer [%d] ref count [%d]", m_uWakeupTimer, m_iWakeups);
    }
}

// FUNCTION: 0x454cc0 ?EndWakeupTimer@CAoAScene@@QAEXXZ
void CAoAScene::EndWakeupTimer()
{
    m_iWakeups--;
    if (m_uWakeupTimer != 0 && m_iWakeups <= 0)
    {
        g_cLog.Printf("System: EndWakeupTimer [%d]", m_uWakeupTimer);
        KillTimer(g_hMainWnd, m_uWakeupTimer);
        m_uWakeupTimer = 0;
        m_iWakeups = 0;
    }
}

// FUNCTION: 0x454d20 ?Unknown454d20@CAoAScene@@QAEXXZ
void CAoAScene::Unknown454d20()
{
    m_cEntries[2].SetTimed(false, -1);
    ShowMessage("Server Not Responding");
}

// FUNCTION: 0x454d50 ?Unknown454d50@CAoAScene@@QAEXXZ
void CAoAScene::Unknown454d50()
{
    m_cEntries[2].SetTimed(true, -1);
}

// Puts the windows and displays back as SaveSettings left them.
// NEAR MISS: the original reads m_bActive twice, ours once (6 instructions, 16 bytes).
// FUNCTION: 0x454d70 ?LoadSettings@CAoAScene@@QAEXXZ
void CAoAScene::LoadSettings()
{
    if (m_pcGfx && m_pcGfx->m_bActive)
    {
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
}

// FUNCTION: 0x455230 ?Fn455230@CAoAScene@@QAEXPBD00@Z
void CAoAScene::Fn455230(const char* pcExe, const char* pcArg1, const char* pcArg2)
{
    strcpy(m_szUpdateExe, pcExe);
    strcpy(m_szUpdateArg1, pcArg1);
    strcpy(m_szUpdateArg2, pcArg2);
    EndGame();
}

// FUNCTION: 0x455320 ?SetMusicMood@CAoAScene@@QAEXH@Z
void CAoAScene::SetMusicMood(int iMood)
{
    if (iMood < 0 || iMood >= 12)
    {
        g_cLog.Printf("WARNING CAOAScene::SetMusicMood [%d] is out of range", iMood);
        return;
    }
    m_pcMusic->SetMood(iMood);
    m_dwUnk18c = g_pTimer->m_dwNow + 4000;
}

// FUNCTION: 0x455370 ?SetUnk455370@CAoAScene@@QAEX_N@Z
void CAoAScene::SetUnk455370(bool bArg)
{
    if (bArg && !m_pcMusic->m_bReady)
    {
        m_pcMusic->Init(100000, 250000, 60000);
        m_pcMusic->SetMood(5);
    }
}

static bool s_bHadControl2;              // 0x5e35d1 bit 1 of the own ship's controls before the pilot flew

// Makes the pilot fly to pcTarget, or gives the controls back; returns whether it flew.
// NEAR MISS: 29 bytes; the original copies the velocity through eax, ecx and edx (ours
// through the FPU) and has g_pGame in ecx and the state in edx (ours the other way round).
// FUNCTION: 0x4553b0 ?SetPilotTarget@CAoAScene@@QAE_NPAVCGameShip@@@Z
bool CAoAScene::SetPilotTarget(CGameShip* pcTarget)
{
    bool bWasOn = m_pcPilot->m_pTarget != NULL;
    if (!pcTarget && !bWasOn)
        return false;
    if (pcTarget && m_pcPilot->m_pTarget != pcTarget && !m_pcPilot->m_bUnk60)
    {
        SShipState* psState = g_pGame->GetSelf()->GetState();
        if (!g_pGame->m_bUnkddb48 && !m_pcPilot->m_pTarget)
            g_pGame->m_dwSavedThrottle = (WORD)psState->m_sThrottle;
        s_bHadControl2 = (psState->m_dwControls >> 1) & 1;
        m_pcPilot->SetTarget(pcTarget);
        return bWasOn;
    }
    SShipState* psState = g_pGame->GetSelf()->GetState();
    if (s_bHadControl2)
        psState->m_dwControls |= 2;
    else
        psState->m_dwControls &= ~2;
    psState->m_dwControls &= ~0x8d;
    m_pcPilot->SetTarget(NULL);
    const D3DVECTOR& rv = psState->GetVelocity();
    psState->SetUnk0e8(rv.x, rv.y, rv.z);
    if (!(psState->m_dwControls & 0x8000))
    {
        g_pGame->m_dwLockedThrottle = 30000;
        psState->m_sThrottle = (short)g_pGame->UnlockThrottle();
    }
    return bWasOn;
}

// FUNCTION: 0x4554d0 ?Fn4554d0@CAoAScene@@QAEXM@Z
void CAoAScene::Fn4554d0(float fArg)
{
    m_pcPilot->SetUnk04(fArg);
}

// FUNCTION: 0x4554f0 ?IsPilotOn@CAoAScene@@QAE_NXZ
bool CAoAScene::IsPilotOn()
{
    return m_pcPilot->m_pTarget ? true : false;
}

// NEAR MISS: one string destructor more is a call in ours, in each of two copies of
// ~CPlayerLoginInfo.
// FUNCTION: 0x455500 ?CheckLoginName@CAoAScene@@QAE_NABVCStr@@_N@Z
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
// FUNCTION: 0x455840 ??1CPlayerLoginInfo@@QAE@XZ

// NEAR MISS: the second array constructor of the stream is a call in ours.
// FUNCTION: 0x455950 ?SaveLoginInfo@CAoAScene@@QAEXXZ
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

// Compiled from the headers.
// FUNCTION: 0x456550 ?GetNamedConfig@?$CMultiConfig@VCSystemConfig@@I@@QAEPAU?$SMultiConfig@VCSystemConfig@@I@@H@Z
// FUNCTION: 0x456590 ?StoreConfig@?$CMultiConfig@VCSystemConfig@@I@@QAEXH@Z
// FUNCTION: 0x456600 ?RecallConfig@?$CMultiConfig@VCKeyList@@I@@QAE_NH@Z
// FUNCTION: 0x454c00 ??0CStr@@QAE@I@Z
// FUNCTION: 0x456b00 ?AddNode@?$CLinkIDList@U?$SMultiConfig@VCSystemConfig@@I@@I@@QAEPAV?$CLinkIDNode@U?$SMultiConfig@VCSystemConfig@@I@@I@@ABI@Z
// FUNCTION: 0x456cb0 ??_G?$CLinkIDNode@U?$SMultiConfig@VCSystemConfig@@I@@I@@UAEPAXI@Z
// FUNCTION: 0x456de0 ??1?$SMultiConfig@VCSystemConfig@@I@@QAE@XZ
// FUNCTION: 0x456e60 ?AddNode@?$CLinkIDList@U?$SMultiConfig@VCKeyList@@I@@I@@QAEPAV?$CLinkIDNode@U?$SMultiConfig@VCKeyList@@I@@I@@ABI@Z
// FUNCTION: 0x457010 ??_G?$CLinkIDNode@U?$SMultiConfig@VCKeyList@@I@@I@@UAEPAXI@Z
// FUNCTION: 0x457140 ??1?$SMultiConfig@VCKeyList@@I@@QAE@XZ
// FUNCTION: 0x456aa0 ?GetOrMakeConfig@?$CMultiConfig@VCKeyList@@I@@QAEPAVCKeyList@@I@Z
