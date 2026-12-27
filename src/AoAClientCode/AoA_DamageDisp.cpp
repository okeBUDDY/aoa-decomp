// AoAClientCode\AoA_DamageDisp.cpp: the window that lists what is left of the
// systems of a ship. Placeholder names except where the header says otherwise.
#include <math.h>
#include "LifeLinker.hpp"
#include "WinTypes.hpp"
#include "ShipSystemsView.hpp"
#include "Str.hpp"
#include "GunSystemData.hpp"
#include "AoA_DamageDisp.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "ClientComm.h"
#include "DxImageMgr.hpp"
#pragma hdrstop
#line 16 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_DamageDisp.cpp"

// FUNCTION: AOA_2_8_0 0x40b3c0
// ??0CDamageDisp@@QAE@XZ
CDamageDisp::CDamageDisp()
{
    m_pcImgFrame = NULL;
    m_bReady = false;
    m_iColsWidth = 50;
    m_pcObject = NULL;
    m_bAdjust = false;
    m_iMax = 0;
    m_iAuto = 0;
    SetFont(CStr("Verdana"), 8, 5);
    AddChild(&m_cTable, false);
    ClearBackColor();
    m_sGroundColor.m_sColor.SetRGB(0x18, 0x1b, 0x26);
    m_cTable.SetText("DamageTable");
    m_cTable.SetBackColor(SGfxColor(10, 10, 10));
    m_cTable.HideHeader();
    m_cTable.SetPadding(2, 0);
    m_cTable.m_bWordWrap = false;
    m_cTable.SetNotify(this);
    m_cTable.Show();
    CGfxSlider& rcSlider = m_cTable.m_cSlider;
    AddChild(&rcSlider, false);
    rcSlider.SetUpSize(5);
    rcSlider.SetDownSize(5);
    rcSlider.SetVisibleParts(true, true, true);
    rcSlider.SetHasHover(true, true, true);

    m_cSliders.SetSize(ceNumSliders);
    m_cSliders.m_pacList[ceAutoPoint].SetText("AutoPointSlider");
    m_cSliders.m_pacList[ceCurrentPoint].SetText("CurrentPointSlider");
    unsigned int i;
    for (i = 0; i < m_cSliders.GetCount(); i++)
    {
        AddChild(&m_cSliders.m_pacList[i], false);
        m_cSliders.m_pacList[i].SetVertical(false);
        m_cSliders.m_pacList[i].SetNotify(this, this);
        m_cSliders.m_pacList[i].ClearBackColor();
        m_cSliders.m_pacList[i].SetVisibleParts(false, true, false);
        m_cSliders.m_pacList[i].Hide();
    }
    m_cSliders.m_pacList[ceAutoPoint].SetHasHover(false, true, false);
    m_cSliders.m_pacList[ceCurrentPoint].SetCanFocus(false);

    m_cBtns.SetSize(ceNumBtns);
    for (i = 0; i < m_cBtns.GetCount(); i++)
    {
        AddChild(&m_cBtns.m_pacList[i], false);
        m_cBtns.m_pacList[i].AddListener(this, NULL);
        m_cBtns.m_pacList[i].SetMode(false, true);
        m_cBtns.m_pacList[i].Press();
    }
    m_cBtns[ceBtnDetails].Release();

    m_cDetailBtns.SetSize(4);
    for (i = 0; i < m_cDetailBtns.GetCount(); i++)
    {
        AddChild(&m_cDetailBtns[i], false);
        m_cDetailBtns[i].AddListener(this, NULL);
        m_cDetailBtns[i].SetMode(false, true);
        m_cDetailBtns[i].SetMode(false, false);
    }

    CGfxWinTable& rcTable = m_cTable;
    SGfxTableCol* psColumn = rcTable.AddColumn("System", GetFont()->m_iWidth * 15);
    psColumn = rcTable.AddColumn("Auto", 10);
    m_cBtns.m_pacList[ceBtnAuto].SetTag(psColumn->lColumn);
    psColumn->m_bHover = true;
    psColumn->m_bOwnerDraw = true;
    psColumn = rcTable.AddColumn("Damage", GetFont()->m_iWidth * 5);
    psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
    psColumn->m_iIndent = 3;
    psColumn = rcTable.AddColumn("Percent", 36);
    psColumn->m_bOwnerDraw = true;
    psColumn = rcTable.AddColumn("Active", 10);
    psColumn->m_iAlign = TABLE_ALIGN_CENTER;
    psColumn->m_bOwnerDraw = true;
    psColumn = rcTable.AddColumn("Repair", 10);
    m_cBtns.m_pacList[ceBtnRepair].SetTag(psColumn->lColumn);
    psColumn->m_bHover = true;
    psColumn->m_bOwnerDraw = true;
    psColumn = rcTable.AddColumn("Status", GetFont()->m_iWidth * 10);
    m_cBtns.m_pacList[ceBtnStatus].SetTag(psColumn->lColumn);

    m_cSmallFont.Create(CStr("Small Fonts"), 6, 0);
    m_cSmallFont.m_iSpacing = 1;
    m_cSmallFont.UseColor();
    m_cColors.SetSize(4);
    m_cColors[0].m_sColor.SetRGB(0x79, 0xc7, 0x77);
    m_cColors[1].m_sColor.SetRGB(0xf3, 0xec, 0x30);
    m_cColors[2].m_sColor.SetRGB(0xff, 0x00, 0x00);
    m_cColors[3].m_sColor.SetRGB(0x97, 0x8f, 0x4d);
}

