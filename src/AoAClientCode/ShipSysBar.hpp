// The bars that show and set the state of a ship system
// (original: D:\dv\aoa\src\AoAClientCode\ShipSysBar.hpp). Placeholder names.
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

// A marker on a bar, drawn in a few colours.
// VTABLE: AOA_2_8_0 0x594B54
class CBarDivider : public CGfxWinBase  // 0x140 bytes
{
 public:
  CBarDivider();              // 0x42A4B0
  virtual ~CBarDivider();     // 0x42A580
  virtual bool ClearDirty();  // slot 5 0x4EA110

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
// VTABLE: AOA_2_8_0 0x594A44
class CBarDividerPower : public CBarDivider {
 public:
  CBarDividerPower() {
    m_cColors.Set(5, NULL);
    m_cColors[0].SetRGB(0xCA, 0xA6, 0x3A);
    m_cColors[1].SetRGB(0x7F, 0x80, 0);
    m_cColors[2].SetRGB(0x3F, 0x37, 0x2F);
    m_cColors[3].SetRGB(0x62, 0x4F, 0x0C);
    m_cColors[4].SetRGB(0x3D, 0x31, 0x07);
  }
  virtual bool ClearDirty();  // 0x42A5F0
};
// VTABLE: AOA_2_8_0 0x5949BC
class CBarDividerWant : public CBarDivider {
 public:
  CBarDividerWant() {
    m_cColors.Set(5, NULL);
    m_cColors[0].SetRGB(0x41, 0xE7, 0x0D);
    m_cColors[1].SetRGB(0x31, 0xB0, 0x09);
    m_cColors[2].SetRGB(0x20, 0x78, 0x06);
    m_cColors[3].SetRGB(0x16, 0x54, 0x04);
    m_cColors[4].SetRGB(0x3D, 0x31, 0x07);
  }
  virtual bool ClearDirty();  // 0x42A790
};
// VTABLE: AOA_2_8_0 0x594ACC
class CBarDividerLevel : public CBarDivider {
 public:
  CBarDividerLevel() {
    m_cColors.Set(2, NULL);
    m_cColors[0].SetRGB(0xA0, 0x17, 0x0D);
    m_cColors[1].SetRGB(0x34, 0x36, 0x4A);
  }
  virtual bool ClearDirty();  // 0x42A930
};
// VTABLE: AOA_2_8_0 0x594934
class CBarDividerMin : public CBarDivider {
 public:
  CBarDividerMin() {
    m_cColors.Set(3, NULL);
    m_cColors[0].SetRGB(0x70, 0x70, 0x70);
    m_cColors[1].SetRGB(0x54, 0x54, 0x54);
    m_cColors[2].SetRGB(0x22, 0x1B, 0x04);
    SetOffset(2, 0);
  }
  virtual bool ClearDirty();  // 0x42A9C0
};
// VTABLE: AOA_2_8_0 0x5948AC
class CBarDividerMax : public CBarDivider {
 public:
  CBarDividerMax() {
    m_cColors.Set(3, NULL);
    m_cColors[0].SetRGB(0x70, 0x70, 0x70);
    m_cColors[1].SetRGB(0x54, 0x54, 0x54);
    m_cColors[2].SetRGB(0x22, 0x1B, 0x04);
  }
  virtual bool ClearDirty();  // 0x42AB20
};

typedef CPtrDataList<CBarDivider> CBarDividerList;

// The colours of a bar
#define SYSBAR_GROUND 0
#define SYSBAR_FRAME 1
#define SYSBAR_LEVEL_LEFT 4   // the level up to the power it gets, from
#define SYSBAR_LEVEL_RIGHT 5  // to
#define SYSBAR_OVER_LEFT 6    // the level above it, from
#define SYSBAR_OVER_RIGHT 7   // to
#define SYSBAR_GROOVE 8  // below the least value, and lines above and below
#define SYSBAR_LEVEL_EDGE 10
#define SYSBAR_WANTED 11  // from the power it gets to what is wanted
#define SYSBAR_SPARE 12   // from there to the most
#define SYSBAR_POWER 13   // from the least value to the power it gets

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
  virtual bool ClearDirty();      // slot 5 0x4298F0 draws the bar
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bRedraw);  // slot 15 0x42A1A0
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
      AOA_ASSERT(InnerWidth() > 0);
      return 0.0f;
    }
    return (float)iPos / m_rcClient.GetRange() * (m_fMax - m_fMin) + m_fMin;
  }
  void SetLimits(float fMin, float fMax) {
    m_fMin = fMin;
    m_fMax = fMax;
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
  DWORD m_dwUnk198;                        // +0x198
  CShipSysBar* m_pcPowerBar;               // +0x19C
  CVarArray<int> m_cPos;                   // +0x1A0 where the markers are
  CVarArray<SGfxColor> m_cColors;          // +0x1B4
};

typedef char CShipSysBarSizeCheck
    [sizeof(CShipSysBar) == 0x1C8 && sizeof(CBarDivider) == 0x140 ? 1 : -1];

#endif
