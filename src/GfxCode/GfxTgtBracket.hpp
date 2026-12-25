// The bracket drawn around a target ship (original:
// D:\dv\aoa\src\GfxCode\GfxTgtBracket.cpp, 0x50b7b0-0x50d82f, vtable 0x59ede0,
// 0x948 bytes). Three kinds in AoAClientCode override some of its parts.
// Placeholder names, except the file's.
#ifndef GFXTGTBRACKET_HPP
#define GFXTGTBRACKET_HPP

#include "../UtilCode/Str.hpp"
#include "../UtilCode/Rect.hpp"
#include "GfxColor.hpp"
#include "GdiFont.hpp"

#include "../AoAClientCode/AoA_Gfx.hpp"

class CGameShipLabel;

class CGfxTgtBracket
{
public:
    CGfxTgtBracket();                                           // 0x50b7b0
    virtual ~CGfxTgtBracket();                                  // 0x50b980, slot 0 0x50b960
    // draws the ring's left half in the middle of prcArea, as a sample
    virtual void DrawSample(CDxSurface* pcSurface, SRect* prcArea);  // 0x50d6c0
    virtual void Update();                                      // 0x50b9f0 lays the parts out around the target
    virtual void DrawSides(CDxSurface* pcSurface);              // 0x50bd10
    virtual void DrawTop(CDxSurface* pcSurface);                // 0x50c050
    virtual void DrawUnk5(CDxSurface* pcSurface) {}             // 0x4010f0
    virtual void DrawTexts(CDxSurface* pcSurface);              // 0x50c160 name, distance and time to target
    virtual void DrawLead(CDxSurface* pcSurface);               // 0x50c570 the point to aim at
    virtual void DrawArrows(CDxSurface* pcSurface);             // 0x50c9f0
    virtual void DrawCorners(CDxSurface* pcSurface);            // 0x50cee0
    virtual void DrawBottom(CDxSurface* pcSurface);             // 0x50cfd0
    virtual void DrawAttacker(CDxSurface* pcSurface);           // 0x50d0e0
    virtual void DrawTopMark(CDxSurface* pcSurface);            // 0x50bfc0
    virtual void DrawLock(CDxSurface* pcSurface);               // 0x50cc50

    void SetGfx(CAoAGfx* pcGfx);                                // 0x50d180
    int GetMinSize() const { return m_iMinSize; }
    void SetSelf(CGameShipLabel* pcSelf);                       // 0x50d540
    void SetTarget(CGameShipLabel* pcTarget);                   // 0x50d560
    void SetName(const char* pcName);                           // 0x50d580
    void SetTeamColor(const SGfxColor* psColor);                // 0x50d5f0

    void SetMainColor(const SGfxColor& rsColor)
    {
        if (!m_sMain.m_sColor.SameRGB(rsColor))
        {
            m_sMain = SGfxPackedColor(rsColor);
            m_sDark = m_sMain;
            m_sDark.m_sColor.Scale(0.3265f);
            if (m_pcGfx && m_pcGfx->IsActive())
            {
                m_pcGfx->m_cPrimary.PackColor(&m_sMain);
                m_pcGfx->m_cPrimary.PackColor(&m_sDark);
            }
        }
    }

    CAoAGfx*        m_pcGfx;          // +0x04
    CGameShipLabel* m_pcTarget;       // +0x08
    CGameShipLabel* m_pcSelf;         // +0x0c
    CStr            m_cName;          // +0x10
    SGfxPackedColor m_sMain;          // +0x1c
    SGfxPackedColor m_sDark;          // +0x24 m_sMain, darker
    SGfxPackedColor m_sTeam;          // +0x2c
    SGfxPackedColor m_sAttackSelf;    // +0x34 red
    SGfxPackedColor m_sAttackOther;   // +0x3c purple
    float           m_fRange;         // +0x44 how far the own guns reach
    bool            m_bUnk48;         // +0x48
    bool            m_bUnk49;         // +0x49
    bool            m_bUnk4a;         // +0x4a
    bool            m_bUnk4b;         // +0x4b
    bool            m_bUnk4c;         // +0x4c
    int             m_iUnk50;         // +0x50
    int             m_iFarDist;       // +0x54
    SRect           m_rcBox;          // +0x58 the square around the target
    SRect           m_rcSides;        // +0x68 what DrawSides draws at
    SRect           m_rcTop;          // +0x78
    SRect           m_rcBottom;       // +0x88
    int             m_iSideGap;       // +0x98
    int             m_iStep;          // +0x9c grows with the box
    int             m_iTopWidth;      // +0xa0
    int             m_iSideHeight;    // +0xa4
    int             m_iMaxSize;       // +0xa8
    int             m_iMinSize;       // +0xac
    bool            m_bNear;          // +0xb0 cleared beyond m_iFarDist
    POINT           m_ptCenter;       // +0xb4
    POINT           m_ptLead;         // +0xbc
    float           m_fUnkc4;         // +0xc4
    int             m_iUnkc8;         // +0xc8 the lead mark is bright when below 0
    bool            m_bAttacker;      // +0xcc somebody shot the target
    bool            m_bAttackerSelf;  // +0xcd it was the player
    bool            m_bSelected;      // +0xce
    CGfx50a250      m_acFont[2];      // +0xd0 the name's font, the other texts'
};

typedef char CGfxTgtBracketSizeCheck[sizeof(CGfxTgtBracket) == 0x948 ? 1 : -1];

#endif
