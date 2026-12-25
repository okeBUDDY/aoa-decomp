// AoAClientCode\AoA_UsrLstWin.cpp: the in-game list of the players.
// Placeholder names except where the header says otherwise.
#include "StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "AoA_UsrLstWin.hpp"
#include "AoAGfxChatWin.hpp"
#include "AoAGame.h"
#include "../AoAIncludeCode/AoA_DispMgr.hpp"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../GfxCode/GameWndMgr.hpp"

// Near miss: register order around the column setup.
// FUNCTION: 0x41eb10 ??0CUserListWin@@QAE@XZ
CUserListWin::CUserListWin()
{
    m_pcImgFrame = NULL;
    m_uRow = 0;
    m_dwUnk978 = 0;
    m_bDetails = false;
    m_bReady = false;
    m_uMinWidth = 0;
    m_uMinHeight = 0;
    m_iColsWidth = 50;
    ClearBackColor();
    SetFont(CStr("Verdana"), 8, 5);
    m_sGroundColor.m_sColor.SetRGB(0x18, 0x1b, 0x26);
    AddChild(&m_cTable, false);
    m_cTable.SetText("UserListTable");
    m_cTable.ClearBackColor();
    m_cTable.SetHeaderShown(true);
    m_cTable.SetPadding(2, 0);
    m_cTable.Show();
    m_cTable.SetNotify(this);
    AddChild(&m_cTable.m_cSlider, false);
    m_cTable.m_cSlider.SetUpSize(5);
    m_cTable.m_cSlider.SetDownSize(5);
    m_cTable.m_cSlider.SetVisibleParts(true, true, true);
    m_cTable.m_cSlider.SetHasHover(true, true, true);

    m_cBtns.SetSize(ceNumBtns);
    for (unsigned int i = 0; i < m_cBtns.GetCount(); i++)
    {
        AddChild(&m_cBtns[i], false);
        m_cBtns[i].AddListener(this, NULL);
        m_cBtns[i].SetMode(false, true);
        m_cBtns[i].Press();
    }

    SGfxTableCol* psColumn = m_cTable.AddColumn(CStr("Name"), GetFont()->m_iWidth * 15);
    psColumn->m_bHover = true;
    psColumn = m_cTable.AddColumn(CStr("Rating"), GetFont()->m_iWidth * 9);
    psColumn->m_iAlign = TABLE_ALIGN_CENTER;
    m_cBtns[ceBtnScore].SetTag(psColumn->lColumn);
    psColumn = m_cTable.AddColumn(CStr("Win/Loss"), GetFont()->m_iWidth * 11);
    psColumn->m_iAlign = TABLE_ALIGN_CENTER;
    m_cBtns[ceBtnScore].SetTag(psColumn->lColumn);
    psColumn = m_cTable.AddColumn(CStr("Disp"), GetFont()->m_iWidth * 6);
    psColumn->m_iAlign = TABLE_ALIGN_CENTER;
    psColumn->m_bHover = true;
    psColumn = m_cTable.AddColumn(CStr("Team"), GetFont()->m_iWidth * 8);
    psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
    psColumn->m_bHover = true;
    psColumn = m_cTable.AddColumn(CStr("Shield"), GetFont()->m_iWidth * 8);
    psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
    psColumn->m_bHidden = true;
    psColumn = m_cTable.AddColumn(CStr("Ping"), GetFont()->m_iWidth * 7);
    psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
    psColumn->m_iIndent = 4;
    m_cBtns[ceBtnPing].SetTag(psColumn->lColumn);
    psColumn = m_cTable.AddColumn(CStr("FPS"), GetFont()->m_iWidth * 5);
    psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
    psColumn->m_iIndent = 1;
    psColumn->m_bHidden = true;
    psColumn = m_cTable.AddColumn(CStr("Ship"), GetFont()->m_iWidth * 14);
    m_cBtns[ceBtnShip].SetTag(psColumn->lColumn);
}

// FUNCTION: 0x41f140 ??_GCUserListWin@@UAEPAXI@Z
// FUNCTION: 0x41f160 ??1CUserListWin@@UAE@XZ

// FUNCTION: 0x41f2b0 ?Unknown33@CUserListWin@@UAEXK@Z
void CUserListWin::Unknown33(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::Unknown33(dwArg);
    pcSurface->PackColor(&m_sGroundColor);
}

