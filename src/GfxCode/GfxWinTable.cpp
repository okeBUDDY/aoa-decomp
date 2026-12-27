#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxWinTable.cpp"
// Table window (original: D:\dv\aoa\src\GfxCode\GfxWinTable.cpp).
#include <time.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAAssert.hpp"
#include "GameWndMgr.hpp"
#include "KeyMgr.hpp"
#include "AoA_Gfx.hpp"
#include "GfxWinTable.hpp"

typedef int int32;

// FUNCTION: AOA_2_8_0 0x4f72e0
// ??1SGfxTableCol@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4f6a20
// ?AddNode@?$CLinkIDList@USGfxTableCell@@I@@QAEPAV?$CLinkIDNode@USGfxTableCell@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x4f6ba0
// ?AddNode@?$CLinkIDList@USGfxTableRow@@I@@QAEPAV?$CLinkIDNode@USGfxTableRow@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x4f6d40
// ??_G?$CLinkIDNode@USGfxTableCell@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ec7c
// class CLinkIDNode<SGfxTableCell, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x4f6e70
// ??_G?$CLinkIDNode@USGfxTableRow@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ec84
// class CLinkIDNode<SGfxTableRow, unsigned int>
// FUNCTION: AOA_2_8_0 0x4f6fa0
// ??1SGfxTableRow@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4f7050
// ?AddNode@?$CLinkIDList@USGfxTableCol@@I@@QAEPAV?$CLinkIDNode@USGfxTableCol@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x4f71b0
// ??_G?$CLinkIDNode@USGfxTableCol@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59ec8c
// class CLinkIDNode<SGfxTableCol, unsigned int>

