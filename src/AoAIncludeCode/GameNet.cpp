// CGameNet, the network side of a peer (0x4c2350-0x4c2518; the original's file
// and names are unknown).
#include "../AoAClientCode/StdAfx.h"
#include "../AoAClientCode/AoAGame.h"
#include "../UtilCode/Timer.hpp"

extern CTimer* g_pTimer;            // 0x5e350c

// FUNCTION: 0x4c2350 ??0CGameNet@@QAE@XZ
CGameNet::CGameNet()
{
    m_psFire = NULL;
    m_dwLastHeard = 0;
    Reset();
}

// FUNCTION: 0x4c23c0 ??1CGameNet@@QAE@XZ
CGameNet::~CGameNet()
{
    if (m_psFire)
    {
        delete m_psFire;
        m_psFire = NULL;
    }
}

// FUNCTION: 0x4c23f0 ?Reset@CGameNet@@QAEXXZ
void CGameNet::Reset()
{
    m_cServer.m_cAddr.sin_family = AF_INET;
    m_cServer.m_cAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    m_cPings.Reset();
    Touch();
    m_dwUnk5a8 = 0;
    m_dwLastHeard = 0;
}

// FUNCTION: 0x4c2440 ?StartFire@CGameNet@@QAEXK@Z
void CGameNet::StartFire(DWORD dwArg)
{
    if (!m_psFire)
        m_psFire = new SNetFireState;
    m_psFire->m_pdwIntervals = (DWORD*)dwArg;
}

// FUNCTION: 0x4c24e0 ?SetTimeout@CGameNet@@QAEXK@Z
void CGameNet::SetTimeout(DWORD dwTime)
{
    if (dwTime > m_dwLastHeard)
        m_dwLastHeard = dwTime;
}

// FUNCTION: 0x4c2500 ?Touch@CGameNet@@QAEXXZ
void CGameNet::Touch()
{
    SetTimeout(g_pTimer->m_dwNow);
}
