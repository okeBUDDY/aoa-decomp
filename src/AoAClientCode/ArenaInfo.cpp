// The arena's target windows (CArenaInfo). The obj sits between AoA_Notify.cpp
// and AoA_World.cpp; no __FILE__ survives, so the name is a placeholder.
#include "StdAfx.h"
#include "AoAScene.h"
#include "AoAGame.h"

// FUNCTION: 0x4a2ef0
void CArenaInfo::StepWindow(bool bForward)
{
    if (bForward)
    {
        if ((BYTE)++m_cWindow >= m_ucEntries)
            m_cWindow = 0;
    }
    else
    {
        if (m_cWindow-- == 0)
            m_cWindow = m_ucEntries - 1;
    }
}

// FUNCTION: 0x4a3530
void CArenaInfo::SetWindowTarget(BYTE ucWindow, DWORD dwNetId)
{
    if (m_pdwWindowTarget[ucWindow] != dwNetId)
    {
        m_pdwWindowTarget[ucWindow] = dwNetId;
        CGameShip* pcShip = g_pGame->FindShipByNetId(dwNetId);
        m_ppWindows[ucWindow]->SetSystems(pcShip ? pcShip->m_pcSystems : NULL);
    }
}
