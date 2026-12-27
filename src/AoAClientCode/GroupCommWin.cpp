#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\GroupCommWin.cpp"
// AoAClientCode\GroupCommWin.cpp: the in-game chat windows with one player or a
// group. Placeholder names except where the header says otherwise.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "WinMgr.hpp"
#include "GroupCommWin.hpp"
#include "AoAGfxChatWin.hpp"
#include "AoA_DispMgr.hpp"
#include "KeyMgr.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "AoAAssert.hpp"
#include "Point.hpp"

inline void CPrivateChatWin::Place(CGameWndMgr* pcMouse)
{
    if (m_rcWin.left == 0 && m_rcWin.top == 0)
        SetScreenPos(pcMouse->GetX(), pcMouse->GetY(), true);
}

// Stands in this file: in the exe it comes behind the last copies of AoAGfxChatWin.cpp.
// FUNCTION: AOA_2_8_0 0x426420
// ?SetUnkad8@CGfxChatWin@@UAEX_N@Z
void CGfxChatWin::SetUnkad8(bool b)
{
    m_bUnkad8 = b;
}

// FUNCTION: AOA_2_8_0 0x426430
// ??0CPrivateChatWin@@QAE@XZ
CPrivateChatWin::CPrivateChatWin()
{
    m_pcImgFrame = NULL;
    m_bReady = false;
    m_iColsWidth = 0;
    m_iTitleWidth = 0;
    m_iOpenedBy = 0;
    m_pcNotify = NULL;
    SetFont(CStr("Verdana"), 9, 6);
    AddChild(&m_cTable, false);
    ClearBackColor();
    m_sGroundColor.m_sColor.SetRGB(0x18, 0x1b, 0x26);

    m_cTable.SetText("Squad Table");
    m_cTable.SetBackColor(SGfxColor(10, 10, 10));
    m_cTable.HideHeader();
    m_cTable.SetPadding(2, 0);
    m_cTable.m_bWordWrap = true;
    m_cTable.SetNotify(this);
    m_cTable.SetCanFocus(false);
    m_cTable.SetFollowLast(true);
    m_cTable.Hide();
    AddChild(&m_cTable.m_cSlider, false);
    m_cTable.m_cSlider.SetUpSize(5);
    m_cTable.m_cSlider.SetDownSize(5);
    m_cTable.m_cSlider.SetVisibleParts(true, true, true);
    m_cTable.m_cSlider.SetHasHover(true, true, true);
    m_cTable.m_cSlider.Hide();

    m_cEdit.SetText("GroupCommEditWin");
    AddChild(&m_cEdit, false);
    m_cEdit.SetFollowLast(true);
    m_cEdit.SetRedrawOnFocus(false);
    m_cEdit.SetDrag(false, false);
    m_cEdit.SetSizable(false, false);
    m_cEdit.Focus();
    m_cEdit.SetPadding(1, 0);
    m_cEdit.SetBackColor(SGfxColor(0, 10, 10));
    m_cEdit.SetShowCursor(true);
    m_cEdit.SetUnk4b6(false);
    m_cEdit.SetShowTail(true);
    m_cEdit.m_uMaxRows = 3;
    m_cEdit.SetEditable(true);
    m_cEdit.SetCursorStyle(1);
    m_cEdit.SetNotify(this);

    m_cBtns.SetSize(ceNumBtns);
    for (unsigned int i = 0; i < m_cBtns.GetCount(); i++)
    {
        AddChild(&m_cBtns.m_pacList[i], false);
        m_cBtns.GetList()[i].AddListener(this, NULL);
        m_cBtns[i].SetMode(false, true);
        m_cBtns[i].SetHasHover(true);
    }
    m_cBtns[ceBtnClose].SetMode(false, false);

    SGfxTableCol* psColumn = AddCol(CStr("Name"), 11);
    psColumn->m_bHover = true;
    psColumn = AddCol(CStr("Disp"), 2);
    psColumn->m_iAlign = TABLE_ALIGN_CENTER;
    psColumn->m_bHover = true;
    psColumn->m_bHidden = true;
    psColumn = AddCol(CStr("Type"), 2);
    psColumn->m_iAlign = TABLE_ALIGN_CENTER;
    psColumn->m_bHover = true;
    psColumn = AddCol(CStr("Msg"), 30);
    psColumn->m_iIndent = 1;

    m_cTitleFont.Create(CStr("Verdana"), 9, 6);
    m_cTitleFont.SetItalic(true);
    m_cTitleFont.m_iSpacing = 1;
    m_cTitleFont.UseColor();
    m_bKeepFocus = false;
}

