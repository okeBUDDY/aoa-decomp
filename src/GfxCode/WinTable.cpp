#line 2 "D:\\dv\\aoa\\src\\GfxCode\\WinTable.cpp"
// 2D table window (original: D:\dv\aoa\src\GfxCode\WinTable.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "WinTable.hpp"
#include "GameWndMgr.hpp"
#include "AoAAssert.hpp"

// FUNCTION: AOA_2_8_0 0x515b20
// ?GetCell@SWinTableRow@@QAEPAUSWinTableCell@@H_N@Z
SWinTableCell* SWinTableRow::GetCell(int iCol, bool bCreate)
{
    CWinTableCellNode* pcNode = m_cCells.m_pcFirstNode;
    while (pcNode)
    {
        if (pcNode->m_pcItem->m_iCol >= iCol)
            break;
        pcNode = pcNode->m_pcNext;
    }
    if (pcNode && pcNode->m_pcItem->m_iCol == iCol)
        return pcNode->m_pcItem;
    if (!bCreate)
        return NULL;
    CWinTableCellNode* pcNew = m_cCells.AddNode();
    if (pcNode)
        pcNew->MoveBefore(pcNode);
    SWinTableCell* pcCell = pcNew->m_pcItem;
    pcCell->m_iCol = iCol;
    pcCell->m_pcRow = this;
    pcCell->m_bHasColor = false;
    pcCell->m_bHoverChanged = false;
    pcCell->m_dwData = 0;
    pcCell->m_uDirty = TABLE_DIRTY_ALL;
    pcCell->m_bEnabled = true;
    return pcNew ? pcNew->m_pcItem : NULL;
}

// FUNCTION: AOA_2_8_0 0x515cd0
// ??0CWinTable@@QAE@PBD@Z
// SYNTHETIC: AOA_2_8_0 0x515e40
// ??_GCWinTable@@UAEPAXI@Z
CWinTable::CWinTable(const char* pcName) : CGfxWin(NULL), m_cTableNotify(true)
{
    if (pcName)
        SetName(pcName);
    m_uDirty = TABLE_DIRTY_ALL;
    m_bDragX = 0;
    m_bDragY = 0;
    m_bUnk5b2 = 0;
    m_bUnk5b3 = 0;
    m_iRowHeight = 16;
    m_iColGap = 0;
    m_iRowGap = 2;
    m_bUnk138 = true;
    m_pcTopRow = NULL;
    m_pcHoverCell = NULL;
    m_iLines = 0;
    m_iTextY = 0;
    m_pcSlider = NULL;
    m_bMouseOver = false;
    m_pcDrawNotify = NULL;
    m_sDisabledColor.Set(40, 40, 40, 255);
    Show(true);
    Attach(this);
}

// FUNCTION: AOA_2_8_0 0x515e60
// ?AddListener@CWinTable@@QAEXPAVITableNotify@@PAVIWinNotify@@@Z
void CWinTable::AddListener(ITableNotify* pcTableNotify, IWinNotify* pcNotify)
{
    if (pcNotify)
        Attach(pcNotify);
    int iFound = -1;
    for (int i = 0; i < (int)m_cTableNotify.m_uCount; i++)
    {
        if (m_cTableNotify[i] == pcTableNotify)
        {
            iFound = i;
            break;
        }
    }
    if (iFound >= 0)
        return;
    m_cTableNotify.Add(1, &pcTableNotify);
}

// FUNCTION: AOA_2_8_0 0x515fa0
// ?SetDrawNotify@CWinTable@@QAEXPAVITableDrawNotify@@@Z
void CWinTable::SetDrawNotify(ITableDrawNotify* pcDrawNotify)
{
#line 96
    AOA_ASSERT(pcDrawNotify);
    AOA_ASSERT(m_pcDrawNotify == NULL);
    m_pcDrawNotify = pcDrawNotify;
}

