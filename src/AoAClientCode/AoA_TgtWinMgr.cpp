// AoAClientCode\AoA_TgtWinMgr.cpp: keeps the target windows and the brackets
// around their targets up to date.
#include "StdAfx.h"
#include "AoA_TgtWinMgr.hpp"
#include "AoAGame.h"
#include "TgtBracketKinds.hpp"
#include "../AoADBaseCode/AoA_ShipSystem.hpp"
#include "../AoAIncludeCode/AoA_DispMgr.hpp"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../UtilCode/AoAAssert.hpp"

// FUNCTION: 0x41dff0 ??0CTgtWinMgr@@QAE@XZ
// FUNCTION: 0x41e130 ??_GCTgtWinMgr@@UAEPAXI@Z
// FUNCTION: 0x41e150 ??_GCTgtBracketRing@@UAEPAXI@Z
// FUNCTION: 0x41e170 ??1CTgtBracketRing@@UAE@XZ
CTgtWinMgr::CTgtWinMgr()
{
    m_pcGfx = NULL;
    m_pcSelfRef = NULL;
    m_pcWorld = NULL;
    m_pcTgtInfoRef = NULL;
    m_cTgtWinArray.SetGrowBy(1);
    m_cTgtBktArray.SetGrowBy(1);
    m_cTgtBktArray.SetSize(ceNumBrackets);
    m_cTgtBktArray[0] = new CTgtBracketRing;
    m_cTgtBktArray[1] = new CTgtBracketSquare;
    m_cTgtBktArray[2] = new CTgtBracketArrow;
}

// FUNCTION: 0x41e180 ??1CTgtWinMgr@@UAE@XZ
CTgtWinMgr::~CTgtWinMgr()
{
    for (unsigned int i = 0; i < m_cTgtBktArray.GetCount(); i++)
    {
        if (m_cTgtBktArray[i])
        {
            delete m_cTgtBktArray[i];
            m_cTgtBktArray[i] = NULL;
        }
    }
    DeleteWins();
}

// Near miss: one register in the loop that deletes the old windows.
// FUNCTION: 0x41e260 ?Init@CTgtWinMgr@@QAEXIPAVCAoAGame@@PAVCArenaInfo@@@Z
void CTgtWinMgr::Init(unsigned int uCount, CAoAGame* pcWorld, CArenaInfo* pcTgtInfo)
{
#line 45 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_TgtWinMgr.cpp"
    AOA_ASSERT(pcWorld);
    m_pcWorld = pcWorld;
    m_pcSelfRef = m_pcWorld->GetSelf();
    AOA_ASSERT(m_pcSelfRef);
    AOA_ASSERT(pcTgtInfo);
    m_pcTgtInfoRef = pcWorld->m_pcArena;
    for (unsigned int j = 0; j < m_cTgtWinArray.GetCount(); j++)
    {
        if (m_cTgtWinArray[j])
        {
            delete m_cTgtWinArray[j];
            m_cTgtWinArray[j] = NULL;
        }
    }
#line 58 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_TgtWinMgr.cpp"
    AOA_ASSERT(uCount == m_cTgtBktArray.GetCount());
    m_cTgtWinArray.SetSize(uCount);
    CStr cName((unsigned int)32);
    for (unsigned int i = 0; i < uCount; i++)
    {
        cName.Format("TgtWin%d", i);
        m_cTgtWinArray[i] = new CAoATgtWin;
        m_cTgtWinArray[i]->SetText(cName);
        m_cTgtWinArray[i]->SetIndex(i);
        Add(m_cTgtWinArray[i], true);
        m_cTgtBktArray[i]->SetSelf(m_pcSelfRef->GetLabel());
    }
}

// FUNCTION: 0x41e480 ?SetGfxEngine@CTgtWinMgr@@UAEXPAX@Z
void CTgtWinMgr::SetGfxEngine(void* pcGfxEngine)
{
    CAoAGfx* pcGfx = (CAoAGfx*)pcGfxEngine;
#line 76 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_TgtWinMgr.cpp"
    AOA_ASSERT(pcGfx);
    AOA_ASSERT(pcGfx->IsActive());
    if (pcGfx != m_pcGfx)
    {
        m_pcGfx = pcGfx;
        CGfxWinMgr::SetGfxEngine(pcGfx);
        for (unsigned int i = 0; i < m_cTgtBktArray.GetCount(); i++)
            m_cTgtBktArray[i]->SetGfx(pcGfx);
    }
}

// FUNCTION: 0x41e520 ?Draw@CTgtWinMgr@@UAEXK@Z
void CTgtWinMgr::Draw(unsigned long pcSurface)
{
    int iCount = m_cTgtBktArray.GetCount();
    for (int i = 0; i < iCount; i++)
    {
        CGameShip* pcTarget = m_cTgtWinArray[i]->m_pcTarget;
        if (pcTarget)
            {
            DWORD dwNetId = pcTarget->m_dwNetId;
            int iIndex = (char)m_pcTgtInfoRef->FindWindow(dwNetId);
            m_cTgtWinArray[i]->SetBracket(m_cTgtBktArray[iIndex]);
        }
        else
            m_cTgtWinArray[i]->SetBracket(NULL);
    }
    m_pcTgtInfoRef->GetFocusShip();
#line 120 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_TgtWinMgr.cpp"
    AOA_ASSERT(pcSurface);
    CGfxWinMgr::Draw(pcSurface);
}