// SYNTHETIC: AOA_2_8_0 0x4269f0
// ??_GCPrivateChatWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x426a10
// ??1CPrivateChatWin@@UAE@XZ
CPrivateChatWin::~CPrivateChatWin()
{
}

// FUNCTION: AOA_2_8_0 0x426b40
// ?SetText@CPrivateChatWin@@UAEXPBD@Z
void CPrivateChatWin::SetText(const char* pcText)
{
    m_cText.Set(pcText);
    CDxSurface* pcSurface = m_pcSurface;
    if (pcSurface && pcSurface->m_bLocked)
    {
        // measure the title
        HDC hDC = pcSurface->GetDC();
        SetBkMode(hDC, TRANSPARENT);
        CGdiText cText;
        cText.m_hDC = hDC;
        cText.SetFont(&m_cTitleFont);
        SRect rc;
        rc.left = m_rcTitle.left;
        rc.top = m_rcTitle.top;
        rc.right = m_rcTitle.left;
        rc.bottom = m_rcTitle.bottom;
        DrawText(hDC, m_cText.Str(), m_cText.GetLength(), (RECT*)&rc, DT_SINGLELINE | DT_NOCLIP | DT_CALCRECT);
        m_rcTitle.right = rc.right;
        pcSurface->ReleaseDC(hDC);
        if (GetTitleExtra() > 0)
            UpdateMinSize();
    }
}

// FUNCTION: AOA_2_8_0 0x426dd0
// ?IsListShown@CPrivateChatWin@@QAE_NXZ
bool CPrivateChatWin::IsListShown()
{
    return m_cBtns[ceBtnList].m_bDown;
}

// FUNCTION: AOA_2_8_0 0x426de0
// ?ShowList@CPrivateChatWin@@QAEX_N@Z
void CPrivateChatWin::ShowList(bool bShow)
{
    if (m_cBtns[ceBtnList].m_bDown && bShow)
        return;
    if (bShow)
        m_cBtns[ceBtnList].Press();
    else
        m_cBtns[ceBtnList].Release();
}

// FUNCTION: AOA_2_8_0 0x426e20
// ?SetSending@CPrivateChatWin@@QAEX_N@Z
void CPrivateChatWin::SetSending(bool bSend)
{
    if (m_cBtns[ceBtnSend].m_bDown && bSend)
        return;
    if (bSend)
        m_cBtns[ceBtnSend].Press();
    else
        m_cBtns[ceBtnSend].Release();
}

// FUNCTION: AOA_2_8_0 0x426e50
// ?SetNotify@CPrivateChatWin@@QAEXPAVIGroupCommNotify@@@Z
void CPrivateChatWin::SetNotify(IGroupCommNotify* pcNotify)
{
    m_pcNotify = pcNotify;
}

// FUNCTION: AOA_2_8_0 0x426e60
// ?Clear@CPrivateChatWin@@QAEXXZ
void CPrivateChatWin::Clear()
{
    SetText("");
    m_cTable.RemoveRows();
    m_cEdit.Clear();
    m_cTarget.Clear();
    m_iOpenedBy = 0;
}

// FUNCTION: AOA_2_8_0 0x426eb0
// ?SetKeyMgr@CPrivateChatWin@@UAE_NPAVCKeyMgr@@@Z
bool CPrivateChatWin::SetKeyMgr(CKeyMgr* pcKeyMgr)
{
    bool bRet = false;
    if (pcKeyMgr->m_bKeyDown && pcKeyMgr->m_byLastChar == 'k' && (pcKeyMgr->m_byModifiers & 6))
    {
        m_cBtns[ceBtnList].Toggle();
        bRet = true;
    }
    return bRet || CGfxWinBase::SetKeyMgr(pcKeyMgr);
}