// FUNCTION: AOA_2_8_0 0x516010
// ?GetCellRect@CWinTable@@QAEPAUSRect@@HH@Z
SRect* CWinTable::GetCellRect(int iRow, int iCol)
{
    SWinTableCell* pcCell = GetCell(iRow, iCol, false);
    if (pcCell && m_pcTopRow)
    {
        int iTop = m_pcTopRow->m_pcItem->m_iIndex;
        if (iRow >= iTop && iRow <= iTop + m_iLines)
            return &pcCell->m_sScreen;
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x516060
// ?GetLinesInView@CWinTable@@QAEHXZ
int CWinTable::GetLinesInView()
{
    if (m_iRowHeight)
        return (m_sInner.GetHeight() + m_iRowGap) / m_iRowHeight;
    return 1;
}

// FUNCTION: AOA_2_8_0 0x516090
// ?GetCellImage@CWinTable@@QAEPAUSWinTableImage@@HH@Z
SWinTableImage* CWinTable::GetCellImage(int iRow, int iCol)
{
    SWinTableCell* pcCell = GetCell(iRow, iCol, false);
    if (pcCell)
        return &pcCell->m_sImage;
    return NULL;
}

SWinTableCol* CWinTable::GetLastColumn()
{
    return m_cCols.m_pcLastNode->m_pcItem;
}

// FUNCTION: AOA_2_8_0 0x5160b0
// ?OnMouse@CWinTable@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
CGfxWin* CWinTable::OnMouse(CGameWndMgr* pcMouse)
{
    CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
    if (!m_bVisible)
        return pcHit;
    int iX = pcMouse->GetX();
    int iY = pcMouse->GetY();
    CVarArray<SWinTableCol*> cCols(true);
    cCols.SetSize(GetLastColumn()->m_iIndex + 1);
    cCols.SetBytes();
    CWinTableColNode* pcColNode;
    for (pcColNode = m_cCols.m_pcFirstNode; pcColNode; pcColNode = pcColNode->m_pcNext)
        cCols[pcColNode->m_pcItem->m_iIndex] = pcColNode->m_pcItem;
    bool bOver = HitTest(iX, iY);
    if (m_pcSlider && bOver && pcMouse->m_bWheelMoved)
    {
        int iWheel = pcMouse->m_iWheel;
        CWinSlider* pcSlider = m_pcSlider;
        pcSlider->Step(iWheel * (m_iLines / -3));
    }
    if (bOver && pcMouse->m_bShowCursor)
    {
        iX -= m_sScreen.left;
        iY -= m_sScreen.top;
        int iCol = -1;
        int iLeft = m_sInner.left;
        for (pcColNode = m_cCols.m_pcFirstNode; pcColNode; pcColNode = pcColNode->m_pcNext)
        {
            SWinTableCol* pcCol = pcColNode->m_pcItem;
            cCols[pcCol->m_iIndex] = pcCol;
            if (pcCol->m_bVisible)
            {
                if (iX >= iLeft && iX < pcCol->m_iWidth + iLeft)
                {
                    iCol = pcCol->m_iIndex;
                    break;
                }
                iLeft += m_iColGap + pcCol->m_iWidth;
            }
        }
        int iLine = 0;
        if (iCol >= 0 && m_pcTopRow)
        {
            int iTop = m_sInner.top;
            for (CWinTableRowNode* pcRowNode = m_pcTopRow; pcRowNode; pcRowNode = pcRowNode->m_pcNext)
            {
                SWinTableRow* psRow = pcRowNode->m_pcItem;
                int iHeight = psRow->m_iHeight > 0 ? psRow->m_iHeight : m_iRowHeight;
                if (iY >= iTop && iY < iHeight + iTop)
                {
                    SWinTableCell* pcCell = psRow->GetCell(iCol, false);
                    if (pcCell != m_pcHoverCell)
                    {
                        if (m_pcHoverCell)
                        {
                            if (cCols[m_pcHoverCell->m_iCol]->m_bHover)
                                m_pcHoverCell->m_bHoverChanged = true;
                            NotifyLeave(-1);
                        }
                        if (pcCell)
                        {
                            if (cCols[pcCell->m_iCol]->m_bHover)
                                pcCell->m_bHoverChanged = true;
                            NotifyHover(iLine, pcCell, true);
                        }
                    }
                    if (pcMouse->m_bChanged)
                    {
                        for (unsigned int i = 0; i < m_cTableNotify.GetCount(); i++)
                            m_cTableNotify[i]->OnClick(GetId(), iLine, pcCell, pcMouse);
                    }
                    m_pcHoverCell = pcCell;
                    break;
                }
                iLine++;
                iTop += m_iRowGap + iHeight;
                if (iTop > m_sInner.bottom)
                    goto Leave;
            }
        }
        goto Done;
    }
Leave:
    if (m_pcHoverCell && cCols[m_pcHoverCell->m_iCol]->m_bHover)
        m_pcHoverCell->m_bHoverChanged = true;
    {
        int iRow = -1;
        if (!bOver && m_bMouseOver)
            iRow = -2;
        if (m_pcHoverCell || (!bOver && m_bMouseOver))
            NotifyLeave(iRow);
    }
    m_pcHoverCell = NULL;
Done:
    m_bMouseOver = bOver;
    return pcHit;
}

// FUNCTION: AOA_2_8_0 0x516480
// ?SetSlider@CWinTable@@QAEXPAVCWinSlider@@@Z
void CWinTable::SetSlider(CWinSlider* pcSlider)
{
#line 301
    AOA_ASSERT(pcSlider);
    m_pcSlider = pcSlider;
    m_pcSlider->AddListener(this, NULL);
}

// has the owner draw one cell (placeholder name)
static inline void DrawCell(ITableDrawNotify* pcNotify, int iId, SWinTableDraw* psDraw)
{
    pcNotify->OnDrawCell(iId, psDraw);
}

// FUNCTION: AOA_2_8_0 0x5164e0
// ?Update@CWinTable@@UAEXXZ
void CWinTable::Update()
{
    if (GetColumnCount() == 0 || !m_pcDrawNotify)
        return;
    if (!m_pcTopRow)
    {
        m_pcTopRow = m_cRows.m_pcFirstNode;
        if (!m_pcTopRow)
            return;
    }
    CVarArray<SWinTableDraw> cDraw(true);
    CVarArray<SWinTableCol*> cCols(true);
    cDraw.SetSize(GetLastColumn()->m_iIndex + 1);
    cCols.SetSize(cDraw.GetCount());
    cDraw.SetBytes();
    cCols.SetBytes();
    SRect sInner;
    GetInnerScreenRect(&sInner);
    // the left edge of the next column, later the bottom edge of the row
    int iEdge = sInner.left;
    for (CWinTableColNode* pcColNode = m_cCols.m_pcFirstNode; pcColNode; pcColNode = pcColNode->m_pcNext)
    {
        SWinTableCol* pcItem = pcColNode->m_pcItem;
        SWinTableCol* pcCol = pcItem;
        SWinTableDraw* psDraw = &cDraw[pcCol->m_iIndex];
        psDraw->m_dwUnk0c = pcCol->m_dwUnk28;
        psDraw->m_psColor = &pcCol->m_sColor;
        psDraw->m_sScreen.left = pcCol->m_iIndent + iEdge;
        psDraw->m_sScreen.right = iEdge + pcCol->m_iWidth - 1;
        cCols[pcCol->m_iIndex] = pcCol;
        iEdge += m_iColGap + pcCol->m_iWidth;
    }
    int iTop = sInner.top;
    int iOldLines = m_iLines;
    m_iLines = 0;
    for (CWinTableRowNode* pcRowNode = m_pcTopRow; pcRowNode; pcRowNode = pcRowNode->m_pcNext)
    {
        SWinTableRow* pcRow = pcRowNode->m_pcItem;
        if (pcRow->m_iHeight > 0)
            iEdge = pcRow->m_iHeight + iTop - 1;
        else
            iEdge = m_iRowHeight + iTop - 1;
        if (iEdge > m_sScreen.bottom)
            break;
        for (CWinTableCellNode* pcNode = pcRow->m_cCells.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            SWinTableCell* pcCell = pcNode->m_pcItem;
            SWinTableDraw* psDraw = &cDraw[pcCell->m_iCol];
            psDraw->m_sScreen.top = iTop;
            psDraw->m_sScreen.bottom = iEdge;
            psDraw->m_pcCell = pcCell;
            psDraw->m_dwData = pcCell->m_dwData;
            psDraw->m_iRow = pcCell->m_pcRow->m_iIndex;
            psDraw->m_iCol = pcCell->m_iCol;
            psDraw->m_iLine = m_iLines;
            m_iLines++;
            pcCell->m_sScreen = psDraw->m_sScreen;
            if (m_uDirty == TABLE_DIRTY_ALL && !pcCell->m_sImage.m_dwImage)
                m_uDirty = TABLE_DIRTY_ALL & ~TABLE_DIRTY_IMAGE;
            if (pcCell->m_sImage.m_dwImage)
            {
                if (pcCell->m_sImage.m_sDrawn.left != psDraw->m_sScreen.left ||
                    pcCell->m_sImage.m_sDrawn.top != psDraw->m_sScreen.top)
                    pcCell->m_uDirty |= TABLE_DIRTY_IMAGE;
                psDraw->m_psImage = &pcCell->m_sImage;
                pcCell->m_sImage.m_sDrawn.SetPosSize(psDraw->m_sScreen.left, psDraw->m_sScreen.top,
                    pcCell->m_sImage.m_sSource.GetWidth(), pcCell->m_sImage.m_sSource.GetHeight());
            }
            else
                psDraw->m_psImage = NULL;
            psDraw->m_sScreen.top += m_iTextY;
            if (pcCell->m_bEnabled)
            {
                if (pcCell->m_bHoverChanged)
                {
                    pcCell->m_bHoverChanged = false;
                    pcCell->m_uDirty |= TABLE_DIRTY_COLOR;
                    SWinTableCol* pcCol = cCols[pcCell->m_iCol];
                    if (pcCell == m_pcHoverCell)
                        psDraw->m_psColor = &pcCol->m_sHoverColor;
                }
                if (pcCell != m_pcHoverCell)
                {
                    if (pcCell->m_bHasColor)
                        psDraw->m_psColor = &pcCell->m_sColor;
                    else
                        psDraw->m_psColor = &cCols[pcCell->m_iCol]->m_sColor;
                }
            }
            else
                psDraw->m_psColor = &m_sDisabledColor;
            if (m_uDirty)
                pcCell->m_uDirty |= m_uDirty;
            if (pcRow->m_bDirty || pcCell->m_uDirty)
            {
                psDraw->m_uDirty = pcCell->m_uDirty;
                DrawCell(m_pcDrawNotify, GetId(), psDraw);
                pcCell->m_uDirty = 0;
            }
        }
        iTop = iEdge + m_iRowGap + 1;
        pcRow->m_bDirty = false;
    }
    m_pcDrawNotify->OnDrawn(GetId(), m_iLines);
    if (m_iLines != iOldLines)
    {
        for (unsigned int i = 0; i < m_cTableNotify.m_uCount; i++)
            m_cTableNotify[i]->OnLinesChanged(GetId(), m_iLines, iOldLines);
    }
    m_uDirty = 0;
}

// FUNCTION: AOA_2_8_0 0x516910
// ?RemoveRows@CWinTable@@QAEXH@Z
void CWinTable::RemoveRows(int iFirst)
{
    if (!m_cRows.m_uNodeCount)
        return;
    if (!iFirst)
    {
        m_cRows.RemoveAll();
        m_uDirty = TABLE_DIRTY_ALL;
        m_pcTopRow = NULL;
        m_pcHoverCell = NULL;
        return;
    }
    CWinTableRowNode* pcNode = m_cRows.m_pcFirstNode;
    while (pcNode)
    {
        CWinTableRowNode* pcRemove = NULL;
        if (pcNode->m_pcItem->m_iIndex >= iFirst)
            pcRemove = pcNode;
        pcNode = pcNode->m_pcNext;
        if (pcRemove)
        {
            if (m_pcHoverCell && pcRemove->m_pcItem->m_iIndex == m_pcHoverCell->m_pcRow->m_iIndex)
                m_pcHoverCell = NULL;
            if (pcRemove == m_pcTopRow)
                m_pcTopRow = NULL;
            delete pcRemove;
        }
    }
    m_uDirty = TABLE_DIRTY_ALL;
}

CWinTableRowNode* CWinTable::FindRowNode(SWinTableRow* pcRow)
{
    for (CWinTableRowNode* pcNode = m_cRows.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->m_pcItem == pcRow)
            return pcNode;
    return NULL;
}

void CWinTable::ScrollTo(int iRow)
{
    SWinTableRow* pcRow = GetRow(iRow, false);
    if (pcRow)
    {
        m_pcTopRow = FindRowNode(pcRow);
        m_uDirty = TABLE_DIRTY_ALL;
    }
}

// FUNCTION: AOA_2_8_0 0x516a60
// ?OnSlide@CWinTable@@UAEXHHPAUSRect@@@Z
void CWinTable::OnSlide(int iId, int iPos, SRect* psThumb)
{
    ScrollTo(iPos);
}

// FUNCTION: AOA_2_8_0 0x516ab0
// ?OnWinScreenMoved@CWinTable@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinTable::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    m_uDirty |= TABLE_DIRTY_MOVED;
}

// FUNCTION: AOA_2_8_0 0x516ac0
// ?GetRow@CWinTable@@QAEPAUSWinTableRow@@H_N@Z
SWinTableRow* CWinTable::GetRow(int iRow, bool bCreate)
{
    CWinTableRowNode* pcNode = m_cRows.m_pcFirstNode;
    while (pcNode)
    {
        if (pcNode->m_pcItem->m_iIndex >= iRow)
            break;
        pcNode = pcNode->m_pcNext;
    }
    if (pcNode && pcNode->m_pcItem->m_iIndex == iRow)
        return pcNode->m_pcItem;
    if (bCreate)
    {
        CWinTableRowNode* pcNew = m_cRows.AddNode();
        if (pcNode)
            pcNew->MoveBefore(pcNode);
        SWinTableRow* pcRow = pcNew->m_pcItem;
        pcRow->m_iIndex = iRow;
        pcRow->m_iHeight = -1;
        pcRow->m_bDirty = true;
        if (!m_pcTopRow)
            m_pcTopRow = pcNew;
        return pcRow;
    }
    return NULL;
}

SWinTableCol* CWinTable::ColumnAt(unsigned int uCol)
{
    CWinTableColNode* pcNode = m_cCols.GetNode(uCol);
    return pcNode ? pcNode->m_pcItem : NULL;
}

// FUNCTION: AOA_2_8_0 0x516c70
// ?GetCell@CWinTable@@QAEPAUSWinTableCell@@HI_N@Z
SWinTableCell* CWinTable::GetCell(int iRow, unsigned int uCol, bool bCreate)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (!pcCol)
    {
        return NULL;
    }
    SWinTableRow* pcRow = GetRow(iRow, bCreate);
    if (!pcRow)
    {
        return NULL;
    }
    SWinTableCell* pcCell = pcRow->GetCell(pcCol->m_iIndex, bCreate);
    if (bCreate && pcCell)
    {
        for (unsigned int i = 0; i < m_cTableNotify.GetCount(); i++)
        {
            m_cTableNotify[i]->OnCellAdded(m_sRef.m_iId, pcCell);
        }
    }
    return pcCell;
}

