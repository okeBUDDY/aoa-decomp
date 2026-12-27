// The target windows and the brackets that mark their targets (original:
// D:\dv\aoa\src\AoAClientCode\AoA_TgtWinMgr.cpp, 0x41DFF0-0x41EA4F, vtable
// 0x594488, 0x5C bytes). The original's names here: the logged ones.
#ifndef AOA_TGTWINMGR_HPP
#define AOA_TGTWINMGR_HPP

#include "AoA_TgtWin.hpp"
#include "VarArray.hpp"

class CAOAWorld;
class CAOAGfx;
class CAOATarget;
class CPlayer;
class CGameShip;
class CGfxTgtBracket;

// VTABLE: AOA_2_8_0 0x594488
class CAoATgtWinMgr : public CGfxWinMgr {
 public:
  enum { ceNumBrackets = 3 };

  CAoATgtWinMgr();           // 0x41DFF0
  virtual ~CAoATgtWinMgr();  // slot 0 0x41E180 (0x41E130 deleting)
  virtual void Draw(unsigned long pcSurface);    // slot 1 0x41E520
  virtual void SetGfxEngine(void* pcGfxEngine);  // slot 3 0x41E480

  void Init(unsigned int uCount, CAOAWorld* pcWorld,
            CAOATarget* pcTgtInfo);  // 0x41E260
  unsigned int GetFocusedWin();      // 0x41E5B0 focuses the first if none is
  void Refresh(CGameShip* pcShip);   // 0x41E5F0 the windows that show pcShip
  void Drop(CGameShip* pcShip);      // 0x41E630 pcShip is gone
  void ToggleWindows();              // 0x41E670
  void Update();                     // 0x41E6B0

  CAoATgtWin* GetIndexedWin(long lIndex) {
    if (lIndex >= (long)m_cTgtWinArray.GetCount()) {
      g_cLog.Printf(
          "(Error Check) CAoATgtWinMgr::GetIndexedWin: lIndex(%d) is out of "
          "range",
          lIndex);
      return NULL;
    }
    return m_cTgtWinArray[lIndex];
  }
  CAoATgtWin* GetCurWin() { return m_cTgtWinArray[GetFocusedWin()]; }

  void DeleteWins() {
    for (unsigned int i = 0u; i < m_cTgtWinArray.GetCount(); i++) {
      SAFE_DELETE(m_cTgtWinArray[i]);
    }
  }

  void SetTargets(CAOATarget* pcTargets) { m_pcTgtInfoRef = pcTargets; }

  CAOAGfx* m_pcGfx;                           // +0x24
  CPlayer* m_pcSelfRef;                       // +0x28
  CAOAWorld* m_pcWorld;                       // +0x2C
  CAOATarget* m_pcTgtInfoRef;                 // +0x30
  CVarArray<CAoATgtWin*> m_cTgtWinArray;      // +0x34
  CVarArray<CGfxTgtBracket*> m_cTgtBktArray;  // +0x48 one for each window
};

#endif
