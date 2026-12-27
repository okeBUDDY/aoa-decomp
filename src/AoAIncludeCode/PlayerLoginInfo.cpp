// Original: D:\dv\aoa\src\AoAIncludeCode\PlayerLoginInfo.cpp
#include <windows.h>
#include <string.h>
#include "PlayerLoginInfo.hpp"
#include "AoA_DispMgr.hpp"
#include "DataStream.hpp"
#pragma hdrstop
#line 9 "D:\\dv\\aoa\\src\\AoAIncludeCode\\PlayerLoginInfo.cpp"


#define LOGIN_INFO_MAGIC    0x7058da7a
#define LOGIN_INFO_VERSION  0x0001000d      // high word 1, low word = format version 13

extern int g_iVersionMajor;     // 0x5d16dc
extern int g_iVersionMinor;     // 0x5d16e0
extern int g_iVersionBuild;     // 0x5e3b40

// Out-of-line CDataStream COMDATs (DataStream.hpp). Write(uint32) and
// WriteData are the copies the linker kept from earlier objs.
// FUNCTION: AOA_2_8_0 0x451660
// ?Write@CDataStream@@QAEXI@Z
// FUNCTION: AOA_2_8_0 0x449850
// ?WriteData@CDataStream@@QAEXPBXI@Z
// FUNCTION: AOA_2_8_0 0x47c050
// ?ReadData@CDataStream@@QAEXPAXI@Z
// FUNCTION: AOA_2_8_0 0x47c0f0
// ?Read@CDataStream@@QAEXAAI@Z
// FUNCTION: AOA_2_8_0 0x47c170
// ?Write@CDataStream@@QAEXM@Z
// FUNCTION: AOA_2_8_0 0x47c1f0
// ?Read@CDataStream@@QAEXAAM@Z
// FUNCTION: AOA_2_8_0 0x47c270
// ?Write@CDataStream@@QAEXAAVCStr@@@Z
// FUNCTION: AOA_2_8_0 0x47c2b0
// ?Read@CDataStream@@QAEXAAVCStr@@@Z

// The global's static init (ctor, then atexit) opens this obj. Its implicit
// dtor is the out-of-line COMDAT at 0x455840, reached by a jmp from the thunk.
// SYNTHETIC: AOA_2_8_0 0x47aea0
// $E
// SYNTHETIC: AOA_2_8_0 0x47aec0
// $E
// GLOBAL: AOA_2_8_0 0x5e3848
CPlayerLoginInfo g_cLoginInfo;

// FUNCTION: AOA_2_8_0 0x47aed0
// ??0CPlayerLoginInfo@@QAE@XZ
CPlayerLoginInfo::CPlayerLoginInfo()
{
    m_cPlayerMarks.SetSimpleCopy(true);
    m_cPlayerMarks.SetGrowBy(16);
    m_cNotifies.SetSimpleCopy(true);
    m_cNotifies.SetGrowBy(10);
    Reset();
}