// FUNCTION: AOA_2_8_0 0x426f10
// ?AddLine@CPrivateChatWin@@QAEXPAUSChatLine@@PBD@Z
void CPrivateChatWin::AddLine(SChatLine* psLine, const char* pcText)
{
    SGfxTableCell* psCell = m_cTable.AddRow(ceName, psLine->m_cName.Str(), psLine->m_dwFrom);
    psCell->m_cText = psLine->m_cName;
    psCell->m_sColor = psLine->m_sColor;
    int iRow = psCell->lRow;
    DWORD dwFlags = 0;
    if (psLine->m_dwFrom)
        dwFlags = ceRowName;
    if (!psLine->m_cMode.IsEmpty())
    {
        psCell = m_cTable.SetCell(ceType, iRow, psLine->m_cMode.Str(), psLine->m_dwMode);
        if (psLine->m_dwMode)
        {
            dwFlags |= ceRowType;
            psCell->m_sColor = g_cDispMgr.m_cInfos[psLine->m_dwMode].m_asColors[0].m_sColor;
        }
        else
            psCell->m_sColor = psLine->m_sColor;
    }
    psCell = m_cTable.SetCell(ceMessage, iRow, pcText, 0);
    psCell->m_sColor = psLine->m_sColor;
    if (dwFlags)
        m_cTable.SetRowData(iRow, dwFlags);
}

// FUNCTION: AOA_2_8_0 0x426fe0
// ?OnLine@CPrivateChatWin@@UAEXKPAVCStr@@@Z
void CPrivateChatWin::OnLine(unsigned long dwTag, CStr* pcText)
{
    if (dwTag == m_cEdit.GetTag())
    {
        SGfxTableCell* psCell = m_cTable.AddRow(ceMessage, pcText->Str(), 0);
        m_cTable.SetCell(ceName, psCell->lRow, "-", 0);
        if (m_pcNotify && m_cBtns[ceBtnSend].m_bDown)
            m_pcNotify->OnSend(&m_cTarget, pcText);
        if (!m_bKeepFocus)
            Unfocus(false);
    }
}

// FUNCTION: AOA_2_8_0 0x427070
// ?SetKeepFocus@CPrivateChatWin@@QAEX_N@Z
void CPrivateChatWin::SetKeepFocus(bool bKeep)
{
    m_bKeepFocus = bKeep;
    if (m_bFocused && !bKeep)
        Unfocus(true);
}

// FUNCTION: AOA_2_8_0 0x427090
// ?Unfocus@CPrivateChatWin@@UAEX_N@Z
void CPrivateChatWin::Unfocus(bool bChildOnly)
{
    CGfxWinBase::Unfocus(false);
    if (!m_cBtns[ceBtnList].m_bDown)
        Hide();
    if (m_pcNotify)
        m_pcNotify->OnFocus(this, false);
}

// FUNCTION: AOA_2_8_0 0x4270d0
// ?SetSurface@CPrivateChatWin@@UAEXK@Z
void CPrivateChatWin::SetSurface(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::SetSurface(dwArg);
    pcSurface->PackColor(&m_sGroundColor);
    m_cTitleFont.SetSurface(pcSurface);
    SetText(m_cText.Str());
}

