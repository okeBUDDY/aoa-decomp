// 2D slider and table windows (original: D:\dv\aoa\src\GfxCode\WinTable.cpp,
// 0x5151C0-0x517EF0; slider vtable 0x59F004, table vtable 0x59F078). The table
// has columns and rows, each row a list of cells sorted by column; the owner
// draws the cells through ITableDrawNotify.
#ifndef WINTABLE_HPP
#define WINTABLE_HPP

#include "GfxWin.hpp"
#include "LinkList.hpp"

class CWinTable;
struct SWinTableRow;

// Slider listener.
// VTABLE: AOA_2_8_0 0x595764
class ISliderNotify {
 public:
  virtual void OnSlide(int iId, int iPos, SRect* psThumb) {}
};

// A bar with a thumb button that picks a position in m_iMin..m_iMax.
// VTABLE: AOA_2_8_0 0x59EFBC IWinBtnNotify
// VTABLE: AOA_2_8_0 0x59EFC0 IWinNotify
// VTABLE: AOA_2_8_0 0x59F004 CGfxWin
class CWinSlider : public CGfxWin, public IWinNotify, public IWinBtnNotify {
 public:
  CWinSlider();                                      // 0x5151C0
  virtual ~CWinSlider();                             // 0x515350
  virtual void OnSlide(int iPos, SRect* psThumb) {}  // slot 10 0x44E7E0

  // IWinNotify (own changes and the thumb's)
  virtual void OnWinMoved(SWinRef* pcRef, SRect* psWindow);  // 0x515AC0
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x515AE0
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x515A50
  virtual void OnWinMargins(SWinRef* pcRef, SRect* psMargins);     // 0x515B00
  // IWinBtnNotify
  virtual void OnPress(CWinBtn* pcBtn, bool bDown,
                       bool bInside);  // 0x53B940 (folded)

  void SetHorizontal(bool bHorizontal);  // 0x515420
  void SetMinThumb(int iSize);           // 0x515460
  void SetPage(int iPage);               // 0x515480
  void SetRange(int iMin, int iMax);     // 0x5154A0
  void SetPos(int iPos);                 // 0x5154F0
  void SetThumbMargins(int iLeft, int iTop, int iRight,
                       int iBottom);  // 0x515530
  void AddListener(ISliderNotify* pcSliderNotify,
                   IWinNotify* pcNotify);  // 0x5155B0
  int GetMin() const { return m_iMin; }
  int GetMax() const { return m_iMax; }
  void Step(int iBy) { SetPos(m_iPos + iBy); }
  void Grow(int iBy) { SetRange(m_iMin, m_iMax + iBy); }
  void PlaceThumb();  // 0x5156F0 thumb from position
  void ReadThumb();   // 0x515970 position from thumb
  // the area the thumb moves in
  void GetTrack(SRect* psTrack) {
    *psTrack = m_sInner;
    psTrack->left += m_sThumbMargins.left;
    psTrack->right -= m_sThumbMargins.right;
    psTrack->top += m_sThumbMargins.top;
    psTrack->bottom -= m_sThumbMargins.bottom;
  }
  void NotifySlide() {
    OnSlide(m_iPos, &m_cThumb.m_sScreen);
    for (unsigned int i = 0u; i < m_cSliderNotify.GetCount(); i++)
      m_cSliderNotify[i]->OnSlide(m_sRef.m_iId, m_iPos, &m_cThumb.m_sScreen);
  }

  CVarArray<ISliderNotify*> m_cSliderNotify;  // +0x114
  int m_iMin;                                 // +0x128
  int m_iMax;                                 // +0x12C
  int m_iPos;                                 // +0x130
  int m_iPage;            // +0x134 part of the range in view
  int m_iTrack;           // +0x138 length of the track in pixels
  int m_iMinThumb;        // +0x13C
  SRect m_sThumbMargins;  // +0x140
  CWinBtn m_cThumb;       // +0x150
  bool m_bPlacing;        // +0x284 PlaceThumb is moving the thumb
  bool m_bHorizontal;     // +0x285
};

// Why a cell needs drawing (SWinTableCell::m_uDirty, CWinTable::m_uDirty).
enum {
  TABLE_DIRTY_TEXT = 0x01,
  TABLE_DIRTY_DATA = 0x02,
  TABLE_DIRTY_COLOR = 0x04,
  TABLE_DIRTY_MOVED = 0x08,
  TABLE_DIRTY_IMAGE = 0x40,
  TABLE_DIRTY_ALL = 0xFFFFFFFFu
};

