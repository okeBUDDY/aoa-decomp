// The window that sets the curve of the joystick (JoyCfgWinDx.cpp). Placeholder
// names.
#ifndef JOYCFGWINDX_HPP
#define JOYCFGWINDX_HPP

#include "AoAGame.h"
#include "Dx7Api.hpp"
#include "DxWin.hpp"
#include "KeyMgr.hpp"
#include "WinDropList.hpp"

// VTABLE: AOA_2_8_0 0x595870 IWinBtnNotify
// VTABLE: AOA_2_8_0 0x595874 IWinNotify
// VTABLE: AOA_2_8_0 0x5958B8 ISliderNotify
// VTABLE: AOA_2_8_0 0x5958BC CGfxWin
class CJoyCfgWin : public CGfxWin,
                   public ISliderNotify,
                   public IWinNotify,
                   public IWinBtnNotify  // 0x9FC bytes
{
 public:
  enum { CURVE_POINTS = 18, CURVE_STEPS = CURVE_POINTS - 2 };

  CJoyCfgWin();                           // 0x46A340
  virtual void Draw();                    // 0x46B390
  virtual bool OnKey(CKeyMgr* pcKeyMgr);  // 0x46ADA0
  // ISliderNotify
  virtual void OnSlide(int iId, int iPos, SRect* psThumb);  // 0x46AE20
  // IWinNotify
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x46AF10
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x46AED0
  virtual void OnWinActivate(SWinRef* pcRef, bool bOn);            // 0x46B280
  // IWinBtnNotify
  virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);  // 0x46AE90

  void Setup();   // 0x46A7A0
  void Layout();  // 0x46AFD0
  float GetCurve() const { return m_fCurve; }
  void UpdateCurve();  // 0x46B0F0

  CDxFVFBlock m_cBlock;       // +0x118
  int m_iFrame;               // +0x1C0 blocks in m_cBlock
  int m_iBack;                // +0x1C4
  int m_iTrack;               // +0x1C8
  int m_iThumb;               // +0x1CC
  int m_iGraphBack;           // +0x1D0
  CGfxList m_cCurve;          // +0x1D4
  SRect m_sGraph;             // +0x23C where it is drawn, on screen
  unsigned long m_dwTexture;  // +0x24C CtrlCfg1.tga
  BYTE m_abUnk250[8];
  float m_fCurve;        // +0x258 0.5 is straight, 0.25 square
  CWinSlider m_cSlider;  // +0x25C
  CDxEditBox m_cTitle;   // +0x4E4
  CDxWinBtn m_cClose;    // +0x710
};

#endif