// FUNCTION: AOA_2_8_0 0x47afe0
// ?Reset@CPlayerLoginInfo@@QAEXXZ
void CPlayerLoginInfo::Reset()
{
    m_uVersionMajor = 0;
    m_uVersionMinor = 0;
    m_uVersionBuild = 0;
    m_bNewLogin = false;
    m_bNewVersion = false;
    m_cName.Empty();
    m_cPassword.Empty();
    m_cLogin.Empty();
    m_cStr50.Empty();
    m_cStr5c.Empty();
    m_cStr68.Empty();
    m_cVessel.Set("Ym Khtat");
    memset(&m_sFlags, 0, sizeof(m_sFlags));
    m_sFlags.m_bFlag0 = 1;
    m_sFlags.m_bFlag1 = 1;
    m_sFlags.m_bMusic = 1;
    m_sFlags.m_bBillboarding = 1;
    m_sFlags.m_bNebulae = 1;
    m_sFlags.m_bSound = 1;
    m_sFlags.m_bSavePassword = 1;
    m_sFlags.m_bGraphicsMode = 1;
    m_sFlags.m_bJoystick = 1;
    m_uReticle = 0;
    m_cResolution.Set("1024x768");
    m_cDevice.Set("Primary");
    m_i18 = 0;
    m_u1c = 0;
    m_i20 = 0;
    m_i24 = 0;
    m_iId = -1;
    m_cPlayerMarks.Remove(-1, -1);
    m_fGamma = 0.5f;
    m_fJoyCurve = 0.5f;
    m_cNotifies.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x47b100
// ?StorePlayerDisp@CPlayerLoginInfo@@QAEXHH@Z
void CPlayerLoginInfo::StorePlayerDisp(int uPlayerGlobalUniqueID, int eDisposition)
{
    m_cPlayerMarks.m_pacList[FindOrAddRecord(uPlayerGlobalUniqueID)].m_dwDisp = eDisposition;
    g_cLog.Printf("(CPlayerLoginInfo::StorePlayerDisp) uPlayerGlobalUniqueID(%d), Disposition(%s)",
                  uPlayerGlobalUniqueID, g_cDispMgr.m_cInfos.m_pacList[eDisposition].m_acKey);
}

// FUNCTION: AOA_2_8_0 0x47b1a0
// ?StorePlayerBlipType@CPlayerLoginInfo@@QAEXHH@Z
void CPlayerLoginInfo::StorePlayerBlipType(int uPlayerGlobalUniqueID, int eBlipType)
{
    int lIndex = FindOrAddRecord(uPlayerGlobalUniqueID);
    m_cPlayerMarks.m_pacList[lIndex].m_dwBlipType = eBlipType;
    g_cLog.Printf("(CPlayerLoginInfo::StorePlayerBlipType) uPlayerGlobalUniqueID(%d), EBlipType(%d)",
                  uPlayerGlobalUniqueID, eBlipType);
}

// FUNCTION: AOA_2_8_0 0x47b230
// ?SetNotify@CPlayerLoginInfo@@QAEXHH@Z
void CPlayerLoginInfo::SetNotify(int iId, int iState)
{
    int lIndex = -1;
    for (int i = 0; i < (int)m_cNotifies.m_uCount; i++)
    {
        if (m_cNotifies.m_pacList[i].m_dwId == (DWORD)iId)
        {
            lIndex = i;
            break;
        }
    }
    if (lIndex < 0)
    {
        lIndex = m_cNotifies.AddNew(1);
        m_cNotifies[lIndex].m_dwId = iId;
#line 118
        AOA_ASSERT(lIndex >= 0);
    }
    m_cNotifies[lIndex].m_dwNotify = iState;
}

// FUNCTION: AOA_2_8_0 0x47b2c0
// ?GetPlayerDisp@CPlayerLoginInfo@@QAEKH@Z
DWORD CPlayerLoginInfo::GetPlayerDisp(int iId)
{
    int i = FindRecord(iId);
    return i >= 0 ? m_cPlayerMarks.m_pacList[i].m_dwDisp : 0;
}

// FUNCTION: AOA_2_8_0 0x47b320
// ?GetPlayerBlipType@CPlayerLoginInfo@@QAEKH@Z
DWORD CPlayerLoginInfo::GetPlayerBlipType(int iId)
{
    int i = FindRecord(iId);
    return i >= 0 ? m_cPlayerMarks.m_pacList[i].m_dwBlipType : 0;
}

// FUNCTION: AOA_2_8_0 0x47b380
// ?Write@CPlayerLoginInfo@@QAEXAAVCDataStream@@@Z
void CPlayerLoginInfo::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)LOGIN_INFO_MAGIC);
    rcStream.Write((uint32)LOGIN_INFO_VERSION);
    rcStream.Write((uint32)g_iVersionMajor);
    rcStream.Write((uint32)g_iVersionMinor);
    rcStream.Write((uint32)g_iVersionBuild);
    rcStream.Write(m_cName);
    rcStream.Write(m_cPassword);
    rcStream.Write(m_cLogin);
    rcStream.Write(m_cStr50);
    rcStream.Write(m_cStr5c);
    rcStream.Write(m_cStr68);
    rcStream.WriteData(&m_sFlags, sizeof(m_sFlags));
    rcStream.Write(m_cVessel);
    rcStream.Write(m_cDevice);
    rcStream.Write(m_cResolution);
    rcStream.Write((uint32)m_i18);
    rcStream.Write(m_u1c);
    rcStream.Write((uint32)m_i20);
    rcStream.Write((uint32)m_i24);
    rcStream.Write(m_fGamma);
    uint32 uCount = m_cPlayerMarks.GetCount();
    rcStream.Write(uCount);
    if (uCount)
        rcStream.WriteData(m_cPlayerMarks.GetList(), m_cPlayerMarks.GetCount() * sizeof(SPlayerMark));
    uCount = m_cNotifies.GetCount();
    rcStream.Write(uCount);
    if (uCount)
        rcStream.WriteData(m_cNotifies.GetList(), m_cNotifies.GetCount() * sizeof(SNotifySetting));
    rcStream.Write(m_cStr98);
    rcStream.Write(m_fJoyCurve);
    rcStream.Write(m_uReticle);
}

