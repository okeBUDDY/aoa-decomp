// The window between AoA_InfoWin and AoA_RadarDisp in the exe
// (0x414090-0x4145BF).
// Nothing makes one, so the linker dropped its own code: only the names of its
// pictures and the parts of its view on the key manager are left. What CKeyWin
// holds is not known.

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "ClassLinker.hpp"
#include "GfxWinBase.hpp"
#include "KeyMgr.hpp"
#include "WinMgr.hpp"

// SYNTHETIC: AOA_2_8_0 0x414090
// $E
// SYNTHETIC: AOA_2_8_0 0x4140E0
// $E
// GLOBAL: AOA_2_8_0 0x5E2E58
static CStr s_acImageNames[2] = {"kwinhilt.tga", "kwinanm1.tga"};

class CKeyWin : public CGfxWinBase {
 public:
  CKeyWin();

  CKeyView m_cKeys;
};

// GUESS: that it does anything. ~CKeyView (0x414100) stands in front of its
// deleting destructor, so an unfinished CKeyWin has to clean up its view.
CKeyWin::CKeyWin() { SetVisible(false); }

// GUESS: not in the exe, the linker dropped it. Known from: its texts, in this
// file's place in .data ("pcKeyMgr" of an assert, the error text,
// "Description", "General"), and ~CKeyInfo (0x414150), which stands here too,
// so it had a key of its own. Made up: the rest.
const char* GetKeyColumnName(CKeyWin* pcWin, CKeyMgr* pcKeyMgr,
                             bool bDescription) {
#line 38
  AOA_ASSERT(pcKeyMgr);
  CKeyInfo cKey;
  if (!pcWin)
    g_cLog.Printf("ERROR[%s]: unable to create comm win frame", __FILE__);
  if (bDescription) return "Description";
  return "General";
}

// FUNCTION: AOA_2_8_0 0x414100
// ??1CKeyView@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x414130
// ??_GCKeyView@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x414180
// ?SetLinker@?$CLinkedView@VCKeyMgr@@@@UAEXPAV?$CClassLinker@VCKeyMgr@@@@K@Z
// SYNTHETIC: AOA_2_8_0 0x414270
// ??_G?$CLinkedView@VCKeyMgr@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593F0C
// class CLinkedView<CKeyMgr>
// TEMPLATE: AOA_2_8_0 0x4142B0
// ?Add@?$CPtrDataList@V?$CLinkedView@VCKeyMgr@@@@@@QAEPAV?$CPtrDNode@V?$CLinkedView@VCKeyMgr@@@@@@PAV?$CLinkedView@VCKeyMgr@@@@ABK_N@Z
// SYNTHETIC: AOA_2_8_0 0x414490
// ??_G?$CPtrDNode@V?$CLinkedView@VCKeyMgr@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593F24
// class CPtrDNode<CLinkedView<CKeyMgr>>
