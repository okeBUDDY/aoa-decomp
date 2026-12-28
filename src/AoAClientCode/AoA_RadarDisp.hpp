// The radar with its disposition buttons, and the bar that shows how far off
// the ships are (original: D:\dv\aoa\src\AoAClientCode\AoA_RadarDisp.cpp,
// 0x414090-0x41710F). CRadarDisplay and CRangeDisplay are the original's names
// (log text).
#ifndef AOA_RADARDISP_HPP
#define AOA_RADARDISP_HPP

#include <math.h>
#include "AoAGame.h"
#include "DxSurface.hpp"
#include "GfxColor.hpp"
#include "GfxWinBtn.hpp"
#include "Point.hpp"
#include "VarArray.hpp"

// VTABLE: AOA_2_8_0 0x593F2C IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x593F3C IGfxBtnListener
// VTABLE: AOA_2_8_0 0x593F4C CGfxWinBase
class CRadarDisplay : public CGfxWinBase,
                      public IGfxBtnListener,
                      public IGfxBtnDrawNotify {
 public:
  enum { ceNumBtns = 5, ceMaxDisposition = 5 };
  CRadarDisplay();                // 0x4145C0
  virtual ~CRadarDisplay();       // slot 0 0x4149B0 (0x414990 deleting)
  virtual bool DrawBackground();  // slot 4 0x414AB0
  virtual bool DrawContent();     // slot 5 0x414B30
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);                 // slot 15 0x414B50
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x414BA0
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x414EE0

  // IGfxBtnListener: the buttons show and hide the marks of a disposition
  virtual void OnPress(unsigned long dwTag);    // 0x415530
  virtual void OnRelease(unsigned long dwTag);  // 0x415550
  // IGfxBtnDrawNotify
  virtual void OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient);  // 0x415570
  virtual void OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                              SRect* prcClient);  // 0x4155F0
  virtual void OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                           SRect* prcClient);  // 0x4156A0

  void SetTargets(CAOATarget* pcTargets) { m_pcTargets = pcTargets; }
  int GetFrontRadius() const { return m_iFrontRadius; }
  int GetSideRadius() const { return m_iSideRadius; }
  int GetRingWidth() const { return m_iRingWidth; }
  void UpdateBtns();  // 0x414A60
  // the two halves and the mark of each ship, the target with a frame
  void DrawShips();  // 0x415220

  CDxSurface* m_pcImgFrame;            // +0x134
  CVarArray<CGfxWinBtn*> m_apcBtns;    // +0x138
  CAOATarget* m_pcTargets;             // +0x14C
  SGfxPackedColor m_sBtnLight;         // +0x150
  SGfxPackedColor m_sUnusedDarkColor;  // +0x158
  SGfxPackedColor m_sUnusedGray;       // +0x160
  SGfxPackedColor m_sBtnEdge;          // +0x168
  SGfxPackedColor m_sBtnCorner;        // +0x170
  SRect m_rcUnusedPart;                // +0x178
  SRect m_rcBtns;                      // +0x188
  SRect m_rcFront;                     // +0x198 the round part of the picture
  SRect m_rcSide;                      // +0x1A8 the smaller one
  CPoint m_ptFront;                    // +0x1B8 their centres
  CPoint m_ptSide;                     // +0x1C0
  int m_iFrontRadius;                  // +0x1C8
  int m_iSideRadius;                   // +0x1CC
  int m_iRingWidth;                    // +0x1D0
  CVarArray<char> m_acReserved;        // +0x1D4 no bools, see StrParser.hpp
};

// VTABLE: AOA_2_8_0 0x593FD4 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x593FE4 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x593FF4 CGfxWinBase
class CRangeDisplay : public CGfxWinBase,
                      public IGfxBtnListener,
                      public IGfxBtnDrawNotify {
 public:
  // the two thumbs, and m_cColors: three of each
  enum { ceFar, ceNear, ceNumBtns };
  enum {
    ceFarFill,
    ceFarEdge,
    ceFarLine,
    ceNearFill,
    ceNearEdge,
    ceNearLine,
    ceNumColors
  };

  CRangeDisplay();                // 0x415830
  virtual ~CRangeDisplay();       // slot 0 0x415B00 (0x415AE0 deleting)
  virtual bool DrawBackground();  // slot 4 0x415C00
  virtual bool DrawContent();     // slot 5 0x415C80
  virtual CGfxWinBase* MouseHit(CGameWndMgr* pcMouse);  // slot 6 0x415E50
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);  // slot 15 0x414B50 (folded)
  virtual void OnChildMoved(CGfxWinBase* pcChild, int,
                            int);  // slot 17 0x416F00 a thumb was moved
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x415E70
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x416550

  // IGfxBtnDrawNotify: the thumbs
  virtual void OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient);  // 0x4169A0
  virtual void OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                              SRect* prcClient);  // 0x416C40
  virtual void OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                           SRect* prcClient);  // 0x416C60

  void SetRange(int iNear, int iFar);  // 0x416450
  void DrawShips();                    // 0x4166C0
  // where iRange is on a bar of iHeight pixels: a square root scale, the far
  // end on top
  int GetRangePos(int iRange, int iHeight) {
    if (iRange > m_iMaxRange) iRange = m_iMaxRange;
    double dDiff = sqrt((double)iRange) - sqrt((double)m_iMaxRange);
    dDiff *= dDiff;
    dDiff *= iHeight;
    dDiff /= m_iMaxRange;
    return (int)dDiff;
  }
  // and the range at a place
  int GetPosRange(int iPos, int iHeight) {
    double dDiff = sqrt((double)m_iMaxRange) -
                   sqrt((double)((iHeight - iPos) * m_iMaxRange) / iHeight);
    return (int)(dDiff * dDiff);
  }

  CDxSurface* m_pcImgFrame;              // +0x134 owned
  CVarArray<CGfxWinBtn*> m_apcBtns;      // +0x138
  SGfxPackedColor m_sUnusedGreen;        // +0x14C
  CVarArray<SGfxPackedColor> m_cColors;  // +0x154
  DWORD m_dwText;                // +0x168 the range while a thumb is held
  SRect m_rcBar;                 // +0x16C
  SRect m_rcBtns;                // +0x17C
  bool m_bHeld;                  // +0x18C the left button is down
  int m_iMaxRange;               // +0x190
  int m_iNear;                   // +0x194
  int m_iFar;                    // +0x198
  int m_iOverlap;                // +0x19C
  int m_iFarPos;                 // +0x1A0 of the thumbs on the window
  int m_iNearPos;                // +0x1A4
  DWORD m_dwGround;              // +0x1A8 the color behind the bar
  CVarArray<DWORD> m_adwCounts;  // +0x1AC ships drawn on each line
};

#endif
