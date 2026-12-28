// AoAClientCode\AoA_DamageDisp.cpp: the window that lists what is left of the
// systems of a ship.
#if AOA_VERSION >= AOA_2_9_2
// not used here; the place of a hidden flag in .bss shows that this or another
// big header of the C++ library was here
#include <locale>
#elif AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: the headers need each other in this order
#include <math.h>
#include "LifeLinker.hpp"
#include "WinTypes.hpp"
#include "ShipSystemsView.hpp"
#include "Str.hpp"
#include "GunSystemData.hpp"
// clang-format on
#include "AoA_DamageDisp.hpp"
#include "ClientComm.h"
#include "player.h"

#include "Dx7Api.hpp"
#include "DxImageMgr.hpp"
#include "GameWndMgr.hpp"
#pragma hdrstop
#line 73 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_DamageDisp.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 73 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_DamageDisp.cpp"
#endif

// Below these parts of its strength a system is shown in red or yellow
#define LEVEL_BAD 0.3
#define LEVEL_LOW 0.6

#define AUTO_REPAIR_PERCENT 20  // of the highest value, at the start

// DmgDisp.tga, the picture of the window, cut into its corners
#define DAMAGE_PIC_LEFT_WIDTH 150
#define PIC_LEFT_TOP_HEIGHT 12
#define PIC_RIGHT_TOP_HEIGHT 23
#define DAMAGE_PIC_BOTTOM_HEIGHT 18
// the rows and columns of the corners that the edges between them repeat
#define DAMAGE_EDGE_TOP_START 2
#define EDGE_TOP_END 7
#define EDGE_LEFT_START 11
#define EDGE_LEFT_END 16
#define DAMAGE_EDGE_RIGHT_WIDTH 9

// the places in it
#define GROUND_ORIGIN 13, 6
#define DAMAGE_GROUND_SIZE 154, 87
#define DAMAGE_TITLE_ORIGIN 32, 45  // the title of the window with the focus
#define DAMAGE_TITLE_SIZE 84, 12
#define DAMAGE_TITLE_POS 17, 0
#define TABLE_ORIGIN 16, 12
#define DAMAGE_TABLE_SIZE 149, 78
#define DAMAGE_SCROLL_ORIGIN 168, 19
#define DAMAGE_SCROLL_SIZE 5, 73
#define DAMAGE_DETAILS_ORIGIN 40, 57
#define DAMAGE_DETAILS_SIZE 123, 17
#define DETAILS_POS 24, 90
#define SIDE_ORIGIN 0, 14
#define SIDE_SIZE 16, 73
#define SIDE_BTNS_ORIGIN 0, 18
#define BTN_SIZE 16, 16
#define BAR_ORIGIN 105, 21
#define BAR_SIZE 36, 10
// the other picture of a mark lies below the first
#define DAMAGE_MARK_HEIGHT 10
#define MARK_SIZE 9, DAMAGE_MARK_HEIGHT
#define REPAIR_MARK_ORIGIN 79, 21
#define AUTO_MARK_ORIGIN 94, 21
#define ACTIVE_MARK_ORIGIN 145, 21
#define CURRENT_SLIDER_ORIGIN 43, 96
#define CURRENT_SLIDER_SIZE 80, 5
#define CURRENT_THUMB_MIN 3
#define AUTO_SLIDER_MARGIN 5, 4  // larger than the other one, around it
#define AUTO_THUMB_MIN 11
#define SCROLL_BTN_HEIGHT 5
#define VALUE_GAP 2  // between the slider and the numbers beside it
#define VALUE_WIDTH 7
#define THUMB_DOWN_UP 3   // the mark's height above the bottom
#define THUMB_HOVER_UP 4  // it is a row larger
// two rows of the ground that are visible above it
#define GROUND_TOP_ROW 5
#define GROUND_TOP_INDENT 3
#define GROUND_TOP_SHORTER 2

#define DISP_FONT CStr("Verdana"), 8, 5
#define DAMAGE_SMALL_FONT CStr("Small Fonts"), 6, 0
#define TABLE_PADDING 2, 0
#define START_COLS_WIDTH 50
#define SYSTEM_COL_MIN 65
#define SYSTEM_COL_CHARS 15
#define DAMAGE_COL_CHARS 5
#define DAMAGE_COL_INDENT 3
#define STATUS_COL_CHARS 10
#define MARK_COL_WIDTH 10
#define PERCENT_COL_WIDTH 36
#define BOTTOM_SPACE 5         // below the last row
#define LARGEST_SIZE 512, 512  // for the window's surface
#define DETAIL_BTNS 4u
#define DAMAGE_TEXT_LEN 30u
#define DAMAGE_VALUE_TEXT_LEN 32u

#define DAMAGE_GROUND_COLOR 0x18, 0x1B, 0x26
#define TABLE_BACK_COLOR 10, 10, 10
#define AUTO_MARK_COLOR 0x79, 0xC7, 0x77
#define THUMB_HOVER_COLOR 0xF3, 0xEC, 0x30
#define THUMB_DOWN_COLOR 0xFF, 0x00, 0x00
#define DAMAGE_FRAME_COLOR 0x97, 0x8F, 0x4D
#define BAD_COLOR 0xAA, 0x24, 0x3C
#define LOW_COLOR 0xA5, 0xA5, 0x50
#define GOOD_COLOR 0x32, 0x79, 0x32
#define SLIDER_GROUND_COLOR 0xFFu
#define SLIDER_EDGE_COLOR 0x404040u
#define SLIDER_END_COLOR 0xFF0000u

