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
    m_cRecords.SetSimpleCopy(true);
    m_cRecords.SetGrowBy(16);
    m_cRecords8.SetSimpleCopy(true);
    m_cRecords8.SetGrowBy(10);
    Reset();
}

// FUNCTION: AOA_2_8_0 0x47afe0
// ?Reset@CPlayerLoginInfo@@QAEXXZ
void CPlayerLoginInfo::Reset()
{
    m_uVersionMajor = 0;
    m_uVersionMinor = 0;
    m_uVersionBuild = 0;
    m_bD4 = false;
    m_bD5 = false;
    m_cName.Empty();
    m_cPassword.Empty();
    m_cLogin.Empty();
    m_cStr50.Empty();
    m_cStr5c.Empty();
    m_cStr68.Empty();
    m_cStr8c.Set("Ym Khtat");
    memset(&m_sFlags, 0, sizeof(m_sFlags));
    m_sFlags.m_bFlag0 = 1;
    m_sFlags.m_bFlag1 = 1;
    m_sFlags.m_bFlag3 = 1;
    m_sFlags.m_bFlag4 = 1;
    m_sFlags.m_bFlag5 = 1;
    m_sFlags.m_bSound = 1;
    m_sFlags.m_bSavePassword = 1;
    m_sFlags.m_bGraphicsMode = 1;
    m_sFlags.m_bFlag13 = 1;
    m_uB8 = 0;
    m_cResolution.Set("1024x768");
    m_cDevice.Set("Primary");
    m_i18 = 0;
    m_u1c = 0;
    m_i20 = 0;
    m_i24 = 0;
    m_iId = -1;
    m_cRecords.Remove(-1, -1);
    m_f28 = 0.5f;
    m_fB4 = 0.5f;
    m_cRecords8.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x47b100
// ?StorePlayerDisp@CPlayerLoginInfo@@QAEXHH@Z
void CPlayerLoginInfo::StorePlayerDisp(int uPlayerGlobalUniqueID, int eDisposition)
{
    m_cRecords.m_pacList[FindOrAddRecord(uPlayerGlobalUniqueID)].m_dwState = eDisposition;
    g_cLog.Printf("(CPlayerLoginInfo::StorePlayerDisp) uPlayerGlobalUniqueID(%d), Disposition(%s)",
                  uPlayerGlobalUniqueID, g_cDispMgr.m_cInfos.m_pacList[eDisposition].m_acKey);
}

// FUNCTION: AOA_2_8_0 0x47b1a0
// ?StorePlayerBlipType@CPlayerLoginInfo@@QAEXHH@Z
void CPlayerLoginInfo::StorePlayerBlipType(int uPlayerGlobalUniqueID, int eBlipType)
{
    int lIndex = FindOrAddRecord(uPlayerGlobalUniqueID);
    m_cRecords.m_pacList[lIndex].m_dwUnk08 = eBlipType;
    g_cLog.Printf("(CPlayerLoginInfo::StorePlayerBlipType) uPlayerGlobalUniqueID(%d), EBlipType(%d)",
                  uPlayerGlobalUniqueID, eBlipType);
}

// FUNCTION: AOA_2_8_0 0x47b230
// ?SetPlayerState@CPlayerLoginInfo@@QAEXHH@Z
void CPlayerLoginInfo::SetPlayerState(int iId, int iState)
{
    int lIndex = -1;
    for (int i = 0; i < (int)m_cRecords8.m_uCount; i++)
    {
        if (m_cRecords8.m_pacList[i].m_dwA == (DWORD)iId)
        {
            lIndex = i;
            break;
        }
    }
    if (lIndex < 0)
    {
        lIndex = m_cRecords8.AddNew(1);
        m_cRecords8[lIndex].m_dwA = iId;
#line 118
        AOA_ASSERT(lIndex >= 0);
    }
    m_cRecords8[lIndex].m_dwB = iState;
}

// FUNCTION: AOA_2_8_0 0x47b2c0
// ?GetPlayerState@CPlayerLoginInfo@@QAEKH@Z
DWORD CPlayerLoginInfo::GetPlayerState(int iId)
{
    int i = FindRecord(iId);
    return i >= 0 ? m_cRecords.m_pacList[i].m_dwState : 0;
}

// FUNCTION: AOA_2_8_0 0x47b320
// ?GetPlayerUnk08@CPlayerLoginInfo@@QAEKH@Z
DWORD CPlayerLoginInfo::GetPlayerUnk08(int iId)
{
    int i = FindRecord(iId);
    return i >= 0 ? m_cRecords.m_pacList[i].m_dwUnk08 : 0;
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
    rcStream.Write(m_cStr8c);
    rcStream.Write(m_cDevice);
    rcStream.Write(m_cResolution);
    rcStream.Write((uint32)m_i18);
    rcStream.Write(m_u1c);
    rcStream.Write((uint32)m_i20);
    rcStream.Write((uint32)m_i24);
    rcStream.Write(m_f28);
    uint32 uCount = m_cRecords.GetCount();
    rcStream.Write(uCount);
    if (uCount)
        rcStream.WriteData(m_cRecords.GetList(), m_cRecords.GetCount() * sizeof(SLoginRecord64));
    uCount = m_cRecords8.GetCount();
    rcStream.Write(uCount);
    if (uCount)
        rcStream.WriteData(m_cRecords8.GetList(), m_cRecords8.GetCount() * sizeof(SLoginRecord8));
    rcStream.Write(m_cStr98);
    rcStream.Write(m_fB4);
    rcStream.Write(m_uB8);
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
        rcStream.Read(m_cStr8c);
    if ((uVer & 0xffff) >= 3)
    {
        rcStream.Read(m_cDevice);
        rcStream.Read(m_cResolution);
    }
    else
    {
        m_sFlags.m_bFlag4 = 0;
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
        rcStream.Read(m_f28);
    if ((uVer & 0xffff) < 6)
        m_sFlags.m_bFlag10 = 0;

    m_cRecords.Empty();
    if ((uVer & 0xffff) >= 7)
    {
        uint32 uValue = 0;
        rcStream.Read(uValue);
        if (uValue)
        {
            m_cRecords.SetSize(uValue);
            rcStream.ReadData(m_cRecords.GetList(), m_cRecords.GetCount() * sizeof(SLoginRecord64));
        }
    }
    m_cRecords8.Empty();
    if ((uVer & 0xffff) >= 8)
    {
        uint32 uValue = 0;
        rcStream.Read(uValue);
        if (uValue)
        {
            m_cRecords8.SetSize(uValue);
            rcStream.ReadData(m_cRecords8.GetList(), m_cRecords8.GetCount() * sizeof(SLoginRecord8));
        }
    }
    if ((uVer & 0xffff) >= 9)
        rcStream.Read(m_cStr98);
    if ((uVer & 0xffff) <= 10)
    {
        m_sFlags.m_bFlag11 = 0;
        m_sFlags.m_bFlag12 = 0;
        m_sFlags.m_bFlag13 = 1;
        m_sFlags.m_bFlag14 = 0;
    }
    if ((uVer & 0xffff) >= 11)
        rcStream.Read(m_fB4);
    else
        m_fB4 = 0.5f;
    if ((uVer & 0xffff) >= 13)
        rcStream.Read(m_uB8);
    else
        m_uB8 = 0;
    m_sFlags.m_bNewAccount = 0;
    return true;
}

// The out-of-line Add copy for the 64-byte records.
// TEMPLATE: AOA_2_8_0 0x47bec0
// ?Add@?$CVarArray@USLoginRecord64@@@@QAEIIPBUSLoginRecord64@@@Z

// CVarArray<8-byte POD>::Remove, folded by the linker with every other 8-byte instance.
// TEMPLATE: AOA_2_8_0 0x545fb0
// ?Remove@?$CVarArray@USLoginRecord8@@@@QAEXJJ@Z

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// TEMPLATE: AOA_2_8_0 0x502480
// ?Remove@?$CVarArray@USLoginRecord64@@@@QAEXJJ@Z
