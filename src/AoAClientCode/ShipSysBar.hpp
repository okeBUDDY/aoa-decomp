// The bars that show and set the state of a ship system
// (original: D:\dv\aoa\src\AoAClientCode\ShipSysBar.hpp).
#ifndef SHIPSYSBAR_HPP
#define SHIPSYSBAR_HPP

#include "AoAGame.h"
#include "AoA_ShipSystem.hpp"
#include "GameView.hpp"
#include "GfxColor.hpp"
#include "GfxWinBase.hpp"
#include "PtrDList.hpp"
#include "Rect.hpp"
#include "ShipSysView.hpp"
#include "VarArray.hpp"

// of the mark for the power it gets
#define POWER_LINE_COLOR 0xCAu, 0xA6u, 0x3Au
#define POWER_ENDS_COLOR 0x7Fu, 0x80u, 0u
#define POWER_DIM_LINE_COLOR 0x3Fu, 0x37u, 0x2Fu
#define POWER_DIM_ENDS_COLOR 0x62u, 0x4Fu, 0x0Cu
#define WANT_LINE_COLOR 0x41u, 0xE7u, 0x0Du  // for the power that is wanted
#define WANT_ENDS_COLOR 0x31u, 0xB0u, 0x09u
#define WANT_DIM_LINE_COLOR 0x20u, 0x78u, 0x06u
#define WANT_DIM_ENDS_COLOR 0x16u, 0x54u, 0x04u
#define BARMARK_UNUSED_COLOR 0x3Du, 0x31u, 0x07u
#define LEVEL_LINE_COLOR 0xA0u, 0x17u, 0x0Du
#define LEVEL_EDGE_COLOR 0x34u, 0x36u, 0x4Au
#define LIMIT_NEAR_COLOR 0x70u, 0x70u, 0x70u  // for the least and the most
#define LIMIT_FAR_COLOR 0x54u, 0x54u, 0x54u
#define LIMIT_NOTCHES_COLOR 0x22u, 0x1Bu, 0x04u

// A marker on a bar, drawn in a few colors.
// VTABLE: AOA_2_8_0 0x594B54
class CBarDivider : public CGfxWinBase  // 0x140 bytes
{
 public:
  CBarDivider();               // 0x42A4B0
  virtual ~CBarDivider();      // 0x42A580
  virtual bool DrawContent();  // slot 5 0x4EA110

  int GetX() const { return m_rcWin.left + m_iOffX; }
  // keeps the marker between two places
  void SetMinX(int iX) {
    m_rcLimits.left = iX;
    m_bLimitX = true;
  }
  void SetMaxX(int iX) {
    m_rcLimits.right = iX;
    m_bLimitX = true;
  }

  CVarArray<SGfxColor> m_cColors;  // +0x12C
};

// The markers of a bar.
#define BAR_MARK_WIDTH 5u
#define BAR_MARK_MAX_X 1000  // until the bar's size is known

