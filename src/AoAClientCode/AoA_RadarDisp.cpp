#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_RadarDisp.cpp"
// AoAClientCode\AoA_RadarDisp.cpp: the radar and the range bar beside it.
// Placeholder names except where the header says otherwise.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "GfxObj.hpp"
#include "AoA_RadarDisp.hpp"
#include "AoAScene.h"
#include "AoA_Notify.hpp"
#include "PlayerLoginInfo.hpp"
#include "AoA_DispMgr.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "Point.hpp"

bool CRangeDisplay::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    if (m_pcImgFrame && m_pcImgFrame->m_bLocked)
    {
        iWidth = m_pcImgFrame->m_dwSurfWidth;
        iHeight = m_pcImgFrame->m_dwSurfHeight;
    }
    return CGfxWinBase::SetSize(iWidth, iHeight, bRedraw);
}

// FUNCTION: AOA_2_8_0 0x4145c0
// ??0CRadarDisplay@@QAE@XZ
CRadarDisplay::CRadarDisplay()
{
    m_pcImgFrame = NULL;
    m_pcArena = NULL;
    SetFont(CStr("Tahoma"), 9, 5);
    GetFont()->SetBold(true);
    SetSizable(false, false);
    m_abUnk1d4.SetGrowBy(1);
    m_abUnk1d4.SetSize(11);
    m_abUnk1d4.Fill(true);
    m_apcBtns.SetGrowBy(1);
    m_apcBtns.SetSize(ceNumBtns);
    CStr cName((unsigned int)32);
    for (unsigned int i = 0; i < m_apcBtns.GetCount(); i++)
    {
        cName.Format("RdrDispBtn%d", i);
        m_apcBtns[i] = new CGfxWinBtn(cName);
        AddChild(m_apcBtns[i], true);
        m_apcBtns[i]->SetMode(false, true);
        m_apcBtns[i]->AddListener(this, this);
        m_apcBtns[i]->SetSize(7, 10, true);
        m_apcBtns[i]->SetHasHover(true);
        m_apcBtns[i]->Press();
        // the disposition it stands for
        switch (i)
        {
        case 0: m_apcBtns[i]->SetTag(5); break;
        case 1: m_apcBtns[i]->SetTag(1); break;
        case 2: m_apcBtns[i]->SetTag(2); break;
        case 3: m_apcBtns[i]->SetTag(3); break;
        case 4: m_apcBtns[i]->SetTag(4); break;
        default: m_apcBtns[i]->SetTag(0); break;
        }
    }
    m_sBtnEdge.m_sColor.SetRGB(0x65, 0x62, 0x5d);
    m_sBtnCorner.m_sColor.SetRGB(0x56, 0x53, 0x4f);
    m_sBtnLight.m_sColor.SetRGB(0x65, 0x62, 0x5d);
    m_sUnk158.m_sColor.SetRGB(0x53, 0x50, 0x4c);
    m_sUnk160.m_sColor.SetRGB(0x96, 0x96, 0x96);
}

// SYNTHETIC: AOA_2_8_0 0x414990
// ??_GCRadarDisplay@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4149b0
// ??1CRadarDisplay@@UAE@XZ
CRadarDisplay::~CRadarDisplay()
{
}

// FUNCTION: AOA_2_8_0 0x414a60
// ?UpdateBtns@CRadarDisplay@@QAEXXZ
void CRadarDisplay::UpdateBtns()
{
    for (unsigned int i = 0; i < m_apcBtns.GetCount(); i++)
    {
        if (g_cDispMgr.m_cInfos.m_pacList[m_apcBtns[i]->GetTag()].m_bShown)
            m_apcBtns[i]->Press();
        else
            m_apcBtns[i]->Release();
    }
}

// FUNCTION: AOA_2_8_0 0x414ab0
// ?DrawBackground@CRadarDisplay@@UAE_NXZ
bool CRadarDisplay::DrawBackground()
{
    CDxSurface* pcImage = m_pcImgFrame;
    if (pcImage)
    {
        pcImage->m_bOpaque = false;
        POINT pt = { 0, 0 };
        pcImage->Blit(m_pcSurface, &pt, NULL);
        pcImage->m_bOpaque = true;
    }
    else
        m_pcSurface->FillArea(0);
    m_pcSurface->Fill(&m_rcBtns, 0);
    return true;
}

