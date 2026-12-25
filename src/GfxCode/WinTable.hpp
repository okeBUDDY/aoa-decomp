// 2D slider and table windows (original: D:\dv\aoa\src\GfxCode\WinTable.cpp,
// 0x5151c0-0x517ef0; slider vtable 0x59f004, table vtable 0x59f078). The table
// has columns and rows, each row a list of cells sorted by column; the owner
// draws the cells through ITableDrawNotify. Placeholder names except where
// noted.
#ifndef WINTABLE_HPP
#define WINTABLE_HPP

#include "GfxWin.hpp"
#include "../UtilCode/LinkList.hpp"

class CWinTable;
struct SWinTableRow;

// Slider listener.
class ISliderNotify
{
public:
    virtual void OnSlide(int iId, int iPos, SRect* psThumb) {}
};

// A bar with a thumb button that picks a position in m_iMin..m_iMax.
class CWinSlider : public CGfxWin, public IWinNotify, public IWinBtnNotify
{
public:
    CWinSlider();                                    // 0x5151c0
    virtual ~CWinSlider();                            // 0x515350
    virtual void OnSlide(int iPos, SRect* psThumb) {}       // slot 10 0x44e7e0

    // IWinNotify (own changes and the thumb's)
    virtual void OnWinMoved(SWinRef* pcRef, SRect* psWindow);                    // 0x515ac0
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);   // 0x515ae0
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x515a50
    virtual void OnWinMargins(SWinRef* pcRef, SRect* psMargins);                 // 0x515b00
    // IWinBtnNotify
    virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside) {}            // 0x53b940

    void SetHorizontal(bool bHorizontal);            // 0x515420
    void SetMinThumb(int iSize);                     // 0x515460
    void SetPage(int iPage);                         // 0x515480
    void SetRange(int iMin, int iMax);               // 0x5154a0
    void SetPos(int iPos);                           // 0x5154f0
    void SetThumbMargins(int iLeft, int iTop, int iRight, int iBottom);   // 0x515530
    void AddListener(ISliderNotify* pcSliderNotify, IWinNotify* pcNotify);      // 0x5155b0
    int  GetMin() const { return m_iMin; }
    int  GetMax() const { return m_iMax; }
    void Step(int iBy) { SetPos(m_iPos + iBy); }
    void Grow(int iBy) { SetRange(m_iMin, m_iMax + iBy); }
    void PlaceThumb();                               // 0x5156f0 thumb from position
    void ReadThumb();                                // 0x515970 position from thumb
    // the area the thumb moves in
    void GetTrack(SRect* psTrack)
    {
        *psTrack = m_sInner;
        psTrack->left += m_sThumbMargins.left;
        psTrack->right -= m_sThumbMargins.right;
        psTrack->top += m_sThumbMargins.top;
        psTrack->bottom -= m_sThumbMargins.bottom;
    }
    void NotifySlide()
    {
        OnSlide(m_iPos, &m_cThumb.m_sScreen);
        for (unsigned int i = 0; i < m_cSliderNotify.GetCount(); i++)
            m_cSliderNotify[i]->OnSlide(m_sRef.m_iId, m_iPos, &m_cThumb.m_sScreen);
    }

    CVarArray<ISliderNotify*> m_cSliderNotify;       // +0x114
    int           m_iMin;            // +0x128
    int           m_iMax;            // +0x12c
    int           m_iPos;            // +0x130
    int           m_iPage;           // +0x134 part of the range in view
    int           m_iTrack;          // +0x138 length of the track in pixels
    int           m_iMinThumb;       // +0x13c
    SRect         m_sThumbMargins;   // +0x140
    CWinBtn       m_cThumb;          // +0x150
    bool          m_bPlacing;        // +0x284 PlaceThumb is moving the thumb
    bool          m_bHorizontal;     // +0x285
};

// Why a cell needs drawing (SWinTableCell::m_uDirty, CWinTable::m_uDirty).
enum
{
    TABLE_DIRTY_TEXT  = 0x01,
    TABLE_DIRTY_DATA  = 0x02,
    TABLE_DIRTY_COLOR = 0x04,
    TABLE_DIRTY_MOVED = 0x08,
    TABLE_DIRTY_IMAGE = 0x40,
    TABLE_DIRTY_ALL   = 0xffffffff
};

struct SWinTableCol
{
    CStr          m_cText;           // +0x00
    int           m_iIndex;          // +0x0c
    int           m_iWidth;          // +0x10
    int           m_iIndent;         // +0x14 text offset from the column's left edge
    int           m_iUnk18;          // +0x18
    bool          m_bUnk1c;          // +0x1c
    SWinColor     m_sColor;          // +0x1d
    SWinColor     m_sHoverColor;     // +0x21
    bool          m_bVisible;        // +0x25
    bool          m_bHover;          // +0x26 cells light up under the cursor
    unsigned long m_dwUnk28;         // +0x28 passed on to the owner's draw
};

