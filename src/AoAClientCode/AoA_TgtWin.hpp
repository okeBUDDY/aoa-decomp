// A target window of the flight view: name, distance, speeds and lock of a
// target, a graph of its shields and damage and a rear or side view of it
// (original: D:\dv\aoa\src\AoAClientCode\AoA_TgtWin.cpp, 0x41a2f0-0x41dfef).
// CAoATgtWin is the original's name (log text), the members are placeholders.
#ifndef AOA_TGTWIN_HPP
#define AOA_TGTWIN_HPP

#include <math.h>
#include <windows.h>
#include <d3d.h>
#include "VarArray.hpp"
#include "Point.hpp"
#include "PtrDList.hpp"
#include "GfxColor.hpp"
#include "GfxMatrix.hpp"
#include "WinMgr.hpp"
#include "GfxWinBtn.hpp"
#include "GfxSlider.hpp"
#include "GfxDropList.hpp"

class CGameShip;
class CGfxTgtBracket;

// A text of the window: what it shows, where, and whether that has changed.
struct STgtWinText
{
    STgtWinText() { m_iX = 0; m_bDirty = false; }
    void SetText(const CStr& rcText)
    {
        if (m_cText != rcText)
        {
            m_cText = rcText;
            m_bDirty = true;
        }
    }
    void Empty()
    {
        m_cText.Empty();
        m_bDirty = true;
    }

    void SetX(int iX) { m_iX = iX; }
    void MoveX(int iX) { m_iX += iX; }
    void SetDirty(bool bDirty) { m_bDirty = bDirty; }
    CStr m_cText;                       // +0x00
    int  m_iX;                          // +0x0c
    bool m_bDirty;                      // +0x10
};

