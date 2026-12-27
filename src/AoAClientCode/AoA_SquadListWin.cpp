#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_SquadListWin.cpp"
// AoAClientCode\AoA_SquadListWin.cpp: the in-game list of squads and the
// window of one squad. Placeholder names except where the header says otherwise.
#include <process.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoA_SquadListWin.hpp"
#include "AoAGfxChatWin.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"

// FUNCTION: AOA_2_8_0 0x417110
// ??0CSquadListWin@@QAE@XZ
CSquadListWin::CSquadListWin()
{
    m_pcImgFrame = NULL;
    m_bReady = false;
    m_iColsWidth = 50;
    m_bAdjust = false;
    m_pcImageMgr = NULL;
    SetFont(CStr("Verdana"), 9, 0);
    AddChild(&m_cTable, false);
    ClearBackColor();
    m_sGroundColor.m_sColor.SetRGB(0x18, 0x1b, 0x26);
    m_cTable.SetText("Squad Table");
    m_cTable.SetBackColor(SGfxColor(10, 10, 10));
    m_cTable.HideHeader();
    m_cTable.SetPadding(2, 0);
    m_cTable.m_bWordWrap = false;
    m_cTable.SetNotify(this);
    m_cTable.Show();
    AddChild(&m_cTable.m_cSlider, false);
    m_cTable.m_cSlider.SetUpSize(5);
    m_cTable.m_cSlider.SetDownSize(5);
    m_cTable.m_cSlider.SetVisibleParts(true, true, true);
    m_cTable.m_cSlider.SetHasHover(true, true, true);

    m_cBtns.SetSize(ceNumBtns);
    unsigned int i;
    for (i = 0; i < m_cBtns.GetCount(); i++)
    {
        AddChild(&m_cBtns[i], false);
        m_cBtns[i].AddListener(this, NULL);
        m_cBtns[i].SetMode(false, true);
        m_cBtns[i].Press();
    }
    m_cDetailBtns.SetSize(4);
    for (i = 0; i < m_cDetailBtns.GetCount(); i++)
    {
        AddChild(&m_cDetailBtns[i], false);
        m_cDetailBtns[i].AddListener(this, NULL);
        m_cDetailBtns[i].SetMode(false, true);
        m_cDetailBtns[i].SetMode(false, false);
    }

    SGfxTableCol* psColumn = m_cTable.AddColumn(CStr("Icon"), 32);
    m_cBtns[ceBtnIcon].SetTag(psColumn->lColumn);
    psColumn->m_bOwnerDraw = true;
    psColumn = AddCol(CStr("Squad"), 12);
    psColumn->m_bHover = true;
    psColumn = AddCol(CStr("Disp"), 2);
    m_cBtns[ceBtnDisposition].SetTag(psColumn->lColumn);
    psColumn->m_iAlign = TABLE_ALIGN_CENTER;
    psColumn->m_iIndent = 1;
    psColumn = AddCol(CStr("Score"), 10);
    m_cBtns[ceBtnScore].SetTag(psColumn->lColumn);
    psColumn->m_iIndent = 1;
    psColumn->m_bOwnerDraw = true;
    psColumn = m_cTable.AddColumn(CStr("Online"), 40);
    m_cBtns[ceBtnOnline].SetTag(psColumn->lColumn);
    psColumn->m_bOwnerDraw = true;

    m_cSmallFont.Create(CStr("Small Fonts"), 7, 0);
    m_cSmallFont.SetItalic(true);
    m_cSmallFont.UseColor();
    m_cTable.AddRow(ceSquad, "YoYo", 0);
    m_cTable.AddRow(ceSquad, "ModSquad of gods", 0);
    m_cTable.AddRow(ceSquad, "Lurkers", 0);
    Hide();
}

// SYNTHETIC: AOA_2_8_0 0x417750
// ??_GCSquadListWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x417770
// ??1CSquadDataView@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4177a0
// ??_GCSquadDataView@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4177c0
// ??1CSquadListWin@@UAE@XZ
CSquadListWin::~CSquadListWin()
{
}

