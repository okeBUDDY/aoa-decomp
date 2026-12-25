// The window between AoA_InfoWin and AoA_RadarDisp in the exe (0x414090-0x4145bf).
// Nothing makes one, so the linker dropped its own code: only the names of its
// pictures and the parts of its view on the key manager are left. The file and
// the class have placeholder names; what CKeyWin holds is not known.
#include "StdAfx.h"
#include "../GfxCode/WinMgr.hpp"
#include "../GfxCode/GfxWinBase.hpp"
#include "../UtilCode/LinkedView.hpp"
#include "../AoAIncludeCode/KeyMgr.hpp"

// FUNCTION: 0x414090 _$E210
// FUNCTION: 0x4140e0 _$E208
static CStr s_acImageNames[2] = { "kwinhilt.tga", "kwinanm1.tga" };     // 0x5e2e58

class CKeyWin : public CGfxWinBase
{
public:
    CKeyWin();

    CKeyView m_cKeys;
};

CKeyWin::CKeyWin() {}

// FUNCTION: 0x414100 ??1CKeyView@@UAE@XZ
// FUNCTION: 0x414130 ??_GCKeyView@@UAEPAXI@Z
// FUNCTION: 0x414180 ?SetLinker@?$CLinkedView@VCKeyMgr@@@@UAEXPAV?$CClassLinker@VCKeyMgr@@@@K@Z
// FUNCTION: 0x414270 ??_G?$CLinkedView@VCKeyMgr@@@@UAEPAXI@Z
// FUNCTION: 0x4142b0 ?Add@?$CPtrDataList@V?$CClassViewOf@VCKeyMgr@@@@@@QAEPAV?$CPtrDNode@V?$CClassViewOf@VCKeyMgr@@@@@@PAV?$CClassViewOf@VCKeyMgr@@@@ABK_N@Z
// FUNCTION: 0x414490 ??_G?$CPtrDNode@V?$CClassViewOf@VCKeyMgr@@@@@@UAEPAXI@Z
