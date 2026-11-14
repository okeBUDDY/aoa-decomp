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

// FUNCTION: 0x4a31c0
void CArenaInfo::SetPercentLock(float fPercent, BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    if (fPercent <= 100.0f && fPercent >= 0.0f)
        m_pfWindowLock[ucIndex] = m_fLockScale * (fPercent * 0.01f);
    else
        g_cLog.Printf("WARNING: CAOATarget::SetPercentLock improper LockPercent [%f]", fPercent);
}

// FUNCTION: 0x4a3260
void CArenaInfo::SetWindowFlag(char cOn, BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    if (!cOn)
        m_pfWindowLock[ucIndex] = 0;
    m_pbWindowFlag[ucIndex] = cOn;
}

// FUNCTION: 0x4a2f30
// near-miss: 20 bytes, the original keeps the index in ebx and loads the
// window index before ucSlot; operand order and temporaries did not help
void CArenaInfo::SetSlotTarget(BYTE ucSlot, BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    if (ucSlot >= 10)
        ucSlot = 10;
    if (m_ucUnk24 >= 4)
        m_ucUnk24 = 4;
    m_adwUnk28[(ucSlot + 1) * (m_ucUnk24 + 1)] = m_pdwWindowTarget[ucIndex];
}

// FUNCTION: 0x4a32d0
void CArenaInfo::SetTarget(CGameShip* pcShip, BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    if (!pcShip)
    {
        g_cLog.Printf("CAOATarget::SetTarget pcObj null");
        return;
    }
    SetWindowShip(ucIndex, pcShip->m_iWindowMode, pcShip->m_dwNetId);
}

// FUNCTION: 0x4a3340
void CArenaInfo::ResetWindows()
{
    for (int i = 0; i < m_ucEntries; i++)
    {
        DWORD dwNetId = FindTarget(4);
        if (dwNetId)
            SetWindowShip(i, 4, dwNetId);
        else if ((dwNetId = FindTarget(3)) != 0)
            SetWindowShip(i, 3, dwNetId);
        else
            SetWindowShip(i, 0, FindTarget(0));
    }
    g_pGame->m_pParams->GetValue("FULLLOCKONLEVEL", &m_fLockScale);
    g_pGame->m_pParams->GetValue("ECMSHIFTLOCKDEGRADEFACTOR", &m_fEcmShiftLockDegrade);
    g_pGame->m_pParams->GetValue("MISSILELOCKACCELFACTOR", &m_fMissileLockAccel);
    g_pGame->m_pParams->GetValue("LOCKACCUMPERSECOND", &m_fLockAccumPerSecond);
    g_pGame->m_pParams->GetValue("EWBaseLockOnLevel", &m_fEWBaseLockOnLevel);
}

// FUNCTION: 0x4a3430 ?IsTargetable@CArenaInfo@@QAE_NPAVCGameShip@@H@Z
bool CArenaInfo::IsTargetable(CGameShip* pcShip, int iWindowMode)
{
    if (pcShip)
    {
        if (pcShip->Unknown3())
        {
            if (pcShip->m_pLabel && pcShip->m_pLabel->m_fUnk168 > 5000000.0f)
                return false;
        }
        else if (pcShip->m_pLabel && pcShip->m_pLabel->m_fUnk168 > 2000000.0f)
            return false;
        if (pcShip != g_pGame->GetSelf() && pcShip->m_bUnk223 && pcShip->m_bUnk2d5 &&
            !pcShip->m_bChaseTarget && !pcShip->m_bUnk185)
        {
            if (iWindowMode != pcShip->m_iWindowMode)
            {
                if (iWindowMode)
                    return false;
            }
            else if (iWindowMode && pcShip->m_iUnk1d8 == 1)
                return false;
            if (!pcShip->m_bUnk1ed || !iWindowMode)
                return true;
        }
    }
    return false;
}
