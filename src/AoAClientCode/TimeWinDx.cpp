#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\TimeWinDx.cpp"
// The clock in the flight view (original: D:\dv\aoa\src\AoAClientCode\
// TimeWinDx.cpp, 0x47D2E0-0x47D6D6).
#include "TimeWinDx.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "Dx7Api.hpp"
#include "Str.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"

extern CTimer* g_pcTime;  // 0x5E350C

#define MS_SECOND 1000
#define MS_MINUTE (60 * MS_SECOND)
#define MS_HOUR (60 * MS_MINUTE)

// FUNCTION: AOA_2_8_0 0x47D2E0
// ??0CPointProjWin@@QAE@XZ
CPointProjWin::CPointProjWin() : CGfxWin(NULL) {
  SetName("TimeWin");
  m_pcTextMgr = NULL;
  m_dwStart = 0;
  SetDrag(true, true);
  SetSizable(false, false);
  m_dwClockText = 0;
  m_dwFlightText = 0;
  MoveTo(100, 100);
  SetSize(100, 25);
  Show(true);
}

// SYNTHETIC: AOA_2_8_0 0x47D3A0
// ??_GCPointProjWin@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x47D3C0
// ??1CPointProjWin@@UAE@XZ
CPointProjWin::~CPointProjWin() {
  if (m_pcTextMgr) {
    if (m_dwClockText) m_pcTextMgr->RemoveText(m_dwClockText);
    if (m_dwFlightText) m_pcTextMgr->RemoveText(m_dwFlightText);
  }
}

// FUNCTION: AOA_2_8_0 0x47D4B0
// ?SetTextMgr@CPointProjWin@@QAEXPAVCDxTextMgr@@@Z
void CPointProjWin::SetTextMgr(CDxTextMgr* pcTextMgr) {
  m_pcTextMgr = pcTextMgr;
  if (m_pcTextMgr) {
#line 46
    AOA_ASSERT(g_pcTime);
    m_dwStart = g_pcTime->m_dwNow;
    m_dwClockText =
        m_pcTextMgr->CreateText("99 : 99 : 00", DXFONT_BANK_GOTHIC, false, 0);
    m_dwFlightText =
        m_pcTextMgr->CreateText("99 : 99 : 00", DXFONT_SMALLEST, false, 0);
  }
}

// FUNCTION: AOA_2_8_0 0x47D530
// ?Read@CPointProjWin@@UAE_NPAVCDataStream@@_N@Z
bool CPointProjWin::Read(CDataStream* pcStream, bool bSize) {
  return CGfxWin::Read(pcStream, false);
}

// FUNCTION: AOA_2_8_0 0x47D540
// ?Update@CPointProjWin@@QAEXK@Z
void CPointProjWin::Update(DWORD dwNow) {
  if (!m_pcTextMgr) return;
  CStr cText;
  SYSTEMTIME sTime;
  GetLocalTime(&sTime);
  SRect& rs = m_sScreen;
  int iX = rs.left + (rs.GetWidth() >> 1);
  int iY = rs.top;
  cText.Format("%.2d : %.2d : %.2d", sTime.wHour, sTime.wMinute, sTime.wSecond);
  POINT sPos;
  sPos.x = iX;
  sPos.y = iY;
  m_pcTextMgr->PlaceText(0, m_dwClockText, cText.m_pcStr, 0xFFFFFF00, 16, &sPos,
                         false, DXTEXT_CENTER);
  DWORD dwTime = dwNow - m_dwStart;
  sPos.x = iY + 15;  // kept there for the second line's place
  DWORD dwHours = dwTime / MS_HOUR;
  dwTime -= dwHours * MS_HOUR;
  DWORD dwMinutes = dwTime / MS_MINUTE;
  dwTime -= dwMinutes * MS_MINUTE;
  DWORD dwSeconds = dwTime / MS_SECOND;
  cText.Format("%.2d : %.2d : %.2d", dwHours, dwMinutes, dwSeconds);
  POINT sFlightPos;
  sFlightPos.x = iX;
  sFlightPos.y = sPos.x;
  m_pcTextMgr->PlaceText(0, m_dwFlightText, cText.m_pcStr, 0xFF00FF00, 16,
                         &sFlightPos, false, DXTEXT_CENTER);
}
