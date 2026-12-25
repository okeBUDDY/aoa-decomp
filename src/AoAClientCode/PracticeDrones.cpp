// Three practice ships (0x4857d0-0x485e07); see PracticeDrones.hpp.
#include "StdAfx.h"
#include "AoAGame.h"
#include "AoAScene.h"
#include "../AoAAICode/AIScript.hpp"
#include "PracticeDrones.hpp"

// FUNCTION: 0x4857d0 ??0CPracticeDrones@@QAE@XZ
// FUNCTION: 0x485820 ??_GCPracticeDrones@@UAEPAXI@Z
CPracticeDrones::CPracticeDrones()
{
    m_dwUnk3c = 0;
    m_dwUnk38 = 0;
}

// NEAR MISS: the original calls Remove(-1, -1) for m_cDrones, we expand it.
// FUNCTION: 0x485840 ??1CPracticeDrones@@UAE@XZ
CPracticeDrones::~CPracticeDrones()
{
}

// FUNCTION: 0x4858e0 ?AddShip@CPracticeDrones@@QAEPAVCGameShip@@PBD0MMMK@Z
CGameShip* CPracticeDrones::AddShip(const char* pcName, const char* pcVessel, float fX, float fY, float fZ, DWORD dwShield)
{
    CGameShip* pcShip = g_pGame->AllocNewObject(0, -1, 0);
    pcShip->m_dwUnk1e0 = 0;
    pcShip->m_iUnk1b4 = 4;
    pcShip->m_fMaxShield = (float)dwShield;
    pcShip->SetShieldPercent((float)dwShield);
    g_pGame->SetObjectTeam(pcShip, (const STeamName*)g_pGame->GetSelf()->m_pTeam);
    pcShip->m_iOwnTeamSlot = 0;
    pcShip->m_iOtherTeamSlot = 3;
    pcShip->m_sState.SetPos(fX, fY, fZ);
    pcShip->m_bUnk2e4 = false;
    pcShip->Fn49eea0(g_pGame->GetSelf()->m_pTeam);
    pcShip->SetName(pcName, 1);
    g_pGame->ChangeObjectVessel((CGameObj*)pcShip, pcVessel, "AOAObjects.odb");
    g_pGame->Update4a7b40(1);
    return pcShip;
}

// FUNCTION: 0x4859f0 ?Reset@CPracticeDrones@@QAEXXZ
void CPracticeDrones::Reset()
{
    for (unsigned int i = 0; i < m_cDrones.GetCount(); i++)
    {
        if (g_pGame && m_cDrones[i].m_pcShip)
            g_pGame->RemoveObject(m_cDrones[i].m_pcShip);
    }
    m_cDrones.Empty();
    SDrone sDrone;
    sDrone.m_pcShip = AddShip("Ghost", "eagle", 0, 0, -1500.0f, 92);
    sDrone.m_dwUnkb8 = 0;
    sDrone.m_dwUnkbc = 0;
    sDrone.m_iMode = 0;
    sDrone.m_bUnkc0 = false;
    sDrone.m_bActive = true;
    sDrone.m_cPilot.SetUnk04(0);
    sDrone.m_cPilot.SetTarget(g_pGame->GetSelf());
    sDrone.m_cPilot.SetOffset(-1200.0f, 0, -1200.0f);
    sDrone.m_cPilot.SetActive(false, NULL);
    m_cDrones.Add(sDrone);
    sDrone.m_pcShip = AddShip("Phantom", "eagle", 0, 0, -3000.0f, 92);
    sDrone.m_dwUnkb8 = 0;
    sDrone.m_dwUnkbc = 0;
    sDrone.m_iMode = 0;
    sDrone.m_bUnkc0 = false;
    sDrone.m_bActive = true;
    sDrone.m_cPilot.SetUnk04(0);
    sDrone.m_cPilot.SetTarget(g_pGame->GetSelf());
    sDrone.m_cPilot.SetOffset(1200.0f, 0, -1200.0f);
    sDrone.m_cPilot.SetActive(false, NULL);
    m_cDrones.Add(sDrone);
    sDrone.m_pcShip = AddShip("Wraith", "eagle", 0, 0, -4500.0f, 92);
    sDrone.m_dwUnkb8 = 0;
    sDrone.m_dwUnkbc = 0;
    sDrone.m_iMode = 0;
    sDrone.m_bUnkc0 = false;
    sDrone.m_bActive = true;
    sDrone.m_cPilot.SetUnk04(0);
    sDrone.m_cPilot.SetTarget(g_pGame->GetSelf());
    sDrone.m_cPilot.SetOffset(0, 0, -2400.0f);
    sDrone.m_cPilot.SetActive(false, NULL);
    m_cDrones.Add(sDrone);
}

// FUNCTION: 0x485c60 ?OnEvent7@CPracticeDrones@@UAEXPAVCGameShip@@@Z
void CPracticeDrones::OnEvent7(CGameShip* pcShip)
{
    unsigned int i;
    for (i = 0; i < m_cDrones.m_uCount; i++)
    {
        if (pcShip == m_cDrones[i].m_pcShip)
        {
            m_cDrones[i].m_pcShip = NULL;
            m_cDrones[i].m_dwUnkbc = 0;
            m_cDrones[i].m_dwUnkb8 = 0;
            m_cDrones[i].m_bActive = false;
            m_cDrones[i].m_cPilot.SetActive(false, m_cDrones[i].m_pcShip);
            if (g_pGame->GetScripts()->FindParams(m_cDrones[i].m_pcShip))
                g_pGame->GetScripts()->RemoveObject(m_cDrones[i].m_pcShip);
        }
    }
    for (i = 0; i < m_cShips.m_uCount; i++)
    {
        if (pcShip == m_cShips[i])
        {
            if (g_pGame->GetScripts()->FindParams(m_cShips[i]))
                g_pGame->GetScripts()->RemoveObject(m_cShips[i]);
            m_cShips.Remove(i, i);
        }
    }
    if (pcShip == g_pGame->GetSelf())
    {
        ShowSceneMessage("Reseting your team to safe zone");
        Reset();
    }
}

// Compiled from the headers.
// FUNCTION: 0x4859c0 ??1SDrone@CPracticeDrones@@QAE@XZ
// FUNCTION: 0x485e10 ??1?$CVarArray@USDrone@CPracticeDrones@@@@QAE@XZ
// FUNCTION: 0x485e60 ?Remove@?$CVarArray@USDrone@CPracticeDrones@@@@QAEXJJ@Z
// FUNCTION: 0x4861a0 ?Add@?$CVarArray@USDrone@CPracticeDrones@@@@QAEIIPBUSDrone@CPracticeDrones@@@Z
// FUNCTION: 0x486580 ??0SDrone@CPracticeDrones@@QAE@XZ
// FUNCTION: 0x486590 ??4CAutoPilot@@QAEAAV0@ABV0@@Z