// FUNCTION: AOA_2_8_0 0x4178d0
// ?SetSurface@CSquadListWin@@UAEXK@Z
void CSquadListWin::SetSurface(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::SetSurface(dwArg);
    pcSurface->PackColor(&m_sGroundColor);
    m_cSmallFont.SetSurface(pcSurface);
}

// FUNCTION: AOA_2_8_0 0x4179a0
// ?SetGfxEngine@CSquadListWin@@UAEXPAX@Z
void CSquadListWin::SetGfxEngine(void* pcGfxEngine)
{
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    m_pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
    m_pcImgFrame = m_pcImageMgr->GetSurface(m_pcImageMgr->LoadPicture("SquadList.tga", 0, 1, 0), NULL);
#line 164
    AOA_ASSERT(m_pcImgFrame);
    m_pcImgFrame->SetTransparencyColor(0, 0, -1);
    SetSize(m_pcImgFrame->m_dwSurfWidth, m_pcImgFrame->m_dwSurfHeight, true);

    m_rcGround.SetOrigin(13, 6);
    m_rcGround.SetSize(121, 87);
    m_rcTitle.SetOrigin(40, 70);
    m_rcTitle.SetSize(79, 12);
    SetPoint(m_ptTitle, 22, 0);
    m_rcTable.SetOrigin(16, 12);
    m_rcTable.SetSize(115, 78);
    m_rcScroll.SetOrigin(134, 19);
    m_rcScroll.SetSize(5, 73);
    m_rcDetails.SetOrigin(38, 32);
    m_rcDetails.SetSize(75, 17);
    m_rcSide.SetOrigin(0, 14);
    m_rcSide.SetSize(16, 73);
    SetPoint(m_ptDetails, 24, 90);
    SetExtent(m_sBtnSize, 16, 16);
    m_cTable.SetRect(&m_rcTable);

    m_rcTopLeft.SetOrigin(0, 0);
    m_rcTopLeft.SetSize(115, 12);
    m_rcTopRight.SetOrigin(m_rcTopLeft.right + 1, 0);
    m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(), 23);
    m_rcBottomLeft.SetOrigin(0, m_pcImgFrame->GetSurfHeight() - 18);
    m_rcBottomLeft.SetSize(115, 18);
    m_rcBottomRight.SetOrigin(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
    SRect& rrcCorner = m_rcBottomRight;
    rrcCorner.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(), 18);

    SRect rc;
    rc.SetOrigin(0, 19);
    rc.SetSize(m_sBtnSize.cx, m_sBtnSize.cy);
    SRect rcDown;
    unsigned int i;
    for (i = 0; i < m_cBtns.GetCount(); i++)
    {
        m_cBtns[i].SetRect(&rc);
        rcDown = rc;
        m_cBtns[i].SetUpImage((CGfxWinSurface*)m_pcImgFrame, &rc);
        rcDown.Offset(rc.GetWidth(), 0);
        m_cBtns[i].SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rcDown);
        m_cBtns[i].Show();
        SetColumnVisible(m_cBtns[i].m_dwTag, m_cBtns[i].m_bDown);
        rc.Offset(0, rc.GetHeight());
    }
    rc.SetPos(m_ptDetails.x, m_ptDetails.y);
    rc.SetSize(m_sBtnSize.cx, m_sBtnSize.cy);
    SRect rcUp;
    rcUp.SetOrigin(43, m_rcDetails.top);
    rcUp.SetSize(m_sBtnSize.cx, m_sBtnSize.cy);
    for (i = 0; i < m_cDetailBtns.GetCount(); i++)
    {
        m_cDetailBtns[i].SetRect(&rc);
        m_cDetailBtns[i].SetUpImage((CGfxWinSurface*)m_pcImgFrame, &rcUp);
        rcDown = rcUp;
        rcDown.Offset(0, m_rcDetails.GetHeight());
        m_cDetailBtns[i].SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rcDown);
        m_cDetailBtns[i].Show();
        rc.Offset(rc.GetWidth(), 0);
        rcUp.Offset(rc.GetWidth(), 0);
    }
    m_bReady = true;
    AdjustWindowSize(true);
    SetSize(512, 512, true);
    CreateSurface();
    SetSize(100, 100, true);
}