// The colors of the markers: a line with thicker ends
#define BARMARK_LINE 0u
#define BARMARK_ENDS 1u
#define BARMARK_DIM_LINE 2u  // for the power that is only wanted
#define BARMARK_DIM_ENDS 3u
#define BARMARK_UNUSED 4u
#define BARMARK_COLORS 5u
// of the level
#define LEVELMARK_LINE 0u
#define LEVELMARK_UNUSED 1u
#define LEVELMARK_COLORS 2u
// of the least and the most: two lines beside each other
#define LIMITMARK_NEAR 0u
#define LIMITMARK_FAR 1u
#define LIMITMARK_NOTCHES 2u
#define LIMITMARK_COLORS 3u
// VTABLE: AOA_2_8_0 0x594A44
class CBarDividerPower : public CBarDivider {
 public:
  CBarDividerPower() {
    m_cColors.Set(BARMARK_COLORS, NULL);
    m_cColors[BARMARK_LINE].SetRGB(POWER_LINE_COLOR);
    m_cColors[BARMARK_ENDS].SetRGB(POWER_ENDS_COLOR);
    m_cColors[BARMARK_DIM_LINE].SetRGB(POWER_DIM_LINE_COLOR);
    m_cColors[BARMARK_DIM_ENDS].SetRGB(POWER_DIM_ENDS_COLOR);
    m_cColors[BARMARK_UNUSED].SetRGB(BARMARK_UNUSED_COLOR);
  }
  virtual bool DrawContent();  // 0x42A5F0
};
// VTABLE: AOA_2_8_0 0x5949BC
class CBarDividerWant : public CBarDivider {
 public:
  CBarDividerWant() {
    m_cColors.Set(BARMARK_COLORS, NULL);
    m_cColors[BARMARK_LINE].SetRGB(WANT_LINE_COLOR);
    m_cColors[BARMARK_ENDS].SetRGB(WANT_ENDS_COLOR);
    m_cColors[BARMARK_DIM_LINE].SetRGB(WANT_DIM_LINE_COLOR);
    m_cColors[BARMARK_DIM_ENDS].SetRGB(WANT_DIM_ENDS_COLOR);
    m_cColors[BARMARK_UNUSED].SetRGB(BARMARK_UNUSED_COLOR);
  }
  virtual bool DrawContent();  // 0x42A790
};
// VTABLE: AOA_2_8_0 0x594ACC
class CBarDividerLevel : public CBarDivider {
 public:
  CBarDividerLevel() {
    m_cColors.Set(LEVELMARK_COLORS, NULL);
    m_cColors[LEVELMARK_LINE].SetRGB(LEVEL_LINE_COLOR);
    m_cColors[LEVELMARK_UNUSED].SetRGB(LEVEL_EDGE_COLOR);
  }
  virtual bool DrawContent();  // 0x42A930
};
// VTABLE: AOA_2_8_0 0x594934
class CBarDividerMin : public CBarDivider {
 public:
  CBarDividerMin() {
    m_cColors.Set(LIMITMARK_COLORS, NULL);
    m_cColors[LIMITMARK_NEAR].SetRGB(LIMIT_NEAR_COLOR);
    m_cColors[LIMITMARK_FAR].SetRGB(LIMIT_FAR_COLOR);
    m_cColors[LIMITMARK_NOTCHES].SetRGB(LIMIT_NOTCHES_COLOR);
    SetOffset(BAR_MARK_WIDTH / 2u, 0);
  }
  virtual bool DrawContent();  // 0x42A9C0
};
// VTABLE: AOA_2_8_0 0x5948AC
class CBarDividerMax : public CBarDivider {
 public:
  CBarDividerMax() {
    m_cColors.Set(LIMITMARK_COLORS, NULL);
    m_cColors[LIMITMARK_NEAR].SetRGB(LIMIT_NEAR_COLOR);
    m_cColors[LIMITMARK_FAR].SetRGB(LIMIT_FAR_COLOR);
    m_cColors[LIMITMARK_NOTCHES].SetRGB(LIMIT_NOTCHES_COLOR);
  }
  virtual bool DrawContent();  // 0x42AB20
};

typedef CPtrDataList<CBarDivider> CBarDividerList;

// The colors of a bar
#define SYSBAR_GROUND 0u
#define SYSBAR_FRAME 1u
// the .._UNUSED ones are set, but nothing uses them
#define SYSBAR_SIDES_UNUSED 2u
#define SYSBAR_SAND_UNUSED 3u
#define SYSBAR_LEVEL_LEFT 4u   // the level up to the power it gets, from
#define SYSBAR_LEVEL_RIGHT 5u  // to
#define SYSBAR_OVER_LEFT 6u    // the level above it, from
#define SYSBAR_OVER_RIGHT 7u   // to
#define SYSBAR_GROOVE 8u  // below the least value, and lines above and below
#define SYSBAR_LEVEL_LINE_UNUSED 9u
#define SYSBAR_LEVEL_EDGE 10u
#define SYSBAR_WANTED 11u  // from the power it gets to what is wanted
#define SYSBAR_SPARE 12u   // from there to the most
#define SYSBAR_POWER 13u   // from the least value to the power it gets
#define SYSBAR_YELLOW_UNUSED 14u
#define SYSBAR_WANT_LINE_UNUSED 15u
#define SYSBAR_TEAL_UNUSED 16u
#define SYSBAR_COLORS 17u

