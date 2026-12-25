// 2D slider and table windows (original: D:\dv\aoa\src\GfxCode\WinTable.cpp).
#define LINKLIST_DEFINE_FIND
#include "../AoAClientCode/StdAfx.h"
#include "WinTable.hpp"
#include "GameWndMgr.hpp"
#include "../UtilCode/AoAAssert.hpp"

// FUNCTION: 0x5151c0 ??0CWinSlider@@QAE@XZ
// Near miss: registers only.
CWinSlider::CWinSlider() : CGfxWin(NULL), m_cSliderNotify(true), m_cThumb(NULL)
{
    m_bHorizontal = false;
    m_iMin = 0;
    m_iMinThumb = 20;
    m_iMax = 0;
    m_iPos = 0;
    m_iPage = 0;
    m_sThumbMargins.left = 0;
    m_sThumbMargins.top = 0;
    m_sThumbMargins.right = 0;
    m_sThumbMargins.bottom = 0;
    m_bDragX = 0;
    m_bDragY = 0;
    m_bUnk5b2 = 0;
    m_bUnk5b3 = 0;
    m_bPlacing = false;
    m_cThumb.SetName("Slider");
    AddChild(&m_cThumb, false);
    m_cThumb.AddListener(this, NULL);
    m_cThumb.SetDrag(false, true);
    m_cThumb.Show(true);
    m_cThumb.Attach(this);
    m_cThumb.SetGrabCursor(true);
    Show(true);
    Attach(this);
}

// FUNCTION: 0x515330 ??_GCWinSlider@@UAEPAXI@Z
// FUNCTION: 0x515350 ??1CWinSlider@@UAE@XZ
CWinSlider::~CWinSlider()
{
}

// FUNCTION: 0x515420 ?SetHorizontal@CWinSlider@@QAEX_N@Z
void CWinSlider::SetHorizontal(bool bHorizontal)
{
    m_bHorizontal = bHorizontal;
    if (bHorizontal)
    {
        m_cThumb.m_bDragX = 1;
        m_cThumb.m_bDragY = 0;
    }
    else
    {
        m_cThumb.m_bDragX = 0;
        m_cThumb.m_bDragY = 1;
    }
}

// FUNCTION: 0x515460 ?SetMinThumb@CWinSlider@@QAEXH@Z
void CWinSlider::SetMinThumb(int iSize)
{
    m_iMinThumb = iSize;
    PlaceThumb();
}

// FUNCTION: 0x515480 ?SetPage@CWinSlider@@QAEXH@Z
void CWinSlider::SetPage(int iPage)
{
    m_iPage = iPage;
    PlaceThumb();
}

// FUNCTION: 0x5154a0 ?SetRange@CWinSlider@@QAEXHH@Z
void CWinSlider::SetRange(int iMin, int iMax)
{
    m_iMin = iMin;
    m_iMax = iMax;
    if (m_iPos < iMin)
        m_iPos = iMin;
    else if (m_iPos > iMax)
        m_iPos = iMax;
    PlaceThumb();
}

#pragma auto_inline(off)
// FUNCTION: 0x5154f0 ?SetPos@CWinSlider@@QAEXH@Z
void CWinSlider::SetPos(int iPos)
{
    if (iPos < m_iMin)
        iPos = m_iMin;
    else if (iPos > m_iMax - m_iPage)
        iPos = m_iMax - m_iPage;
    if (m_iPos != iPos)
    {
        m_iPos = iPos;
        PlaceThumb();
    }
}
#pragma auto_inline(on)

// FUNCTION: 0x515530 ?SetThumbMargins@CWinSlider@@QAEXHHHH@Z
void CWinSlider::SetThumbMargins(int iLeft, int iTop, int iRight, int iBottom)
{
    m_sThumbMargins.Set(iLeft, iTop, iRight, iBottom);
    SRect sTrack;
    GetTrack(&sTrack);
    m_cThumb.SetSize(sTrack.GetWidth(), sTrack.GetHeight());
}

#pragma auto_inline(off)
// FUNCTION: 0x5155b0 ?AddListener@CWinSlider@@QAEXPAVISliderNotify@@PAVIWinNotify@@@Z
void CWinSlider::AddListener(ISliderNotify* pcSliderNotify, IWinNotify* pcNotify)
{
    if (pcNotify)
        Attach(pcNotify);
    for (unsigned int i = 0; i < m_cSliderNotify.GetCount(); i++)
        if (m_cSliderNotify[i] == pcSliderNotify)
            return;
    m_cSliderNotify.Add(1, &pcSliderNotify);
}