// FUNCTION: AOA_2_8_0 0x417f70
// ?UpdateMinSize@CSquadListWin@@QAEXXZ
void CSquadListWin::UpdateMinSize()
{
    if (!m_pcImgFrame || !m_pcImgFrame->m_cSurfaceList[m_pcImgFrame->m_uActiveSurfaceIndex].piDxSurface)
        return;
    m_iColsWidth = 0;
    for (unsigned int i = 0; i < m_cTable.m_cCols.GetCount(); i++)
    {
        SGfxTableCol* psColumn = m_cTable.GetColumn(i);
        if (!psColumn->m_bHidden && i != ceSquad)
            m_iColsWidth += psColumn->m_iWidth;
    }
    int iWidth = ((SRect&)m_rcWin).GetRange() - ((SRect&)m_cTable.m_rcClient).GetRange() + m_iColsWidth + 65;
    if (iWidth < (int)m_pcImgFrame->m_dwSurfWidth)
        iWidth = m_pcImgFrame->m_dwSurfWidth;
    SetMinSize(iWidth, m_pcImgFrame->m_dwSurfHeight);
}

// FUNCTION: AOA_2_8_0 0x418030
// ?AdjustWindowSize@CSquadListWin@@QAEX_N@Z
void CSquadListWin::AdjustWindowSize(bool bAutoVertical)
{
    if (!m_bReady)
        return;
    UpdateMinSize();
    SGfxTableCol* psColumn = m_cTable.GetColumn(ceSquad);
    int iHeight = m_cTable.m_iRowsHeight;
    iHeight -= m_rcTable.GetHeight();
    iHeight += ((SRect&)m_rcWin).GetHeight() + 5;
    if (!bAutoVertical)
    {
        if (iHeight > ((SRect&)m_rcWin).GetHeight())
            iHeight = ((SRect&)m_rcWin).GetHeight();
    }
    SetSize(m_sMinSize.cx + psColumn->m_iWidth - 65, iHeight, true);
}

// FUNCTION: AOA_2_8_0 0x4180c0
// ?SetSize@CSquadListWin@@UAE_NHH_N@Z
bool CSquadListWin::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    int iOldWidth = ((SRect&)m_rcWin).GetWidth();
    int iOldHeight = ((SRect&)m_rcWin).GetHeight();
    bool bSized = CGfxWinBase::SetSize(iWidth, iHeight, bRedraw);
    if (!bSized)
        return bSized;
    int iX = ((SRect&)m_rcWin).GetWidth() - iOldWidth;
    int iY = ((SRect&)m_rcWin).GetHeight() - iOldHeight;
    if (m_bReady && (iX != 0 || iY != 0))
    {
        m_ptDetails.Offset(0, iY);
        m_rcGround.right += iX;
        m_rcGround.bottom += iY;
        m_rcTable.right += iX;
        m_rcTable.bottom += iY;
        m_rcScroll.Offset(iX, 0);
        m_rcScroll.bottom += iY;
        m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
        m_cTable.m_cSlider.SetRect(&m_rcScroll);
        m_cTable.SetColumnWidth(ceSquad, ((SRect&)m_cTable.m_rcClient).GetWidth() - m_iColsWidth);
        for (unsigned int i = 0; i < m_cDetailBtns.GetCount(); i++)
            m_cDetailBtns[i].MoveTo(0, iY, true);
    }
    return true;
}

