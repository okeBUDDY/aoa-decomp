// The bar at the top of the systems window: what the ship's power plant gives,
// and the part of it that the other bars show
// (original: D:\dv\aoa\src\AoAClientCode\SysPowerBar.cpp).
#ifndef SYSPOWERBAR_HPP
#define SYSPOWERBAR_HPP

#include "ShipSysBar.hpp"

// The markers of the power bar and their colors: an arrow
#define ARROWMARK_TIP 0u
#define ARROWMARK_MIDDLE 1u
#define ARROWMARK_LOWER 2u
#define ARROWMARK_BASE 3u
#define ARROWMARK_COLORS 4u
// and an end of the part that the other bars show
#define ENDMARK_CORE 0u
#define ENDMARK_EDGE 1u
#define ENDMARK_DARK 2u
#define ENDMARK_LIGHT 3u
#define ENDMARK_COLORS 4u
// the part between them
#define RANGEMARK_LINE 0u
#define RANGEMARK_EDGE 1u
#define RANGEMARK_COLORS 2u
#define USED_TIP_COLOR 0xFFu, 0xE8u, 0x17u  // of the arrow for the power in use
#define USED_MIDDLE_COLOR 0xA6u, 0x97u, 0x0Eu
#define USED_LOWER_COLOR 0x4Fu, 0x48u, 0x07u
#define WANT_TIP_COLOR 0x23u, 0xC2u, 0x00u  // for the power that is wanted
#define WANT_MIDDLE_COLOR 0x17u, 0x80u, 0x00u
#define WANT_LOWER_COLOR 0x2Cu, 0x4Cu, 0x25u
#define POWERBAR_INNER_COLOR 0x35u, 0x2Fu, 0x28u  // inner frame, marks' edges
#define END_CORE_COLOR 0x94u, 0x8Du, 0x00u
#define END_DARK_COLOR 0x75u, 0x6Fu, 0x00u
#define END_LIGHT_COLOR 0x50u, 0x57u, 0x50u
#define RANGE_LINE_COLOR 0x46u, 0x4Cu, 0x46u

// What the plant gives.
// VTABLE: AOA_2_8_0 0x59526C
class CPowerDividerMost : public CBarDivider {
 public:
  CPowerDividerMost() {
    m_cColors.Set(BARMARK_COLORS, NULL);
    m_cColors[BARMARK_LINE].SetRGB(POWER_LINE_COLOR);
    m_cColors[BARMARK_ENDS].SetRGB(POWER_ENDS_COLOR);
    m_cColors[BARMARK_DIM_LINE].SetRGB(POWER_DIM_LINE_COLOR);
    m_cColors[BARMARK_DIM_ENDS].SetRGB(POWER_DIM_ENDS_COLOR);
    m_cColors[BARMARK_UNUSED].SetRGB(BARMARK_UNUSED_COLOR);
  }
  virtual bool DrawContent();  // 0x432240
};
// What the systems use, an arrow from below.
// VTABLE: AOA_2_8_0 0x5951E4
class CPowerDividerUsed : public CBarDivider {
 public:
  CPowerDividerUsed() {
    m_cColors.Set(ARROWMARK_COLORS, NULL);
    m_cColors[ARROWMARK_TIP].SetRGB(USED_TIP_COLOR);
    m_cColors[ARROWMARK_MIDDLE].SetRGB(USED_MIDDLE_COLOR);
    m_cColors[ARROWMARK_LOWER].SetRGB(USED_LOWER_COLOR);
    m_cColors[ARROWMARK_BASE].SetRGB(POWERBAR_INNER_COLOR);
  }
  virtual bool DrawContent();  // 0x432250
};
// What they want, an arrow from above.
// VTABLE: AOA_2_8_0 0x59515C
class CPowerDividerWant : public CBarDivider {
 public:
  CPowerDividerWant() {
    m_cColors.Set(ARROWMARK_COLORS, NULL);
    m_cColors[ARROWMARK_TIP].SetRGB(WANT_TIP_COLOR);
    m_cColors[ARROWMARK_MIDDLE].SetRGB(WANT_MIDDLE_COLOR);
    m_cColors[ARROWMARK_LOWER].SetRGB(WANT_LOWER_COLOR);
    m_cColors[ARROWMARK_BASE].SetRGB(POWERBAR_INNER_COLOR);
  }
  virtual bool DrawContent();  // 0x4323A0
};
// The left end of what the other bars show.
// VTABLE: AOA_2_8_0 0x5950D4
class CPowerDividerVisMin : public CBarDivider {
 public:
  CPowerDividerVisMin() {
    m_cColors.Set(ENDMARK_COLORS, NULL);
    m_cColors[ENDMARK_CORE].SetRGB(END_CORE_COLOR);
    m_cColors[ENDMARK_EDGE].SetRGB(POWERBAR_INNER_COLOR);
    m_cColors[ENDMARK_DARK].SetRGB(END_DARK_COLOR);
    m_cColors[ENDMARK_LIGHT].SetRGB(END_LIGHT_COLOR);
  }
  virtual bool DrawContent();  // 0x4324C0
};
// The right end of what the other bars show.
// VTABLE: AOA_2_8_0 0x59504C
class CPowerDividerVisMax : public CBarDivider {
 public:
  CPowerDividerVisMax() {
    m_cColors.Set(ENDMARK_COLORS, NULL);
    m_cColors[ENDMARK_CORE].SetRGB(END_CORE_COLOR);
    m_cColors[ENDMARK_EDGE].SetRGB(POWERBAR_INNER_COLOR);
    m_cColors[ENDMARK_DARK].SetRGB(END_DARK_COLOR);
    m_cColors[ENDMARK_LIGHT].SetRGB(END_LIGHT_COLOR);
  }
  virtual bool DrawContent();  // 0x432740
};
// The part between the two ends.
// VTABLE: AOA_2_8_0 0x594FC4
class CPowerDividerRange : public CBarDivider {
 public:
  CPowerDividerRange() {
    m_cColors.Set(RANGEMARK_COLORS, NULL);
    m_cColors[RANGEMARK_LINE].SetRGB(RANGE_LINE_COLOR);
    m_cColors[RANGEMARK_EDGE].SetRGB(POWERBAR_INNER_COLOR);
  }
  virtual bool DrawContent();  // 0x4329C0
};

// The colors of the power bar
#define POWERBAR_GROUND 0u
#define POWERBAR_FRAME 1u
#define POWERBAR_FRAME_INNER 2u
#define POWERBAR_SIDES 3u
#define POWERBAR_UNUSED 4u
#define POWERBAR_COLORS 5u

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
  virtual bool DrawContent();     // slot 5 0x432230
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);  // slot 15 0x431A80
  virtual void OnChildMoved(CGfxWinBase* pcChild, int iX,
                            int iY);  // slot 17 0x431820 a marker was dragged
  virtual void InitDividers();        // slot 34 0x430E30

  // CShipSysView
  virtual void OnState(SShipSystemState* psState);  // 0x4315C0

  void SetPowerRange(float fMin, float fMax);  // 0x431440

  float m_fVisMin;  // +0x1C8 what the other bars show
  float m_fVisMax;  // +0x1CC
};

typedef char CSysPowerBarSizeCheck[sizeof(CSysPowerBar) == 0x1D0u ? 1 : -1];

#endif
