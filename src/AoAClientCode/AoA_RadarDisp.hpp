// The radar with its disposition buttons, and the bar that shows how far off
// the ships are (original: D:\dv\aoa\src\AoAClientCode\AoA_RadarDisp.cpp,
// 0x414090-0x41710f). CRadarDisplay and CRangeDisplay are the original's names
// (log text), the others placeholders.
#ifndef AOA_RADARDISP_HPP
#define AOA_RADARDISP_HPP

#include <math.h>
#include "VarArray.hpp"
#include "Point.hpp"
#include "GfxColor.hpp"
#include "GfxWinBtn.hpp"
#include "DxSurface.hpp"
#include "AoAGame.h"

// VTABLE: AOA_2_8_0 0x593f2c IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x593f3c IGfxBtnListener
// VTABLE: AOA_2_8_0 0x593f4c CGfxWinBase
class CRadarDisplay : public CGfxWinBase, public IGfxBtnListener, public IGfxBtnDrawNotify
{
public:
    enum { ceNumBtns = 5, ceMaxDisposition = 5 };
    CRadarDisplay();                                            // 0x4145c0
    virtual ~CRadarDisplay();                                 // slot 0 0x4149b0 (0x414990 deleting)
    virtual bool DrawBackground();                              // slot 4 0x414ab0
    virtual bool ClearDirty();                                  // slot 5 0x414b30
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x414b50
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x414ba0
    virtual void SetSurface(unsigned long dwArg);               // slot 33 0x414ee0

    // IGfxBtnListener: the buttons show and hide the marks of a disposition
    virtual void OnPress(unsigned long dwTag);                  // 0x415530
    virtual void OnRelease(unsigned long dwTag);                // 0x415550
    // IGfxBtnDrawNotify
    virtual void OnDrawState0(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x415570
    virtual void OnDrawState2(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x4155f0
    virtual void OnDrawState1(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x4156a0

    void SetArena(CAOATarget* pcArena) { m_pcArena = pcArena; }
    int GetFrontRadius() const { return m_iFrontRadius; }
    int GetSideRadius() const { return m_iSideRadius; }
    int GetRingWidth() const { return m_iRingWidth; }
    void UpdateBtns();                                          // 0x414a60
    void DrawShips();                                           // 0x415220

    CDxSurface*             m_pcImgFrame;                       // +0x134
    CVarArray<CGfxWinBtn*>  m_apcBtns;                          // +0x138
    CAOATarget*             m_pcArena;                          // +0x14c
    SGfxPackedColor         m_sBtnLight;                        // +0x150
    SGfxPackedColor         m_sUnk158;                          // +0x158
    SGfxPackedColor         m_sUnk160;                          // +0x160
    SGfxPackedColor         m_sBtnEdge;                         // +0x168
    SGfxPackedColor         m_sBtnCorner;                       // +0x170
    SRect                   m_rcUnk178;                         // +0x178
    SRect                   m_rcBtns;                           // +0x188
    SRect                   m_rcFront;                          // +0x198 the round part of the picture
    SRect                   m_rcSide;                           // +0x1a8 the smaller one
    CPoint                  m_ptFront;                          // +0x1b8 their centres
    CPoint                  m_ptSide;                           // +0x1c0
    int                     m_iFrontRadius;                     // +0x1c8
    int                     m_iSideRadius;                      // +0x1cc
    int                     m_iRingWidth;                       // +0x1d0
    CVarArray<bool>         m_abUnk1d4;                         // +0x1d4
};

// VTABLE: AOA_2_8_0 0x593fd4 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x593fe4 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x593ff4 CGfxWinBase
class CRangeDisplay : public CGfxWinBase, public IGfxBtnListener, public IGfxBtnDrawNotify
{
public:
    // the two thumbs, and m_cColors: three of each
    enum { ceFar, ceNear, ceNumBtns };
    enum { ceFarFill, ceFarEdge, ceFarLine, ceNearFill, ceNearEdge, ceNearLine, ceNumColors };

    CRangeDisplay();                                            // 0x415830
    virtual ~CRangeDisplay();                                   // slot 0 0x415b00 (0x415ae0 deleting)
    virtual bool DrawBackground();                              // slot 4 0x415c00
    virtual bool ClearDirty();                                  // slot 5 0x415c80
    virtual CGfxWinBase* MouseHit(CGameWndMgr* pcMouse);        // slot 6 0x415e50
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x414b50 (folded)
    virtual void OnChildMoved(CGfxWinBase* pcChild, int, int);  // slot 17 0x416f00 a thumb was moved
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x415e70
    virtual void SetSurface(unsigned long dwArg);               // slot 33 0x416550

    // IGfxBtnDrawNotify: the thumbs
    virtual void OnDrawState0(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x4169a0
    virtual void OnDrawState2(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x416c40
    virtual void OnDrawState1(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x416c60

    void SetRange(int iNear, int iFar);                         // 0x416450
    void DrawShips();                                           // 0x4166c0
    // where iRange is on a bar of iHeight pixels: a square root scale, the far end on top
    int GetRangePos(int iRange, int iHeight)
    {
        if (iRange > m_iMaxRange)
            iRange = m_iMaxRange;
        double dDiff = sqrt((double)iRange) - sqrt((double)m_iMaxRange);
        dDiff *= dDiff;
        dDiff *= iHeight;
        dDiff /= m_iMaxRange;
        return (int)dDiff;
    }
    // and the range at a place
    int GetPosRange(int iPos, int iHeight)
    {
        double dDiff = sqrt((double)m_iMaxRange) - sqrt((double)((iHeight - iPos) * m_iMaxRange) / iHeight);
        return (int)(dDiff * dDiff);
    }

    CDxSurface*             m_pcImgFrame;                       // +0x134 owned
    CVarArray<CGfxWinBtn*>  m_apcBtns;                          // +0x138
    SGfxPackedColor         m_sUnk14c;                          // +0x14c
    CVarArray<SGfxPackedColor> m_cColors;                       // +0x154
    DWORD                   m_dwText;                           // +0x168 the range while a thumb is held
    SRect                   m_rcBar;                            // +0x16c
    SRect                   m_rcBtns;                           // +0x17c
    bool                    m_bHeld;                            // +0x18c the left button is down
    int                     m_iMaxRange;                        // +0x190
    int                     m_iNear;                            // +0x194
    int                     m_iFar;                             // +0x198
    int                     m_iOverlap;                         // +0x19c
    int                     m_iFarPos;                          // +0x1a0 of the thumbs on the window
    int                     m_iNearPos;                         // +0x1a4
    DWORD                   m_dwGround;                         // +0x1a8 the colour behind the bar
    CVarArray<DWORD>        m_adwCounts;                        // +0x1ac ships drawn on each line
};

#endif