// FUNCTION: AOA_2_8_0 0x47b7b0
// ?Read@CPlayerLoginInfo@@QAE_NAAVCDataStream@@@Z
bool CPlayerLoginInfo::Read(CDataStream& rcStream)
{
    Reset();

    uint32 uMagic;
    rcStream.Read(uMagic);
    if (uMagic != LOGIN_INFO_MAGIC)
    {
        rcStream.Rewind(sizeof(uMagic));
        return false;
    }

    uint32 uVer;
    rcStream.Read(uVer);
    if ((uVer & 0xffff0000) != 0x10000)
        return false;

    rcStream.Read(m_uVersionMajor);
    rcStream.Read(m_uVersionMinor);
    rcStream.Read(m_uVersionBuild);
    rcStream.Read(m_cName);
    rcStream.Read(m_cPassword);
    rcStream.Read(m_cLogin);
    rcStream.Read(m_cStr50);
    rcStream.Read(m_cStr5c);
    rcStream.Read(m_cStr68);
    rcStream.ReadData(&m_sFlags, sizeof(m_sFlags));
    m_sFlags.m_bFlag2 = 0;

    if ((uVer & 0xffff) >= 2)
        rcStream.Read(m_cVessel);
    if ((uVer & 0xffff) >= 3)
    {
        rcStream.Read(m_cDevice);
        rcStream.Read(m_cResolution);
    }
    else
    {
        m_sFlags.m_bBillboarding = 0;
        m_sFlags.m_bSavePassword = 0;
        m_sFlags.m_bOffline = 0;
    }
    if ((uVer & 0xffff) >= 4)
    {
        uint32 uValue;
        rcStream.Read(uValue);
        m_i18 = uValue;
        rcStream.Read(m_u1c);
        rcStream.Read(uValue);
        m_i20 = uValue;
        rcStream.Read(uValue);
        m_i24 = uValue;
    }
    if ((uVer & 0xffff) >= 5)
        rcStream.Read(m_fGamma);
    if ((uVer & 0xffff) < 6)
        m_sFlags.m_bSimpleSafeZone = 0;

    m_cPlayerMarks.Empty();
    if ((uVer & 0xffff) >= 7)
    {
        uint32 uValue = 0;
        rcStream.Read(uValue);
        if (uValue)
        {
            m_cPlayerMarks.SetSize(uValue);
            rcStream.ReadData(m_cPlayerMarks.GetList(), m_cPlayerMarks.GetCount() * sizeof(SPlayerMark));
        }
    }
    m_cNotifies.Empty();
    if ((uVer & 0xffff) >= 8)
    {
        uint32 uValue = 0;
        rcStream.Read(uValue);
        if (uValue)
        {
            m_cNotifies.SetSize(uValue);
            rcStream.ReadData(m_cNotifies.GetList(), m_cNotifies.GetCount() * sizeof(SNotifySetting));
        }
    }
    if ((uVer & 0xffff) >= 9)
        rcStream.Read(m_cStr98);
    if ((uVer & 0xffff) <= 10)
    {
        m_sFlags.m_bMouseFlight = 0;
        m_sFlags.m_bInvertY = 0;
        m_sFlags.m_bJoystick = 1;
        m_sFlags.m_bJoyThrottleTrim = 0;
    }
    if ((uVer & 0xffff) >= 11)
        rcStream.Read(m_fJoyCurve);
    else
        m_fJoyCurve = 0.5f;
    if ((uVer & 0xffff) >= 13)
        rcStream.Read(m_uReticle);
    else
        m_uReticle = 0;
    m_sFlags.m_bNewAccount = 0;
    return true;
}

// The out-of-line Add copy for the 64-byte records.
// TEMPLATE: AOA_2_8_0 0x47bec0
// ?Add@?$CVarArray@USPlayerMark@@@@QAEIIPBUSPlayerMark@@@Z

// CVarArray<8-byte POD>::Remove, folded by the linker with every other 8-byte instance.
// TEMPLATE: AOA_2_8_0 0x545fb0
// ?Remove@?$CVarArray@USNotifySetting@@@@QAEXJJ@Z