// FUNCTION: AOA_2_8_0 0x40bc90
// ??1CDamageDisp@@UAE@XZ
CDamageDisp::~CDamageDisp()
{
}

// FUNCTION: AOA_2_8_0 0x40be90
// ?SetObject@CDamageDisp@@QAEXPAVCSceneObj@@@Z
void CDamageDisp::SetObject(CSceneObj* pcObj)
{
    m_cSystems.RemoveAll();
    m_cStates.RemoveAll();
    m_cTable.RemoveRows();
    pcObj->AddView(this);
    for (CPtrDNode<CShipSystem>* pcNode = pcObj->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CShipSystem* pcSystem = pcNode->GetItem();
        if (pcSystem->IsGunSystem() && ((CGunSystemData*)pcSystem)->m_iGrade == 0)
            continue;
        switch (pcSystem->m_iType)
        {
        case ceSystemShield:
        case ceSystemShieldGenerator:
        case ceSystemMissile:
        case ceSystemExternalPod:
        case ceSystemExternalFuel:
        case ceSystemRackMount:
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
            {
                CPtrDNode<CShipSystem>* pcNew = m_cSystems.Add(pcNode->GetItem(), false);
                unsigned int uRow = m_cTable.m_cRows.m_uNodeCount;
                SetRow(pcNew, uRow);
                AddState(pcNode->GetItem());
                m_cTable.SetCell(ceSystem, uRow, pcSystem->GetName(), pcSystem->m_dwSystemId);
                m_cTable.SetRowData(uRow, pcSystem->m_dwSystemId);
            }
            break;
        }
    }
    SetMax((int)pcObj->m_fMaxRepair);
    for (unsigned int i = 0; i < m_cSliders.GetCount(); i++)
        m_cSliders[i].SetRange(0, m_iMax);
    SetAuto(m_iMax * 20 / 100);
    m_cSliders[ceAutoPoint].SetPos(m_iAuto, false);
    m_cSliders[ceCurrentPoint].SetPos((int)pcObj->m_fRepairPoints, false);

    static CStr s_cLastType(64);                                // 0x5e2e38
    if (!m_pcObject)
        m_bAdjust = true;
    if (!m_pcObject || pcObj->m_cTypeName != s_cLastType)
    {
        AdjustWindowSize(true);
        s_cLastType = pcObj->m_cTypeName;
    }
    m_pcObject = pcObj;
}

// FUNCTION: AOA_2_8_0 0x40c2c0
// ?OnData@CDamageDisp@@UAEXPAVCShipSystemManager@@@Z
void CDamageDisp::OnData(CShipSystemManager* pcSystems)
{
    m_cSliders[ceCurrentPoint].SetPos((int)pcSystems->m_fRepairPoints, false);
}

// FUNCTION: AOA_2_8_0 0x40c2f0
// ?SetSurface@CDamageDisp@@UAEXK@Z
void CDamageDisp::SetSurface(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::SetSurface(dwArg);
    pcSurface->PackColor(&m_sGroundColor);
    m_cSmallFont.SetSurface(pcSurface);
    for (unsigned int i = 0; i < m_cColors.GetCount(); i++)
        pcSurface->PackColor(&m_cColors[i]);
}

// FUNCTION: AOA_2_8_0 0x40c480
// ?UpdateSystems@CDamageDisp@@QAEXXZ
void CDamageDisp::UpdateSystems()
{
    for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        UpdateSystem(pcNode->m_pcItem);
}

