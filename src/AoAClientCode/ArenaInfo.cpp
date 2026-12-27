// The arena's target windows (CArenaInfo). The obj sits between AoA_Notify.cpp
// and AoA_World.cpp; no __FILE__ survives, so the name is a placeholder.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAScene.h"
#include "AoAGame.h"
#include "GfxObj.hpp"
#include "TargetWindow.hpp"
#include "PlayerLoginInfo.hpp"
#include "Timer.hpp"
#include "AoA_DispMgr.hpp"

extern CTimer* g_pcTime;                // 0x5e350c

// FUNCTION: AOA_2_8_0 0x4a1fc0
CArenaInfo::CArenaInfo(BYTE ucWindows)
    : m_cWindows(true)
{
    int i;
    m_ucEntries = ucWindows;
    m_dwTableShip = 0;
    m_iSizeX = 0;
    m_iSizeY = 2000000;
    m_pdwWindowTarget = new DWORD[m_ucEntries];
    m_pfWindowLock = new float[m_ucEntries];
    m_pbWindowFlag = new BYTE[m_ucEntries];
    m_cWindows.SetSize(m_ucEntries);
    for (i = 0; i < m_ucEntries; i++)
    {
        m_pdwWindowTarget[i] = 0;
        m_pfWindowLock[i] = 0;
        m_pbWindowFlag[i] = 0;
        CTargetWindow* pcWindow = new CTargetWindow;
        m_cWindows[i] = pcWindow;
        pcWindow->m_iChannel = i;
        pcWindow->m_cFilters.AddNode()->m_pcItem->AddType(0xc, 0xffff);
    }
    m_pdwModeTarget = new DWORD[11];
    for (i = 0; i < 11; i++)
        m_pdwModeTarget[i] = 0;
    m_cWindow = 1;
    m_ucUnk24 = 0;
    for (i = 0; i < 41; i++)
        m_adwUnk28[i] = 0;
    m_fLockScale = 100.0f;
    m_fEcmShiftLockDegrade = 3.0f;
    m_fMissileLockAccel = 4.0f;
    m_fLockAccumPerSecond = 4.0f;
}

// FUNCTION: AOA_2_8_0 0x4a2290
CArenaInfo::~CArenaInfo()
{
    for (unsigned int i = 0; i < m_cWindows.GetCount(); i++)
        delete m_cWindows[i];
    delete m_pdwWindowTarget;
    delete m_pfWindowLock;
    delete m_pdwModeTarget;
    delete m_pbWindowFlag;
}

// FUNCTION: AOA_2_8_0 0x4a2350
// ?FindWindowA@CArenaInfo@@QAEEK@Z
BYTE CArenaInfo::FindWindow(DWORD dwNetId)
{
    for (BYTE i = 0; i < m_ucEntries; i++)
        if (m_pdwWindowTarget[i] == dwNetId)
            return i;
    return 0xff;
}

// FUNCTION: AOA_2_8_0 0x4a2390
// ?GetEntry@CArenaInfo@@QAEPAVCGameShip@@E@Z
CGameShip* CArenaInfo::GetEntry(BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    return g_pcWorld->FindShipByNetId(m_pdwWindowTarget[ucIndex]);
}

