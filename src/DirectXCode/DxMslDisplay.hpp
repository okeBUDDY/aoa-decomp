// The missile mounts of the own ship: a button for each mount and for each kind
// of missile on it (original: D:\dv\aoa\src\DirectXCode\DxMslDisplay.cpp,
// 0x539340-0x53B490). CDxMslDisplay is the original's name (the window's name).
#ifndef DXMSLDISPLAY_HPP
#define DXMSLDISPLAY_HPP

#include "Dx7Api.hpp"
#include "DxWin.hpp"
#include "GfxWin.hpp"
#include "LinkList.hpp"

class CSceneObj;

// Clicks on the button of a missile, whose tag is its CMountSlot.
// VTABLE: AOA_2_8_0 0x59F458
class CMslSlotNotify : public IWinBtnNotify {
 public:
  CMslSlotNotify() { m_pcSystems = NULL; }
  virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);  // 0x539340

  CSceneObj* m_pcSystems;  // +0x04
};

// Clicks on the button of a mount, whose tag is its CMountSystemData.
// VTABLE: AOA_2_8_0 0x59F454
class CMslMountNotify : public IWinBtnNotify {
 public:
  CMslMountNotify() { m_pcSystems = NULL; }
  virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);  // 0x539410

  CSceneObj* m_pcSystems;  // +0x04
};

// VTABLE: AOA_2_8_0 0x59F45C IWinBtnNotify
// VTABLE: AOA_2_8_0 0x59F460 IWinNotify
// VTABLE: AOA_2_8_0 0x59F4A4 CGfxWin
class CDxMslDisplay : public CGfxWin,
                      public IWinNotify,
                      public IWinBtnNotify  // 0x218 bytes
{
 public:
  // a mount: its button is the first of m_cBtns, the ones of its slots follow
  struct SMount  // 0x34 bytes
  {
    int m_iSlots;                       // +0x00
    CLinkIDList<CDxWinBtn> m_cBtns;     // +0x04
    CLinkIDList<CDxWinText> m_cNames;   // +0x14
    CLinkIDList<CDxWinText> m_cCounts;  // +0x24
  };
  typedef CLinkIDNode<SMount, unsigned int> CMountNode;
  typedef CLinkIDNode<CDxWinBtn, unsigned int> CBtnNode;
  typedef CLinkIDNode<CDxWinText, unsigned int> CTextNode;
  // the pictures in the texture
  enum { BLOCK_SLOT, BLOCK_MOUNT, BLOCK_HOOK, NUM_BLOCKS };

  CDxMslDisplay();           // 0x539460
  virtual ~CDxMslDisplay();  // 0x539710
  virtual void Update();     // slot 4 0x53A820
  virtual void Draw();       // slot 5 0x53AA20

  // IWinNotify, for the window itself
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x53A7E0
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x53A800
  virtual void WinChangedVisibile(SWinRef* pcRef,
                                  bool bOn);  // 0x565840 (folded)
  // IWinBtnNotify
  virtual void OnPress(CWinBtn* pcBtn, bool bDown,
                       bool bInside);  // 0x53B940 (folded)

  void Setup();                           // 0x539A00 makes the texture
  void SetSystems(CSceneObj* pcSystems);  // 0x539C20
  void Place();                           // 0x53A340
  // presses the button of a mount, and with it the one of its first loaded
  // missile
  void ToggleMount(unsigned int uMount);  // 0x53A640

  CDxFVFBlock m_cBlock;                  // +0x114
  CDxTex* m_pcTexture;                   // +0x1BC
  CSceneObj* m_pcShownSystems;           // +0x1C0
  CSceneObj* m_pcSystems;                // +0x1C4
  CStr m_cShipName;                      // +0x1C8
  SWinColor m_sEmptyColor;               // +0x1D4 of a count of 0
  SWinColor m_sCountColor;               // +0x1D8
  SWinColor m_sNameColor;                // +0x1DC
  CMslSlotNotify* m_pcSlotNotify;        // +0x1E0
  CMslMountNotify* m_pcMountNotify;      // +0x1E4
  CVarArray<SDxFrameUse*> m_cTexBlocks;  // +0x1E8 BLOCK_*
  int m_iLineBlocks;                     // +0x1FC one for each mount
  unsigned int m_uMounts;                // +0x200
  int m_iHookBlocks;                     // +0x204 one for each mount
  CLinkIDList<SMount> m_cMounts;         // +0x208
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CDxMslDisplaySizeCheck[sizeof(CDxMslDisplay) == 0x218u ? 1 : -1];
#endif

#endif
