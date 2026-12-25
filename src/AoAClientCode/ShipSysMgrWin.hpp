// The window with a row for every ship system
// (original: D:\dv\aoa\src\AoAClientCode\ShipSysMgrWin.cpp). Placeholder names.
#ifndef SHIPSYSMGRWIN_HPP
#define SHIPSYSMGRWIN_HPP

#include "../GfxCode/GdiFont.hpp"
#include "ShipSysBarFrame.hpp"
#include "SysPowerBar.hpp"

class CGameWndMgr;

// The button that chooses which of the two orders is shown.
class CShipSysOrderBtn : public CGfxWinBtn                      // 0x194 bytes, vtable 0x594ddc
{
public:
    CShipSysOrderBtn(const CStr& rcName)
    {
        Init();
        m_cText = rcName.Str();
    }
    virtual void Init();                                        // slot 1 0x42db20
    virtual void DrawDown();                                    // slot 34 0x42dbe0
    virtual void DrawUp();                                      // slot 35 0x42e540
    virtual void DrawHover() { DrawUp(); }                      // slot 37 0x42eeb0

    CVarArray<SGfxColor> m_cColors;     // +0x180
};

class CShipSysMgrWin : public CGfxWinBase                       // 0x184 bytes, vtable 0x594e84
{
public:
    enum
    {
        ceTitleHeight = 20,     // above the first row
        ceRowHeight = 18,
        ceMinWidth = 220
    };

    CShipSysMgrWin();                                           // 0x42eec0
    virtual ~CShipSysMgrWin();                                  // 0x42f080
    virtual bool Unknown4();                                    // slot 4 0x42fa60 draws the frame and the title
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x42f830
    virtual void OnChildFocus(CGfxWinBase* pcWin, bool bFocused);       // slot 18 0x42f3b0
    virtual void Unknown19(CGfxWinBase* pcChild);               // slot 19 0x42f790 a button was pressed
    virtual void Unknown33(unsigned long dwArg);                // slot 33 0x42f2a0 the surface: makes the font

    void MoveFrame(CShipSysBarFrame* pcFrame, bool bDown);      // 0x42f3f0
    int GetNeededHeight();                                      // 0x42f7d0
    void Layout();                                              // 0x42f960
    void LinkToObject(CGameShip* pcObject);                  // 0x4300f0 (the original's name)
    void SetMouseHdlr(CGameWndMgr* pcMouseHdlr);                // 0x430710
    void Unknown430750(CShipSysBarFrame* pcBar);                // 0x430750
    void SetRange(float fMin, float fMax);                      // 0x430790

    // give the rows that use power the range of the bars
    void UpdateRange()
    {
        for (CPtrDNode<CShipSysBarFrame>* pcNode = m_cFrames.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->m_pcItem->GetLinkToBase()->m_iType != 0)
                pcNode->m_pcItem->SetRange(m_fMin, m_fMax);
        }
    }

    // the numbers of the rows from pcNode on, and of their systems
    void NumberRows(CPtrDNode<CShipSysBarFrame>* pcNode)
    {
        int i = 0;
        for (; pcNode; pcNode = pcNode->m_pcNext)
        {
            CShipSystem* pcSystem = pcNode->m_pcItem->GetLinkToBase();
            if (pcSystem)
            {
                m_pcSystems->MoveSystem(pcSystem, i);
                pcNode->m_pcItem->SetOrder(i++);
            }
        }
    }

    CVarArray<SGfxColor> m_cColors;     // +0x12c
    CGfx50a250*      m_pcTitleFont;     // +0x140 (the original's name)
    CPtrDataList<CShipSysBarFrame> m_cFrames;   // +0x144 owns them, in the player's order
    CPtrDataList<CShipSysBarFrame> m_cFrames2;  // +0x154 in the ship's order
    CSysPowerBar*    m_pcPowerBar;      // +0x164
    CGameShip*    m_pcObject;        // +0x168
    float            m_fMin;            // +0x16c
    float            m_fMax;            // +0x170
    CPtrDataList<CShipSysBarFrame>* m_pcCurList;    // +0x174 the one shown
    CShipSysOrderBtn* m_pcOrderBtn;     // +0x178
    CShipSystems*    m_pcSystems;       // +0x17c
    CGameWndMgr*     m_pcMouseHdlr;     // +0x180
};

typedef char CShipSysMgrWinSizeCheck[sizeof(CShipSysMgrWin) == 0x184 && sizeof(CShipSysOrderBtn) == 0x194 ? 1 : -1];

#endif