// FUNCTION: 0x5156f0 ?PlaceThumb@CWinSlider@@QAEXXZ
void CWinSlider::PlaceThumb()
{
    SRect sTrack;
    GetTrack(&sTrack);
    if (!m_bHorizontal)
    {
        m_cThumb.SetLimits(false, true, &sTrack);
        m_iTrack = sTrack.GetHeight();
        int iRange = m_iMax - m_iMin;
        if (iRange < m_iPage)
            iRange = m_iPage;
        int iOld = m_cThumb.m_sWindow.GetHeight();
        int iSize = iRange ? m_iTrack * m_iPage / iRange : m_iTrack;
        if (iSize < m_iMinThumb)
            iSize = m_iMinThumb;
        if (iSize != iOld || m_cThumb.m_sWindow.GetWidth() != sTrack.GetWidth())
            m_cThumb.SetSize(sTrack.GetWidth(), iSize);
        int iFree = m_iTrack - iSize;
        if (iFree < 0)
            iFree = 0;
        int iSteps = iRange - m_iPage - 1;
        if (iSteps < 0)
            iSteps = 0;
        int iPos = iSteps ? m_iPos * iFree / iSteps + m_sThumbMargins.top : 0;
        m_bPlacing = true;
        m_cThumb.MoveTo(m_sThumbMargins.left, iPos);
        m_bPlacing = false;
    }
    else
    {
        m_cThumb.SetLimits(true, false, &sTrack);
        m_iTrack = sTrack.GetWidth();
        int iRange = m_iMax - m_iMin;
        if (iRange < m_iPage)
            iRange = m_iPage;
        int iOld = m_cThumb.m_sWindow.GetWidth();
        int iSize = iRange ? m_iTrack * m_iPage / iRange : m_iTrack;
        if (iSize < m_iMinThumb)
            iSize = m_iMinThumb;
        if (iSize != iOld || m_cThumb.m_sWindow.GetHeight() != sTrack.GetHeight())
            m_cThumb.SetSize(iSize, sTrack.GetHeight());
        int iFree = m_iTrack - iSize;
        if (iFree < 0)
            iFree = 0;
        int iSteps = iRange - m_iPage - 1;
        if (iSteps < 0)
            iSteps = 0;
        int iPos = iSteps ? m_iPos * iFree / iSteps + m_sThumbMargins.left : 0;
        m_bPlacing = true;
        m_cThumb.MoveTo(iPos, m_sThumbMargins.top);
        m_bPlacing = false;
    }
    NotifySlide();
}

// FUNCTION: 0x515970 ?ReadThumb@CWinSlider@@QAEXXZ
void CWinSlider::ReadThumb()
{
    if (m_bPlacing)
        return;
    int iSteps = m_iMax - m_iPage - m_iMin;
    if (iSteps < 0)
        iSteps = 0;
    int iFree, iOffset;
    if (!m_bHorizontal)
    {
        iFree = m_iTrack - m_cThumb.m_sWindow.GetHeight();
        iOffset = m_cThumb.m_sWindow.top - m_sThumbMargins.top;
    }
    else
    {
        iFree = m_iTrack - m_cThumb.m_sWindow.GetWidth();
        iOffset = m_cThumb.m_sWindow.left - m_sThumbMargins.left;
    }
    m_iPos = iFree > 0 ? iOffset * iSteps / iFree : 0;
    NotifySlide();
}
#pragma auto_inline(on)

// FUNCTION: 0x515a50 ?OnWinScreenMoved@CWinSlider@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinSlider::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    if (pcRef->m_iId != m_sRef.m_iId && pcRef->m_iId == m_cThumb.m_sRef.m_iId)
        NotifySlide();
}

// FUNCTION: 0x515ac0 ?OnWinMoved@CWinSlider@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinSlider::OnWinMoved(SWinRef* pcRef, SRect* psWindow)
{
    if (pcRef->m_iId == m_cThumb.m_sRef.m_iId)
        ReadThumb();
}

// FUNCTION: 0x515ae0 ?OnWinSized@CWinSlider@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CWinSlider::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if (pcRef->m_iId == m_sRef.m_iId)
        PlaceThumb();
}

// FUNCTION: 0x515b00 ?OnWinMargins@CWinSlider@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinSlider::OnWinMargins(SWinRef* pcRef, SRect* psMargins)
{
    if (pcRef->m_iId == m_sRef.m_iId)
        PlaceThumb();
}

