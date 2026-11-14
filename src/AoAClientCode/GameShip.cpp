// CGameShip, a ship in the game's tables. The obj sits between AoA_DispMgr.cpp
// and AoA_Notify.cpp; no __FILE__ survives, so the name is a placeholder.
#include "StdAfx.h"
#include "AoAScene.h"
#include "AoAGame.h"

// FUNCTION: 0x49eda0
void CGameShip::SetWindowMode(int iMode)
{
    m_iWindowMode = iMode;
    int iSlot;
    switch (iMode)
    {
    case 1: iSlot = 0; break;
    case 2: iSlot = 1; break;
    case 3: iSlot = 2; break;
    case 4: iSlot = 3; break;
    case 5: iSlot = 4; break;
    default: iSlot = 5; break;
    }
    m_iWindowSlot = iSlot;
}