// FUNCTION: AOA_2_8_0 0x4271b0
// ?SetGfxEngine@CPrivateChatWin@@UAEXPAX@Z
void CPrivateChatWin::SetGfxEngine(void* pcGfxEngine)
{
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
    m_pcImgFrame = pcImageMgr->GetSurface(pcImageMgr->LoadPicture("GroupComm.tga", 0, 1, 0), NULL);
#line 331
    AOA_ASSERT(m_pcImgFrame);
    m_pcImgFrame->SetTransparencyColor(0, 0, -1);
    SetSize(m_pcImgFrame->m_dwSurfWidth + 7, m_pcImgFrame->m_dwSurfHeight, true);

    m_rcGround.SetOrigin(2, 7);
    m_rcGround.SetSize(131, 60);
    m_rcTable.SetOrigin(4, 12);
    m_rcTable.SetSize(127, 54);
    m_rcTitle.SetOrigin(14, 2);
    m_rcTitle.SetSize(58, 8);
    m_iTitleWidth = m_rcTitle.GetWidth();
    m_rcBar.SetOrigin(75, 12);
    m_rcBar.SetSize(8, 51);
    m_rcBarPlace.SetOrigin(133, 15);
    m_rcBarPlace.SetSize(8, 51);
    m_rcSlider = m_rcBarPlace;
    m_rcSlider.Inflate(-2, -3);
    m_rcSlider.Offset(-1, 0);
    m_cTable.SetRect(&m_rcTable);

    SRect rc;
    rc.SetOrigin(8, 70);
    rc.SetSize(118, 10);
    m_cEdit.SetRect(&rc);
    m_cEdit.Show();
    m_cEdit.SetBackColor(SGfxColor(0x1a, 0x23, 0x38));

    m_rcTopLeft.SetOrigin(0, 0);
    m_rcTopLeft.SetSize(82, 12);
    m_rcTopRight.SetOrigin(m_rcTopLeft.right + 1, 0);
    m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(), 12);
    m_rcBottomLeft.SetOrigin(0, m_pcImgFrame->GetSurfHeight() - 18);
    m_rcBottomLeft.SetSize(82, 18);
    m_rcBottomRight.SetOrigin(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
    m_rcBottomRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(), 18);

    SRect rcUp;
    rcUp.SetOrigin(86, 5);
    rcUp.SetSize(14, 11);
    for (unsigned int i = 0; i < m_cBtns.GetCount(); i++)
    {
        m_cBtns[i].SetRect(&rcUp);
        SRect rcImage = rcUp;
        m_cBtns[i].SetUpImage((CGfxWinSurface*)m_pcImgFrame, &rcUp);
        rcImage.Offset(0, rcUp.GetHeight());
        m_cBtns[i].SetHoverImage((CGfxWinSurface*)m_pcImgFrame, &rcImage);
        rcImage.Offset(0, rcUp.GetHeight());
        m_cBtns[i].SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rcImage);
        m_cBtns[i].Show();
        rcUp.Offset(16, 0);
    }
    if (m_cBtns[ceBtnList].m_bDown)
        m_cTable.Show();
    m_bReady = true;
    UpdateMinSize();
    CreateSurface();
    SetSize(m_rcWin.GetRange() + 111, 0, true);
}

// FUNCTION: AOA_2_8_0 0x4276a0
// ?UpdateMinSize@CPrivateChatWin@@QAEXXZ
void CPrivateChatWin::UpdateMinSize()
{
    if (!m_pcImgFrame)
        return;
    m_iColsWidth = 0;
    for (unsigned int i = 0; i < m_cTable.m_cCols.GetCount(); i++)
    {
        SGfxTableCol* psColumn = m_cTable.GetColumn(i);
        if (!psColumn->m_bHidden && i != ceMessage)
            m_iColsWidth += psColumn->m_iWidth;
    }
    int iWidth = m_rcWin.GetRange() - m_cTable.m_rcClient.GetRange() + m_iColsWidth;
    if (iWidth < (int)m_pcImgFrame->m_dwSurfWidth)
        iWidth = m_pcImgFrame->m_dwSurfWidth;
    int iExtra = GetTitleExtra();
    if (iExtra > 0 && iWidth < (int)m_pcImgFrame->m_dwSurfWidth + iExtra)
        iWidth += iExtra;
    int iHeight = 31;
    if (m_cBtns[ceBtnList].m_bDown && m_pcImgFrame)
        iHeight = m_pcImgFrame->m_dwSurfHeight + 20;
    SetMinSize(iWidth, iHeight);
}