#pragma auto_inline(off)
// FUNCTION: 0x515b20 ?GetCell@SWinTableRow@@QAEPAUSWinTableCell@@H_N@Z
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
#pragma auto_inline(on)

// FUNCTION: 0x515cd0 ??0CWinTable@@QAE@PBD@Z
// FUNCTION: 0x515e40 ??_GCWinTable@@UAEPAXI@Z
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

// FUNCTION: 0x515e60 ?AddListener@CWinTable@@QAEXPAVITableNotify@@PAVIWinNotify@@@Z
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

// FUNCTION: 0x515fa0 ?SetDrawNotify@CWinTable@@QAEXPAVITableDrawNotify@@@Z
void CWinTable::SetDrawNotify(ITableDrawNotify* pcDrawNotify)
{
#line 96 "D:\\dv\\aoa\\src\\GfxCode\\WinTable.cpp"
    AOA_ASSERT(pcDrawNotify);
    AOA_ASSERT(m_pcDrawNotify == NULL);
    m_pcDrawNotify = pcDrawNotify;
}

// FUNCTION: 0x516010 ?GetCellRect@CWinTable@@QAEPAUSRect@@HH@Z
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

// FUNCTION: 0x516060 ?GetLinesInView@CWinTable@@QAEHXZ
int CWinTable::GetLinesInView()
{
    if (m_iRowHeight)
        return (m_sInner.GetHeight() + m_iRowGap) / m_iRowHeight;
    return 1;
}

// FUNCTION: 0x516090 ?GetCellImage@CWinTable@@QAEPAUSWinTableImage@@HH@Z
SWinTableImage* CWinTable::GetCellImage(int iRow, int iCol)
{
    SWinTableCell* pcCell = GetCell(iRow, iCol, false);
    if (pcCell)
        return &pcCell->m_sImage;
    return NULL;
}