// Makes the table with its columns, the two sliders and the buttons; their
// pictures and places come in SetGfxEngine.
// FUNCTION: AOA_2_8_0 0x40B3C0
// ??0CDamageDisp@@QAE@XZ
CDamageDisp::CDamageDisp() {
  m_pcImgFrame = NULL;
  m_bReady = false;
  m_iColsWidth = START_COLS_WIDTH;
  m_pcSceneObj = NULL;
  m_bAdjust = false;
  m_iMaxRepair = 0;
  m_iAutoPoint = 0;
  SetFont(DISP_FONT);
  AddChild(&m_cTable, false);
  ClearBackColor();
  m_sGroundColor.m_sColor.SetRGB(DAMAGE_GROUND_COLOR);
  m_cTable.SetText("DamageTable");
  m_cTable.SetBackColor(SGfxColor(TABLE_BACK_COLOR));
  m_cTable.HideHeader();
  m_cTable.SetPadding(TABLE_PADDING);
  m_cTable.m_bWordWrap = false;
  m_cTable.SetNotify(this);
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  CGfxWinTable& rcShown = m_cTable;
  rcShown.Show();
#else
  m_cTable.Show();
#endif
  CGfxSlider& rcSlider = m_cTable.m_cSlider;
  AddChild(&rcSlider, false);
  rcSlider.SetUpSize(SCROLL_BTN_HEIGHT);
  rcSlider.SetDownSize(SCROLL_BTN_HEIGHT);
  rcSlider.SetVisibleParts(true, true, true);
  rcSlider.SetHasHover(true, true, true);

  m_cSliders.SetSize(ceNumSliders);
  m_cSliders.m_pacList[ceAutoPoint].SetText("AutoPointSlider");
  m_cSliders.m_pacList[ceCurrentPoint].SetText("CurrentPointSlider");
  unsigned int i;
  for (i = 0u; i < m_cSliders.GetCount(); i++) {
    AddChild(&m_cSliders.m_pacList[i], false);
    m_cSliders.m_pacList[i].SetVertical(false);
    m_cSliders.m_pacList[i].SetNotify(this, this);
    m_cSliders.m_pacList[i].ClearBackColor();
    m_cSliders.m_pacList[i].SetVisibleParts(false, true, false);
    m_cSliders.m_pacList[i].Hide();
  }
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  m_cSliders[ceAutoPoint].SetHasHover(false, true, false);
#else
  m_cSliders.m_pacList[ceAutoPoint].SetHasHover(false, true, false);
#endif
  m_cSliders.m_pacList[ceCurrentPoint].SetCanFocus(false);

  m_cBtns.SetSize(ceNumBtns);
  for (i = 0u; i < m_cBtns.GetCount(); i++) {
    AddChild(&m_cBtns.m_pacList[i], false);
    m_cBtns.m_pacList[i].AddListener(this, NULL);
    m_cBtns.m_pacList[i].SetMode(false, true);
    m_cBtns.m_pacList[i].Press();
  }
  m_cBtns[ceBtnDetails].Release();

  m_cDetailBtns.SetSize(DETAIL_BTNS);
  for (i = 0u; i < m_cDetailBtns.GetCount(); i++) {
    AddChild(&m_cDetailBtns[i], false);
    m_cDetailBtns[i].AddListener(this, NULL);
    m_cDetailBtns[i].SetMode(false, true);
    m_cDetailBtns[i].SetMode(false, false);  // this one counts
  }

  CGfxWinTable& rcTable = m_cTable;
  SGfxTableCol* psColumn =
      rcTable.AddColumn("System", GetFont()->m_iWidth * SYSTEM_COL_CHARS);
  psColumn = rcTable.AddColumn("Auto", MARK_COL_WIDTH);
  m_cBtns.m_pacList[ceBtnAuto].SetTag(psColumn->lColumn);
  psColumn->m_bHover = true;
  psColumn->m_bOwnerDraw = true;
  psColumn =
      rcTable.AddColumn("Damage", GetFont()->m_iWidth * DAMAGE_COL_CHARS);
  psColumn->m_iAlign = TABLE_ALIGN_RIGHT;
  psColumn->m_iIndent = DAMAGE_COL_INDENT;
  psColumn = rcTable.AddColumn("Percent", PERCENT_COL_WIDTH);
  psColumn->m_bOwnerDraw = true;
  psColumn = rcTable.AddColumn("Active", MARK_COL_WIDTH);
  psColumn->m_iAlign = TABLE_ALIGN_CENTER;
  psColumn->m_bOwnerDraw = true;
  psColumn = rcTable.AddColumn("Repair", MARK_COL_WIDTH);
  m_cBtns.m_pacList[ceBtnRepair].SetTag(psColumn->lColumn);
  psColumn->m_bHover = true;
  psColumn->m_bOwnerDraw = true;
  psColumn =
      rcTable.AddColumn("Status", GetFont()->m_iWidth * STATUS_COL_CHARS);
  m_cBtns.m_pacList[ceBtnStatus].SetTag(psColumn->lColumn);

  m_cSmallFont.Create(DAMAGE_SMALL_FONT);
  m_cSmallFont.m_iSpacing = 1;
  m_cSmallFont.UseColor();
  m_cColors.SetSize(DAMAGEDISP_COLORS);
  m_cColors[DAMAGEDISP_AUTO_MARK].m_sColor.SetRGB(AUTO_MARK_COLOR);
  m_cColors[DAMAGEDISP_THUMB_HOVER].m_sColor.SetRGB(THUMB_HOVER_COLOR);
  m_cColors[DAMAGEDISP_THUMB_DOWN].m_sColor.SetRGB(THUMB_DOWN_COLOR);
  m_cColors[DAMAGEDISP_FRAME].m_sColor.SetRGB(DAMAGE_FRAME_COLOR);
}

// FUNCTION: AOA_2_8_0 0x40BC90
// ??1CDamageDisp@@UAE@XZ
CDamageDisp::~CDamageDisp() {}