// FUNCTION: AOA_2_8_0 0x4a2510
// ?GetFocusShip@CArenaInfo@@QAEPAVCGameShip@@XZ
CGameShip* CArenaInfo::GetFocusShip()
{
    if ((BYTE)m_cWindow <= m_ucEntries && m_pdwWindowTarget[(BYTE)m_cWindow] != 0)
    {
        CGameShip* pcShip = g_pcWorld->FindShipByNetId(m_pdwWindowTarget[(BYTE)m_cWindow]);
        return IsTargetable(pcShip, 0) ? pcShip : NULL;
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4a2670
float CArenaInfo::GetPercentLock(BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    return m_pfWindowLock[ucIndex] * 100.0f / m_fLockScale;
}

// FUNCTION: AOA_2_8_0 0x4a26d0
void CArenaInfo::MakeTarget(int iMode, BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    DWORD dwNetId = m_pdwWindowTarget[ucIndex];
    CGameShip* pcShip = g_pcWorld->FindShipByNetId(dwNetId);
    if (!pcShip)
    {
        g_cLog.Printf("WARNING ::MakeTarget Could not find [0x%08X]", dwNetId);
        return;
    }
    m_pdwModeTarget[iMode] = dwNetId;
    CGameNet* pNet = g_pcWorld->GetSelf()->m_pNet;
    if (pNet && pNet->m_psFire)
        pNet->m_psFire->m_adwNext[UPDATE_TARGETS] = 0;
    pcShip->SetWindowMode(iMode);
    pcShip->m_bUnk304 = false;
}

// FUNCTION: AOA_2_8_0 0x4a2890
// ?TargetNearest@CArenaInfo@@QAEXH@Z
void CArenaInfo::TargetNearest(int iMode)
{
    CGameShip* pcCurrent = g_pcWorld->FindShipByNetId(m_pdwWindowTarget[(BYTE)m_cWindow]);
    if (!pcCurrent && !iMode)
        return;
    int iFind = !iMode ? pcCurrent->m_iWindowMode : iMode;

    float fBest = 2.25e12f;
    CGameShip* pcBest = NULL;
    float fX = g_pcWorld->GetSelf()->m_sState.m_vPos.x;
    float fY = g_pcWorld->GetSelf()->m_sState.m_vPos.y;
    float fZ = g_pcWorld->GetSelf()->m_sState.m_vPos.z;
    unsigned int i;
    for (i = 1; i < g_pcWorld->m_ucGameType; i++)
    {
        CGameShip* pcShip = &g_pcWorld->m_acSelf[i];
        if (IsTargetable(pcShip, iFind))
        {
            float fDist = (pcShip->m_sState.m_vPos.x - fX) * (pcShip->m_sState.m_vPos.x - fX) +
                          (pcShip->m_sState.m_vPos.y - fY) * (pcShip->m_sState.m_vPos.y - fY) +
                          (pcShip->m_sState.m_vPos.z - fZ) * (pcShip->m_sState.m_vPos.z - fZ);
            if (fDist < fBest)
            {
                fBest = fDist;
                pcBest = pcShip;
            }
        }
    }
    for (i = 0; i < g_pcWorld->m_usLimit; i++)
    {
        CGameShip* pcShip = g_pcWorld->GetShip(i);
        if (IsTargetable(pcShip, iFind))
        {
            float fDist = (pcShip->m_sState.m_vPos.x - fX) * (pcShip->m_sState.m_vPos.x - fX) +
                          (pcShip->m_sState.m_vPos.y - fY) * (pcShip->m_sState.m_vPos.y - fY) +
                          (pcShip->m_sState.m_vPos.z - fZ) * (pcShip->m_sState.m_vPos.z - fZ);
            if (fDist < fBest)
            {
                fBest = fDist;
                pcBest = pcShip;
            }
        }
    }
    if (pcBest)
        SetWindowShip(m_cWindow, iFind, pcBest->m_dwNetId);
}

// FUNCTION: AOA_2_8_0 0x4a2b50
void CArenaInfo::UpdateLocks()
{
    float fNow = (float)g_pcTime->m_dwNow;
    float fTime = (fNow - m_fLastUpdate) / 1000.0f;
    m_fLastUpdate = fNow;
    if (!g_pcWorld->GetSelf()->m_pcSystems)
        return;
    for (int i = 0; i < m_ucEntries; i++)
    {
        CGameShip* pcShip = g_pcWorld->FindShipByNetId(m_pdwWindowTarget[i]);
        if (pcShip)
        {
            if (!m_pbWindowFlag[i])
            {
                signed char cShift = (signed char)pcShip->m_fUnk21c;
                float fDrag = cShift < 0 ? (float)-cShift : 0.0f;
                fDrag *= 0.25f;
                if (pcShip->m_bUnk1ed)
                    m_pfWindowLock[i] += m_fMissileLockAccel * (m_fLockAccumPerSecond / (fDrag + 1.0f) * fTime);
                else
                    m_pfWindowLock[i] += m_fLockAccumPerSecond / (fDrag + 1.0f) * fTime;
                if (m_pfWindowLock[i] > m_fEWBaseLockOnLevel ||
                    (signed char)pcShip->m_fUnk21c * m_fEcmShiftLockDegrade + m_fLockScale == m_pfWindowLock[i])
                    m_pbWindowFlag[i] = 1;
            }
            else
                m_pfWindowLock[i] = (signed char)pcShip->m_fUnk21c * m_fEcmShiftLockDegrade + m_fLockScale;
            if (m_pfWindowLock[i] > m_fLockScale)
                m_pfWindowLock[i] = m_fLockScale;
        }
        else
            m_pfWindowLock[i] = 0;
    }
}

// FUNCTION: AOA_2_8_0 0x4a2de0
CGameShip* CArenaInfo::TargetNextTableShip()
{
    if (g_pcWorld->m_cTableShips.m_uCount == 0)
        return NULL;
    if (++m_dwTableShip >= g_pcWorld->m_cTableShips.m_uCount)
        m_dwTableShip = 0;
    CGameShip* pcShip = g_pcWorld->GetTableShip(m_dwTableShip);
    m_pdwWindowTarget[(BYTE)m_cWindow] = pcShip->m_dwNetId;
    m_cWindows[(BYTE)m_cWindow]->SetSystems(pcShip->m_pcSystems);
    return pcShip;
}

// FUNCTION: AOA_2_8_0 0x4a2e70
void CArenaInfo::ResetEntry(bool bNext, int iMode, BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    SetWindowShip(ucIndex, iMode, bNext ? FindTarget(iMode) : FindPrevTarget(iMode));
}

// FUNCTION: AOA_2_8_0 0x4a2ef0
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

// limits a slot or group number (placeholder name)
static inline void ClampByte(BYTE& rucValue, int iMax)
{
    if (rucValue >= iMax)
        rucValue = iMax;
}

// FUNCTION: AOA_2_8_0 0x4a2f30
void CArenaInfo::SetSlotTarget(BYTE ucSlot, BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    ClampByte(ucSlot, 10);
    ClampByte(m_ucUnk24, 4);
    m_adwUnk28[(m_ucUnk24 + 1) * (ucSlot + 1)] = m_pdwWindowTarget[ucIndex];
}

// FUNCTION: AOA_2_8_0 0x4a2fb0
void CArenaInfo::RecallSlotTarget(BYTE ucSlot, BYTE ucWindow)
{
    BYTE ucIndex = ucWindow;
    if ((BYTE)m_cWindow >= m_ucEntries)
        m_cWindow = m_ucEntries - 1;
    if (ucWindow == 0xff)
        ucIndex = m_cWindow;
    if (ucIndex >= m_ucEntries)
        ucIndex = m_ucEntries - 1;
    ClampByte(ucSlot, 10);
    ClampByte(m_ucUnk24, 4);
    DWORD* pdwTarget = &m_adwUnk28[(m_ucUnk24 + 1) * (ucSlot + 1)];
    if (g_pcWorld->FindShipByNetId(*pdwTarget))
        SetWindowShip(ucIndex, 0, *pdwTarget);
    else
        *pdwTarget = 0;
}

// FUNCTION: AOA_2_8_0 0x4a3190
bool CArenaInfo::HasShip(DWORD dwNetId)
{
    for (int i = 0; i < m_ucEntries; i++)
        if (m_pdwWindowTarget[i] == dwNetId)
            return true;
    return false;
}

// FUNCTION: AOA_2_8_0 0x4a31c0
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
        m_pfWindowLock[ucIndex] = m_fLockScale * (fPercent / 100.0f);
    else
        g_cLog.Printf("WARNING: CAOATarget::SetPercentLock improper LockPercent [%f]", fPercent);
}

// FUNCTION: AOA_2_8_0 0x4a3260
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

// FUNCTION: AOA_2_8_0 0x4a32d0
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

// FUNCTION: AOA_2_8_0 0x4a3340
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
    g_pcWorld->m_pParams->GetValue("FULLLOCKONLEVEL", &m_fLockScale);
    g_pcWorld->m_pParams->GetValue("ECMSHIFTLOCKDEGRADEFACTOR", &m_fEcmShiftLockDegrade);
    g_pcWorld->m_pParams->GetValue("MISSILELOCKACCELFACTOR", &m_fMissileLockAccel);
    g_pcWorld->m_pParams->GetValue("LOCKACCUMPERSECOND", &m_fLockAccumPerSecond);
    g_pcWorld->m_pParams->GetValue("EWBaseLockOnLevel", &m_fEWBaseLockOnLevel);
}

