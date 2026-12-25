// A ship system's row in the systems window: its name, its bar and the
// buttons that move it up and down
// (original: D:\dv\aoa\src\AoAClientCode\ShipSysBarFrame.cpp). Placeholder names.
#ifndef SHIPSYSBARFRAME_HPP
#define SHIPSYSBARFRAME_HPP

#include "../GfxCode/GfxTxtWin.hpp"
#include "../GfxCode/GfxWinBtn.hpp"
#include "ShipSysBar.hpp"

// A small arrow button.
class CShipSysArrowBtn : public CGfxWinBtn                      // 0x198 bytes, vtable 0x594bf8
{
public:
    CShipSysArrowBtn(const CStr& rcName, bool bUp)
    {
        Init();
        m_cText = rcName.Str();
        m_bUp = bUp;
    }
    void SetToggle(bool b) { m_bToggle = b; }
    void SetRepeat(bool b) { m_bRepeat = b; }
    virtual void Init();                                        // slot 1 0x42b920
    virtual void DrawDown();                                    // slot 34 0x42b9c0
    virtual void DrawUp();                                      // slot 35 0x42bea0
    virtual void DrawHover() { DrawUp(); }                      // slot 37 0x42eeb0

    CVarArray<SGfxColor> m_cColors;     // +0x180
    bool                 m_bUp;         // +0x194 points up
};

// A framed text.
class CShipSysText : public CGfxTxtWin                          // 0x188 bytes, vtable 0x594ca0
{
public:
    CShipSysText(const CStr& rcName)
    {
        Init();
        m_cText = rcName.Str();
    }
    virtual void Init();                                        // slot 1 0x42c410
    virtual bool Unknown4();                                    // slot 4 0x42c520 draws the border
    virtual bool ClearDirty();                                  // slot 5 0x42c830

    CVarArray<SGfxColor> m_cColors;     // +0x174
};

class CShipSysBarFrame : public CGfxWinBase, public CShipSysView    // 0x1c8 bytes, vtables 0x594d34 and 0x594dc0
{
public:
    // the windows in it
    enum
    {
        cePartName,
        cePartBar,
        cePartOrder,
        cePartUp,
        cePartDown,
        ceNumParts
    };
    // the gaps and widths, from the left
    enum
    {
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

    CShipSysBarFrame(CShipSystem* pcSystem);                    // 0x42c8a0
    virtual ~CShipSysBarFrame() {}                              // 0x42cc10
    virtual bool Unknown4();                                    // slot 4 0x42d380 draws the focus frame
    virtual bool ClearDirty();                                  // slot 5 0x42d680
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x42d7d0
    virtual void Unknown19(CGfxWinBase* pcChild);               // slot 19 0x42d290 a button was pressed
    virtual void Focus();                                       // slot 24 0x42d320
    virtual void Unfocus(bool bChildOnly);                      // slot 25 0x42d350
    virtual void InitParts();                                   // slot 34 0x42cd20

    // CShipSysView
    virtual void OnUpdate(int iWhat);                           // 0x42d1f0
    virtual void OnState(SShipSystemState* psState);            // 0x42d270

    void Setup();                                               // 0x42ca60
    void SetRange(float fMin, float fMax);                      // 0x42d2e0
    void SetOrder(int iOrder);                                  // 0x42d9e0

    CGfxWinBase* GetPart(int iPart) { return m_cParts[iPart]; }
    void SetPart(int iPart, CGfxWinBase* pcPart) { m_cParts[iPart] = pcPart; }
    void SetPowerBar(CShipSysBar* pcBar) { m_pcPowerBar = pcBar; }
    CShipSysBar* GetBar() { return (CShipSysBar*)m_cParts[cePartBar]; }

    CVarArray<CGfxWinBase*> m_cParts;   // +0x13c
    CVarArray<int>   m_cWidths;         // +0x150
    int              m_iUnk164;         // +0x164
    float            m_fMin;            // +0x168
    float            m_fMax;            // +0x16c
    SShipSystemState m_sState;          // +0x170
    CShipSysBar*     m_pcPowerBar;      // +0x19c
    CVarArray<int>   m_cUnk1a0;         // +0x1a0
    CVarArray<SGfxColor> m_cColors;     // +0x1b4
};

typedef char CShipSysBarFrameSizeCheck[sizeof(CShipSysBarFrame) == 0x1c8 && sizeof(CShipSysArrowBtn) == 0x198
                                       && sizeof(CShipSysText) == 0x188 ? 1 : -1];

#endif
