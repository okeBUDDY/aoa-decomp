// A ship system's row in the systems window: its name, its bar and the
// buttons that move it up and down
// (original: D:\dv\aoa\src\AoAClientCode\ShipSysBarFrame.cpp).
#ifndef SHIPSYSBARFRAME_HPP
#define SHIPSYSBARFRAME_HPP

#include "GfxTxtWin.hpp"
#include "GfxWinBtn.hpp"
#include "ShipSysBar.hpp"

// The colors of an arrow button
#define ARROWBTN_BASE 0u  // the longest line
#define ARROWBTN_EDGE 1u
#define ARROWBTN_FACE 2u
#define ARROWBTN_FACE_DOWN 3u  // pressed
#define ARROWBTN_COLORS 4u

// A small arrow button.
// VTABLE: AOA_2_8_0 0x594BF8
class CShipSysArrowBtn : public CGfxWinBtn  // 0x198 bytes
{
 public:
  CShipSysArrowBtn(const CStr& rcName, bool bUp);
  virtual void Init();                    // slot 1 0x42B920
  virtual void DrawDown();                // slot 34 0x42B9C0
  virtual void DrawUp();                  // slot 35 0x42BEA0
  virtual void DrawHover() { DrawUp(); }  // slot 37 0x42EEB0

  CVarArray<SGfxColor> m_cColors;  // +0x180
  bool m_bUp;                      // +0x194 points up
};

// The colors of a text field
#define SYSTEXT_GROUND 0u
#define SYSTEXT_FRAME 1u
#define SYSTEXT_COLORS 2u

// A framed text.
// VTABLE: AOA_2_8_0 0x594CA0
class CShipSysText : public CGfxTxtWin  // 0x188 bytes
{
 public:
  CShipSysText(const CStr& rcName);
  virtual void Init();            // slot 1 0x42C410
  virtual bool DrawBackground();  // slot 4 0x42C520 draws the border
  virtual bool DrawContent();     // slot 5 0x42C830

  CVarArray<SGfxColor> m_cColors;  // +0x174
};

// The colors of a row
#define SYSROW_GROUND 0u
#define SYSROW_FRAME 1u
#define SYSROW_LINES 2u  // between the parts
#define SYSROW_FOCUS 3u  // brackets around the row that has the focus
#define SYSROW_UNUSED_LIGHT 4u
#define SYSROW_UNUSED_GREEN 5u
#define SYSROW_COLORS 6u

// VTABLE: AOA_2_8_0 0x594D34 CGfxWinBase
// VTABLE: AOA_2_8_0 0x594DC0 CShipSysView
class CShipSysBarFrame
    : public CGfxWinBase,
      public CShipSysView  // 0x1C8 bytes, vtables 0x594D34 and 0x594DC0
{
 public:
  // the windows in it
  enum { cePartName, cePartBar, cePartOrder, cePartUp, cePartDown, ceNumParts };
  // the gaps and widths, from the left
  enum {
    ceGapName,
    ceGapBar,
    ceGapOrder,
    ceGapBtn1,
    ceGapBtn2,
    ceWidthName,
    ceWidthOrder,
    ceWidthBtn,
    ceNumWidths
  };

  CShipSysBarFrame();                       // a guess, see the .cpp
  CShipSysBarFrame(CShipSystem* pcSystem);  // 0x42C8A0
  virtual ~CShipSysBarFrame();              // 0x42CC10
  virtual bool DrawBackground();  // slot 4 0x42D380 draws the focus frame
  virtual bool DrawContent();     // slot 5 0x42D680
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);  // slot 15 0x42D7D0
  virtual void OnChildPressed(
      CGfxWinBase* pcChild);  // slot 19 0x42D290 a button was pressed
  virtual void Focus();       // slot 24 0x42D320
  virtual void Unfocus(bool bChildOnly);  // slot 25 0x42D350
  virtual void InitParts();               // slot 34 0x42CD20

  // CShipSysView
  virtual void OnUpdate(int iWhat);                 // 0x42D1F0
  virtual void OnState(SShipSystemState* psState);  // 0x42D270

  void Setup();                           // 0x42CA60
  void SetRange(float fMin, float fMax);  // 0x42D2E0
  void SetOrder(int iOrder);              // 0x42D9E0

  CGfxWinBase* GetPart(int iPart) { return m_cParts[iPart]; }
  void SetPart(int iPart, CGfxWinBase* pcPart) { m_cParts[iPart] = pcPart; }
  void SetPowerBar(CShipSysBar* pcBar) { m_pcPowerBar = pcBar; }
  CShipSysBar* GetBar() { return (CShipSysBar*)m_cParts[cePartBar]; }

  CVarArray<CGfxWinBase*> m_cParts;  // +0x13C
  CVarArray<int> m_cWidths;          // +0x150
  int m_iUnused;                     // +0x164
  float m_fMin;                      // +0x168
  float m_fMax;                      // +0x16C
  SShipSystemState m_sState;         // +0x170
  CShipSysBar* m_pcPowerBar;         // +0x19C
  CVarArray<int> m_cUnused;          // +0x1A0
  CVarArray<SGfxColor> m_cColors;    // +0x1B4
};

typedef char
    CShipSysBarFrameSizeCheck[sizeof(CShipSysBarFrame) == 0x1C8u &&
                                      sizeof(CShipSysArrowBtn) == 0x198u &&
                                      sizeof(CShipSysText) == 0x188u
                                  ? 1
                                  : -1];

#endif