// VTABLE: AOA_2_8_0 0x5942ec IGfxSliderNotify
// VTABLE: AOA_2_8_0 0x5942f0 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x594300 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x594310 IDropListNotify
// VTABLE: AOA_2_8_0 0x594330 CGfxWinBase
class CAoATgtWin : public CGfxWinBase, public IDropListNotify, public IGfxBtnDrawNotify,
    public IGfxBtnListener, public IGfxSliderNotify     // 0xb40 bytes
{
public:
    // m_cColors
    enum { ceLockLine, ceBtnFace, ceBtnUp, ceLockFill, ceLockMark, ceLockEdge, ceMark, ceNumColors };
    enum { ceNumBtns = 1, ceNumShapes = 11 };

    CAoATgtWin();                                               // 0x41a2f0
    virtual ~CAoATgtWin();                                    // slot 0 0x41a950 (0x41a930 deleting)
    virtual bool DrawBackground();                              // slot 4 0x41b390
    virtual bool ClearDirty();                                  // slot 5 0x41b5d0
    virtual void Write(CDataStream& rcStream);                  // slot 8 0x41ab50
    virtual bool Read(CDataStream& rcStream);                   // slot 9 0x41acd0
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x41c3b0
    virtual void OnChildHidden(CGfxWinBase* pcChild);           // slot 20 0x41b550
    virtual void Unfocus(bool bChildOnly);                      // slot 25 0x41d6a0
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x41c410
    virtual void SetSurface(unsigned long dwArg);               // slot 33 0x41ca40

    // IDropListNotify: the shapes a target can be marked with
    virtual void OnHover(unsigned long dwTag, SDropItem* pcItem);       // 0x565840 (folded, also the next)
    virtual void OnLeave(unsigned long dwTag, SDropItem* pcItem);
    virtual void OnDown(unsigned long dwTag, SDropItem* pcItem);        // 0x41d6c0
    virtual void OnUp(unsigned long dwTag, SDropItem* pcItem);          // 0x565840 (folded)
    virtual void OnDrawHover(unsigned long dwTag, SDropItem* pcItem, CGfxWinSurface* pcSurface);   // 0x41d790
    virtual void OnDrawDown(unsigned long dwTag, SDropItem* pcItem, CGfxWinSurface* pcSurface);    // 0x41d880
    virtual void OnDrawUp(unsigned long dwTag, SDropItem* pcItem, CGfxWinSurface* pcSurface);      // 0x41d900
    // IGfxBtnDrawNotify: the button and the slider's thumb
    virtual void OnDrawState0(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x41d9e0
    virtual void OnDrawState2(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x41db90
    virtual void OnDrawState1(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x41dc70
    // IGfxBtnListener: the button shows the lock slider
    virtual void OnPress(unsigned long dwTag);                  // 0x41d9a0
    virtual void OnRelease(unsigned long dwTag);                // 0x41d9c0
    // IGfxSliderNotify
    virtual void OnChange(unsigned long dwTag, int iPos);       // 0x565840 (folded)

    void SetIndex(int iWindow) { m_iWindow = iWindow; }
    void Enable(bool bOn);                                      // 0x41ab20 the 3D view
    void UpdateView();                                          // 0x41ae50
    void DrawGraph();                                           // 0x41bf10
    void DrawLock();                                            // 0x41c1b0
    void SetLockPercent(int iPercent);                          // 0x41cdb0
    void SetTarget(CGameShip* pcTarget, bool bCurrent);         // 0x41ce00
    void SetBracket(CGfxTgtBracket* pcBracket);                 // 0x41d680
    CMatrix* GetView() { return &m_cView; }
    SRect GetViewRect();                                        // 0x41de20

    // the picture for the mode the window is in
    CDxSurface* GetImage()
    {
        if (m_bView && m_pcTarget)
            return m_pcImgView;
        return m_pcImgFlat;
    }
    // copy a part of the picture to the same place
    void DrawPart(CDxSurface* pcImage, SRect& rrcPart)
    {
        POINT pt;
        pt.x = rrcPart.left;
        pt.y = rrcPart.top;
        pcImage->Blit(m_pcSurface, &pt, &rrcPart);
    }

    CVarArray<CGfxWinBtn> m_cBtns;                              // +0x13c
    CGfxSlider      m_cLockSlider;                              // +0x150
    CMatrix         m_cView;                                    // +0x76c where the view looks from
    int             m_iWindow;                                  // +0x7ac
    SRect           m_rcName;                                   // +0x7b0
    SRect           m_rcShape;                                  // +0x7c0
    SRect           m_rcDisposition;                            // +0x7d0 its letter
    SRect           m_rcGraph;                                  // +0x7e0
    SRect           m_rcSystem;                                 // +0x7f0
    SRect           m_rcUnk800;                                 // +0x800
    SRect           m_rcTime;                                   // +0x810
    SRect           m_rcSpeed;                                  // +0x820
    SRect           m_rcClosing;                                // +0x830
    SRect           m_rcDistance;                               // +0x840
    SRect           m_rcView;                                   // +0x850
    SRect           m_rcDamage;                                 // +0x860
    SRect           m_rcLock;                                   // +0x870
    SRect           m_rcBounty;                                 // +0x880
    DWORD           m_dwGround;                                 // +0x890
    int             m_iLockPercent;                             // +0x894
    bool            m_bCurrent;                                 // +0x898 the target window in use
    bool            m_bNameDirty;                               // +0x899
    bool            m_bSystemDirty;                             // +0x89a
    bool            m_bLockDirty;                               // +0x89b
    bool            m_bBracketDirty;                            // +0x89c
    bool            m_bShapeDirty;                              // +0x89d
    bool            m_bDispositionDirty;                        // +0x89e
    bool            m_bView;                                    // +0x89f the 3D view is on
    bool            m_bViewDirty;                               // +0x8a0
    DWORD           m_dwViewCount;                              // +0x8a4
    CStr            m_cSystem;                                  // +0x8a8 the system aimed at, else the ship's type
    int             m_iDisposition;                             // +0x8b4
    STgtWinText        m_sTime;                                    // +0x8b8
    STgtWinText        m_sDistance;                                // +0x8cc
    STgtWinText        m_sSpeed;                                   // +0x8e0
    STgtWinText        m_sClosing;                                 // +0x8f4
    STgtWinText        m_sDamage;                                  // +0x908
    STgtWinText        m_sBounty;                                  // +0x91c
    SGfxPackedColor m_sText;                                    // +0x930
    SGfxPackedColor m_sGrid;                                    // +0x938
    SGfxPackedColor m_sUnk940;                                  // +0x940
    SGfxPackedColor m_sGraph;                                   // +0x948
    SGfxPackedColor m_sFocusGround;                             // +0x950
    SGfxPackedColor m_sFocusText;                               // +0x958
    CVarArray<SGfxPackedColor> m_cColors;                       // +0x960
    int             m_iShape;                                   // +0x974 the ship's m_iBlipType
    STgtWinText        m_sUnk978;                                  // +0x978
    CGfxDropList    m_cShapeList;                               // +0x98c
    CGfxTgtBracket* m_pcBracket;                                // +0xb00
    CGameShip*      m_pcTarget;                                 // +0xb04
    CDxSurface*     m_pcImgFlat;                                // +0xb08
    CDxSurface*     m_pcImgView;                                // +0xb0c with a hole for the 3D view
    CVarArray<int>  m_aiShields;                                // +0xb10 the graph's points
    CVarArray<int>  m_aiDamage;                                 // +0xb24
    int             m_iGraphPos;                                // +0xb38 the next of them
    DWORD           m_dwGraphTime;                              // +0xb3c

    CGfxSlider& GetLockSlider() { return m_cLockSlider; }
};

#endif
