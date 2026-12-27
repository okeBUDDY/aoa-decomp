// AoAClientCode\AoA_GameInfoDisp.cpp: the window with the text pages about the
// game. Placeholder names except where the header says otherwise.
#include <memory.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Point.hpp"
#include <ctype.h>
#include "AoA_GameInfoDisp.hpp"
#include "WinTypes.hpp"
#include "Dx7Api.hpp"
#include "DataFile.hpp"
#pragma hdrstop
#include "StrParser.hpp"
#include "Str.hpp"
#line 13 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_GameInfoDisp.cpp"

// FUNCTION: AOA_2_8_0 0x410b20
// ??0CGameInfoDisp@@QAE@XZ
CGameInfoDisp::CGameInfoDisp()
{
    m_pcImgFrame = NULL;
    m_bReady = false;
    SetExtent(m_sPicSize, 0, 0);
    m_iPage = -1;
    ClearBackColor();
    m_cPages.SetSize(ceNumPages);
    for (unsigned int i = 0; i < m_cPages.GetCount(); i++)
    {
        AddChild(&m_cPages[i], false);
        CGfxWinTable& rcPage = m_cPages[i];
        rcPage.HideHeader();
        SGfxTableCol* psColumn = rcPage.AddColumn(CStr("Text"), 100);
        psColumn->m_cFont.SetColor(0x70, 0x84, 0xc7);
        psColumn->m_cFont.Create(CStr("Verdana"), 9, 6);
        psColumn->m_bEditable = false;
        rcPage.ClearBackColor();
        rcPage.SetBackColor(SGfxColor(10, 10, 10));
        rcPage.SetPadding(2, 0);
        rcPage.SetRowGap(1);
        rcPage.SetCanFocus(false);
        rcPage.Hide();
        AddChild(&rcPage.GetSlider(), false);
        rcPage.GetSlider().SetUpSize(5);
        rcPage.GetSlider().SetDownSize(5);
        rcPage.GetSlider().SetVisibleParts(true, true, true);
        rcPage.GetSlider().SetHasHover(true, true, true);
        rcPage.GetSlider().Hide();
    }
    m_cPageList.SetText("Category DropList");
    AddChild(&m_cPageList, false);
    m_cPageList.SetBackColor(SGfxColor(0x20, 0x29, 0x3d));
    m_cPageList.SetFont(CStr("Small Fonts"), 8, 0);
    m_cPageList.SetNotify(this);
    m_cPageList.SetHoverItems(true);
    m_cPageList.SetCloseOnLeave(true);
    m_cPageList.SetCloseOnPick(true);
    SetPage(cePageNotes);
}

// Compiler-generated and template functions of this file

// SYNTHETIC: AOA_2_8_0 0x410f20
// ??_GCGameInfoDisp@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x410f40
// ??1CGfxDropList@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x411040
// ??1CGameInfoDisp@@UAE@XZ
CGameInfoDisp::~CGameInfoDisp()
{
}

// both sides of the picture at once
static inline void GetSurfSize(CDxSurface* pcSurface, SIZE& rsSize)
{
    int iHeight = pcSurface->m_dwSurfHeight;
    int iWidth = pcSurface->m_dwSurfWidth;
    rsSize.cx = iWidth;
    rsSize.cy = iHeight;
}

// FUNCTION: AOA_2_8_0 0x411190
// ?SetGfxEngine@CGameInfoDisp@@UAEXPAX@Z
void CGameInfoDisp::SetGfxEngine(void* pcGfxEngine)
{
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
    m_pcImgFrame = pcImageMgr->GetSurface(pcImageMgr->LoadPicture("GInfoWin.tga", 0, 1, 0), NULL);
#line 79
    AOA_ASSERT(m_pcImgFrame);
    m_pcImgFrame->SetTransparencyColor(0, 0, -1);
    GetSurfSize(m_pcImgFrame, m_sPicSize);
    SetSize(m_pcImgFrame->m_dwSurfWidth, m_pcImgFrame->m_dwSurfHeight, true);

    m_rcGround.SetPos(3, 7);
    m_rcGround.SetSize(188, 48);
    m_rcPage.SetPos(5, 22);
    m_rcPage.SetSize(184, 31);
    m_rcScroll.SetPos(193, 19);
    m_rcScroll.SetSize(5, 35);
    m_rcList.SetPos(117, 6);
    m_rcList.SetSize(69, 10);
    m_rcListStart = m_rcList;
    for (unsigned int i = 0; i < m_cPages.GetCount(); i++)
        m_cPages[i].SetRect(&m_rcPage);

    m_rcTopLeft.SetPos(0, 0);
    m_rcTopLeft.SetSize(100, 22);
    m_rcTopRight.SetPos(m_rcTopLeft.right + 1, 0);
    m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(), 22);
    m_rcBottomLeft.SetPos(0, m_pcImgFrame->GetSurfHeight() - 6);
    m_rcBottomLeft.SetSize(100, 6);
    m_rcBottomRight.SetPos(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
    SRect& rrcCorner = m_rcBottomRight;
    rrcCorner.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(), 6);

    m_cPageList.SetRect(&m_rcList);
    m_cPageList.AddItem(cePageNotes, m_rcList.GetHeight(), "Notes");
    m_cPageList.AddItem(cePageTutorial, m_rcList.GetHeight(), "Tutorial");
    m_cPageList.AddItem(cePageContact, m_rcList.GetHeight(), "Contact Info");
    m_cPageList.AddItem(cePageBriefing, m_rcList.GetHeight(), "Briefing");
    m_bReady = true;
    SetSize(310, 400, true);
}

