// AoAClientCode\ShipSysMgrWin.cpp: the window with a row for every ship
// system. Placeholder names.
#include "StdAfx.h"
#include "ShipSysMgrWin.hpp"
#include "GunSystemData.hpp"
#pragma hdrstop
#line 8 "D:\\dv\\aoa\\src\\AoAClientCode\\ShipSysMgrWin.cpp"

// Expanded where it is used; the places of the destructor (0x42da60) and the vtable show that it stood here.
CShipSysOrderBtn::CShipSysOrderBtn(const CStr& rcName)
{
    Init();
    m_cText = rcName.Str();
}

// FUNCTION: AOA_2_8_0 0x42db20
// ?Init@CShipSysOrderBtn@@UAEXXZ
void CShipSysOrderBtn::Init()
{
    m_cColors.Set(7, NULL);
    m_cColors[0].SetRGB(0xa8, 0x93, 0x7e);
    m_cColors[1].SetRGB(0x7d, 0x6d, 0x5e);
    m_cColors[2].SetRGB(0x35, 0x35, 0x35);
    m_cColors[3].SetRGB(0x47, 0x3e, 0x35);
    m_cColors[4].SetRGB(0x2e, 0x28, 0x22);
    m_cColors[5].SetRGB(0x51, 0x47, 0x3d);
    m_cColors[6].SetRGB(0x3f, 0x37, 0x2f);
    m_bRepeat = false;
    m_bToggle = true;
}

// FUNCTION: AOA_2_8_0 0x42dbe0
// ?DrawDown@CShipSysOrderBtn@@UAEXXZ
void CShipSysOrderBtn::DrawDown()
{
    int iX = ((SRect&)m_rcClient).GetWidth() / 2 + m_rcClient.left - 7;
    int iY = m_rcClient.top;
    DWORD dwBlack = 0x0a0a0a;
    m_pcSurface->DrawHLineRGBA(iX - 2, iY + 5, 3, m_cColors[6].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 13, iY + 5, 3, m_cColors[6].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 2, iY, 10, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 1, iY + 1, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 12, iY + 1, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY + 2, 3, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 13, iY + 2, 3, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 1, iY + 2, 3, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 12, iY + 2, 3, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 2, iY + 1, 4, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 11, iY + 1, 4, m_cColors[3].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 3, iY + 1, 8, m_cColors[5].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 5, iY + 2, 4, m_cColors[5].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 4, iY + 2, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 9, iY + 2, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 3, iY + 4, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 10, iY + 4, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 3, iY + 5, 2, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 10, iY + 5, 2, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 2, iY + 5, 3, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 11, iY + 5, 3, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 4, iY + 6, 2, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 9, iY + 6, 2, m_cColors[3].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 5, iY + 7, 4, m_cColors[3].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 4, iY + 8, 6, m_cColors[4].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 2, iY + 7, 2, m_cColors[4].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 10, iY + 7, 2, m_cColors[4].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 5, iY + 6, 4, dwBlack);
    m_pcSurface->DrawVLineRGBA(iX + 4, iY + 4, 2, dwBlack);
    m_pcSurface->DrawVLineRGBA(iX + 3, iY + 2, 2, dwBlack);
    m_pcSurface->DrawPixelRGBA(iX + 5, iY + 5, dwBlack);
    m_pcSurface->DrawVLineRGBA(iX + 9, iY + 4, 2, dwBlack);
    m_pcSurface->DrawVLineRGBA(iX + 10, iY + 2, 2, dwBlack);
    m_pcSurface->DrawPixelRGBA(iX + 8, iY + 5, dwBlack);
    m_pcSurface->DrawHLineRGBA(iX + 5, iY + 3, 4, m_cColors[0].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 6, iY + 4, 2, m_cColors[0].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 6, iY + 5, 2, m_cColors[1].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 5, iY + 4, m_cColors[1].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 4, iY + 3, m_cColors[1].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 8, iY + 4, m_cColors[1].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 9, iY + 3, m_cColors[1].GetARGB());
}