// FUNCTION: AOA_2_8_0 0x40c4b0
// ?UpdateSystem@CDamageDisp@@QAEXPAVCShipSystem@@@Z
void CDamageDisp::UpdateSystem(CShipSystem* pcSystem)
{
    if (!pcSystem || pcSystem->GetMax() == 0)
        return;
    CPtrDNode<CShipSystem>* pcNode = m_cSystems.FindNode(pcSystem);
    if (!pcNode)
        return;
    int iState = SDamageState::ceNone;
    float fLevel = pcSystem->GetLevel() / pcSystem->GetMax();
    CStr cText(30);
    if (fLevel > 1.0f)
        fLevel = 1.0f;
    else if (fLevel < 0)
        return;
    SGfxColor sBad, sLow, sGood;
    sBad.SetRGB(0xaa, 0x24, 0x3c);
    sLow.SetRGB(0xa5, 0xa5, 0x50);
    sGood.SetRGB(0x32, 0x79, 0x32);
    SGfxColor sColor = sGood;
    switch (pcSystem->m_iType)
    {
    case ceSystemHyperDrive:
    case ceSystemCommunication:
        if (fLevel < 1.0f)
        {
            sColor = sBad;
            iState = SDamageState::ceOffline;
        }
        else
            iState = SDamageState::ceOnline;
        break;
    case ceSystemHull:
        iState = SDamageState::ceOnline;
        if (fLevel == 0)
        {
            sColor = sBad;
            iState = SDamageState::ceBreached;
        }
        else if (fLevel < 0.3)
            sColor = sBad;
        else if (fLevel < 0.6)
            sColor = sLow;
        else
            sColor = sGood;
        break;
    case ceSystemPowerPlant:
    case ceSystemEngine:
    case ceSystemInternalFuel:
    case ceSystemShieldGenerator:
    case ceSystemScanner:
    case ceSystemECM:
    case ceSystemCargo:
    case ceSystemHangar:
    case ceSystemGun:
    case ceSystemMissile:
    case ceSystemExternalPod:
    case ceSystemExternalFuel:
    case ceSystemInternalHull:
        iState = SDamageState::ceOnline;
        if (fLevel == 0)
        {
            sColor = sBad;
            iState = SDamageState::ceOffline;
        }
        else if (fLevel < 0.3)
            sColor = sBad;
        else if (fLevel < 0.6)
            sColor = sLow;
        else
            sColor = sGood;
        break;
    default:
        return;
    }

    SDamageState* psPrevState = m_cStates.GetItem(pcSystem);
#line 410
    AOA_ASSERT(psPrevState);
    if (iState != psPrevState->m_iState)
    {
        switch (iState)
        {
        case SDamageState::ceOnline:
            cText = "Online";
            break;
        case SDamageState::ceOffline:
            cText = "OFFLINE";
            break;
        case SDamageState::ceBreached:
            cText = "BREACHED";
            break;
        default:
            cText = "unknown";
            break;
        }
        m_cTable.SetCell(ceStatus, pcNode->m_dwNodeID, cText.m_pcStr, 0);
        psPrevState->m_iState = iState;
    }
    if (!psPrevState->m_sColor.SameRGB(sColor))
    {
        m_cTable.SetCellColor(ceStatus, pcNode->m_dwNodeID, sColor);
        m_cTable.SetCellColor(ceDamage, pcNode->m_dwNodeID, sColor);
        psPrevState->m_sColor = sColor;
    }
    if (pcSystem->GetLevel() != psPrevState->m_fLevel)
    {
        cText.Format("%d", (int)pcSystem->GetLevel());
        m_cTable.SetCell(ceDamage, pcNode->m_dwNodeID, cText.m_pcStr, 0);
        psPrevState->m_fLevel = pcSystem->GetLevel();
    }
    if (psPrevState->m_bAuto != pcSystem->IsAutoRepair())
    {
        m_cTable.InvalidateColumn(ceAuto);
        psPrevState->m_bAuto = pcSystem->IsAutoRepair();
    }
    if (psPrevState->m_bRepair != pcSystem->IsRepairing())
    {
        m_cTable.InvalidateColumn(ceRepair);
        psPrevState->m_bRepair = pcSystem->IsRepairing();
    }
    float fDamage = 1.0f - fLevel;
    if (psPrevState->m_fDamage != fDamage)
    {
        m_cTable.InvalidateColumn(cePercent);
        psPrevState->m_fDamage = fDamage;
    }
    m_cTable.InvalidateColumn(ceActive);
}

