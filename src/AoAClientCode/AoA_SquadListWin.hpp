// The in-game list of squads and the small window a double click on a squad
// opens (original: D:\dv\aoa\src\AoAClientCode\AoA_SquadListWin.cpp,
// 0x417110-0x41A2EF). m_pcImgFrame is the original's name.
#ifndef AOA_SQUADLISTWIN_HPP
#define AOA_SQUADLISTWIN_HPP

#include "AOAStationDlg.h"
#include "GfxColor.hpp"
#include "GfxWinTable.hpp"
#include "Point.hpp"
#include "SquadMgr.hpp"
#include "VarArray.hpp"
#include "WinMgr.hpp"

#define SQUADLIST_BOTTOM_SPACE 5  // below the rows

class CDxImageMgr;

// VTABLE: AOA_2_8_0 0x59407C CSquadDataView
// VTABLE: AOA_2_8_0 0x5940A4 ISquadListener
// VTABLE: AOA_2_8_0 0x594104 IGfxTableNotify
// VTABLE: AOA_2_8_0 0x594120 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x594130 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x594140 CGfxWinBase
class CSquadListWin : public CGfxWinBase,
                      public IGfxBtnListener,
                      public IGfxBtnDrawNotify,
                      public IGfxTableNotify,
                      public ISquadListener,
                      public CSquadDataView  // 0xE98 bytes
{
 public:
  // the table's columns
  enum { ceIcon, ceSquad, ceDisposition, ceScore, ceOnline, ceNumColumns };
  // the buttons that show and hide columns
  enum { ceBtnIcon, ceBtnDisposition, ceBtnScore, ceBtnOnline, ceNumBtns };

  SGfxTableCol* AddColumnOfChars(const CStr& rcName, int iChars) {
    int iWidth = GetFont()->m_iWidth;
    return m_cTable.AddColumn(rcName, iWidth * iChars);
  }
  CSquadListWin();                // 0x417110
  virtual ~CSquadListWin();       // 0x4177C0
  virtual bool DrawBackground();  // slot 4 0x418280 draws the frame
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);                 // slot 15 0x4180C0
  virtual void ScrollUp();                           // slot 28 0x40D480
  virtual void ScrollDown();                         // slot 29 0x40D4B0
  virtual void ScrollToTop();                        // slot 30 0x40D4E0
  virtual void ScrollToEnd();                        // slot 31 0x418250
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x4179A0
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x4178D0

  // IGfxBtnListener
  virtual void OnPress(unsigned long dwTag);    // 0x418620
  virtual void OnRelease(unsigned long dwTag);  // 0x4186C0
  // IGfxTableNotify
  virtual void OnClick(unsigned long dwTag, int iColumn, int iRow,
                       CGameWndMgr* pcMouse);  // 0x418760
  virtual void OnDrawCell(unsigned long dwTag, int iColumn, int iRow,
                          SRect* prcCell,
                          CGfxWinSurface* pcSurface);  // 0x418890
  // CSquadDataView, nothing to do (folded with other empty functions)
  virtual void OnData(SSquadData* pcSquad, int iWhich);
  virtual void OnRemoved(SSquadData* pcSquad);
  virtual void OnChanged(SSquadData* pcSquad);
  virtual void OnUnusedEvent(SSquadData* pcSquad, int iUnused);
  // ISquadListener: a squad to add to the list
  virtual void OnSquadAdded(struct SSquadData* psSquad);  // 0x418600

  void UpdateMinSize();                       // 0x417F70
  void AdjustWindowSize(bool bAutoVertical);  // 0x418030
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

  CGfxWinTable m_cTable;                // +0x14C
  CVarArray<CGfxWinBtn> m_cBtns;        // +0x964
  CVarArray<CGfxWinBtn> m_cDetailBtns;  // +0x978 along the bottom
  int m_iColsWidth;                     // +0x98C of all but the squad's name
  // parts of the picture
  SRect m_rcTopLeft;               // +0x990
  SRect m_rcTopRight;              // +0x9A0
  SRect m_rcBottomLeft;            // +0x9B0
  SRect m_rcBottomRight;           // +0x9C0
  SRect m_rcGround;                // +0x9D0 on the window: behind the table
  SRect m_rcTitle;                 // +0x9E0
  SRect m_rcTable;                 // +0x9F0 on the window
  SRect m_rcScroll;                // +0xA00 on the window
  SRect m_rcDetails;               // +0xA10
  SRect m_rcSide;                  // +0xA20
  CGdiFont m_cSmallFont;           // +0xA30
  CPoint m_ptDetails;              // +0xE6C on the window
  SIZE m_sBtnSize;                 // +0xE74
  CPoint m_ptTitle;                // +0xE7C on the window
  SGfxPackedColor m_sGroundColor;  // +0xE84
  bool m_bReady;                   // +0xE8C
  bool m_bAdjust;                  // +0xE8D fit the window before it is drawn
  CDxSurface* m_pcImgFrame;        // +0xE90 the picture
  CDxImageMgr* m_pcImageMgr;       // +0xE94
};