// VTABLE: AOA_2_8_0 0x5947D0 CGfxWinBase
// VTABLE: AOA_2_8_0 0x59485C CShipSysView
class CShipSysBar
    : public CGfxWinBase,
      public CShipSysView  // 0x1C8 bytes, vtables 0x5947D0 and 0x59485C
{
 public:
  // the markers
  enum { ceDivMin, ceDivMax, ceDivWant, ceDivLevel, ceDivPower, ceNumDivs };

  CShipSysBar();                                           // 0x4284E0
  CShipSysBar(const CStr& rcName, CShipSystem* pcSystem);  // 0x4285F0
  virtual ~CShipSysBar();                                  // 0x428980
  virtual bool DrawBackground();  // slot 4 0x4295B0 draws the ground
  virtual bool DrawContent();     // slot 5 0x4298F0 draws the bar
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);  // slot 15 0x42A1A0
  virtual void OnChildMoved(CGfxWinBase* pcChild, int iX,
                            int iY);  // slot 17 0x42A2A0 a marker was dragged
  virtual void InitDividers();        // slot 34 0x428B10

  // CShipSysView
  virtual void OnUpdate(int iWhat);                 // 0x429260
  virtual void OnState(SShipSystemState* psState);  // 0x4292E0

  void Setup();  // 0x4287C0

  int InnerHeight() { return m_rcClient.GetHeight(); }
  int InnerWidth() { return m_rcClient.GetWidth(); }
  // a place on the bar and the value it stands for
  float ToValue(int iPos) {
    if (InnerWidth() <= 0) {
#line 89 "D:\\dv\\aoa\\src\\AoAClientCode\\ShipSysBar.hpp"
#if AOA_VERSION >= AOA_2_9_2
#line 89 "C:\\dv\\aoa\\src\\AoAClientCode\\ShipSysBar.hpp"
#endif
#line 89
      AOA_ASSERT(InnerWidth() > 0);
      return 0.0f;
    }
    return (float)iPos / m_rcClient.GetRange() * (m_fMax - m_fMin) + m_fMin;
  }
  int ToPos(float fValue) {
    return (int)(m_rcClient.GetRange() *
                     ((fValue - m_fMin) / (m_fMax - m_fMin)) +
                 0.5);
  }
  // cuts a line down to the bar; false if nothing of it is left
  bool ClipLine(int& riX, int& riLen) {
    if (riX < m_rcClient.left) {
      riLen += riX - m_rcClient.left;
      if (riLen < 0) return false;
      riX = m_rcClient.left;
    }
    if (riX + riLen > m_rcClient.right) riLen = m_rcClient.right - riX + 1;
    if (riX + riLen < m_rcClient.left) riLen = m_rcClient.left - riX - 1;
    if (riX > m_rcClient.right) return false;
    return true;
  }
  // the same for a rectangle
  bool ClipRect(SRect* psRect) {
    if (psRect->right > m_rcClient.right) psRect->right = m_rcClient.right;
    if (psRect->left < m_rcClient.left) psRect->left = m_rcClient.left;
    return psRect->right >= psRect->left;
  }
  void SetRange(float fMin, float fMax) {
    m_fMin = fMin;
    m_fMax = fMax;
  }
  void SetPowerBar(CShipSysBar* pcBar) { m_pcPowerBar = pcBar; }
  CBarDivider* AddDivider() { return m_cDividers.AddItem(); }
  void AddDivider(CBarDivider* pcDivider) { m_cDividers.AddItem(pcDivider); }
  void SetDivFocus(int iDiv, bool b) { m_cDividerList[iDiv]->m_bCanFocus = b; }
  bool IsInside(int iX) {
    return iX <= m_rcClient.right && iX >= m_rcClient.left;
  }

  CVarArray<CBarDivider*> m_cDividerList;  // +0x13C (the original's name)
  CBarDividerList m_cDividers;             // +0x150 owns them
  SShipSystemState m_sState;               // +0x160 what is shown
  float m_fMin;                            // +0x18C
  float m_fMax;                            // +0x190
  unsigned int m_uDivWidth;                // +0x194
  DWORD m_dwUnused;                        // +0x198
  CShipSysBar* m_pcPowerBar;               // +0x19C
  CVarArray<int> m_cPos;                   // +0x1A0 where the markers are
  CVarArray<SGfxColor> m_cColors;          // +0x1B4
};

typedef char CShipSysBarSizeCheck
    [sizeof(CShipSysBar) == 0x1C8u && sizeof(CBarDivider) == 0x140u ? 1 : -1];

#endif