// FUNCTION: AOA_2_8_0 0x42e540
// ?DrawUp@CShipSysOrderBtn@@UAEXXZ
void CShipSysOrderBtn::DrawUp()
{
    int iX = ((SRect&)m_rcClient).GetWidth() / 2 + m_rcClient.left - 7;
    int iY = m_rcClient.top;
    DWORD dwBlack = 0x0a0a0a;
    m_pcSurface->DrawHLineRGBA(iX - 2, iY + 5, 3, m_cColors[6].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 13, iY + 5, 3, m_cColors[6].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 2, iY, 10, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 1, iY + 1, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 12, iY + 1, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, iY + 2, 3, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 13, iY + 2, 3, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 1, iY + 2, 3, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 12, iY + 2, 3, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 2, iY + 1, 4, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 11, iY + 1, 4, m_cColors[3].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 3, iY + 1, 8, m_cColors[5].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 5, iY + 2, 4, m_cColors[5].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 4, iY + 2, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 9, iY + 2, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 3, iY + 4, m_cColors[4].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 10, iY + 4, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 3, iY + 5, 2, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 10, iY + 5, 2, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 2, iY + 5, 3, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 11, iY + 5, 3, m_cColors[4].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 4, iY + 6, 2, m_cColors[3].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 9, iY + 6, 2, m_cColors[3].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 5, iY + 7, 4, m_cColors[3].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 4, iY + 8, 6, m_cColors[4].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 2, iY + 7, 2, m_cColors[4].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 10, iY + 7, 2, m_cColors[4].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 5, iY + 6, 4, dwBlack);
    m_pcSurface->DrawVLineRGBA(iX + 4, iY + 4, 2, dwBlack);
    m_pcSurface->DrawVLineRGBA(iX + 3, iY + 2, 2, dwBlack);
    m_pcSurface->DrawPixelRGBA(iX + 5, iY + 5, dwBlack);
    m_pcSurface->DrawVLineRGBA(iX + 9, iY + 4, 2, dwBlack);
    m_pcSurface->DrawVLineRGBA(iX + 10, iY + 2, 2, dwBlack);
    m_pcSurface->DrawPixelRGBA(iX + 8, iY + 5, dwBlack);
    m_pcSurface->DrawHLineRGBA(iX + 5, iY + 3, 4, m_cColors[2].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 6, iY + 4, 2, m_cColors[2].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 6, iY + 5, 2, m_cColors[2].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 5, iY + 4, m_cColors[2].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 4, iY + 3, m_cColors[2].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 8, iY + 4, m_cColors[2].GetARGB());
    m_pcSurface->DrawPixelRGBA(iX + 9, iY + 3, m_cColors[2].GetARGB());
}

// FUNCTION: AOA_2_8_0 0x42eec0
// ??0CShipSysMgrWin@@QAE@XZ
CShipSysMgrWin::CShipSysMgrWin()
{
    m_pcObject = NULL;
    SetBorder(1, ceTitleHeight, 1, 2, &SGfxColor(0, 0, 0));
    m_fMin = 0.0f;
    m_fMax = 100.0f;
    m_pcPowerBar = NULL;
    m_pcSystems = NULL;
    ClearBackColor();
    m_bRedrawOnFocus = false;
    m_pcTitleFont = new CGdiFont;
    m_cColors.Set(5, NULL);
    m_cColors[0].SetRGB(0x0a, 0x0a, 0x0a);
    m_cColors[1].SetRGB(0x38, 0x35, 0x29);
    m_cColors[2].SetRGB(0x43, 0x4d, 0x5c);
    m_cColors[3].SetRGB(0x98, 0x90, 0x6f);
    m_cColors[4].SetRGB(0xb4, 0xb4, 0x0b);
    m_pcOrderBtn = NULL;
    m_pcCurList = &m_cFrames;
}

