// The window that lists what is left of the systems of a ship
// (original: D:\dv\aoa\src\AoAClientCode\AoA_DamageDisp.cpp,
// 0x40B3C0-0x410A80).
// CDamageDisp and m_pcImgFrame are the original's names.
#ifndef AOA_DAMAGEDISP_HPP
#define AOA_DAMAGEDISP_HPP

// clang-format off: its users compile differently otherwise (docs/pch.md)
#include "GfxWinBase.hpp"
#include "Point.hpp"
#include "GameView.hpp"
#include "WinMgr.hpp"
#include "GfxWinTable.hpp"
#include "AoAGame.h"
#include "AoA_SceneObj.hpp"
#include "ShipSystemsView.hpp"
// clang-format on

// What the table shows of a system.
struct SDamageState  // 0x14 bytes
{
  enum { ceNone, ceOnline, ceOffline, ceBreached };

  SDamageState(CShipSystem*) {
    m_fDamage = -1.0f;
    m_fLevel = -1.0f;
    m_iState = ceNone;
    m_bAuto = false;
    m_bRepair = false;
    m_sColor.SetRGB(0u, 0u, 0u);
  }

  float m_fDamage;     // +0x00 part of it that is lost
  float m_fLevel;      // +0x04
  int m_iState;        // +0x08
  bool m_bAuto;        // +0x0C CShipSystem::m_bAutoRepair
  bool m_bRepair;      // +0x0D CShipSystem::m_bRepair
  SGfxColor m_sColor;  // +0x0E
};

// The colors of the damage window (m_cColors); the first one is below the
// slider, where repairs begin by themselves
#define DAMAGEDISP_AUTO_MARK 0u
#define DAMAGEDISP_THUMB_HOVER 1u  // its thumb under the mouse
#define DAMAGEDISP_THUMB_DOWN 2u   // its thumb while it is dragged
#define DAMAGEDISP_FRAME 3u        // of the slider, and its bar
#define DAMAGEDISP_COLORS 4u

