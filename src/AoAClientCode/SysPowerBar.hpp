// The bar at the top of the systems window: what the ship's power plant gives,
// and the part of it that the other bars show
// (original: D:\dv\aoa\src\AoAClientCode\SysPowerBar.cpp). Placeholder names.
#ifndef SYSPOWERBAR_HPP
#define SYSPOWERBAR_HPP

#include "ShipSysBar.hpp"

// The markers of the power bar.
// VTABLE: AOA_2_8_0 0x59526c
class CPowerDividerMost : public CBarDivider // : what the plant gives
{
public:
    CPowerDividerMost()
    {
        m_cColors.Set(5, NULL);
        m_cColors[0].SetRGB(0xca, 0xa6, 0x3a);
        m_cColors[1].SetRGB(0x7f, 0x80, 0x00);
        m_cColors[2].SetRGB(0x3f, 0x37, 0x2f);
        m_cColors[3].SetRGB(0x62, 0x4f, 0x0c);
        m_cColors[4].SetRGB(0x3d, 0x31, 0x07);
    }
    virtual bool ClearDirty();                                  // 0x432240
};
// VTABLE: AOA_2_8_0 0x5951e4
class CPowerDividerUsed : public CBarDivider // : what the systems use, an arrow from below
{
public:
    CPowerDividerUsed()
    {
        m_cColors.Set(4, NULL);
        m_cColors[0].SetRGB(0xff, 0xe8, 0x17);
        m_cColors[1].SetRGB(0xa6, 0x97, 0x0e);
        m_cColors[2].SetRGB(0x4f, 0x48, 0x07);
        m_cColors[3].SetRGB(0x35, 0x2f, 0x28);
    }
    virtual bool ClearDirty();                                  // 0x432250
};
// VTABLE: AOA_2_8_0 0x59515c
class CPowerDividerWant : public CBarDivider // : what they want, an arrow from above
{
public:
    CPowerDividerWant()
    {
        m_cColors.Set(4, NULL);
        m_cColors[0].SetRGB(0x23, 0xc2, 0x00);
        m_cColors[1].SetRGB(0x17, 0x80, 0x00);
        m_cColors[2].SetRGB(0x2c, 0x4c, 0x25);
        m_cColors[3].SetRGB(0x35, 0x2f, 0x28);
    }
    virtual bool ClearDirty();                                  // 0x4323a0
};
// VTABLE: AOA_2_8_0 0x5950d4
class CPowerDividerVisMin : public CBarDivider // : the left end of what the other bars show
{
public:
    CPowerDividerVisMin()
    {
        m_cColors.Set(4, NULL);
        m_cColors[0].SetRGB(0x94, 0x8d, 0x00);
        m_cColors[1].SetRGB(0x35, 0x2f, 0x28);
        m_cColors[2].SetRGB(0x75, 0x6f, 0x00);
        m_cColors[3].SetRGB(0x50, 0x57, 0x50);
    }
    virtual bool ClearDirty();                                  // 0x4324c0
};
// VTABLE: AOA_2_8_0 0x59504c
class CPowerDividerVisMax : public CBarDivider // : the right end
{
public:
    CPowerDividerVisMax()
    {
        m_cColors.Set(4, NULL);
        m_cColors[0].SetRGB(0x94, 0x8d, 0x00);
        m_cColors[1].SetRGB(0x35, 0x2f, 0x28);
        m_cColors[2].SetRGB(0x75, 0x6f, 0x00);
        m_cColors[3].SetRGB(0x50, 0x57, 0x50);
    }
    virtual bool ClearDirty();                                  // 0x432740
};
// VTABLE: AOA_2_8_0 0x594fc4
class CPowerDividerRange : public CBarDivider // : the part between the two ends
{
public:
    CPowerDividerRange()
    {
        m_cColors.Set(2, NULL);
        m_cColors[0].SetRGB(0x46, 0x4c, 0x46);
        m_cColors[1].SetRGB(0x35, 0x2f, 0x28);
    }
    virtual bool ClearDirty();                                  // 0x4329c0
};

// VTABLE: AOA_2_8_0 0x594f1c CShipSysView
// VTABLE: AOA_2_8_0 0x594f38 CGfxWinBase
class CSysPowerBar : public CShipSysBar                         // 0x1d0 bytes, vtables 0x594f38 and 0x594f1c
{
public:
    // the markers (ceVisMin and ceVisMax are the original's names)
    enum
    {
        ceVisMost,
        ceVisUsed,
        ceVisWant,
        ceVisRange,
        ceVisMin,
        ceVisMax,
        ceNumVis
    };

    CSysPowerBar();                                             // 0x430cf0
    // implicit destructor 0x430e20
    virtual bool DrawBackground();                              // slot 4 0x431b50 draws the ground
    virtual bool ClearDirty();                                  // slot 5 0x432230
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x431a80
    virtual void OnChildMoved(CGfxWinBase* pcChild, int iX, int iY);    // slot 17 0x431820 a marker was dragged
    virtual void InitDividers();                                // slot 34 0x430e30

    // CShipSysView
    virtual void OnState(SShipSystemState* psState);            // 0x4315c0

    void SetPowerRange(float fMin, float fMax);                 // 0x431440

    float m_fVisMin;                    // +0x1c8 what the other bars show
    float m_fVisMax;                    // +0x1cc
};

typedef char CSysPowerBarSizeCheck[sizeof(CSysPowerBar) == 0x1d0 ? 1 : -1];

#endif