// FUNCTION: AOA_2_8_0 0x42f080
// ??1CShipSysMgrWin@@UAE@XZ
CShipSysMgrWin::~CShipSysMgrWin()
{
    if (m_pcPowerBar)
    {
        delete m_pcPowerBar;
        m_pcPowerBar = NULL;
    }
    if (m_pcTitleFont)
    {
        delete m_pcTitleFont;
        m_pcTitleFont = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x42f2a0
// ?SetSurface@CShipSysMgrWin@@UAEXK@Z
void CShipSysMgrWin::SetSurface(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
#line 261
    AOA_ASSERT(pcSurface);
    m_pcTitleFont->SetSurface(pcSurface);
    m_pcTitleFont->SetBold(true);
    m_pcTitleFont->Create("Tahoma", 12, 7);
#line 266
    AOA_ASSERT(m_pcTitleFont->IsValid());
}

// FUNCTION: AOA_2_8_0 0x42f3b0
// ?OnChildFocus@CShipSysMgrWin@@UAEXPAVCGfxWinBase@@_N@Z
void CShipSysMgrWin::OnChildFocus(CGfxWinBase* pcWin, bool bFocused)
{
#line 272
    AOA_ASSERT(pcWin);
}

// FUNCTION: AOA_2_8_0 0x42f3f0
// ?MoveFrame@CShipSysMgrWin@@QAEXPAVCShipSysBarFrame@@_N@Z
void CShipSysMgrWin::MoveFrame(CShipSysBarFrame* pcFrame, bool bDown)
{
#line 279
    AOA_ASSERT(pcFrame);
    CPtrDNode<CShipSysBarFrame>* pcNode = m_pcCurList->FindNode(pcFrame);
    AOA_ASSERT(pcNode);
    if (bDown)
    {
        if (!pcNode->m_pcNext)
            return;
        pcNode->MoveAfter(pcNode->m_pcNext);
        if (m_pcMouseHdlr)
        {
            // the mouse stays on the row
            POINT ptMouse;
            GetCursorPos(&ptMouse);
            ptMouse.y += ceRowHeight;
            SetCursorPos(ptMouse.x, ptMouse.y);
        }
    }
    else
    {
        if (!pcNode->m_pcPrev)
            return;
        pcNode->MoveBefore(pcNode->m_pcPrev);
        if (m_pcMouseHdlr)
        {
            POINT ptMouse;
            GetCursorPos(&ptMouse);
            ptMouse.y -= ceRowHeight;
            SetCursorPos(ptMouse.x, ptMouse.y);
        }
    }
    Layout();
}

// FUNCTION: AOA_2_8_0 0x42f790
// ?OnChildPressed@CShipSysMgrWin@@UAEXPAVCGfxWinBase@@@Z
void CShipSysMgrWin::OnChildPressed(CGfxWinBase* pcChild)
{
    if (pcChild == m_pcOrderBtn)
    {
        if (((CGfxWinBtn*)pcChild)->m_bDown)
            m_pcCurList = &m_cFrames;
        else
            m_pcCurList = &m_cFrames2;
        Layout();
    }
}

// FUNCTION: AOA_2_8_0 0x42f7d0
// ?GetNeededHeight@CShipSysMgrWin@@QAEHXZ
int CShipSysMgrWin::GetNeededHeight()
{
    CPtrDNode<CShipSysBarFrame>* pcNode = m_pcCurList->m_pcFirstNode;
    int iHeight = ceTitleHeight;
    for (; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSysBarFrame* pcBar = pcNode->m_pcItem;
#line 350
        AOA_ASSERT(pcBar);
        iHeight += ceRowHeight;
    }
    return m_sBorder.top + m_sBorder.bottom + iHeight + 5;
}

// FUNCTION: AOA_2_8_0 0x42f830
// ?SetSize@CShipSysMgrWin@@UAE_NHH_N@Z
bool CShipSysMgrWin::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    int iMore = 0;
    if ((unsigned int)iWidth < ceMinWidth)
        iMore = ceMinWidth - iWidth;
    if (!CGfxWinBase::SetSize(iWidth + iMore, iHeight, bRedraw))
        return false;
    int iBottom = ((SRect&)m_rcClient).GetHeight();
    if (m_pcPowerBar)
    {
        m_pcPowerBar->SetScreenPos(5, 0, true);
        m_pcPowerBar->SetSize(iWidth - 10, 14, true);
    }
    int iY = ceTitleHeight;
    for (CPtrDNode<CShipSysBarFrame>* pcNode = m_pcCurList->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSysBarFrame* pcBar = pcNode->m_pcItem;
#line 384
        AOA_ASSERT(pcBar);
        pcBar->SetSize(((SRect&)m_rcClient).GetWidth(), ceRowHeight - 1, true);
        pcBar->SetScreenPos(0, iY, true);
        int iNext = iY + ceRowHeight;
        if (iNext > iBottom)
            pcBar->Hide();
        else
            pcBar->Show();
        iY = iNext;
    }
    if (m_pcOrderBtn)
        m_pcOrderBtn->SetScreenPos(m_rcClient.right - m_rcClient.left - 32, 15, true);
    return true;
}

// FUNCTION: AOA_2_8_0 0x42f960
// ?Layout@CShipSysMgrWin@@QAEXXZ
void CShipSysMgrWin::Layout()
{
    if (!m_pcSystems)
        return;
    CPtrDNode<CShipSysBarFrame>* pcNode = m_pcCurList->m_pcFirstNode;
    int i = 0;
    if (m_pcCurList == &m_cFrames)
    {
        for (; pcNode; pcNode = pcNode->m_pcNext)
        {
            CShipSystem* pcSystem = pcNode->m_pcItem->GetLinkToBase();
            if (pcSystem)
            {
                m_pcSystems->MoveSystem(pcSystem, i);
                pcNode->m_pcItem->SetOrder(i++);
            }
        }
    }
    pcNode = m_pcCurList->m_pcFirstNode;
    int iY = ceTitleHeight;
    int iBottom = ((SRect&)m_rcClient).GetHeight();
    for (; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSysBarFrame* pcBar = pcNode->m_pcItem;
#line 432
        AOA_ASSERT(pcBar);
        pcBar->SetScreenPos(0, iY, true);
        int iNext = iY + ceRowHeight;
        if (iNext > iBottom)
            pcBar->Hide();
        else
            pcBar->Show();
        iY = iNext;
    }
    m_bDirty = true;
    m_bChildDirty = true;
}

// FUNCTION: AOA_2_8_0 0x42fa60
// ?DrawBackground@CShipSysMgrWin@@UAE_NXZ
bool CShipSysMgrWin::DrawBackground()
{
    CGfxWinBase::DrawBackground();
    SRect& rsFrame = m_rcFrame;
    int iX = rsFrame.left + 36;
    int iWidth = iX - rsFrame.left + 1;
    m_pcSurface->DrawHLineRGBA(rsFrame.left + 2, 7, iWidth - 1, m_cColors[1].GetARGB());
    m_pcSurface->DrawHLineRGBA(m_rcFrame.left, 8, iWidth, m_cColors[1].GetARGB());
    iWidth = ((SRect&)m_rcFrame).GetWidth();
    m_pcSurface->DrawHLineRGBA(m_rcFrame.left, m_rcFrame.bottom - 1, iWidth, m_cColors[1].GetARGB());
    m_pcSurface->DrawHLineRGBA(m_rcFrame.left + 2, m_rcFrame.bottom, iWidth - 4, m_cColors[1].GetARGB());
    // the title's box
    m_pcSurface->DrawHLineRGBA(iX + 2, 0, 120, m_cColors[1].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 5, 2, 114, m_cColors[2].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 3, 3, 3, m_cColors[2].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 3, 4, 2, m_cColors[2].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX + 1, 1, 3, m_cColors[1].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, 2, 5, m_cColors[1].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX + 1, 2, 5, m_cColors[1].GetARGB());
    HFONT hFont = m_pcTitleFont->GetHandle();
    HDC hDC = m_pcSurface->GetDC();
    SetBkMode(hDC, TRANSPARENT);
    SelectObject(hDC, hFont);
    SetTextColor(hDC, m_cColors[3].GetRef() & 0xffffff);
    SetTextCharacterExtra(hDC, 1);
    TEXTMETRIC tm;
    GetTextMetrics(hDC, &tm);
    if (IsStrEmpty(GetText()))
        SetText("No Title");
    TextOut(hDC, iX + 10, 4 - tm.tmInternalLeading, m_cText.Str(), m_cText.GetLength());
    m_pcSurface->ReleaseDC(hDC);
    iX += 123;
    m_pcSurface->DrawHLineRGBA(iX - 3, 1, 3, m_cColors[1].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX - 4, 4, -5, m_cColors[2].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX - 3, 4, 2, m_cColors[2].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX, 2, 5, m_cColors[1].GetARGB());
    m_pcSurface->DrawVLineRGBA(iX - 1, 2, 5, m_cColors[1].GetARGB());
    iWidth = ((SRect&)m_rcFrame).GetRange() - iX + 1;
    m_pcSurface->DrawHLineRGBA(iX - 1, 7, iWidth - 1, m_cColors[1].GetARGB());
    m_pcSurface->DrawHLineRGBA(iX, 8, iWidth, m_cColors[1].GetARGB());
    return true;
}

// FUNCTION: AOA_2_8_0 0x4300f0
// ?LinkToObject@CShipSysMgrWin@@QAEXPAVCGameShip@@@Z
void CShipSysMgrWin::LinkToObject(CGameShip* pcObject)
{
#line 510
    AOA_ASSERT(pcObject);
    m_pcObject = pcObject;
    ClearChildren();
    m_cFrames.RemoveAll();
    m_cFrames2.RemoveAll();
    if (m_pcPowerBar)
    {
        delete m_pcPowerBar;
        m_pcPowerBar = NULL;
    }
    CShipSystemManager* pcSystems = pcObject->m_pcSceneObj;
    m_pcSystems = pcSystems;
    CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode;
    if (!pcNode)
        return;
    m_pcPowerBar = new CSysPowerBar;
    CShipSystem* pcData = pcSystems->GetNthUntyped(0);
    if (pcData)
    {
        m_pcPowerBar->SetLinker(pcData, 0);
        m_fMax = pcData->GetCapacity() + 20.0f;
        m_fMin = 0.0f;
        UpdateRange();
        m_pcPowerBar->SetText(pcData->GetName());
    }
    AddChild(m_pcPowerBar, false);
    m_pcPowerBar->SetRange(m_fMin, m_fMax);
    m_pcPowerBar->InitDividers();
    m_pcPowerBar->Show();
    float fMax = 0.0f;
    for (; pcNode; pcNode = pcNode->m_pcNext)
    {
        pcData = pcNode->m_pcItem;
#line 547
        AOA_ASSERT(pcData);
        if (pcData->IsGunSystem() && !(char)((CGunSystemData*)pcData)->m_iGrade)
            continue;
        switch (pcData->m_iType)
        {
        case ceSystemShield:
        case ceSystemScanner:
        case ceSystemECM:
        case ceSystemGun:
            {
                CShipSysBarFrame* pcFrame = m_cFrames.AddItem(new CShipSysBarFrame(pcData), (DWORD&)pcData, true);
                pcFrame->SetPowerBar(m_pcPowerBar);
                AddToOrder(pcFrame);
                if (pcData->GetCapacity() > fMax)
                    fMax = pcData->GetCapacity();
                if (pcFrame)
                {
                    pcFrame->SetText(pcData->GetName());
                    AddChild(pcFrame, false);
                    pcFrame->InitParts();
                    pcFrame->SetRange(m_fMin, m_fMax);
                    pcFrame->Show();
                }
            }
            break;
        case ceSystemPowerPlant:
        case ceSystemEngine:
        case ceSystemHyperDrive:
        case ceSystemInternalFuel:
        case ceSystemHull:
        case ceSystemCommunication:
        case ceSystemCargo:
        case ceSystemHangar:
        case ceSystemMissile:
        case ceSystemRackMount:
        case ceSystemInternalHull:
        case ceSystemMissileLauncher:
        case ceSystemGravDrive:
        case ceSystemIDrive:
        case ceSystemEWCenter:
        case ceSystemBridge:
        case ceSystemFlagBridge:
        case ceSystemAuxCon:
        case ceSystemReactor:
            break;
        default:
            g_cLog.Printf("CShipSysMgrWin::LinkToObject Unhandled [%d]", pcData->m_iType);
            break;
        }
    }
    m_pcPowerBar->SetPowerRange(0.0f, fMax + 5.0f);
    m_pcOrderBtn = new CShipSysOrderBtn("Order Toggle");
    AddChild(m_pcOrderBtn, true);
    m_pcOrderBtn->SetSize(14, 9, true);
    m_pcOrderBtn->Press();
    m_pcOrderBtn->Show();
    SetSize(((SRect&)m_rcWin).GetWidth(), GetNeededHeight(), true);
    Layout();
}

// FUNCTION: AOA_2_8_0 0x430710
// ?SetMouseHdlr@CShipSysMgrWin@@QAEXPAVCGameWndMgr@@@Z
void CShipSysMgrWin::SetMouseHdlr(CGameWndMgr* pcMouseHdlr)
{
#line 625
    AOA_ASSERT(pcMouseHdlr);
    m_pcMouseHdlr = pcMouseHdlr;
}

// FUNCTION: AOA_2_8_0 0x430750
// ?Unknown430750@CShipSysMgrWin@@QAEXPAVCShipSysBarFrame@@@Z
void CShipSysMgrWin::Unknown430750(CShipSysBarFrame* pcBar)
{
    // the original's check is the wrong way round
    if (pcBar)
    {
        g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", "pcBar", __FILE__, 642);
        _exit(2);
    }
}

// FUNCTION: AOA_2_8_0 0x430790
// ?SetRange@CShipSysMgrWin@@QAEXMM@Z
void CShipSysMgrWin::SetRange(float fMin, float fMax)
{
    m_fMin = fMin;
    m_fMax = fMax + 10.0f;
    UpdateRange();
}

// FUNCTION: AOA_2_8_0 0x42da60
// ??1CShipSysOrderBtn@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x42da40
// ??_GCShipSysOrderBtn@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x42f060
// ??_GCShipSysMgrWin@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x430800
// ?Add@?$CPtrDataList@VCShipSysBarFrame@@@@QAEPAV?$CPtrDNode@VCShipSysBarFrame@@@@PAVCShipSysBarFrame@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x4309a0
// ??_G?$CPtrDNode@VCShipSysBarFrame@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x594f14
// class CPtrDNode<CShipSysBarFrame>
// TEMPLATE: AOA_2_8_0 0x430ad0
// ?Add@?$CPtrDataList@VCShipSysBarFrame@@@@QAEPAV?$CPtrDNode@VCShipSysBarFrame@@@@PAVCShipSysBarFrame@@ABK_N@Z
// FUNCTION: AOA_2_8_0 0x430cb0
// ?DrawPixelRGBA@CDxSurface@@QAEXHHK@Z
// FUNCTION: AOA_2_8_0 0x430cd0
// ?DrawHLineRGBA@CDxSurface@@QAEXHHHK@Z