// FUNCTION: AOA_2_8_0 0x414b30
// ?ClearDirty@CRadarDisplay@@UAE_NXZ
bool CRadarDisplay::ClearDirty()
{
    if (!m_bDirty)
        return true;
    DrawShips();
    m_bDirty = true;
    return true;
}

// FUNCTION: AOA_2_8_0 0x414b50
// ?SetSize@CRadarDisplay@@UAE_NHH_N@Z
bool CRadarDisplay::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    if (m_pcImgFrame && m_pcImgFrame->m_bLocked)
    {
        iWidth = m_pcImgFrame->m_dwSurfWidth;
        iHeight = m_pcImgFrame->m_dwSurfHeight;
    }
    return CGfxWinBase::SetSize(iWidth, iHeight, bRedraw);
}

// FUNCTION: AOA_2_8_0 0x414ba0
// ?SetGfxEngine@CRadarDisplay@@UAEXPAX@Z
void CRadarDisplay::SetGfxEngine(void* pcGfxEngine)
{
    if (m_pcGfxEngine)
        return;
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    CStr cFile("hud.aoa");
    CDataHandler cData(cFile.m_pcStr, 0);
    if (!cData.IsValid())
    {
        g_cLog.Printf("ERROR[CRadarDisplay]: unable to locate <%s>", cFile.Str());
        return;
    }
    CStr cName("rdr1_24.tga");
    CDx7Api* pcEngine = (CDx7Api*)pcGfxEngine;
    DWORD dwId = pcEngine->GetImageMgr()->LoadPicture(cName.m_pcStr, 0, 1, 0);
    CDxSurface* pcImage = pcEngine->GetImageMgr()->GetSurface(dwId, NULL);
    m_pcImgFrame = pcImage;
    SetSize(pcImage->GetSurfWidth(), pcImage->GetSurfHeight(), true);
    pcImage->SetTransparencyColor(0, 0, 0);
    m_rcUnk178.SetPos(78, 82);
    m_rcUnk178.SetSize(11, 7);
    m_rcBtns.SetPos(94, 80);
    m_rcBtns.SetSize(45, 10);
    m_rcFront.SetPos(3, 3);
    m_rcFront.SetSize(87, 86);
    m_rcSide.SetPos(96, 18);
    m_rcSide.SetSize(57, 56);
    SetPoint(m_ptFront, (m_rcFront.GetWidth() >> 1) + m_rcFront.left,
        (m_rcFront.GetHeight() >> 1) + m_rcFront.top);
    SetPoint(m_ptSide, (m_rcSide.GetWidth() >> 1) + m_rcSide.left,
        (m_rcSide.GetHeight() >> 1) + m_rcSide.top);
    m_iFrontRadius = 32;
    m_iSideRadius = (m_rcSide.GetWidth() >> 1) - 2;
    m_iRingWidth = (m_rcFront.GetWidth() >> 1) - 34;
    for (unsigned int i = 0; i < m_apcBtns.GetCount(); i++)
    {
        m_apcBtns[i]->SetScreenPos(i * 9 + m_rcBtns.left, m_rcBtns.top, true);
        m_apcBtns[i]->Show();
    }
}

// FUNCTION: AOA_2_8_0 0x414ee0
// ?SetSurface@CRadarDisplay@@UAEXK@Z
void CRadarDisplay::SetSurface(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::SetSurface(dwArg);
    pcSurface->PackColor(&m_sBtnLight);
    pcSurface->PackColor(&m_sUnk158);
    pcSurface->PackColor(&m_sUnk160);
    pcSurface->PackColor(&m_sBtnEdge);
    pcSurface->PackColor(&m_sBtnCorner);
}