// FUNCTION: AOA_2_8_0 0x516d40
// ?GetColumn@CWinTable@@QAEPAUSWinTableCol@@H_N@Z
SWinTableCol* CWinTable::GetColumn(int iCol, bool bCreate)
{
    CWinTableColNode* pcNode = m_cCols.m_pcFirstNode;
    while (pcNode)
    {
        if (pcNode->m_pcItem->m_iIndex >= iCol)
            break;
        pcNode = pcNode->m_pcNext;
    }
    if (pcNode && pcNode->m_pcItem->m_iIndex == iCol)
        return pcNode->m_pcItem;
    if (bCreate)
    {
        CWinTableColNode* pcNew = m_cCols.AddNode();
        if (pcNode)
            pcNew->MoveBefore(pcNode);
        SWinTableCol* pcCol = pcNew->m_pcItem;
        pcCol->m_iIndex = iCol;
        pcCol->m_iUnk18 = 0;
        pcCol->m_bVisible = true;
        pcCol->m_iWidth = 100;
        return pcCol;
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x516ed0
// ?AddColumn@CWinTable@@QAEHPBDHH@Z
int CWinTable::AddColumn(const char* pcText, int iWidth, int iUnk18)
{
    CWinTableColNode* pcNode = m_cCols.AddNode();
#line 599
    AOA_ASSERT(pcNode);
    SWinTableCol* pcCol = pcNode->m_pcItem;
    pcCol->m_iIndex = m_cCols.m_uNodeCount - 1;
    pcCol->m_iWidth = iWidth;
    pcCol->m_iUnk18 = iUnk18;
    pcCol->m_bVisible = true;
    pcCol->m_sColor.Set(128, 128, 128, 255);
    pcCol->m_sHoverColor.Set(255, 0, 0, 255);
    pcCol->m_iIndent = 0;
    pcCol->m_bHover = false;
    return pcCol->m_iIndex;
}

// FUNCTION: AOA_2_8_0 0x516f60
// ?SetColumnWidth@CWinTable@@QAEXIH@Z
void CWinTable::SetColumnWidth(unsigned int uCol, int iWidth)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (pcCol)
    {
        pcCol->m_iWidth = iWidth;
        m_uDirty |= TABLE_DIRTY_MOVED;
    }
}

// FUNCTION: AOA_2_8_0 0x516fe0
// ?SetColumnHover@CWinTable@@QAEXI_N@Z
void CWinTable::SetColumnHover(unsigned int uCol, bool bHover)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (pcCol && pcCol->m_bHover != bHover)
    {
        pcCol->m_bHover = bHover;
        m_uDirty = TABLE_DIRTY_ALL;
    }
}