// FUNCTION: AOA_2_8_0 0x40c900
// ?SetGfxEngine@CDamageDisp@@UAEXPAX@Z
void CDamageDisp::SetGfxEngine(void* pcGfxEngine)
{
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
    m_pcImgFrame = pcImageMgr->GetSurface(pcImageMgr->LoadPicture("DmgDisp.tga", 0, 1, 0), NULL);
#line 524
    AOA_ASSERT(m_pcImgFrame);
    m_pcImgFrame->SetTransparencyColor(0, 0, -1);
    SetSize(m_pcImgFrame->m_dwSurfWidth, m_pcImgFrame->m_dwSurfHeight, true);

    m_rcGround.SetOrigin(13, 6);
    m_rcGround.SetSize(154, 87);
    m_rcTitle.SetOrigin(32, 45);
    m_rcTitle.SetSize(84, 12);
    SetPoint(m_ptTitle, 17, 0);
    m_rcTable.SetOrigin(16, 12);
    m_rcTable.SetSize(149, 78);
    m_rcScroll.SetOrigin(168, 19);
    m_rcScroll.SetSize(5, 73);
    m_rcDetails.SetOrigin(40, 57);
    m_rcDetails.SetSize(123, 17);
    m_rcSide.SetOrigin(0, 14);
    m_rcSide.SetSize(16, 73);
    m_rcBar.SetOrigin(105, 21);
    m_rcBar.SetSize(36, 10);
    m_rcRepairOff.SetOrigin(79, 21);
    m_rcRepairOff.SetSize(9, 10);
    m_rcRepairOn = m_rcRepairOff;
    m_rcRepairOn.Offset(0, 10);
    m_rcAutoOff.SetOrigin(94, 21);
    m_rcAutoOff.SetSize(9, 10);
    m_rcAutoOn = m_rcAutoOff;
    m_rcAutoOn.Offset(0, 10);
    m_rcActiveOn.SetOrigin(145, 21);
    m_rcActiveOn.SetSize(9, 10);
    m_rcActiveOff = m_rcActiveOn;
    m_rcActiveOff.Offset(0, 10);
    SetPoint(m_ptDetails, 24, 90);
    SetExtent(m_sBtnSize, 16, 16);
    m_rcCurrentSlider.SetOrigin(43, 96);
    m_rcCurrentSlider.SetSize(80, 5);
    m_cTable.SetRect(&m_rcTable);

    m_rcTopLeft.SetOrigin(0, 0);
    m_rcTopLeft.SetSize(150, 12);
    m_rcTopRight.SetOrigin(m_rcTopLeft.right + 1, 0);
    m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(), 23);
    m_rcBottomLeft.SetOrigin(0, m_pcImgFrame->GetSurfHeight() - 18);
    m_rcBottomLeft.SetSize(150, 18);
    m_rcBottomRight.SetOrigin(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
    SRect& rrcCorner = m_rcBottomRight;
    rrcCorner.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(), 18);

    SRect rc;
    rc.SetOrigin(0, 18);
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
    for (i = 0; i < m_cDetailBtns.GetCount(); i++)
    {
        m_cDetailBtns[i].SetRect(&rc);
        m_cDetailBtns[i].SetUpImage((CGfxWinSurface*)m_pcImgFrame, &rc);
        rcDown = rc;
        rcDown.Offset(rc.GetWidth(), -rc.GetHeight());
        m_cDetailBtns[i].SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rcDown);
        m_cDetailBtns[i].Show();
        rc.Offset(rc.GetWidth(), 0);
    }

    m_rcAutoSlider = m_rcCurrentSlider;
    m_rcAutoSlider.Inflate(5, 4);
    m_cSliders[ceAutoPoint].SetMinThumb(11);
    m_cSliders[ceAutoPoint].SetRect(&m_rcAutoSlider);
    m_cSliders[ceCurrentPoint].SetMinThumb(3);
    m_cSliders[ceCurrentPoint].SetRect(&m_rcCurrentSlider);
    m_cBtns[ceBtnDetails].Press();
    m_bReady = true;
    AdjustWindowSize(true);
    SetSize(512, 512, true);
    CreateSurface();
    SetSize(0, 0, true);
}

