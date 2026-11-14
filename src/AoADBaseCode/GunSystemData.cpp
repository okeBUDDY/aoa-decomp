// The gun system (original Z:\Src\AoADBaseCode\GunSystemData.cpp, linked
// right after AoA_ShipSystem.cpp). Only the smallest methods so far.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/Timer.hpp"
#include "GunSystemData.hpp"

extern CTimer* g_pTimer;            // 0x5e350c

// FUNCTION: 0x4dbbc0
bool CGunShipSystem::IsGunSystem()
{
    return true;
}

// FUNCTION: 0x4dc0b0
void CGunShipSystem::SetUnkFC(DWORD dw)
{
    m_dwUnkFC = dw;
}

// FUNCTION: 0x4dc330
// Enabled, and either charged or past its reload (within 500 ticks).
bool CGunShipSystem::IsReady()
{
    if (!m_bEnabled)
        return false;
    if (GetF84() < GetF70())
    {
        int iLeft = m_dwReadyAt - g_pTimer->m_dwNow;
        if (iLeft > 500 || iLeft < 0)
            return false;
    }
    return true;
}

// FUNCTION: 0x4dc370
bool CGunShipSystem::GetFlagD4()
{
    return m_bD4;
}

// FUNCTION: 0x4dc380
void CGunShipSystem::SetFlagD4(bool b)
{
    if (b)
        m_bD5 = b;
    m_bD4 = b;
}