// FUNCTION: AOA_2_8_0 0x517060
// ?SetColumnColor@CWinTable@@QAEXIPAUSWinColor@@@Z
void CWinTable::SetColumnColor(unsigned int uCol, SWinColor* psColor)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (pcCol && pcCol->m_sColor != *psColor)
    {
        pcCol->m_sColor = *psColor;
        m_uDirty = TABLE_DIRTY_ALL;
    }
}

// FUNCTION: AOA_2_8_0 0x517100
// ?SetColumnIndent@CWinTable@@QAEXIH@Z
void CWinTable::SetColumnIndent(unsigned int uCol, int iIndent)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (pcCol)
        pcCol->m_iIndent = iIndent;
}

// FUNCTION: AOA_2_8_0 0x517170
// ?SetRowHeight@CWinTable@@QAEXHH@Z
void CWinTable::SetRowHeight(int iRow, int iHeight)
{
    SWinTableRow* pcRow = GetRow(iRow, false);
    if (pcRow)
        pcRow->m_iHeight = iHeight;
}

// FUNCTION: AOA_2_8_0 0x517190
// ?SetRowHeight@CWinTable@@QAEXH@Z
void CWinTable::SetRowHeight(int iHeight)
{
    m_iRowHeight = iHeight;
}

#pragma inline_depth(0)      // GetNode stays out of line here
// FUNCTION: AOA_2_8_0 0x5171a0
// ?InsertRow@CWinTable@@QAEHHPBDKPAUSWinColor@@@Z
int CWinTable::InsertRow(int iRow, const char* pcText, unsigned long dwData, SWinColor* psColor)
{
    CWinTableColNode* pcColNode = m_cCols.GetNode(0);
    SWinTableCol* pcCol = pcColNode ? pcColNode->m_pcItem : NULL;
    if (!pcCol)
        return -1;
    CWinTableRowNode* pcNode;
    for (pcNode = m_cRows.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (pcNode->m_pcItem->m_iIndex == iRow)
            break;
    for (; pcNode; pcNode = pcNode->m_pcNext)
    {
        pcNode->m_pcItem->m_iIndex++;
        pcNode->m_pcItem->m_bDirty = true;
    }
    SWinTableCell* pcCell = GetCell(iRow, 0, true);
    if (!pcCell)
        return -1;
    pcCell->m_cText.Set(pcText);
    pcCell->m_iCol = pcCol->m_iIndex;
    pcCell->m_dwData = dwData;
    if (psColor)
    {
        pcCell->m_bHasColor = true;
        pcCell->m_sColor = *psColor;
    }
    else
        pcCell->m_bHasColor = false;
    pcCell->m_uDirty = TABLE_DIRTY_ALL;
    return pcCell->m_pcRow->m_iIndex;
}
#pragma inline_depth()

// FUNCTION: AOA_2_8_0 0x517270
// ?AddRow@CWinTable@@QAEHPBDKPAUSWinColor@@@Z
int CWinTable::AddRow(const char* pcText, unsigned long dwData, SWinColor* psColor)
{
    SWinTableCol* pcCol = ColumnAt(0);
    if (!pcCol)
        return -1;
    int iRow;
    if (m_cRows.m_pcLastNode)
        iRow = m_cRows.m_pcLastNode->m_pcItem->m_iIndex + 1;
    else
        iRow = 0;
    SWinTableCell* pcCell = GetCell(iRow, 0, true);
    if (!pcCell)
        return -1;
    pcCell->m_cText.Set(pcText);
    pcCell->m_iCol = pcCol->m_iIndex;
    pcCell->m_dwData = dwData;
    if (psColor)
    {
        pcCell->m_bHasColor = true;
        pcCell->m_sColor = *psColor;
    }
    else
        pcCell->m_bHasColor = false;
    pcCell->m_uDirty = TABLE_DIRTY_ALL;
    return pcCell->m_pcRow->m_iIndex;
}

// FUNCTION: AOA_2_8_0 0x517340
// ?SetCell@CWinTable@@QAEXHIPBDKPAUSWinColor@@@Z
void CWinTable::SetCell(int iRow, unsigned int uCol, const char* pcText, unsigned long dwData,
    SWinColor* psColor)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (!pcCol)
        return;
    SWinTableCell* pcCell = GetCell(iRow, uCol, true);
    if (!pcCell)
        return;
    if (pcText && strcmp(pcCell->m_cText.Str(), pcText) != 0)
    {
        pcCell->m_cText.Set(pcText);
        pcCell->m_uDirty |= TABLE_DIRTY_TEXT;
    }
    if (dwData && pcCell->m_dwData != dwData)
    {
        pcCell->m_dwData = dwData;
        pcCell->m_uDirty |= TABLE_DIRTY_DATA;
    }
    if (psColor && pcCell->m_sColor != *psColor)
    {
        pcCell->m_bHasColor = true;
        pcCell->m_sColor = *psColor;
        pcCell->m_uDirty |= TABLE_DIRTY_COLOR;
    }
    for (unsigned int i = 0; i < m_cTableNotify.GetCount(); i++)
        m_cTableNotify[i]->OnCellChanged(m_sRef.m_iId, pcCell);
}

