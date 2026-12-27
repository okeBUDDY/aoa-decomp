// Table window (original: D:\dv\aoa\src\GfxCode\GfxWinTable.cpp,
// 0x4f2960-0x4f7050, vtable 0x59ebf0, 34 slots, 0x818 bytes). Rows of cells
// under column headers, with a scroll bar and a text window that edits one
// cell in place. Class and method names are placeholders; lRow, lColumn and the
// local names in the asserts are the original's.
#ifndef GFXWINTABLE_HPP
#define GFXWINTABLE_HPP

#include "GfxWinBase.hpp"
#include "GfxSlider.hpp"
#include "GfxTxtWin.hpp"
#include "GdiFont.hpp"
#include "Rect.hpp"
#include "LinkList.hpp"

class CGameWndMgr;

// How a column's header and cells are aligned.
enum
{
    TABLE_ALIGN_LEFT,
    TABLE_ALIGN_RIGHT,
    TABLE_ALIGN_CENTER
};

// One column (0x8d8 bytes).
struct SGfxTableCol
{
    SGfxTableCol();                                  // 0x4f2960

    void SetAlign(int iAlign) { m_iAlign = iAlign; }

    int           lColumn;           // +0x000
    int           m_iWidth;          // +0x004
    int           m_iIndent;         // +0x008 kept free at both sides
    int           m_iHeaderHeight;   // +0x00c of the header's text
    CStr          m_cText;           // +0x010
    unsigned long m_dwUnk1c;         // +0x01c
    unsigned char m_bHidden : 1;     // +0x020 bit 0
    unsigned char m_bUnk20b1 : 1;    //        bit 1
    unsigned char m_bUnk20b2 : 1;    //        bit 2
    unsigned char m_bEditable : 1;   //        bit 3 new cells can be edited
    unsigned char m_bNoFill : 1;     //        bit 4 the background is left alone
    unsigned char m_bHover : 1;      //        bit 5 cells light up and take clicks
    unsigned char m_bOwnerDraw : 1;  //        bit 6
    unsigned char m_bFocusEdit : 1;  //        bit 7 the edit window gets the focus
    unsigned long m_dwUnk24;         // +0x024
    SGfxWinUnk84  m_sUnk28;          // +0x028
    int           m_iAlign;          // +0x044 TABLE_ALIGN_*
    int           m_iHeaderAlign;    // +0x048
    CGfx50a250    m_cHeaderFont;     // +0x04c
    CGfx50a250    m_cFont;           // +0x488
    SGfxColor     m_sHoverColor;     // +0x8c4 text of the cell under the cursor
    SRect         m_rcScreen;        // +0x8c8
};

// One cell (0x30 bytes).
struct SGfxTableCell
{
    SGfxTableCell()
    {
        lColumn = -1;
        lRow = -1;
        m_sColor.Set(0, 0, 0, 0xff);
        m_bEditable = false;
        m_bEnabled = true;
    }
    void SetColor(const SGfxColor& rsColor) { m_sColor = rsColor; }
    CStr& GetText() { return m_cText; }
    unsigned long GetData() const { return m_dwData; }

    int           lColumn;           // +0x00
    int           lRow;              // +0x04
    CStr          m_cText;           // +0x08
    unsigned long m_dwData;          // +0x14 owner's value
    SGfxColor     m_sColor;          // +0x18
    SRect         m_rcScreen;        // +0x1c
    bool          m_bEditable;       // +0x2c
    bool          m_bEnabled;        // +0x2d
};

typedef CLinkIDNode<SGfxTableCell, unsigned int> CGfxTableCellNode;

// One row (0x2c bytes).
struct SGfxTableRow
{
    SGfxTableRow(int iRow)
    {
        lRow = iRow;
        m_dwData = 0;
        m_iHeight = 0;
        m_rcScreen.left = 0;
        m_rcScreen.top = 0;
        m_rcScreen.right = 0;
        m_rcScreen.bottom = 0;
    }

    int           lRow;              // +0x00
    unsigned long m_dwData;          // +0x04 owner's value
    int           m_iHeight;         // +0x08
    SRect         m_rcScreen;        // +0x0c
    CLinkIDList<SGfxTableCell, unsigned int> m_cCells;   // +0x1c by column
};

typedef CLinkIDNode<SGfxTableCol, unsigned int> CGfxTableColNode;
typedef CLinkIDNode<SGfxTableRow, unsigned int> CGfxTableRowNode;