// Near miss: CStr::Reserve is expanded here and a call in the original; about ten inline calls are missing after it.
// With them only the address of the disposition record in SetCell(ceDisposition, ..) differs (60 bytes).
// FUNCTION: 0x41f370 ?AddPlayer@CUserListWin@@QAEXPAVCGameSelf@@@Z
void CUserListWin::AddPlayer(CGameSelf* pcPlayer)
{
#line 154
    AOA_ASSERT(pcPlayer);
    if (pcPlayer->m_dwNetId == g_pGame->GetSelf()->m_dwNetId)
        ShowDetails(pcPlayer);
    m_cPlayers.AddItem(pcPlayer, pcPlayer->GetNetId(), false);
    m_cTable.SetCell(ceName, m_uRow, pcPlayer->m_szName, pcPlayer->GetNetId());
    m_cTable.SetRowData(m_uRow, pcPlayer->GetNetId());

    CStr cText((unsigned int)32);
    if (pcPlayer->m_pPlayer)
        cText.Format("%.3f", pcPlayer->m_pPlayer->m_fRating * 10.0f);
    else
        cText.Format("n/a");
    m_cTable.SetCell(ceRating, m_uRow, cText.m_pcStr, 0);
    if (pcPlayer->m_pPlayer)
        cText.Format("%d/%d", pcPlayer->m_pPlayer->m_iKills, pcPlayer->m_pPlayer->m_iDeaths);
    else
        cText.Format("n/a");
    m_cTable.SetCell(ceWinLoss, m_uRow, cText.m_pcStr, 0);

    int iMode = pcPlayer->m_iWindowMode;
    SGfxTableCell* psCell = m_cTable.SetCell(ceDisposition, m_uRow, g_cDispMgr.m_cInfos[iMode].m_acKey, iMode);
    psCell->m_sColor = g_cDispMgr.m_cInfos[iMode].m_asColors[0].m_sColor;
    m_cTable.SetCell(ceShip, m_uRow, pcPlayer->m_cUnk2b0.Str(), 0);
    if (pcPlayer->m_pTeam)
    {
        cText.Format("%s", pcPlayer->m_pTeam->m_szName);
        m_cTable.SetCell(ceTeam, m_uRow, cText.m_pcStr, pcPlayer->m_pTeam->m_dwTag);
    }
    else
    {
        cText.Format(" ");
        m_cTable.SetCell(ceTeam, m_uRow, cText.m_pcStr, 0);
    }
    cText.Format("%d", pcPlayer->m_dwPing);
    m_cTable.SetCell(cePing, m_uRow, cText.m_pcStr, 0);
    if (m_bDetails)
    {
        cText.Format("%d", pcPlayer->GetShields());
        m_cTable.SetCell(ceShield, m_uRow, cText.m_pcStr, 0);
        cText.Format("%d", pcPlayer->m_dwFps);
        m_cTable.SetCell(ceFps, m_uRow, cText.m_pcStr, 0);
    }
    m_uRow++;
}

// FUNCTION: 0x41f670 ?ShowDetails@CUserListWin@@QAEXPAVCGameSelf@@@Z
void CUserListWin::ShowDetails(CGameSelf* pcSelf)
{
    if (!pcSelf->m_pPlayer)
        return;
    if (pcSelf->m_pPlayer->m_dwUnk97 == 3 || pcSelf->m_pPlayer->m_dwUnk97 == 4)
    {
        if (!m_bDetails)
        {
            m_cTable.ShowColumn(CStr("Shield"));
            m_cTable.ShowColumn(CStr("FPS"));
            m_bDetails = true;
            AdjustWindowSize();
        }
    }
    else if (m_bDetails)
    {
        m_cTable.HideColumn(CStr("Shield"));
        m_cTable.HideColumn(CStr("FPS"));
        m_bDetails = false;
        AdjustWindowSize();
    }
}

// FUNCTION: 0x41f860 ?UpdateMinSize@CUserListWin@@QAEXXZ
void CUserListWin::UpdateMinSize()
{
    if (!m_pcImgFrame)
        return;
    const int iMargins = 65;
    m_iColsWidth = 0;
    for (unsigned int i = 0; i < m_cTable.m_cCols.GetCount(); i++)
    {
        SGfxTableCol* psColumn = m_cTable.GetColumn(i);
        if (!psColumn->m_bHidden && i != ceName)
            m_iColsWidth += psColumn->m_iWidth;
    }
    int iWidth = m_rcWin.GetRange() + m_iColsWidth - m_cTable.m_rcClient.GetRange() + iMargins;
    if (iWidth < (int)m_pcImgFrame->m_dwSurfWidth)
        iWidth = m_pcImgFrame->m_dwSurfWidth;
    m_uMinWidth = iWidth;
    m_uMinHeight = m_pcImgFrame->m_dwSurfHeight;
}

