// The disposition manager (original:
// D:\dv\aoa\Src\AoAIncludeCode\AoA_DispMgr.cpp).

// the headers below need these first
#include <fstream.h>  // a guess: a header of about this size stood here (docs/pch.md)
#include "AoAAssert.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoA_DispMgr.hpp"
#include "DataStream.hpp"
#include "DxSurface.hpp"
#pragma hdrstop
#line 6 "D:\\dv\\aoa\\Src\\AoAIncludeCode\\AoA_DispMgr.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 6 "C:\\dv\\aoa\\Src\\AoAIncludeCode\\AoA_DispMgr.cpp"
#endif

// what the saved data starts with (names from the assert texts)
const uint32 DISPINFODATA_ID = 0xD12917F0u;
const uint32 DISPINFODATA_VER = 0x10001u;
const uint32 DISPMGRDATA_ID = 0xD1298680u;
const uint32 DISPMGRDATA_VER = 0x10001u;

// SYNTHETIC: AOA_2_8_0 0x49B140
// $E
// SYNTHETIC: AOA_2_8_0 0x49B160
// $E
// GLOBAL: AOA_2_8_0 0x5D16DC
int g_iVersionMajor = 2;
// GLOBAL: AOA_2_8_0 0x5D16E0
#if AOA_VERSION >= AOA_2_11_1
int g_iVersionMinor = 11;
#elif AOA_VERSION >= AOA_2_9_2
int g_iVersionMinor = 9;
#else
int g_iVersionMinor = 8;
#endif
// GLOBAL: AOA_2_8_0 0x5E3B40
#if AOA_VERSION >= AOA_2_11_1
int g_iVersionBuild = 1;
#elif AOA_VERSION >= AOA_2_8_2
int g_iVersionBuild = 2;
#else
int g_iVersionBuild;
#endif

// the colors at the start
#define FRIENDLY_COLOR 0, 127, 255
#define UNFRIENDLY_COLOR 255, 255, 0
#define NEUTRAL_COLOR 255, 255, 255
#define HOSTILE_COLOR 255, 0, 0
#define ALLIED_COLOR 0, 255, 0
#define USER1_COLOR 112, 255, 253
#define USER2_COLOR 234, 112, 255
#define USER3_COLOR 254, 112, 124
#define USER4_COLOR 255, 191, 112
#define USER5_COLOR 110, 173, 255
#define NO_DISPOSITION_COLOR 255, 0, 255
// GLOBAL: AOA_2_8_0 0x5E3B48
CDispMgr g_cDispMgr;

// FUNCTION: AOA_2_8_0 0x49B170
// ??1CDispMgr@@QAE@XZ

void SDispInfo::Write(CDataStream& rcStream) {
  rcStream.Write(DISPINFODATA_ID);
  rcStream.Write(DISPINFODATA_VER);
  rcStream.Write((uint32)m_bShown);
}

void SDispInfo::Read(CDataStream& rcStream) {
  uint32 uID;
  rcStream.Read(uID);
#line 38
  AOA_ASSERT(uID == DISPINFODATA_ID);
  uint32 uVer;
  rcStream.Read(uVer);
#line 42
  AOA_ASSERT(uVer == DISPINFODATA_VER);
  uint32 uShown;
  rcStream.Read(uShown);
  m_bShown = uShown != 0u;
}

// FUNCTION: AOA_2_8_0 0x49B1B0
// ??0CDispMgr@@QAE@XZ
CDispMgr::CDispMgr() {
  m_cInfos.SetGrowBy(1u);
  m_cInfos.SetSize(DISP_COUNT);
  for (unsigned int i = 0u; i < m_cInfos.GetCount(); i++) Show(i, true);
  Show(DISP_NONE, false);
  m_cInfos[DISP_FRIENDLY].SetColor(FRIENDLY_COLOR);
  m_cInfos[DISP_UNFRIENDLY].SetColor(UNFRIENDLY_COLOR);
  m_cInfos[DISP_NEUTRAL].SetColor(NEUTRAL_COLOR);
  m_cInfos[DISP_HOSTILE].SetColor(HOSTILE_COLOR);
  m_cInfos[DISP_ALLIED].SetColor(ALLIED_COLOR);
  m_cInfos[DISP_USER1].SetColor(USER1_COLOR);
  m_cInfos[DISP_USER2].SetColor(USER2_COLOR);
  m_cInfos[DISP_USER3].SetColor(USER3_COLOR);
  m_cInfos[DISP_USER4].SetColor(USER4_COLOR);
  m_cInfos[DISP_USER5].SetColor(USER5_COLOR);
  m_cInfos[DISP_NONE].SetColor(NO_DISPOSITION_COLOR);
  SetName(DISP_FRIENDLY, 'F', "Friendly");
  SetName(DISP_UNFRIENDLY, 'U', "Unfriendly");
  SetName(DISP_NEUTRAL, 'N', "Neutral");
  SetName(DISP_HOSTILE, 'H', "Hostile");
  SetName(DISP_ALLIED, 'A', "Allied");
  SetName(DISP_USER1, '1', "User1");
  SetName(DISP_USER2, '2', "User2");
  SetName(DISP_USER3, '3', "User3");
  SetName(DISP_USER4, '4', "User4");
  SetName(DISP_USER5, '5', "User5");
  // twice in the original too
  SetName(DISP_USER5, '5', "User5");
  SetName(DISP_NONE, 'X', "None");
}