// FUNCTION: AOA_2_8_0 0x40d120
// ?UpdateMinSize@CDamageDisp@@QAEXXZ
void CDamageDisp::UpdateMinSize()
{
    if (!m_pcImgFrame || !m_pcImgFrame->m_cSurfaceList[m_pcImgFrame->m_uActiveSurfaceIndex].piDxSurface)
        return;
    m_iColsWidth = 0;
    for (unsigned int i = 0; i < m_cTable.m_cCols.GetCount(); i++)
    {
        SGfxTableCol* psColumn = m_cTable.GetColumn(i);
        if (!psColumn->m_bHidden && i != 0)
            m_iColsWidth += psColumn->m_iWidth;
    }
    int iWidth = ((SRect&)m_rcWin).GetRange() - ((SRect&)m_cTable.m_rcClient).GetRange() + m_iColsWidth + 65;
    if (iWidth < (int)m_pcImgFrame->m_dwSurfWidth)
        iWidth = m_pcImgFrame->m_dwSurfWidth;
    SetMinSize(iWidth, m_pcImgFrame->m_dwSurfHeight);
}

// FUNCTION: AOA_2_8_0 0x40d1e0
// ?AdjustWindowSize@CDamageDisp@@QAEX_N@Z
void CDamageDisp::AdjustWindowSize(bool bAutoVertical)
{
    if (!m_bReady)
        return;
    g_cLog.Printf("Debug (CDamageDisp::AdjustWindowSize) AutoVertical(%d)", bAutoVertical);
    UpdateMinSize();
    SGfxTableCol* psColumn = m_cTable.GetColumn(ceSystem);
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

// FUNCTION: AOA_2_8_0 0x40d290
// ?SetSize@CDamageDisp@@UAE_NHH_N@Z
bool CDamageDisp::SetSize(int iWidth, int iHeight, bool bRedraw)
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
        m_rcCurrentSlider.Offset(0, iY);
        m_rcAutoSlider.Offset(0, iY);
        m_rcScroll.Offset(iX, 0);
        m_rcScroll.bottom += iY;
        m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
        m_cTable.m_cSlider.SetRect(&m_rcScroll);
        m_cTable.SetColumnWidth(ceSystem, ((SRect&)m_cTable.m_rcClient).GetWidth() - m_iColsWidth);
        for (unsigned int i = 0; i < m_cDetailBtns.GetCount(); i++)
            m_cDetailBtns[i].MoveTo(0, iY, true);
        m_cSliders[ceAutoPoint].MoveTo(0, iY, true);
        m_cSliders[ceCurrentPoint].MoveTo(0, iY, true);
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x40d480
// ?ScrollUp@CDamageDisp@@UAEXXZ
void CDamageDisp::ScrollUp()
{
    m_cTable.ScrollUp();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x40d4b0
// ?ScrollDown@CDamageDisp@@UAEXXZ
void CDamageDisp::ScrollDown()
{
    m_cTable.ScrollDown();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x40d4e0
// ?ScrollToTop@CDamageDisp@@UAEXXZ
void CDamageDisp::ScrollToTop()
{
    m_cTable.ScrollToTop();
    if (m_cTable.m_bScrolled)
        m_bScrolled = true;
}

// Shares its code (0x418250) with CSquadListWin's.
void CDamageDisp::ScrollToEnd()
{
    m_cTable.ScrollToEnd();
    if (!m_cTable.m_bScrolled)
        m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x40d510
// ?DrawBackground@CDamageDisp@@UAE_NXZ
bool CDamageDisp::DrawBackground()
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
    if (m_bDetails)
        DrawDetails(false);
    return true;
}

// FUNCTION: AOA_2_8_0 0x40d830
// ?DrawDetails@CDamageDisp@@QAEX_N@Z
void CDamageDisp::DrawDetails(bool bAutoMark)
{
    CDxSurface* pcSurface = m_pcSurface;
    m_pcImgFrame->Blit(pcSurface, &m_ptDetails, &m_rcDetails);
    pcSurface->BlendRect(&m_rcCurrentSlider, 0xff);
    int iWidth = m_rcCurrentSlider.GetWidth();
    pcSurface->DrawHLineRGBA(m_rcCurrentSlider.left, m_rcCurrentSlider.top, iWidth, 0x404040);
    pcSurface->DrawHLineRGBA(m_rcCurrentSlider.left, m_rcCurrentSlider.bottom, iWidth, 0x404040);
    DWORD dwColor = m_cColors[3].m_dwPacked;
    int iHeight = m_rcCurrentSlider.GetHeight();
    pcSurface->DrawVLine(m_rcCurrentSlider.left, m_rcCurrentSlider.top, iHeight, dwColor);
    pcSurface->DrawVLine(m_rcCurrentSlider.right, m_rcCurrentSlider.top, iHeight, dwColor);

    SRect rc = m_rcCurrentSlider;
    rc.Inflate(-1, -1);
    int iPos = m_cSliders[ceCurrentPoint].GetThumbPos();
    pcSurface->DrawHLine(rc.left, rc.top + 1, iPos - rc.left + 1, m_cColors[3].m_dwPacked);
    pcSurface->DrawVLineRGBA(iPos, rc.top, rc.GetHeight(), 0xff0000);
    if (bAutoMark)
    {
        int iX = m_cSliders[ceAutoPoint].GetThumbPos();
        int iY = m_rcCurrentSlider.bottom;
        dwColor = m_cColors[0].m_dwPacked;
        pcSurface->DrawPixel(iX, iY, dwColor);
        pcSurface->DrawHLine(iX, iY + 1, -2, dwColor);
        pcSurface->DrawHLine(iX, iY + 2, -3, dwColor);
    }

    HDC hDC = pcSurface->GetDC();
    SetBkMode(hDC, TRANSPARENT);
    CGdiText cFont;
    cFont.m_hDC = hDC;
    cFont.SetFont(&m_cSmallFont);
    CStr cText(32);
    int iValue = m_cSliders[ceCurrentPoint].m_iPos;
    cText.Format("%d", iValue);
    RECT rcText;
    rcText.left = m_rcCurrentSlider.right + 2;
    rcText.top = m_rcCurrentSlider.top;
    rcText.right = rcText.left + 7;
    rcText.bottom = m_rcCurrentSlider.bottom;
    DrawText(hDC, cText, cText.GetLength(), &rcText, DT_SINGLELINE | DT_VCENTER | DT_NOCLIP);
    cText.Format("%d", m_iAuto);
    rcText.right = m_rcCurrentSlider.left - 2;
    rcText.left = rcText.right - 7;
    DrawText(hDC, cText, cText.GetLength(), &rcText, DT_SINGLELINE | DT_VCENTER | DT_NOCLIP | DT_RIGHT);
    pcSurface->ReleaseDC(hDC);
}

// FUNCTION: AOA_2_8_0 0x40dcb0
// ?OnPress@CDamageDisp@@UAEXK@Z
void CDamageDisp::OnPress(unsigned long dwTag)
{
    if (dwTag == m_cBtns[ceBtnDetails].m_dwTag)
        ShowDetails(true);
    else
        ShowColumn(dwTag);
}

// FUNCTION: AOA_2_8_0 0x40dd60
// ?OnRelease@CDamageDisp@@UAEXK@Z
void CDamageDisp::OnRelease(unsigned long dwTag)
{
    if (dwTag == m_cBtns[ceBtnDetails].m_dwTag)
        ShowDetails(false);
    else
        HideColumn(dwTag);
}

// FUNCTION: AOA_2_8_0 0x40de10
// ?OnClick@CDamageDisp@@UAEXKHHPAVCGameWndMgr@@@Z
void CDamageDisp::OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse)
{
    if (dwTag != m_cTable.m_dwTag || !pcMouse->m_sLeft.m_bPressed)
        return;
    CPtrDNode<CShipSystem>* pcNode = m_cSystems.FindNodeByID(iRow);
    if (!pcNode)
        return;
    CShipSystem* pcSystem = pcNode->m_pcItem;
    if (!pcSystem)
        return;
    switch (iColumn)
    {
    case ceAuto:
        pcSystem->m_bAutoRepair = !pcSystem->m_bAutoRepair;
        break;
    case ceRepair:
        pcSystem->m_bRepair = !pcSystem->m_bRepair;
        break;
    }
    m_cTable.InvalidateColumn(iColumn);
}

// FUNCTION: AOA_2_8_0 0x40dea0
// ?OnDrawCell@CDamageDisp@@UAEXKHHPAUSRect@@PAVCGfxWinSurface@@@Z
void CDamageDisp::OnDrawCell(unsigned long dwTag, int iColumn, int iRow, SRect* prcCell, CGfxWinSurface* pcSurface)
{
    if (dwTag != m_cTable.m_dwTag)
        return;
    CPtrDNode<CShipSystem>* pcNode = m_cSystems.FindNodeByID(iRow);
    if (!pcNode)
        return;
    CShipSystem* pcSystem = pcNode->m_pcItem;
    if (!pcSystem)
        return;
    if (iColumn == ceAuto)
    {
        if (pcSystem->m_bAutoRepair)
        {
            POINT pt = { prcCell->left, prcCell->top };
            m_pcImgFrame->Blit(pcSurface, &pt, &m_rcAutoOn);
        }
        else
        {
            POINT pt = { prcCell->left, prcCell->top };
            m_pcImgFrame->Blit(pcSurface, &pt, &m_rcAutoOff);
        }
    }
    else if (iColumn == ceRepair)
    {
        if (pcSystem->m_bRepair)
        {
            POINT pt = { prcCell->left, prcCell->top };
            m_pcImgFrame->Blit(pcSurface, &pt, &m_rcRepairOn);
        }
        else
        {
            POINT pt = { prcCell->left, prcCell->top };
            m_pcImgFrame->Blit(pcSurface, &pt, &m_rcRepairOff);
        }
    }
    else if (iColumn == ceActive)
    {
        if (pcSystem->IsActive())
        {
            POINT pt = { prcCell->left, prcCell->top };
            m_pcImgFrame->Blit(pcSurface, &pt, &m_rcActiveOn);
        }
        else
        {
            POINT pt = { prcCell->left, prcCell->top };
            m_pcImgFrame->Blit(pcSurface, &pt, &m_rcActiveOff);
        }
    }
    else if (iColumn == cePercent)
    {
        // the part that is lost comes from the row below it in the picture
        float fDamage = 1.0f - pcSystem->m_fLevel / pcSystem->m_fMax;
        POINT pt;
        int iLeft = prcCell->left;
        SRect rcLeft = m_rcBar;
        int iLost = (int)(fDamage * rcLeft.GetRange() + 0.5f);
        rcLeft.right -= iLost;
        if (iLost > 0)
        {
            SRect rcLost = m_rcBar;
            rcLost.Offset(0, m_rcBar.GetHeight());
            rcLost.left = rcLost.right - iLost + 1;
            pt.x = prcCell->right - iLost + 1;
            pt.y = prcCell->top;
            m_pcImgFrame->Blit(pcSurface, &pt, &rcLost);
        }
        pt.x = iLeft;
        pt.y = prcCell->top;
        m_pcImgFrame->Blit(pcSurface, &pt, &rcLeft);
    }
}

// FUNCTION: AOA_2_8_0 0x40e0e0
// ?OnChange@CDamageDisp@@UAEXKH@Z
void CDamageDisp::OnChange(unsigned long dwTag, int iPos)
{
    if (dwTag == m_cSliders[ceAutoPoint].m_cThumb.m_dwTag)
    {
        m_iAuto = iPos;
        GetLinkToBase()->m_fAutoRepairPoint = (float)iPos;
    }
}

// FUNCTION: AOA_2_8_0 0x40e130
// ?OnDrawState0@CDamageDisp@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CDamageDisp::OnDrawState0(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
    if (dwTag == m_cSliders[ceAutoPoint].m_cThumb.m_dwTag)
    {
        DrawDetails(false);
        int iX = (prcClient->GetWidth() >> 1) + prcClient->left;
        int iY = prcClient->bottom - 3;
        DWORD dwColor = m_cColors[2].m_dwPacked;
        pcSurface->DrawPixel(iX, iY, dwColor);
        pcSurface->DrawHLine(iX, iY + 1, -2, dwColor);
        pcSurface->DrawHLine(iX, iY + 2, -3, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x40e1b0
// ?OnDrawState2@CDamageDisp@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CDamageDisp::OnDrawState2(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
    if (dwTag == m_cSliders[ceAutoPoint].m_cThumb.m_dwTag)
    {
        int iX = (prcClient->GetWidth() >> 1) + prcClient->left;
        int iY = prcClient->bottom - 4;
        DWORD dwColor = m_cColors[1].m_dwPacked;
        pcSurface->DrawPixel(iX, iY, dwColor);
        pcSurface->DrawHLine(iX, iY + 1, -2, dwColor);
        pcSurface->DrawHLine(iX, iY + 2, -3, dwColor);
        pcSurface->DrawHLine(iX, iY + 3, -4, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x40e230
// ?OnDrawState1@CDamageDisp@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CDamageDisp::OnDrawState1(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient)
{
    if (dwTag == m_cSliders[ceAutoPoint].m_cThumb.m_dwTag || dwTag == m_cSliders[ceCurrentPoint].m_cThumb.m_dwTag)
        DrawDetails(true);
}

// Compiler-generated and template functions of this file

// SYNTHETIC: AOA_2_8_0 0x40bc20
// ??_GCDamageDisp@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x40bc40
// ??1CShipSystemsView@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x40bc70
// ??_GCShipSystemsView@@UAEPAXI@Z

// SYNTHETIC: AOA_2_8_0 0x40c2a0
// $E
// TEMPLATE: AOA_2_8_0 0x40e260
// ??0?$CLinkedView@VCShipSystemManager@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x40e290
// ?SetLinker@?$CLinkedView@VCShipSystemManager@@@@UAEXPAV?$CClassLinker@VCShipSystemManager@@@@K@Z
// TEMPLATE: AOA_2_8_0 0x40e3c0
// ?Add@?$CPtrDataList@VCShipSystem@@@@QAEPAV?$CPtrDNode@VCShipSystem@@@@PAVCShipSystem@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x40e5e0
// ??_G?$CLinkedView@VCShipSystemManager@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593d38
// class CLinkedView<CShipSystemManager>
// SYNTHETIC: AOA_2_8_0 0x40e620
// ??_G?$CPtrDNode@VCShipSystem@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593d6c
// class CPtrDNode<CShipSystem>
// FUNCTION: AOA_2_8_0 0x40e910
// ?OnEdit@IGfxTableNotify@@UAE_NKPAUSGfxTableCell@@_NPAVCGfxTxtWin@@@Z
// FUNCTION: AOA_2_8_0 0x40e920
// ?OnEdited@IGfxTableNotify@@UAE_NKPAUSGfxTableCell@@PAVCStr@@@Z
// FUNCTION: AOA_2_8_0 0x40e930
// ?OnEditKey@IGfxTableNotify@@UAE_NKPAUSGfxTableCell@@PAVCKeyMgr@@PAVCStr@@@Z
// TEMPLATE: AOA_2_8_0 0x40e750
// ?AddItem@?$CPtrDataList@V?$CLinkedView@VCShipSystemManager@@@@@@QAEPAV?$CLinkedView@VCShipSystemManager@@@@PAV2@ABK_N@Z
// TEMPLATE: AOA_2_8_0 0x40e770
// ?AddNode@?$CLinkIDList@USDamageState@@PAVCShipSystem@@@@QAEPAV?$CLinkIDNode@USDamageState@@PAVCShipSystem@@@@ABQAVCShipSystem@@@Z
// SYNTHETIC: AOA_2_8_0 0x40e940
// ??_G?$CLinkIDNode@USDamageState@@PAVCShipSystem@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593d74
// class CLinkIDNode<SDamageState, class CShipSystem *>
// TEMPLATE: AOA_2_8_0 0x40ea70
// ?Add@?$CPtrDataList@V?$CLinkedView@VCShipSystemManager@@@@@@QAEPAV?$CPtrDNode@V?$CLinkedView@VCShipSystemManager@@@@@@PAV?$CLinkedView@VCShipSystemManager@@@@ABK_N@Z
// SYNTHETIC: AOA_2_8_0 0x40ec50
// ??_G?$CPtrDNode@V?$CLinkedView@VCShipSystemManager@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593d7c
// class CPtrDNode<CLinkedView<CShipSystemManager>>
// TEMPLATE: AOA_2_8_0 0x40ed80
// ?Remove@?$CVarArray@VCGfxWinBtn@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x40f060
// ?Add@?$CVarArray@VCGfxWinBtn@@@@QAEIIPBVCGfxWinBtn@@@Z
// TEMPLATE: AOA_2_8_0 0x40f4e0
// ?Remove@?$CVarArray@VCGfxSlider@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x40f8e0
// ?Add@?$CVarArray@VCGfxSlider@@@@QAEIIPBVCGfxSlider@@@Z
// TEMPLATE: AOA_2_8_0 0x40fd90
// ?Add@?$CVarArray@USGfxPackedColor@@@@QAEIIPBUSGfxPackedColor@@@Z
// FUNCTION: AOA_2_8_0 0x40ff00
// ??4CGfxWinBtn@@QAEAAV0@ABV0@@Z
// SYNTHETIC: AOA_2_8_0 0x410340
// ??_ECGfxWinBtn@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x410460
// ??_ECGfxSlider@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4108d0
// ??4?$CVarArray@USRect@@@@QAEAAV0@ABV0@@Z
// TEMPLATE: AOA_2_8_0 0x410920
// ?Set@?$CVarArray@PAVCGfxWinSurface@@@@QAEXIPBQAVCGfxWinSurface@@@Z
// TEMPLATE: AOA_2_8_0 0x410a40
// ?Set@?$CVarArray@USRect@@@@QAEXIPBUSRect@@@Z
// SYNTHETIC: AOA_2_8_0 0x410a80
// ??_ECDamageDisp@@WBCM@AEPAXI@Z

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x4104c0
// ??4CGfxWinBase@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x410890
// ??4SGfxWinState@@QAEAAU0@ABU0@@Z
// FUNCTION: AOA_2_8_0 0x410a90
// ?FindSurface@CDxImageMgr@@QAEPAV?$CLinkIDNode@VCDxSurface@@I@@KPBD@Z