// FUNCTION: AOA_2_8_0 0x517490
// ?SetCellImage@CWinTable@@QAEXHIKPAUSRect@@PAUSWinPoint@@@Z
void CWinTable::SetCellImage(int iRow, unsigned int uCol, unsigned long dwImage, SRect* psSource,
    SWinPoint* psUnk)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (!pcCol)
        return;
    SWinTableCell* pcCell = GetCell(iRow, uCol, true);
    if (!pcCell)
        return;
    pcCell->m_sImage.m_bSet = true;
    pcCell->m_sImage.m_dwImage = dwImage;
    pcCell->m_sImage.m_sSource = *psSource;
    pcCell->m_sImage.m_sUnk28 = *psUnk;
    pcCell->m_uDirty |= TABLE_DIRTY_IMAGE;
}

#pragma inline_depth(0)      // GetNode stays out of line here
// FUNCTION: AOA_2_8_0 0x517550
// ?RemoveRow@CWinTable@@QAEXH@Z
void CWinTable::RemoveRow(int iRow)
{
    CWinTableColNode* pcColNode = m_cCols.GetNode(0);
    SWinTableCol* pcCol = pcColNode ? pcColNode->m_pcItem : NULL;
    if (!pcCol)
        return;
    CWinTableRowNode* pcNode = m_cRows.m_pcFirstNode;
    while (pcNode)
    {
        if (pcNode->m_pcItem->m_iIndex == iRow)
        {
            for (CWinTableRowNode* pcNext = pcNode; pcNext; pcNext = pcNext->m_pcNext)
            {
                pcNext->m_pcItem->m_iIndex--;
                pcNext->m_pcItem->m_bDirty = true;
            }
            if (m_pcHoverCell && m_pcHoverCell->m_pcRow == pcNode->m_pcItem)
                m_pcHoverCell = NULL;
            if (m_pcTopRow == pcNode)
                m_pcTopRow = pcNode->m_pcPrev;
            if (pcNode)
                delete pcNode;
            return;
        }
        pcNode = pcNode->m_pcNext;
    }
}
#pragma inline_depth()

