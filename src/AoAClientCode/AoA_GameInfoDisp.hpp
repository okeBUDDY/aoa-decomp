// AoAClientCode\AoA_GameInfoDisp.cpp (0x410B20-0x413B8F): the window with the
// text pages about the game (contacts, notes, tutorial, briefing), picked from
// a drop-down list.
#ifndef AOA_GAMEINFODISP_HPP
#define AOA_GAMEINFODISP_HPP

#include "GfxDropList.hpp"
#include "GfxWinTable.hpp"
#include "WinMgr.hpp"

// vtables 0x593DB4, 0x593D94 (+0x12C) and 0x593D84 (+0x130)
// VTABLE: AOA_2_8_0 0x593D84 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x593D94 IDropListNotify
// VTABLE: AOA_2_8_0 0x593DB4 CGfxWinBase
class CGameInfoDisp : public CGfxWinBase,
                      public IDropListNotify,
                      public IGfxBtnDrawNotify {
 public:
#if AOA_VERSION >= AOA_2_9_2
  void ShowIfOffline();  // inline in AoA_Scene.cpp
#endif
  // the pages, in the order of m_cPages
  enum {
    cePageContact = 0,
    cePageNotes = 1,
    cePageTutorial = 2,
    cePageBriefing = 3,
    ceNumPages = 4
  };

  CGameInfoDisp();           // 0x410B20
  virtual ~CGameInfoDisp();  // slot 0 0x411040 (0x410F20 deleting)

  virtual bool DrawBackground();  // slot 4 0x411730
  virtual bool DrawContent();     // slot 5 0x411940
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);             // slot 15 0x411550
  virtual void ScrollUp();                       // slot 28 0x448020 (folded)
  virtual void ScrollDown();                     // slot 29 0x412870
  virtual void ScrollToTop();                    // slot 30 0x4128A0
  virtual void ScrollToEnd();                    // slot 31 0x4128D0
  virtual void SetGfxEngine(void* pcGfxEngine);  // slot 32 0x411190

  // IDropListNotify
  virtual void OnDown(unsigned long dwTag, SDropItem* pcItem);  // 0x411BC0
  virtual void OnDrawHover(unsigned long dwTag, SDropItem* pcItem,
                           CGfxWinSurface* pcSurface);  // 0x411C50
  virtual void OnDrawDown(unsigned long dwTag, SDropItem* pcItem,
                          CGfxWinSurface* pcSurface);  // 0x411EA0
  virtual void OnDrawUp(unsigned long dwTag, SDropItem* pcItem,
                        CGfxWinSurface* pcSurface);  // 0x4120F0
  // IGfxBtnDrawNotify
  virtual void OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient);  // 0x53B940 (folded)
  virtual void OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                              SRect* prcClient);  // 0x53B940 (folded)
  virtual void OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                           SRect* prcClient);  // 0x53B940 (folded)

  void ShowTutorial();                              // 0x412340
  void ShowPage(int iPage);                         // 0x4123E0
  void LoadContact(const char* pcFile);             // 0x412480
  void LoadNotes(const char* pcFile);               // 0x412490
  void LoadTutorial(const char* pcFile);            // 0x4124A0
  void LoadPage(const char* pcFile, int iPage);     // 0x4124B0
  void SetPageText(const char* pcText, int iPage);  // 0x412760 breaks the lines

  void SetPage(int iPage) {
    if (m_iPage >= 0) {
      m_cPages[m_iPage].GetSlider().Hide();
      m_cPages[m_iPage].Hide();
    }
    m_iPage = iPage;
    m_cPages[m_iPage].Show();
    m_cPages[m_iPage].GetSlider().Show();
  }

  CVarArray<CGfxWinTable> m_cPages;  // +0x134
  int m_iPage;                       // +0x148 the one shown, or -1
  CGfxDropList m_cPageList;          // +0x14C
  // parts of the picture
  SRect m_rcTopLeft;      // +0x2C0
  SRect m_rcTopRight;     // +0x2D0
  SRect m_rcBottomLeft;   // +0x2E0
  SRect m_rcBottomRight;  // +0x2F0
  // places on the window
  SRect m_rcGround;          // +0x300
  SRect m_rcPage;            // +0x310
  SRect m_rcScroll;          // +0x320
  SRect m_rcList;            // +0x330
  SRect m_rcListStart;       // +0x340 m_rcList of the smallest window
  CSize m_sPicSize;          // +0x350 also the smallest size
  bool m_bReady;             // +0x358
  CDxSurface* m_pcImgFrame;  // +0x35C the picture
};

typedef char CGameInfoDispSizeCheck[sizeof(CGameInfoDisp) == 0x360u ? 1 : -1];

#endif
