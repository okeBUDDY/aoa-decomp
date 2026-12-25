// The bars that show and set the state of a ship system
// (original: D:\dv\aoa\src\AoAClientCode\ShipSysBar.hpp). Placeholder names.
#ifndef SHIPSYSBAR_HPP
#define SHIPSYSBAR_HPP

#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/PtrDList.hpp"
#include "../UtilCode/Rect.hpp"
#include "../GfxCode/GfxColor.hpp"
#include "../GfxCode/GfxWinBase.hpp"
#include "AoAGame.h"
#include "../AoADBaseCode/AoA_ShipSystem.hpp"
#include "../AoAIncludeCode/GameView.hpp"

// A view on a ship system.
class CShipSysView : public CLinkedView<CShipSystem>            // vtable 0x594878
{
public:
    virtual void OnUpdate(int iWhat) = 0;                       // slot 5
    virtual void OnState(SShipSystemState* psState) = 0;        // slot 6

    CShipSystem* GetLinkToBase() { return m_pcLinker ? (CShipSystem*)m_pcLinker->m_pcSelf : NULL; }
};

// A marker on a bar, drawn in a few colours (vtable 0x594b54).
class CBarDivider : public CGfxWinBase                          // 0x140 bytes
{
public:
    CBarDivider();                                              // 0x42a4b0
    virtual ~CBarDivider();                                     // 0x42a580
    virtual bool ClearDirty() { return CGfxWinBase::ClearDirty(); }     // slot 5 0x4ea110

    int GetX() const { return m_rcWin.left + m_iOffX; }
    // keeps the marker between two places
    void SetMinX(int iX) { m_rcLimits.left = iX; m_bLimitX = true; }
    void SetMaxX(int iX) { m_rcLimits.right = iX; m_bLimitX = true; }

    CVarArray<SGfxColor> m_cColors;     // +0x12c
};

// The markers of a bar.
class CBarDividerMin : public CBarDivider                       // vtable 0x594acc
{
public:
    CBarDividerMin()
    {
        m_cColors.Set(2, NULL);
        m_cColors[0].SetRGB(0xa0, 0x17, 0x0d);
        m_cColors[1].SetRGB(0x34, 0x36, 0x4a);
    }
    virtual bool ClearDirty();                                  // 0x42a930
};
class CBarDividerMax : public CBarDivider                       // vtable 0x594a44
{
public:
    CBarDividerMax()
    {
        m_cColors.Set(5, NULL);
        m_cColors[0].SetRGB(0xca, 0xa6, 0x3a);
        m_cColors[1].SetRGB(0x7f, 0x80, 0);
        m_cColors[2].SetRGB(0x3f, 0x37, 0x2f);
        m_cColors[3].SetRGB(0x62, 0x4f, 0x0c);
        m_cColors[4].SetRGB(0x3d, 0x31, 0x07);
    }
    virtual bool ClearDirty();                                  // 0x42a5f0
};
class CBarDividerWant : public CBarDivider                      // vtable 0x5949bc
{
public:
    CBarDividerWant()
    {
        m_cColors.Set(5, NULL);
        m_cColors[0].SetRGB(0x41, 0xe7, 0x0d);
        m_cColors[1].SetRGB(0x31, 0xb0, 0x09);
        m_cColors[2].SetRGB(0x20, 0x78, 0x06);
        m_cColors[3].SetRGB(0x16, 0x54, 0x04);
        m_cColors[4].SetRGB(0x3d, 0x31, 0x07);
    }
    virtual bool ClearDirty();                                  // 0x42a790
};
class CBarDividerLevel : public CBarDivider                     // vtable 0x594934
{
public:
    CBarDividerLevel()
    {
        m_cColors.Set(3, NULL);
        m_cColors[0].SetRGB(0x70, 0x70, 0x70);
        m_cColors[1].SetRGB(0x54, 0x54, 0x54);
        m_cColors[2].SetRGB(0x22, 0x1b, 0x04);
        SetOffset(2, 0);
    }
    virtual bool ClearDirty();                                  // 0x42a9c0
};
class CBarDividerPower : public CBarDivider                     // vtable 0x5948ac
{
public:
    CBarDividerPower()
    {
        m_cColors.Set(3, NULL);
        m_cColors[0].SetRGB(0x70, 0x70, 0x70);
        m_cColors[1].SetRGB(0x54, 0x54, 0x54);
        m_cColors[2].SetRGB(0x22, 0x1b, 0x04);
    }
    virtual bool ClearDirty();                                  // 0x42ab20
};

