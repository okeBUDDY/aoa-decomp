// The clock in the flight view (original: D:\dv\aoa\src\AoAClientCode\
// TimeWinDx.cpp, 0x47D2E0-0x47D6D6): the time of day, and below it how long the
// flight has taken. Placeholder names.
#ifndef TIMEWINDX_HPP
#define TIMEWINDX_HPP

#include "DxFVF.hpp"
#include "GfxWin.hpp"

class CDxTextMgr;

// VTABLE: AOA_2_8_0 0x595D9C IWinNotify
// VTABLE: AOA_2_8_0 0x595DE0 CGfxWin
class CPointProjWin : public CGfxWin,
                      public IWinNotify  // 0x188 bytes
{
 public:
  CPointProjWin();                                       // 0x47D2E0
  virtual ~CPointProjWin();                              // 0x47D3C0
  virtual bool Read(CDataStream* pcStream, bool bSize);  // 0x47D530

  void SetTextMgr(CDxTextMgr* pcTextMgr);  // 0x47D4B0 starts the flight's time
  void Update(DWORD dwNow);                // 0x47D540

  CDxTextMgr* m_pcTextMgr;  // +0x110
  CGfxList m_cList;         // +0x114
  DWORD m_dwStart;          // +0x17C timer tick
  DWORD m_dwClockText;      // +0x180 items of the text manager
  DWORD m_dwFlightText;     // +0x184
};
typedef char CheckPointProjWin[sizeof(CPointProjWin) == 0x188 ? 1 : -1];

#endif
