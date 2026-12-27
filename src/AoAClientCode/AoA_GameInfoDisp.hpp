// AoAClientCode\AoA_GameInfoDisp.cpp (0x410b20-0x413b8f): the window with the
// text pages about the game (contacts, notes, tutorial, briefing), picked from
// a drop-down list. Placeholder names.
#ifndef AOA_GAMEINFODISP_HPP
#define AOA_GAMEINFODISP_HPP

#include "WinMgr.hpp"
#include "GfxWinTable.hpp"
#include "GfxDropList.hpp"

// vtables 0x593db4, 0x593d94 (+0x12c) and 0x593d84 (+0x130)
// VTABLE: AOA_2_8_0 0x593d84 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x593d94 IDropListNotify
// VTABLE: AOA_2_8_0 0x593db4 CGfxWinBase
class CGameInfoDisp : public CGfxWinBase, public IDropListNotify, public IGfxBtnDrawNotify
{
public:
    // the pages, in the order of m_cPages
    enum
    {
        cePageContact  = 0,
        cePageNotes    = 1,
        cePageTutorial = 2,
        cePageBriefing = 3,
        ceNumPages     = 4
    };

    CGameInfoDisp();                                            // 0x410b20
    virtual ~CGameInfoDisp();                                 // slot 0 0x411040 (0x410f20 deleting)

    virtual bool DrawBackground();                              // slot 4 0x411730
    virtual bool ClearDirty();                                  // slot 5 0x411940
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x411550
    virtual void ScrollUp();                                    // slot 28 0x448020 (folded)
    virtual void ScrollDown();                                  // slot 29 0x412870
    virtual void ScrollToTop();                                 // slot 30 0x4128a0
    virtual void ScrollToEnd();                                 // slot 31 0x4128d0
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x411190

    // IDropListNotify
    virtual void OnDown(unsigned long dwTag, SDropItem* pcItem);        // 0x411bc0
    virtual void OnDrawHover(unsigned long dwTag, SDropItem* pcItem, CGfxWinSurface* pcSurface);   // 0x411c50
    virtual void OnDrawDown(unsigned long dwTag, SDropItem* pcItem, CGfxWinSurface* pcSurface);    // 0x411ea0
    virtual void OnDrawUp(unsigned long dwTag, SDropItem* pcItem, CGfxWinSurface* pcSurface);      // 0x4120f0
    // IGfxBtnDrawNotify
    virtual void OnDrawState0(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);       // 0x53b940 (folded)
    virtual void OnDrawState2(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);       // 0x53b940 (folded)
    virtual void OnDrawState1(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);       // 0x53b940 (folded)

    void ShowTutorial();                                        // 0x412340
    void ShowPage(int iPage);                                   // 0x4123e0
    void LoadContact(const char* pcFile);                       // 0x412480
    void LoadNotes(const char* pcFile);                         // 0x412490
    void LoadTutorial(const char* pcFile);                      // 0x4124a0
    void LoadPage(const char* pcFile, int iPage);               // 0x4124b0
    void SetPageText(const char* pcText, int iPage);            // 0x412760 breaks the lines

    void SetPage(int iPage)
    {
        if (m_iPage >= 0)
        {
            m_cPages[m_iPage].GetSlider().Hide();
            m_cPages[m_iPage].Hide();
        }
        m_iPage = iPage;
        m_cPages[m_iPage].Show();
        m_cPages[m_iPage].GetSlider().Show();
    }
    // a part of the picture at a place on pcSurface
    void DrawPart(CDxSurface* pcSurface, int iX, int iY, SRect& rrcPart)
    {
        POINT pt;
        pt.x = iX;
        pt.y = iY;
        m_pcImgFrame->Blit(pcSurface, &pt, &rrcPart);
    }

    CVarArray<CGfxWinTable>         m_cPages;           // +0x134
    int                             m_iPage;            // +0x148 the one shown, or -1
    CGfxDropList                    m_cPageList;        // +0x14c
    // parts of the picture
    SRect                           m_rcTopLeft;        // +0x2c0
    SRect                           m_rcTopRight;       // +0x2d0
    SRect                           m_rcBottomLeft;     // +0x2e0
    SRect                           m_rcBottomRight;    // +0x2f0
    // places on the window
    SRect                           m_rcGround;         // +0x300
    SRect                           m_rcPage;           // +0x310
    SRect                           m_rcScroll;         // +0x320
    SRect                           m_rcList;           // +0x330
    SRect                           m_rcListStart;      // +0x340 m_rcList of the smallest window
    CSize                           m_sPicSize;         // +0x350 also the smallest size
    bool                            m_bReady;           // +0x358
    CDxSurface*                     m_pcImgFrame;       // +0x35c the picture
};

typedef char CGameInfoDispSizeCheck[sizeof(CGameInfoDisp) == 0x360 ? 1 : -1];

#endif
