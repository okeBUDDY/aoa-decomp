// The gun system (original Z:\Src\AoADBaseCode\GunSystemData.cpp, linked
// right after AoA_ShipSystem.cpp). Only the smallest methods so far.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/Timer.hpp"
#include "GunSystemData.hpp"

extern CTimer* g_pTimer;            // 0x5e350c
DWORD g_dwGunsOn;                   // 0x5e4284 gun groups switched on for every gun system

// FUNCTION: 0x4dbbc0
bool CGunShipSystem::IsGunSystem()
{
    return true;
}

// FUNCTION: 0x4dbc10
// A value that grows with the gun's grade, 250 to 850 (placeholder name).
int CGunShipSystem::GetGradeValue()
{
    switch (m_iGrade)
    {
    case 1:  return 250;
    case 2:  return 280;
    case 3:  return 310;
    case 4:  return 360;
    case 5:  return 410;
    case 6:  return 460;
    case 7:  return 550;
    case 8:  return 650;
    case 9:  return 750;
    case 10: return 850;
    }
    return 1;
}

// FUNCTION: 0x4dc0b0
void CGunShipSystem::SetRate(float fRate)
{
    m_fRate = fRate;
}

// FUNCTION: 0x4dcf80
void CGunShipSystem::CopyFrom(CShipSystem* pcSrc, bool bAll)
{
    CShipSystem::CopyFrom(pcSrc, bAll);
    CShipSystem& cSys = *pcSrc;
#line 464
    AOA_ASSERT(cSys.IsGunSystem());
    CGunShipSystem& cGuns = (CGunShipSystem&)cSys;
    m_dwOnGuns = cGuns.m_dwOnGuns;
    m_dwGunMask = cGuns.m_dwGunMask;
    m_v144 = cGuns.m_v144;
    m_v150 = cGuns.m_v150;
    m_iGrade = cGuns.m_iGrade;
    m_dw160 = cGuns.m_dw160;
    m_cStr128 = cGuns.m_cStr128;
    m_cStr134 = cGuns.m_cStr134;
}

// FUNCTION: 0x4dc0c0
void CGunShipSystem::Drain(float fTime, float* pfUsed, float* pfOut)
{
    float fCool = fTime * 1000.0f;
    if (fCool <= 1000.0f)
    {
        if (m_dw160 == 0x11)
            m_sHeat = 0;
        else
        {
            if (m_sHeat > m_sHeatHigh)
                fCool *= 1.0f / 3.0f;
            if (m_b98)
                fCool *= 0.5f;
            float fSeconds = m_fLevel / m_fMax * fCool * 0.001f;
            m_sHeat -= (short)(fSeconds * m_sCooling);
            if (m_sHeat < 0)
                m_sHeat = 0;
        }
    }
    *pfOut = m_f7c / m_f70 * m_f74 * fTime;
    fTime *= m_f80;
    *pfUsed = fTime;
    m_f90 = *pfOut - fTime;
    if (m_f90 + m_f84 > m_f70)
        m_f90 = m_f70 - m_f84;
    if (*pfUsed > m_f90)
        m_f8c = m_f90;
    else
        m_f8c = *pfUsed;
}

// FUNCTION: 0x4dc1e0
void CGunShipSystem::Tick(float fTime)
{
    if (m_iF4 != 0)
    {
        if (m_bEnabled)
        {
            if (fTime > 0.0f && m_f84 + m_f8c < m_f70)
            {
                float fRate = (m_f74 / m_f70) * (m_f8c / (fTime * m_f74));
                if (fRate != 0.0f)
                    m_fRate = fRate;
            }
            if (CheckCharged())
            {
                DWORD dwNow = g_pTimer->m_dwNow;
                if (m_fMissing > 0.0f)
                {
                    m_dwRefireTime = dwNow - m_dwChargedAt;
                    m_dwReadyAt = m_dwRefireTime + dwNow;
                }
                m_dwChargedAt = dwNow;
            }
            m_fMissing = m_f70 - m_f84;
        }
        CShipSystem::Tick(fTime);
    }
}

// FUNCTION: 0x4dc2c0
void CGunShipSystem::OnShot()
{
    if (m_fRate == 0.0f)
        m_fRate = m_f74 / m_f70;
    if (m_iF4 > 0)
        m_iF4--;
    m_dwLastShot = g_pTimer->m_dwNow - (int)(-1000.0f / m_fRate);
    m_f84 = 0.0f;
    m_sHeat += m_sHeatPerShot;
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

// FUNCTION: 0x4dc3a0
void CGunShipSystem::SetGunState(int iGun, bool bOn)
{
    if (iGun >= 0)
    {
        if (bOn)
            m_dwOnGuns |= 1 << iGun;
        else
            m_dwOnGuns &= ~(1 << iGun);
        SetFlagD4(m_dwOnGuns != 0);
    }
    else
    {
        SetFlagD4(bOn);
    }
}

// FUNCTION: 0x4dc410
// Near miss: the inlined SetGunState keeps an extra copy of the new mask
// (mov esi, ecx) before testing it; the standalone one matches.
void CGunShipSystem::AddGun(int lGroup)
{
#line 328
    AOA_ASSERT(lGroup < 32);
    m_dwGunMask |= 1 << lGroup;
    if (g_dwGunsOn & (1 << lGroup))
        SetGunState(lGroup, true);
}

// FUNCTION: 0x4dc4b0
void CGunShipSystem::RemoveGun(int lGroup)
{
#line 338
    AOA_ASSERT(lGroup < 32);
    m_dwGunMask &= ~(1 << lGroup);
    if (g_dwGunsOn & (1 << lGroup))
        SetGunState(lGroup, false);
}

// FUNCTION: 0x4dc550
void CGunShipSystem::SaveConfig(CDataStream* pcStream)
{
    pcStream->Write((uint32)GUNCONFIGID);
    pcStream->Write((uint32)GUNCONFIGVER);
    pcStream->Write(m_dwGunMask);
}

// FUNCTION: 0x4dc6c0
bool CGunShipSystem::LoadConfig(CDataStream* pcStream)
{
    uint32 uId;
    pcStream->Read(uId);
    if (uId != GUNCONFIGID)
    {
        pcStream->RewindWrite(sizeof(uId));
        return false;
    }
    uint32 uVer;
    pcStream->Read(uVer);
#line 365
    AOA_ASSERT(uVer == GUNCONFIGVER);
    pcStream->Read(m_dwGunMask);
    return true;
}