// A squad's own window.
// VTABLE: AOA_2_8_0 0x594208 CSquadDataView
// VTABLE: AOA_2_8_0 0x594230 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x594240 IGfxTableNotify
// VTABLE: AOA_2_8_0 0x59425C CGfxWinBase
class CSquadPopupWin : public CGfxWinBase,
                       public IGfxTableNotify,
                       public IGfxBtnListener,
                       public CSquadDataView  // 0xFB0 bytes
{
 public:
  CSquadPopupWin(CDxSurface* pcImageSurface);  // 0x4188A0
  virtual ~CSquadPopupWin();                   // 0x418C10
  virtual void SetText(const char* pcText);  // slot 2 0x418D40 the squad's name
  virtual bool DrawBackground();             // slot 4 0x419720 draws the frame
  virtual CGfxWinBase* MouseHit(CGameWndMgr* pcMouse);  // slot 6 0x4194D0
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);                 // slot 15 0x4195F0
  virtual void ScrollUp();                           // slot 28 0x419D20
  virtual void ScrollDown();                         // slot 29 0x419D50
  virtual void ScrollToTop();                        // slot 30 0x419D80
  virtual void ScrollToEnd();                        // slot 31 0x419DB0
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x419010
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x4193F0

  // IGfxTableNotify
  virtual void OnClick(unsigned long dwTag, int iColumn, int iRow,
                       CGameWndMgr* pcMouse);  // 0x402060 (folded)
  virtual void OnDrawCell(unsigned long dwTag, int iColumn, int iRow,
                          SRect* prcCell,
                          CGfxWinSurface* pcSurface);  // 0x418890 (folded)
  // CSquadDataView, nothing to do (folded with other empty functions)
  virtual void OnData(SSquadData* pcSquad, int iWhich);
  virtual void OnRemoved(SSquadData* pcSquad);
  virtual void OnChanged(SSquadData* pcSquad);
  virtual void OnUnusedEvent(SSquadData* pcSquad, int iUnused);
  // IGfxBtnListener
  virtual void OnRelease(unsigned long dwTag);  // 0x419DE0

  // how much wider the name is than the picture has room for
  int GetExtraWidth() { return m_rcName.GetWidth() - m_iNameRoom; }
  void UpdateMinSize();  // 0x419E00
  void AdjustWindowSize() {
    if (!m_bReady) return;
    UpdateMinSize();
    m_cTable.GetColumn(0);
    int iRows = m_cTable.m_iRowsHeight;
    int iHeight =
        GetHeight() - m_rcTable.GetHeight() + iRows + SQUADLIST_BOTTOM_SPACE;
    SetSize(m_sMinSize.cx, iHeight, true);
  }

  CGfxWinTable m_cTable;  // +0x144
  int m_iColsWidth;       // +0x95C 0
  // parts of the picture
  SRect m_rcTopLeft;       // +0x960
  SRect m_rcTopRight;      // +0x970
  SRect m_rcBottomLeft;    // +0x980
  SRect m_rcBottomRight;   // +0x990
  SRect m_rcGround;        // +0x9A0 on the window
  SRect m_rcName;          // +0x9B0 on the window
  SRect m_rcTable;         // +0x9C0 on the window
  SRect m_rcClose;         // +0x9D0
  int m_iNameRoom;         // +0x9E0 the width the picture has for the name
  CGdiFont m_cNameFont;    // +0x9E4
  CGfxWinBtn m_cCloseBtn;  // +0xE20
  SGfxPackedColor m_sGroundColor;  // +0xFA0
  bool m_bReady;                   // +0xFA8
  bool m_bAdjust;                  // +0xFA9
  CDxSurface* m_pcImgFrame;        // +0xFAC the list window's picture
};

#if AOA_VERSION >= AOA_2_9_2
typedef char CSquadListWinSizeCheck[sizeof(CSquadListWin) == 0xE94u ? 1 : -1];
#else
typedef char CSquadListWinSizeCheck[sizeof(CSquadListWin) == 0xE98u ? 1 : -1];
#endif
#if AOA_VERSION >= AOA_2_9_2
typedef char CSquadPopupWinSizeCheck[sizeof(CSquadPopupWin) == 0xFACu ? 1 : -1];
#else
typedef char CSquadPopupWinSizeCheck[sizeof(CSquadPopupWin) == 0xFB0u ? 1 : -1];
#endif

#endif