struct SWinPoint
{
    SWinPoint() {}
    SWinPoint(int iX, int iY) { x = iX; y = iY; }
    void Set(int iX, int iY) { x = iX; y = iY; }

    int x, y;
};

// A picture drawn in a cell.
struct SWinTableImage
{
    SWinTableImage() { m_bSet = false; m_dwImage = 0; }

    bool          m_bSet;            // +0x00
    unsigned long m_dwImage;         // +0x04
    SRect         m_sSource;         // +0x08
    SRect         m_sDrawn;          // +0x18 on screen
    SWinPoint     m_sUnk28;          // +0x28
};

struct SWinTableCell
{
    CStr          m_cText;           // +0x00
    SWinTableRow* m_pcRow;           // +0x0c
    int           m_iCol;            // +0x10
    unsigned long m_dwData;          // +0x14 owner's value
    SWinColor     m_sColor;          // +0x18
    SRect         m_sScreen;         // +0x1c
    bool          m_bHasColor;       // +0x2c m_sColor instead of the column's
    unsigned int  m_uDirty;          // +0x30 TABLE_DIRTY_*
    bool          m_bHoverChanged;   // +0x34
    SWinTableImage m_sImage;         // +0x38
    bool          m_bEnabled;        // +0x68
};

typedef CLinkIDNode<SWinTableCell, unsigned int> CWinTableCellNode;

struct SWinTableRow
{
    // the cell in column iCol; bCreate adds it if it is missing
    SWinTableCell* GetCell(int iCol, bool bCreate);  // 0x515b20

    int           m_iIndex;          // +0x00
    int           m_iHeight;         // +0x04 below 1: the table's row height
    CLinkIDList<SWinTableCell, unsigned int> m_cCells;   // +0x08 by column
    bool          m_bDirty;          // +0x18
};

typedef CLinkIDNode<SWinTableCol, unsigned int> CWinTableColNode;
typedef CLinkIDNode<SWinTableRow, unsigned int> CWinTableRowNode;

// What the owner needs to draw one cell.
struct SWinTableDraw
{
    SWinTableDraw() {}

    SWinTableCell* m_pcCell;         // +0x00
    unsigned long m_dwData;          // +0x04
    SWinColor*    m_psColor;         // +0x08
    unsigned long m_dwUnk0c;         // +0x0c the column's m_dwUnk28
    SRect         m_sScreen;         // +0x10
    int           m_iRow;            // +0x20
    int           m_iCol;            // +0x24
    int           m_iLine;           // +0x28 row on screen
    unsigned int  m_uDirty;          // +0x2c TABLE_DIRTY_*
    SWinTableImage* m_psImage;       // +0x30
};

class ITableDrawNotify
{
public:
    virtual void OnDrawCell(int iId, SWinTableDraw* psDraw) = 0;
    virtual void OnDrawn(int iId, int iLines) = 0;
};

// Table listener.
class ITableNotify
{
public:
    virtual void OnCellAdded(int iId, SWinTableCell* pcCell) {}
    virtual void OnCellChanged(int iId, SWinTableCell* pcCell) {}
    virtual void OnLinesChanged(int iId, int iLines, int iOldLines) {}
    // iRow is -1 when the cursor left a cell, -2 when it left the table
    virtual void OnHover(int iId, int iRow, SWinTableCell* pcCell, bool bOn) {}
    virtual void OnClick(int iId, int iRow, SWinTableCell* pcCell, CGameWndMgr* pcMouse) {}
};