#line 161
// FUNCTION: AOA_2_8_0 0x415220
// ?DrawShips@CRadarDisplay@@QAEXXZ
void CRadarDisplay::DrawShips()
{
    CDxSurface* pcImage = m_pcImgFrame;
    {
        POINT pt;
        SetPoint(pt, m_rcFront.left, m_rcFront.top);
        pcImage->Blit(m_pcSurface, &pt, &m_rcFront);
        SetPoint(pt, m_rcSide.left, m_rcSide.top);
        pcImage->Blit(m_pcSurface, &pt, &m_rcSide);
    }

    DWORD dwCount = g_pcScene->m_dwSlotCount;
    SSceneSlot* pasSlots = g_pcScene->m_pacSlots;
    if (!m_pcArena)
        return;
    CGameShip* pcTarget = NULL;
    int iTarget = -1;
    for (WORD i = 0; i < (WORD)dwCount; i++)
    {
        CGameShip* pcObject = pasSlots[i].m_pShip;
#line 232
        AOA_ASSERT(pcObject);
        int iMode = pcObject->m_iWindowMode;
        DWORD dwNetId = pcObject->m_dwNetId;
        if (m_pcArena->m_pdwWindowTarget[(BYTE)m_pcArena->m_cWindow] == dwNetId)
        {
            pcTarget = pcObject;
            iTarget = i;
        }
        else
        {
            m_pcArena->HasShip(dwNetId);
            g_cDispMgr.DrawMark(pcObject->m_iBlipType, iMode, m_pcSurface, pasSlots[i].m_wX, pasSlots[i].m_wY);
        }
    }
    if (pcTarget)
    {
        // a frame around the mark of the target
        int iX = pasSlots[iTarget].m_wX;
        int iY = pasSlots[iTarget].m_wY;
        DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[pcTarget->m_iWindowMode].m_asColors[0].m_dwPacked;
        int iShort = 3;         // lengths of the lines, centered on the mark
        int iMiddle = 5;
        int iLong = 7;
        m_pcSurface->DrawVLine(iX + 4 - iLong, iY - 3, iLong, 1);
        m_pcSurface->DrawVLine(iX + 3, iY - 3, iLong, 1);
        m_pcSurface->DrawHLine(iX - 2, iY - 3, iMiddle, 1);
        m_pcSurface->DrawHLine(iX - 2, iY + 3, iMiddle, 1);
        m_pcSurface->DrawVLine(iX + 2 - iShort, iY - 1, iShort, 1);
        m_pcSurface->DrawVLine(iX + 1, iY - 1, iShort, 1);
        m_pcSurface->DrawVLine(iX, iY + 3 - iMiddle, iMiddle, 1);
        m_pcSurface->DrawVLine(iX - 2, iY + 3 - iMiddle, iMiddle, dwColor);
        m_pcSurface->DrawVLine(iX + 2, iY + 3 - iMiddle, iMiddle, dwColor);
        m_pcSurface->DrawPixel(iX - 1, iY - 2, dwColor);
        m_pcSurface->DrawPixel(iX + 1, iY - 2, dwColor);
        m_pcSurface->DrawPixel(iX - 1, iY + 2, dwColor);
        m_pcSurface->DrawPixel(iX + 1, iY + 2, dwColor);
        m_pcSurface->DrawPixel(iX, iY, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x415530
// ?OnPress@CRadarDisplay@@UAEXK@Z
void CRadarDisplay::OnPress(unsigned long dwTag)
{
    if (dwTag <= ceMaxDisposition)
        g_cDispMgr.m_cInfos.m_pacList[dwTag].m_bShown = true;
}

// FUNCTION: AOA_2_8_0 0x415550
// ?OnRelease@CRadarDisplay@@UAEXK@Z
void CRadarDisplay::OnRelease(unsigned long dwTag)
{
    if (dwTag <= ceMaxDisposition)
        g_cDispMgr.m_cInfos.m_pacList[dwTag].m_bShown = false;
}

// FUNCTION: AOA_2_8_0 0x415570
// ?OnDrawState0@CRadarDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRadarDisplay::OnDrawState0(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
    if (dwTag > ceMaxDisposition)
        return;
    OnDrawState1(dwTag, pcSurface, prcClient);
    int iX = prcClient->left + 2;
    int iY = prcClient->bottom - 6;
    DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[dwTag].m_asColors[0].m_dwPacked;
    pcSurface->DrawPixel(iX + 1, iY, m_sBtnEdge.m_dwPacked);
    pcSurface->DrawHLine(iX, iY - 1, 3, dwColor);
    pcSurface->DrawHLine(iX, iY - 2, 3, m_sBtnLight.m_dwPacked);
}

// FUNCTION: AOA_2_8_0 0x4155f0
// ?OnDrawState2@CRadarDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRadarDisplay::OnDrawState2(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
    if (dwTag > ceMaxDisposition)
        return;
    int iX = prcClient->left + 1;
    int iY = prcClient->bottom - 1;
    DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[dwTag].m_asColors[0].m_dwPacked;
    pcSurface->DrawHLine(iX, iY - 1, prcClient->right - prcClient->left - 1, dwColor);
    pcSurface->DrawPixel(iX, iY - 2, dwColor);
    pcSurface->DrawPixel(iX + 4, iY - 2, dwColor);
    pcSurface->DrawPixel(iX + 1, iY - 3, dwColor);
    pcSurface->DrawPixel(iX + 3, iY - 3, dwColor);
    pcSurface->DrawPixel(iX + 2, iY - 4, dwColor);
}

// FUNCTION: AOA_2_8_0 0x4156a0
// ?OnDrawState1@CRadarDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRadarDisplay::OnDrawState1(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
    if (dwTag > ceMaxDisposition)
        return;
    int iX = prcClient->left + 1;
    int iWidth = prcClient->right - prcClient->left - 1;
    int iY = prcClient->bottom - 1;
    int iSize = 5;
    pcSurface->DrawHLine(iX + 1, iY, iWidth - 2, m_sBtnEdge.m_dwPacked);
    pcSurface->DrawPixel(iX, iY, m_sBtnCorner.m_dwPacked);
    pcSurface->DrawPixel(iX + iSize - 1, iY, m_sBtnCorner.m_dwPacked);
    pcSurface->DrawHLine(iX, iY - 1, iWidth, m_sBtnEdge.m_dwPacked);
    pcSurface->DrawHLine(iX + 1, iY + 3 - iSize, iWidth - 2, g_cDispMgr.m_cInfos.m_pacList[dwTag].m_asColors[0].m_dwPacked);
    pcSurface->DrawPixel(iX, iY - 2, m_sBtnEdge.m_dwPacked);
    pcSurface->DrawPixel(iX + iSize - 1, iY - 2, m_sBtnEdge.m_dwPacked);
    pcSurface->DrawPixel(iX + 1, iY - 3, m_sBtnEdge.m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY - 3, g_cDispMgr.m_cInfos.m_pacList[dwTag].m_asColors[0].m_dwPacked);
    pcSurface->DrawPixel(iX + 3, iY - 3, m_sBtnEdge.m_dwPacked);
    pcSurface->DrawPixel(iX + 2, iY - 4, m_sBtnEdge.m_dwPacked);
    iX = prcClient->left + 2;
    iY = prcClient->bottom - 6;
    pcSurface->DrawPixel(iX + 1, iY, 0);
    pcSurface->DrawHLine(iX, iY - 1, 3, 0);
    pcSurface->DrawHLine(iX, iY - 2, 3, 0);
}

