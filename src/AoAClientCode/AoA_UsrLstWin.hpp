// The in-game list of the players (original:
// D:\dv\aoa\src\AoAClientCode\AoA_UsrLstWin.cpp, 0x41EB10-0x42086F, vtable
// 0x5944C4). m_pcImgFrame and "UserListTable" are the original's names.
#ifndef AOA_USRLSTWIN_HPP
#define AOA_USRLSTWIN_HPP

#include "DxSurface.hpp"
#include "GfxColor.hpp"
#include "GfxWinBtn.hpp"
#include "GfxWinTable.hpp"
#include "PtrDList.hpp"
#include "VarArray.hpp"
#include "WinMgr.hpp"

#define USERLIST_MARGINS 65u  // on both sides of the table

class CPlayer;

// The smallest size of the window.
struct SMinSize {
  void Set(unsigned int uNewWidth, unsigned int uNewHeight) {
    uWidth = uNewWidth;
    uHeight = uNewHeight;
  }
  unsigned int uWidth;
  unsigned int uHeight;
};

// VTABLE: AOA_2_8_0 0x594498 IGfxTableNotify
// VTABLE: AOA_2_8_0 0x5944B4 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x5944C4 CGfxWinBase
class CUserListWin : public CGfxWinBase,
                     public IGfxBtnListener,
                     public IGfxTableNotify  // 0xA1C bytes
{
 public:
  // the table's columns
  enum {
    ceName,
    ceRating,
    ceWinLoss,
    ceDisposition,
    ceTeam,
    ceShield,
    cePing,
    ceFps,
    ceShip,
    ceNumColumns
  };
  // the buttons that show and hide columns
  enum { ceBtnShip, ceBtnPing, ceBtnScore, ceNumBtns };

  SGfxTableCol* AddCol(const CStr& rcName, int iChars) {
    int iWidth = GetFont()->m_iWidth;
    return m_cTable.AddColumn(rcName, iWidth * iChars);
  }
  CUserListWin();                 // 0x41EB10
  virtual ~CUserListWin();        // 0x41F160
  virtual bool DrawBackground();  // slot 4 0x41FF40 draws the frame
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bRedraw);                // slot 15 0x41F910
  virtual void ScrollUp();                           // slot 28 0x41FA60
  virtual void ScrollDown();                         // slot 29 0x41FA90
  virtual void ScrollToTop();                        // slot 30 0x41FAC0
  virtual void ScrollToEnd();                        // slot 31 0x41FAF0
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x41FB20
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x41F2B0

  // IGfxBtnListener
  virtual void OnPress(unsigned long dwTag);    // 0x420260
  virtual void OnRelease(unsigned long dwTag);  // 0x4202C0
  // IGfxTableNotify
  virtual void OnClick(unsigned long dwTag, int iColumn, int iRow,
                       CGameWndMgr* pcMouse);  // 0x420320

  void AddPlayer(CPlayer* pcPlayer);  // 0x41F370
  void ShowDetails(
      CPlayer* pcSelf);  // 0x41F670 the columns only some players see
  void UpdateMinSize();  // 0x41F860
  void AdjustWindowSize() {
    if (m_bReady) {
      UpdateMinSize();
      SGfxTableCol* psColumn = m_cTable.GetColumn(ceName);
      int iHeight = m_rcWin.GetHeight();
      SetSize(m_sMinSize.uWidth + psColumn->m_iWidth - USERLIST_MARGINS,
              iHeight, true);
    }
  }
  void ShowColumn(int iColumn) {
    m_cTable.ShowColumn(iColumn);
    AdjustWindowSize();
  }
  void HideColumn(int iColumn) {
    m_cTable.HideColumn(iColumn);
    AdjustWindowSize();
  }
  void SetColumnVisible(int iColumn, bool bShow) {
    if (bShow)
      m_cTable.ShowColumn(iColumn);
    else
      m_cTable.HideColumn(iColumn);
    AdjustWindowSize();
  }
  unsigned int GetRow() { return m_uRow; }

  CGfxWinTable m_cTable;             // +0x134 "UserListTable"
  CPtrDataList<CPlayer> m_cPlayers;  // +0x94C by net ID
  CVarArray<CGfxWinBtn> m_cBtns;     // +0x95C
  unsigned int m_uRow;               // +0x970 the next row to fill
  DWORD m_dwUnusedA;                 // +0x974
  DWORD m_dwUnusedB;                 // +0x978
  BYTE m_abPadding[3];
  bool m_bDetails;   // +0x97F the shield and FPS columns show
  int m_iColsWidth;  // +0x980 of all but the name
  // parts of the picture
  SRect m_rcTopLeft;               // +0x984
  SRect m_rcTopRight;              // +0x994
  SRect m_rcBottomLeft;            // +0x9A4
  SRect m_rcBottomRight;           // +0x9B4
  SRect m_rcGround;                // +0x9C4 on the window: behind the table
  SRect m_rcTable;                 // +0x9D4 on the window
  SRect m_rcScroll;                // +0x9E4 on the window
  SRect m_rcSide;                  // +0x9F4
  SMinSize m_sMinSize;             // +0xA04
  bool m_bReady;                   // +0xA0C
  SGfxPackedColor m_sGroundColor;  // +0xA0D
  CDxSurface* m_pcImgFrame;        // +0xA18 the picture
};

typedef char CUserListWinSizeCheck[sizeof(CUserListWin) == 0xA1Cu ? 1 : -1];

#endif
