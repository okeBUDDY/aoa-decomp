#line 2 "D:\\dv\\aoa\\Src\\AoADBaseCode\\GunSystemData.cpp"
// The gun system (original Z:\Src\AoADBaseCode\GunSystemData.cpp, linked
// right after AoA_ShipSystem.cpp). Only the smallest methods so far.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "Timer.hpp"
#include "GunSystemData.hpp"
#include "Random.hpp"

extern CTimer* g_pcTime;            // 0x5e350c
// GLOBAL: AOA_2_8_0 0x5e4284
DWORD g_dwGunsFiring;                   // which guns are firing, one bit per gun or gun group
DWORD g_adwUnused5[2];                  // 0x5e4288 nothing in the exe refers to it (placeholder name)

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x4dbbc0
// ?IsGunSystem@CGunSystemData@@UAE_NXZ
// FUNCTION: AOA_2_8_0 0x4dbbd0
// ?SetEnabled@CGunSystemData@@UAEX_N@Z
// SYNTHETIC: AOA_2_8_0 0x4dbbf0
// ??_GCGunSystemData@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4dd710
// ??_ECGunSystemData@@WEA@AEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4dba30
// ??0CGunSystemData@@QAE@XZ
CGunSystemData::CGunSystemData()
{
    Reset();
    SetGrade(0);
    m_dwRefireTime = 999999;
    m_fMissing = 0;
    m_dwChargedAt = 0;
    m_dwReadyAt = 0;
    m_bTriggered = false;
    m_bTriggerToSend = false;
    m_dwGunMask = (uint32)-1;
    m_dwOnGuns = 0;
    m_iGrade = 0;
    m_v144.Set(600.0f, 600.0f, 600.0f);
    m_v150.Set(1800.0f, 1800.0f, 1800.0f);
}


// FUNCTION: AOA_2_8_0 0x4dbc10
// ?GetCaliber@CGunSystemData@@QAEHXZ
// A value that grows with the gun's grade, 250 to 850 (placeholder name).
int CGunSystemData::GetCaliber()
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

// FUNCTION: AOA_2_8_0 0x4dbc90
// ?Reset@CGunSystemData@@UAEXXZ
void CGunSystemData::Reset()
{
    CShipSystem::Reset();
    m_dwGunType = ceSystemGun;
    m_dwLastShot = (DWORD)-1;
    m_sHeat = 0;
    m_fSentRate = 0;
    m_dwResetAt = g_pcTime->m_dwNow;
    m_cFireSound.Free();
    m_cStr134.Free();
    m_bTurretFire = false;
    m_dwChargedAt = g_pcTime->m_dwNow;
    m_dwReadyAt = g_pcTime->m_dwNow;
    m_fRate = 0;
}

#include "SoundNames.hpp"

// FUNCTION: AOA_2_8_0 0x4dbd50
// ?SetGrade@CGunSystemData@@QAEXD@Z
void CGunSystemData::SetGrade(char cGrade)
{
    int iGrade = cGrade;
    m_iGrade = iGrade;
    if (iGrade == 0)
        SetEnabled(false);
    if (m_dwGunType != ceSystemTurret)
    {
        if (cGrade <= 6)
            m_dwGunType = ceSystemGun;
        else if (cGrade <= 10)
            m_dwGunType = ceSystemCannon;
    }
    m_fCapacity = g_asGunGrades[iGrade].fCapacity;
    m_fWantedPower = g_asGunGrades[iGrade].fCapacity;
    m_fDrawnPower = 2.0f;
    m_fMaxRate = g_asGunGrades[iGrade].fMaxRate;
    m_sHeatPerShot = g_asGunGrades[iGrade].sHeatPerShot;
    m_sCooling = g_asGunGrades[iGrade].sCooling;
    m_sHeatWarm = g_asGunGrades[iGrade].sHeatWarm;
    m_sHeatHigh = g_asGunGrades[iGrade].sHeatHigh;
    m_us118 = g_asGunGrades[iGrade].us04;
    m_usDamage = g_asGunGrades[iGrade].usDamage;
    m_fDamageScale = g_asGunGrades[iGrade].fDamageScale;
    m_usMuzzleSpeed = g_asGunGrades[iGrade].usMuzzleSpeed;
    m_usShotLife = g_asGunGrades[iGrade].usShotLife;
    CSoundNames cNames;
    cNames.GetNameByIndex(g_asGunGrades[iGrade].cName, &m_cFireSound);

    unsigned int uMax;
    switch (m_dwGunType)
    {
    case ceSystemCannon:
        uMax = (unsigned int)GetCaliber() / 150;
        m_usMuzzleSpeed = 3800;
        m_sHeatPerShot = 175;
        m_sCooling = 130;
        m_sHeatWarm = 800;
        m_sHeatHigh = 1000;
        m_usShotLife = 6700;
        break;
    case ceSystemTurret:
        uMax = (unsigned int)GetCaliber() / 80;
        m_usMuzzleSpeed = 3800;
        m_sHeatPerShot = 175;
        m_sCooling = 130;
        m_sHeatWarm = 800;
        m_sHeatHigh = 1000;
        m_usShotLife = 6700;
        break;
    case ceSystemGun:
        uMax = 2;
        break;
    default:
        uMax = 2;
        break;
    }
    m_fLevel = m_fMax = (float)uMax;
    m_v144.Set(600.0f, 600.0f, 600.0f);
    m_v150.Set(1800.0f, 1800.0f, 1800.0f);
}