// VTABLE: AOA_2_8_0 0x593BE8 IGfxSliderNotify
// VTABLE: AOA_2_8_0 0x593BEC IGfxTableNotify
// VTABLE: AOA_2_8_0 0x593C08 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x593C18 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x593C28 CShipSystemsView
// VTABLE: AOA_2_8_0 0x593C4C CGfxWinBase
class CDamageDisp : public CGfxWinBase,
                    public CShipSystemsView,
                    public IGfxBtnListener,
                    public IGfxBtnDrawNotify,
                    public IGfxTableNotify,
                    public IGfxSliderNotify  // 0xF78 bytes
{
 public:
  // the table's columns
  enum { ceSystem, ceAuto, ceDamage, cePercent, ceActive, ceRepair, ceStatus };
  // the buttons that show and hide things
  enum { ceBtnStatus, ceBtnRepair, ceBtnAuto, ceBtnDetails, ceNumBtns };
  // the sliders
  enum { ceAutoPoint, ceCurrentPoint, ceNumSliders };

  CDamageDisp();                  // 0x40B3C0
  virtual ~CDamageDisp();         // 0x40BC90
  virtual bool DrawBackground();  // slot 4 0x40D510 draws the frame
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);                 // slot 15 0x40D290
  virtual void ScrollUp();                           // slot 28 0x40D480
  virtual void ScrollDown();                         // slot 29 0x40D4B0
  virtual void ScrollToTop();                        // slot 30 0x40D4E0
  virtual void ScrollToEnd();                        // slot 31 0x418250
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x40C900
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x40C2F0

  // CShipSystemsView
  virtual void OnRepaired(CShipSystemManager* pcSystems);  // 0x40C2C0
  // IGfxBtnListener
  virtual void OnPress(unsigned long dwTag);    // 0x40DCB0
  virtual void OnRelease(unsigned long dwTag);  // 0x40DD60
  virtual void OnEnter(unsigned long dwTag) {}
  virtual void OnLeave(unsigned long dwTag) {}
  // IGfxBtnDrawNotify: the thumbs of the sliders
  virtual void OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient);  // 0x40E130
  virtual void OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                              SRect* prcClient);  // 0x40E1B0
  virtual void OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                           SRect* prcClient);  // 0x40E230
  virtual void OnDrawBtnOff(unsigned long dwTag, CGfxWinSurface* pcSurface,
                            SRect* prcClient) {}
  // IGfxTableNotify
  virtual void OnClick(unsigned long dwTag, int iColumn, int iRow,
                       CGameWndMgr* pcMouse);  // 0x40DE10
  virtual void OnDrawCell(unsigned long dwTag, int iColumn, int iRow,
                          SRect* prcCell,
                          CGfxWinSurface* pcSurface);  // 0x40DEA0
  // IGfxSliderNotify
  virtual void OnChange(unsigned long dwTag, int iPos);  // 0x40E0E0

  // small helpers of SetObject
  static void SetRow(CPtrDNode<CShipSystem>* pcNode, DWORD dwRow) {
    pcNode->SetNodeID(dwRow);
  }
  void AddState(CShipSystem* pcSystem) { m_cStates.AddItem(pcSystem); }
  void SetMax(int iMax) { m_iMax = iMax; }
  void SetAuto(int iAuto) { m_iAuto = iAuto; }
  void SetObject(CSceneObj* pcObj);           // 0x40BE90
  void UpdateSystems();                       // 0x40C480
  void UpdateSystem(CShipSystem* pcSystem);   // 0x40C4B0
  void UpdateMinSize();                       // 0x40D120
  void AdjustWindowSize(bool bAutoVertical);  // 0x40D1E0 (the original's name)
  // the sliders in place of the buttons along the bottom
  void ShowDetails(bool bShow) {
    if (m_bDetails == bShow) return;
    m_bDetails = bShow;
    for (unsigned int i = 0u; i < m_cDetailBtns.GetCount(); i++)
      m_cDetailBtns[i].SetVisible(!bShow);
    m_cSliders[ceAutoPoint].SetVisible(bShow);
    m_cSliders[ceCurrentPoint].SetVisible(bShow);
    Invalidate();
  }
  void ShowColumn(int iColumn) {
    m_cTable.ShowColumn(iColumn);
    AdjustWindowSize(false);
  }
  void HideColumn(int iColumn) {
    m_cTable.HideColumn(iColumn);
    AdjustWindowSize(false);
  }
  void SetColumnVisible(int iColumn, bool bShow) {
    if (bShow)
      m_cTable.ShowColumn(iColumn);
    else
      m_cTable.HideColumn(iColumn);
    AdjustWindowSize(false);
  }
  void DrawDetails(bool bAutoMark);  // 0x40D830

  CGfxWinTable m_cTable;          // +0x14C
  CVarArray<CGfxWinBtn> m_cBtns;  // +0x964
  CVarArray<CGfxWinBtn>
      m_cDetailBtns;  // +0x978 along the bottom while the details are hidden
  CVarArray<CGfxSlider> m_cSliders;                   // +0x98C
  CPtrDataList<CShipSystem> m_cSystems;               // +0x9A0 by row
  CLinkIDList<SDamageState, CShipSystem*> m_cStates;  // +0x9B0
  int m_iColsWidth;  // +0x9C0 of all but the first
  // parts of the picture
  SRect m_rcTopLeft;               // +0x9C4
  SRect m_rcTopRight;              // +0x9D4
  SRect m_rcBottomLeft;            // +0x9E4
  SRect m_rcBottomRight;           // +0x9F4
  SRect m_rcGround;                // +0xA04 on the window: behind the table
  SRect m_rcTitle;                 // +0xA14
  SRect m_rcTable;                 // +0xA24 on the window
  SRect m_rcScroll;                // +0xA34 on the window
  SRect m_rcDetails;               // +0xA44
  SRect m_rcSide;                  // +0xA54
  SRect m_rcBar;                   // +0xA64 what is left of a system
  SRect m_rcAutoOff;               // +0xA74
  SRect m_rcAutoOn;                // +0xA84
  SRect m_rcRepairOff;             // +0xA94
  SRect m_rcRepairOn;              // +0xAA4
  SRect m_rcActiveOn;              // +0xAB4
  SRect m_rcActiveOff;             // +0xAC4
  SRect m_rcCurrentSlider;         // +0xAD4 on the window
  SRect m_rcAutoSlider;            // +0xAE4 on the window
  CGdiFont m_cSmallFont;           // +0xAF4
  int m_iMax;                      // +0xF30
  int m_iAuto;                     // +0xF34
  CPoint m_ptDetails;              // +0xF38 on the window
  SIZE m_sBtnSize;                 // +0xF40
  CPoint m_ptTitle;                // +0xF48 on the window
  SGfxPackedColor m_sGroundColor;  // +0xF50
  CVarArray<SGfxPackedColor> m_cColors;  // +0xF58
  bool m_bReady;                         // +0xF6C
  bool m_bAdjust;            // +0xF6D fit the window before it is drawn
  bool m_bDetails;           // +0xF6E
  CDxSurface* m_pcImgFrame;  // +0xF70 the picture
  CSceneObj* m_pcObject;     // +0xF74
};

#if AOA_VERSION >= AOA_2_9_2
typedef char CDamageDispSizeCheck[sizeof(CDamageDisp) == 0xF74u ? 1 : -1];
#else
typedef char CDamageDispSizeCheck[sizeof(CDamageDisp) == 0xF78u ? 1 : -1];
#endif
typedef char SDamageStateSizeCheck[sizeof(SDamageState) == 0x14u ? 1 : -1];

#endif
