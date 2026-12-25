// The window that lists what is left of the systems of a ship
// (original: D:\dv\aoa\src\AoAClientCode\AoA_DamageDisp.cpp, 0x40b3c0-0x410a80).
// CDamageDisp and m_pcImgFrame are the original's names, the others placeholders.
#ifndef AOA_DAMAGEDISP_HPP
#define AOA_DAMAGEDISP_HPP

#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/PtrDList.hpp"
#include "../UtilCode/LinkList.hpp"
#include "../UtilCode/Point.hpp"
#include "../GfxCode/GfxColor.hpp"
#include "../GfxCode/WinMgr.hpp"
#include "../GfxCode/GfxWinTable.hpp"
#include "AoAGame.h"
#include "../AoADBaseCode/AoA_SceneObj.hpp"
#include "../AoAIncludeCode/GameView.hpp"

// A view on the systems of a ship; the slots IGenObjView names, with nothing
// to do by default.
class CShipSystemsView : public CLinkedView<CShipSystems>       // vtable 0x593d14
{
public:
    virtual void OnData(CShipSystems* pcSystems) {}             // slot 6
    virtual void OnItem(CShipSystems* pcSystems) {}             // slot 7
    virtual void OnValue(int iValue) {}                         // slot 8

    CShipSystems* GetLinkToBase() { return m_pcLinker ? (CShipSystems*)m_pcLinker->m_pcSelf : NULL; }
};

// What the table shows of a system.
struct SDamageState                                             // 0x14 bytes
{
    enum
    {
        ceNone,
        ceOnline,
        ceOffline,
        ceBreached
    };

    SDamageState(CShipSystem*)
    {
        m_fDamage = -1.0f;
        m_fLevel = -1.0f;
        m_iState = ceNone;
        m_bAuto = false;
        m_bRepair = false;
        m_sColor.SetRGB(0, 0, 0);
    }

    float     m_fDamage;                // +0x00 part of it that is lost
    float     m_fLevel;                 // +0x04
    int       m_iState;                 // +0x08
    bool      m_bAuto;                  // +0x0c CShipSystem::m_b96
    bool      m_bRepair;                // +0x0d CShipSystem::m_b95
    SGfxColor m_sColor;                 // +0x0e
};