// FUNCTION: AOA_2_8_0 0x4a3430
// ?IsTargetable@CArenaInfo@@QAE_NPAVCGameShip@@H@Z
bool CArenaInfo::IsTargetable(CGameShip* pcShip, int iWindowMode)
{
    if (pcShip)
    {
        if (pcShip->Unknown3())
        {
            if (pcShip->m_pLabel && pcShip->m_pLabel->m_fDist > 5000000.0f)
                return false;
        }
        else if (pcShip->m_pLabel && pcShip->m_pLabel->m_fDist > 2000000.0f)
            return false;
        if (pcShip != g_pcWorld->GetSelf() && pcShip->m_bUnk223 && pcShip->m_bUnk2d5 &&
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

// FUNCTION: AOA_2_8_0 0x4a3500
void CArenaInfo::SetContext(BYTE ucContext)
{
    if (ucContext > 3)
        g_cLog.Printf("WARNING CAOATarget::SetContext tried to set context[%s]", ucContext);
    else
        m_ucUnk24 = ucContext;
}

// FUNCTION: AOA_2_8_0 0x4a3530
void CArenaInfo::SetWindowTarget(BYTE ucWindow, DWORD dwNetId)
{
    if (m_pdwWindowTarget[ucWindow] != dwNetId)
    {
        m_pdwWindowTarget[ucWindow] = dwNetId;
        CGameShip* pcShip = g_pcWorld->FindShipByNetId(dwNetId);
        m_cWindows[ucWindow]->SetSystems(pcShip ? pcShip->m_pcSystems : NULL);
    }
}

// FUNCTION: AOA_2_8_0 0x4a36a0
void CArenaInfo::SetWindowShip(BYTE ucWindow, int iMode, DWORD dwNetId)
{
    DWORD dwOld = m_pdwWindowTarget[ucWindow];
    if (dwOld != dwNetId)
    {
        m_pdwWindowTarget[ucWindow] = dwNetId;
        CGameShip* pcShip = g_pcWorld->FindShipByNetId(dwNetId);
        if (pcShip)
        {
            m_pdwModeTarget[pcShip->m_iWindowMode] = dwNetId;
            m_cWindows[ucWindow]->SetSystems(pcShip->m_pcSystems);
        }
        else
            m_cWindows[ucWindow]->SetSystems(NULL);
        if (dwOld != m_pdwWindowTarget[ucWindow])
        {
            m_pfWindowLock[ucWindow] = 0;
            m_pbWindowFlag[ucWindow] = 0;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4a3850
// ?FindTarget@CArenaInfo@@QAEKH@Z
DWORD CArenaInfo::FindTarget(int iMode)
{
    unsigned int i;
    if (!m_pdwModeTarget[iMode])
    {
        for (i = 1; i < g_pcWorld->m_ucGameType; i++)
            if (IsTargetable(&g_pcWorld->m_acSelf[i], iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->m_acSelf[i].m_dwNetId;
                return g_pcWorld->m_acSelf[i].m_dwNetId;
            }
        for (i = 0; i < g_pcWorld->m_usLimit; i++)
            if (IsTargetable(g_pcWorld->GetShip(i), iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->GetShip(i)->m_dwNetId;
                return g_pcWorld->GetShip(i)->m_dwNetId;
            }
    }
    else if (m_pdwModeTarget[iMode] & NETID_SELF)
    {
        for (i = (m_pdwModeTarget[iMode] & 0xff) + 1; i < g_pcWorld->m_ucGameType; i++)
            if (IsTargetable(&g_pcWorld->m_acSelf[i], iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->m_acSelf[i].m_dwNetId;
                return g_pcWorld->m_acSelf[i].m_dwNetId;
            }
        for (i = 0; i < g_pcWorld->m_usLimit; i++)
            if (IsTargetable(g_pcWorld->GetShip(i), iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->GetShip(i)->m_dwNetId;
                return g_pcWorld->GetShip(i)->m_dwNetId;
            }
        for (i = 1; i <= (m_pdwModeTarget[iMode] & 0xff); i++)
            if (IsTargetable(&g_pcWorld->m_acSelf[i], iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->m_acSelf[i].m_dwNetId;
                return g_pcWorld->m_acSelf[i].m_dwNetId;
            }
        g_cLog.Printf("None found, returning 0 <1>");
    }
    else
    {
        for (i = (m_pdwModeTarget[iMode] & 0xffff) + 1; i < g_pcWorld->m_usLimit; i++)
            if (IsTargetable(g_pcWorld->GetShip(i), iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->GetShip(i)->m_dwNetId;
                return g_pcWorld->GetShip(i)->m_dwNetId;
            }
        for (i = 1; i < g_pcWorld->m_ucGameType; i++)
            if (IsTargetable(&g_pcWorld->m_acSelf[i], iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->m_acSelf[i].m_dwNetId;
                return g_pcWorld->m_acSelf[i].m_dwNetId;
            }
        for (i = 0; i <= (m_pdwModeTarget[iMode] & 0xffff); i++)
            if (IsTargetable(g_pcWorld->GetShip(i), iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->GetShip(i)->m_dwNetId;
                return g_pcWorld->GetShip(i)->m_dwNetId;
            }
        g_cLog.Printf("None found, returning 0 <2>");
    }
    return 0;
}

// FUNCTION: AOA_2_8_0 0x4a3c40
// ?FindPrevTarget@CArenaInfo@@QAEKH@Z
DWORD CArenaInfo::FindPrevTarget(int iMode)
{
    unsigned int i;
    if (!m_pdwModeTarget[iMode])
    {
        for (i = g_pcWorld->m_ucGameType - 1; i > 0; i--)
            if (IsTargetable(&g_pcWorld->m_acSelf[i], iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->m_acSelf[i].m_dwNetId;
                return g_pcWorld->m_acSelf[i].m_dwNetId;
            }
        for (i = g_pcWorld->m_usLimit - 1; i < g_pcWorld->m_usLimit; i--)
            if (IsTargetable(g_pcWorld->GetShip(i), iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->GetShip(i)->m_dwNetId;
                return g_pcWorld->GetShip(i)->m_dwNetId;
            }
    }
    else if (m_pdwModeTarget[iMode] & NETID_SELF)
    {
        for (i = (m_pdwModeTarget[iMode] & 0xff) - 1; i > 0; i--)
            if (IsTargetable(&g_pcWorld->m_acSelf[i], iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->m_acSelf[i].m_dwNetId;
                return g_pcWorld->m_acSelf[i].m_dwNetId;
            }
        for (i = g_pcWorld->m_usLimit - 1; i < g_pcWorld->m_usLimit; i--)
            if (IsTargetable(g_pcWorld->GetShip(i), iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->GetShip(i)->m_dwNetId;
                return g_pcWorld->GetShip(i)->m_dwNetId;
            }
        for (i = g_pcWorld->m_ucGameType - 1; i >= (m_pdwModeTarget[iMode] & 0xff); i--)
            if (IsTargetable(&g_pcWorld->m_acSelf[i], iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->m_acSelf[i].m_dwNetId;
                return g_pcWorld->m_acSelf[i].m_dwNetId;
            }
        return 0;
    }
    else
    {
        i = m_pdwModeTarget[iMode] & 0xffff;
        if (i)
        {
            for (i--; i < g_pcWorld->m_usLimit; i--)
                if (IsTargetable(g_pcWorld->GetShip(i), iMode))
                {
                    m_pdwModeTarget[iMode] = g_pcWorld->GetShip(i)->m_dwNetId;
                    return g_pcWorld->GetShip(i)->m_dwNetId;
                }
        }
        for (i = g_pcWorld->m_ucGameType - 1; i > 0; i--)
            if (IsTargetable(&g_pcWorld->m_acSelf[i], iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->m_acSelf[i].m_dwNetId;
                return g_pcWorld->m_acSelf[i].m_dwNetId;
            }
        for (i = g_pcWorld->m_usLimit - 1; i >= (m_pdwModeTarget[iMode] & 0xffff); i--)
            if (IsTargetable(g_pcWorld->GetShip(i), iMode))
            {
                m_pdwModeTarget[iMode] = g_pcWorld->GetShip(i)->m_dwNetId;
                return g_pcWorld->GetShip(i)->m_dwNetId;
            }
    }
    return 0;
}

// FUNCTION: AOA_2_8_0 0x4a40c0
bool CArenaInfo::IsVisible(CGameShip* pcShip)
{
    if (pcShip && pcShip->m_bUnk223 && pcShip->m_bUnk2d5 && pcShip->m_iUnk1c0 == -1 && !pcShip->m_bChaseTarget &&
        !pcShip->m_bUnk1ee && pcShip->m_pLabel)
    {
        CGfxObj* pcLabel = pcShip->m_pLabel;
        DWORD dwDistance = (DWORD)pcLabel->m_fDist;
        bool bMarked = pcShip->m_iWindowMode && g_cDispMgr.m_cInfos.m_pacList[pcShip->m_iWindowMode].m_bShown;
        bool bNear = dwDistance >= (DWORD)m_iSizeX && dwDistance <= (DWORD)m_iSizeY;
        if (bNear)
        {
            if (pcShip->m_iUnk1d8 == 1 || pcShip->m_bUnk1f0)
            {
                bNear = pcLabel->m_fEdgeDist < 41000.0f;
                bNear |= pcLabel->m_fTimeToMeet >= 0.0f && pcLabel->m_fTimeToMeet < 30.0f;
            }
            if (!bMarked && pcShip->m_iUnk1d8 == 8)
            {
                bNear = pcLabel->m_fEdgeDist < 81000.0f;
                bNear |= pcLabel->m_fTimeToMeet >= 0.0f && pcLabel->m_fTimeToMeet < 30.0f;
                bMarked = bNear;
            }
        }
        return bMarked && bNear;
    }
    return false;
}

// Compiled from the headers.
// SYNTHETIC: AOA_2_8_0 0x4a4240
// ??_G?$CLinkIDNode@VCSystemFilter@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59d3e4
// class CLinkIDNode<CSystemFilter, unsigned int>
// FUNCTION: AOA_2_8_0 0x4a4370
// ??1CSystemFilter@@QAE@XZ