// FUNCTION: AOA_2_8_0 0x415830
// ??0CRangeDisplay@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x415ae0
// ??_GCRangeDisplay@@UAEPAXI@Z
CRangeDisplay::CRangeDisplay()
{
    m_pcImgFrame = NULL;
    m_dwText = 0;
    m_bHeld = false;
    m_iNear = 0;
    m_iFar = 60000;
    SetSizable(false, false);
    m_adwCounts.SetGrowBy(1);
    m_pcImgFrame = new CDxSurface;
    m_apcBtns.SetGrowBy(1);
    m_apcBtns.SetSize(ceNumBtns);
    CStr cName((unsigned int)32);
    for (int i = 0; i < ceNumBtns; i++)
    {
        cName.Format("RangeDispBtn%d", i);
        m_apcBtns[i] = new CGfxWinBtn(cName);
        AddChild(m_apcBtns[i], true);
    }
    m_cColors.SetGrowBy(1);
    m_cColors.SetSize(ceNumColors);
    m_cColors[ceFarFill].m_sColor.Set(0xa0, 0xff, 0xbf, 0xff);
    m_cColors[ceFarEdge].m_sColor.SetRGB(0x69, 0xa7, 0x7d);
    m_cColors[ceFarLine].m_sColor.SetRGB(0x25, 0x3c, 0x2c);
    m_cColors[ceNearFill].m_sColor.Set(0xa0, 0xab, 0xff, 0xff);
    m_cColors[ceNearEdge].m_sColor.SetRGB(0x74, 0x7c, 0xb9);
    m_cColors[ceNearLine].m_sColor.SetRGB(0x29, 0x2c, 0x42);
    m_sUnk14c.m_sColor.SetRGB(0xa2, 0xfa, 0xbb);
    m_iFarPos = 0;
    m_iNearPos = 0;
    m_iMaxRange = 200000;
}

