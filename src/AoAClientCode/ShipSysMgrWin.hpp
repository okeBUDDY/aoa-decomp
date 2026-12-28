// The window with a row for every ship system
// (original: D:\dv\aoa\src\AoAClientCode\ShipSysMgrWin.cpp).
#ifndef SHIPSYSMGRWIN_HPP
#define SHIPSYSMGRWIN_HPP

#include "GdiFont.hpp"
#include "ShipSysBarFrame.hpp"
#include "SysPowerBar.hpp"

class CGameWndMgr;

// The colors of an order button
#define ORDERBTN_ARROW 0u  // the arrow, pressed
#define ORDERBTN_ARROW_EDGE 1u
#define ORDERBTN_ARROW_OFF 2u  // the arrow, not pressed
#define ORDERBTN_FACE 3u
#define ORDERBTN_RIM 4u
#define ORDERBTN_LIGHT 5u  // the upper side
#define ORDERBTN_PINS 6u   // the ends left and right
#define ORDERBTN_COLORS 7u

// The button that chooses which of the two orders is shown.
// VTABLE: AOA_2_8_0 0x594DDC
class CShipSysOrderBtn : public CGfxWinBtn  // 0x194 bytes
{
 public:
  CShipSysOrderBtn(const CStr& rcName);
  virtual void Init();                    // slot 1 0x42DB20
  virtual void DrawDown();                // slot 34 0x42DBE0
  virtual void DrawUp();                  // slot 35 0x42E540
  virtual void DrawHover() { DrawUp(); }  // slot 37 0x42EEB0

  CVarArray<SGfxColor> m_cColors;  // +0x180
};

// The colors of the systems window
#define SYSWIN_GROUND 0u
#define SYSWIN_FRAME 1u
#define SYSWIN_LIGHT 2u  // the bright lines of the title
#define SYSWIN_TEXT 3u
#define SYSWIN_UNUSED 4u
#define SYSWIN_COLORS 5u

// VTABLE: AOA_2_8_0 0x594E84
class CShipSysMgrWin : public CGfxWinBase  // 0x184 bytes
{
 public:
  enum {
    ceTitleHeight = 20,  // above the first row
    ceRowHeight = 18,
    ceMinWidth = 220
  };

  CShipSysMgrWin();           // 0x42EEC0
  virtual ~CShipSysMgrWin();  // 0x42F080
  virtual bool
  DrawBackground();  // slot 4 0x42FA60 draws the frame and the title
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);  // slot 15 0x42F830
  virtual void OnChildFocus(CGfxWinBase* pcWin,
                            bool bFocused);  // slot 18 0x42F3B0
  virtual void OnChildPressed(
      CGfxWinBase* pcChild);  // slot 19 0x42F790 a button was pressed
  virtual void SetSurface(
      unsigned long dwSurface);  // slot 33 0x42F2A0 the surface: makes the font

  void MoveFrame(CShipSysBarFrame* pcFrame, bool bDown);  // 0x42F3F0
  int GetNeededHeight();                                  // 0x42F7D0
  void Layout();                                          // 0x42F960
  void LinkToObject(CGameShip* pcObject);  // 0x4300F0 (the original's name)
  void SetMouseHdlr(CGameWndMgr* pcMouseHdlr);  // 0x430710
  void CheckBar(CShipSysBarFrame* pcBar);       // 0x430750 only an assert
  void SetRange(float fMin, float fMax);        // 0x430790

  // puts a row at the end of the list in the ship's order
  void AddToOrder(CShipSysBarFrame* pcFrame) {
    m_cFramesInShipOrder.Add(pcFrame, false);
  }
  // give the rows that use power the range of the bars
  void UpdateRange() {
    for (CPtrDNode<CShipSysBarFrame>* pcNode = m_cFrames.m_pcFirstNode; pcNode;
         pcNode = pcNode->m_pcNext) {
      if (pcNode->m_pcItem->GetLinkToBase()->m_iType != ceSystemPowerPlant)
        pcNode->m_pcItem->SetRange(m_fMin, m_fMax);
    }
  }

  CVarArray<SGfxColor> m_cColors;  // +0x12C
  CGdiFont* m_pcTitleFont;         // +0x140 (the original's name)
  CPtrDataList<CShipSysBarFrame>
      m_cFrames;  // +0x144 owns them, in the player's order
  CPtrDataList<CShipSysBarFrame>
      m_cFramesInShipOrder;                     // +0x154 in the ship's order
  CSysPowerBar* m_pcPowerBar;                   // +0x164
  CGameShip* m_pcShip;                          // +0x168 not read
  float m_fMin;                                 // +0x16C
  float m_fMax;                                 // +0x170
  CPtrDataList<CShipSysBarFrame>* m_pcCurList;  // +0x174 the one shown
  CShipSysOrderBtn* m_pcOrderBtn;               // +0x178
  CShipSystemManager* m_pcSystems;              // +0x17C
  CGameWndMgr* m_pcMouseHdlr;                   // +0x180
};

typedef char CShipSysMgrWinSizeCheck[sizeof(CShipSysMgrWin) == 0x184u &&
                                             sizeof(CShipSysOrderBtn) == 0x194u
                                         ? 1
                                         : -1];

#endif