struct SWinTableCol {
  CStr m_cText;             // +0x00
  int m_iIndex;             // +0x0C
  int m_iWidth;             // +0x10
  int m_iIndent;            // +0x14 text offset from the column's left edge
  int m_iId;                // +0x18 only build 2.7.1 looks for it (0x5A4AB0)
  bool m_bUnused;           // +0x1C
  SWinColor m_sColor;       // +0x1D
  SWinColor m_sHoverColor;  // +0x21
  bool m_bVisible;          // +0x25
  bool m_bHover;            // +0x26 cells light up under the cursor
  unsigned long m_dwData;   // +0x28 passed on to the owner's draw
};

struct SWinPoint {
  SWinPoint() {}
  SWinPoint(int iX, int iY) {
    x = iX;
    y = iY;
  }
  void Set(int iX, int iY) {
    x = iX;
    y = iY;
  }

  int x, y;
};

// A picture drawn in a cell.
struct SWinTableImage {
  SWinTableImage() {
    m_bSet = false;
    m_dwImage = 0u;
  }

  bool m_bSet;              // +0x00
  unsigned long m_dwImage;  // +0x04
  SRect m_sSource;          // +0x08
  SRect m_sDrawn;           // +0x18 on screen
  SWinPoint m_sTexSize;     // +0x28
};

struct SWinTableCell {
  CStr m_cText;             // +0x00
  SWinTableRow* m_pcRow;    // +0x0C
  int m_iCol;               // +0x10
  unsigned long m_dwData;   // +0x14 owner's value
  SWinColor m_sColor;       // +0x18
  SRect m_sScreen;          // +0x1C
  bool m_bHasColor;         // +0x2C m_sColor instead of the column's
  unsigned int m_uDirty;    // +0x30 TABLE_DIRTY_*
  bool m_bHoverChanged;     // +0x34
  SWinTableImage m_sImage;  // +0x38
  bool m_bEnabled;          // +0x68
};

typedef CLinkIDNode<SWinTableCell, unsigned int> CWinTableCellNode;

struct SWinTableRow {
  // the cell in column iCol; bCreate adds it if it is missing
  SWinTableCell* GetCell(int iCol, bool bCreate);  // 0x515B20

  int m_iIndex;   // +0x00
  int m_iHeight;  // +0x04 below 1: the table's row height
  CLinkIDList<SWinTableCell, unsigned int> m_cCells;  // +0x08 by column
  bool m_bDirty;                                      // +0x18
};

typedef CLinkIDNode<SWinTableCol, unsigned int> CWinTableColNode;
typedef CLinkIDNode<SWinTableRow, unsigned int> CWinTableRowNode;

// What the owner needs to draw one cell.
struct SWinTableDraw {
  SWinTableDraw() {}

  SWinTableCell* m_pcCell;    // +0x00
  unsigned long m_dwData;     // +0x04
  SWinColor* m_psColor;       // +0x08
  unsigned long m_dwColData;  // +0x0C the column's m_dwData
  SRect m_sScreen;            // +0x10
  int m_iRow;                 // +0x20
  int m_iCol;                 // +0x24
  int m_iLine;                // +0x28 cells before it in view
  unsigned int m_uDirty;      // +0x2C TABLE_DIRTY_*
  SWinTableImage* m_psImage;  // +0x30
};

// VTABLE: AOA_2_8_0 0x59577C
class ITableDrawNotify {
 public:
  virtual void OnDrawCell(int iId, SWinTableDraw* psDraw) = 0;
  virtual void OnDrawn(int iId, int iLines) {}
};

// Table listener.
#define TABLEROW_LEFT_CELL -1   // OnHover's iRow when the cursor left a cell
#define TABLEROW_LEFT_TABLE -2  // or the whole table
// VTABLE: AOA_2_8_0 0x595768
class ITableNotify {
 public:
  virtual void OnCellAdded(int iId, SWinTableCell* pcCell) {}
  virtual void OnCellChanged(int iId, SWinTableCell* pcCell) {}
  virtual void OnLinesChanged(int iId, int iLines, int iOldLines) {}
  // iRow is a row or one of the TABLEROW_LEFT_ values
  virtual void OnHover(int iId, int iRow, SWinTableCell* pcCell, bool bOn) {}
  virtual void OnClick(int iId, int iRow, SWinTableCell* pcCell,
                       CGameWndMgr* pcMouse) {}
};

