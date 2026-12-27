#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_WeaponGroup.cpp"
// AoAClientCode\AoA_WeaponGroup.cpp: the window that says which guns fire
// together. Placeholder names except where the header says otherwise.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoA_WeaponGroup.hpp"
#include "AoAGame.h"
#include "Point.hpp"
#include "KeyMgr.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "GdiFont.hpp"

// FUNCTION: AOA_2_8_0 0x420870
// ??0CWeaponGroupDisp@@QAE@XZ
CWeaponGroupDisp::CWeaponGroupDisp()
{
    m_pcObject = NULL;
    m_iTopHeight = 0;
    m_iTableHeight = 0;
    m_pcImgFrame = NULL;
    m_pcImgGunA = NULL;
    m_iGapTop = 4;
    m_iGapBottom = 27;
    m_iUnk158 = 20;
    m_iGuns = 0;
    m_iGunWidth = 0;
    m_iGunHeight = 0;
    m_rcInner.SetAll(0, 0, 0, 0);
    m_rcScroll.SetAll(0, 0, 0, 0);
    m_rcUnka00.SetAll(0, 0, 0, 0);
    ClearBackColor();
    SetFont(CStr("Small Fonts"), 7, 0);
    GetFont()->m_iSpacing = 1;
    m_sGroundColor.m_sColor.SetRGB(0x18, 0x1b, 0x26);

    CGfxWinTable& rcTable = m_cTable;
    AddChild(&rcTable, false);
    rcTable.SetHeaderShown(false);
    rcTable.SetRedrawOnFocus(true);
    SGfxTableCol* psColumn = rcTable.AddColumn(CStr("Description"), 100);
    psColumn->m_cFont.SetColor(0x70, 0x84, 0xc7);
    psColumn->m_cFont.Create(CStr("Small Fonts"), 8, 0);
    psColumn->m_cFont.SetSpacing(1);
    psColumn->SetAlign(2);
    psColumn->m_bEditable = true;
    psColumn->m_iIndent = 5;
    rcTable.SetPadding(5, 0);
    rcTable.SetRowGap(2);
    rcTable.SetNotify(this);
    rcTable.Show();
    m_bReady = false;

    m_cBtns.SetSize(6);
    for (unsigned int i = 0; i < m_cBtns.GetCount(); i++)
    {
        AddChild(&m_cBtns[i], false);
        m_cBtns[i].SetMode(false, true);
        m_cBtns[i].AddListener(this, this);
    }
    m_sOnColor.m_sColor.SetRGB(0xcf, 0xb8, 0x8e);
    m_sOffColor.m_sColor.SetRGB(0x73, 0x66, 0x4f);
    m_sWireColor.m_sColor.SetRGB(10, 10, 10);
}

// SYNTHETIC: AOA_2_8_0 0x420c90
// ??_GCWeaponGroupDisp@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4224f0
// ??_ECWeaponGroupDisp@@WBDI@AEPAXI@Z
// FUNCTION: AOA_2_8_0 0x420cb0
// ??1CWeaponGroupDisp@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x420d60
// ?LinkToObject@CWeaponGroupDisp@@QAEXPAVCGameShip@@@Z
void CWeaponGroupDisp::LinkToObject(CGameShip* pcObject)
{
#line 70
    AOA_ASSERT(pcObject);
    Unlink(0);
    CShipSystems* pcSystems = (CShipSystems*)pcObject->m_pcSystems;
    m_iGuns = pcSystems->GetGroupSize(SHIPSYS_TYPE_GUNS);
    if (m_iGuns > (int)m_cBtns.GetCount())
    {
        m_pcObject = NULL;
        g_cLog.Printf("Warning (CWeaponGroupDisp::LinkToObject) Too many guns(%d) for display.", m_iGuns);
        return;
    }
    m_pcObject = pcObject;
    SetLinker(pcSystems, 0);
    UpdateMinSize();
    int iHeight = m_rcWin.GetHeight();
    int iWidth = m_rcWin.GetWidth();
    SetSize(iWidth, iHeight, true);
    int i;
    for (i = m_iGuns; i < (int)m_cBtns.GetCount(); i++)
    {
        m_cBtns[i].Hide();
        m_cBtns[i].SetTag(-1);
    }
    for (i = 0; i < m_iGuns; i++)
    {
        m_cBtns[i].Show();
        m_cBtns[i].SetTag(i);
    }
    UpdateBtns(m_cTable.GetSelectedRow());
    SetGroup(pcSystems->GetCurrentValue());
}