// FUNCTION: AOA_2_8_0 0x5175f0
// ?FindCell@CWinTable@@QAEPAUSWinTableCell@@HH@Z
SWinTableCell* CWinTable::FindCell(int iRow, int iCol)
{
    return GetCell(iRow, iCol, false);
}

// FUNCTION: AOA_2_8_0 0x517610
// ?GetCellData@CWinTable@@QAEKHH@Z
unsigned long CWinTable::GetCellData(int iRow, int iCol)
{
    SWinTableCell* pcCell = GetCell(iRow, iCol, false);
    if (pcCell)
        return pcCell->m_dwData;
    return 0;
}

// FUNCTION: AOA_2_8_0 0x517630
// ?FindRow@CWinTable@@QAEHHK@Z
int CWinTable::FindRow(int iCol, unsigned long dwData)
{
    for (CWinTableRowNode* pcNode = m_cRows.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        SWinTableCell* pcCell = pcNode->m_pcItem->GetCell(iCol, false);
        if (pcCell && pcCell->m_dwData == dwData)
            return pcNode->m_pcItem->m_iIndex;
    }
    return -1;
}

// TEMPLATE: AOA_2_8_0 0x517680
// ?AddNode@?$CLinkIDList@USWinTableCell@@I@@QAEPAV?$CLinkIDNode@USWinTableCell@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x5177e0
// ?AddNode@?$CLinkIDList@USWinTableCol@@I@@QAEPAV?$CLinkIDNode@USWinTableCol@@I@@XZ
// TEMPLATE: AOA_2_8_0 0x517940
// ?AddNode@?$CLinkIDList@USWinTableRow@@I@@QAEPAV?$CLinkIDNode@USWinTableRow@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x517aa0
// ??_G?$CLinkIDNode@USWinTableCell@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f0a0
// class CLinkIDNode<SWinTableCell, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x517bd0
// ??_G?$CLinkIDNode@USWinTableRow@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f0b0
// class CLinkIDNode<SWinTableRow, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x517d00
// ??_G?$CLinkIDNode@USWinTableCol@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f0a8
// class CLinkIDNode<SWinTableCol, unsigned int>
// TEMPLATE: AOA_2_8_0 0x517ef0
// ?Remove@?$CVarArray@USWinTableDraw@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x518050
// ?Add@?$CVarArray@USWinTableDraw@@@@QAEIIPBUSWinTableDraw@@@Z

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x403860
// ?OnWinSized@CWinTable@@UAEXPAUSWinRef@@PAUSRect@@1@Z
// TEMPLATE: AOA_2_8_0 0x47a040
// ?GetNode@?$CLinkIDList@USWinTableCol@@I@@QAEPAV?$CLinkIDNode@USWinTableCol@@I@@I@Z
// FUNCTION: AOA_2_8_0 0x517e40
// ??1SWinTableRow@@QAE@XZ