// VTABLE: AOA_2_8_0 0x59F030 IWinNotify
// VTABLE: AOA_2_8_0 0x59F074 ISliderNotify
// VTABLE: AOA_2_8_0 0x59F078 CGfxWin
class CWinTable : public CGfxWin, public ISliderNotify, public IWinNotify {
 public:
  CWinTable(const char* pcName);  // 0x515CD0
  // implicit dtor (0x44A400)
  virtual void Update();  // slot 4 0x5164E0 draws the cells in view
  virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse);  // slot 7 0x5160B0

  // ISliderNotify: scroll to the row
  virtual void OnSlide(int iId, int iPos, SRect* psThumb);  // 0x516A60
  // IWinNotify
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {}
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x516AB0

  void AddListener(ITableNotify* pcTableNotify,
                   IWinNotify* pcNotify);              // 0x515E60
  void SetDrawNotify(ITableDrawNotify* pcDrawNotify);  // 0x515FA0
  SRect* GetCellRect(int iRow, int iCol);  // 0x516010 NULL when not in view
  int GetLinesInView();                    // 0x516060
  SWinTableImage* GetCellImage(int iRow, int iCol);  // 0x516090
  void SetSlider(CWinSlider* pcSlider);              // 0x516480
  void RemoveRows(int iFirst);  // 0x516910 iFirst and all after it
  SWinTableRow* GetRow(int iRow, bool bCreate);  // 0x516AC0
  SWinTableCell* GetCell(int iRow, unsigned int uCol,
                         bool bCreate);                        // 0x516C70
  SWinTableCol* GetColumn(int iCol, bool bCreate);             // 0x516D40
  int AddColumn(const char* pcText, int iWidth, int iId);      // 0x516ED0
  void SetColumnWidth(unsigned int uCol, int iWidth);          // 0x516F60
  void SetColumnHover(unsigned int uCol, bool bHover);         // 0x516FE0
  void SetColumnColor(unsigned int uCol, SWinColor* psColor);  // 0x517060
  void SetColumnIndent(unsigned int uCol, int iIndent);        // 0x517100
  void SetRowHeight(int iRow, int iHeight);                    // 0x517170
  void SetRowHeight(int iHeight);  // 0x517190 for all rows without their own
  int InsertRow(int iRow, const char* pcText, unsigned long dwData,
                SWinColor* psColor);  // 0x5171A0
  int AddRow(const char* pcText, unsigned long dwData,
             SWinColor* psColor);  // 0x517270
  int AddLine(const char* pcText) { return AddRow(pcText, 0u, NULL); }
  void SetCell(int iRow, unsigned int uCol, const char* pcText,
               unsigned long dwData,
               SWinColor* psColor);  // 0x517340
  void SetCellImage(int iRow, unsigned int uCol, unsigned long dwImage,
                    SRect* psSource,
                    SWinPoint* psTexSize);  // 0x517490
  void SetRowGap(int iGap) { m_iRowGap = iGap; }
  void RemoveRow(int iRow);                       // 0x517550
  SWinTableCell* FindCell(int iRow, int iCol);    // 0x5175F0
  unsigned long GetCellData(int iRow, int iCol);  // 0x517610
  int FindRow(int iCol, unsigned long dwData);    // 0x517630 -1 if none

  SWinTableCol* ColumnAt(unsigned int uCol);  // or NULL past the end
  SWinTableCol* GetLastColumn();
  CWinTableRowNode* FindRowNode(SWinTableRow* pcRow);
  void ScrollTo(int iRow);
  unsigned int GetColumnCount() { return m_cCols.m_uNodeCount; }
  void NotifyHover(int iRow, SWinTableCell* pcCell, bool bOn) {
    for (unsigned int i = 0u; i < m_cTableNotify.GetCount(); i++)
      m_cTableNotify[i]->OnHover(GetId(), iRow, pcCell, bOn);
  }
  void NotifyLeave(int iRow) {
    for (unsigned int i = 0u; i < m_cTableNotify.GetCount(); i++)
      m_cTableNotify[i]->OnHover(GetId(), iRow, m_pcHoverCell, false);
  }

  CLinkIDList<SWinTableCol, unsigned int> m_cCols;  // +0x114
  CLinkIDList<SWinTableRow, unsigned int> m_cRows;  // +0x124
  int m_iRowHeight;                                 // +0x134
  bool m_bUnusedF;                                  // +0x138
  int m_iColGap;                                    // +0x13C
  int m_iRowGap;                                    // +0x140
  unsigned long m_dwUnusedD;                        // +0x144
  unsigned int m_uDirty;         // +0x148 TABLE_DIRTY_* for every cell
  int m_iLines;                  // +0x14C cells the last Update came to
  int m_iTextY;                  // +0x150 added to every cell's top
  bool m_bMouseOver;             // +0x154
  CWinTableRowNode* m_pcTopRow;  // +0x158 first row in view
  SWinTableCell* m_pcHoverCell;  // +0x15C
  CWinSlider* m_pcSlider;        // +0x160
  SWinColor m_sDisabledColor;    // +0x164
  CVarArray<ITableNotify*> m_cTableNotify;  // +0x168
  ITableDrawNotify* m_pcDrawNotify;         // +0x17C (name from the assert)
};

#endif