// The table's owner.
// VTABLE: AOA_2_8_0 0x593cd8
class IGfxTableNotify
{
public:
    // a cell is about to be edited (bBegin; false refuses) or no longer is
    virtual bool OnEdit(unsigned long dwTag, SGfxTableCell* psCell, bool bBegin, CGfxTxtWin* pcEdit) { return true; }
    virtual void OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse) {}
    virtual void OnHover(unsigned long dwTag, SGfxTableCell* psCell, CGameWndMgr* pcMouse) {}
    virtual void OnDrawCell(unsigned long dwTag, int iColumn, int iRow, SRect* prcCell, CGfxWinPart* pcSurface) {}
    // the edited text is about to be stored; false refuses
    virtual bool OnEdited(unsigned long dwTag, SGfxTableCell* psCell, CStr* pcText) { return true; }
    // a key was typed into the edited cell; true if pcText was changed
    virtual bool OnEditKey(unsigned long dwTag, SGfxTableCell* psCell, CKeyMgr* pcKeyMgr, CStr* pcText) { return false; }
    virtual void OnSelect(unsigned long dwTag, int iRow, unsigned long dwData) {}
};

// VTABLE: AOA_2_8_0 0x59ebe8 IGfxTxtNotify
// VTABLE: AOA_2_8_0 0x59ebec IGfxSliderNotify
// VTABLE: AOA_2_8_0 0x59ebf0 CGfxWinBase
class CGfxWinTable : public CGfxWinBase, public IGfxSliderNotify, public IGfxTxtNotify
{
public:
    CGfxWinTable();                                  // 0x4f2a20
    virtual ~CGfxWinTable();                         // 0x4f2e50

    virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);       // slot 3 0x4f6640
    virtual bool Unknown4() { return true; }                 // slot 4 0x4f0bc0 (folded)
    virtual bool ClearDirty();                       // slot 5 0x4f46b0 draws the table
    virtual CGfxWinBase* Unknown6(CGameWndMgr* pcMouse);         // slot 6 0x4f61d0
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw); // slot 15 0x4f4300
    virtual void Hide();                             // slot 21 0x4f3160
    virtual void Show();                             // slot 23 0x4f3180
    virtual void Unfocus(bool bChildOnly);           // slot 25 0x4f67f0
    virtual void Unknown28();                        // slot 28 0x4f31a0 scroll up a row
    virtual void Unknown29();                        // slot 29 0x4f3250 scroll down a row
    virtual void Unknown30();                        // slot 30 0x4f3320 scroll to the first row
    virtual void Unknown31();                        // slot 31 0x4f33d0 scroll to the last row, or back
    virtual void Unknown33(unsigned long dwArg);     // slot 33 0x4f5b70

    // IGfxSliderNotify
    virtual void OnChange(unsigned long dwTag, int iPos);        // 0x4f6830
    // IGfxTxtNotify: the edit window's text is done
    virtual void OnLine(unsigned long dwTag, CStr* pcText);      // 0x4f65c0

    virtual void RemoveRows();                       // slot 34 0x4f3060
    bool PickCell(SGfxTableRow* psRow, int iColX, int iX, SGfxTableCol*& rpsCol, SGfxTableCell*& rpsCell);
    CDxSurface* GetSurface() { return m_pcSurface; }
    void SetColsChanged() { m_bColsChanged = true; }
    SGfxTableCol* AddColumn(const CStr& rcText, int iWidth);     // 0x4f34e0
    CGfxTableRowNode* GetRowNode(unsigned int uRow, bool bCreate);               // 0x4f3640
    CGfxTableCellNode* GetCellNode(SGfxTableRow* psRowInfo, unsigned int uColumn, bool bCreate);   // 0x4f38c0
    SGfxTableCol* GetColumn(int iColumn);            // 0x4f3ba0
    SGfxTableCell* SetCell(int iColumn, unsigned int uRow, const char* pcText, unsigned long dwData);  // 0x4f3bd0
    SGfxTableCell* AddRow(int iColumn, const char* pcText, unsigned long dwData);    // 0x4f3e60
    void HideColumn(const CStr& rcText);             // 0x4f4100
    void HideColumn(int iColumn);                    // 0x4f41b0
    void ShowColumn(const CStr& rcText);             // 0x4f4200
    void ShowColumn(int iColumn);                    // 0x4f42b0
    void PlaceColumns();                             // 0x4f4410
    void PlaceRows();                                // 0x4f44b0
    void SetColumnWidth(int iColumn, int iWidth);    // 0x4f4530
    void InvalidateColumn(int iColumn);              // 0x4f4570
    int  MeasureHeader();                            // 0x4f5450
    int  MeasureRow(SGfxTableRow* psRow);            // 0x4f57b0
    void SetRowData(int iRow, unsigned long dwData);     // 0x4f5e00
    unsigned long GetRowData(unsigned int uRow);     // 0x4f5e30
    void ScrollToRow(int iRow);                      // 0x4f5e50
    void ScrollTo(int iPos);                         // 0x4f5eb0 in pixels
    void SelectRow(int iRow);                        // 0x4f5f80
    void EditCell(SGfxTableCell* psCell);            // 0x4f5ff0 NULL ends editing
    void SetNotify(IGfxTableNotify* pcNotify);       // 0x4f6540
    void SetCellColor(int iColumn, int iRow, const SGfxColor& rsColor); // 0x4f6890

    SGfxTableCol* GetColumn(const char* pcText)
    {
        for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem->m_cText == pcText)
            {
                m_bColsChanged = true;
                return pcNode->m_pcItem;
            }
        return NULL;
    }
    void ShowHeader(bool bShow)
    {
        if (m_bShowHeader != bShow)
        {
            m_bShowHeader = bShow;
            m_bColsChanged = true;
        }
        SetVisible(true);
    }
    void HideHeader()
    {
        if (m_bShowHeader)
        {
            m_bShowHeader = false;
            m_bColsChanged = true;
        }
    }
    void SetHeaderShown(bool bShow)
    {
        if (m_bShowHeader != bShow)
        {
            m_bShowHeader = bShow;
            m_bColsChanged = true;
        }
    }
    CGfxSlider& GetSlider() { return m_cSlider; }
    void SetFollowLast(bool b) { m_bFollowLast = b; }
    void SetRowGap(int iGap)
    {
        m_iRowGap = iGap;
        Invalidate();
    }
    // the cell, or NULL if there is none
    SGfxTableCell* GetCell(unsigned int uColumn, unsigned int uRow)
    {
        SGfxTableRow* psRow = m_cRows.GetItem(uRow);
        if (psRow)
        {
            CGfxTableCellNode* pcNode = GetCellNode(psRow, uColumn, false);
            if (pcNode)
                return pcNode->GetItem();
        }
        return NULL;
    }
    SGfxTableCell* GetCellAt(unsigned int uColumn, unsigned int uRow)
    {
        CGfxTableCellNode* pcNode = GetCellNodeAt(uColumn, uRow);
        if (pcNode)
            return pcNode->GetItem();
        return NULL;
    }
    CGfxTableCellNode* GetCellNodeAt(unsigned int uColumn, unsigned int uRow)
    {
        CGfxTableRowNode* pcRow = m_cRows.Find(uRow);
        if (pcRow && pcRow->GetItem())
            return GetCellNode(pcRow->GetItem(), uColumn, false);
        return NULL;
    }
    // the same two by signed numbers
    SGfxTableCell* GetItemCell(int iColumn, int iRow) { return GetCell(iColumn, iRow); }
    SGfxTableCell* GetItemCellAt(int iColumn, int iRow) { return GetCellAt(iColumn, iRow); }
    // the same by way of the cell's node
    CGfxTableCellNode* FindCellNode(unsigned int uColumn, unsigned int uRow)     // 0x420830
    {
        CGfxTableRowNode* pcRow = m_cRows.FindNode(uRow);
        if (pcRow && pcRow->m_pcItem)
            return GetCellNode(pcRow->GetItem(), uColumn, false);
        return NULL;
    }
    SGfxTableCell* FindCell(unsigned int uColumn, unsigned int uRow)
    {
        CGfxTableCellNode* pcNode = FindCellNode(uColumn, uRow);
        return pcNode ? pcNode->GetItem() : NULL;
    }
    SGfxTableCell* CellAt(int iColumn, int iRow) { return FindCell(iColumn, iRow); }
    int GetRowCount() const { return m_cRows.m_uNodeCount; }
    // the number of the selected row, 0 without one
    int GetSelectedRow() const { return m_pcSelected ? m_pcSelected->m_pcItem->lRow : 0; }
    // the node of row iRow by its number, or NULL
    CGfxTableRowNode* FindRow(int iRow)
    {
        for (CGfxTableRowNode* pcNode = m_cRows.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem->lRow == iRow)
                return pcNode;
        return NULL;
    }
    // remember where the user scrolled away from the last row
    void SaveTop()
    {
        if (!m_bScrolledAway)
        {
            m_bScrolledAway = true;
            m_pcSavedTop = m_pcTopRow;
        }
    }
    bool IsDirty(int iColumn)
    {
        for (unsigned int i = 0; i < m_cDirtyCols.GetCount(); i++)
            if (m_cDirtyCols[i] == iColumn)
                return true;
        return false;
    }
    // how far down row iRow starts
    int RowToPos(int iRow)
    {
        int iPos = m_iRowGap;
        for (CGfxTableRowNode* pcNode = m_cRows.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (iRow == pcNode->GetItem()->lRow)
                break;
            iPos += pcNode->GetItem()->m_iHeight + m_iRowGap;
        }
        return iPos;
    }
    void CountRows()
    {
        int iY = m_iHeaderHeight + m_rcClient.top + m_iRowGap;
        m_iRowsInView = 0;
        for (CGfxTableRowNode* pcNode = m_pcTopRow; pcNode; pcNode = pcNode->m_pcNext)
        {
            iY += MeasureRow(pcNode->GetItem()) + m_iRowGap;
            if (iY < m_rcClient.bottom)
                m_iRowsInView++;
        }
    }
    void UpdateRange()
    {
        m_cSlider.SetMax(m_iRowsHeight + m_iRowGap * m_cRows.GetCount());
    }
    void Select(CGfxTableRowNode* pcRow)
    {
        m_pcSelected = pcRow;
        EditCell(NULL);
        m_bDirty = true;
        if (m_pcNotify && m_pcSelected)
            m_pcNotify->OnSelect(m_dwTag, m_pcSelected->m_pcItem->lRow, m_pcSelected->m_pcItem->m_dwData);
    }

    CLinkIDList<SGfxTableCol, unsigned int> m_cCols;     // +0x134
    CLinkIDList<SGfxTableRow, unsigned int> m_cRows;     // +0x144
    CVarArray<int> m_cDirtyCols;     // +0x154 columns to redraw when not m_bDirty
    bool          m_bUnk168;         // +0x168
    bool          m_bShowHeader;     // +0x169
    int           m_iHeaderText;     // +0x16c height of the tallest header text
    int           m_iHeaderHeight;   // +0x170
    int           m_iRowGap;         // +0x174
    int           m_iRowsInView;     // +0x178
    int           m_iColGap;         // +0x17c
    bool          m_bColsChanged;    // +0x180 the header needs measuring
    bool          m_bScrolledAway;   // +0x181 the user scrolled; stops following the last row
    bool          m_bFollowLast;     // +0x182 keep the last row in view
    int           m_iRowsHeight;     // +0x184 of all rows, without the gaps
    int           m_iPage;           // +0x188 height drawn, the scroll bar's page
    bool          m_bWordWrap;       // +0x18c
    bool          m_bHover;          // +0x18d light up the cell under the cursor
    CGfxSlider    m_cSlider;         // +0x190
    IGfxTableNotify* m_pcNotify;     // +0x7ac (name from an assert)
    CGfxTableRowNode* m_pcTopRow;    // +0x7b0 first row in view
    CGfxTableRowNode* m_pcSavedTop;  // +0x7b4
    CGfxTableRowNode* m_pcSelected;  // +0x7b8
    CGfxTableCellNode* m_pcLastCell; // +0x7bc last one GetCellNode found
    CGfxTableRowNode* m_pcLastRow;   // +0x7c0 last one GetRowNode found
    SGfxPackedColor m_sSelectColor;  // +0x7c4 lines along the selected row
    SGfxPackedColor m_sMarkColor;    // +0x7cc its corner marks
    SGfxPackedColor m_sDisabledColor;    // +0x7d4 text of disabled cells
    CGfxTxtWin*   m_pcEdit;          // +0x7dc
    SGfxTableCell* m_psEditCell;     // +0x7e0
    SGfxTableCell* m_psHoverCell;    // +0x7e4
    SGfxTableCell m_sUnk7e8;         // +0x7e8
};

#endif
