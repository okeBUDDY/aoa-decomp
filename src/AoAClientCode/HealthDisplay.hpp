// The health display of 2.9.2 (0x523A40-0x523DAF there), a copy of the speed
// display (the file's name is a guess).
#ifndef HEALTHDISPLAY_HPP
#define HEALTHDISPLAY_HPP

#ifndef D3D_OVERLOADS
#define D3D_OVERLOADS
#endif
#include <d3d.h>
#include "DxFVF.hpp"
#include "GfxWin.hpp"
#include "VarArray.hpp"

class CDxTextMgr;
class CDxImageMgr;
class CDx3DSurface;

// The bar with the ship's health under the speed display.
// VTABLE: AOA_2_9_2 0x59E74C IWinNotify
// VTABLE: AOA_2_9_2 0x59E790 CGfxWin
class CHealthDisplay : public CGfxWin, public IWinNotify {
 public:
  CHealthDisplay();
  virtual bool Read(CDataStream* pcStream, bool bSize);

  // IWinNotify
  virtual void OnWinMoved(SWinRef* pcRef, SRect* psWindow);
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);

  void Setup(CDxTextMgr* pcText, CDxImageMgr* pcImages, CDx3DSurface* pc3D);
  void SetLevel(float fHealth, float fMax);
  void Layout();
  void Draw(IDirect3DDevice7* piDevice, bool bScene);

  CDxTextMgr* m_pcTextMgr;
  CDx3DSurface* m_pc3D;
  CDxImageMgr* m_pcImages;
  CGfxList m_cList;
  int m_iFrame;  // first vertices in m_cList
  int m_iBack;
  int m_iBar;
  unsigned int m_uMax;
  unsigned int m_uHealth;
  DWORD m_dwFrameColor;
  DWORD m_dwBarColor;
  DWORD m_dwBackColor;
  DWORD m_dwMaxText;  // items of the text manager
  DWORD m_dwHealthText;
};

#endif