// FUNCTION: AOA_2_8_0 0x411550
// ?SetSize@CGameInfoDisp@@UAE_NHH_N@Z
bool CGameInfoDisp::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    int iOldWidth = m_rcWin.GetWidth();
    int iOldHeight = m_rcWin.GetHeight();
    if ((DWORD)iWidth < (DWORD)m_sPicSize.cx)
        iWidth = m_sPicSize.cx;
    if ((DWORD)iHeight < (DWORD)m_sPicSize.cy)
        iHeight = m_sPicSize.cy;
    if (!CGfxWinBase::SetSize(iWidth, iHeight, bRedraw))
        return false;
    if (m_bReady)
    {
        int iX = m_rcWin.GetWidth() - iOldWidth;
        int iY = m_rcWin.GetHeight() - iOldHeight;
        m_rcGround.right += iX;
        m_rcGround.bottom += iY;
        m_rcPage.right += iX;
        m_rcPage.bottom += iY;
        m_rcScroll.Offset(iX, 0);
        m_rcScroll.bottom += iY;
        m_rcList.Offset(iX, 0);
        m_cPageList.MoveTo(iX, 0, true);
        m_cPageList.m_rcOpen.SetAll(0, 0, m_rcList.right - m_rcList.left, m_rcList.bottom - m_rcList.top);
        for (unsigned int i = 0; i < m_cPages.GetCount(); i++)
        {
            CGfxWinTable& rcPage = m_cPages.GetList()[i];
            rcPage.SetSize(m_rcPage.GetWidth(), m_rcPage.GetHeight(), true);
            rcPage.SetColumnWidth(0, rcPage.m_rcClient.GetWidth());
            rcPage.m_cSlider.SetRect(&m_rcScroll);
        }
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x411730
// ?DrawBackground@CGameInfoDisp@@UAE_NXZ
bool CGameInfoDisp::DrawBackground()
{
    CDxSurface* pcSurface = m_pcSurface;
    pcSurface->FillArea(0);
    pcSurface->BlendRect(&m_rcGround, 0x101010);

    int iBottom = -m_rcBottomLeft.GetHeight() + m_rcWin.GetHeight();
    DrawPart(pcSurface, 0, 0, m_rcTopLeft);
    DrawPart(pcSurface, 0, iBottom, m_rcBottomLeft);
    int iRight = m_rcWin.GetWidth() - m_rcTopRight.GetWidth();
    DrawPart(pcSurface, iRight, 0, m_rcTopRight);
    DrawPart(pcSurface, iRight, iBottom, m_rcBottomRight);

    // the edges between the corners go on with the last pixels of the corners
    int i;
    int iPos, iLen;
    iLen = iRight - m_rcTopLeft.right - 1;
    iPos = m_rcTopLeft.right + 1;
    for (i = 3; i < 22; i++)
        pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
    {
        int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
        for (i = iBottom; i < iEnd; i++)
            pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
    }
    iLen = iBottom - m_rcTopLeft.bottom - 1;
    iPos = m_rcTopLeft.bottom + 1;
    for (i = 0; i < 3; i++)
        pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
    {
        iPos = m_rcTopLeft.bottom + 1;
        int iEnd = m_rcWin.GetWidth();
        for (i = iEnd - 9; i < iEnd; i++)
            pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
    }
    return true;
}

static inline void DrawTextAt(HDC hDC, int iX, int iY, const char* pcText, int iLen)
{
    TextOut(hDC, iX, iY, pcText, iLen);
}

// FUNCTION: AOA_2_8_0 0x411940
// ?ClearDirty@CGameInfoDisp@@UAE_NXZ
bool CGameInfoDisp::ClearDirty()
{
    if (m_bDirty)
    {
        CDxSurface* pcSurface = m_pcSurface;
        if (!m_cPageList.m_bVisible)
        {
            HDC hDC = pcSurface->GetDC();
            SetBkMode(hDC, TRANSPARENT);
            CGdiText cText;
            cText.m_hDC = hDC;
            CGdiFont* pcFont = GetFont();
            cText.m_pcDefFont = pcFont;
            cText.SetFont(GetFont());
            cText.SetColor(0xffff6d28);
            SDropItem* pcItem = m_cPageList.FindItem(m_iPage);
            DrawTextAt(hDC, m_cPageList.m_rcWin.left, m_cPageList.m_rcWin.top, pcItem->GetText().Str(), pcItem->GetText().GetLength());
            pcSurface->ReleaseDC(hDC);
        }
        m_bDirty = false;
    }
    return true;
}

void CGameInfoDisp::ScrollUp()
{
}

// FUNCTION: AOA_2_8_0 0x411bc0
// ?OnDown@CGameInfoDisp@@UAEXKPAUSDropItem@@@Z
void CGameInfoDisp::OnDown(unsigned long dwTag, SDropItem* pcItem)
{
    SetPage(pcItem->m_dwData);
}

// FUNCTION: AOA_2_8_0 0x411c50
// ?OnDrawHover@CGameInfoDisp@@UAEXKPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGameInfoDisp::OnDrawHover(unsigned long dwTag, SDropItem* pcItem, CGfxWinSurface* pcSurface)
{
    if (dwTag == m_cPageList.GetTag())
    {
        HDC hDC = pcSurface->GetDC();
        SetBkMode(hDC, TRANSPARENT);
        CGdiText cText;
        cText.m_hDC = hDC;
        cText.m_pcDefFont = GetFont();
        cText.SetFont(GetFont());
        cText.SetColor(0xffb99357);
        TextOut(hDC, pcItem->m_rc.left, pcItem->m_rc.top, pcItem->GetText().Str(), pcItem->GetText().GetLength());
        pcSurface->ReleaseDC(hDC);
    }
}

// FUNCTION: AOA_2_8_0 0x411ea0
// ?OnDrawDown@CGameInfoDisp@@UAEXKPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGameInfoDisp::OnDrawDown(unsigned long dwTag, SDropItem* pcItem, CGfxWinSurface* pcSurface)
{
    if (dwTag == m_cPageList.GetTag())
    {
        HDC hDC = pcSurface->GetDC();
        SetBkMode(hDC, TRANSPARENT);
        CGdiText cText;
        cText.m_hDC = hDC;
        cText.m_pcDefFont = GetFont();
        cText.SetFont(GetFont());
        cText.SetColor(0xff0000ff);
        TextOut(hDC, pcItem->m_rc.left, pcItem->m_rc.top, pcItem->GetText().Str(), pcItem->GetText().GetLength());
        pcSurface->ReleaseDC(hDC);
    }
}

// FUNCTION: AOA_2_8_0 0x4120f0
// ?OnDrawUp@CGameInfoDisp@@UAEXKPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CGameInfoDisp::OnDrawUp(unsigned long dwTag, SDropItem* pcItem, CGfxWinSurface* pcSurface)
{
    if (dwTag == m_cPageList.GetTag())
    {
        HDC hDC = pcSurface->GetDC();
        SetBkMode(hDC, TRANSPARENT);
        CGdiText cText;
        cText.m_hDC = hDC;
        cText.m_pcDefFont = GetFont();
        cText.SetFont(GetFont());
        cText.SetColor(0xff566d72);
        TextOut(hDC, pcItem->m_rc.left, pcItem->m_rc.top, pcItem->GetText().Str(), pcItem->GetText().GetLength());
        pcSurface->ReleaseDC(hDC);
    }
}

// These three are folded with 0x53b940.
void CGameInfoDisp::OnDrawState0(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
}

void CGameInfoDisp::OnDrawState2(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
}

void CGameInfoDisp::OnDrawState1(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
}

// FUNCTION: AOA_2_8_0 0x412340
// ?ShowTutorial@CGameInfoDisp@@QAEXXZ
void CGameInfoDisp::ShowTutorial()
{
    SetPage(cePageTutorial);
}

// FUNCTION: AOA_2_8_0 0x4123e0
// ?ShowPage@CGameInfoDisp@@QAEXH@Z
void CGameInfoDisp::ShowPage(int iPage)
{
    SetPage(iPage);
}

// FUNCTION: AOA_2_8_0 0x412480
// ?LoadContact@CGameInfoDisp@@QAEXPBD@Z
void CGameInfoDisp::LoadContact(const char* pcFile)
{
    LoadPage(pcFile, cePageContact);
}

// FUNCTION: AOA_2_8_0 0x412490
// ?LoadNotes@CGameInfoDisp@@QAEXPBD@Z
void CGameInfoDisp::LoadNotes(const char* pcFile)
{
    LoadPage(pcFile, cePageNotes);
}

// FUNCTION: AOA_2_8_0 0x4124a0
// ?LoadTutorial@CGameInfoDisp@@QAEXPBD@Z
void CGameInfoDisp::LoadTutorial(const char* pcFile)
{
    LoadPage(pcFile, cePageTutorial);
}

// FUNCTION: AOA_2_8_0 0x4124b0
// ?LoadPage@CGameInfoDisp@@QAEXPBDH@Z
void CGameInfoDisp::LoadPage(const char* pcFile, int iPage)
{
    m_cPages[iPage].RemoveRows();
    CStr cText(128);
    CDataFile cFile(pcFile, 9);
    if (!cFile.m_bLoaded)
    {
        cText.Format("File not found [%s]", pcFile);
        m_cPages[iPage].SetCell(0, 0, cText, 0);
        return;
    }
    CStrParser cParser;
    cParser.SetSeparators("\n");
    cParser.SetText(cFile.m_cData.GetBuffer());
    for (unsigned int i = 0; i < cParser.GetWordCount(); i++)
        m_cPages[iPage].SetCell(0, i, cParser.GetWord(cText, i).Str(), 0);
}

// FUNCTION: AOA_2_8_0 0x412760
// ?SetPageText@CGameInfoDisp@@QAEXPBDH@Z
void CGameInfoDisp::SetPageText(const char* pcText, int iPage)
{
    m_cPages[iPage].RemoveRows();
    unsigned int uLen = strlen(pcText);
    unsigned int uStart = 0;
    unsigned int uPos = 0;
    int iRow = 0;
    do
    {
        // the original looks for the line end from the start of the text
        int i;
        for (i = 0; uPos < uLen && i < 30 && pcText[i] != '\n'; i++, uPos++)
            ;
        // on to the end of the word
        if (pcText[i] != '\n')
            for (int j = 0; !isspace(pcText[uPos]) && j < 20; j++, uPos++)
                ;
        char acLine[256];
        memset(acLine, 0, sizeof(acLine));
        strncpy(acLine, pcText + uStart, uPos - uStart);
        m_cPages[iPage].SetCell(0, iRow++, acLine, 0);
        uStart = uPos;
    } while (uPos < uLen);
}

// FUNCTION: AOA_2_8_0 0x412870
// ?ScrollDown@CGameInfoDisp@@UAEXXZ
void CGameInfoDisp::ScrollDown()
{
    if (m_iPage >= 0)
        m_cPages[m_iPage].ScrollDown();
}

// FUNCTION: AOA_2_8_0 0x4128a0
// ?ScrollToTop@CGameInfoDisp@@UAEXXZ
void CGameInfoDisp::ScrollToTop()
{
    if (m_iPage >= 0)
        m_cPages[m_iPage].ScrollToTop();
}

// FUNCTION: AOA_2_8_0 0x4128d0
// ?ScrollToEnd@CGameInfoDisp@@UAEXXZ
void CGameInfoDisp::ScrollToEnd()
{
    if (m_iPage >= 0)
        m_cPages[m_iPage].ScrollToEnd();
}

// FUNCTION: AOA_2_8_0 0x4126d0
// ??1CStrParser@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x412900
// ?GetRef@SGfxColor@@QBEKXZ
// TEMPLATE: AOA_2_8_0 0x412940
// ?Remove@?$CVarArray@VCGfxWinTable@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x412da0
// ?Add@?$CVarArray@VCGfxWinTable@@@@QAEIIPBVCGfxWinTable@@@Z
// FUNCTION: AOA_2_8_0 0x4131d0
// ?Offset@SRect@@QAEAAU1@HH@Z
// FUNCTION: AOA_2_8_0 0x413200
// ??4CGfxWinTable@@QAEAAV0@ABV0@@Z
// SYNTHETIC: AOA_2_8_0 0x4136a0
// ??_ECGfxWinTable@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x413700
// ??4CGfxSlider@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x413b30
// ??4SGfxTableCell@@QAEAAU0@ABU0@@Z

