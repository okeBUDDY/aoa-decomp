#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\ShipSysBarFrame.cpp"
// AoAClientCode\ShipSysBarFrame.cpp: a ship system's row in the systems
// window. Placeholder names.
#include "StdAfx.h"
#include "ShipSysBarFrame.hpp"
#include "ShipSysMgrWin.hpp"

CShipSysArrowBtn::CShipSysArrowBtn(const CStr& rcName, bool bUp)
{
    Init();
    m_cText = rcName.Str();
    m_bUp = bUp;
}

// FUNCTION: AOA_2_8_0 0x42b920
// ?Init@CShipSysArrowBtn@@UAEXXZ
void CShipSysArrowBtn::Init()
{
    m_cColors.Set(4, NULL);
    m_cColors[0].SetRGB(0x98, 0x90, 0x6f);
    m_cColors[3].SetRGB(0xd7, 0xcb, 0x9c);
    m_cColors[1].SetRGB(0x7a, 0x74, 0x59);
    m_cColors[2].SetRGB(0x66, 0x60, 0x4a);
    SetBorder(1, 1, &SGfxColor(0, 0, 0));
    m_bUp = true;
}

// FUNCTION: AOA_2_8_0 0x42b9c0
// ?DrawDown@CShipSysArrowBtn@@UAEXXZ
void CShipSysArrowBtn::DrawDown()
{
    if (m_bUp)
    {
        int iX = ((SRect&)m_rcClient).GetWidth() / 2 + m_rcClient.left - 4;
        int iY = ((SRect&)m_rcClient).GetHeight() / 2 + m_rcClient.top - 2;
        m_pcSurface->DrawHLineRGBA(iX + 1, iY, 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawVLineRGBA(iX, iY + 1, 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 4, iY + 1, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 5, iY + 2, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 6, iY + 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 3, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, 4, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 3, 5, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 4, 5, m_cColors[0].GetARGB());
    }
    else
    {
        int iX = ((SRect&)m_rcClient).GetWidth() / 2 + m_rcClient.left - 4;
        int iY = ((SRect&)m_rcClient).GetHeight() / 2 + m_rcClient.top - 2;
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 4, 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawVLineRGBA(iX, iY + 1, 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 4, iY + 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 5, iY + 2, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 6, iY + 1, m_cColors[1].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 3, 3, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, 4, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 5, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY, 5, m_cColors[0].GetARGB());
    }
}

// FUNCTION: AOA_2_8_0 0x42bea0
// ?DrawUp@CShipSysArrowBtn@@UAEXXZ
void CShipSysArrowBtn::DrawUp()
{
    if (m_bUp)
    {
        int iX = ((SRect&)m_rcClient).GetWidth() / 2 + m_rcClient.left - 4;
        int iY = ((SRect&)m_rcClient).GetHeight() / 2 + m_rcClient.top - 2;
        m_pcSurface->DrawHLineRGBA(iX + 1, iY, 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawVLineRGBA(iX, iY + 1, 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 4, iY + 1, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 5, iY + 2, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 6, iY + 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 3, m_cColors[2].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, 4, m_cColors[2].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 3, 5, m_cColors[2].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 4, 5, m_cColors[0].GetARGB());
    }
    else
    {
        int iX = ((SRect&)m_rcClient).GetWidth() / 2 + m_rcClient.left - 4;
        int iY = ((SRect&)m_rcClient).GetHeight() / 2 + m_rcClient.top - 2;
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 4, 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawVLineRGBA(iX, iY + 1, 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 4, iY + 3, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 5, iY + 2, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 6, iY + 1, m_cColors[1].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 3, 3, m_cColors[2].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 2, 4, m_cColors[2].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 5, m_cColors[2].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY, 5, m_cColors[0].GetARGB());
    }
}

CShipSysText::CShipSysText(const CStr& rcName)
{
    Init();
    m_cText = rcName.Str();
}

// FUNCTION: AOA_2_8_0 0x42c410
// ?Init@CShipSysText@@UAEXXZ
void CShipSysText::Init()
{
    m_cColors.Set(2, NULL);
    m_cColors[0].SetRGB(0x0a, 0x0a, 0x0a);
    m_cColors[1].SetRGB(0x38, 0x35, 0x29);
    SetBorder(3, 2, NULL);
    SetFont("Tahoma", 8, 0);
    m_iCharExtra = 1;
    m_bShowTail = false;
    SetPadding(1, 1);
    SetTextColor(SGfxColor(0x98, 0x90, 0x6f));
}

// FUNCTION: AOA_2_8_0 0x42c520
// ?DrawBackground@CShipSysText@@UAE_NXZ
bool CShipSysText::DrawBackground()
{
    if (m_sBorder.m_bOn)
    {
        // a border with its corners cut off
        int iX = m_rcFrame.left;
        int iY = m_rcFrame.top;
        int iHeight = ((SRect&)m_rcFrame).GetHeight();
        m_pcSurface->DrawVLineRGBA(iX, iY + 1, iHeight - 2, m_cColors[1].GetARGB());
        m_pcSurface->DrawVLineRGBA(iX + 1, iY, iHeight, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 2, iY + 1, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iX + 2, m_rcFrame.bottom - 1, m_cColors[1].GetARGB());
        int iRight = m_rcFrame.right;
        m_pcSurface->DrawVLineRGBA(iRight, iY + 1, iHeight - 2, m_cColors[1].GetARGB());
        m_pcSurface->DrawVLineRGBA(iRight - 1, iY, iHeight, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iRight - 2, iY + 1, m_cColors[1].GetARGB());
        m_pcSurface->DrawPixelRGBA(iRight - 2, m_rcFrame.bottom - 1, m_cColors[1].GetARGB());
        iX = m_rcFrame.left;
        int iWidth = ((SRect&)m_rcFrame).GetWidth();
        m_pcSurface->DrawHLineRGBA(iX + 2, iY, iWidth - 4, m_cColors[1].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 2, m_rcFrame.bottom, iWidth - 4, m_cColors[1].GetARGB());
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x42c830
// ?ClearDirty@CShipSysText@@UAE_NXZ
bool CShipSysText::ClearDirty()
{
    if (!m_bDirty)
        return true;
    m_pcSurface->BlendRect(&m_rcClient, m_cColors[0].GetARGB());
    return CGfxTxtWin::ClearDirty();
}

// FUNCTION: AOA_2_8_0 0x42c8a0
// ??0CShipSysBarFrame@@QAE@PAVCShipSystem@@@Z
CShipSysBarFrame::CShipSysBarFrame(CShipSystem* pcSystem)
    : m_cUnk1a0(true)
{
    Setup();
    CShipSysView::SetLinker(pcSystem, 0);
}

// FUNCTION: AOA_2_8_0 0x42ca60
// ?Setup@CShipSysBarFrame@@QAEXXZ
void CShipSysBarFrame::Setup()
{
    memset(&m_sState, 0, sizeof(m_sState));
    m_pcPowerBar = NULL;
    m_cColors.Set(6, NULL);
    m_cColors[0].SetRGB(0x0a, 0x0a, 0x0a);
    m_cColors[1].SetRGB(0x38, 0x35, 0x29);
    m_cColors[2].SetRGB(0x43, 0x4d, 0x5c);
    m_cColors[4].SetRGB(0x98, 0x90, 0x6f);
    m_cColors[3].SetRGB(0x7a, 0x74, 0x59);
    m_cColors[5].SetRGB(0x00, 0x5a, 0x5a);
    m_cParts.Set(ceNumParts, NULL);
    m_cParts.Fill(0);
    m_cWidths.Set(ceNumWidths, NULL);
    m_cWidths[ceWidthName] = 45;
    m_cWidths[ceWidthOrder] = 22;
    m_cWidths[ceGapName] = 2;
    m_cWidths[ceGapBar] = 3;
    m_cWidths[ceGapOrder] = 1;
    m_cWidths[ceGapBtn1] = 2;
    m_cWidths[ceGapBtn2] = 4;
    m_cWidths[ceWidthBtn] = 8;
    m_iUnk164 = 60;
    SetBorder(3, 0, 0, 0, &SGfxColor(0, 0, 0));
    m_bCanFocus = true;
    m_bDragX = false;
    m_bDragY = false;
    SetSizable(true, false);
    m_bRedrawOnFocus = true;
    ClearBackColor();
}

// FUNCTION: AOA_2_8_0 0x42b860
// ??1CShipSysArrowBtn@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x42c3a0
// ??1CShipSysText@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x42cc10
// ??1CShipSysBarFrame@@UAE@XZ
CShipSysBarFrame::~CShipSysBarFrame()
{
}

// FUNCTION: AOA_2_8_0 0x42cd20
// ?InitParts@CShipSysBarFrame@@UAEXXZ
void CShipSysBarFrame::InitParts()
{
    const int iNameSize = 32;
    const int iNamePadX = 3, iNamePadY = 1, iOrderPadX = 2, iOrderPadY = 0;
    CShipSysText* pcText = new CShipSysText("Name");
    SetPart(cePartName, pcText);
    CStr cName(iNameSize);
    GetLinkToBase()->AddTypeName(cName, true);
    pcText->Printf("%s", cName.Str());
    pcText->SetPadding(iNamePadX, iNamePadY);
    CShipSysBar* pcBar = new CShipSysBar("Stats", GetLinkToBase());
    pcBar->InitDividers();
    pcBar->SetPowerBar(m_pcPowerBar);
    SetPart(cePartBar, pcBar);
    pcText = new CShipSysText("Order");
    SetPart(cePartOrder, pcText);
    pcText->SetPadding(iOrderPadX, iOrderPadY);
    pcText->SetRow(0, "-");
    CShipSysArrowBtn* pcBtn = new CShipSysArrowBtn("Order Up Btn", true);
    SetPart(cePartUp, pcBtn);
    pcBtn->SetMode(true, false);
    pcBtn->Hide();
    pcBtn = new CShipSysArrowBtn("Order Down Btn", false);
    SetPart(cePartDown, pcBtn);
    pcBtn->SetMode(true, false);
    pcBtn->Hide();
    for (int i = 0; i < ceNumParts; i++)
    {
        AddChild(m_cParts[i], true);
        GetPart(i)->ClearBackColor();
        GetPart(i)->SetDrag(false, false);
        GetPart(i)->Show();
    }
    Unfocus(true);
}

// FUNCTION: AOA_2_8_0 0x42d1f0
// ?OnUpdate@CShipSysBarFrame@@UAEXH@Z
void CShipSysBarFrame::OnUpdate(int iWhat)
{
#line 399
    AOA_ASSERT(GetLinkToBase());
    switch (iWhat)
    {
    case 0:
        OnUpdate(1);
        break;
    case 1:
        {
            SShipSystemState sState;
            GetLinkToBase()->GetState(&sState);
            OnState(&sState);
        }
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x42d270
// ?OnState@CShipSysBarFrame@@UAEXPAUSShipSystemState@@@Z
void CShipSysBarFrame::OnState(SShipSystemState* psState)
{
    m_sState = *psState;
}

// FUNCTION: AOA_2_8_0 0x42d290
// ?OnChildPressed@CShipSysBarFrame@@UAEXPAVCGfxWinBase@@@Z
void CShipSysBarFrame::OnChildPressed(CGfxWinBase* pcChild)
{
    CShipSysMgrWin* pcMgr = (CShipSysMgrWin*)m_pcParent;
    if (pcChild == m_cParts[cePartUp])
    {
        if (((CGfxWinBtn*)pcChild)->m_bDown)
            pcMgr->MoveFrame(this, 0);
    }
    else if (pcChild == m_cParts[cePartDown])
    {
        if (((CGfxWinBtn*)pcChild)->m_bDown)
            pcMgr->MoveFrame(this, 1);
    }
}

// FUNCTION: AOA_2_8_0 0x42d2e0
// ?SetRange@CShipSysBarFrame@@QAEXMM@Z
void CShipSysBarFrame::SetRange(float fMin, float fMax)
{
    m_fMin = fMin;
    m_fMax = fMax;
    CShipSysBar* pcBar = GetBar();
    if (pcBar)
    {
        pcBar->m_fMin = fMin;
        pcBar->m_fMax = fMax;
    }
}

// FUNCTION: AOA_2_8_0 0x42d320
// ?Focus@CShipSysBarFrame@@UAEXXZ
void CShipSysBarFrame::Focus()
{
    CGfxWinBase::Focus();
    m_cParts[cePartUp]->Show();
    m_cParts[cePartDown]->Show();
}

// FUNCTION: AOA_2_8_0 0x42d350
// ?Unfocus@CShipSysBarFrame@@UAEX_N@Z
void CShipSysBarFrame::Unfocus(bool bChildOnly)
{
    CGfxWinBase::Unfocus(bChildOnly);
    m_cParts[cePartUp]->Hide();
    m_cParts[cePartDown]->Hide();
}

// FUNCTION: AOA_2_8_0 0x42d380
// ?DrawBackground@CShipSysBarFrame@@UAE_NXZ
bool CShipSysBarFrame::DrawBackground()
{
    if (m_bFocused && m_bRedrawOnFocus && m_bCanFocus)
    {
        // brackets around the name and the bar
        int iX = m_rcFrame.left;
        int iY = m_rcFrame.top + 1;
        int iHeight = ((SRect&)m_rcFrame).GetHeight() - 6;
        m_pcSurface->DrawHLineRGBA(iX + 1, iY, 2, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX, iY + 1, 2, m_cColors[3].GetARGB());
        m_pcSurface->DrawVLineRGBA(iX, iY + 2, iHeight, m_cColors[3].GetARGB());
        int iRight = m_rcFrame.right - m_cWidths[ceWidthBtn] - m_cWidths[ceGapBtn2] + 1;
        m_pcSurface->DrawHLineRGBA(iRight, iY, 2, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iRight + 1, iY + 1, 2, m_cColors[3].GetARGB());
        m_pcSurface->DrawVLineRGBA(iRight + 2, iY + 2, iHeight, m_cColors[3].GetARGB());
        iY += iHeight + 2;
        m_pcSurface->DrawHLineRGBA(iX, iY, 2, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iX + 1, iY + 1, 2, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iRight + 1, iY, 2, m_cColors[3].GetARGB());
        m_pcSurface->DrawHLineRGBA(iRight, iY + 1, 2, m_cColors[3].GetARGB());
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x42d680
// ?ClearDirty@CShipSysBarFrame@@UAE_NXZ
bool CShipSysBarFrame::ClearDirty()
{
    if (m_bDirty)
    {
        // lines between the parts
        int iX = m_rcClient.left;
        int iY = m_rcClient.top + 3;
        int iHeight = ((SRect&)m_rcClient).GetHeight() - 6;
        m_pcSurface->DrawVLineRGBA(iX, iY, iHeight, m_cColors[2].GetARGB());
        iX += m_cWidths[ceGapName] + m_cWidths[ceWidthName];
        m_pcSurface->DrawVLineRGBA(iX + 1, iY, iHeight, m_cColors[2].GetARGB());
        iX += m_cWidths[ceGapBar] + ((SRect&)m_cParts[cePartBar]->m_rcWin).GetWidth() + m_cWidths[ceGapOrder] + m_cWidths[ceWidthOrder];
        m_pcSurface->DrawVLineRGBA(iX + 1, iY, iHeight, m_cColors[2].GetARGB());
    }
    m_bDirty = false;
    return true;
}

// FUNCTION: AOA_2_8_0 0x42d7d0
// ?SetSize@CShipSysBarFrame@@UAE_NHH_N@Z
bool CShipSysBarFrame::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    // the bar gets what the others leave
    int iRest = iWidth - m_sBorder.left - m_sBorder.right;
    for (int i = 0; i < ceNumWidths; i++)
        iRest -= m_cWidths[i];
    if (!CGfxWinBase::SetSize(iWidth, iHeight, bRedraw))
        return false;
    int iY = m_sBorder.top;
    int iX = m_cWidths[ceGapName];
    m_cParts[cePartName]->SetScreenPos(iX, iY, true);
    m_cParts[cePartName]->SetSize(m_cWidths[ceWidthName], ((SRect&)m_rcClient).GetHeight(), true);
    iX += m_cWidths[ceWidthName] + m_cWidths[ceGapBar];
    m_cParts[cePartBar]->SetScreenPos(iX, iY, true);
    m_cParts[cePartBar]->SetSize(iRest, ((SRect&)m_rcClient).GetHeight(), true);
    iX += iRest + m_cWidths[ceGapOrder];
    m_cParts[cePartOrder]->SetScreenPos(iX, iY + 1, true);
    m_cParts[cePartOrder]->SetSize(m_cWidths[ceWidthOrder], ((SRect&)m_rcClient).GetHeight() - 3, true);
    iX += m_cWidths[ceWidthOrder] + m_cWidths[ceGapBtn2] + m_cWidths[ceGapBtn1];
    int iBtnHeight = (((SRect&)m_rcClient).GetHeight() - 2) / 2;
    m_cParts[cePartUp]->SetScreenPos(iX, iY + 1, true);
    m_cParts[cePartUp]->SetSize(m_cWidths[ceWidthBtn], iBtnHeight, true);
    m_cParts[cePartDown]->SetScreenPos(iX, m_rcWin.bottom - m_rcWin.top - m_sBorder.bottom - iBtnHeight, true);
    m_cParts[cePartDown]->SetSize(m_cWidths[ceWidthBtn], iBtnHeight, true);
    SShipSystemState sState;
    if (GetLinkToBase())
        GetLinkToBase()->GetState(&sState);
    OnState(&sState);
    return true;
}

// FUNCTION: AOA_2_8_0 0x42d9e0
// ?SetOrder@CShipSysBarFrame@@QAEXH@Z
void CShipSysBarFrame::SetOrder(int iOrder)
{
    CGfxTxtWin* pcText = (CGfxTxtWin*)m_cParts[cePartOrder];
    char szOrder[4] = { 0, 0, 0, 0 };
    sprintf(szOrder, "%2d", iOrder);
    pcText->SetRow(0, szOrder);
}

// SYNTHETIC: AOA_2_8_0 0x42b840
// ??_GCShipSysArrowBtn@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x42c380
// ??_GCShipSysText@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x42c880
// ??_GCShipSysBarFrame@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x42eeb0
// ?DrawHover@CShipSysArrowBtn@@UAEXXZ

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x42da30
// ??_ECShipSysBarFrame@@WBCM@AEPAXI@Z