typedef CPtrDataList<CBarDivider> CBarDividerList;

class CShipSysBar : public CGfxWinBase, public CShipSysView     // 0x1c8 bytes, vtables 0x5947d0 and 0x59485c
{
public:
    // the markers
    enum
    {
        ceDivMin,
        ceDivMax,
        ceDivWant,
        ceDivLevel,
        ceDivPower,
        ceNumDivs
    };

    CShipSysBar();                                              // 0x4284e0
    CShipSysBar(const CStr& rcName, CShipSystem* pcSystem);     // 0x4285f0
    virtual ~CShipSysBar();                                     // 0x428980
    virtual bool Unknown4();                                    // slot 4 0x4295b0 draws the ground
    virtual bool ClearDirty();                                  // slot 5 0x4298f0 draws the bar
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x42a1a0
    virtual void Unknown17(CGfxWinBase* pcChild, int iX, int iY);       // slot 17 0x42a2a0 a marker was dragged
    virtual void InitDividers();                                // slot 34 0x428b10

    // CShipSysView
    virtual void OnUpdate(int iWhat);                           // 0x429260
    virtual void OnState(SShipSystemState* psState);            // 0x4292e0

    void Setup();                                               // 0x4287c0

    int InnerHeight() { return ((SRect&)m_rcClient).GetHeight(); }
    int InnerWidth() { return ((SRect&)m_rcClient).GetWidth(); }
    // a place on the bar and the value it stands for
    float ToValue(int iPos)
    {
        if (InnerWidth() <= 0)
        {
#line 89 "D:\\dv\\aoa\\src\\AoAClientCode\\ShipSysBar.hpp"
            AOA_ASSERT(InnerWidth() > 0);
            return 0.0f;
        }
        return (float)iPos / ((SRect&)m_rcClient).GetRange() * (m_fMax - m_fMin) + m_fMin;
    }
    void SetLimits(float fMin, float fMax) { m_fMin = fMin; m_fMax = fMax; }
    int ToPos(float fValue)
    {
        return (int)((m_rcClient.right - m_rcClient.left) * ((fValue - m_fMin) / (m_fMax - m_fMin)) + 0.5);
    }
    // cuts a line down to the bar; false if nothing of it is left
    bool ClipLine(int& riX, int& riLen)
    {
        if (riX < m_rcClient.left)
        {
            riLen += riX - m_rcClient.left;
            if (riLen < 0)
                return false;
            riX = m_rcClient.left;
        }
        if (riX + riLen > m_rcClient.right)
            riLen = m_rcClient.right - riX + 1;
        if (riX + riLen < m_rcClient.left)
            riLen = m_rcClient.left - riX - 1;
        if (riX > m_rcClient.right)
            return false;
        return true;
    }
    // the same for a rectangle
    bool ClipRect(SRect* psRect)
    {
        if (psRect->right > m_rcClient.right)
            psRect->right = m_rcClient.right;
        if (psRect->left < m_rcClient.left)
            psRect->left = m_rcClient.left;
        return psRect->right >= psRect->left;
    }
    void SetRange(float fMin, float fMax) { m_fMin = fMin; m_fMax = fMax; }
    void SetPowerBar(CShipSysBar* pcBar) { m_pcPowerBar = pcBar; }
    CBarDivider* AddDivider() { return m_cDividers.AddNew()->GetItem(); }
    void AddDivider(CBarDivider* pcDivider) { m_cDividers.Add(pcDivider, true); }
    void SetDivFocus(int iDiv, bool b) { m_cDividerList[iDiv]->m_bCanFocus = b; }
    bool IsInside(int iX) { return iX <= m_rcClient.right && iX >= m_rcClient.left; }

    CVarArray<CBarDivider*> m_cDividerList;     // +0x13c (the original's name)
    CBarDividerList  m_cDividers;       // +0x150 owns them
    SShipSystemState m_sState;          // +0x160 what is shown
    float            m_fMin;            // +0x18c
    float            m_fMax;            // +0x190
    unsigned int     m_uDivWidth;       // +0x194
    DWORD            m_dwUnk198;        // +0x198
    CShipSysBar*     m_pcPowerBar;      // +0x19c
    CVarArray<int>   m_cPos;            // +0x1a0 where the markers are
    CVarArray<SGfxColor> m_cColors;     // +0x1b4
};

typedef char CShipSysBarSizeCheck[sizeof(CShipSysBar) == 0x1c8 && sizeof(CBarDivider) == 0x140 ? 1 : -1];

#endif
