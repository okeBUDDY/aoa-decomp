// The gun system (original Z:\Src\AoADBaseCode\GunSystemData.cpp, linked
// right after AoA_ShipSystem.cpp). Only the smallest methods so far.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/Timer.hpp"
#include "GunSystemData.hpp"
#include "../UtilCode/Random.hpp"

extern CTimer* g_pTimer;            // 0x5e350c
DWORD g_dwGunsOn;                   // 0x5e4284 gun groups switched on for every gun system

// FUNCTION: 0x4dba30 ??0CGunShipSystem@@QAE@XZ
CGunShipSystem::CGunShipSystem()
{
    Reset();
    SetGrade(0);
    m_dwRefireTime = 999999;
    m_fMissing = 0;
    m_dwChargedAt = 0;
    m_dwReadyAt = 0;
    m_bD4 = false;
    m_bD5 = false;
    m_dwGunMask = (uint32)-1;
    m_dwOnGuns = 0;
    m_iGrade = 0;
    m_v144.Set(600.0f, 600.0f, 600.0f);
    m_v150.Set(1800.0f, 1800.0f, 1800.0f);
}

// FUNCTION: 0x4dbbc0
bool CGunShipSystem::IsGunSystem()
{
    return true;
}

// FUNCTION: 0x4dbbd0
void CGunShipSystem::SetEnabled(bool bEnabled)
{
    if (m_iGrade != 0)
        m_bEnabled = bEnabled;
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

// FUNCTION: 0x4dbc90 ?Reset@CGunShipSystem@@UAEXXZ
void CGunShipSystem::Reset()
{
    CShipSystem::Reset();
    m_dw160 = 0xc;
    m_dwLastShot = (DWORD)-1;
    m_sHeat = 0;
    m_dw140 = 0;
    m_dwResetAt = g_pTimer->m_dwNow;
    m_cStr128.Free();
    m_cStr134.Free();
    m_b124 = false;
    m_dwChargedAt = g_pTimer->m_dwNow;
    m_dwReadyAt = g_pTimer->m_dwNow;
    m_fRate = 0;
}

// One row of the gun grade table (0x24 bytes, indexed by grade 0 to 11).
struct SGunGrade
{
    unsigned short usRange;     // +0x00
    unsigned short us02;        // +0x02
    unsigned short us04;        // +0x04
    unsigned short usDamage;    // +0x06
    float fDamageScale;         // +0x08
    float f0c;                  // +0x0c
    float f10;                  // +0x10
    short sHeatPerShot;         // +0x14
    short sCooling;             // +0x16
    short s18;                  // +0x18
    short sHeatHigh;            // +0x1a
    char  cName;                // +0x1c index into the sound name table
    BYTE  abPad1d[0x7];         // +0x1d
};
extern SGunGrade g_asGunGrades[];   // 0x5d6a24

// The sound name list (an obj between ShotPredictor.cpp and SquadMgr.cpp, not
// written; its log text calls the lookup "::GetNameByIndex").
class CSoundNames
{
public:
    void GetNameByIndex(int iIndex, CStr* pcStr);              // 0x4c4960
};

// FUNCTION: 0x4dbd50 ?SetGrade@CGunShipSystem@@QAEXD@Z
void CGunShipSystem::SetGrade(char cGrade)
{
    int iGrade = cGrade;
    m_iGrade = iGrade;
    if (iGrade == 0)
        SetEnabled(false);
    if (m_dw160 != 0x11)
    {
        if (cGrade <= 6)
            m_dw160 = 0xc;
        else if (cGrade <= 10)
            m_dw160 = 0xd;
    }
    m_f70 = g_asGunGrades[iGrade].f10;
    m_f7c = g_asGunGrades[iGrade].f10;
    m_f80 = 2.0f;
    m_f74 = g_asGunGrades[iGrade].f0c;
    m_sHeatPerShot = g_asGunGrades[iGrade].sHeatPerShot;
    m_sCooling = g_asGunGrades[iGrade].sCooling;
    m_s106 = g_asGunGrades[iGrade].s18;
    m_sHeatHigh = g_asGunGrades[iGrade].sHeatHigh;
    m_us118 = g_asGunGrades[iGrade].us04;
    m_usDamage = g_asGunGrades[iGrade].usDamage;
    m_fDamageScale = g_asGunGrades[iGrade].fDamageScale;
    m_usRange = g_asGunGrades[iGrade].usRange;
    m_us122 = g_asGunGrades[iGrade].us02;
    CSoundNames cNames;
    cNames.GetNameByIndex(g_asGunGrades[iGrade].cName, &m_cStr128);

    unsigned int uMax;
    switch (m_dw160)
    {
    case 0xd:
        uMax = (unsigned int)GetGradeValue() / 150;
        m_usRange = 3800;
        m_sHeatPerShot = 175;
        m_sCooling = 130;
        m_s106 = 800;
        m_sHeatHigh = 1000;
        m_us122 = 6700;
        break;
    case 0x11:
        uMax = (unsigned int)GetGradeValue() / 80;
        m_usRange = 3800;
        m_sHeatPerShot = 175;
        m_sCooling = 130;
        m_s106 = 800;
        m_sHeatHigh = 1000;
        m_us122 = 6700;
        break;
    case 0xc:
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

// FUNCTION: 0x4dc890 ?Write@CGunShipSystem@@UAEXPAVCDataStream@@@Z
void CGunShipSystem::Write(CDataStream* pcStream)
{
    CShipSystem::Write(pcStream);
    pcStream->Write((uint32)GUNDATAID);
    pcStream->Write((uint32)GUNDATAVER);
    uint32 uMark = pcStream->BeginBlock(sizeof(uint32));
    pcStream->Write(m_v144);
    pcStream->Write(m_v150);
    pcStream->Write(m_cStr128);
    pcStream->Write(m_cStr134);
    pcStream->Write((uint32)m_dw160);
    pcStream->EndBlock(uMark);
}

// FUNCTION: 0x4dcbd0 ?Read@CGunShipSystem@@UAEXPAVCDataStream@@@Z
// Near miss (148 bytes): the original inlines only the first CStr read and
// calls CDataStream::Read(CStr&) (0x47c2b0) and Read(uint32&) (0x47c0f0) out
// of line for the second string and the gun kind (inline budget); it also
// keeps this in ebx and the id/version in edi, where ours swaps them.
// Gun blocks before version 1 are skipped; the names arrived in version 2 and
// the gun kind in version 3 (older ones derive it from the grade).
void CGunShipSystem::Read(CDataStream* pcStream)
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
    uVer &= 0xffff;
    if (uVer >= 2)
    {
        pcStream->Read(m_cStr128);
        pcStream->Read(m_cStr134);
    }
    else
    {
        m_cStr128.Free();
        m_cStr134.Free();
    }
    if (uVer >= 3)
    {
        uint32 uKind;
        pcStream->Read(uKind);
        m_dw160 = uKind;
    }
    else if (m_iGrade <= 6)
        m_dw160 = 0xc;
    else if (m_iGrade <= 10)
        m_dw160 = 0xd;
    else
        m_dw160 = 0x11;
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

// Out-of-line copies of inline code that the linker kept from this obj:
// FUNCTION: 0x4dcf50 ?Free@CStr@@QAEXXZ

// FUNCTION: 0x4dd070 ?LoadGuns@CGunShipSystem@@QAEXPBUSGunSystemRec@@@Z
void CGunShipSystem::LoadGuns(const SGunSystemRec* pcRec)
{
    m_iF4 = -1;
    int iGrade = pcRec->cGrade;
    m_iGrade = iGrade;
    if (iGrade == 0)
        SetEnabled(false);
    m_sHeatPerShot = pcRec->sHeatPerShot;
    m_sCooling = pcRec->sCooling;
    m_s106 = pcRec->s106;
    m_sHeatHigh = pcRec->sHeatHigh;
    m_us118 = pcRec->us118;
    m_usDamage = pcRec->usDamage;
    m_fDamageScale = pcRec->fDamageScale;
    m_usRange = pcRec->usRange;
    m_us122 = pcRec->us122;
}

extern CRandom* g_pRandom;          // 0x5e34ec

// FUNCTION: 0x4dd100 ?RandomizeReload@CGunShipSystem@@QAEXXZ
// Ready again after ten reloads less up to 200 ticks at random.
void CGunShipSystem::RandomizeReload()
{
    DWORD dwNow = g_pTimer->m_dwNow;
    float fRan = g_pRandom->Ran1();
    m_dwLastShot = dwNow - (int)(-1000.0f / m_fRate * 10.0f) + (int)(fRan * 201.0f);
}

// FUNCTION: 0x4dd1b0 ?SetDefinition@CGunShipSystem@@UAEXPBUSShipSystemDef@@@Z
void CGunShipSystem::SetDefinition(const SShipSystemDef* pcDef)
{
    CShipSystem::SetDefinition(pcDef);
    LoadGuns(&pcDef->m_sGuns);
}

// FUNCTION: 0x4dd250 ?GetDefinition@CGunShipSystem@@UAEXPAUSShipSystemDef@@@Z
void CGunShipSystem::GetDefinition(SShipSystemDef* pcDef)
{
    CShipSystem::GetDefinition(pcDef);
    memset(&pcDef->m_sGuns, 0, sizeof(pcDef->m_sGuns));
    SGunSystemRec& sGuns = pcDef->m_sGuns;
    sGuns.cGrade = (char)m_iGrade;
    sGuns.sHeatPerShot = m_sHeatPerShot;
    sGuns.sCooling = m_sCooling;
    sGuns.s106 = m_s106;
    sGuns.sHeatHigh = m_sHeatHigh;
    sGuns.us118 = m_us118;
    sGuns.usDamage = m_usDamage;
    sGuns.fDamageScale = m_fDamageScale;
    sGuns.usRange = m_usRange;
    sGuns.us122 = m_us122;
}

// FUNCTION: 0x4dd2f0 ?IsReloaded@CGunShipSystem@@QAE_NXZ
// Enabled and past its reload; a last shot more than ten reloads ahead (a
// clock change) is pulled back to one reload from now.
bool CGunShipSystem::IsReloaded()
{
    if (m_fRate != 0.0f)
    {
        float fReload = -1000.0f / m_fRate;
        DWORD dwNow = g_pTimer->m_dwNow;
        if (m_dwLastShot > dwNow - (int)(fReload * 10.0f))
            m_dwLastShot = dwNow - (int)fReload + 1;
        if (m_bEnabled && m_dwLastShot < g_pTimer->m_dwNow)
            return true;
    }
    return false;
}

// FUNCTION: 0x4dd370 ?CheckCharged@CGunShipSystem@@QAE_NXZ
bool CGunShipSystem::CheckCharged()
{
    if (m_dwLastShot == (DWORD)-1)
        m_dwLastShot = 0;
    if (!(m_f84 < m_f70))
    {
        DWORD dwLimit = g_pTimer->m_dwNow + 1000;
        if (m_dwLastShot > dwLimit)
        {
            m_dwLastShot = dwLimit;
            return false;
        }
    }
    if (m_iF4 == 0)
        return false;
    if (m_dwLastShot > g_pTimer->m_dwNow)
        return false;
    if (!m_bEnabled)
        return false;
    if (m_sHeat >= m_sHeatHigh)
        return false;
    if (m_f84 + 0.8f < m_f70)
        return false;
    if (m_iGrade == 0)
        return false;
    if (m_fLevel <= 0.0f)
        return false;
    return true;
}

// FUNCTION: 0x4dd440 ?ResetReload@CGunShipSystem@@QAEXXZ
void CGunShipSystem::ResetReload()
{
    if (m_fRate == 0.0f)
        m_fRate = m_f74 / m_f70;
    m_dwLastShot = g_pTimer->m_dwNow - (int)(-1000.0f / m_fRate);
}

// FUNCTION: 0x4dd490 ?Cool@CGunShipSystem@@QAEXM@Z
// The cooling half of Drain on its own (fCool in ms).
void CGunShipSystem::Cool(float fCool)
{
    if (fCool <= 1000.0f)
    {
        if (m_dw160 == 0x11)
        {
            m_sHeat = 0;
            return;
        }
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

// FUNCTION: 0x4dd540 ?AddGradeName@CGunShipSystem@@QAEXAAVCStr@@@Z
void CGunShipSystem::AddGradeName(CStr& rcName)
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