// FUNCTION: AOA_2_8_0 0x49B5E0
// ?Write@CDispMgr@@QAEXAAVCDataStream@@@Z
void CDispMgr::Write(CDataStream& rcStream) {
  rcStream.Write(DISPMGRDATA_ID);
  rcStream.Write(DISPMGRDATA_VER);
  rcStream.Write((uint32)m_cInfos.GetCount());
  for (unsigned int i = 0u; i < m_cInfos.GetCount(); i++)
    m_cInfos[i].Write(rcStream);
}

// FUNCTION: AOA_2_8_0 0x49B8F0
// ?Read@CDispMgr@@QAEXAAVCDataStream@@@Z
void CDispMgr::Read(CDataStream& rcStream) {
  uint32 uID;
  rcStream.Read(uID);
#line 131
  AOA_ASSERT(uID == DISPMGRDATA_ID);
  uint32 uVer;
  rcStream.Read(uVer);
#line 135
  AOA_ASSERT(uVer == DISPMGRDATA_VER);
  uint32 uCount;
  rcStream.Read(uCount);
  if (m_cInfos.GetCount() < uCount)
    m_cInfos.Add(uCount - m_cInfos.GetCount(), NULL);
  for (unsigned int i = 0u; i < uCount; i++) m_cInfos[i].Read(rcStream);
}

// FUNCTION: AOA_2_8_0 0x49BCC0
// ?SetName@CDispMgr@@QAEXHDPBD@Z
void CDispMgr::SetName(int iDisp, char cKey, const char* pcName) {
  if (cKey >= 'a' && cKey <= 'z') cKey += 'A' - 'a';
  m_cInfos[iDisp].m_acKey[0] = cKey;
  m_cInfos[iDisp].m_cName = pcName;
}

// FUNCTION: AOA_2_8_0 0x49BD00
// ?Find@CDispMgr@@QAEID@Z
unsigned int CDispMgr::Find(char cKey) {
  if (cKey >= 'a' && cKey <= 'z') cKey += 'A' - 'a';
  for (unsigned int i = 0u; i < m_cInfos.GetCount(); i++)
    if (m_cInfos[i].m_acKey[0] == cKey) return i;
  return DISP_NONE;
}