class CDamageDisp : public CGfxWinBase, public CShipSystemsView, public IGfxBtnListener,
    public IGfxBtnDrawNotify, public IGfxTableNotify, public IGfxSliderNotify       // 0xf78 bytes
{
public:
    // the table's columns
    enum
    {
        ceSystem,
        ceAuto,
        ceDamage,
        cePercent,
        ceActive,
        ceRepair,
        ceStatus
    };
    // the buttons that show and hide things
    enum
    {
        ceBtnStatus,
        ceBtnRepair,
        ceBtnAuto,
        ceBtnDetails,
        ceNumBtns
    };
    // the sliders
    enum
    {
        ceAutoPoint,
        ceCurrentPoint,
        ceNumSliders
    };

    CDamageDisp();                                              // 0x40b3c0
    virtual ~CDamageDisp() {}                                   // 0x40bc90
    virtual bool Unknown4();                                    // slot 4 0x40d510 draws the frame
    virtual bool ClearDirty() { return CGfxWinBase::ClearDirty(); }     // slot 5 0x432230
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x40d290
    virtual void Unknown28();                                   // slot 28 0x40d480
    virtual void Unknown29();                                   // slot 29 0x40d4b0
    virtual void Unknown30();                                   // slot 30 0x40d4e0
    virtual void Unknown31();                                   // slot 31 0x418250
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x40c900
    virtual void Unknown33(unsigned long dwArg);                // slot 33 0x40c2f0

    // CShipSystemsView
    virtual void OnData(CShipSystems* pcSystems);               // 0x40c2c0
    // IGfxBtnListener
    virtual void OnPress(unsigned long dwTag);                  // 0x40dcb0
    virtual void OnRelease(unsigned long dwTag);                // 0x40dd60
    virtual void OnEnter(unsigned long dwTag) {}
    virtual void OnLeave(unsigned long dwTag) {}
    // IGfxBtnDrawNotify: the thumbs of the sliders
    virtual void OnDrawState0(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient);    // 0x40e130
    virtual void OnDrawState2(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient);    // 0x40e1b0
    virtual void OnDrawState1(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient);    // 0x40e230
    virtual void OnDrawState3(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient) {}
    // IGfxTableNotify
    virtual void OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse);     // 0x40de10
    virtual void OnDrawCell(unsigned long dwTag, int iColumn, int iRow, SRect* prcCell, CGfxWinPart* pcSurface);    // 0x40dea0
    // IGfxSliderNotify
    virtual void OnChange(unsigned long dwTag, int iPos);       // 0x40e0e0

    // small helpers of SetObject (placeholder names)
    static void SetRow(CPtrDNode<CShipSystem>* pcNode, DWORD dwRow) { pcNode->SetNodeID(dwRow); }
    void AddState(CShipSystem* pcSystem) { m_cStates.AddNode(pcSystem); }
    void SetMax(int iMax) { m_iMax = iMax; }
    void SetAuto(int iAuto) { m_iAuto = iAuto; }
    void SetObject(CObjectSystems* pcObj);                      // 0x40be90
    void UpdateSystems();                                       // 0x40c480
    void UpdateSystem(CShipSystem* pcSystem);                   // 0x40c4b0
    void UpdateMinSize();                                       // 0x40d120
    void AdjustWindowSize(bool bAutoVertical);                  // 0x40d1e0 (the original's name)
    // the sliders in place of the buttons along the bottom
    void ShowDetails(bool bShow)
    {
        if (m_bDetails == bShow)
            return;
        m_bDetails = bShow;
        for (unsigned int i = 0; i < m_cDetailBtns.GetCount(); i++)
            m_cDetailBtns[i].SetVisible(!bShow);
        m_cSliders[ceAutoPoint].SetVisible(bShow);
        m_cSliders[ceCurrentPoint].SetVisible(bShow);
        Invalidate();
    }
    void ShowColumn(int iColumn)
    {
        m_cTable.ShowColumn(iColumn);
        AdjustWindowSize(false);
    }
    void HideColumn(int iColumn)
    {
        m_cTable.HideColumn(iColumn);
        AdjustWindowSize(false);
    }
    void SetColumnVisible(int iColumn, bool bShow)
    {
        if (bShow)
            m_cTable.ShowColumn(iColumn);
        else
            m_cTable.HideColumn(iColumn);
        AdjustWindowSize(false);
    }
    // a part of the picture at a place on pcSurface
    void DrawPart(CDxSurface* pcSurface, int iX, int iY, SRect& rrcPart)
    {
        POINT pt;
        pt.x = iX;
        pt.y = iY;
        m_pcImgFrame->Blit(pcSurface, &pt, (SRect*)&rrcPart);
    }
    void DrawDetails(bool bAutoMark);                           // 0x40d830

    CGfxWinTable                    m_cTable;           // +0x14c
    CVarArray<CGfxWinBtn>           m_cBtns;            // +0x964
    CVarArray<CGfxWinBtn>           m_cDetailBtns;      // +0x978 along the bottom while the details are hidden
    CVarArray<CGfxSlider>           m_cSliders;         // +0x98c
    CPtrDataList<CShipSystem>       m_cSystems;         // +0x9a0 by row
    CLinkIDList<SDamageState, CShipSystem*> m_cStates;  // +0x9b0
    int                             m_iColsWidth;       // +0x9c0 of all but the first
    // parts of the picture
    SRect                           m_rcTopLeft;        // +0x9c4
    SRect                           m_rcTopRight;       // +0x9d4
    SRect                           m_rcBottomLeft;     // +0x9e4
    SRect                           m_rcBottomRight;    // +0x9f4
    SRect                           m_rcGround;         // +0xa04 on the window: behind the table
    SRect                           m_rcTitle;          // +0xa14
    SRect                           m_rcTable;          // +0xa24 on the window
    SRect                           m_rcScroll;         // +0xa34 on the window
    SRect                           m_rcDetails;        // +0xa44
    SRect                           m_rcSide;           // +0xa54
    SRect                           m_rcBar;            // +0xa64 what is left of a system
    SRect                           m_rcAutoOff;        // +0xa74
    SRect                           m_rcAutoOn;         // +0xa84
    SRect                           m_rcRepairOff;      // +0xa94
    SRect                           m_rcRepairOn;       // +0xaa4
    SRect                           m_rcActiveOn;       // +0xab4
    SRect                           m_rcActiveOff;      // +0xac4
    SRect                           m_rcCurrentSlider;  // +0xad4 on the window
    SRect                           m_rcAutoSlider;     // +0xae4 on the window
    CGfx50a250                      m_cSmallFont;       // +0xaf4
    int                             m_iMax;             // +0xf30
    int                             m_iAuto;            // +0xf34
    CPoint                          m_ptDetails;        // +0xf38 on the window
    SIZE                            m_sBtnSize;         // +0xf40
    CPoint                          m_ptTitle;          // +0xf48 on the window
    SGfxPackedColor                 m_sGroundColor;     // +0xf50
    CVarArray<SGfxPackedColor>      m_cColors;          // +0xf58
    bool                            m_bReady;           // +0xf6c
    bool                            m_bAdjust;          // +0xf6d fit the window before it is drawn
    bool                            m_bDetails;         // +0xf6e
    CDxSurface*                     m_pcImgFrame;       // +0xf70 the picture
    CObjectSystems*                 m_pcObject;         // +0xf74
};

typedef char CDamageDispSizeCheck[sizeof(CDamageDisp) == 0xf78 ? 1 : -1];
typedef char SDamageStateSizeCheck[sizeof(SDamageState) == 0x14 ? 1 : -1];

#endif
