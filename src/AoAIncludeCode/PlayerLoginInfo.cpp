// Original: D:\dv\aoa\src\AoAIncludeCode\PlayerLoginInfo.cpp
// clang-format off: functions change places otherwise (docs/pch.md)
#include <windows.h>
// clang-format on
#include "PlayerLoginInfo.hpp"
#include <string.h>
#include "AoA_DispMgr.hpp"
#include "DataStream.hpp"
#pragma hdrstop
#line 9 "D:\\dv\\aoa\\src\\AoAIncludeCode\\PlayerLoginInfo.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 9 "C:\\dv\\aoa\\src\\AoAIncludeCode\\PlayerLoginInfo.cpp"
#endif

#define LOGIN_INFO_MAGIC 0x7058DA7Au
// high word 1, low word = format version LOGINVER_RETICLE
#define LOGIN_INFO_VERSION 0x0001000Du

// What came with each version of the file
#define LOGINVER_VESSEL 2u
#define LOGINVER_DISPLAY 3u
#define LOGINVER_NUMBERS 4u
#define LOGINVER_GAMMA 5u
#define LOGINVER_SAFE_ZONE 6u
#define LOGINVER_MARKS 7u
#define LOGINVER_NOTIFIES 8u
#define LOGINVER_TEXT_D 9u
#define LOGINVER_OLD_JOYSTICK 10u  // the last one with other joystick options
#define LOGINVER_JOYSTICK 11u
#define LOGINVER_RETICLE 13u

#define MARKS_GROW_BY 16u
#define NOTIFIES_GROW_BY 10u

extern int g_iVersionMajor;  // 0x5D16DC
extern int g_iVersionMinor;  // 0x5D16E0
extern int g_iVersionBuild;  // 0x5E3B40

// Out-of-line CDataStream COMDATs (DataStream.hpp). Write(uint32) and
// WriteData are the copies the linker kept from earlier objs.
// FUNCTION: AOA_2_8_0 0x451660
// ?Write@CDataStream@@QAEXI@Z
// FUNCTION: AOA_2_8_0 0x449850
// ?WriteData@CDataStream@@QAEXPBXI@Z
// FUNCTION: AOA_2_8_0 0x47C050
// ?ReadData@CDataStream@@QAEXPAXI@Z
// FUNCTION: AOA_2_8_0 0x47C0F0
// ?Read@CDataStream@@QAEXAAI@Z
// FUNCTION: AOA_2_8_0 0x47C170
// ?Write@CDataStream@@QAEXM@Z
// FUNCTION: AOA_2_8_0 0x47C1F0
// ?Read@CDataStream@@QAEXAAM@Z
// FUNCTION: AOA_2_8_0 0x47C270
// ?Write@CDataStream@@QAEXAAVCStr@@@Z
// FUNCTION: AOA_2_8_0 0x47C2B0
// ?Read@CDataStream@@QAEXAAVCStr@@@Z

// The global's static init (ctor, then atexit) opens this obj. Its implicit
// dtor is the out-of-line COMDAT at 0x455840, reached by a jmp from the thunk.
// SYNTHETIC: AOA_2_8_0 0x47AEA0
// $E
// SYNTHETIC: AOA_2_8_0 0x47AEC0
// $E
// GLOBAL: AOA_2_8_0 0x5E3848
CPlayerLoginInfo g_cLoginInfo;

// FUNCTION: AOA_2_8_0 0x47AED0
// ??0CPlayerLoginInfo@@QAE@XZ
CPlayerLoginInfo::CPlayerLoginInfo() {
  m_cPlayerMarks.SetSimpleCopy(true);
  m_cPlayerMarks.SetGrowBy(MARKS_GROW_BY);
  m_cNotifies.SetSimpleCopy(true);
  m_cNotifies.SetGrowBy(NOTIFIES_GROW_BY);
  Reset();
}