// Shows the systems of another ship: a row for each one that can be repaired.
// The window gets a new size only when the type of ship has changed.
// FUNCTION: AOA_2_8_0 0x40BE90
// ?SetObject@CDamageDisp@@QAEXPAVCSceneObj@@@Z
void CDamageDisp::SetObject(CSceneObj* pcObj) {
  m_cSystems.RemoveAll();
  m_cStates.RemoveAll();
  m_cTable.RemoveRows();
  pcObj->AddView(this);
  for (CPtrDNode<CShipSystem>* pcNode = pcObj->m_cSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->GetItem();
    if (pcSystem->IsGunSystem() &&
        ((CGunSystemData*)pcSystem)->m_iGrade == GUNGRADE_NONE)
      continue;
    switch (pcSystem->m_iType) {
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
      default: {
        CPtrDNode<CShipSystem>* pcNew =
            m_cSystems.Add(pcNode->GetItem(), false);
        unsigned int uRow = m_cTable.m_cRows.m_uNodeCount;
        SetRow(pcNew, uRow);
        AddState(pcNode->GetItem());
        m_cTable.SetCell(ceSystem, uRow, pcSystem->GetName(),
                         pcSystem->m_dwSystemId);
        m_cTable.SetRowData(uRow, pcSystem->m_dwSystemId);
      } break;
    }
  }
  SetMaxRepair((int)pcObj->m_fMaxRepair);
  for (unsigned int i = 0u; i < m_cSliders.GetCount(); i++)
    m_cSliders[i].SetRange(0, m_iMaxRepair);
  SetAutoPoint(m_iMaxRepair * AUTO_REPAIR_PERCENT / FULL_PERCENT);
  m_cSliders[ceAutoPoint].SetPos(m_iAutoPoint, false);
  m_cSliders[ceCurrentPoint].SetPos((int)pcObj->m_fRepairPoints, false);

  static CStr s_cLastType((unsigned int)OBJECT_NAME_LEN);  // 0x5E2E38
  if (!m_pcSceneObj) m_bAdjust = true;
  if (!m_pcSceneObj || pcObj->m_cTypeName != s_cLastType) {
    AdjustWindowSize(true);
    s_cLastType = pcObj->m_cTypeName;
  }
  m_pcSceneObj = pcObj;
}

// FUNCTION: AOA_2_8_0 0x40C2C0
// ?OnRepaired@CDamageDisp@@UAEXPAVCShipSystemManager@@@Z
void CDamageDisp::OnRepaired(CShipSystemManager* pcSystems) {
  m_cSliders[ceCurrentPoint].SetPos((int)pcSystems->m_fRepairPoints, false);
}

// FUNCTION: AOA_2_8_0 0x40C2F0
// ?SetSurface@CDamageDisp@@UAEXK@Z
void CDamageDisp::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sGroundColor);
#if AOA_VERSION < AOA_2_9_2
  m_cSmallFont.SetSurface(pcSurface);
#endif
  for (unsigned int i = 0u; i < m_cColors.GetCount(); i++)
    pcSurface->PackColor(&m_cColors[i]);
}

// FUNCTION: AOA_2_8_0 0x40C480
// ?UpdateSystems@CDamageDisp@@QAEXXZ
void CDamageDisp::UpdateSystems() {
  for (CPtrDNode<CShipSystem>* pcNode = m_cSystems.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext)
    UpdateSystem(pcNode->m_pcItem);
}