// FUNCTION: AOA_2_8_0 0x4dc0b0
// ?SetRate@CGunSystemData@@QAEXM@Z
void CGunSystemData::SetRate(float fRate)
{
    m_fRate = fRate;
}

// FUNCTION: AOA_2_8_0 0x4dc0c0
// ?Drain@CGunSystemData@@UAEXMPAM0@Z
void CGunSystemData::Drain(float fTime, float* pfUsed, float* pfOut)
{
    float fCool = fTime * 1000.0f;
    if (fCool <= 1000.0f)
    {
        if (m_dwGunType == ceSystemTurret)
            m_sHeat = 0;
        else
        {
            if (m_sHeat > m_sHeatHigh)
                fCool *= 1.0f / 3.0f;
            if (m_bInHeatZone)
                fCool *= 0.5f;
            float fSeconds = m_fLevel / m_fMax * fCool / 1000.0f;
            m_sHeat -= (short)(fSeconds * m_sCooling);
            if (m_sHeat < 0)
                m_sHeat = 0;
        }
    }
    *pfOut = m_fWantedPower / m_fCapacity * m_fMaxRate * fTime;
    fTime *= m_fDrawnPower;
    *pfUsed = fTime;
    m_fMaxReceive = *pfOut - fTime;
    if (m_fMaxReceive + m_fEnergy > m_fCapacity)
        m_fMaxReceive = m_fCapacity - m_fEnergy;
    if (*pfUsed > m_fMaxReceive)
        m_fReceived = m_fMaxReceive;
    else
        m_fReceived = *pfUsed;
}

// FUNCTION: AOA_2_8_0 0x4dc1e0
// ?Tick@CGunSystemData@@UAEXM@Z
void CGunSystemData::Tick(float fTime)
{
    if (m_iShotsLeft != 0)
    {
        if (m_bEnabled)
        {
            if (fTime > 0.0f && m_fEnergy + m_fReceived < m_fCapacity)
            {
                float fRate = (m_fMaxRate / m_fCapacity) * (m_fReceived / (fTime * m_fMaxRate));
                if (fRate != 0.0f)
                    m_fRate = fRate;
            }
            if (CheckCharged())
            {
                DWORD dwNow = g_pcTime->m_dwNow;
                if (m_fMissing > 0.0f)
                {
                    m_dwRefireTime = dwNow - m_dwChargedAt;
                    m_dwReadyAt = m_dwRefireTime + dwNow;
                }
                m_dwChargedAt = dwNow;
            }
            m_fMissing = m_fCapacity - m_fEnergy;
        }
        CShipSystem::Tick(fTime);
    }
}

// FUNCTION: AOA_2_8_0 0x4dc2c0
// ?OnShot@CGunSystemData@@QAEXXZ
void CGunSystemData::OnShot()
{
    if (m_fRate == 0.0f)
        m_fRate = m_fMaxRate / m_fCapacity;
    if (m_iShotsLeft > 0)
        m_iShotsLeft--;
    m_dwLastShot = g_pcTime->m_dwNow - (int)(-1000.0f / m_fRate);
    m_fEnergy = 0.0f;
    m_sHeat += m_sHeatPerShot;
}