// FUNCTION: 0x5160b0 ?OnMouse@CWinTable@@UAEPAVCGfxWin@@PAVCGameWndMgr@@@Z
// Near miss: registers only.
CGfxWin* CWinTable::OnMouse(CGameWndMgr* pcMouse)
{
    CGfxWin* pcHit = CGfxWin::OnMouse(pcMouse);
    if (!m_bVisible)
        return pcHit;
    int iX = pcMouse->m_iCursorX;
    int iY = pcMouse->m_iCursorY;
    CVarArray<SWinTableCol*> cCols(true);
    cCols.SetSize(GetLastColumn()->m_iIndex + 1);
    cCols.SetBytes();
    CWinTableColNode* pcColNode;
    for (pcColNode = m_cCols.m_pcFirstNode; pcColNode; pcColNode = pcColNode->m_pcNext)
        cCols[pcColNode->m_pcItem->m_iIndex] = pcColNode->m_pcItem;
    bool bOver = HitTest(iX, iY);
    if (m_pcSlider && bOver && pcMouse->m_bWheelMoved)
        m_pcSlider->SetPos(m_pcSlider->m_iPos + pcMouse->m_iWheel * (m_iLines / -3));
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
        if (iCol >= 0)
        {
            int iTop = m_sInner.top;
            for (CWinTableRowNode* pcRowNode = m_pcTopRow; pcRowNode; pcRowNode = pcRowNode->m_pcNext)
            {
                int iHeight = pcRowNode->m_pcItem->m_iHeight;
                if (iHeight <= 0)
                    iHeight = m_iRowHeight;
                if (iY >= iTop && iY < iHeight + iTop)
                {
                    SWinTableCell* pcCell = pcRowNode->m_pcItem->GetCell(iCol, false);
                    if (pcCell != m_pcHoverCell)
                    {
                        if (m_pcHoverCell)
                        {
                            if (cCols[m_pcHoverCell->m_iCol]->m_bHover)
                                m_pcHoverCell->m_bHoverChanged = true;
                            NotifyHover(-1, m_pcHoverCell, false);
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
                            m_cTableNotify[i]->OnClick(m_sRef.m_iId, iLine, pcCell, pcMouse);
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
            NotifyHover(iRow, m_pcHoverCell, false);
    }
    m_pcHoverCell = NULL;
Done:
    m_bMouseOver = bOver;
    return pcHit;
}

// FUNCTION: 0x516480 ?SetSlider@CWinTable@@QAEXPAVCWinSlider@@@Z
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

// FUNCTION: 0x5164e0 ?Update@CWinTable@@UAEXXZ
// Near miss: a few registers.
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
    int iX = sInner.left;
    for (CWinTableColNode* pcColNode = m_cCols.m_pcFirstNode; pcColNode; pcColNode = pcColNode->m_pcNext)
    {
        SWinTableCol* pcItem = pcColNode->m_pcItem;
        SWinTableCol* pcCol = pcItem;
        SWinTableDraw* psDraw = &cDraw[pcCol->m_iIndex];
        psDraw->m_dwUnk0c = pcCol->m_dwUnk28;
        psDraw->m_psColor = &pcCol->m_sColor;
        psDraw->m_sScreen.left = pcCol->m_iIndent + iX;
        psDraw->m_sScreen.right = iX + pcCol->m_iWidth - 1;
        cCols[pcCol->m_iIndex] = pcCol;
        iX += m_iColGap + pcCol->m_iWidth;
    }
    int iTop = sInner.top;
    int iOldLines = m_iLines;
    m_iLines = 0;
    for (CWinTableRowNode* pcRowNode = m_pcTopRow; pcRowNode; pcRowNode = pcRowNode->m_pcNext)
    {
        SWinTableRow* pcRow = pcRowNode->m_pcItem;
        int iBottom;
        if (pcRow->m_iHeight > 0)
            iBottom = pcRow->m_iHeight + iTop - 1;
        else
            iBottom = m_iRowHeight + iTop - 1;
        if (iBottom > m_sScreen.bottom)
            break;
        for (CWinTableCellNode* pcNode = pcRow->m_cCells.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            SWinTableCell* pcCell = pcNode->m_pcItem;
            SWinTableDraw* psDraw = &cDraw[pcCell->m_iCol];
            psDraw->m_sScreen.top = iTop;
            psDraw->m_sScreen.bottom = iBottom;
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
        iTop = iBottom + m_iRowGap + 1;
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

// FUNCTION: 0x516910 ?RemoveRows@CWinTable@@QAEXH@Z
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

// FUNCTION: 0x516a60 ?OnSlide@CWinTable@@UAEXHHPAUSRect@@@Z
void CWinTable::OnSlide(int iId, int iPos, SRect* psThumb)
{
    ScrollTo(iPos);
}

// FUNCTION: 0x516ab0 ?OnWinScreenMoved@CWinTable@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CWinTable::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    m_uDirty |= TABLE_DIRTY_MOVED;
}

#pragma auto_inline(off)
// FUNCTION: 0x516ac0 ?GetRow@CWinTable@@QAEPAUSWinTableRow@@H_N@Z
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

// FUNCTION: 0x516c70 ?GetCell@CWinTable@@QAEPAUSWinTableCell@@HI_N@Z
SWinTableCell* CWinTable::GetCell(int iRow, unsigned int uCol, bool bCreate)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (!pcCol)
        return NULL;
    SWinTableRow* pcRow = GetRow(iRow, bCreate);
    if (!pcRow)
        return NULL;
    SWinTableCell* pcCell = pcRow->GetCell(pcCol->m_iIndex, bCreate);
    if (bCreate && pcCell)
    {
        for (unsigned int i = 0; i < m_cTableNotify.GetCount(); i++)
            m_cTableNotify[i]->OnCellAdded(m_sRef.m_iId, pcCell);
    }
    return pcCell;
}
#pragma auto_inline(on)

// FUNCTION: 0x516d40 ?GetColumn@CWinTable@@QAEPAUSWinTableCol@@H_N@Z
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

// FUNCTION: 0x516ed0 ?AddColumn@CWinTable@@QAEHPBDHH@Z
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

// FUNCTION: 0x516f60 ?SetColumnWidth@CWinTable@@QAEXIH@Z
void CWinTable::SetColumnWidth(unsigned int uCol, int iWidth)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (pcCol)
    {
        pcCol->m_iWidth = iWidth;
        m_uDirty |= TABLE_DIRTY_MOVED;
    }
}

// FUNCTION: 0x516fe0 ?SetColumnHover@CWinTable@@QAEXI_N@Z
void CWinTable::SetColumnHover(unsigned int uCol, bool bHover)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (pcCol && pcCol->m_bHover != bHover)
    {
        pcCol->m_bHover = bHover;
        m_uDirty = TABLE_DIRTY_ALL;
    }
}

// FUNCTION: 0x517060 ?SetColumnColor@CWinTable@@QAEXIPAUSWinColor@@@Z
void CWinTable::SetColumnColor(unsigned int uCol, SWinColor* psColor)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (pcCol && pcCol->m_sColor != *psColor)
    {
        pcCol->m_sColor = *psColor;
        m_uDirty = TABLE_DIRTY_ALL;
    }
}

// FUNCTION: 0x517100 ?SetColumnIndent@CWinTable@@QAEXIH@Z
void CWinTable::SetColumnIndent(unsigned int uCol, int iIndent)
{
    SWinTableCol* pcCol = ColumnAt(uCol);
    if (pcCol)
        pcCol->m_iIndent = iIndent;
}

// FUNCTION: 0x517170 ?SetRowHeight@CWinTable@@QAEXHH@Z
void CWinTable::SetRowHeight(int iRow, int iHeight)
{
    SWinTableRow* pcRow = GetRow(iRow, false);
    if (pcRow)
        pcRow->m_iHeight = iHeight;
}

// FUNCTION: 0x517190 ?SetRowHeight@CWinTable@@QAEXH@Z
void CWinTable::SetRowHeight(int iHeight)
{
    m_iRowHeight = iHeight;
}

#pragma inline_depth(0)      // GetNode stays out of line here
// FUNCTION: 0x5171a0 ?InsertRow@CWinTable@@QAEHHPBDKPAUSWinColor@@@Z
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

// FUNCTION: 0x517270 ?AddRow@CWinTable@@QAEHPBDKPAUSWinColor@@@Z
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

// FUNCTION: 0x517340 ?SetCell@CWinTable@@QAEXHIPBDKPAUSWinColor@@@Z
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

// FUNCTION: 0x517490 ?SetCellImage@CWinTable@@QAEXHIKPAUSRect@@PAUSWinPoint@@@Z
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
// FUNCTION: 0x517550 ?RemoveRow@CWinTable@@QAEXH@Z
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

// FUNCTION: 0x5175f0 ?FindCell@CWinTable@@QAEPAUSWinTableCell@@HH@Z
SWinTableCell* CWinTable::FindCell(int iRow, int iCol)
{
    return GetCell(iRow, iCol, false);
}

// FUNCTION: 0x517610 ?GetCellData@CWinTable@@QAEKHH@Z
unsigned long CWinTable::GetCellData(int iRow, int iCol)
{
    SWinTableCell* pcCell = GetCell(iRow, iCol, false);
    if (pcCell)
        return pcCell->m_dwData;
    return 0;
}

// FUNCTION: 0x517630 ?FindRow@CWinTable@@QAEHHK@Z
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

// FUNCTION: 0x517680 ?AddNode@?$CLinkIDList@USWinTableCell@@I@@QAEPAV?$CLinkIDNode@USWinTableCell@@I@@XZ
// FUNCTION: 0x5177e0 ?AddNode@?$CLinkIDList@USWinTableCol@@I@@QAEPAV?$CLinkIDNode@USWinTableCol@@I@@XZ
// FUNCTION: 0x517940 ?AddNode@?$CLinkIDList@USWinTableRow@@I@@QAEPAV?$CLinkIDNode@USWinTableRow@@I@@XZ
// FUNCTION: 0x517aa0 ??_G?$CLinkIDNode@USWinTableCell@@I@@UAEPAXI@Z
// FUNCTION: 0x517bd0 ??_G?$CLinkIDNode@USWinTableRow@@I@@UAEPAXI@Z
// FUNCTION: 0x517d00 ??_G?$CLinkIDNode@USWinTableCol@@I@@UAEPAXI@Z
// FUNCTION: 0x517ef0 ?Remove@?$CVarArray@USWinTableDraw@@@@QAEXJJ@Z
// FUNCTION: 0x518050 ?Add@?$CVarArray@USWinTableDraw@@@@QAEIIPBUSWinTableDraw@@@Z

// Compiled from headers in this file:
// FUNCTION: 0x403860 ?OnWinSized@CWinTable@@UAEXPAUSWinRef@@PAUSRect@@1@Z
// FUNCTION: 0x47a040 ?GetNode@?$CLinkIDList@USWinTableCol@@I@@QAEPAV?$CLinkIDNode@USWinTableCol@@I@@I@Z
// FUNCTION: 0x517e40 ??1SWinTableRow@@QAE@XZ
// FUNCTION: 0x53b940 ?OnPress@CWinSlider@@UAEXPAVCWinBtn@@_N1@Z