// FUNCTION: AOA_2_8_0 0x415b00
// ??1CRangeDisplay@@UAE@XZ
CRangeDisplay::~CRangeDisplay()
{
    if (m_pcImgFrame)
    {
        delete m_pcImgFrame;
        m_pcImgFrame = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x415c00
// ?DrawBackground@CRangeDisplay@@UAE_NXZ
bool CRangeDisplay::DrawBackground()
{
    CDxSurface* pcImage = m_pcImgFrame;
    if (pcImage)
    {
        pcImage->m_bOpaque = false;
        POINT pt = { 0, 0 };
        pcImage->Blit(m_pcSurface, &pt, NULL);
        pcImage->m_bOpaque = true;
    }
    else
        m_pcSurface->FillArea(0);
    m_dwGround = m_pcImgFrame->GetPixel(m_rcBar.left + 2, m_rcBar.top + 2);
    return true;
}

// FUNCTION: AOA_2_8_0 0x415c80
// ?ClearDirty@CRangeDisplay@@UAE_NXZ
bool CRangeDisplay::ClearDirty()
{
    if (!m_bDirty)
        return true;
    m_pcSurface->Fill(&m_rcBar, m_dwGround);
    m_pcSurface->DrawHLine(m_rcBar.left, m_iFarPos, m_rcBar.GetWidth(),
        m_apcBtns[ceFar]->m_bHover ? m_cColors[ceFarFill].m_dwPacked : m_cColors[ceFarLine].m_dwPacked);
    m_pcSurface->DrawHLine(m_rcBar.left, m_iNearPos, m_rcBar.GetWidth(),
        m_apcBtns[ceNear]->m_bHover ? m_cColors[ceNearFill].m_dwPacked : m_cColors[ceNearLine].m_dwPacked);
    DrawShips();
    if (m_bHeld && m_dwText)
    {
        if (m_apcBtns[ceFar]->m_bDown)
        {
            POINT pt;
            pt.x = m_rcWin.left - 2;
            pt.y = m_rcWin.top + m_iFarPos - 2;
            g_pcGfx->m_pTextMgr->PlaceNumber(0, m_dwText, m_iFar, m_cColors[ceFarFill].m_sColor.GetARGB(), 0x10, &pt, false, 1);
        }
        else if (m_apcBtns[ceNear]->m_bDown)
        {
            POINT pt;
            pt.x = m_rcWin.left - 2;
            pt.y = m_rcWin.top + m_iNearPos - 6;
            g_pcGfx->m_pTextMgr->PlaceNumber(0, m_dwText, m_iNear, m_cColors[ceNearFill].m_sColor.GetARGB(), 0x10, &pt, false, 1);
        }
    }
    m_bDirty = true;
    return true;
}

// FUNCTION: AOA_2_8_0 0x415e50
// ?MouseHit@CRangeDisplay@@UAEPAVCGfxWinBase@@PAVCGameWndMgr@@@Z
CGfxWinBase* CRangeDisplay::MouseHit(CGameWndMgr* pcMouse)
{
    m_bHeld = pcMouse->m_sButtons.m_bLeft == 1;
    return CGfxWinBase::MouseHit(pcMouse);
}

// FUNCTION: AOA_2_8_0 0x415e70
// ?SetGfxEngine@CRangeDisplay@@UAEXPAX@Z
void CRangeDisplay::SetGfxEngine(void* pcGfxEngine)
{
    if (m_pcGfxEngine)
        return;
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    CStr cFile("hud.aoa");
    CDataHandler cData(cFile.m_pcStr, 0);
    if (!cData.IsValid())
    {
        g_cLog.Printf("ERROR[CRangeDisplay]: unable to locate <%s>", cFile.Str());
        return;
    }
    CStr cName("dist2_24.tga");
    char* pcData = cData.GetEntry(cName.Str(), NULL);
    if (!pcData)
    {
        g_cLog.Printf("ERROR[CRangeDisplay]: unable to locate [%s] from [%s]", cName.Str(), cFile.Str());
        return;
    }
    CDxSurface* pcImage = m_pcImgFrame;
    pcImage->SetName(cName.m_pcStr);
    bool bLoaded = pcImage->LoadFile((const char*)pcData, true, false);
    delete pcData;
    if (!bLoaded)
    {
        g_cLog.Printf("ERROR[CRangeDisplay]: unable to create Range win frame");
        pcImage->Free();
        return;
    }
    SetSize(pcImage->GetSurfWidth(), pcImage->GetSurfHeight(), true);
    pcImage->SetTransparencyColor(0, 0, 0);
    m_rcBar.SetPos(3, 5);
    m_rcBar.SetSize(14, 68);
    m_rcBtns.SetPos(4, 5);
    m_rcBtns.SetSize(28, 68);
    m_iOverlap = 13;
    m_adwCounts.SetSize(m_rcBar.GetHeight());

    CGfxWinBtn* pcBtn = m_apcBtns[ceFar];
    pcBtn->SetSize(m_rcBtns.GetWidth(), 7, true);
    pcBtn->SetLimitsY(m_rcBtns.top, m_rcBtns.bottom - 7);
    pcBtn->SetOffset(0, m_apcBtns[ceFar]->m_rcWin.GetHeight() - 4);
    pcBtn->SetScreenPos(m_rcBtns.left, m_rcBtns.top + GetRangePos(m_iFar, m_rcBtns.GetHeight()), true);
    pcBtn->AddListener(this, this);
    pcBtn->SetListener(this);
    pcBtn->SetTakesMouse(true);
    pcBtn->SetDrag(false, true);
    pcBtn->SetHasHover(true);
    pcBtn->Show();
    m_iFarPos = pcBtn->m_rcWin.GetTop() + pcBtn->m_iOffY;

    pcBtn = m_apcBtns[ceNear];
    pcBtn->SetLimitsY(m_rcBtns.top + 7, m_rcBtns.bottom);
    pcBtn->SetOffset(0, 3);
    pcBtn->SetScreenPos(m_rcBtns.left, m_rcBtns.top + GetRangePos(m_iNear, m_rcBtns.GetHeight()), true);
    pcBtn->AddListener(this, this);
    pcBtn->SetListener(this);
    pcBtn->SetDrag(false, true);
    pcBtn->SetTakesMouse(true);
    pcBtn->SetHasHover(true);
    pcBtn->SetSize(m_rcBtns.GetWidth(), 7, true);
    pcBtn->Show();
    m_iNearPos = pcBtn->m_rcWin.GetTop() + pcBtn->m_iOffY;

    CDxTextMgr* pcTextMgr = ((CDx7Api*)pcGfxEngine)->m_pTextMgr;
    m_dwText = pcTextMgr->CreateText("200000", 3, 0, 0);
    OnChildMoved(NULL, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x416450
// ?SetRange@CRangeDisplay@@QAEXHH@Z
void CRangeDisplay::SetRange(int iNear, int iFar)
{
    m_iNear = iNear;
    m_iFar = iFar;
    CGfxWinBtn* pcBtn = m_apcBtns[ceFar];
    pcBtn->SetScreenPos(m_rcBtns.left, m_rcBtns.top + GetRangePos(iFar, m_rcBtns.GetHeight()), false);
    pcBtn = m_apcBtns[ceNear];
    pcBtn->SetScreenPos(m_rcBtns.left, m_rcBtns.top + GetRangePos(iNear, m_rcBtns.GetHeight()), false);
}

// FUNCTION: AOA_2_8_0 0x416550
// ?SetSurface@CRangeDisplay@@UAEXK@Z
void CRangeDisplay::SetSurface(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::SetSurface(dwArg);
    pcSurface->PackColor(&m_sUnk14c);
    for (int i = 0; i < ceNumColors; i++)
        pcSurface->PackColor(&m_cColors[i]);
}

// FUNCTION: AOA_2_8_0 0x4166c0
// ?DrawShips@CRangeDisplay@@QAEXXZ
void CRangeDisplay::DrawShips()
{
    m_adwCounts.Fill(0);
    int iHalf = (m_rcBar.GetWidth() | 2) >> 1;
    int iHeight = m_rcBar.bottom - m_rcBar.top;
    int iSelfs = g_pcWorld->m_ucMaxPlayers;
    int iMid = (m_rcBar.GetWidth() >> 1) + m_rcBar.left;
    int i;
    int iRange;
    for (i = 1; i < iSelfs; i++)
    {
        CGameShip* pcShip = &g_pcWorld->m_acSelf[i];
        if (!pcShip->m_bActive)
            continue;
        int iMode = pcShip->m_iWindowMode;
        if (!iMode)
            continue;
        CGfxObj* pcLabel = pcShip->m_pLabel;
        if (!pcLabel || !g_cDispMgr.m_cInfos.m_pacList[iMode].m_bShown)
            continue;
        iRange = (int)pcLabel->m_fDist / 10;
        if (iRange > m_iMaxRange)
            iRange = m_iMaxRange;
        double dDiff = sqrt((double)iRange) - sqrt((double)m_iMaxRange);
        int iPos = (int)((dDiff * dDiff) * iHeight / m_iMaxRange);
        m_adwCounts[iPos]++;
        int iCount = m_adwCounts[iPos];
        int iX = iCount & ~1;
        if (iCount & 1)
            iX = -iX;
        if (iCount < iHalf)
            m_pcSurface->DrawPixel(iMid + iX, m_rcBar.top + iPos, g_cDispMgr.m_cInfos.m_pacList[iMode].m_asColors[0].m_dwPacked);
    }
    int iShips = g_pcWorld->m_usMaxObjects;
    for (i = 0; i < iShips; i++)
    {
        CGameShip* pcShip = g_pcWorld->GetShip(i);
        if (!pcShip->m_bActive)
            continue;
        int iMode = pcShip->m_iWindowMode;
        CGfxObj* pcLabel = pcShip->m_pLabel;
        if (!pcLabel || !g_cDispMgr.m_cInfos.m_pacList[iMode].m_bShown)
            continue;
        iRange = (int)pcLabel->m_fDist / 10;
        if (iRange > m_iMaxRange)
            iRange = m_iMaxRange;
        double dDiff = sqrt((double)iRange) - sqrt((double)m_iMaxRange);
        int iPos = (int)((dDiff * dDiff) * iHeight / m_iMaxRange);
        m_adwCounts[iPos]++;
        int iCount = m_adwCounts[iPos];
        int iX = iCount & ~1;
        if (iCount & 1)
            iX = -iX;
        if (iCount < iHalf)
            m_pcSurface->DrawPixel(iMid + iX, m_rcBar.top + iPos, g_cDispMgr.m_cInfos.m_pacList[iMode].m_asColors[0].m_dwPacked);
    }
}

// FUNCTION: AOA_2_8_0 0x4169a0
// ?OnDrawState0@CRangeDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRangeDisplay::OnDrawState0(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
    if (dwTag == m_apcBtns[ceFar]->GetTag())
    {
        int iX = prcClient->left + m_rcBar.GetWidth();
        int iY = prcClient->bottom - 5;
        if (m_iFarPos < (m_rcBtns.GetHeight() >> 2) + m_rcBtns.top)
            iX++;
        pcSurface->DrawPixel(iX + 2, iY, m_cColors[ceFarEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 1, m_cColors[ceFarEdge].m_dwPacked);
        pcSurface->DrawPixel(iX, iY + 2, m_cColors[ceFarEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 3, m_cColors[ceFarEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 3, m_cColors[ceFarEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 3, iY + 2, m_cColors[ceFarEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 3, iY + 1, m_cColors[ceFarEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 1, m_cColors[ceFarFill].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 2, m_cColors[ceFarFill].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 2, m_cColors[ceFarFill].m_dwPacked);
    }
    else if (dwTag == m_apcBtns[ceNear]->GetTag())
    {
        int iX = prcClient->left + m_rcBar.GetWidth();
        int iY = prcClient->top + 2;
        if (m_iNearPos > m_rcBtns.bottom - (m_rcBtns.GetHeight() >> 2))
            iX++;
        pcSurface->DrawPixel(iX + 1, iY, m_cColors[ceNearEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY, m_cColors[ceNearEdge].m_dwPacked);
        pcSurface->DrawPixel(iX, iY + 1, m_cColors[ceNearEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 2, m_cColors[ceNearEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 3, m_cColors[ceNearEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 3, iY + 1, m_cColors[ceNearEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 3, iY + 2, m_cColors[ceNearEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 1, m_cColors[ceNearFill].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 2, m_cColors[ceNearFill].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 1, m_cColors[ceNearFill].m_dwPacked);
    }
}

// FUNCTION: AOA_2_8_0 0x416c40
// ?OnDrawState2@CRangeDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRangeDisplay::OnDrawState2(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
    OnDrawState0(dwTag, pcSurface, prcClient);
}

// FUNCTION: AOA_2_8_0 0x416c60
// ?OnDrawState1@CRangeDisplay@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CRangeDisplay::OnDrawState1(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
    if (dwTag == m_apcBtns[ceFar]->GetTag())
    {
        int iX = prcClient->left + m_rcBar.GetWidth();
        int iY = prcClient->bottom - 5;
        if (m_iFarPos < (m_rcBtns.GetHeight() >> 2) + m_rcBtns.top)
            iX++;
        pcSurface->DrawPixel(iX + 2, iY, m_cColors[ceFarLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 1, m_cColors[ceFarLine].m_dwPacked);
        pcSurface->DrawPixel(iX, iY + 2, m_cColors[ceFarLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 3, m_cColors[ceFarLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 3, m_cColors[ceFarLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 3, iY + 2, m_cColors[ceFarLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 3, iY + 1, m_cColors[ceFarLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 1, m_cColors[ceFarEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 2, m_cColors[ceFarEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 2, m_cColors[ceFarEdge].m_dwPacked);
    }
    else if (dwTag == m_apcBtns[ceNear]->GetTag())
    {
        int iX = prcClient->left + m_rcBar.GetWidth();
        int iY = prcClient->top + 2;
        if (m_iNearPos > m_rcBtns.bottom - (m_rcBtns.GetHeight() >> 2))
            iX++;
        pcSurface->DrawPixel(iX + 1, iY, m_cColors[ceNearLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY, m_cColors[ceNearLine].m_dwPacked);
        pcSurface->DrawPixel(iX, iY + 1, m_cColors[ceNearLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 2, m_cColors[ceNearLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 3, m_cColors[ceNearLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 3, iY + 1, m_cColors[ceNearLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 3, iY + 2, m_cColors[ceNearLine].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 1, m_cColors[ceNearEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 2, iY + 2, m_cColors[ceNearEdge].m_dwPacked);
        pcSurface->DrawPixel(iX + 1, iY + 1, m_cColors[ceNearEdge].m_dwPacked);
    }
}

// FUNCTION: AOA_2_8_0 0x416f00
// ?OnChildMoved@CRangeDisplay@@UAEXPAVCGfxWinBase@@HH@Z
void CRangeDisplay::OnChildMoved(CGfxWinBase* pcChild, int, int)
{
    DWORD dwTag = pcChild ? pcChild->GetTag() : 0;
    // the thumbs push each other along
    if (dwTag == m_apcBtns[ceFar]->GetTag())
    {
        m_iFarPos = m_apcBtns[ceFar]->m_rcWin.top + m_apcBtns[ceFar]->m_iOffY;
        if (m_iFarPos + 3 > m_iNearPos)
        {
            m_apcBtns[ceNear]->MoveTo(0, m_iFarPos - m_iNearPos + 3, true);
            m_iNearPos = m_apcBtns[ceNear]->m_rcWin.top + m_apcBtns[ceNear]->m_iOffY;
        }
    }
    else if (dwTag == m_apcBtns[ceNear]->GetTag())
    {
        m_iNearPos = m_apcBtns[ceNear]->m_rcWin.top + m_apcBtns[ceNear]->m_iOffY;
        if (m_iNearPos - 3 < m_iFarPos)
        {
            m_apcBtns[ceFar]->MoveTo(0, m_iNearPos - m_iFarPos - 3, true);
            m_iFarPos = m_apcBtns[ceFar]->m_rcWin.top + m_apcBtns[ceFar]->m_iOffY;
        }
    }
    int iHeight = m_rcBtns.GetHeight();
    m_iNear = m_apcBtns[ceNear]->m_rcLimits.bottom - m_iNearPos;
    m_iFar = m_apcBtns[ceFar]->m_rcLimits.top - m_iFarPos + iHeight;
    m_iNear = GetPosRange(m_iNear, m_rcBtns.GetHeight());
    m_iFar = GetPosRange(m_iFar, m_rcBtns.GetHeight());
}