// Compares a system with what the table shows of it and writes only the cells
// that have changed.
// FUNCTION: AOA_2_8_0 0x40C4B0
// ?UpdateSystem@CDamageDisp@@QAEXPAVCShipSystem@@@Z
void CDamageDisp::UpdateSystem(CShipSystem* pcSystem) {
  if (!pcSystem || pcSystem->GetMax() == 0) return;
  CPtrDNode<CShipSystem>* pcNode = m_cSystems.FindNode(pcSystem);
  if (!pcNode) return;
  int iState = SDamageState::ceNone;
  float fLevel = pcSystem->GetLevel() / pcSystem->GetMax();
  CStr cText(DAMAGE_TEXT_LEN);
  if (fLevel > 1.0f)
    fLevel = 1.0f;
  else if (fLevel < 0)
    return;
  SGfxColor sBad, sLow, sGood;
  sBad.SetRGB(BAD_COLOR);
  sLow.SetRGB(LOW_COLOR);
  sGood.SetRGB(GOOD_COLOR);
  SGfxColor sColor = sGood;
  switch (pcSystem->m_iType) {
    case ceSystemHyperDrive:
    case ceSystemCommunication:
      if (fLevel < 1.0f) {
        sColor = sBad;
        iState = SDamageState::ceOffline;
      } else
        iState = SDamageState::ceOnline;
      break;
    case ceSystemHull:
      iState = SDamageState::ceOnline;
      if (fLevel == 0) {
        sColor = sBad;
        iState = SDamageState::ceBreached;
      } else if (fLevel < LEVEL_BAD)
        sColor = sBad;
      else if (fLevel < LEVEL_LOW)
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
      if (fLevel == 0) {
        sColor = sBad;
        iState = SDamageState::ceOffline;
      } else if (fLevel < LEVEL_BAD)
        sColor = sBad;
      else if (fLevel < LEVEL_LOW)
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
  if (iState != psPrevState->m_iState) {
    switch (iState) {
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
    m_cTable.SetCell(ceStatus, pcNode->m_dwNodeID, cText.m_pcStr, 0u);
    psPrevState->m_iState = iState;
  }
  if (!psPrevState->m_sColor.SameRGB(sColor)) {
    m_cTable.SetCellColor(ceStatus, pcNode->m_dwNodeID, sColor);
    m_cTable.SetCellColor(ceDamage, pcNode->m_dwNodeID, sColor);
    psPrevState->m_sColor = sColor;
  }
  if (pcSystem->GetLevel() != psPrevState->m_fLevel) {
    cText.Format("%d", (int)pcSystem->GetLevel());
    m_cTable.SetCell(ceDamage, pcNode->m_dwNodeID, cText.m_pcStr, 0u);
    psPrevState->m_fLevel = pcSystem->GetLevel();
  }
  if (psPrevState->m_bAuto != pcSystem->IsAutoRepair()) {
    m_cTable.InvalidateColumn(ceAuto);
    psPrevState->m_bAuto = pcSystem->IsAutoRepair();
  }
  if (psPrevState->m_bRepair != pcSystem->IsRepairing()) {
    m_cTable.InvalidateColumn(ceRepair);
    psPrevState->m_bRepair = pcSystem->IsRepairing();
  }
  float fDamage = 1.0f - fLevel;
  if (psPrevState->m_fDamage != fDamage) {
    m_cTable.InvalidateColumn(cePercent);
    psPrevState->m_fDamage = fDamage;
  }
  m_cTable.InvalidateColumn(ceActive);
}

// Loads the picture and sets which parts of it the window uses and where its
// table, sliders and buttons stand.
// FUNCTION: AOA_2_8_0 0x40C900
// ?SetGfxEngine@CDamageDisp@@UAEXPAX@Z
void CDamageDisp::SetGfxEngine(void* pcGfxEngine) {
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
  m_pcImgFrame = pcImageMgr->GetSurface(
      pcImageMgr->LoadPicture("DmgDisp.tga", false, true, false), NULL);
#line 524
  AOA_ASSERT(m_pcImgFrame);
  m_pcImgFrame->SetTransparencyColor(0u, 0u, -1);
  SetSize(m_pcImgFrame->m_dwSurfWidth, m_pcImgFrame->m_dwSurfHeight, true);

  m_rcGround.SetOrigin(GROUND_ORIGIN);
  m_rcGround.SetSize(DAMAGE_GROUND_SIZE);
  m_rcTitle.SetOrigin(DAMAGE_TITLE_ORIGIN);
  m_rcTitle.SetSize(DAMAGE_TITLE_SIZE);
  SetPoint(m_ptTitle, DAMAGE_TITLE_POS);
  m_rcTable.SetOrigin(TABLE_ORIGIN);
  m_rcTable.SetSize(DAMAGE_TABLE_SIZE);
  m_rcScroll.SetOrigin(DAMAGE_SCROLL_ORIGIN);
  m_rcScroll.SetSize(DAMAGE_SCROLL_SIZE);
  m_rcDetails.SetOrigin(DAMAGE_DETAILS_ORIGIN);
  m_rcDetails.SetSize(DAMAGE_DETAILS_SIZE);
  m_rcSide.SetOrigin(SIDE_ORIGIN);
  m_rcSide.SetSize(SIDE_SIZE);
  m_rcBar.SetOrigin(BAR_ORIGIN);
  m_rcBar.SetSize(BAR_SIZE);
  m_rcRepairOff.SetOrigin(REPAIR_MARK_ORIGIN);
  m_rcRepairOff.SetSize(MARK_SIZE);
  m_rcRepairOn = m_rcRepairOff;
  m_rcRepairOn.Offset(0, DAMAGE_MARK_HEIGHT);
  m_rcAutoOff.SetOrigin(AUTO_MARK_ORIGIN);
  m_rcAutoOff.SetSize(MARK_SIZE);
  m_rcAutoOn = m_rcAutoOff;
  m_rcAutoOn.Offset(0, DAMAGE_MARK_HEIGHT);
  m_rcActiveOn.SetOrigin(ACTIVE_MARK_ORIGIN);
  m_rcActiveOn.SetSize(MARK_SIZE);
  m_rcActiveOff = m_rcActiveOn;
  m_rcActiveOff.Offset(0, DAMAGE_MARK_HEIGHT);
  SetPoint(m_ptDetails, DETAILS_POS);
  SetExtent(m_sBtnSize, BTN_SIZE);
  m_rcCurrentSlider.SetOrigin(CURRENT_SLIDER_ORIGIN);
  m_rcCurrentSlider.SetSize(CURRENT_SLIDER_SIZE);
  m_cTable.SetRect(&m_rcTable);

  m_rcTopLeft.SetOrigin(0, 0);
  m_rcTopLeft.SetSize(DAMAGE_PIC_LEFT_WIDTH, PIC_LEFT_TOP_HEIGHT);
  m_rcTopRight.SetOrigin(m_rcTopLeft.right + 1, 0);
  m_rcTopRight.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcTopLeft.GetWidth(),
                       PIC_RIGHT_TOP_HEIGHT);
  m_rcBottomLeft.SetOrigin(
      0, m_pcImgFrame->GetSurfHeight() - DAMAGE_PIC_BOTTOM_HEIGHT);
  m_rcBottomLeft.SetSize(DAMAGE_PIC_LEFT_WIDTH, DAMAGE_PIC_BOTTOM_HEIGHT);
  m_rcBottomRight.SetOrigin(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
  SRect& rrcCorner = m_rcBottomRight;
  rrcCorner.SetSize(m_pcImgFrame->GetSurfWidth() - m_rcBottomLeft.GetWidth(),
                    DAMAGE_PIC_BOTTOM_HEIGHT);

  SRect rc;
  rc.SetOrigin(SIDE_BTNS_ORIGIN);
  rc.SetSize(m_sBtnSize.cx, m_sBtnSize.cy);
  SRect rcDown;
  unsigned int i;
  for (i = 0u; i < m_cBtns.GetCount(); i++) {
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
  for (i = 0u; i < m_cDetailBtns.GetCount(); i++) {
    m_cDetailBtns[i].SetRect(&rc);
    m_cDetailBtns[i].SetUpImage((CGfxWinSurface*)m_pcImgFrame, &rc);
    rcDown = rc;
    rcDown.Offset(rc.GetWidth(), -rc.GetHeight());
    m_cDetailBtns[i].SetDownImage((CGfxWinSurface*)m_pcImgFrame, &rcDown);
    m_cDetailBtns[i].Show();
    rc.Offset(rc.GetWidth(), 0);
  }

  m_rcAutoSlider = m_rcCurrentSlider;
  m_rcAutoSlider.Inflate(AUTO_SLIDER_MARGIN);
  m_cSliders[ceAutoPoint].SetMinThumb(AUTO_THUMB_MIN);
  m_cSliders[ceAutoPoint].SetRect(&m_rcAutoSlider);
  m_cSliders[ceCurrentPoint].SetMinThumb(CURRENT_THUMB_MIN);
  m_cSliders[ceCurrentPoint].SetRect(&m_rcCurrentSlider);
  m_cBtns[ceBtnDetails].Press();
  m_bReady = true;
  AdjustWindowSize(true);
  SetSize(LARGEST_SIZE, true);
  CreateSurface();
  SetSize(0, 0, true);
}

// FUNCTION: AOA_2_8_0 0x40D120
// ?UpdateMinSize@CDamageDisp@@QAEXXZ
void CDamageDisp::UpdateMinSize() {
  if (!m_pcImgFrame ||
      !m_pcImgFrame->m_cSurfaceList[m_pcImgFrame->m_uActiveSurfaceIndex]
           .piDxSurface)
    return;
  m_iColsWidth = 0;
  for (unsigned int i = 0u; i < m_cTable.m_cCols.GetCount(); i++) {
    SGfxTableCol* psColumn = m_cTable.GetColumn(i);
    if (!psColumn->m_bHidden && i != 0u) m_iColsWidth += psColumn->m_iWidth;
  }
  int iWidth = m_rcWin.GetRange() - m_cTable.m_rcClient.GetRange() +
               m_iColsWidth + SYSTEM_COL_MIN;
  if (iWidth < (int)m_pcImgFrame->m_dwSurfWidth)
    iWidth = m_pcImgFrame->m_dwSurfWidth;
  SetMinSize(iWidth, m_pcImgFrame->m_dwSurfHeight);
}

// FUNCTION: AOA_2_8_0 0x40D1E0
// ?AdjustWindowSize@CDamageDisp@@QAEX_N@Z
void CDamageDisp::AdjustWindowSize(bool bAutoVertical) {
  if (!m_bReady) return;
  g_cLog.Printf("Debug (CDamageDisp::AdjustWindowSize) AutoVertical(%d)",
                bAutoVertical);
  UpdateMinSize();
  SGfxTableCol* psColumn = m_cTable.GetColumn(ceSystem);
  int iHeight = m_cTable.m_iRowsHeight;
  iHeight -= m_rcTable.GetHeight();
  iHeight += m_rcWin.GetHeight() + BOTTOM_SPACE;
  if (!bAutoVertical) {
    if (iHeight > m_rcWin.GetHeight()) iHeight = m_rcWin.GetHeight();
  }
  SetSize(m_sMinSize.cx + psColumn->m_iWidth - SYSTEM_COL_MIN, iHeight, true);
}

// FUNCTION: AOA_2_8_0 0x40D290
// ?SetSize@CDamageDisp@@UAE_NHH_N@Z
bool CDamageDisp::SetSize(int iWidth, int iHeight, bool bForce) {
  int iOldWidth = m_rcWin.GetWidth();
  int iOldHeight = m_rcWin.GetHeight();
  bool bSized = CGfxWinBase::SetSize(iWidth, iHeight, bForce);
  if (!bSized) return bSized;
  int iWider = m_rcWin.GetWidth() - iOldWidth;
  int iTaller = m_rcWin.GetHeight() - iOldHeight;
  if (m_bReady && (iWider != 0 || iTaller != 0)) {
    m_ptDetails.Offset(0, iTaller);
    m_rcGround.right += iWider;
    m_rcGround.bottom += iTaller;
    m_rcTable.right += iWider;
    m_rcTable.bottom += iTaller;
    m_rcCurrentSlider.Offset(0, iTaller);
    m_rcAutoSlider.Offset(0, iTaller);
    m_rcScroll.Offset(iWider, 0);
    m_rcScroll.bottom += iTaller;
    m_cTable.SetSize(m_rcTable.GetWidth(), m_rcTable.GetHeight(), true);
    m_cTable.m_cSlider.SetRect(&m_rcScroll);
    m_cTable.SetColumnWidth(ceSystem,
                            m_cTable.m_rcClient.GetWidth() - m_iColsWidth);
    for (unsigned int i = 0u; i < m_cDetailBtns.GetCount(); i++)
      m_cDetailBtns[i].MoveBy(0, iTaller, true);
    m_cSliders[ceAutoPoint].MoveBy(0, iTaller, true);
    m_cSliders[ceCurrentPoint].MoveBy(0, iTaller, true);
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x40D480
// ?ScrollUp@CDamageDisp@@UAEXXZ
void CDamageDisp::ScrollUp() {
  m_cTable.ScrollUp();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// FUNCTION: AOA_2_8_0 0x40D4B0
// ?ScrollDown@CDamageDisp@@UAEXXZ
void CDamageDisp::ScrollDown() {
  m_cTable.ScrollDown();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

// FUNCTION: AOA_2_8_0 0x40D4E0
// ?ScrollToTop@CDamageDisp@@UAEXXZ
void CDamageDisp::ScrollToTop() {
  m_cTable.ScrollToTop();
  if (m_cTable.m_bScrolled) m_bScrolled = true;
}

// Shares its code (0x418250) with CSquadListWin's.
void CDamageDisp::ScrollToEnd() {
  m_cTable.ScrollToEnd();
  if (!m_cTable.m_bScrolled) m_bScrolled = false;
}

// Draws the frame from the corners of the picture and the title, and with the
// details on show the bar of repair points.
// FUNCTION: AOA_2_8_0 0x40D510
// ?DrawBackground@CDamageDisp@@UAE_NXZ
bool CDamageDisp::DrawBackground() {
  if (m_bAdjust) {
    AdjustWindowSize(true);
    m_bAdjust = false;
  }
  CDxSurface* pcSurface = m_pcSurface;
  pcSurface->FillArea(0);
  if (m_bFocused) {
    m_cTable.SetBackColor(m_sGroundColor.m_sColor);
    pcSurface->FillRGBA(&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
    pcSurface->DrawHLine(m_rcGround.left + GROUND_TOP_INDENT, GROUND_TOP_ROW,
                         m_rcGround.GetRange() - GROUND_TOP_SHORTER,
                         m_sGroundColor.m_dwPacked);
    pcSurface->DrawHLine(
        m_rcGround.left + GROUND_TOP_INDENT, GROUND_TOP_ROW + 1,
        m_rcGround.GetRange() - GROUND_TOP_SHORTER, m_sGroundColor.m_dwPacked);
  } else
    m_cTable.ClearBackColor();

  int iBottom = -m_rcBottomLeft.GetHeight() + m_rcWin.GetHeight();
  DrawPart(m_pcImgFrame, pcSurface, 0, 0, m_rcTopLeft);
  DrawPart(m_pcImgFrame, pcSurface, 0, iBottom, m_rcBottomLeft);
  int iRight = m_rcWin.GetWidth() - m_rcTopRight.GetWidth();
  DrawPart(m_pcImgFrame, pcSurface, iRight, 0, m_rcTopRight);
  DrawPart(m_pcImgFrame, pcSurface, iRight, iBottom, m_rcBottomRight);
  if (m_bFocused) m_pcImgFrame->Blit(pcSurface, &m_ptTitle, &m_rcTitle);

  // the edges between the corners go on with the last pixels of the corners
  int i;
  int iPos, iLen;
  iLen = iRight - m_rcTopLeft.right - 1;
  iPos = m_rcTopLeft.right + 1;
  for (i = DAMAGE_EDGE_TOP_START; i < EDGE_TOP_END; i++)
    pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
  {
    int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
    for (i = iBottom; i < iEnd; i++) {
      DWORD dwColor = pcSurface->GetPixel(iPos - 1, i);
      if (dwColor) pcSurface->DrawHLine(iPos, i, iLen, dwColor);
    }
  }
  iLen = iBottom - m_rcTopLeft.bottom - 1;
  iPos = m_rcTopLeft.bottom + 1;
  for (i = EDGE_LEFT_START; i < EDGE_LEFT_END; i++) {
    DWORD dwColor = pcSurface->GetPixel(i, iPos - 1);
    if (dwColor) pcSurface->DrawVLine(i, iPos, iLen, dwColor);
  }
  {
    iPos = m_rcTopRight.bottom + 1;
    int iEnd = m_rcFrame.right;
    iLen = iBottom - iPos;
    for (i = iEnd - DAMAGE_EDGE_RIGHT_WIDTH; i <= iEnd; i++)
      pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  }

  DrawPart(m_pcImgFrame, pcSurface, m_rcSide.left, m_rcSide.top, m_rcSide);
  if (m_bDetails) DrawDetails(false);
  return true;
}

// Draws the bar with the repair points left, the automatic repair point at its
// lower edge and both as numbers beside it.
// FUNCTION: AOA_2_8_0 0x40D830
// ?DrawDetails@CDamageDisp@@QAEX_N@Z
void CDamageDisp::DrawDetails(bool bAutoMark) {
  CDxSurface* pcSurface = m_pcSurface;
  m_pcImgFrame->Blit(pcSurface, &m_ptDetails, &m_rcDetails);
  pcSurface->FillRGBA(&m_rcCurrentSlider, SLIDER_GROUND_COLOR);
  int iWidth = m_rcCurrentSlider.GetWidth();
  pcSurface->DrawHLineRGBA(m_rcCurrentSlider.left, m_rcCurrentSlider.top,
                           iWidth, SLIDER_EDGE_COLOR);
  pcSurface->DrawHLineRGBA(m_rcCurrentSlider.left, m_rcCurrentSlider.bottom,
                           iWidth, SLIDER_EDGE_COLOR);
  DWORD dwColor = m_cColors[DAMAGEDISP_FRAME].m_dwPacked;
  int iHeight = m_rcCurrentSlider.GetHeight();
  pcSurface->DrawVLine(m_rcCurrentSlider.left, m_rcCurrentSlider.top, iHeight,
                       dwColor);
  pcSurface->DrawVLine(m_rcCurrentSlider.right, m_rcCurrentSlider.top, iHeight,
                       dwColor);

  SRect rc = m_rcCurrentSlider;
  rc.Inflate(-1, -1);
  int iPos = m_cSliders[ceCurrentPoint].GetThumbPos();
  pcSurface->DrawHLine(rc.left, rc.top + 1, iPos - rc.left + 1,
                       m_cColors[DAMAGEDISP_FRAME].m_dwPacked);
  pcSurface->DrawVLineRGBA(iPos, rc.top, rc.GetHeight(), SLIDER_END_COLOR);
  if (bAutoMark) {
    int iX = m_cSliders[ceAutoPoint].GetThumbPos();
    int iY = m_rcCurrentSlider.bottom;
    dwColor = m_cColors[DAMAGEDISP_AUTO_MARK].m_dwPacked;
    pcSurface->DrawPixel(iX, iY, dwColor);
    pcSurface->DrawHLine(iX, iY + 1, -2, dwColor);
    pcSurface->DrawHLine(iX, iY + 2, -3, dwColor);
  }

  HDC hDC = pcSurface->GetDC();
  SetBkMode(hDC, TRANSPARENT);
  CGdiText cFont;
  cFont.m_hDC = hDC;
  cFont.SetFont(&m_cSmallFont);
  CStr cText(DAMAGE_VALUE_TEXT_LEN);
  int iValue = m_cSliders[ceCurrentPoint].m_iPos;
  cText.Format("%d", iValue);
  RECT rcText;
  rcText.left = m_rcCurrentSlider.right + VALUE_GAP;
  rcText.top = m_rcCurrentSlider.top;
  rcText.right = rcText.left + VALUE_WIDTH;
  rcText.bottom = m_rcCurrentSlider.bottom;
  DrawText(hDC, cText, cText.GetLength(), &rcText,
           DT_SINGLELINE | DT_VCENTER | DT_NOCLIP);
  cText.Format("%d", m_iAutoPoint);
  rcText.right = m_rcCurrentSlider.left - VALUE_GAP;
  rcText.left = rcText.right - VALUE_WIDTH;
  DrawText(hDC, cText, cText.GetLength(), &rcText,
           DT_SINGLELINE | DT_VCENTER | DT_NOCLIP | DT_RIGHT);
  pcSurface->ReleaseDC(hDC);
}

// FUNCTION: AOA_2_8_0 0x40DCB0
// ?OnPress@CDamageDisp@@UAEXK@Z
void CDamageDisp::OnPress(unsigned long dwTag) {
  if (dwTag == m_cBtns[ceBtnDetails].m_dwTag)
    ShowDetails(true);
  else
    ShowColumn(dwTag);
}

// FUNCTION: AOA_2_8_0 0x40DD60
// ?OnRelease@CDamageDisp@@UAEXK@Z
void CDamageDisp::OnRelease(unsigned long dwTag) {
  if (dwTag == m_cBtns[ceBtnDetails].m_dwTag)
    ShowDetails(false);
  else
    HideColumn(dwTag);
}

// FUNCTION: AOA_2_8_0 0x40DE10
// ?OnClick@CDamageDisp@@UAEXKHHPAVCGameWndMgr@@@Z
void CDamageDisp::OnClick(unsigned long dwTag, int iColumn, int iRow,
                          CGameWndMgr* pcMouse) {
  if (dwTag != m_cTable.m_dwTag || !pcMouse->m_sLeft.m_bPressed) return;
  CPtrDNode<CShipSystem>* pcNode = m_cSystems.FindNodeByID(iRow);
  if (!pcNode) return;
  CShipSystem* pcSystem = pcNode->m_pcItem;
  if (!pcSystem) return;
  switch (iColumn) {
    case ceAuto:
      pcSystem->m_bAutoRepair = !pcSystem->m_bAutoRepair;
      break;
    case ceRepair:
      pcSystem->m_bRepair = !pcSystem->m_bRepair;
      break;
  }
  m_cTable.InvalidateColumn(iColumn);
}

// Draws the cells that show a picture: the marks for automatic repair, repair
// and activity and the bar of what is left.
// FUNCTION: AOA_2_8_0 0x40DEA0
// ?OnDrawCell@CDamageDisp@@UAEXKHHPAUSRect@@PAVCGfxWinSurface@@@Z
void CDamageDisp::OnDrawCell(unsigned long dwTag, int iColumn, int iRow,
                             SRect* prcCell, CGfxWinSurface* pcSurface) {
  if (dwTag != m_cTable.m_dwTag) return;
  CPtrDNode<CShipSystem>* pcNode = m_cSystems.FindNodeByID(iRow);
  if (!pcNode) return;
  CShipSystem* pcSystem = pcNode->m_pcItem;
  if (!pcSystem) return;
  if (iColumn == ceAuto) {
    if (pcSystem->m_bAutoRepair) {
      POINT pt = {prcCell->left, prcCell->top};
      m_pcImgFrame->Blit(pcSurface, &pt, &m_rcAutoOn);
    } else {
      POINT pt = {prcCell->left, prcCell->top};
      m_pcImgFrame->Blit(pcSurface, &pt, &m_rcAutoOff);
    }
  } else if (iColumn == ceRepair) {
    if (pcSystem->m_bRepair) {
      POINT pt = {prcCell->left, prcCell->top};
      m_pcImgFrame->Blit(pcSurface, &pt, &m_rcRepairOn);
    } else {
      POINT pt = {prcCell->left, prcCell->top};
      m_pcImgFrame->Blit(pcSurface, &pt, &m_rcRepairOff);
    }
  } else if (iColumn == ceActive) {
    if (pcSystem->IsActive()) {
      POINT pt = {prcCell->left, prcCell->top};
      m_pcImgFrame->Blit(pcSurface, &pt, &m_rcActiveOn);
    } else {
      POINT pt = {prcCell->left, prcCell->top};
      m_pcImgFrame->Blit(pcSurface, &pt, &m_rcActiveOff);
    }
  } else if (iColumn == cePercent) {
    // the part that is lost comes from the row below it in the picture
    float fDamage = 1.0f - pcSystem->m_fLevel / pcSystem->m_fMax;
    POINT pt;
    int iLeft = prcCell->left;
    SRect rcLeft = m_rcBar;
    int iLost = (int)(fDamage * rcLeft.GetRange() + 0.5f);
    rcLeft.right -= iLost;
    if (iLost > 0) {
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

// FUNCTION: AOA_2_8_0 0x40E0E0
// ?OnChange@CDamageDisp@@UAEXKH@Z
void CDamageDisp::OnChange(unsigned long dwTag, int iPos) {
  if (dwTag == m_cSliders[ceAutoPoint].m_cThumb.m_dwTag) {
    m_iAutoPoint = iPos;
    GetLinkToBase()->m_fAutoRepairPoint = (float)iPos;
  }
}

// FUNCTION: AOA_2_8_0 0x40E130
// ?OnDrawBtnDown@CDamageDisp@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CDamageDisp::OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                                SRect* prcClient) {
  if (dwTag == m_cSliders[ceAutoPoint].m_cThumb.m_dwTag) {
    DrawDetails(false);
    int iX = (prcClient->GetWidth() >> 1) + prcClient->left;
    int iY = prcClient->bottom - THUMB_DOWN_UP;
    DWORD dwColor = m_cColors[DAMAGEDISP_THUMB_DOWN].m_dwPacked;
    pcSurface->DrawPixel(iX, iY, dwColor);
    pcSurface->DrawHLine(iX, iY + 1, -2, dwColor);
    pcSurface->DrawHLine(iX, iY + 2, -3, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x40E1B0
// ?OnDrawBtnHover@CDamageDisp@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CDamageDisp::OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                                 SRect* prcClient) {
  if (dwTag == m_cSliders[ceAutoPoint].m_cThumb.m_dwTag) {
    int iX = (prcClient->GetWidth() >> 1) + prcClient->left;
    int iY = prcClient->bottom - THUMB_HOVER_UP;
    DWORD dwColor = m_cColors[DAMAGEDISP_THUMB_HOVER].m_dwPacked;
    pcSurface->DrawPixel(iX, iY, dwColor);
    pcSurface->DrawHLine(iX, iY + 1, -2, dwColor);
    pcSurface->DrawHLine(iX, iY + 2, -3, dwColor);
    pcSurface->DrawHLine(iX, iY + 3, -4, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x40E230
// ?OnDrawBtnUp@CDamageDisp@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CDamageDisp::OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                              SRect* prcClient) {
  if (dwTag == m_cSliders[ceAutoPoint].m_cThumb.m_dwTag ||
      dwTag == m_cSliders[ceCurrentPoint].m_cThumb.m_dwTag)
    DrawDetails(true);
}

// Compiler-generated and template functions of this file

// SYNTHETIC: AOA_2_8_0 0x40BC20
// ??_GCDamageDisp@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x40BC40
// ??1CShipSystemsView@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x40BC70
// ??_GCShipSystemsView@@UAEPAXI@Z

// SYNTHETIC: AOA_2_8_0 0x40C2A0
// $E
// TEMPLATE: AOA_2_8_0 0x40E260
// ??0?$CLinkedView@VCShipSystemManager@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x40E290
// ?SetLinker@?$CLinkedView@VCShipSystemManager@@@@UAEXPAV?$CClassLinker@VCShipSystemManager@@@@K@Z
// TEMPLATE: AOA_2_8_0 0x40E3C0
// ?Add@?$CPtrDataList@VCShipSystem@@@@QAEPAV?$CPtrDNode@VCShipSystem@@@@PAVCShipSystem@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x40E5E0
// ??_G?$CLinkedView@VCShipSystemManager@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593D38
// class CLinkedView<CShipSystemManager>
// SYNTHETIC: AOA_2_8_0 0x40E620
// ??_G?$CPtrDNode@VCShipSystem@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593D6C
// class CPtrDNode<CShipSystem>
// FUNCTION: AOA_2_8_0 0x40E910
// ?OnEdit@IGfxTableNotify@@UAE_NKPAUSGfxTableCell@@_NPAVCGfxTxtWin@@@Z
// FUNCTION: AOA_2_8_0 0x40E920
// ?OnEdited@IGfxTableNotify@@UAE_NKPAUSGfxTableCell@@PAVCStr@@@Z
// FUNCTION: AOA_2_8_0 0x40E930
// ?OnEditKey@IGfxTableNotify@@UAE_NKPAUSGfxTableCell@@PAVCKeyMgr@@PAVCStr@@@Z
// TEMPLATE: AOA_2_8_0 0x40E750
// ?AddItem@?$CPtrDataList@V?$CLinkedView@VCShipSystemManager@@@@@@QAEPAV?$CLinkedView@VCShipSystemManager@@@@PAV2@ABK_N@Z
// TEMPLATE: AOA_2_8_0 0x40E770
// ?AddNode@?$CLinkIDList@USDamageState@@PAVCShipSystem@@@@QAEPAV?$CLinkIDNode@USDamageState@@PAVCShipSystem@@@@ABQAVCShipSystem@@@Z
// SYNTHETIC: AOA_2_8_0 0x40E940
// ??_G?$CLinkIDNode@USDamageState@@PAVCShipSystem@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593D74
// class CLinkIDNode<SDamageState, class CShipSystem *>
// TEMPLATE: AOA_2_8_0 0x40EA70
// ?Add@?$CPtrDataList@V?$CLinkedView@VCShipSystemManager@@@@@@QAEPAV?$CPtrDNode@V?$CLinkedView@VCShipSystemManager@@@@@@PAV?$CLinkedView@VCShipSystemManager@@@@ABK_N@Z
// SYNTHETIC: AOA_2_8_0 0x40EC50
// ??_G?$CPtrDNode@V?$CLinkedView@VCShipSystemManager@@@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x593D7C
// class CPtrDNode<CLinkedView<CShipSystemManager>>
// TEMPLATE: AOA_2_8_0 0x40ED80
// ?Remove@?$CVarArray@VCGfxWinBtn@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x40F060
// ?Add@?$CVarArray@VCGfxWinBtn@@@@QAEIIPBVCGfxWinBtn@@@Z
// TEMPLATE: AOA_2_8_0 0x40F4E0
// ?Remove@?$CVarArray@VCGfxSlider@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x40F8E0
// ?Add@?$CVarArray@VCGfxSlider@@@@QAEIIPBVCGfxSlider@@@Z
// TEMPLATE: AOA_2_8_0 0x40FD90
// ?Add@?$CVarArray@USGfxPackedColor@@@@QAEIIPBUSGfxPackedColor@@@Z
// FUNCTION: AOA_2_8_0 0x40FF00
// ??4CGfxWinBtn@@QAEAAV0@ABV0@@Z
// SYNTHETIC: AOA_2_8_0 0x410340
// ??_ECGfxWinBtn@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4103A0
// ??1CGfxWinBtn@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x410460
// ??_ECGfxSlider@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4108D0
// ??4?$CVarArray@USRect@@@@QAEAAV0@ABV0@@Z
// TEMPLATE: AOA_2_8_0 0x410920
// ?Set@?$CVarArray@PAVCGfxWinSurface@@@@QAEXIPBQAVCGfxWinSurface@@@Z
// TEMPLATE: AOA_2_8_0 0x410A40
// ?Set@?$CVarArray@USRect@@@@QAEXIPBUSRect@@@Z
// SYNTHETIC: AOA_2_8_0 0x410A80
// ??_ECDamageDisp@@WBCM@AEPAXI@Z

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x4104C0
// ??4CGfxWinBase@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x410890
// ??4SGfxWinState@@QAEAAU0@ABU0@@Z
// FUNCTION: AOA_2_8_0 0x410A90
// ?FindSurface@CDxImageMgr@@QAEPAV?$CLinkIDNode@VCDxSurface@@I@@KPBD@Z

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x4125F0
// ?Copy@CStr@@QAEXABV1@@Z