// FUNCTION: AOA_2_8_0 0x4dc330
// ?IsReady@CGunSystemData@@QAE_NXZ
// Enabled, and either charged or past its reload (within 500 ticks).
bool CGunSystemData::IsReady()
{
    if (!m_bEnabled)
        return false;
    if (GetEnergy() < GetCapacity())
    {
        int iLeft = m_dwReadyAt - g_pcTime->m_dwNow;
        if (iLeft > 500 || iLeft < 0)
            return false;
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x4dc370
// ?IsTriggered@CGunSystemData@@QAE_NXZ
bool CGunSystemData::IsTriggered()
{
    return m_bTriggered;
}

// FUNCTION: AOA_2_8_0 0x4dc380
// ?SetTriggered@CGunSystemData@@QAEX_N@Z
void CGunSystemData::SetTriggered(bool b)
{
    if (b)
        m_bTriggerToSend = b;
    m_bTriggered = b;
}

// FUNCTION: AOA_2_8_0 0x4dc3a0
// ?SetGunState@CGunSystemData@@QAEXH_N@Z
void CGunSystemData::SetGunState(int iGun, bool bOn)
{
    if (iGun >= 0)
    {
        SetBit(m_dwOnGuns, iGun, bOn);
        SetTriggered(m_dwOnGuns != 0);
    }
    else
    {
        SetTriggered(bOn);
    }
}

#line 592
// FUNCTION: AOA_2_8_0 0x4dc410
// ?AddGun@CGunSystemData@@QAEXH@Z
void CGunSystemData::AddGun(int lGroup)
{
#line 328
    AOA_ASSERT(lGroup < 32);
    m_dwGunMask |= 1 << lGroup;
    if (g_dwGunsFiring & (1 << lGroup))
        SetGunState(lGroup, true);
}

#line 334
// FUNCTION: AOA_2_8_0 0x4dc4b0
// ?RemoveGun@CGunSystemData@@QAEXH@Z
void CGunSystemData::RemoveGun(int lGroup)
{
#line 338
    AOA_ASSERT(lGroup < 32);
    m_dwGunMask &= ~(1 << lGroup);
    if (g_dwGunsFiring & (1 << lGroup))
        SetGunState(lGroup, false);
}

// FUNCTION: AOA_2_8_0 0x4dc550
// ?SaveConfig@CGunSystemData@@QAEXPAVCDataStream@@@Z
void CGunSystemData::SaveConfig(CDataStream* pcStream)
{
    pcStream->Write((uint32)GUNCONFIGID);
    pcStream->Write((uint32)GUNCONFIGVER);
    pcStream->Write(m_dwGunMask);
}

#line 415
// FUNCTION: AOA_2_8_0 0x4dc6c0
// ?LoadConfig@CGunSystemData@@QAE_NPAVCDataStream@@@Z
bool CGunSystemData::LoadConfig(CDataStream* pcStream)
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

// FUNCTION: AOA_2_8_0 0x4dc890
// ?Write@CGunSystemData@@UAEXPAVCDataStream@@@Z
void CGunSystemData::Write(CDataStream* pcStream)
{
    CShipSystem::Write(pcStream);
    pcStream->Write((uint32)GUNDATAID);
    pcStream->Write((uint32)GUNDATAVER);
    uint32 uMark = pcStream->BeginBlock(sizeof(uint32));
    pcStream->Write(m_v144);
    pcStream->Write(m_v150);
    pcStream->Write(m_cFireSound);
    pcStream->Write(m_cStr134);
    pcStream->Write((uint32)m_dwGunType);
    pcStream->EndBlock(uMark);
}

// FUNCTION: AOA_2_8_0 0x4dcbd0
// ?Read@CGunSystemData@@UAEXPAVCDataStream@@@Z
void CGunSystemData::Read(CDataStream* pcStream)
{
    CShipSystem::Read(pcStream);
    if (pcStream->GetReadLeft() < sizeof(uint32))
        return;
    uint32 uId;
    pcStream->Read(uId);
    if (uId != GUNDATAID)
    {
        pcStream->Rewind(sizeof(uId));
        return;
    }
    uint32 uVer;
    pcStream->Read(uVer);
    uint32 uSize;
    pcStream->Read(uSize);
    if (!(uVer & 0xffff0000))
    {
        pcStream->Skip(uSize);
        return;
    }
    pcStream->Read(m_v144);
    pcStream->Read(m_v150);
    if ((uVer & 0xffff) >= 2)
    {
        pcStream->Read(m_cFireSound);
        pcStream->Read(m_cStr134);
    }
    else
    {
        m_cFireSound.Free();
        m_cStr134.Free();
    }
    if ((uVer & 0xffff) >= 3)
    {
        uint32 uKind;
        pcStream->Read(uKind);
        m_dwGunType = uKind;
    }
    else if (m_iGrade <= 6)
        m_dwGunType = ceSystemGun;
    else if (m_iGrade <= 10)
        m_dwGunType = ceSystemCannon;
    else
        m_dwGunType = ceSystemTurret;
}

#line 154
// FUNCTION: AOA_2_8_0 0x4dcf80
// ?CopyFrom@CGunSystemData@@UAEXPAVCShipSystem@@_N@Z
void CGunSystemData::CopyFrom(CShipSystem* pcSrc, bool bAll)
{
    CShipSystem::CopyFrom(pcSrc, bAll);
    CShipSystem& cSys = *pcSrc;
#line 464
    AOA_ASSERT(cSys.IsGunSystem());
    CGunSystemData& cGuns = (CGunSystemData&)cSys;
    m_dwOnGuns = cGuns.m_dwOnGuns;
    m_dwGunMask = cGuns.m_dwGunMask;
    m_v144 = cGuns.m_v144;
    m_v150 = cGuns.m_v150;
    m_iGrade = cGuns.m_iGrade;
    m_dwGunType = cGuns.m_dwGunType;
    m_cFireSound = cGuns.m_cFireSound;
    m_cStr134 = cGuns.m_cStr134;
}

// Out-of-line copies of inline code that the linker kept from this obj:
// FUNCTION: AOA_2_8_0 0x4dcf50
// ?Free@CStr@@QAEXXZ

// FUNCTION: AOA_2_8_0 0x4dd070
// ?LoadGuns@CGunSystemData@@QAEXPBUSGunSystemRec@@@Z
void CGunSystemData::LoadGuns(const SGunSystemRec* pcRec)
{
    m_iShotsLeft = -1;
    int iGrade = pcRec->cGrade;
    m_iGrade = iGrade;
    if (iGrade == 0)
        SetEnabled(false);
    m_sHeatPerShot = pcRec->sHeatPerShot;
    m_sCooling = pcRec->sCooling;
    m_sHeatWarm = pcRec->sHeatWarm;
    m_sHeatHigh = pcRec->sHeatHigh;
    m_us118 = pcRec->us118;
    m_usDamage = pcRec->usDamage;
    m_fDamageScale = pcRec->fDamageScale;
    m_usMuzzleSpeed = pcRec->usMuzzleSpeed;
    m_usShotLife = pcRec->usShotLife;
}

extern CRandom* g_pcRandom;          // 0x5e34ec

// FUNCTION: AOA_2_8_0 0x4dd100
// ?RandomizeReload@CGunSystemData@@QAEXXZ
// Ready again after ten reloads less up to 200 ticks at random.
void CGunSystemData::RandomizeReload()
{
    DWORD dwNow = g_pcTime->m_dwNow;
    float fRan = g_pcRandom->Ran1();
    m_dwLastShot = dwNow - (int)(-1000.0f / m_fRate * 10.0f) + (int)(fRan * 201.0f);
}

// FUNCTION: AOA_2_8_0 0x4dd1b0
// ?SetDefinition@CGunSystemData@@UAEXPBUSShipSystemDef@@@Z
void CGunSystemData::SetDefinition(const SShipSystemDef* pcDef)
{
    CShipSystem::SetDefinition(pcDef);
    LoadGuns(&pcDef->m_sGuns);
}

// FUNCTION: AOA_2_8_0 0x4dd250
// ?GetDefinition@CGunSystemData@@UAEXPAUSShipSystemDef@@@Z
void CGunSystemData::GetDefinition(SShipSystemDef* pcDef)
{
    CShipSystem::GetDefinition(pcDef);
    memset(&pcDef->m_sGuns, 0, sizeof(pcDef->m_sGuns));
    SGunSystemRec& sGuns = pcDef->m_sGuns;
    sGuns.cGrade = (char)m_iGrade;
    sGuns.sHeatPerShot = m_sHeatPerShot;
    sGuns.sCooling = m_sCooling;
    sGuns.sHeatWarm = m_sHeatWarm;
    sGuns.sHeatHigh = m_sHeatHigh;
    sGuns.us118 = m_us118;
    sGuns.usDamage = m_usDamage;
    sGuns.fDamageScale = m_fDamageScale;
    sGuns.usMuzzleSpeed = m_usMuzzleSpeed;
    sGuns.usShotLife = m_usShotLife;
}

// FUNCTION: AOA_2_8_0 0x4dd2f0
// ?IsReloaded@CGunSystemData@@QAE_NXZ
// Enabled and past its reload; a last shot more than ten reloads ahead (a
// clock change) is pulled back to one reload from now.
bool CGunSystemData::IsReloaded()
{
    if (m_fRate != 0.0f)
    {
        float fReload = -1000.0f / m_fRate;
        DWORD dwNow = g_pcTime->m_dwNow;
        if (m_dwLastShot > dwNow - (int)(fReload * 10.0f))
            m_dwLastShot = dwNow - (int)fReload + 1;
        if (m_bEnabled && m_dwLastShot < g_pcTime->m_dwNow)
            return true;
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4dd370
// ?CheckCharged@CGunSystemData@@QAE_NXZ
bool CGunSystemData::CheckCharged()
{
    if (m_dwLastShot == (DWORD)-1)
        m_dwLastShot = 0;
    if (!(m_fEnergy < m_fCapacity))
    {
        DWORD dwLimit = g_pcTime->m_dwNow + 1000;
        if (m_dwLastShot > dwLimit)
        {
            m_dwLastShot = dwLimit;
            return false;
        }
    }
    if (m_iShotsLeft == 0)
        return false;
    if (m_dwLastShot > g_pcTime->m_dwNow)
        return false;
    if (!m_bEnabled)
        return false;
    if (m_sHeat >= m_sHeatHigh)
        return false;
    if (m_fEnergy + 0.8f < m_fCapacity)
        return false;
    if (m_iGrade == 0)
        return false;
    if (m_fLevel <= 0.0f)
        return false;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4dd440
// ?ResetReload@CGunSystemData@@QAEXXZ
void CGunSystemData::ResetReload()
{
    if (m_fRate == 0.0f)
        m_fRate = m_fMaxRate / m_fCapacity;
    m_dwLastShot = g_pcTime->m_dwNow - (int)(-1000.0f / m_fRate);
}

// FUNCTION: AOA_2_8_0 0x4dd490
// ?Cool@CGunSystemData@@QAEXM@Z
// The cooling half of Drain on its own (fCool in ms).
void CGunSystemData::Cool(float fCool)
{
    if (fCool <= 1000.0f)
    {
        if (m_dwGunType == ceSystemTurret)
        {
            m_sHeat = 0;
            return;
        }
        if (m_sHeat > m_sHeatHigh)
            fCool *= 1.0f / 3.0f;
        if (m_bInHeatZone)
            fCool *= 0.5f;
        float fSeconds = m_fLevel / m_fMax * fCool / 1000.0f;
        m_sHeat -= (short)(fSeconds * m_sCooling);
        if (m_sHeat < 0)
            m_sHeat = 0;
    }
}

// FUNCTION: AOA_2_8_0 0x4dd540
// ?AddGradeName@CGunSystemData@@QAEXAAVCStr@@@Z
void CGunSystemData::AddGradeName(CStr& rcName)
{
    switch (m_iGrade)
    {
    case 0:  rcName.Format("%s.none.", rcName.Str()); break;
    case 1:  rcName.Format("%sG250", rcName.Str()); break;
    case 2:  rcName.Format("%sG280", rcName.Str()); break;
    case 3:  rcName.Format("%sG310", rcName.Str()); break;
    case 4:  rcName.Format("%sG360", rcName.Str()); break;
    case 5:  rcName.Format("%sG410", rcName.Str()); break;
    case 6:  rcName.Format("%sG460", rcName.Str()); break;
    case 7:  rcName.Format("%sC550", rcName.Str()); break;
    case 8:  rcName.Format("%sC650", rcName.Str()); break;
    case 9:  rcName.Format("%sC750", rcName.Str()); break;
    case 10: rcName.Format("%sC850", rcName.Str()); break;
    default: rcName.Format("%s.Gun.", rcName.Str()); break;
    }
}