// The lines of the ship and the drone are placed by their end and their length:
// with plain iX - 1 and iX - 2 VC6 keeps those values for the pixels, where the
// exe works them out again.
// FUNCTION: AOA_2_8_0 0x49BD40
// ?DrawMark@CDispMgr@@QAEXHHPAVCDxSurface@@HH@Z
// A picture drawn pixel by pixel: the numbers are places in it.
void CDispMgr::DrawMark(int iBlipType, int iDisposition, CDxSurface* pcSurface,
                        int iX, int iY) {
  DWORD dwColor = m_cInfos[iDisposition].m_asColors[DISPCOLOR_PLAIN].m_dwPacked;
  DWORD dwDark = m_cInfos[iDisposition].m_asColors[DISPCOLOR_DARK].m_dwPacked;
  switch (iBlipType) {
    case BLIP_POWERUP:
      pcSurface->DrawVLine(iX, iY - 1, 3, dwColor);
      pcSurface->DrawHLine(iX - 1, iY, 3, dwColor);
      break;
    case BLIP_TURRET:
      pcSurface->DrawPixel(iX, iY, dwColor);
      break;
    case BLIP_SHIP: {
      int iLen = 3;
      pcSurface->DrawVLine(iX, iY + 2 - iLen, iLen, dwColor);
      pcSurface->DrawHLine(iX + 2 - iLen, iY, iLen, dwColor);
      pcSurface->DrawPixel(iX - 1, iY - 1, dwDark);
      pcSurface->DrawPixel(iX + 1, iY - 1, dwDark);
      pcSurface->DrawPixel(iX - 1, iY + 1, dwDark);
      pcSurface->DrawPixel(iX + 1, iY + 1, dwDark);
      break;
    }
    case BLIP_TEAM_FLAG:
      pcSurface->DrawPixel(iX, iY, dwColor);
      pcSurface->DrawPixel(iX, iY - 1, dwColor);
      pcSurface->DrawPixel(iX, iY - 2, dwColor);
      pcSurface->DrawPixel(iX - 1, iY + 1, dwColor);
      pcSurface->DrawPixel(iX - 2, iY + 2, dwColor);
      pcSurface->DrawPixel(iX + 1, iY + 1, dwColor);
      pcSurface->DrawPixel(iX + 2, iY + 2, dwColor);
      break;
    case BLIP_WEDGE:
      pcSurface->DrawHLine(iX - 2, iY - 1, 5, dwColor);
      pcSurface->DrawHLine(iX - 1, iY, 3, dwColor);
      pcSurface->DrawPixel(iX, iY + 1, dwColor);
      break;
    case BLIP_FLAG:
      pcSurface->DrawPixel(iX - 2, iY, dwColor);
      pcSurface->DrawPixel(iX + 2, iY, dwColor);
      pcSurface->DrawPixel(iX - 1, iY - 1, dwColor);
      pcSurface->DrawPixel(iX + 1, iY - 1, dwColor);
      pcSurface->DrawPixel(iX - 1, iY + 1, dwColor);
      pcSurface->DrawPixel(iX + 1, iY + 1, dwColor);
      pcSurface->DrawPixel(iX, iY - 2, dwColor);
      pcSurface->DrawPixel(iX, iY + 2, dwColor);
      break;
    case BLIP_X:
      pcSurface->DrawPixel(iX - 2, iY - 2, dwColor);
      pcSurface->DrawPixel(iX + 2, iY - 2, dwColor);
      pcSurface->DrawPixel(iX - 1, iY - 1, dwColor);
      pcSurface->DrawPixel(iX + 1, iY - 1, dwColor);
      pcSurface->DrawPixel(iX, iY, dwColor);
      pcSurface->DrawPixel(iX - 1, iY + 1, dwColor);
      pcSurface->DrawPixel(iX + 1, iY + 1, dwColor);
      pcSurface->DrawPixel(iX - 2, iY + 2, dwColor);
      pcSurface->DrawPixel(iX + 2, iY + 2, dwColor);
      break;
    case BLIP_CROSS:
      pcSurface->DrawVLine(iX, iY - 2, 5, dwColor);
      pcSurface->DrawHLine(iX - 2, iY, 5, dwColor);
      break;
    case BLIP_DRONE: {
      int iLen = 5;
      pcSurface->DrawPixel(iX - 1, iY - 1, dwColor);
      pcSurface->DrawPixel(iX + 1, iY - 1, dwColor);
      pcSurface->DrawPixel(iX, iY - 2, dwColor);
      pcSurface->DrawVLine(iX + 3 - iLen, iY, 2, dwColor);
      pcSurface->DrawVLine(iX + 2, iY, 2, dwColor);
      pcSurface->DrawHLine(iX + 3 - iLen, iY + 2, iLen, dwColor);
      break;
    }
    case BLIP_CAPTURE_FLAG:
      pcSurface->DrawVLine(iX - 2, iY - 1, 3, dwColor);
      pcSurface->DrawVLine(iX + 2, iY - 1, 3, dwColor);
      pcSurface->DrawHLine(iX - 1, iY, 3, dwColor);
      pcSurface->DrawVLine(iX, iY - 2, 5, dwColor);
      break;
    case BLIP_MISSILE:
      pcSurface->DrawHLine(iX - 1, iY - 2, 3, dwColor);
      pcSurface->DrawHLine(iX - 1, iY + 2, 3, dwColor);
      pcSurface->DrawVLine(iX - 2, iY - 1, 3, dwColor);
      pcSurface->DrawVLine(iX + 2, iY - 1, 3, dwColor);
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x49C1E0
// ?PackColors@CDispMgr@@QAEXPAVCDxSurface@@@Z
void CDispMgr::PackColors(CDxSurface* pcSurface) {
  for (unsigned int i = 0u; i < m_cInfos.GetCount(); i++) {
    SDispInfo* psInfo = &m_cInfos[i];
    pcSurface->PackColor(&psInfo->m_asColors[DISPCOLOR_PLAIN]);
    pcSurface->PackColor(&psInfo->m_asColors[DISPCOLOR_DARK]);
  }
}

// TEMPLATE: AOA_2_8_0 0x49C350
// ?Remove@?$CVarArray@USDispInfo@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x49C4D0
// ?Add@?$CVarArray@USDispInfo@@@@QAEIIPBUSDispInfo@@@Z
// FUNCTION: AOA_2_8_0 0x49C760
// ??1SDispInfo@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x49C790
// ?Scale@SGfxColor@@QAEAAU1@M@Z
// FUNCTION: AOA_2_8_0 0x49C830
// ??0SDispInfo@@QAE@XZ