// FUNCTION: AOA_2_8_0 0x4f2960
// ??0SGfxTableCol@@QAE@XZ
SGfxTableCol::SGfxTableCol()
{
    lColumn = 0;
    m_iWidth = 0;
    m_iIndent = 0;
    m_iHeaderHeight = 0;
    m_dwUnk1c = 0;
    m_iHeaderAlign = TABLE_ALIGN_LEFT;
    m_iAlign = TABLE_ALIGN_LEFT;
    m_bHidden = false;
    m_bUnk20b1 = false;
    m_bUnk20b2 = false;
    m_bEditable = false;
    m_bNoFill = false;
    m_bHover = false;
    m_bOwnerDraw = false;
    m_bFocusEdit = true;
    m_rcScreen.left = 0;
    m_rcScreen.top = 0;
    m_rcScreen.right = 0;
    m_rcScreen.bottom = 0;
    m_sHoverColor.Set(0xf5, 0x85, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x4f2a20
// ??0CGfxWinTable@@QAE@XZ
CGfxWinTable::CGfxWinTable()
{
    RemoveRows();
    m_bUnk168 = false;
    m_bShowHeader = true;
    m_bColsChanged = false;
    m_pcTopRow = NULL;
    m_pcSavedTop = NULL;
    m_bScrolledAway = false;
    m_bFollowLast = false;
    m_iRowGap = 0;
    m_iColGap = 0;
    m_iRowsInView = 0;
    m_iHeaderText = 0;
    m_iHeaderHeight = 0;
    m_pcSelected = NULL;
    m_psEditCell = NULL;
    m_pcNotify = NULL;
    m_iRowsHeight = 0;
    m_bWordWrap = true;
    m_bRedrawOnFocus = false;
    m_bEditable = true;
    SetDrag(false, false);
    m_bTakesMouse = false;
    m_bHover = true;
    m_psHoverCell = NULL;
    m_pcEdit = new CGfxTxtWin("Table item Edit win");
    AddChild(m_pcEdit, true);
    m_pcEdit->Hide();
    m_pcEdit->m_bRedrawOnFocus = false;
    m_pcEdit->SetDrag(false, false);
    m_pcEdit->SetSizable(false, false);
    m_pcEdit->m_bAutoScroll = false;
    m_pcEdit->SetEditable(true);
    m_pcEdit->m_bShowCursor = true;
    m_pcEdit->SetBackColor(SGfxColor(10, 10, 10));
    m_pcEdit->SetKeepIn(false, false);
    m_pcEdit->SetFollowLast(true);
    m_pcEdit->SetTextColor(SGfxColor(200, 40, 0));
    m_pcEdit->GetFont()->SetBold(true);
    m_pcEdit->SetNotify(this);
    m_sSelectColor.m_sColor.SetRGB(0x30, 0x3f, 0x3f);
    m_sMarkColor.m_sColor.SetRGB(0xff, 0, 0);
    m_sDisabledColor.m_sColor.SetRGB(40, 40, 40);
    m_cSlider.SetNotify(this, NULL);
    m_cSlider.SetPage(1);
    m_cSlider.SetRange(0, 1);
    m_cSlider.SetVertical(true);
    m_cSlider.SetStep(11);
    m_cDirtyCols.SetGrowBy(5);
}

// FUNCTION: AOA_2_8_0 0x40dca0
// ??1CGdiText@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4f2e50
// ??1CGfxWinTable@@UAE@XZ
CGfxWinTable::~CGfxWinTable()
{
}

// FUNCTION: AOA_2_8_0 0x4f3060
// ?RemoveRows@CGfxWinTable@@UAEXXZ
void CGfxWinTable::RemoveRows()
{
    m_cRows.RemoveAll();
    m_pcTopRow = NULL;
    m_pcSavedTop = NULL;
    m_pcSelected = NULL;
    m_psEditCell = NULL;
    m_iPage = 0;
    m_iRowsHeight = 0;
    m_cSlider.SetMax(1);
    m_pcLastCell = NULL;
    m_pcLastRow = NULL;
}

// FUNCTION: AOA_2_8_0 0x4f3160
// ?Hide@CGfxWinTable@@UAEXXZ
void CGfxWinTable::Hide()
{
    CGfxWinBase::Hide();
    m_cSlider.Hide();
}

// FUNCTION: AOA_2_8_0 0x4f3180
// ?Show@CGfxWinTable@@UAEXXZ
void CGfxWinTable::Show()
{
    CGfxWinBase::Show();
    m_cSlider.Show();
}

// FUNCTION: AOA_2_8_0 0x4f31a0
// ?ScrollUp@CGfxWinTable@@UAEXXZ
void CGfxWinTable::ScrollUp()
{
    if (m_pcTopRow && m_pcTopRow->m_pcPrev)
    {
        if (!m_bScrolledAway)
        {
            m_pcSavedTop = m_pcTopRow;
            m_bScrolledAway = true;
        }
        m_pcTopRow = m_pcTopRow->m_pcPrev;
        PlaceRows();
        CountRows();
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4f3250
// ?ScrollDown@CGfxWinTable@@UAEXXZ
void CGfxWinTable::ScrollDown()
{
    if (m_pcTopRow)
    {
        if (!m_pcTopRow->m_pcNext)
            m_pcSavedTop = NULL;
        if (m_pcTopRow->m_pcNext != m_pcSavedTop)
        {
            if (!m_bScrolledAway)
            {
                m_pcSavedTop = m_pcTopRow;
                m_bScrolledAway = true;
            }
            m_pcTopRow = m_pcTopRow->m_pcNext;
            PlaceRows();
            CountRows();
        }
        else
            ScrollToEnd();
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4f3320
// ?ScrollToTop@CGfxWinTable@@UAEXXZ
void CGfxWinTable::ScrollToTop()
{
    if (m_pcTopRow && m_cRows.m_pcFirstNode)
    {
        if (!m_bScrolledAway)
        {
            m_pcSavedTop = m_pcTopRow;
            m_bScrolledAway = true;
        }
        m_pcTopRow = m_cRows.m_pcFirstNode;
        PlaceRows();
        CountRows();
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4f33d0
// ?ScrollToEnd@CGfxWinTable@@UAEXXZ
void CGfxWinTable::ScrollToEnd()
{
    if (m_pcTopRow && m_cRows.m_pcLastNode)
    {
        if (m_bFollowLast && m_pcSavedTop)
        {
            m_pcTopRow = m_pcSavedTop;
            m_pcSavedTop = NULL;
        }
        else
        {
            CGfxTableRowNode* pcNode = m_cRows.m_pcLastNode;
            int iY = m_iHeaderHeight + m_rcClient.top + m_iRowGap;
            while (pcNode)
            {
                int iHeight = pcNode->GetItem()->m_iHeight;
                if (iHeight + iY > m_rcClient.bottom)
                    break;
                pcNode = pcNode->m_pcPrev;
                iY += iHeight + m_iRowGap;
            }
            if (pcNode)
                pcNode = pcNode->m_pcNext;
            if (!pcNode)
                m_pcTopRow = m_cRows.m_pcFirstNode;
            else
                m_pcTopRow = pcNode;
        }
        PlaceRows();
        CountRows();
        m_bScrolledAway = false;
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4f34e0
// ?AddColumn@CGfxWinTable@@QAEPAUSGfxTableCol@@ABVCStr@@H@Z
SGfxTableCol* CGfxWinTable::AddColumn(const CStr& rcText, int iWidth)
{
    int iColumn = m_cCols.m_uNodeCount;
    SGfxTableCol* psColumn = m_cCols.AddItem();
    psColumn->lColumn = iColumn;
    psColumn->m_cText = rcText;
    if (iWidth >= 0)
        psColumn->m_iWidth = iWidth;
    if (m_pcSurface)
    {
        psColumn->m_cHeaderFont.SetSurface(GetSurface());
        psColumn->m_cFont.SetSurface(GetSurface());
    }
    psColumn->m_cHeaderFont.SetColor(0x7c, 0x81, 0x8a);
    psColumn->m_cHeaderFont.SetBold(true);
    psColumn->m_cHeaderFont.Create("Tahoma", GetFont()->GetSize() + 1, GetFont()->GetWidth() + 1);
    SetColsChanged();
    return psColumn;
}

// FUNCTION: AOA_2_8_0 0x4f3640
// ?GetRowNode@CGfxWinTable@@QAEPAV?$CLinkIDNode@USGfxTableRow@@I@@I_N@Z
CGfxTableRowNode* CGfxWinTable::GetRowNode(unsigned int uRow, bool bCreate)
{
    if (m_pcLastRow && m_pcLastRow->GetItem()->lRow == (int32)uRow)
        return m_pcLastRow;
    CGfxTableRowNode* pcRowNode = NULL;
    for (CGfxTableRowNode* pcNext = m_cRows.m_pcFirstNode; pcNext; pcNext = pcNext->m_pcNext)
    {
        if (pcNext->GetNodeID() == uRow)
        {
            m_pcLastRow = pcNext;
            return pcNext;
        }
        if (pcNext->GetNodeID() > uRow)
        {
            if (bCreate)
            {
                pcRowNode = m_cRows.AddNode(uRow);
#line 293
                AOA_ASSERT(pcRowNode->GetItem()->lRow == (int32)uRow);
                pcRowNode->MoveBefore(pcNext);
            }
            break;
        }
    }
    if (bCreate)
    {
        if (!pcRowNode)
        {
            pcRowNode = m_cRows.AddNode(uRow);
#line 302
            AOA_ASSERT(pcRowNode->GetItem()->lRow == (int32)uRow);
        }
        if (pcRowNode)
        {
            SRect* prc = &pcRowNode->GetItem()->m_rcScreen;
            prc->left = 0;
            prc->top = 0;
            prc->right = 0;
            prc->bottom = 0;
        }
    }
    if (pcRowNode)
        m_pcLastRow = pcRowNode;
    return pcRowNode;
}

#line 318
// FUNCTION: AOA_2_8_0 0x4f38c0
// ?GetCellNode@CGfxWinTable@@QAEPAV?$CLinkIDNode@USGfxTableCell@@I@@PAUSGfxTableRow@@I_N@Z
CGfxTableCellNode* CGfxWinTable::GetCellNode(SGfxTableRow* psRowInfo, unsigned int uColumn, bool bCreate)
{
    SGfxTableCol* psColumn = GetColumn((int32)uColumn);
#line 320
    AOA_ASSERT(psColumn);
    SGfxTableCell* psItem = m_pcLastCell ? m_pcLastCell->GetItem() : NULL;
    if (psItem && psItem->lColumn == (int32)uColumn && psItem->lRow == psRowInfo->lRow)
        return m_pcLastCell;
    CGfxTableCellNode* pcItemNode = NULL;
    for (CGfxTableCellNode* pcNext = psRowInfo->m_cCells.m_pcFirstNode; pcNext; pcNext = pcNext->m_pcNext)
    {
        if (pcNext->GetItem()->lColumn == (int32)uColumn)
        {
            psItem = pcNext->GetItem();
            pcItemNode = pcNext;
            break;
        }
        if (pcNext->GetItem()->lColumn > (int32)uColumn)
        {
            if (bCreate)
            {
                pcItemNode = psRowInfo->m_cCells.AddNode();
                pcItemNode->MoveBefore(pcNext);
                psItem = pcItemNode->GetItem();
                psItem->lColumn = uColumn;
                psItem->lRow = psRowInfo->lRow;
                psItem->m_bEditable = psColumn->m_bEditable;
            }
            break;
        }
    }
    if (bCreate && !pcItemNode)
    {
        pcItemNode = psRowInfo->m_cCells.AddNode();
        psItem = pcItemNode->GetItem();
        psItem->lColumn = uColumn;
        psItem->lRow = psRowInfo->lRow;
        psItem->m_bEditable = psColumn->m_bEditable;
    }
    else if (pcItemNode)
    {
#line 367
        AOA_ASSERT(psItem->lColumn == (int32)uColumn);
        AOA_ASSERT(psItem->lRow == psRowInfo->lRow);
    }
    if (pcItemNode)
        m_pcLastCell = pcItemNode;
    return pcItemNode;
}

// FUNCTION: AOA_2_8_0 0x4f3ba0
// ?GetColumn@CGfxWinTable@@QAEPAUSGfxTableCol@@H@Z
SGfxTableCol* CGfxWinTable::GetColumn(int iColumn)
{
    m_bColsChanged = true;
    for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->GetItem()->lColumn == iColumn)
            return pcNode->GetItem();
    return NULL;
}

#line 385
// FUNCTION: AOA_2_8_0 0x4f3bd0
// ?SetCell@CGfxWinTable@@QAEPAUSGfxTableCell@@HIPBDK@Z
SGfxTableCell* CGfxWinTable::SetCell(int iColumn, unsigned int uRow, const char* pcText, unsigned long dwData)
{
    CGfxTableRowNode* pcRowNode = GetRowNode(uRow, true);
    if (m_pcTopRow == NULL)
        m_pcTopRow = pcRowNode;
#line 439
    AOA_ASSERT(pcRowNode);
    CGfxTableCellNode* pcItemNode = GetCellNode(pcRowNode->GetItem(), iColumn, true);
    AOA_ASSERT(pcItemNode);
    SGfxTableCell* psItem = pcItemNode->GetItem();
    if (!(psItem->m_cText == pcText))
    {
        psItem->m_cText = pcText;
        m_iRowsHeight -= pcRowNode->GetItem()->m_iHeight;
        m_iRowsHeight += MeasureRow(pcRowNode->GetItem());
        UpdateRange();
        InvalidateColumn(iColumn);
    }
    psItem->m_dwData = dwData;
    return psItem;
}

#line 455
// FUNCTION: AOA_2_8_0 0x4f3e60
// ?AddRow@CGfxWinTable@@QAEPAUSGfxTableCell@@HPBDK@Z
SGfxTableCell* CGfxWinTable::AddRow(int iColumn, const char* pcText, unsigned long dwData)
{
    int iRow = 0;
    if (m_cRows.m_pcLastNode != NULL)
        iRow = m_cRows.m_pcLastNode->GetItem()->lRow + 1;
    CGfxTableRowNode* pcNewNode = m_cRows.AddNode(iRow);
#line 468
    AOA_ASSERT(pcNewNode);
    if (!m_pcTopRow)
        m_pcTopRow = pcNewNode;
    CGfxTableCellNode* pcItemNode = GetCellNode(pcNewNode->GetItem(), iColumn, true);
#line 474
    AOA_ASSERT(pcItemNode);
    SGfxTableCell* psItem = pcItemNode->GetItem();
    if (!(psItem->m_cText == pcText))
    {
        psItem->m_cText = pcText;
        m_iRowsHeight -= pcNewNode->GetItem()->m_iHeight;
        m_iRowsHeight += MeasureRow(pcNewNode->GetItem());
        UpdateRange();
        InvalidateColumn(iColumn);
    }
    psItem->m_dwData = dwData;
    return psItem;
}

// FUNCTION: AOA_2_8_0 0x4f4100
// ?HideColumn@CGfxWinTable@@QAEXABVCStr@@@Z
void CGfxWinTable::HideColumn(const CStr& rcText)
{
    SGfxTableCol* psColumn = GetColumn(rcText.Str());
    if (psColumn && !psColumn->m_bHidden)
    {
        psColumn->m_bHidden = true;
        m_bColsChanged = true;
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4f41b0
// ?HideColumn@CGfxWinTable@@QAEXH@Z
void CGfxWinTable::HideColumn(int iColumn)
{
    SGfxTableCol* psColumn = GetColumn(iColumn);
    if (psColumn && !psColumn->m_bHidden)
    {
        psColumn->m_bHidden = true;
        m_bColsChanged = true;
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4f4200
// ?ShowColumn@CGfxWinTable@@QAEXABVCStr@@@Z
void CGfxWinTable::ShowColumn(const CStr& rcText)
{
    SGfxTableCol* psColumn = GetColumn(rcText.Str());
    if (psColumn && psColumn->m_bHidden)
    {
        psColumn->m_bHidden = false;
        m_bColsChanged = true;
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4f42b0
// ?ShowColumn@CGfxWinTable@@QAEXH@Z
void CGfxWinTable::ShowColumn(int iColumn)
{
    SGfxTableCol* psColumn = GetColumn(iColumn);
    if (psColumn && psColumn->m_bHidden)
    {
        psColumn->m_bHidden = false;
        m_bColsChanged = true;
        m_bDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x4f4300
// ?SetSize@CGfxWinTable@@UAE_NHH_N@Z
bool CGfxWinTable::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    int iOldWidth = m_rcWin.GetWidth();
    int iOldHeight = m_rcWin.GetHeight();
    if (!CGfxWinBase::SetSize(iWidth, iHeight, bRedraw))
        return false;
    if (m_pcEdit)
        EditCell(NULL);
    if (m_rcWin.GetWidth() - iOldWidth || m_rcWin.GetHeight() - iOldHeight)
    {
        m_bColsChanged = true;
        CountRows();
        m_iPage = 1;
        m_cSlider.SetPage(m_rcClient.GetHeight());
        PlaceColumns();
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x4f4410
// ?PlaceColumns@CGfxWinTable@@QAEXXZ
void CGfxWinTable::PlaceColumns()
{
    int iX = m_rcClient.left;
    int iTop = m_iRowGap + m_iHeaderHeight + m_rcClient.top;
    int iHeight = m_rcClient.bottom - iTop + 1;
    for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        SGfxTableCol* psColumn = pcNode->GetItem();
        if (!psColumn->m_bHidden)
        {
            SRect& rrcPlace = psColumn->m_rcScreen;
            rrcPlace.left = iX;
            rrcPlace.top = iTop;
            rrcPlace.right = iX + psColumn->m_iWidth - 1;
            rrcPlace.bottom = iTop + iHeight - 1;
            iX += psColumn->m_iWidth + m_iColGap;
        }
        else
        {
            psColumn->m_rcScreen.left = 0;
            psColumn->m_rcScreen.top = 0;
            psColumn->m_rcScreen.right = 0;
            psColumn->m_rcScreen.bottom = 0;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4f44b0
// ?PlaceRows@CGfxWinTable@@QAEXXZ
void CGfxWinTable::PlaceRows()
{
    int iLeft = m_rcClient.left;
    int iRight = m_rcClient.right;
    int iY = m_iHeaderHeight + m_rcClient.top + m_iRowGap;
    for (CGfxTableRowNode* pcNode = m_pcTopRow; pcNode; pcNode = pcNode->m_pcNext)
    {
        SGfxTableRow* psRow = pcNode->GetItem();
        if (iY + psRow->m_iHeight > m_rcClient.bottom)
            break;
        psRow->m_rcScreen.Set(iLeft, iY, iRight, iY);
        psRow->m_rcScreen.SetHeight(psRow->m_iHeight);
        iY += psRow->m_iHeight + m_iRowGap;
    }
}

// FUNCTION: AOA_2_8_0 0x4f4530
// ?SetColumnWidth@CGfxWinTable@@QAEXHH@Z
void CGfxWinTable::SetColumnWidth(int iColumn, int iWidth)
{
    SGfxTableCol* psColumn = GetColumn(iColumn);
    if (psColumn)
    {
        psColumn->m_iWidth = iWidth;
        PlaceColumns();
    }
}

// FUNCTION: AOA_2_8_0 0x4f4570
// ?InvalidateColumn@CGfxWinTable@@QAEXH@Z
void CGfxWinTable::InvalidateColumn(int iColumn)
{
    if (!m_bDirty)
    {
        if (!IsDirty(iColumn))
            m_cDirtyCols.Add(1, &iColumn);
    }
}

// Moves a rectangle to a place, its size stays.
static inline void PlaceRect(SRect& rrc, int iX, int iY)
{
    int iDX = iX - rrc.left;
    int iDY = iY - rrc.top;
    rrc.Offset(iDX, iDY);
}

// A copy as the Windows struct (placeholder name).
inline RECT ToRect(const SRect& rrc)
{
    RECT rc;
    rc.left = rrc.left;
    rc.top = rrc.top;
    rc.right = rrc.right;
    rc.bottom = rrc.bottom;
    return rc;
}

// Folded with 0x4f0bc0 in the exe.
bool CGfxWinTable::DrawBackground()
{
    return true;
}

// FUNCTION: AOA_2_8_0 0x4f46b0
// ?ClearDirty@CGfxWinTable@@UAE_NXZ
bool CGfxWinTable::ClearDirty()
{
    if (m_bDirty || m_cDirtyCols.GetCount())
    {
        GetFont()->GetHandle();
        CGfxWinSurface* pcSurface = m_pcSurface;
        HDC hDC;
        SRect& rcClient = *&m_rcClient;
        CGdiText cText;
        SRect rc = rcClient;
        for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            SGfxTableCol* psColumn = pcNode->GetItem();
            if (!psColumn->m_bHidden && (m_bDirty || IsDirty(psColumn->lColumn)))
            {
                if (m_byBackAlpha)
                {
                    if (!psColumn->m_bNoFill)
                        pcSurface->BlendRect(&pcNode->GetItem()->m_rcScreen, m_dwBackColor);
                }
                else if (!psColumn->m_bNoFill)
                    pcSurface->Fill(&pcNode->GetItem()->m_rcScreen, 0);
            }
        }
        if (!m_bShowHeader || (!m_bColsChanged && !m_bRedraw))
        {
            rc.top = m_iRowGap + m_iHeaderHeight + rcClient.top;
            hDC = pcSurface->GetDC();
            SetBkMode(hDC, TRANSPARENT);
            cText.m_hDC = hDC;
            cText.m_pcDefFont = GetFont();
        }
        else
        {
            int iHeight = MeasureHeader();
            SRect rcHeader = rcClient;
            rcHeader.SetHeight(iHeight);
            if (!m_byBackAlpha)
                pcSurface->Fill(&rcHeader, 0);
            else
                pcSurface->BlendRect(&rcHeader, m_dwBackColor);
            hDC = pcSurface->GetDC();
            SetBkMode(hDC, TRANSPARENT);
            cText.m_hDC = hDC;
            cText.m_pcDefFont = GetFont();
            SGfxPackedColor sLine;
            sLine.m_sColor.Set(0x50, 0x50, 0x50, 0xff);
            pcSurface->PackColor(&sLine);
            for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                SGfxTableCol* psColumn = pcNode->GetItem();
                if (!psColumn->m_bHidden)
                {
                    rc.SetWidth(psColumn->m_iWidth);
                    rc.right -= psColumn->m_iIndent;
                    rc.left += psColumn->m_iIndent;
                    if (rc.left < rcClient.left || rc.right < rcClient.left || rc.left > m_rcClient.right)
                        continue;
                    if (rc.right > m_rcClient.right)
                        rc.right = m_rcClient.right;
                    rc.top = m_iHeaderText - psColumn->m_iHeaderHeight + rcClient.top;
                    int iLineWidth = rc.right - rc.left - 1;
                    pcSurface->DrawHLine(rc.left + 1, rcClient.top + m_iHeaderHeight - 1, iLineWidth, sLine.m_dwPacked);
                    cText.SetFont(&psColumn->m_cHeaderFont);
                    UINT uFormat = DT_WORDBREAK;
                    switch (psColumn->m_iHeaderAlign)
                    {
                    case TABLE_ALIGN_LEFT:
                        uFormat |= DT_LEFT;
                        break;
                    case TABLE_ALIGN_RIGHT:
                        uFormat |= DT_RIGHT;
                        break;
                    case TABLE_ALIGN_CENTER:
                        uFormat |= DT_CENTER;
                        break;
                    }
                    RECT rcText = ToRect(rc);
                    int iLength = psColumn->m_cText.GetLength();
                    const char* pcText = psColumn->m_cText;
                    DrawText(hDC, pcText, iLength, &rcText, uFormat);
                    rc.left += m_iColGap - psColumn->m_iIndent + psColumn->m_iWidth;
                }
            }
        }
        int iLeft = rcClient.left;
        int iTop = m_iHeaderHeight + rcClient.top + m_iRowGap;
        rc.top = iTop;
        m_iRowsInView = 0;
        CGfxTableRowNode* pcRow;
        for (pcRow = m_pcTopRow; pcRow; pcRow = pcRow->m_pcNext)
        {
            SGfxTableRow* psRow = pcRow->GetItem();
            PlaceRect(psRow->m_rcScreen, rcClient.left, rc.top);
            if (psRow->m_iHeight + rc.top > rcClient.bottom)
                break;
            int iRowHeight = psRow->m_iHeight;
            rc.left = rcClient.left;
            CGfxTableCellNode* pcCellNode = pcRow->GetItem()->m_cCells.m_pcFirstNode;
            for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                SGfxTableCol* psColumn = pcNode->GetItem();
                SGfxTableCell* psCell = pcCellNode->GetItem();
                if (!psColumn->m_bHidden)
                {
                    rc.SetWidth(psColumn->m_iWidth);
                    int iIndent = psColumn->m_iIndent;
                    rc.left += iIndent;
                    rc.right -= psColumn->m_iIndent;
                    if (rc.left < rcClient.left || rc.right < rcClient.left || rc.left > m_rcClient.right)
                        continue;
                    if (rc.right > m_rcClient.right)
                        rc.right = m_rcClient.right;
                    if (psColumn->lColumn == psCell->lColumn && (m_bDirty || IsDirty(psColumn->lColumn)))
                    {
                        psCell->m_rcScreen = rc;
                        psCell->m_rcScreen.SetHeight(psRow->m_iHeight + 1);
                        cText.SetFont(&psColumn->m_cFont);
                        UINT dwRGB;
                        if (psCell->m_bEnabled)
                        {
                            if (m_psHoverCell == psCell)
                            {
                                dwRGB = psColumn->m_sHoverColor.GetARGB() & 0xffffff;
                                if (dwRGB)
                                    cText.SetColor(psColumn->m_sHoverColor.GetRef());
                            }
                            else
                            {
                                dwRGB = psCell->m_sColor.GetARGB() & 0xffffff;
                                if (dwRGB)
                                    cText.SetColor(psCell->m_sColor.GetRef());
                            }
                        }
                        else
                        {
                            dwRGB = m_sDisabledColor.m_sColor.GetARGB() & 0xffffff;
                            if (dwRGB)
                                cText.SetColor(m_sDisabledColor.m_sColor.GetRef());
                        }
                        UINT uFormat = m_bWordWrap ? DT_WORDBREAK : 0;
                        switch (psColumn->m_iAlign)
                        {
                        case TABLE_ALIGN_LEFT:
                            uFormat |= DT_LEFT;
                            break;
                        case TABLE_ALIGN_RIGHT:
                            uFormat |= DT_RIGHT;
                            break;
                        case TABLE_ALIGN_CENTER:
                            uFormat |= DT_CENTER;
                            break;
                        }
                        RECT rcText = ToRect(rc);
                        int iHeight = DrawText(hDC, psCell->m_cText, psCell->m_cText.GetLength(), &rcText, uFormat);
                        if (iRowHeight < iHeight)
                            iRowHeight = iHeight;
                    }
                    rc.left += m_iColGap - psColumn->m_iIndent + psColumn->m_iWidth;
                }
                if (psColumn->lColumn == psCell->lColumn)
                    pcCellNode = pcCellNode->m_pcNext;
                if (!pcCellNode)
                    break;
            }
            if (pcRow == m_pcSelected && m_bRedrawOnFocus)
            {
                int iBottom = rc.top + iRowHeight;
                pcSurface->DrawHLine(rcClient.left, rc.top, rcClient.right - rcClient.left + 1, m_sSelectColor.m_dwPacked);
                pcSurface->DrawHLine(rcClient.left, rc.top, 3, m_sMarkColor.m_dwPacked);
                pcSurface->DrawVLine(rcClient.left, rc.top + 1, 2, m_sMarkColor.m_dwPacked);
                pcSurface->DrawHLine(rcClient.right, rc.top, -3, m_sMarkColor.m_dwPacked);
                pcSurface->DrawVLine(rcClient.right, rc.top + 1, 2, m_sMarkColor.m_dwPacked);
                if (iBottom <= rc.bottom)
                {
                    pcSurface->DrawHLine(rcClient.left, iBottom, rcClient.right - rcClient.left + 1, m_sSelectColor.m_dwPacked);
                    pcSurface->DrawHLine(rcClient.left, iBottom, 3, m_sMarkColor.m_dwPacked);
                    pcSurface->DrawVLine(rcClient.left, iBottom - 1, -2, m_sMarkColor.m_dwPacked);
                    pcSurface->DrawHLine(rcClient.right, iBottom, -3, m_sMarkColor.m_dwPacked);
                    pcSurface->DrawVLine(rcClient.right, iBottom - 1, -2, m_sMarkColor.m_dwPacked);
                }
            }
            m_iRowsInView++;
            psRow->m_iHeight = iRowHeight;
            psRow->m_rcScreen.SetHeight(iRowHeight);
            rc.top += iRowHeight + m_iRowGap;
        }
        pcSurface->ReleaseDC(hDC);

        rc.top = iTop;
        rc.left = iLeft;
        for (pcRow = m_pcTopRow; pcRow; pcRow = pcRow->m_pcNext)
        {
            SGfxTableRow* psRow = pcRow->GetItem();
            if (psRow->m_iHeight + rc.top > rcClient.bottom)
                break;
            rc.left = rcClient.left;
            rc.SetHeight(psRow->m_iHeight);
            for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                SGfxTableCol* psColumn = pcNode->GetItem();
                if (!psColumn->m_bHidden)
                {
                    rc.SetWidth(psColumn->m_iWidth);
                    int iIndent = psColumn->m_iIndent;
                    rc.left += iIndent;
                    rc.right -= psColumn->m_iIndent;
                    if (rc.left < rcClient.left || rc.right < rcClient.left || rc.left > m_rcClient.right)
                        continue;
                    if (rc.right > m_rcClient.right)
                        rc.right = m_rcClient.right;
                    if (psColumn->m_bOwnerDraw && m_pcNotify && (m_bDirty || IsDirty(psColumn->lColumn)))
                        m_pcNotify->OnDrawCell(GetTag(), psColumn->lColumn, psRow->lRow, &rc, pcSurface);
                    rc.left += m_iColGap - psColumn->m_iIndent + psColumn->m_iWidth;
                }
            }
            rc.top += psRow->m_iHeight + m_iRowGap;
        }
        int iPage = rc.top - iTop;
        if (iPage > m_iPage)
        {
            m_iPage = iPage;
            m_cSlider.SetPage(iPage);
        }
        int iRow = m_pcTopRow ? m_pcTopRow->GetItem()->lRow : 0;
        m_cSlider.SetPos(RowToPos(iRow), false);
        if (!m_bScrolledAway && m_bFollowLast && pcRow)
        {
            m_pcTopRow = m_pcTopRow->m_pcNext;
            m_bDirty = true;
        }
        else
            m_bDirty = false;
        m_bColsChanged = false;
        m_cDirtyCols.Remove(-1, -1);
    }
    return true;
}

// The height of a text in a rectangle (placeholder name).
inline int MeasureText(HDC hDC, const CStr& rcText, int iLeft, int iTop, int iRight, int iBottom, UINT uFormat)
{
    RECT rc;
    rc.left = iLeft;
    rc.top = iTop;
    rc.right = iRight;
    rc.bottom = iBottom;
    return DrawText(hDC, rcText, rcText.GetLength(), &rc, uFormat);
}
// FUNCTION: AOA_2_8_0 0x4f5450
// ?MeasureHeader@CGfxWinTable@@QAEHXZ
int CGfxWinTable::MeasureHeader()
{
    HDC hDC = NULL;
    CGfxWinSurface* pcSurface = m_pcSurface;
    if (m_bColsChanged && pcSurface)
    {
        hDC = pcSurface->GetDC();
        m_iHeaderText = 0;
        m_iHeaderHeight = 0;
        if (m_bShowHeader)
        {
            CGdiText cText;
            cText.m_hDC = hDC;
            cText.m_pcDefFont = GetFont();
            cText.SetFont(GetFont());
            HGDIOBJ hOldFont = GetCurrentObject(hDC, OBJ_FONT);
            SRect rc = *&m_rcClient;
            for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                SGfxTableCol* psColumn = pcNode->GetItem();
                int iBottom = m_rcClient.bottom;
                rc.SetWidth(psColumn->m_iWidth);
                rc.left += psColumn->m_iIndent;
                rc.right -= psColumn->m_iIndent;
                cText.SetFont(&psColumn->m_cHeaderFont);
                UINT uFormat = DT_CALCRECT | DT_WORDBREAK;
                switch (psColumn->m_iHeaderAlign)
                {
                case TABLE_ALIGN_LEFT:
                    uFormat |= DT_LEFT;
                    break;
                case TABLE_ALIGN_RIGHT:
                    uFormat |= DT_RIGHT;
                    break;
                case TABLE_ALIGN_CENTER:
                    uFormat |= DT_CENTER;
                    break;
                }
                psColumn->m_iHeaderHeight = MeasureText(hDC, psColumn->m_cText, rc.left, rc.top, rc.right, iBottom, uFormat);
                TEXTMETRIC tm;
                GetTextMetrics(hDC, &tm);
                psColumn->m_iHeaderHeight -= tm.tmDescent;
                if (m_iHeaderText < psColumn->m_iHeaderHeight)
                    m_iHeaderText = psColumn->m_iHeaderHeight;
            }
            m_iHeaderHeight = m_iHeaderText + 2;
            SelectObject(hDC, hOldFont);
        }
        pcSurface->ReleaseDC(hDC);
    }
    return m_iHeaderText;
}

// FUNCTION: AOA_2_8_0 0x4f57b0
// ?MeasureRow@CGfxWinTable@@QAEHPAUSGfxTableRow@@@Z
int CGfxWinTable::MeasureRow(SGfxTableRow* psRow)
{
    CGfxWinSurface* pcSurface = m_pcSurface;
    if (!pcSurface || !pcSurface->m_bLocked)
        return 0;
    HDC hDC = pcSurface->GetDC();
    CGdiText cText;
    cText.m_hDC = hDC;
    cText.m_pcDefFont = GetFont();
    cText.SetFont(GetFont());
    HGDIOBJ hOldFont = GetCurrentObject(hDC, OBJ_FONT);
    SRect rc = *&m_rcClient;
    int iRowHeight = 0;
    CGfxTableCellNode* pcCellNode = psRow->m_cCells.m_pcFirstNode;
    for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        SGfxTableCell* psItem = pcCellNode->m_pcItem;
        SGfxTableCol* psColumn = pcNode->GetItem();
        if (psColumn->lColumn == psItem->lColumn)
        {
            if (!psColumn->m_bHidden)
            {
                rc.SetWidth(psColumn->m_iWidth);
                rc.left += psColumn->m_iIndent;
                rc.right -= psColumn->m_iIndent;
                if (rc.left < m_rcClient.left || rc.right < m_rcClient.left || rc.left > m_rcClient.right)
                    continue;
                if (rc.right > m_rcClient.right)
                    rc.right = m_rcClient.right;
                cText.SetFont(&psColumn->m_cFont);
                UINT uFormat = (m_bWordWrap ? DT_WORDBREAK : 0) | DT_CALCRECT;
                switch (psColumn->m_iAlign)
                {
                case TABLE_ALIGN_LEFT:
                    uFormat |= DT_LEFT;
                    break;
                case TABLE_ALIGN_RIGHT:
                    uFormat |= DT_RIGHT;
                    break;
                case TABLE_ALIGN_CENTER:
                    uFormat |= DT_CENTER;
                    break;
                }
                RECT rcText;
                rcText.left = rc.left;
                rcText.top = rc.top;
                rcText.right = rc.right;
                rcText.bottom = rc.bottom;
                int iHeight = DrawText(hDC, psItem->m_cText.Str(), psItem->m_cText.GetLength(), &rcText, uFormat);
                if (iRowHeight < iHeight)
                    iRowHeight = iHeight;
            }
            pcCellNode = pcCellNode->m_pcNext;
        }
        if (!psColumn->m_bHidden)
            rc.left += m_iColGap - psColumn->m_iIndent + psColumn->m_iWidth;
        if (!pcCellNode)
            break;
    }
    psRow->m_iHeight = iRowHeight;
    SelectObject(hDC, hOldFont);
    pcSurface->ReleaseDC(hDC);
    return iRowHeight;
}

// FUNCTION: AOA_2_8_0 0x4f5b70
// ?SetSurface@CGfxWinTable@@UAEXK@Z
void CGfxWinTable::SetSurface(unsigned long dwSurface)
{
    CDxSurface* pcSurface = (CDxSurface*)dwSurface;
    pcSurface->PackColor(&m_sSelectColor);
    pcSurface->PackColor(&m_sMarkColor);
    pcSurface->PackColor(&m_sDisabledColor);
    for (CGfxTableColNode* pcNode = m_cCols.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        pcNode->GetItem()->m_cHeaderFont.SetSurface((CDxSurface*)dwSurface);
        pcNode->GetItem()->m_cFont.SetSurface((CDxSurface*)dwSurface);
    }
    MeasureHeader();
    m_iRowsHeight = 0;
    for (CGfxTableRowNode* pcRowNode = m_cRows.m_pcFirstNode; pcRowNode; pcRowNode = pcRowNode->m_pcNext)
        m_iRowsHeight += MeasureRow(pcRowNode->GetItem());
    UpdateRange();
}

// FUNCTION: AOA_2_8_0 0x4f5e00
// ?SetRowData@CGfxWinTable@@QAEXHK@Z
void CGfxWinTable::SetRowData(int iRow, unsigned long dwData)
{
    CGfxTableRowNode* pcNode = m_cRows.Find(iRow);
    if (pcNode)
        pcNode->GetItem()->m_dwData = dwData;
}

// FUNCTION: AOA_2_8_0 0x4f5e30
// ?GetRowData@CGfxWinTable@@QAEKI@Z
unsigned long CGfxWinTable::GetRowData(unsigned int uRow)
{
    CGfxTableRowNode* pcNode = GetRowNode(uRow, false);
    if (pcNode)
        return pcNode->GetItem()->m_dwData;
    return 0;
}

// FUNCTION: AOA_2_8_0 0x4f5e50
// ?ScrollToRow@CGfxWinTable@@QAEXH@Z
void CGfxWinTable::ScrollToRow(int iRow)
{
    for (CGfxTableRowNode* pcNode = m_cRows.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->GetItem()->lRow == iRow)
        {
            SaveTop();
            m_pcTopRow = pcNode;
            m_bDirty = true;
            return;
        }
    ScrollToEnd();
}

#pragma auto_inline(off)
// FUNCTION: AOA_2_8_0 0x4f5eb0
// ?ScrollTo@CGfxWinTable@@QAEXH@Z
void CGfxWinTable::ScrollTo(int iPos)
{
    int iY = m_iRowGap;
    for (CGfxTableRowNode* pcNode = m_cRows.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        SGfxTableRow* psRow = pcNode->GetItem();
        if (iY >= iPos || iPos < iY + psRow->m_iHeight)
        {
            SaveTop();
            m_pcTopRow = pcNode;
            CountRows();
            PlaceRows();
            m_bDirty = true;
            return;
        }
        iY += psRow->m_iHeight + m_iRowGap;
    }
}

#pragma auto_inline(on)
// FUNCTION: AOA_2_8_0 0x4f5f80
// ?SelectRow@CGfxWinTable@@QAEXH@Z
void CGfxWinTable::SelectRow(int iRow)
{
    for (CGfxTableRowNode* pcNode = m_cRows.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->GetItem()->lRow == iRow)
        {
            if (pcNode != m_pcSelected)
                Select(pcNode);
            return;
        }
}

// FUNCTION: AOA_2_8_0 0x4f5ff0
// ?EditCell@CGfxWinTable@@QAEXPAUSGfxTableCell@@@Z
void CGfxWinTable::EditCell(SGfxTableCell* psCell)
{
    if (psCell && psCell->m_bEditable)
    {
        if (psCell == m_psEditCell)
            return;
        if (m_pcNotify && m_psEditCell && m_pcEdit)
            m_pcNotify->OnEdit(m_dwTag, m_psEditCell, false, m_pcEdit);
        SRect rc = psCell->m_rcScreen;
        if (rc.left < m_rcClient.left || rc.right < m_rcClient.left || rc.left > m_rcClient.right)
            return;
        if (rc.right > m_rcClient.right)
            rc.right = m_rcClient.right;
        rc.Offset(-m_rcClient.left, -m_rcClient.top);
        m_pcEdit->SetRect(&rc);
        bool bOk = true;
        if (m_pcNotify && m_pcEdit)
            bOk = m_pcNotify->OnEdit(GetTag(), psCell, true, m_pcEdit);
        if (bOk)
        {
            m_pcEdit->ClearLastRow();
            if (!psCell->m_cText.IsEmpty())
                m_pcEdit->Printf(psCell->m_cText.Str());
            m_psEditCell = psCell;
            if (GetColumn(psCell->lColumn)->m_bFocusEdit)
                m_pcEdit->Focus();
            m_pcEdit->Show();
            return;
        }
        m_psEditCell = NULL;
        m_pcEdit->Hide();
    }
    else
    {
        if (m_pcNotify && m_psEditCell && m_pcEdit)
            m_pcNotify->OnEdit(m_dwTag, m_psEditCell, false, m_pcEdit);
        m_psEditCell = NULL;
        m_pcEdit->Hide();
    }
}

// Is the point in the rectangle?
static inline bool IsInside(const SRect& rc, int iX, int iY)
{
    return iX >= rc.left && iX <= rc.right && iY >= rc.top && iY <= rc.bottom;
}

// Finds the column at iX in psRow, from the left edge iColX on, and its cell; false for a cell that is off (placeholder name).
inline bool CGfxWinTable::PickCell(SGfxTableRow* psRow, int iColX, int iX, SGfxTableCol*& rpsCol, SGfxTableCell*& rpsCell)
{
    for (CGfxTableColNode* pcColNode = m_cCols.m_pcFirstNode; pcColNode && iColX <= iX; pcColNode = pcColNode->m_pcNext)
    {
        SGfxTableCol* psColumn = pcColNode->m_pcItem;
#line 1402
        AOA_ASSERT(psColumn);
        if (!psColumn->m_bHidden)
        {
            if (iX < iColX + psColumn->m_iWidth)
            {
                rpsCol = psColumn;
                CGfxTableCellNode* pcCellNode = GetCellNode(psRow, psColumn->lColumn, false);
                if (pcCellNode)
                {
                    rpsCell = pcCellNode->m_pcItem;
                    if (rpsCell)
                        return rpsCell->m_bEnabled;
                }
                break;
            }
            iColX += psColumn->m_iWidth + m_iColGap;
        }
    }
    return true;
}

#line 1423
// FUNCTION: AOA_2_8_0 0x4f61d0
// ?MouseHit@CGfxWinTable@@UAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CGfxWinTable::MouseHit(CGameWndMgr* pcMouse)
{
    CGfxWinBase* pcWin = CGfxWinBase::MouseHit(pcMouse);
    SGfxTableCell* psCell = NULL;
    SGfxTableCol* psHitColumn = NULL;
    if (pcWin == NULL || pcWin == this)
    {
        int iY = pcMouse->GetY() - m_rcHit.top - m_rcPad.top - m_sBorder.top;
        int iX = pcMouse->GetX() - m_rcHit.left - m_rcPad.left - m_sBorder.left;
        SRect rc = *&m_rcClient;
        rc.Offset(-rc.left, -rc.top);
        if (!IsInside(rc, iX, iY))
        {
            if (m_psHoverCell)
            {
                m_bDirty = true;
                m_psHoverCell = NULL;
            }
            if (pcMouse->m_bChanged && m_pcSelected)
                Select(NULL);
        }
        else
        {
            bool bClick = pcMouse->m_sLeft.m_bPressed != 0;
            int iRowY = m_iHeaderHeight + m_iRowGap;
            for (CGfxTableRowNode* pcNode = m_pcTopRow; pcNode; pcNode = pcNode->m_pcNext)
            {
                SGfxTableRow* psRow = pcNode->GetItem();
#line 1390
                AOA_ASSERT(psRow);
                if (iY <= iRowY + psRow->m_iHeight)
                {
                    if (!PickCell(psRow, rc.left, iX, psHitColumn, psCell))
                        break;
                    if (bClick)
                    {
                        if (m_pcSelected != pcNode)
                            Select(pcNode);
                        else if (psCell)
                            EditCell(psCell);
                        if (psHitColumn && psHitColumn->m_bHover && m_pcNotify)
                            m_pcNotify->OnClick(m_dwTag, psHitColumn->lColumn, psRow->lRow, pcMouse);
                    }
                    if (m_bHover)
                    {
                        if (psHitColumn && psHitColumn->m_bHover)
                        {
                            if (m_psHoverCell != psCell)
                                m_bDirty = true;
                            m_psHoverCell = psCell;
                            if (m_pcNotify && psCell)
                                m_pcNotify->OnHover(m_dwTag, psCell, pcMouse);
                        }
                    }
                    else if (m_psHoverCell)
                    {
                        m_bDirty = true;
                        m_psHoverCell = NULL;
                    }
                    break;
                }
                iRowY += psRow->m_iHeight + m_iRowGap;
            }
        }
    }
    return pcWin;
}

#line 1429
// FUNCTION: AOA_2_8_0 0x4f6540
// ?SetNotify@CGfxWinTable@@QAEXPAVIGfxTableNotify@@@Z
void CGfxWinTable::SetNotify(IGfxTableNotify* pcNotify)
{
    if (m_pcNotify != pcNotify)
    {
#line 1475
        AOA_ASSERT(pcNotify);
        AOA_ASSERT(m_pcNotify == NULL);
        m_pcNotify = pcNotify;
    }
}

// FUNCTION: AOA_2_8_0 0x4f65c0
// ?OnLine@CGfxWinTable@@UAEXKPAVCStr@@@Z
void CGfxWinTable::OnLine(unsigned long dwTag, CStr* pcText)
{
    if (dwTag == m_pcEdit->m_dwTag)
    {
        if (!m_pcNotify || m_pcNotify->OnEdited(GetTag(), m_psEditCell, pcText))
        {
            m_psEditCell->m_cText = *pcText;
            MeasureRow(m_pcSelected->m_pcItem);
            m_bDirty = true;
        }
        EditCell(NULL);
    }
}

#line 1496
// FUNCTION: AOA_2_8_0 0x4f6640
// ?SetKeyMgr@CGfxWinTable@@UAE_NPAVCKeyMgr@@@Z
bool CGfxWinTable::SetKeyMgr(CKeyMgr* pcKeyMgr)
{
#line 1513
    AOA_ASSERT(pcKeyMgr);
    unsigned char c = pcKeyMgr->m_byLastChar;
    if (c && pcKeyMgr->m_bKeyDown && c == '\r' && m_pcEdit && m_psEditCell)
    {
        m_pcEdit->NewLine();
        return true;
    }
    if (m_psEditCell && m_pcEdit && m_pcEdit->m_bFocused && c != '\r')
    {
        if (m_pcNotify)
        {
            CStr cText = *m_pcEdit->GetLastRowText();
            if (m_pcNotify->OnEditKey(GetTag(), m_psEditCell, pcKeyMgr, &cText))
            {
                m_pcEdit->ClearLastRow();
                m_pcEdit->Printf(cText.Str());
            }
        }
        return pcKeyMgr->IsTypingChar();
    }
    return CGfxWinBase::SetKeyMgr(pcKeyMgr);
}

// FUNCTION: AOA_2_8_0 0x4f67f0
// ?Unfocus@CGfxWinTable@@UAEX_N@Z
void CGfxWinTable::Unfocus(bool bChildOnly)
{
    if (m_pcEdit && m_pcEdit->m_bVisible)
    {
        EditCell(NULL);
        if (bChildOnly)
            return;
    }
    CGfxWinBase::Unfocus(bChildOnly);
}

// FUNCTION: AOA_2_8_0 0x4f6830
// ?OnChange@CGfxWinTable@@UAEXKH@Z
void CGfxWinTable::OnChange(unsigned long dwTag, int iPos)
{
    if (m_cSlider.ThumbAtTop())
        ScrollToTop();
    else if (m_cSlider.ThumbAtBottom())
        ScrollToEnd();
    else
        ScrollTo(iPos);
}

// FUNCTION: AOA_2_8_0 0x4f6890
// ?SetCellColor@CGfxWinTable@@QAEXHHABUSGfxColor@@@Z
void CGfxWinTable::SetCellColor(int iColumn, int iRow, const SGfxColor& rsColor)
{
    CGfxTableRowNode* pcNode = m_cRows.Find(iRow);
    if (pcNode && pcNode->GetItem())
    {
        CGfxTableCellNode* pcCellNode = GetCellNode(pcNode->m_pcItem, iColumn, false);
        if (pcCellNode)
        {
            pcCellNode->GetItem()->m_sColor = rsColor;
            InvalidateColumn(iColumn);
        }
    }
}

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x49c770
// ?Set@SGfxColor@@QAEXEEEE@Z