class CWinTable : public CGfxWin, public ISliderNotify, public IWinNotify
{
public:
    CWinTable(const char* pcName);                   // 0x515cd0
    // implicit dtor (0x44a400)
    virtual void Update();                           // slot 4 0x5164e0 draws the cells in view
    virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse);  // slot 7 0x5160b0

    // ISliderNotify: scroll to the row
    virtual void OnSlide(int iId, int iPos, SRect* psThumb);                     // 0x516a60
    // IWinNotify
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {}
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x516ab0

    void AddListener(ITableNotify* pcTableNotify, IWinNotify* pcNotify);         // 0x515e60
    void SetDrawNotify(ITableDrawNotify* pcDrawNotify);                          // 0x515fa0
    SRect* GetCellRect(int iRow, int iCol);          // 0x516010 NULL when not in view
    int  GetLinesInView();                           // 0x516060
    SWinTableImage* GetCellImage(int iRow, int iCol);            // 0x516090
    void SetSlider(CWinSlider* pcSlider);            // 0x516480
    void RemoveRows(int iFirst);                     // 0x516910 iFirst and all after it
    SWinTableRow* GetRow(int iRow, bool bCreate);    // 0x516ac0
    SWinTableCell* GetCell(int iRow, unsigned int uCol, bool bCreate);           // 0x516c70
    SWinTableCol* GetColumn(int iCol, bool bCreate); // 0x516d40
    int  AddColumn(const char* pcText, int iWidth, int iUnk18);                  // 0x516ed0
    void SetColumnWidth(unsigned int uCol, int iWidth);          // 0x516f60
    void SetColumnHover(unsigned int uCol, bool bHover);         // 0x516fe0
    void SetColumnColor(unsigned int uCol, SWinColor* psColor);  // 0x517060
    void SetColumnIndent(unsigned int uCol, int iIndent);        // 0x517100
    void SetRowHeight(int iRow, int iHeight);        // 0x517170
    void SetRowHeight(int iHeight);                  // 0x517190 for all rows without their own
    int  InsertRow(int iRow, const char* pcText, unsigned long dwData, SWinColor* psColor);   // 0x5171a0
    int  AddRow(const char* pcText, unsigned long dwData, SWinColor* psColor);   // 0x517270
    int  AddLine(const char* pcText) { return AddRow(pcText, 0, NULL); }
    void SetCell(int iRow, unsigned int uCol, const char* pcText, unsigned long dwData,
        SWinColor* psColor);                         // 0x517340
    void SetCellImage(int iRow, unsigned int uCol, unsigned long dwImage, SRect* psSource,
        SWinPoint* psUnk);                           // 0x517490
    void SetRowGap(int iGap) { m_iRowGap = iGap; }
    void RemoveRow(int iRow);                        // 0x517550
    SWinTableCell* FindCell(int iRow, int iCol);     // 0x5175f0
    unsigned long GetCellData(int iRow, int iCol);   // 0x517610
    int  FindRow(int iCol, unsigned long dwData);    // 0x517630 -1 if none

    // the column at uCol, or NULL past the end
    SWinTableCol* ColumnAt(unsigned int uCol)
    {
        CWinTableColNode* pcNode = m_cCols.GetNode(uCol);
        return pcNode ? pcNode->m_pcItem : NULL;
    }

    CWinTableRowNode* FindRowNode(SWinTableRow* pcRow)
    {
        for (CWinTableRowNode* pcNode = m_cRows.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem == pcRow)
                return pcNode;
        return NULL;
    }
    void ScrollTo(int iRow)
    {
        SWinTableRow* pcRow = GetRow(iRow, false);
        if (pcRow)
        {
            m_pcTopRow = FindRowNode(pcRow);
            m_uDirty = TABLE_DIRTY_ALL;
        }
    }
    unsigned int GetColumnCount() { return m_cCols.m_uNodeCount; }
    SWinTableCol* GetLastColumn() { return m_cCols.m_pcLastNode->m_pcItem; }
    void NotifyHover(int iRow, SWinTableCell* pcCell, bool bOn)
    {
        for (unsigned int i = 0; i < m_cTableNotify.GetCount(); i++)
            m_cTableNotify[i]->OnHover(GetId(), iRow, pcCell, bOn);
    }
    void NotifyLeave(int iRow)
    {
        for (unsigned int i = 0; i < m_cTableNotify.GetCount(); i++)
            m_cTableNotify[i]->OnHover(GetId(), iRow, m_pcHoverCell, false);
    }

    CLinkIDList<SWinTableCol, unsigned int> m_cCols;     // +0x114
    CLinkIDList<SWinTableRow, unsigned int> m_cRows;     // +0x124
    int           m_iRowHeight;      // +0x134
    bool          m_bUnk138;         // +0x138
    int           m_iColGap;         // +0x13c
    int           m_iRowGap;         // +0x140
    unsigned long m_dwUnk144;        // +0x144
    unsigned int  m_uDirty;          // +0x148 TABLE_DIRTY_* for every cell
    int           m_iLines;          // +0x14c rows drawn by the last Update
    int           m_iTextY;          // +0x150 added to every cell's top
    bool          m_bMouseOver;      // +0x154
    CWinTableRowNode* m_pcTopRow;    // +0x158 first row in view
    SWinTableCell* m_pcHoverCell;    // +0x15c
    CWinSlider*   m_pcSlider;        // +0x160
    SWinColor     m_sDisabledColor;  // +0x164
    CVarArray<ITableNotify*> m_cTableNotify;     // +0x168
    ITableDrawNotify* m_pcDrawNotify;    // +0x17c (name from the assert)
};

#endif