// FUNCTION: AOA_2_8_0 0x421060
// ?SetGfxEngine@CWeaponGroupDisp@@UAEXPAX@Z
void CWeaponGroupDisp::SetGfxEngine(void* pcGfxEngine)
{
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
    m_pcImgFrame = pcImageMgr->GetSurface(pcImageMgr->LoadPicture("WeapDisp.tga", 0, 1, 0), NULL);
#line 122
    AOA_ASSERT(m_pcImgFrame);
    GetImgFrame()->SetTransparencyColor(0, 0, -1);
    m_pcImgGunA = pcImageMgr->GetSurface(pcImageMgr->LoadPicture("GunIcon1.tga", 0, 1, 0), NULL);
#line 127
    AOA_ASSERT(m_pcImgGunA);
    m_pcImgGunA->SetTransparencyColor(0, 0, -1);
    SetGunSize((int)m_pcImgGunA->m_dwSurfWidth >> 1, m_pcImgGunA->GetSurfHeight());

    m_rcGround.SetPos(2, 6);
    m_rcGround.SetSize(145, 49);
    m_rcInner.SetPos(4, 12);
    m_rcInner.SetSize(139, 41);
    m_rcScroll.SetPos(147, 19);
    m_rcScroll.SetSize(5, 34);
    m_iTopHeight = m_pcImgGunA->GetSurfHeight() + (m_iGapTop + m_iGapBottom);
    m_iTableHeight = m_rcInner.GetHeight() - m_iTopHeight;
    m_rcTable = m_rcInner;
    m_rcTable.SetHeight(m_iTableHeight);
    m_rcTable.Offset(0, m_iTopHeight);
    m_cTable.SetRect((RECT*)&m_rcTable);
    SetPoint(m_sTitlePos, 8, 0);
    m_rcTitle.SetPos(8, 12);
    m_rcTitle.SetSize(121, 12);
    SetSize(GetImgFrame()->GetSurfWidth(), GetImgFrame()->GetSurfHeight(), true);

    SRect rcDown;
    SRect rcUp;
    rcDown.SetArea(0, 0, m_iGunWidth, m_iGunHeight);
    rcUp = rcDown;
    rcUp.Offset(m_iGunWidth, 0);
    for (int i = 0; i < (int)m_cBtns.GetCount(); i++)
    {
        m_cBtns[i].SetUpImage((CGfxWinPart*)m_pcImgGunA, &rcUp);
        m_cBtns[i].SetDownImage((CGfxWinPart*)m_pcImgGunA, &rcDown);
    }

    m_rcTopLeft.SetPos(0, 0);
    m_rcTopLeft.SetSize(136, 12);
    m_rcTopRight.SetPos(m_rcTopLeft.right + 1, 0);
    m_rcTopRight.SetSize(GetImgFrame()->GetSurfWidth() - m_rcTopLeft.GetWidth(), 23);
    m_rcBottomLeft.SetPos(0, GetImgFrame()->GetSurfHeight() - 6);
    m_rcBottomLeft.SetSize(136, 6);
    m_rcBottomRight.SetPos(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
    m_rcBottomRight.SetSize(GetImgFrame()->GetSurfWidth() - m_rcBottomLeft.GetWidth(), 6);
    m_bReady = true;
    UpdateMinSize();
    SetSize(m_sMinSize.cx, 166, true);
}

// FUNCTION: AOA_2_8_0 0x4215b0
// ?SetKeys@CWeaponGroupDisp@@QAEXPAVCKeyMgr@@@Z
void CWeaponGroupDisp::SetKeys(CKeyMgr* pcKeyMgr)
{
    m_pcKeyMgr = pcKeyMgr;
    m_pcKeyMgr->ListJoyKeys(&m_cTable);
    m_cTable.SelectRow(0);
}

// FUNCTION: AOA_2_8_0 0x4215e0
// ?Unknown33@CWeaponGroupDisp@@UAEXK@Z
void CWeaponGroupDisp::Unknown33(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::Unknown33(dwArg);
    pcSurface->PackColor(&m_sOnColor);
    pcSurface->PackColor(&m_sOffColor);
    pcSurface->PackColor(&m_sWireColor);
    pcSurface->PackColor(&m_sGroundColor);
}

// FUNCTION: AOA_2_8_0 0x421880
// ?SetSize@CWeaponGroupDisp@@UAE_NHH_N@Z
bool CWeaponGroupDisp::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    int iOldWidth = m_rcWin.GetWidth();
    int iOldHeight = m_rcWin.GetHeight();
    if (!CGfxWinBase::SetSize(iWidth, iHeight, bRedraw))
        return false;
    if (m_bReady)
    {
        int iX = m_rcWin.GetWidth() - iOldWidth;
        int iY = m_rcWin.GetHeight() - iOldHeight;
        m_rcGround.right += iX;
        m_rcGround.bottom += iY;
        m_rcInner.right += iX;
        m_rcInner.bottom += iY;
        m_rcScroll.Offset(iX, 0);
        m_rcScroll.bottom += iY;
        m_cTable.SetSize(m_rcInner.GetWidth(), m_rcInner.GetHeight() - m_iTopHeight, true);
        m_cTable.SetColumnWidth(0, m_cTable.m_rcClient.GetWidth());
        int iLeft = ((m_rcInner.GetWidth() - m_iGuns * m_iGunWidth) >> 1) + m_rcInner.left;
        int iTop = m_rcInner.top + m_iGapTop;
        for (int i = 0; i < (int)m_cBtns.GetCount(); i++)
        {
            m_cBtns[i].SetSize(m_iGunWidth, m_iGunHeight, true);
            m_cBtns[i].SetScreenPos(m_iGunWidth * i + iLeft, iTop, true);
        }
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x421a50
// ?Unknown4@CWeaponGroupDisp@@UAE_NXZ
bool CWeaponGroupDisp::Unknown4()
{
    CDxSurface* pcSurface = m_pcSurface;
    pcSurface->FillArea(0);
    if (m_bFocused)
    {
        m_cTable.SetBackColor(m_sGroundColor.m_sColor);
        pcSurface->BlendRect((RECT*)&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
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
        m_pcImgFrame->Blit(pcSurface, &m_sTitlePos, &m_rcTitle);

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
            DWORD dwPixel = pcSurface->GetPixel(iPos - 1, i);
            if (dwPixel)
                pcSurface->DrawHLine(iPos, i, iLen, dwPixel);
        }
    }
    iLen = iBottom - m_rcTopLeft.bottom - 1;
    iPos = m_rcTopLeft.bottom + 1;
    for (i = 0; i < 3; i++)
    {
        DWORD dwPixel = pcSurface->GetPixel(i, iPos - 1);
        if (dwPixel)
            pcSurface->DrawVLine(i, iPos, iLen, dwPixel);
    }
    {
        iPos = m_rcTopRight.bottom + 1;
        iLen = iBottom - iPos;
        int iEnd = m_rcFrame.right;
        for (i = iEnd - 9; i <= iEnd; i++)
            pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
    }
    DrawGuns();
    return true;
}

// the length of a line that reaches one pixel past both points
static inline int GetSpan(const POINT& ptA, const POINT& ptB) { return ptB.x - ptA.x + 3; }

static inline void MovePoint(POINT& rpt, int iX, int iY)
{
    rpt.x += iX;
    rpt.y += iY;
}

// FUNCTION: AOA_2_8_0 0x421cf0
// ?DrawGuns@CWeaponGroupDisp@@QAEXXZ
void CWeaponGroupDisp::DrawGuns()
{
    if (!m_pcObject)
        return;
    CDxSurface* pcSurface = m_pcSurface;
    POINT ptStart, ptEnd;
    int iHalf = m_iGunWidth >> 1;
    SetPoint(ptStart, m_cBtns[0].m_rcWin.left, m_cBtns[0].m_rcWin.bottom);
    MovePoint(ptStart, iHalf, 8);
    SetPoint(ptEnd, m_cBtns[m_iGuns - 1].m_rcWin.left, ptStart.y);
    MovePoint(ptEnd, iHalf, 0);
    int i;
    for (i = 0; i < m_iGuns; i++)
    {
        int iGunX = i * m_iGunWidth + ptStart.x;
        DWORD dwColor;
        if (m_cBtns.GetList()[i].m_bDown)
            dwColor = m_sOnColor.m_dwPacked;
        else
            dwColor = m_sWireColor.m_dwPacked;
        pcSurface->DrawVLine(iGunX, ptStart.y, -5, dwColor);
        pcSurface->DrawHLine(iGunX - 1, ptStart.y - 5, 3, dwColor);
        pcSurface->DrawHLine(iGunX - 1, ptStart.y - 6, 3, dwColor);
        pcSurface->DrawHLine(iGunX - 1, ptStart.y + 1, 3, m_sOffColor.m_dwPacked);
    }
    ((CDxSurface*)m_pcSurface)->DrawHLine(ptStart.x - 1, ptStart.y, GetSpan(ptStart, ptEnd), m_sOnColor.m_dwPacked);

    CShipSystems* pcSystems = GetSystems();
    HDC hDC = pcSurface->GetDC();
    CGdiText cText;
    cText.m_hDC = hDC;
    SetBkMode(hDC, TRANSPARENT);
    cText.m_hDC = hDC;
    cText.m_pcDefFont = GetFont();
    cText.SetFont(GetFont());
    CStr cName((unsigned int)64);
    for (i = 0; i < m_iGuns; i++)
    {
        cName.Empty();
        int iGunX = i * m_iGunWidth + ptStart.x;
        CGunShipSystem* pcGun = (CGunShipSystem*)pcSystems->GetSystem(SHIPSYS_TYPE_GUNS, i);
        if (pcGun)
            pcGun->AddGradeName(cName);
        if (m_cBtns[i].m_bDown)
            cText.SetColor(m_sOnColor.m_sColor.GetRef());
        else
            cText.SetColor(m_sOffColor.m_sColor.GetRef());
        TextOut(hDC, iGunX - 11, ptStart.y + 3, cName.Str(), cName.GetLength());
    }
    pcSurface->ReleaseDC(hDC);
}

// FUNCTION: AOA_2_8_0 0x4221a0
// ?ClearDirty@CWeaponGroupDisp@@UAE_NXZ
bool CWeaponGroupDisp::ClearDirty()
{
    m_bDirty = false;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4221b0
// ?OnSelect@CWeaponGroupDisp@@UAEXKHK@Z
void CWeaponGroupDisp::OnSelect(unsigned long dwTag, int iRow, unsigned long dwData)
{
    if (iRow < 32 && m_pcObject)
        ShowGroupGuns(iRow);
}

// FUNCTION: AOA_2_8_0 0x422260
// ?OnPress@CWeaponGroupDisp@@UAEXK@Z
void CWeaponGroupDisp::OnPress(unsigned long dwTag)
{
    CGunShipSystem* pcGun = GetGun(dwTag);
    if (pcGun)
    {
        int iGroup = m_cTable.GetSelectedRow();
        if (iGroup >= 0)
            pcGun->AddGun(iGroup);
    }
}

// FUNCTION: AOA_2_8_0 0x422310
// ?OnRelease@CWeaponGroupDisp@@UAEXK@Z
void CWeaponGroupDisp::OnRelease(unsigned long dwTag)
{
    CGunShipSystem* pcGun = GetGun(dwTag);
    if (pcGun)
    {
        int iGroup = m_cTable.GetSelectedRow();
        if (iGroup >= 0)
            pcGun->RemoveGun(iGroup);
    }
}

// FUNCTION: AOA_2_8_0 0x4223c0
// ?OnDrawState0@CWeaponGroupDisp@@UAEXKPAVCGfxWinPart@@PAUtagRECT@@@Z
void CWeaponGroupDisp::OnDrawState0(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    if (dwTag < m_iGuns)
        DrawGuns();
}

void CWeaponGroupDisp::OnDrawState1(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    if (dwTag < m_iGuns)
        DrawGuns();
}

// FUNCTION: AOA_2_8_0 0x4223e0
// ?SelectGroup@CWeaponGroupDisp@@QAEXH@Z
void CWeaponGroupDisp::SelectGroup(int iGroup)
{
    if (iGroup < m_cTable.GetRowCount())
        m_cTable.SelectRow(iGroup);
}

// FUNCTION: AOA_2_8_0 0x422400
// ?SetGroup@CWeaponGroupDisp@@QAEXH@Z
void CWeaponGroupDisp::SetGroup(int iGroup)
{
    CShipSystems* pcSceneObj = GetSystems();
#line 510
    AOA_ASSERT(pcSceneObj);
    pcSceneObj->SetCurrentValue(iGroup);
}

// FUNCTION: AOA_2_8_0 0x422450
// ?OnValue@CWeaponGroupDisp@@UAEXH@Z
void CWeaponGroupDisp::OnValue(int iValue)
{
    if (iValue < m_cTable.GetRowCount())
        m_cTable.SelectRow(iValue);
}