// FUNCTION: AOA_2_8_0 0x47AFE0
// ?Reset@CPlayerLoginInfo@@QAEXXZ
void CPlayerLoginInfo::Reset() {
  m_uVersionMajor = 0u;
  m_uVersionMinor = 0u;
  m_uVersionBuild = 0u;
  m_bNewLogin = false;
  m_bNewVersion = false;
  m_cName.Empty();
  m_cPassword.Empty();
  m_cLogin.Empty();
  m_cUnusedTextA.Empty();
  m_cUnusedTextB.Empty();
  m_cUnusedTextC.Empty();
  m_cVessel.Set("Ym Khtat");
  memset(&m_sFlags, 0, sizeof(m_sFlags));
  m_sFlags.m_bUnusedA = true;
  m_sFlags.m_bUnusedB = true;
  m_sFlags.m_bMusic = true;
  m_sFlags.m_bBillboarding = true;
  m_sFlags.m_bNebulae = true;
  m_sFlags.m_bSound = true;
  m_sFlags.m_bSavePassword = true;
  m_sFlags.m_bGraphicsMode = true;
  m_sFlags.m_bJoystick = true;
  m_uReticle = RETICLE_DOT;
  m_cResolution.Set("1024x768");
  m_cDevice.Set("Primary");
  m_iTimeZoneBias = 0;
  m_uProcessorMHz = 0u;
  m_iProcessor = 0;
  m_iHeardFrom = 0;
  m_iLastRecord = -1;
  m_cPlayerMarks.Remove(-1, -1);
  m_fGamma = GAMMA_NORMAL;
  m_fJoyCurve = JOY_CURVE_DEFAULT;
  m_cNotifies.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x47B100
// ?StorePlayerDisp@CPlayerLoginInfo@@QAEXHH@Z
void CPlayerLoginInfo::StorePlayerDisp(int uPlayerGlobalUniqueID,
                                       int eDisposition) {
  m_cPlayerMarks.m_pacList[FindOrAddRecord(uPlayerGlobalUniqueID)]
      .m_dwDisposition = eDisposition;
  g_cLog.Printf(
      "(CPlayerLoginInfo::StorePlayerDisp) uPlayerGlobalUniqueID(%d), "
      "Disposition(%s)",
      uPlayerGlobalUniqueID,
      g_cDispMgr.m_cInfos.m_pacList[eDisposition].m_acKey);
}

// FUNCTION: AOA_2_8_0 0x47B1A0
// ?StorePlayerBlipType@CPlayerLoginInfo@@QAEXHH@Z
void CPlayerLoginInfo::StorePlayerBlipType(int uPlayerGlobalUniqueID,
                                           int eBlipType) {
  int lIndex = FindOrAddRecord(uPlayerGlobalUniqueID);
  m_cPlayerMarks.m_pacList[lIndex].m_dwBlipType = eBlipType;
  g_cLog.Printf(
      "(CPlayerLoginInfo::StorePlayerBlipType) uPlayerGlobalUniqueID(%d), "
      "EBlipType(%d)",
      uPlayerGlobalUniqueID, eBlipType);
}

// FUNCTION: AOA_2_8_0 0x47B230
// ?SetNotify@CPlayerLoginInfo@@QAEXHH@Z
void CPlayerLoginInfo::SetNotify(int iId, int iState) {
  int lIndex = -1;
  for (int i = 0; i < (int)m_cNotifies.m_uCount; i++) {
    if (m_cNotifies.m_pacList[i].m_dwId == (DWORD)iId) {
      lIndex = i;
      break;
    }
  }
  if (lIndex < 0) {
    lIndex = m_cNotifies.AddNew(1u);
    m_cNotifies[lIndex].m_dwId = iId;
#line 118
    AOA_ASSERT(lIndex >= 0);
  }
  m_cNotifies[lIndex].m_dwNotify = iState;
}

// FUNCTION: AOA_2_8_0 0x47B2C0
// ?GetPlayerDisposition@CPlayerLoginInfo@@QAEKH@Z
DWORD CPlayerLoginInfo::GetPlayerDisposition(int iId) {
  int i = FindRecord(iId);
  return i >= 0 ? m_cPlayerMarks.m_pacList[i].m_dwDisposition : 0u;
}

// FUNCTION: AOA_2_8_0 0x47B320
// ?GetPlayerBlipType@CPlayerLoginInfo@@QAEKH@Z
DWORD CPlayerLoginInfo::GetPlayerBlipType(int iId) {
  int i = FindRecord(iId);
  return i >= 0 ? m_cPlayerMarks.m_pacList[i].m_dwBlipType : 0u;
}

// FUNCTION: AOA_2_8_0 0x47B380
// ?Write@CPlayerLoginInfo@@QAEXAAVCDataStream@@@Z
void CPlayerLoginInfo::Write(CDataStream& rcStream) {
  rcStream.Write((uint32)LOGIN_INFO_MAGIC);
  rcStream.Write((uint32)LOGIN_INFO_VERSION);
  rcStream.Write((uint32)g_iVersionMajor);
  rcStream.Write((uint32)g_iVersionMinor);
  rcStream.Write((uint32)g_iVersionBuild);
  rcStream.Write(m_cName);
  rcStream.Write(m_cPassword);
  rcStream.Write(m_cLogin);
  rcStream.Write(m_cUnusedTextA);
  rcStream.Write(m_cUnusedTextB);
  rcStream.Write(m_cUnusedTextC);
  rcStream.WriteData(&m_sFlags, sizeof(m_sFlags));
  rcStream.Write(m_cVessel);
  rcStream.Write(m_cDevice);
  rcStream.Write(m_cResolution);
  rcStream.Write((uint32)m_iTimeZoneBias);
  rcStream.Write(m_uProcessorMHz);
  rcStream.Write((uint32)m_iProcessor);
  rcStream.Write((uint32)m_iHeardFrom);
  rcStream.Write(m_fGamma);
  uint32 uCount = m_cPlayerMarks.GetCount();
  rcStream.Write(uCount);
  if (uCount)
    rcStream.WriteData(m_cPlayerMarks.GetList(),
                       m_cPlayerMarks.GetCount() * sizeof(SPlayerMark));
  uCount = m_cNotifies.GetCount();
  rcStream.Write(uCount);
  if (uCount)
    rcStream.WriteData(m_cNotifies.GetList(),
                       m_cNotifies.GetCount() * sizeof(SNotifySetting));
  rcStream.Write(m_cUnusedTextD);
  rcStream.Write(m_fJoyCurve);
  rcStream.Write(m_uReticle);
}

// FUNCTION: AOA_2_8_0 0x47B7B0
// ?Read@CPlayerLoginInfo@@QAE_NAAVCDataStream@@@Z
bool CPlayerLoginInfo::Read(CDataStream& rcStream) {
  Reset();

  // another kind of data is left in the stream
  uint32 uMagic;
  rcStream.Read(uMagic);
  if (uMagic != LOGIN_INFO_MAGIC) {
    rcStream.Rewind(sizeof(uMagic));
    return false;
  }

  uint32 uVer;
  rcStream.Read(uVer);
  if (VERSION_MAJOR(uVer) != VERSION_MAJOR(LOGIN_INFO_VERSION)) return false;

  // what every version has
  rcStream.Read(m_uVersionMajor);
  rcStream.Read(m_uVersionMinor);
  rcStream.Read(m_uVersionBuild);
  rcStream.Read(m_cName);
  rcStream.Read(m_cPassword);
  rcStream.Read(m_cLogin);
  rcStream.Read(m_cUnusedTextA);
  rcStream.Read(m_cUnusedTextB);
  rcStream.Read(m_cUnusedTextC);
  rcStream.ReadData(&m_sFlags, sizeof(m_sFlags));
  m_sFlags.m_bUnusedC = false;

  // What later versions added. Older data gets the defaults.
  if (VERSION_MINOR(uVer) >= LOGINVER_VESSEL) rcStream.Read(m_cVessel);
  if (VERSION_MINOR(uVer) >= LOGINVER_DISPLAY) {
    rcStream.Read(m_cDevice);
    rcStream.Read(m_cResolution);
  } else {
    m_sFlags.m_bBillboarding = false;
    m_sFlags.m_bSavePassword = false;
    m_sFlags.m_bOffline = false;
  }
  if (VERSION_MINOR(uVer) >= LOGINVER_NUMBERS) {
    uint32 uValue;
    rcStream.Read(uValue);
    m_iTimeZoneBias = uValue;
    rcStream.Read(m_uProcessorMHz);
    rcStream.Read(uValue);
    m_iProcessor = uValue;
    rcStream.Read(uValue);
    m_iHeardFrom = uValue;
  }
  if (VERSION_MINOR(uVer) >= LOGINVER_GAMMA) rcStream.Read(m_fGamma);
  if (VERSION_MINOR(uVer) < LOGINVER_SAFE_ZONE)
    m_sFlags.m_bSimpleSafeZone = false;

  m_cPlayerMarks.Empty();
  if (VERSION_MINOR(uVer) >= LOGINVER_MARKS) {
    uint32 uValue = 0u;
    rcStream.Read(uValue);
    if (uValue) {
      m_cPlayerMarks.Assign(uValue, NULL);
      rcStream.ReadData(m_cPlayerMarks.GetList(),
                        m_cPlayerMarks.GetCount() * sizeof(SPlayerMark));
    }
  }
  m_cNotifies.Empty();
  if (VERSION_MINOR(uVer) >= LOGINVER_NOTIFIES) {
    uint32 uValue = 0u;
    rcStream.Read(uValue);
    if (uValue) {
      m_cNotifies.Assign(uValue, NULL);
      rcStream.ReadData(m_cNotifies.GetList(),
                        m_cNotifies.GetCount() * sizeof(SNotifySetting));
    }
  }
  if (VERSION_MINOR(uVer) >= LOGINVER_TEXT_D) rcStream.Read(m_cUnusedTextD);
  if (VERSION_MINOR(uVer) <= LOGINVER_OLD_JOYSTICK) {
    m_sFlags.m_bMouseFlight = false;
    m_sFlags.m_bInvertY = false;
    m_sFlags.m_bJoystick = true;
    m_sFlags.m_bJoyThrottleTrim = false;
  }
  if (VERSION_MINOR(uVer) >= LOGINVER_JOYSTICK)
    rcStream.Read(m_fJoyCurve);
  else
    m_fJoyCurve = JOY_CURVE_DEFAULT;
  if (VERSION_MINOR(uVer) >= LOGINVER_RETICLE)
    rcStream.Read(m_uReticle);
  else
    m_uReticle = RETICLE_DOT;
  m_sFlags.m_bNewAccount = false;
  return true;
}

// The out-of-line Add copy for the 64-byte records.
// TEMPLATE: AOA_2_8_0 0x47BEC0
// ?Add@?$CVarArray@USPlayerMark@@@@QAEIIPBUSPlayerMark@@@Z

// CVarArray<8-byte POD>::Remove, folded by the linker with every other 8-byte
// instance.
// TEMPLATE: AOA_2_8_0 0x545FB0
// ?Remove@?$CVarArray@USNotifySetting@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_9_2 0x479DC0
// ?Add@?$CVarArray@USNotifySetting@@@@QAEIIPBUSNotifySetting@@@Z
