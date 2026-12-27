// The clock in the flight view (original: D:\dv\aoa\src\AoAClientCode\
// TimeWinDx.cpp, 0x47d2e0-0x47d6d6): the time of day, and below it how long the
// flight has taken. AoASceneParts.h has an older view of it for the files that
// only see the scene. Placeholder names.
#ifndef TIMEWINDX_HPP
#define TIMEWINDX_HPP

#include "GfxWin.hpp"
#include "DxFVF.hpp"

class CDxTextMgr;

// VTABLE: AOA_2_8_0 0x595d9c IWinNotify
// VTABLE: AOA_2_8_0 0x595de0 CGfxWin
class CPointProjWin : public CGfxWin, public IWinNotify     // 0x188 bytes
{
public:
    CPointProjWin();                                // 0x47d2e0
    virtual ~CPointProjWin();                       // 0x47d3c0
    virtual bool Read(CDataStream* pcStream, bool bSize);   // 0x47d530

    void SetTextMgr(CDxTextMgr* pcTextMgr);         // 0x47d4b0 starts the flight's time
    void Update(DWORD dwNow);                       // 0x47d540

    CDxTextMgr*   m_pcTextMgr;                      // +0x110
    CGfxList      m_cList;                          // +0x114
    DWORD         m_dwStart;                        // +0x17c timer tick
    DWORD         m_dwClockText;                    // +0x180 items of the text manager
    DWORD         m_dwFlightText;                   // +0x184
};
typedef char CheckPointProjWin[sizeof(CPointProjWin) == 0x188 ? 1 : -1];

#endif