// FUNCTION: 0x41e5b0 ?GetFocusedWin@CTgtWinMgr@@QAEIXZ
unsigned int CTgtWinMgr::GetFocusedWin()
{
    for (unsigned int i = 0; i < m_cTgtWinArray.GetCount(); i++)
        if (m_cTgtWinArray[i]->m_bFocused)
            return i;
    if (m_cTgtWinArray[0]->m_bVisible)
        m_cTgtWinArray[0]->Focus();
    return 0;
}

// FUNCTION: 0x41e5f0 ?Refresh@CTgtWinMgr@@QAEXPAVCGameShip@@@Z
void CTgtWinMgr::Refresh(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cTgtWinArray.GetCount(); i++)
        if (m_cTgtWinArray[i]->m_pcTarget == pcShip)
            m_cTgtWinArray[i]->SetTarget(pcShip, m_cTgtWinArray[i]->m_bFocused);
}

// FUNCTION: 0x41e630 ?Drop@CTgtWinMgr@@QAEXPAVCGameShip@@@Z
void CTgtWinMgr::Drop(CGameShip* pcShip)
{
    for (unsigned int i = 0; i < m_cTgtWinArray.GetCount(); i++)
        if (m_cTgtWinArray[i]->m_pcTarget == pcShip)
            m_cTgtWinArray[i]->SetTarget(NULL, false);
}

// FUNCTION: 0x41e670 ?ToggleWindows@CTgtWinMgr@@QAEXXZ
void CTgtWinMgr::ToggleWindows()
{
    bool bShown = false;
    for (unsigned int i = 0; i < m_cTgtWinArray.GetCount(); i++)
        if (m_cTgtWinArray[i]->m_bVisible)
            bShown = true;
    if (bShown)
    {
        SaveState();
        HideAll();
    }
    else
        RestoreState();
}

// FUNCTION: 0x41e6b0 ?Update@CTgtWinMgr@@QAEXXZ
void CTgtWinMgr::Update()
{
    if (!m_pcGfx || !m_pcGfx->IsActive())
        return;
#line 194 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_TgtWinMgr.cpp"
    AOA_ASSERT(m_pcTgtInfoRef);
    AOA_ASSERT(m_pcSelfRef);
    BYTE ucWindow;
    int i;
    for (ucWindow = 0, i = 0; ucWindow < ceNumBrackets; ucWindow++, i++)
    {
        m_cTgtBktArray[i]->SetSelf(m_pcSelfRef->GetLabel());
        CGameShip* pcShip = m_pcWorld->FindObject(m_pcTgtInfoRef->m_pdwWindowTarget[i]);
        bool bShared = false;       // another window's bracket is on the target
        bool bCurrent = (BYTE)m_pcTgtInfoRef->m_cWindow == ucWindow;
        if (bCurrent && !m_cTgtWinArray[i]->m_bVisible && m_pcFocus)
            m_pcFocus->Unfocus(true);
        m_cTgtWinArray[i]->SetTarget(pcShip, bCurrent);
        m_cTgtWinArray[i]->SetLockPercent((int)m_pcTgtInfoRef->GetPercentLock(i));
        if (pcShip)
        {
            if (pcShip->m_bUnk223)
            {
                CGameShipLabel* pcLabel = pcShip->GetLabel();
                for (int j = 0; j < ceNumBrackets; j++)
                    if (j != i && pcLabel == m_cTgtBktArray[j]->m_pcTarget)
                        bShared = true;
                if (!bShared)
                {
                    m_cTgtBktArray[i]->SetTarget(pcLabel);
                    m_cTgtBktArray[i]->SetTeamColor(&g_cDispMgr.m_cInfos[pcShip->m_iWindowMode].m_asColors[0].m_sColor);
                    m_cTgtBktArray[i]->SetName(pcShip->m_szName);
                    m_cTgtBktArray[i]->m_bSelected = (BYTE)m_pcTgtInfoRef->m_cWindow == ucWindow;
                    UINT uRange = m_pcSelfRef->GetSystems()->Update();
                    m_cTgtBktArray[i]->m_fRange = (float)uRange;
                    DWORD dwAttacker = pcShip->m_dwLastAttacker;
                    if (dwAttacker)
                    {
                        bool bSelf = dwAttacker == m_pcSelfRef->m_dwNetId;
                        CGfxTgtBracket* pcBracket = m_cTgtBktArray[i];
                        pcBracket->m_bAttacker = true;
                        pcBracket->m_bAttackerSelf = pcBracket->m_bAttackerSelf || bSelf;
                    }
                }
            }
        }
        if (!pcShip || bShared)
        {
            m_cTgtBktArray[i]->SetTarget(NULL);
            m_cTgtBktArray[i]->m_bSelected = (BYTE)m_pcTgtInfoRef->m_cWindow == ucWindow;
        }
    }
}