// FUNCTION: 0x41f910 ?SetSize@CUserListWin@@UAE_NHH_N@Z
bool CUserListWin::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    int iOldWidth = m_rcWin.GetWidth();
    int iOldHeight = m_rcWin.GetHeight();
    if (iWidth < m_uMinWidth)
        iWidth = m_uMinWidth;
    if (iHeight < m_uMinHeight)
        iHeight = m_uMinHeight;
    if (!CGfxWinBase::SetSize(iWidth, iHeight, bRedraw))
        return false;
    if (m_bReady)
    {
        int iX = m_rcWin.GetWidth() - iOldWidth;
        int iY = m_rcWin.GetHeight() - iOldHeight;
        m_rcGround.right += iX;
        m_rcGround.bottom += iY;
        m_rcTable.right += iX;
        m_rcTable.bottom += iY;
        m_rcScroll.Offset(iX, 0);
        m_rcScroll.bottom += iY;
        m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
        m_cTable.m_cSlider.SetRect((RECT*)&m_rcScroll);
        m_cTable.SetColumnWidth(ceName, m_cTable.m_rcClient.GetWidth() - m_iColsWidth);
    }
    return true;
}

// FUNCTION: 0x41fa60 ?Unknown28@CUserListWin@@UAEXXZ
void CUserListWin::Unknown28()
{
    m_cTable.Unknown28();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: 0x41fa90 ?Unknown29@CUserListWin@@UAEXXZ
void CUserListWin::Unknown29()
{
    m_cTable.Unknown29();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

// FUNCTION: 0x41fac0 ?Unknown30@CUserListWin@@UAEXXZ
void CUserListWin::Unknown30()
{
    m_cTable.Unknown30();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: 0x41faf0 ?Unknown31@CUserListWin@@UAEXXZ
void CUserListWin::Unknown31()
{
    m_cTable.Unknown31();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

// FUNCTION: 0x41fb20 ?SetGfxEngine@CUserListWin@@UAEXPAX@Z
void CUserListWin::SetGfxEngine(void* pcGfxEngine)
{
    const int iLeftWidth = 105;
    const int iBottomHeight = 7;
    const int iBtnSize = 16;
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
    m_pcImgFrame = pcImageMgr->GetSurface(pcImageMgr->LoadPicture("UserList.tga", 0, 1, 0), NULL);
#line 371
    AOA_ASSERT(m_pcImgFrame);
    m_pcImgFrame->SetTransparencyColor(0, 0, -1);
    SetSize(m_pcImgFrame->m_dwSurfWidth, m_pcImgFrame->m_dwSurfHeight, true);
    UpdateMinSize();

    m_rcGround.SetPos(13, 6);
    m_rcGround.SetSize(99, 87);
    m_rcTable.SetPos(16, 12);
    m_rcTable.SetSize(94, 79);
    m_rcScroll.SetPos(112, 18);
    m_rcScroll.SetSize(5, 74);
    m_rcSide.SetPos(0, 12);
    m_rcSide.SetSize(16, 60);
    m_cTable.SetRect((RECT*)&m_rcTable);

    m_rcTopLeft.SetPos(0, 0);
    m_rcTopLeft.SetSize(iLeftWidth, 12);
    m_rcTopRight.SetPos(m_rcTopLeft.right + 1, 0);
    m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(), 21);
    m_rcBottomLeft.SetPos(0, m_pcImgFrame->GetSurfHeight() - iBottomHeight);
    m_rcBottomLeft.SetSize(iLeftWidth, iBottomHeight);
    m_rcBottomRight.SetPos(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
    m_rcBottomRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(), iBottomHeight);

    SRect rc;
    rc.SetOrigin(0, 18);
    rc.SetSize(iBtnSize, iBtnSize);
    SRect rcDown;
    for (unsigned int i = 0; i < m_cBtns.GetCount(); i++)
    {
        m_cBtns[i].SetRect((RECT*)&rc);
        rcDown = rc;
        m_cBtns[i].SetUpImage((CGfxWinPart*)m_pcImgFrame, &rc);
        rcDown.Offset(rc.GetWidth(), 0);
        m_cBtns[i].SetDownImage((CGfxWinPart*)m_pcImgFrame, &rcDown);
        m_cBtns[i].Show();
        rc.Offset(0, rc.GetHeight());
        SetColumnVisible(m_cBtns[i].m_dwTag, m_cBtns[i].m_bDown);
    }
    m_bReady = true;
    AdjustWindowSize();
}

// FUNCTION: 0x41ff40 ?Unknown4@CUserListWin@@UAE_NXZ
bool CUserListWin::Unknown4()
{
    CDxSurface* pcSurface = m_pcSurface;
    pcSurface->FillArea(0);
    if (m_bFocused)
    {
        m_cTable.SetBackColor(m_sGroundColor.m_sColor);
        pcSurface->BlendRect((RECT*)&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
        pcSurface->DrawHLine(m_rcGround.left + 3, 4, m_rcGround.GetRange() - 2, m_sGroundColor.m_dwPacked);
        pcSurface->DrawHLine(m_rcGround.left + 3, 5, m_rcGround.GetRange() - 2, m_sGroundColor.m_dwPacked);
    }
    else
        m_cTable.ClearBackColor();

    int iBottom = -m_rcBottomLeft.GetHeight() + m_rcWin.GetHeight();
    DrawPart(pcSurface, 0, 0, m_rcTopLeft);
    DrawPart(pcSurface, 0, iBottom, m_rcBottomLeft);
    int iRight = m_rcWin.GetWidth() - m_rcTopRight.GetWidth();
    DrawPart(pcSurface, iRight, 0, m_rcTopRight);
    DrawPart(pcSurface, iRight, iBottom, m_rcBottomRight);
    if (m_bFocused)
    {
        SRect rcTitle;
        rcTitle.SetOrigin(17, 72);
        rcTitle.SetHeight(12);
        rcTitle.SetWidth(85);
        DrawPart(pcSurface, 17, 0, rcTitle);
    }

    // the edges between the corners go on with the last pixels of the corners
    int i;
    int iPos, iLen;
    iLen = iRight - m_rcTopLeft.right - 1;
    iPos = m_rcTopLeft.right + 1;
    for (i = 2; i < 5; i++)
        pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
    {
        int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
        for (i = iBottom; i < iEnd; i++)
            pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
    }
    iLen = iBottom - m_rcTopLeft.bottom - 1;
    iPos = m_rcTopLeft.bottom + 1;
    for (i = 11; i < 16; i++)
        pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
    {
        iPos = m_rcTopRight.bottom + 1;
        iLen = iBottom - iPos;
        int iEnd = m_rcWin.GetWidth();
        for (i = iEnd - 9; i < iEnd; i++)
            pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
    }
    DrawPart(pcSurface, m_rcSide.left, m_rcSide.top, m_rcSide);
    return true;
}

// FUNCTION: 0x420260 ?OnPress@CUserListWin@@UAEXK@Z
void CUserListWin::OnPress(unsigned long dwTag)
{
    ShowColumn(dwTag);
}

// FUNCTION: 0x4202c0 ?OnRelease@CUserListWin@@UAEXK@Z
void CUserListWin::OnRelease(unsigned long dwTag)
{
    HideColumn(dwTag);
}

// FUNCTION: 0x420320 ?OnClick@CUserListWin@@UAEXKHHPAVCGameWndMgr@@@Z
void CUserListWin::OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse)
{
    if (dwTag == m_cTable.GetTag() && pcMouse->IsHeld(MOUSE_HELD_DOUBLE) && pcMouse->m_sLeft.m_bPressed)
    {
        CGfxChatWin* pcChatWin = (CGfxChatWin*)m_pcMgr->Find("Chat Window");
#line 502
        AOA_ASSERT(pcChatWin);
        SGfxTableCell* psCell = m_cTable.CellAt(iColumn, iRow);
        CPrivateChatWin* pcWin;
        if (iColumn == ceName)
        {
            pcWin = pcChatWin->OpenPrivate(psCell->m_cText.Str(), 0, NULL);
            pcWin->m_cTarget.AddUnk4c(psCell->m_dwData);
        }
        else if (iColumn == ceDisposition)
        {
            CStr cName;
            DWORD dwMode = psCell->m_dwData;
            cName.Format("Disp-%c", g_cDispMgr.m_cInfos[dwMode].m_acKey[0]);
            pcWin = pcChatWin->OpenPrivate(cName.m_pcStr, 0, NULL);
            pcWin->m_cTarget.AddUnk38(dwMode);
        }
        else if (iColumn == ceTeam)
        {
            CStr cName;
            cName.Format("Team %s", psCell->m_cText.Str());
            pcWin = pcChatWin->OpenPrivate(cName.m_pcStr, 0, NULL);
            pcWin->m_cTarget.AddId(psCell->m_dwData);
        }
        else
            return;
        if (pcWin)
        {
            pcWin->Focus();
            if (pcWin->m_rcWin.left == 0 && pcWin->m_rcWin.top == 0)
                pcWin->SetScreenPos(pcMouse->GetX(), pcMouse->GetY(), true);
        }
    }
}

// FUNCTION: 0x420520 ?Add@?$CPtrDataList@VCGameSelf@@@@QAEPAV?$CPtrDNode@VCGameSelf@@@@PAVCGameSelf@@ABK_N@Z
// FUNCTION: 0x420700 ??_G?$CPtrDNode@VCGameSelf@@@@UAEPAXI@Z
// FUNCTION: 0x420830 ?FindCellNode@CGfxWinTable@@QAEPAV?$CLinkIDNode@USGfxTableCell@@I@@II@Z
