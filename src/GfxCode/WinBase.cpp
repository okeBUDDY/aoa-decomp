// GfxCode window base (functions around 0x511100-0x512100). Original file name
// is a guess from the __FILE__ strings that bracket it (GfxLinePath.cpp |
// WinBase.cpp); only Tick is decompiled so far.
#include "../AoAClientCode/StdAfx.h"
#include "WinMgr.hpp"

// FUNCTION: 0x511c70
void CGfxWin::Tick(unsigned long dwNow)
{
    m_pcChildMgr->Update(dwNow);
    if (m_bAutoHide && m_dwShowFor != 0)
        if (dwNow > m_dwShowFor + m_dwShownAt)
            Show(false);
}
