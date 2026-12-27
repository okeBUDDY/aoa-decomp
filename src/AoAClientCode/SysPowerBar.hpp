// The bar at the top of the systems window: what the ship's power plant gives,
// and the part of it that the other bars show
// (original: D:\dv\aoa\src\AoAClientCode\SysPowerBar.cpp). Placeholder names.
#ifndef SYSPOWERBAR_HPP
#define SYSPOWERBAR_HPP

#include "ShipSysBar.hpp"

// The markers of the power bar.
// VTABLE: AOA_2_8_0 0x59526C
class CPowerDividerMost : public CBarDivider  // : what the plant gives
{
 public:
  CPowerDividerMost() {
    m_cColors.Set(5, NULL);
    m_cColors[0].SetRGB(0xCA, 0xA6, 0x3A);
    m_cColors[1].SetRGB(0x7F, 0x80, 0x00);
    m_cColors[2].SetRGB(0x3F, 0x37, 0x2F);
    m_cColors[3].SetRGB(0x62, 0x4F, 0x0C);
    m_cColors[4].SetRGB(0x3D, 0x31, 0x07);
  }
  virtual bool ClearDirty();  // 0x432240
};
// VTABLE: AOA_2_8_0 0x5951E4
class CPowerDividerUsed
    : public CBarDivider  // : what the systems use, an arrow from below
{
 public:
  CPowerDividerUsed() {
    m_cColors.Set(4, NULL);
    m_cColors[0].SetRGB(0xFF, 0xE8, 0x17);
    m_cColors[1].SetRGB(0xA6, 0x97, 0x0E);
    m_cColors[2].SetRGB(0x4F, 0x48, 0x07);
    m_cColors[3].SetRGB(0x35, 0x2F, 0x28);
  }
  virtual bool ClearDirty();  // 0x432250
};
// VTABLE: AOA_2_8_0 0x59515C
class CPowerDividerWant
    : public CBarDivider  // : what they want, an arrow from above
{
 public:
  CPowerDividerWant() {
    m_cColors.Set(4, NULL);
    m_cColors[0].SetRGB(0x23, 0xC2, 0x00);
    m_cColors[1].SetRGB(0x17, 0x80, 0x00);
    m_cColors[2].SetRGB(0x2C, 0x4C, 0x25);
    m_cColors[3].SetRGB(0x35, 0x2F, 0x28);
  }
  virtual bool ClearDirty();  // 0x4323A0
};
// VTABLE: AOA_2_8_0 0x5950D4
class CPowerDividerVisMin
    : public CBarDivider  // : the left end of what the other bars show
{
 public:
  CPowerDividerVisMin() {
    m_cColors.Set(4, NULL);
    m_cColors[0].SetRGB(0x94, 0x8D, 0x00);
    m_cColors[1].SetRGB(0x35, 0x2F, 0x28);
    m_cColors[2].SetRGB(0x75, 0x6F, 0x00);
    m_cColors[3].SetRGB(0x50, 0x57, 0x50);
  }
  virtual bool ClearDirty();  // 0x4324C0
};
// VTABLE: AOA_2_8_0 0x59504C
class CPowerDividerVisMax : public CBarDivider  // : the right end
{
 public:
  CPowerDividerVisMax() {
    m_cColors.Set(4, NULL);
    m_cColors[0].SetRGB(0x94, 0x8D, 0x00);
    m_cColors[1].SetRGB(0x35, 0x2F, 0x28);
    m_cColors[2].SetRGB(0x75, 0x6F, 0x00);
    m_cColors[3].SetRGB(0x50, 0x57, 0x50);
  }
  virtual bool ClearDirty();  // 0x432740
};
// VTABLE: AOA_2_8_0 0x594FC4
class CPowerDividerRange
    : public CBarDivider  // : the part between the two ends
{
 public:
  CPowerDividerRange() {
    m_cColors.Set(2, NULL);
    m_cColors[0].SetRGB(0x46, 0x4C, 0x46);
    m_cColors[1].SetRGB(0x35, 0x2F, 0x28);
  }
  virtual bool ClearDirty();  // 0x4329C0
};

// The colours of the power bar
#define POWERBAR_GROUND 0
#define POWERBAR_FRAME 1
#define POWERBAR_FRAME_INNER 2
#define POWERBAR_SIDES 3

// VTABLE: AOA_2_8_0 0x594F1C CShipSysView
// VTABLE: AOA_2_8_0 0x594F38 CGfxWinBase
class CSysPowerBar
    : public CShipSysBar  // 0x1D0 bytes, vtables 0x594F38 and 0x594F1C
{
 public:
  // the markers (ceVisMin and ceVisMax are the original's names)
  enum {
    ceVisMost,
    ceVisUsed,
    ceVisWant,
    ceVisRange,
    ceVisMin,
    ceVisMax,
    ceNumVis
  };

  CSysPowerBar();  // 0x430CF0
  // implicit destructor 0x430E20
  virtual bool DrawBackground();  // slot 4 0x431B50 draws the ground
  virtual bool ClearDirty();      // slot 5 0x432230
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bRedraw);  // slot 15 0x431A80
  virtual void OnChildMoved(CGfxWinBase* pcChild, int iX,
                            int iY);  // slot 17 0x431820 a marker was dragged
  virtual void InitDividers();        // slot 34 0x430E30

  // CShipSysView
  virtual void OnState(SShipSystemState* psState);  // 0x4315C0

  void SetPowerRange(float fMin, float fMax);  // 0x431440

  float m_fVisMin;  // +0x1C8 what the other bars show
  float m_fVisMax;  // +0x1CC
};

typedef char CSysPowerBarSizeCheck[sizeof(CSysPowerBar) == 0x1D0 ? 1 : -1];

#endif
