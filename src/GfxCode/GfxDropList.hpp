// Drop-down list window (original: D:\dv\aoa\src\GfxCode\GfxDropList.cpp,
// 0x4EA270-0x4EAE60, vtable 0x59E8A0, 42 slots, 0x174 bytes). A column of
// items, each in one of the button states (GfxWinBtn.hpp BTN_STATE_*); the
// owner draws the items and hears about state changes through
// IDropListNotify. Placeholder names except where noted.
#ifndef GFXDROPLIST_HPP
#define GFXDROPLIST_HPP

#include "GfxWinBtn.hpp"
#include "LinkList.hpp"

// One list entry (0x2C bytes).
struct SDropItem {
  int m_iIndex;            // +0x00 position when added
  unsigned long m_dwData;  // +0x04 owner's value (also the node ID)
  CStr& GetText() { return m_cText; }

  CStr m_cText;      // +0x08
  SRect m_rc;        // +0x14 on the window surface
  int m_iDrawState;  // +0x24 state last drawn (BTN_STATE_NONE at first)
  int m_iState;      // +0x28 BTN_STATE_*
};

typedef CLinkIDNode<SDropItem, unsigned int> CDropNode;

// Told about item state changes and asked to draw the items (slots in vtable
// order).
// VTABLE: AOA_2_8_0 0x593E3C
class IDropListNotify {
 public:
  virtual void OnHover(unsigned long dwTag, SDropItem* pcItem) {}  // -> hover
  virtual void OnLeave(unsigned long dwTag, SDropItem* pcItem) {
  }  // down/hover -> up
  virtual void OnDown(unsigned long dwTag, SDropItem* pcItem) {}  // -> down
  virtual void OnUp(unsigned long dwTag, SDropItem* pcItem) {}    // -> up
  virtual void OnDrawHover(unsigned long dwTag, SDropItem* pcItem,
                           CGfxWinSurface* pcSurface) {}
  virtual void OnDrawDown(unsigned long dwTag, SDropItem* pcItem,
                          CGfxWinSurface* pcSurface) {}
  virtual void OnDrawUp(unsigned long dwTag, SDropItem* pcItem,
                        CGfxWinSurface* pcSurface) {}
  virtual void OnDrawOff(unsigned long dwTag, SDropItem* pcItem,
                         CGfxWinSurface* pcSurface) {}
};

// VTABLE: AOA_2_8_0 0x59E8A0
class CGfxDropList : public CGfxWinBase {
 public:
  CGfxDropList();  // 0x4EA270
  // implicit destructor 0x410F40 (0x4EA2E0 deleting)
  virtual void Init();            // slot 1 0x4EA300
  virtual bool DrawBackground();  // slot 4 0x4EA3C0 fills the back colour
  virtual bool ClearDirty();  // slot 5 0x4EA3F0 lays out and draws the items
  virtual CGfxWinBase* MouseHit(CGameWndMgr* pcMouse);  // slot 6 0x4EA860
  virtual void Hide();                                  // slot 21 0x4EA7F0
  virtual void DrawDown(SDropItem* pcItem,
                        CGfxWinSurface* pcSurface);  // slot 34 0x4EA550
  virtual void DrawUp(SDropItem* pcItem,
                      CGfxWinSurface* pcSurface);  // slot 35 0x4EA590
  virtual void DrawOff(SDropItem* pcItem,
                       CGfxWinSurface* pcSurface);  // slot 36 0x4EA610
  virtual void DrawHover(SDropItem* pcItem,
                         CGfxWinSurface* pcSurface);  // slot 37 0x4EA5D0
  virtual void SetHover(SDropItem* pcItem);           // slot 38 0x4EA6D0
  virtual void Leave(SDropItem* pcItem);              // slot 39 0x4EA710
  virtual void SetDown(SDropItem* pcItem);            // slot 40 0x4EA650
  virtual void SetUp(SDropItem* pcItem);              // slot 41 0x4EA690

  void SetCloseOnLeave(bool bClose);          // 0x4EA380
  CDropNode* NodeAt(int iX, int iY);          // 0x4EA750 window-relative point
  void SetNotify(IDropListNotify* pcNotify);  // 0x4EAA90
  // the item under the cursor goes back to up (hover always, down unless
  // m_bPressOnly)
  void ClearHot() {
    if (m_pcHotNode) {
      SDropItem* pcItem = m_pcHotNode->m_pcItem;
      if (pcItem->m_iState == BTN_STATE_HOVER)
        Leave(pcItem);
      else if (pcItem->m_iState == BTN_STATE_DOWN && !m_bPressOnly)
        SetUp(pcItem);
      m_pcHotNode = NULL;
    }
  }
  void SetHoverItems(bool bHover) {
    if (m_bHoverItems != bHover) {
      m_bHoverItems = bHover;
      m_bDirty = true;
    }
  }
  void SetOpenRect(const SRect& rrc) { m_rcOpen = rrc; }
  void SetCloseOnPick(bool bClose) { m_bCloseOnPick = bClose; }
  SDropItem* AddItem(unsigned int uData, int iHeight,
                     const char* pcText);  // 0x4EAB10
  SDropItem* FindItem(unsigned int uId) { return m_cItems.GetItem(uId); }

  unsigned char m_bPressOnly
      : 1;  // +0x12C bit 0 only a press (not a held button) selects
  unsigned char m_bHoverItems : 1;  //        bit 1 items show a hover state
  unsigned char m_bUnk12cb2 : 1;    //        bit 2
  unsigned char m_bCloseOnLeave
      : 1;  //     bit 3 hide when the cursor leaves, show over m_rcOpen
  unsigned char m_bCloseOnPick : 1;  //     bit 4 hide when an item is picked
  unsigned long m_dwUnk130;          // +0x130
  SRect m_rcOpen;                    // +0x134 shows the list (window relative)
  int m_iHeight;                     // +0x144 total item height
  CLinkIDList<SDropItem, unsigned int> m_cItems;  // +0x148
  CDropNode* m_pcTopNode;                         // +0x158 first item in view
  CDropNode* m_pcHotNode;       // +0x15C item under the cursor
  SRect m_rcUnk160;             // +0x160
  IDropListNotify* m_pcNotify;  // +0x170
};

#endif
