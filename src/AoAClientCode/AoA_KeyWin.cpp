// The window between AoA_InfoWin and AoA_RadarDisp in the exe (0x414090-0x4145bf).
// Nothing makes one, so the linker dropped its own code: only the names of its
// pictures and the parts of its view on the key manager are left. The file and
// the class have placeholder names; what CKeyWin holds is not known.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "WinMgr.hpp"
#include "GfxWinBase.hpp"
#include "LinkedView.hpp"
#include "KeyMgr.hpp"

// SYNTHETIC: AOA_2_8_0 0x414090
// $E
// SYNTHETIC: AOA_2_8_0 0x4140e0
// $E
// GLOBAL: AOA_2_8_0 0x5e2e58
static CStr s_acImageNames[2] = { "kwinhilt.tga", "kwinanm1.tga" };

class CKeyWin : public CGfxWinBase
{
public:
    CKeyWin();

    CKeyView m_cKeys;
};

CKeyWin::CKeyWin() {}

// FUNCTION: AOA_2_8_0 0x414100
// ??1CKeyView@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x414130
// ??_GCKeyView@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x414180
// ?SetLinker@?$CLinkedView@VCKeyMgr@@@@UAEXPAV?$CClassLinker@VCKeyMgr@@@@K@Z
// SYNTHETIC: AOA_2_8_0 0x414270
// ??_G?$CLinkedView@VCKeyMgr@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593f0c
// class CLinkedView<CKeyMgr>
// TEMPLATE: AOA_2_8_0 0x4142b0
// ?Add@?$CPtrDataList@V?$CClassViewOf@VCKeyMgr@@@@@@QAEPAV?$CPtrDNode@V?$CClassViewOf@VCKeyMgr@@@@@@PAV?$CClassViewOf@VCKeyMgr@@@@ABK_N@Z
// SYNTHETIC: AOA_2_8_0 0x414490
// ??_G?$CPtrDNode@V?$CClassViewOf@VCKeyMgr@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593f24
// class CPtrDNode<CClassViewOf<CKeyMgr>>