// The first three share the code of CDamageDisp's.
void CSquadListWin::ScrollUp()
{
    m_cTable.ScrollUp();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

void CSquadListWin::ScrollDown()
{
    m_cTable.ScrollDown();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

void CSquadListWin::ScrollToTop()
{
    m_cTable.ScrollToTop();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x418250
// ?ScrollToEnd@CSquadListWin@@UAEXXZ
void CSquadListWin::ScrollToEnd()
{
    m_cTable.ScrollToEnd();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x418280
// ?DrawBackground@CSquadListWin@@UAE_NXZ
bool CSquadListWin::DrawBackground()
{
    if (m_bAdjust)
    {
        AdjustWindowSize(true);
        m_bAdjust = false;
    }
    CDxSurface* pcSurface = m_pcSurface;
    pcSurface->FillArea(0);
    if (m_bFocused)
    {
        m_cTable.SetBackColor(m_sGroundColor.m_sColor);
        pcSurface->BlendRect(&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
        pcSurface->DrawHLine(m_rcGround.left + 3, 5, m_rcGround.GetRange() - 2, m_sGroundColor.m_dwPacked);
        pcSurface->DrawHLine(m_rcGround.left + 3, 6, m_rcGround.GetRange() - 2, m_sGroundColor.m_dwPacked);
    }
    else
        m_cTable.ClearBackColor();

    int iBottom = -m_rcBottomLeft.GetHeight() + ((SRect&)m_rcWin).GetHeight();
    DrawPart(pcSurface, 0, 0, m_rcTopLeft);
    DrawPart(pcSurface, 0, iBottom, m_rcBottomLeft);
    int iRight = ((SRect&)m_rcWin).GetWidth() - m_rcTopRight.GetWidth();
    DrawPart(pcSurface, iRight, 0, m_rcTopRight);
    DrawPart(pcSurface, iRight, iBottom, m_rcBottomRight);
    if (m_bFocused)
        m_pcImgFrame->Blit(pcSurface, &m_ptTitle, &m_rcTitle);

    // the edges between the corners go on with the last pixels of the corners
    int i;
    int iPos, iLen;
    iLen = iRight - m_rcTopLeft.right - 1;
    iPos = m_rcTopLeft.right + 1;
    for (i = 2; i < 7; i++)
        pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
    {
        int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
        for (i = iBottom; i < iEnd; i++)
        {
            DWORD dwColor = pcSurface->GetPixel(iPos - 1, i);
            if (dwColor)
                pcSurface->DrawHLine(iPos, i, iLen, dwColor);
        }
    }
    iLen = iBottom - m_rcTopLeft.bottom - 1;
    iPos = m_rcTopLeft.bottom + 1;
    for (i = 11; i < 16; i++)
    {
        DWORD dwColor = pcSurface->GetPixel(i, iPos - 1);
        if (dwColor)
            pcSurface->DrawVLine(i, iPos, iLen, dwColor);
    }
    {
        iPos = m_rcTopRight.bottom + 1;
        int iEnd = m_rcFrame.right;
        iLen = iBottom - iPos;
        for (i = iEnd - 9; i <= iEnd; i++)
            pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
    }

    DrawPart(pcSurface, m_rcSide.left, m_rcSide.top, m_rcSide);
    DrawPart(pcSurface, 19, m_ptDetails.y, m_rcDetails);
    return true;
}

// FUNCTION: AOA_2_8_0 0x418600
// ?OnSquadAdded@CSquadListWin@@UAEXPAUSSquadData@@@Z
void CSquadListWin::OnSquadAdded(struct SSquadData* psSquad)
{
    m_cTable.AddRow(ceSquad, psSquad->GetName(), 0);
}

// FUNCTION: AOA_2_8_0 0x418620
// ?OnPress@CSquadListWin@@UAEXK@Z
void CSquadListWin::OnPress(unsigned long dwTag)
{
    if (dwTag <= ceNumColumns)
        ShowColumn(dwTag);
}

// FUNCTION: AOA_2_8_0 0x4186c0
// ?OnRelease@CSquadListWin@@UAEXK@Z
void CSquadListWin::OnRelease(unsigned long dwTag)
{
    if (dwTag <= ceNumColumns)
        HideColumn(dwTag);
}

// FUNCTION: AOA_2_8_0 0x418760
// ?OnClick@CSquadListWin@@UAEXKHHPAVCGameWndMgr@@@Z
void CSquadListWin::OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse)
{
    if (pcMouse->IsHeld(MOUSE_HELD_DOUBLE) && pcMouse->m_sLeft.m_bPressed)
    {
        SGfxTableCell* psCell = m_cTable.GetItemCell(ceSquad, iRow);
        CStr& rcName = psCell->GetText();
        if (psCell)
        {
            CSquadPopupWin* pcWin = (CSquadPopupWin*)m_pcWinMgr->Find(rcName.Str());
            if (!pcWin)
            {
                pcWin = new CSquadPopupWin(m_pcImgFrame);
                pcWin->SetText(psCell->GetText().Str());
                m_pcWinMgr->Add(pcWin, true);
                pcWin->SetScreenPos(pcMouse->GetX(), pcMouse->GetY(), true);
            }
            else
            {
                if (pcWin->IsVisible())
                    pcMouse->SetCenter(pcWin->m_rcHit.left, pcWin->m_rcHit.top);
                pcWin->Focus();
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x418890
// ?OnDrawCell@CSquadListWin@@UAEXKHHPAUSRect@@PAVCGfxWinSurface@@@Z
void CSquadListWin::OnDrawCell(unsigned long dwTag, int iColumn, int iRow, SRect* prcCell, CGfxWinSurface* pcSurface)
{
}

void CSquadListWin::OnData(SSquadData* pcSquad, int iArg)
{
}

void CSquadListWin::OnRemoved(SSquadData* pcSquad)
{
}

void CSquadListWin::OnChanged(SSquadData* pcSquad)
{
}

void CSquadListWin::Unknown9(SSquadData* pcSquad, int iArg)
{
}

// FUNCTION: AOA_2_8_0 0x4188a0
// ??0CSquadPopupWin@@QAE@PAVCDxSurface@@@Z
CSquadPopupWin::CSquadPopupWin(CDxSurface* pcImageSurface)
{
#line 635
    AOA_ASSERT(pcImageSurface);
    m_iColsWidth = 0;
    m_iNameRoom = 0;
    m_pcImgFrame = pcImageSurface;
    m_bReady = false;
    m_bAdjust = false;
    m_cCloseBtn.SetText("Close Btn");
    m_cCloseBtn.SetMode(false, false);
    AddChild(&m_cCloseBtn, false);
    m_cCloseBtn.AddListener(this, NULL);
    SetFont(CStr("Verdana"), 8, 5);
    AddChild(&m_cTable, false);
    ClearBackColor();
    m_sGroundColor.m_sColor.SetRGB(0x18, 0x1b, 0x26);
    m_cTable.SetText("SquadPopupWin Table");
    m_cTable.SetBackColor(SGfxColor(10, 10, 10));
    m_cTable.HideHeader();
    m_cTable.SetPadding(2, 0);
    m_cTable.m_bWordWrap = false;
    m_cTable.SetNotify(this);
    m_cTable.Show();
    SGfxTableCol* psColumn = m_cTable.AddColumn(CStr("Squad"), GetFont()->m_iWidth * 12);
    psColumn->m_bHover = true;
    m_cNameFont.Create(CStr("Verdana"), 9, 6);
    m_cNameFont.SetColor(SGfxColor(0x98, 0x8c, 0x61));
    m_cNameFont.UseColor();
    Show();
}

// SYNTHETIC: AOA_2_8_0 0x418bf0
// ??_GCSquadPopupWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x418c10
// ??1CSquadPopupWin@@UAE@XZ
CSquadPopupWin::~CSquadPopupWin()
{
}

// FUNCTION: AOA_2_8_0 0x418d40
// ?SetText@CSquadPopupWin@@UAEXPBD@Z
void CSquadPopupWin::SetText(const char* pcText)
{
    CGfxWinBase::SetText(pcText);
    CDxSurface* pcSurface = m_pcSurface;
    if (pcSurface && pcSurface->m_bLocked)
    {
        HDC hDC = pcSurface->GetDC();
        SetBkMode(hDC, TRANSPARENT);
        CGdiText cText;
        cText.m_hDC = hDC;
        cText.SetFont(&m_cNameFont);
        SRect rc;
        rc.left = m_rcName.left;
        rc.top = m_rcName.top;
        rc.right = m_rcName.left;
        rc.bottom = m_rcName.bottom;
        DrawText(hDC, m_cText.Str(), m_cText.GetLength(), (RECT*)&rc, DT_CALCRECT | DT_SINGLELINE | DT_NOCLIP);
        m_rcName.right = rc.right;
        pcSurface->ReleaseDC(hDC);
        int iWidth = m_rcName.GetRange();
        if (iWidth + 1 - m_iNameRoom > 0)
            UpdateMinSize();
    }
}

// FUNCTION: AOA_2_8_0 0x419010
// ?SetGfxEngine@CSquadPopupWin@@UAEXPAX@Z
void CSquadPopupWin::SetGfxEngine(void* pcGfxEngine)
{
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    SetSize(96, 70, true);
    m_rcGround.SetOrigin(37, 25);
    m_rcGround.SetSize(91, 61);
    m_rcGround.Offset(-34, -18);
    m_rcName.SetOrigin(49, 20);
    m_rcName.SetSize(57, 9);
    m_rcName.Offset(-34, -18);
    m_iNameRoom = m_rcName.GetWidth();
    m_rcTable.SetOrigin(39, 33);
    m_rcTable.SetSize(87, 52);
    m_rcTable.Offset(-34, -18);
    m_rcClose.SetOrigin(113, 23);
    m_rcClose.SetSize(14, 12);
    m_cTable.SetRect(&m_rcTable);

    m_rcTopLeft.SetOrigin(34, 18);
    m_rcTopLeft.SetSize(80, 13);
    m_rcTopRight.SetOrigin(m_rcTopLeft.right + 1, m_rcTopLeft.top);
    m_rcTopRight.SetSize(96 - m_rcTopLeft.GetWidth(), 13);
    m_rcBottomLeft.SetOrigin(34, 81);
    m_rcBottomLeft.SetSize(80, 7);
    m_rcBottomRight.SetOrigin(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
    m_rcBottomRight.SetSize(96 - m_rcBottomLeft.GetWidth(), 7);

    SRect rc = m_rcClose;
    rc.Offset(-34, -18);
    m_cCloseBtn.SetRect(&rc);
    m_cCloseBtn.SetUpImage((CGfxWinSurface*)m_pcImgFrame, &m_rcClose);
    rc = m_rcClose;
    rc.Offset(0, m_rcClose.GetHeight());
    m_cCloseBtn.SetHasHover(true);
    m_cCloseBtn.SetHoverImage((CGfxWinSurface*)m_pcImgFrame, &rc);
    rc.Offset(0, m_rcClose.GetHeight());
    m_cCloseBtn.SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rc);
    m_cCloseBtn.Show();
    m_bReady = true;
    AdjustWindowSize();
    CreateSurface();
}

// FUNCTION: AOA_2_8_0 0x4193f0
// ?SetSurface@CSquadPopupWin@@UAEXK@Z
void CSquadPopupWin::SetSurface(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::SetSurface(dwArg);
    pcSurface->PackColor(&m_sGroundColor);
    m_cNameFont.SetSurface(pcSurface);
    SetText(m_cText.Str());
}

// FUNCTION: AOA_2_8_0 0x4194d0
// ?MouseHit@CSquadPopupWin@@UAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CSquadPopupWin::MouseHit(CGameWndMgr* pcMouse)
{
    CGfxWinBase* pcHit = CGfxWinBase::MouseHit(pcMouse);
    if (pcHit == this && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) && pcMouse->m_sLeft.m_bPressed)
    {
        CPoint pt(pcMouse->GetX(), pcMouse->GetY());
        pt.Offset(-m_rcWin.left, -m_rcWin.top);
        if (m_rcName.Contains(pt))
        {
            CGfxChatWin* pcChatWin = (CGfxChatWin*)m_pcWinMgr->Find("Chat Window");
            if (pcChatWin)
            {
                CPrivateChatWin* pcGroupWin = pcChatWin->OpenPrivate(m_cText.Str(), 0, NULL);
#line 789
                AOA_ASSERT(pcGroupWin);
                pcGroupWin->m_cTarget.AddSquad(m_cText);
                pcGroupWin->Focus();
                if (pcGroupWin->m_rcWin.left == 0 && pcGroupWin->m_rcWin.top == 0)
                    pcGroupWin->SetScreenPos(pcMouse->GetX(), pcMouse->GetY(), true);
            }
        }
    }
    return pcHit;
}

// FUNCTION: AOA_2_8_0 0x4195f0
// ?SetSize@CSquadPopupWin@@UAE_NHH_N@Z
bool CSquadPopupWin::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    int iOldWidth = ((SRect&)m_rcWin).GetWidth();
    int iOldHeight = ((SRect&)m_rcWin).GetHeight();
    bool bSized = CGfxWinBase::SetSize(iWidth, iHeight, bRedraw);
    if (!bSized)
        return bSized;
    int iX = ((SRect&)m_rcWin).GetWidth() - iOldWidth;
    int iY = ((SRect&)m_rcWin).GetHeight() - iOldHeight;
    if (m_bReady && (iX != 0 || iY != 0))
    {
        m_rcGround.right += iX;
        m_rcGround.bottom += iY;
        m_rcTable.right += iX;
        m_rcTable.bottom += iY;
        m_cCloseBtn.MoveTo(iX, 0, true);
        m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
        m_cTable.SetColumnWidth(0, ((SRect&)m_cTable.m_rcClient).GetWidth() - m_iColsWidth);
    }
    return true;
}

inline void SetX(POINT& rpt, int iX) { rpt.x = iX; }

// FUNCTION: AOA_2_8_0 0x419720
// ?DrawBackground@CSquadPopupWin@@UAE_NXZ
bool CSquadPopupWin::DrawBackground()
{
    if (m_bAdjust)
    {
        AdjustWindowSize();
        m_bAdjust = false;
    }
    CDxSurface* pcSurface = m_pcSurface;
    pcSurface->FillArea(0);
    if (m_bFocused)
    {
        m_cTable.SetBackColor(m_sGroundColor.m_sColor);
        pcSurface->BlendRect(&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
    }
    else
        m_cTable.ClearBackColor();

    int iBottom = -m_rcBottomLeft.GetHeight() + GetHeight();
    DrawPart(pcSurface, 0, 0, m_rcTopLeft);
    DrawPart(pcSurface, 0, iBottom, m_rcBottomLeft);
    int iRight = GetWidth() - m_rcTopRight.GetWidth();
    DrawPart(pcSurface, iRight, 0, m_rcTopRight);
    DrawPart(pcSurface, iRight, iBottom, m_rcBottomRight);

    // the edges between the corners go on with the last pixels of the corners
    int i;
    int iPos, iLen;
    iLen = GetWidth() - m_rcTopRight.GetWidth() - m_rcTopLeft.GetWidth();
    iPos = m_rcTopLeft.GetWidth();
    for (i = 0; i < 6; i++)
        pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
    int iExtra = m_rcName.GetWidth() - m_iNameRoom;
    if (iExtra > 0)
    {
        // the line under the name
        SRect rc;
        POINT pt;
        rc.top = m_rcTopLeft.top;
        rc.bottom = m_rcTopLeft.bottom;
        rc.left = m_rcName.left + m_rcTopLeft.left + 5;
        rc.right = rc.left + m_iNameRoom;
        SetX(pt, m_rcName.left + iExtra + 5);
        pt.y = 0;
        m_pcImgFrame->Blit(pcSurface, &pt, &rc);
        iExtra = pt.x - rc.left;
        for (i = pt.y; i < pt.y + rc.GetHeight(); i++)
            pcSurface->DrawHLine(pt.x, i, iExtra, pcSurface->GetPixel(rc.left - 1, i));
    }
    {
        int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
        for (i = iBottom; i < iEnd; i++)
        {
            DWORD dwColor = pcSurface->GetPixel(iPos - 1, i);
            if (dwColor)
                pcSurface->DrawHLine(iPos, i, iLen, dwColor);
        }
    }
    iPos = m_rcTopLeft.GetHeight();
    iLen = iBottom - iPos;
    for (i = 0; i < 5; i++)
    {
        DWORD dwColor = pcSurface->GetPixel(i, iPos - 1);
        if (dwColor)
            pcSurface->DrawVLine(i, iPos, iLen, dwColor);
    }
    {
        iPos = m_rcTopRight.GetHeight();
        int iEnd = m_rcFrame.right;
        iLen = iBottom - iPos;
        for (i = iEnd - 4; i <= iEnd; i++)
            pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
    }

    CGdiText cText;
    HDC hDC = pcSurface->GetDC();
    cText.m_hDC = hDC;
    cText.SetFont(&m_cNameFont);
    SetBkMode(hDC, TRANSPARENT);
    TextOut(hDC, m_rcName.left, m_rcName.top - 1, m_cText.Str(), m_cText.GetLength());
    pcSurface->ReleaseDC(hDC);
    return true;
}

// FUNCTION: AOA_2_8_0 0x419d20
// ?ScrollUp@CSquadPopupWin@@UAEXXZ
void CSquadPopupWin::ScrollUp()
{
    m_cTable.ScrollUp();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x419d50
// ?ScrollDown@CSquadPopupWin@@UAEXXZ
void CSquadPopupWin::ScrollDown()
{
    m_cTable.ScrollDown();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x419d80
// ?ScrollToTop@CSquadPopupWin@@UAEXXZ
void CSquadPopupWin::ScrollToTop()
{
    m_cTable.ScrollToTop();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x419db0
// ?ScrollToEnd@CSquadPopupWin@@UAEXXZ
void CSquadPopupWin::ScrollToEnd()
{
    m_cTable.ScrollToEnd();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

void CSquadPopupWin::OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse)
{
}

void CSquadPopupWin::OnDrawCell(unsigned long dwTag, int iColumn, int iRow, SRect* prcCell, CGfxWinSurface* pcSurface)
{
}

void CSquadPopupWin::OnData(SSquadData* pcSquad, int iArg)
{
}

void CSquadPopupWin::OnRemoved(SSquadData* pcSquad)
{
}

void CSquadPopupWin::OnChanged(SSquadData* pcSquad)
{
}

void CSquadPopupWin::Unknown9(SSquadData* pcSquad, int iArg)
{
}

// FUNCTION: AOA_2_8_0 0x419de0
// ?OnRelease@CSquadPopupWin@@UAEXK@Z
void CSquadPopupWin::OnRelease(unsigned long dwTag)
{
    Hide();
}

// FUNCTION: AOA_2_8_0 0x419e00
// ?UpdateMinSize@CSquadPopupWin@@QAEXXZ
void CSquadPopupWin::UpdateMinSize()
{
    if (!m_pcImgFrame || !m_pcImgFrame->m_cSurfaceList.m_pacList[m_pcImgFrame->m_uActiveSurfaceIndex].piDxSurface)
        return;
    int iWidth = 96;
    int iExtra = GetExtraWidth();
    if (iExtra > 0)
        iWidth += iExtra;
    SetMinSize(iWidth, 40);
}

// TEMPLATE: AOA_2_8_0 0x419e60
// ??0?$CLinkedView@USSquadData@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x419e90
// ?SetLinker@?$CLinkedView@USSquadData@@@@UAEXPAV?$CClassLinker@USSquadData@@@@K@Z
// SYNTHETIC: AOA_2_8_0 0x419f80
// ??_G?$CLinkedView@USSquadData@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x5941f0
// class CLinkedView<SSquadData>
// TEMPLATE: AOA_2_8_0 0x419fc0
// ?Add@?$CPtrDataList@V?$CLinkedView@USSquadData@@@@@@QAEPAV?$CPtrDNode@V?$CLinkedView@USSquadData@@@@@@PAV?$CLinkedView@USSquadData@@@@ABK_N@Z
// SYNTHETIC: AOA_2_8_0 0x41a1a0
// ??_G?$CPtrDNode@V?$CLinkedView@USSquadData@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x5942e4
// class CPtrDNode<CLinkedView<SSquadData>>
// SYNTHETIC: AOA_2_8_0 0x41a2d0
// ??_ECSquadListWin@@WBDM@AEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x41a2e0
// ??_ECSquadPopupWin@@WBDE@AEPAXI@Z