// FUNCTION: AOA_2_8_0 0x427780
// ?SetSize@CPrivateChatWin@@UAE_NHH_N@Z
bool CPrivateChatWin::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    int iOldWidth = m_rcWin.GetWidth();
    int iOldHeight = m_rcWin.GetHeight();
    if (!CGfxWinBase::SetSize(iWidth, iHeight, bRedraw))
        return false;
    int iX = m_rcWin.GetWidth() - iOldWidth;
    int iY = m_rcWin.GetHeight() - iOldHeight;
    if (m_bReady && (iX || iY))
    {
        m_rcGround.right += iX;
        m_rcGround.bottom += iY;
        m_rcTable.right += iX;
        m_rcTable.bottom += iY;
        m_rcBarPlace.Offset(iX, 0);
        m_rcBarPlace.bottom += iY;
        m_rcSlider.Offset(iX, 0);
        m_rcSlider.bottom += iY;
        m_cEdit.MoveTo(0, iY, true);
        m_cEdit.SetSize(m_cEdit.m_rcWin.GetWidth() + iX, m_cEdit.m_rcWin.GetHeight(), true);
        m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
        m_cTable.m_cSlider.SetRect(&m_rcSlider);
        m_cTable.SetColumnWidth(ceMessage, m_cTable.m_rcClient.GetWidth() - m_iColsWidth);
        for (unsigned int i = 0; i < m_cBtns.GetCount(); i++)
            m_cBtns[i].MoveTo(iX, 0, true);
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x427970
// ?ScrollUp@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::ScrollUp()
{
    m_cTable.ScrollUp();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x4279a0
// ?ScrollDown@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::ScrollDown()
{
    m_cTable.ScrollDown();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x4279d0
// ?ScrollToTop@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::ScrollToTop()
{
    m_cTable.ScrollToTop();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x427a00
// ?ScrollToEnd@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::ScrollToEnd()
{
    m_cTable.ScrollToEnd();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x427a30
// ?Focus@CPrivateChatWin@@UAEXXZ
void CPrivateChatWin::Focus()
{
    CGfxWinBase::Focus();
    m_cEdit.Focus();
    if (m_pcNotify)
        m_pcNotify->OnFocus(this, true);
}

// Near miss: the scroll bar frame at the end, two registers and the order of one sum.
// FUNCTION: AOA_2_8_0 0x427a60
// ?DrawBackground@CPrivateChatWin@@UAE_NXZ
bool CPrivateChatWin::DrawBackground()
{
    CDxSurface* pcSurface = m_pcSurface;
    pcSurface->FillArea(0);
    if (m_bFocused)
    {
        m_cTitleFont.SetColor(0xff, 0, 0);
        m_cTable.SetBackColor(m_sGroundColor.m_sColor);
        pcSurface->BlendRect(&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
        pcSurface->DrawHLine(m_rcGround.left + 3, 5, m_rcGround.GetRange() - 2, m_sGroundColor.m_dwPacked);
        pcSurface->DrawHLine(m_rcGround.left + 3, 6, m_rcGround.GetRange() - 2, m_sGroundColor.m_dwPacked);
    }
    else
    {
        m_cTable.ClearBackColor();
        m_cTitleFont.SetColor(0x98, 0x8c, 0x61);
    }

    int iBottom = -m_rcBottomLeft.GetHeight() + m_rcWin.GetHeight();
    DrawPart(pcSurface, 0, 0, m_rcTopLeft);
    DrawPart(pcSurface, 0, iBottom, m_rcBottomLeft);
    int iRight = m_rcWin.GetWidth() - m_rcTopRight.GetWidth() - 7;
    DrawPart(pcSurface, iRight, 0, m_rcTopRight);
    DrawPart(pcSurface, iRight, iBottom, m_rcBottomRight);

    // the edges between the corners go on with the last pixels of the corners
    int i;
    int iLen = iRight - m_rcTopLeft.right - 1;
    int iPos = m_rcTopLeft.right + 1;
    for (i = 2; i < 7; i++)
        pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));

    // a long title moves the end of its frame
    int iExtra = m_rcTitle.GetWidth() - m_iTitleWidth;
    if (iExtra > 0)
    {
        SRect rc;
        rc.top = m_rcTopLeft.top;
        rc.bottom = m_rcTopLeft.bottom;
        rc.left = m_rcTitle.left + 5;
        rc.right = rc.left + m_iTitleWidth;
        POINT pt;
        SetPoint(pt, rc.left + iExtra, rc.top);
        m_pcImgFrame->Blit(pcSurface, &pt, &rc);
        int iTitleLen = pt.x - rc.left;
        for (i = rc.top; i <= rc.bottom; i++)
            pcSurface->DrawHLine(rc.left, i, iTitleLen, pcSurface->GetPixel(rc.left - 1, i));
    }

    DWORD dwColor;
    {
        int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
        for (i = iBottom; i < iEnd; i++)
        {
            dwColor = pcSurface->GetPixel(iPos - 1, i);
            if (dwColor)
                pcSurface->DrawHLine(iPos, i, iLen, dwColor);
        }
    }
    iLen = iBottom - m_rcTopLeft.bottom - 1;
    iPos = m_rcTopLeft.bottom + 1;
    for (i = 0; i < 3; i++)
    {
        dwColor = pcSurface->GetPixel(i, iPos - 1);
        if (dwColor)
            pcSurface->DrawVLine(i, iPos, iLen, dwColor);
    }
    {
        iPos = m_rcTopRight.bottom + 1;
        iLen = iBottom - iPos;
        int iEnd = m_rcFrame.right - 7;
        for (i = iEnd - 3; i <= iEnd; i++)
            pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
    }

    if (m_cBtns[ceBtnList].m_bDown)
    {
        // the frame of the scroll bar: its two ends, and the last pixels of the
        // upper one between them
        SRect& rcPlace = m_rcBarPlace;
        POINT pt;
        SetPoint(pt, m_rcBarPlace.left, m_rcBarPlace.top);
        SRect rc = m_rcBar;
        rc.bottom = rc.top + 5;
        m_pcImgFrame->Blit(pcSurface, &pt, &rc);
        rc.Offset(0, m_rcBar.GetHeight() - rc.GetHeight());
        pt.y = m_rcBarPlace.bottom - rc.GetHeight();
        m_pcImgFrame->Blit(pcSurface, &pt, &rc);
        iPos = m_rcBarPlace.top;
        iPos += rc.GetHeight();
        iLen = rcPlace.GetHeight() - (rc.GetHeight() << 1);
        int iEnd = m_rcFrame.right;
        for (i = iEnd - 9; i <= iEnd; i++)
            pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
    }

    HDC hDC = m_pcSurface->GetDC();
    SetBkMode(hDC, TRANSPARENT);
    CGdiText cText;
    cText.m_hDC = hDC;
    cText.SetFont(&m_cTitleFont);
    TextOut(hDC, m_rcTitle.left, m_rcTitle.top - 1, m_cText.Str(), m_cText.GetLength());
    m_pcSurface->ReleaseDC(hDC);
    return true;
}

// FUNCTION: AOA_2_8_0 0x428120
// ?OnPress@CPrivateChatWin@@UAEXK@Z
void CPrivateChatWin::OnPress(unsigned long dwTag)
{
    if (dwTag == m_cBtns[ceBtnList].GetTag())
    {
        UpdateMinSize();
        m_cTable.Show();
        m_cTable.m_cSlider.Show();
        Invalidate();
    }
    else if (dwTag == m_cBtns[ceBtnClose].GetTag())
        Hide();
}

// FUNCTION: AOA_2_8_0 0x428190
// ?OnRelease@CPrivateChatWin@@UAEXK@Z
void CPrivateChatWin::OnRelease(unsigned long dwTag)
{
    if (dwTag == m_cBtns[ceBtnList].GetTag())
    {
        UpdateMinSize();
        m_cTable.Hide();
        SetSize(m_rcWin.GetWidth(), 0, true);
        m_cTable.m_cSlider.Hide();
        Invalidate();
    }
}

// FUNCTION: AOA_2_8_0 0x4281f0
// ?OnClick@CPrivateChatWin@@UAEXKHHPAVCGameWndMgr@@@Z
void CPrivateChatWin::OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse)
{
    if (dwTag == m_cTable.GetTag() && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) && pcMouse->m_sLeft.m_bPressed)
    {
        DWORD dwFlags = m_cTable.GetRowData(iRow);
        CTargetFilter cTarget;
        CStr cName;
        if (iColumn == ceName)
        {
            if ((dwFlags & ceRowName) != 0)
            {
                SGfxTableCell* psItem = m_cTable.CellAt(ceName, iRow);
#line 687
                AOA_ASSERT(psItem);
                DWORD dwId = psItem->m_dwData;
                cTarget.AddPlayerId(dwId);
                CStr& rcText = psItem->m_cText;
                cName = rcText;
            }
        }
        else if (iColumn == ceType)
        {
            if ((dwFlags & ceRowType) != 0)
            {
                SGfxTableCell* psItem = m_cTable.CellAt(ceType, iRow);
                DWORD dwMode = psItem->m_dwData;
                if (dwMode != 0)
                {
                    cTarget.AddDisp(dwMode);
                    cName.Format("Disp-%c", g_cDispMgr.m_cInfos[dwMode].m_acKey[0]);
                }
            }
        }
        if (cTarget.m_dwFlags != 0)
            if (strcmp(cName.Str(), m_cText.Str()) != 0)
            {
                CGfxChatWin* pcGenChatWin = (CGfxChatWin*)m_pcWinMgr->Find("Chat Window");
#line 708
                AOA_ASSERT(pcGenChatWin);
                const char* pcName = cName.GetBuffer();
                CPrivateChatWin* pcWin = pcGenChatWin->OpenPrivate(pcName, 0, &cTarget);
                pcWin->Focus();
                pcWin->Place(pcMouse);
            }
    }
}
