#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_WeaponGroup.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_WeaponGroup.cpp"
#endif
// AoAClientCode\AoA_WeaponGroup.cpp: the window that says which guns fire
// together.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
#include "AoAGame.h"
#include "AoA_WeaponGroup.hpp"
#include "Dx7Api.hpp"
#include "GameWndMgr.hpp"
#include "GdiFont.hpp"
#include "KeyMgr.hpp"
#include "Point.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// WeapDisp.tga, the picture of the window, cut into its corners
#define WEAPONS_PIC_LEFT_WIDTH 136
#define PIC_LEFT_TOP_HEIGHT 12
#define PIC_RIGHT_TOP_HEIGHT 23
#define WEAPONS_PIC_BOTTOM_HEIGHT 6
// the rows and columns of the corners that the edges between them repeat
#define WEAPONS_EDGE_TOP_START 2
#define EDGE_TOP_END 7
#define EDGE_LEFT_WIDTH 3
#define WEAPONS_EDGE_RIGHT_WIDTH 9

// the places in it
#define WEAPONS_GROUND_POS 2, 6
#define WEAPONS_GROUND_SIZE 145, 49
#define INNER_POS 4, 12
#define INNER_SIZE 139, 41
#define WEAPONS_SCROLL_POS 147, 19
#define WEAPONS_SCROLL_SIZE 5, 34
#define WEAPONS_TITLE_POS 8, 0
#define TITLE_PIC_POS 8, 12  // the title of the window with the focus
#define WEAPONS_TITLE_SIZE 121, 12
#define START_HEIGHT 166
// a row of the ground that is visible above it
#define GROUND_TOP_ROW 5
#define GROUND_TOP_INDENT 3
#define GROUND_TOP_SHORTER 2

// the guns above the list of groups, with a wire below them
#define MAX_GUN_BTNS 6u
#define GUNS_GAP_TOP 4
#define GUNS_GAP_BOTTOM 27
#define UNUSED_MARGIN 20
#define WIRE_TOP 8
#define PLUG_WIDTH 3
#define PLUG_HEIGHT 5
#define GUN_NAME_LEFT 11  // from the gun's middle
#define GUN_NAME_TOP 3
#define GUN_NAME_LEN 64u

#define GUN_FONT CStr("Small Fonts"), 7, 0
#define GROUP_NAME_FONT CStr("Small Fonts"), 8, 0
#define NAME_COL_WIDTH 100
#define NAME_INDENT 5
#define WEAPONS_ROW_GAP 2
#define WEAPON_GROUPS 32

#define WEAPONS_GROUND_COLOR 0x18, 0x1B, 0x26
#define GROUP_NAME_COLOR 0x70, 0x84, 0xC7
#define GUN_ON_COLOR 0xCF, 0xB8, 0x8E
#define GUN_OFF_COLOR 0x73, 0x66, 0x4F
#define WIRE_COLOR 10, 10, 10

// FUNCTION: AOA_2_8_0 0x420870
// ??0CWeaponGroupDisp@@QAE@XZ
CWeaponGroupDisp::CWeaponGroupDisp() {
  m_pcShip = NULL;
  m_iTopHeight = 0;
  m_iTableHeight = 0;
  m_pcImgFrame = NULL;
  m_pcImgGunA = NULL;
  m_iGapTop = GUNS_GAP_TOP;
  m_iGapBottom = GUNS_GAP_BOTTOM;
  m_iUnusedMargin = UNUSED_MARGIN;
  m_lWeapCount = 0;
  m_iGunWidth = 0;
  m_iGunHeight = 0;
  m_rcInner.SetAll(0, 0, 0, 0);
  m_rcScroll.SetAll(0, 0, 0, 0);
  m_rcUnused.SetAll(0, 0, 0, 0);
  ClearBackColor();
  SetFont(GUN_FONT);
  GetFont()->m_iSpacing = 1;
  m_sGroundColor.m_sColor.SetRGB(WEAPONS_GROUND_COLOR);

  CGfxWinTable& rcTable = m_cTable;
  AddChild(&rcTable, false);
  rcTable.SetHeaderShown(false);
  rcTable.SetRedrawOnFocus(true);
  SGfxTableCol* psColumn =
      rcTable.AddColumn(CStr("Description"), NAME_COL_WIDTH);
  psColumn->m_cFont.SetColor(GROUP_NAME_COLOR);
  psColumn->m_cFont.Create(GROUP_NAME_FONT);
  psColumn->m_cFont.SetSpacing(1);
  psColumn->SetAlign(TABLE_ALIGN_CENTER);
  psColumn->m_bEditable = true;
  psColumn->m_iIndent = NAME_INDENT;
  rcTable.SetPadding(NAME_INDENT, 0);
  rcTable.SetRowGap(WEAPONS_ROW_GAP);
  rcTable.SetNotify(this);
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  m_cTable.Show();
#else
  rcTable.Show();
#endif
  m_bReady = false;

  m_cBtnArray.SetSize(MAX_GUN_BTNS);
  for (unsigned int i = 0u; i < m_cBtnArray.GetCount(); i++) {
    AddChild(&m_cBtnArray[i], false);
    m_cBtnArray[i].SetMode(false, true);
    m_cBtnArray[i].AddListener(this, this);
  }
  m_sOnColor.m_sColor.SetRGB(GUN_ON_COLOR);
  m_sOffColor.m_sColor.SetRGB(GUN_OFF_COLOR);
  m_sWireColor.m_sColor.SetRGB(WIRE_COLOR);
}

// SYNTHETIC: AOA_2_8_0 0x420C90
// ??_GCWeaponGroupDisp@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4224F0
// ??_ECWeaponGroupDisp@@WBDI@AEPAXI@Z
// FUNCTION: AOA_2_8_0 0x420CB0
// ??1CWeaponGroupDisp@@UAE@XZ

// Shows the guns of a ship, a button for each. A ship with more guns than there
// are buttons is not shown.
// FUNCTION: AOA_2_8_0 0x420D60
// ?LinkToObject@CWeaponGroupDisp@@QAEXPAVCGameShip@@@Z
void CWeaponGroupDisp::LinkToObject(CGameShip* pcObject) {
#line 70
  AOA_ASSERT(pcObject);
  Unlink(0u);
  CShipSystemManager* pcSystems = pcObject->m_pcSceneObj;
  m_lWeapCount = pcSystems->GetGroupSize(ceSystemGun);
  if (m_lWeapCount > (int)m_cBtnArray.GetCount()) {
    m_pcShip = NULL;
    g_cLog.Printf(
        "Warning (CWeaponGroupDisp::LinkToObject) Too many guns(%d) for "
        "display.",
        m_lWeapCount);
    return;
  }
  m_pcShip = pcObject;
  SetLinker(pcSystems, 0u);
  UpdateMinSize();
  int iHeight = m_rcWin.GetHeight();
  int iWidth = m_rcWin.GetWidth();
  SetSize(iWidth, iHeight, true);
  int i;
  for (i = m_lWeapCount; i < (int)m_cBtnArray.GetCount(); i++) {
    m_cBtnArray[i].Hide();
    m_cBtnArray[i].SetTag(-1);
  }
  for (i = 0; i < m_lWeapCount; i++) {
    m_cBtnArray[i].Show();
    m_cBtnArray[i].SetTag(i);
  }
  UpdateBtns(m_cTable.GetSelectedRow());
  SetGroup(pcSystems->GetGunGroup());
}

// Loads the pictures of the frame and of a gun and places the parts of the
// window.
// FUNCTION: AOA_2_8_0 0x421060
// ?SetGfxEngine@CWeaponGroupDisp@@UAEXPAX@Z
void CWeaponGroupDisp::SetGfxEngine(void* pcGfxEngine) {
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
  m_pcImgFrame = pcImageMgr->GetSurface(
      pcImageMgr->LoadPicture("WeapDisp.tga", false, true, false), NULL);
#line 122
  AOA_ASSERT(m_pcImgFrame);
  GetImgFrame()->SetTransparencyColor(0u, 0u, -1);
  m_pcImgGunA = pcImageMgr->GetSurface(
      pcImageMgr->LoadPicture("GunIcon1.tga", false, true, false), NULL);
#line 127
  AOA_ASSERT(m_pcImgGunA);
  m_pcImgGunA->SetTransparencyColor(0u, 0u, -1);
  SetGunSize((int)m_pcImgGunA->m_dwSurfWidth >> 1,
             m_pcImgGunA->GetSurfHeight());

  m_rcGround.SetPos(WEAPONS_GROUND_POS);
  m_rcGround.SetSize(WEAPONS_GROUND_SIZE);
  m_rcInner.SetPos(INNER_POS);
  m_rcInner.SetSize(INNER_SIZE);
  m_rcScroll.SetPos(WEAPONS_SCROLL_POS);
  m_rcScroll.SetSize(WEAPONS_SCROLL_SIZE);
  m_iTopHeight = m_pcImgGunA->GetSurfHeight() + (m_iGapTop + m_iGapBottom);
  m_iTableHeight = m_rcInner.GetHeight() - m_iTopHeight;
  m_rcTable = m_rcInner;
  m_rcTable.SetHeight(m_iTableHeight);
  m_rcTable.Offset(0, m_iTopHeight);
  m_cTable.SetRect(&m_rcTable);
  SetPoint(m_sTitlePos, WEAPONS_TITLE_POS);
  m_rcTitle.SetPos(TITLE_PIC_POS);
  m_rcTitle.SetSize(WEAPONS_TITLE_SIZE);
  SetSize(GetImgFrame()->GetSurfWidth(), GetImgFrame()->GetSurfHeight(), true);

  SRect rcDown;
  SRect rcUp;
  rcDown.SetPosSize(0, 0, m_iGunWidth, m_iGunHeight);
  rcUp = rcDown;
  rcUp.Offset(m_iGunWidth, 0);
  for (int i = 0; i < (int)m_cBtnArray.GetCount(); i++) {
    m_cBtnArray[i].SetUpImage((CGfxWinSurface*)m_pcImgGunA, &rcUp);
    m_cBtnArray[i].SetDownImage((CGfxWinSurface*)m_pcImgGunA, &rcDown);
  }

  m_rcTopLeft.SetPos(0, 0);
  m_rcTopLeft.SetSize(WEAPONS_PIC_LEFT_WIDTH, PIC_LEFT_TOP_HEIGHT);
  m_rcTopRight.SetPos(m_rcTopLeft.right + 1, 0);
  m_rcTopRight.SetSize(GetImgFrame()->GetSurfWidth() - m_rcTopLeft.GetWidth(),
                       PIC_RIGHT_TOP_HEIGHT);
  m_rcBottomLeft.SetPos(
      0, GetImgFrame()->GetSurfHeight() - WEAPONS_PIC_BOTTOM_HEIGHT);
  m_rcBottomLeft.SetSize(WEAPONS_PIC_LEFT_WIDTH, WEAPONS_PIC_BOTTOM_HEIGHT);
  m_rcBottomRight.SetPos(m_rcBottomLeft.right + 1, m_rcBottomLeft.top);
  m_rcBottomRight.SetSize(
      GetImgFrame()->GetSurfWidth() - m_rcBottomLeft.GetWidth(),
      WEAPONS_PIC_BOTTOM_HEIGHT);
  m_bReady = true;
  UpdateMinSize();
  SetSize(m_sMinSize.cx, START_HEIGHT, true);
}

// FUNCTION: AOA_2_8_0 0x4215B0
// ?SetKeys@CWeaponGroupDisp@@QAEXPAVCKeyMgr@@@Z
void CWeaponGroupDisp::SetKeys(CKeyMgr* pcKeyMgr) {
  m_pcKeyMgr = pcKeyMgr;
  m_pcKeyMgr->ListFireGroupKeys(&m_cTable);
  m_cTable.SelectRow(0);
}

// FUNCTION: AOA_2_8_0 0x4215E0
// ?SetSurface@CWeaponGroupDisp@@UAEXK@Z
void CWeaponGroupDisp::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sOnColor);
  pcSurface->PackColor(&m_sOffColor);
  pcSurface->PackColor(&m_sWireColor);
  pcSurface->PackColor(&m_sGroundColor);
}

// FUNCTION: AOA_2_8_0 0x421880
// ?SetSize@CWeaponGroupDisp@@UAE_NHH_N@Z
bool CWeaponGroupDisp::SetSize(int iWidth, int iHeight, bool bForce) {
  int iOldWidth = m_rcWin.GetWidth();
  int iOldHeight = m_rcWin.GetHeight();
  if (!CGfxWinBase::SetSize(iWidth, iHeight, bForce)) return false;
  if (m_bReady) {
    int iWider = m_rcWin.GetWidth() - iOldWidth;
    int iTaller = m_rcWin.GetHeight() - iOldHeight;
    m_rcGround.right += iWider;
    m_rcGround.bottom += iTaller;
    m_rcInner.right += iWider;
    m_rcInner.bottom += iTaller;
    m_rcScroll.Offset(iWider, 0);
    m_rcScroll.bottom += iTaller;
    m_cTable.SetSize(m_rcInner.GetWidth(), m_rcInner.GetHeight() - m_iTopHeight,
                     true);
    m_cTable.SetColumnWidth(0, m_cTable.m_rcClient.GetWidth());
    int iLeft = ((m_rcInner.GetWidth() - m_lWeapCount * m_iGunWidth) >> 1) +
                m_rcInner.left;
    int iTop = m_rcInner.top + m_iGapTop;
    for (int i = 0; i < (int)m_cBtnArray.GetCount(); i++) {
      m_cBtnArray[i].SetSize(m_iGunWidth, m_iGunHeight, true);
      m_cBtnArray[i].SetWinPos(m_iGunWidth * i + iLeft, iTop, true);
    }
  }
  return true;
}

// Draws the frame in any size: the four corners from the picture, the edges in
// between from the corners' last pixels. Then the guns.
// FUNCTION: AOA_2_8_0 0x421A50
// ?DrawBackground@CWeaponGroupDisp@@UAE_NXZ
bool CWeaponGroupDisp::DrawBackground() {
  CDxSurface* pcSurface = m_pcSurface;
  pcSurface->FillArea(0);
  if (m_bFocused) {
    m_cTable.SetBackColor(m_sGroundColor.m_sColor);
    pcSurface->FillRGBA(&m_rcGround, m_sGroundColor.m_sColor.GetARGB());
    pcSurface->DrawHLine(m_rcGround.left + GROUND_TOP_INDENT, GROUND_TOP_ROW,
                         m_rcGround.GetRange() - GROUND_TOP_SHORTER,
                         m_sGroundColor.m_dwPacked);
  } else
    m_cTable.ClearBackColor();

  int iBottom = -m_rcBottomLeft.GetHeight() + m_rcWin.GetHeight();
  DrawPart(m_pcImgFrame, pcSurface, 0, 0, m_rcTopLeft);
  DrawPart(m_pcImgFrame, pcSurface, 0, iBottom, m_rcBottomLeft);
  int iRight = m_rcWin.GetWidth() - m_rcTopRight.GetWidth();
  DrawPart(m_pcImgFrame, pcSurface, iRight, 0, m_rcTopRight);
  DrawPart(m_pcImgFrame, pcSurface, iRight, iBottom, m_rcBottomRight);
  if (m_bFocused) m_pcImgFrame->Blit(pcSurface, &m_sTitlePos, &m_rcTitle);

  // the edges between the corners go on with the last pixels of the corners
  int i;
  int iPos, iLen;
  iLen = iRight - m_rcTopLeft.right - 1;
  iPos = m_rcTopLeft.right + 1;
  for (i = WEAPONS_EDGE_TOP_START; i < EDGE_TOP_END; i++)
    pcSurface->DrawHLine(iPos, i, iLen, pcSurface->GetPixel(iPos - 1, i));
  {
    int iEnd = m_rcBottomLeft.GetHeight() + iBottom;
    for (i = iBottom; i < iEnd; i++) {
      DWORD dwPixel = pcSurface->GetPixel(iPos - 1, i);
      if (dwPixel) pcSurface->DrawHLine(iPos, i, iLen, dwPixel);
    }
  }
  iLen = iBottom - m_rcTopLeft.bottom - 1;
  iPos = m_rcTopLeft.bottom + 1;
  for (i = 0; i < EDGE_LEFT_WIDTH; i++) {
    DWORD dwPixel = pcSurface->GetPixel(i, iPos - 1);
    if (dwPixel) pcSurface->DrawVLine(i, iPos, iLen, dwPixel);
  }
  {
    iPos = m_rcTopRight.bottom + 1;
    iLen = iBottom - iPos;
    int iEnd = m_rcFrame.right;
    for (i = iEnd - WEAPONS_EDGE_RIGHT_WIDTH; i <= iEnd; i++)
      pcSurface->DrawVLine(i, iPos, iLen, pcSurface->GetPixel(i, iPos - 1));
  }
  DrawGuns();
  return true;
}

// the length of a line that reaches one pixel past both points
static inline int GetSpan(const POINT& ptA, const POINT& ptB) {
  return ptB.x - ptA.x + 3;
}

static inline void MovePoint(POINT& rpt, int iX, int iY) {
  rpt.x += iX;
  rpt.y += iY;
}

// Draws the wire that joins the guns, their plugs and below them the names of
// their grades. The guns of the group are lit.
// FUNCTION: AOA_2_8_0 0x421CF0
// ?DrawGuns@CWeaponGroupDisp@@QAEXXZ
void CWeaponGroupDisp::DrawGuns() {
  if (!m_pcShip) return;
  CDxSurface* pcSurface = m_pcSurface;
  POINT ptStart, ptEnd;
  int iHalf = m_iGunWidth >> 1;
  SetPoint(ptStart, m_cBtnArray[0u].m_rcWin.left,
           m_cBtnArray[0u].m_rcWin.bottom);
  MovePoint(ptStart, iHalf, WIRE_TOP);
  SetPoint(ptEnd, m_cBtnArray[m_lWeapCount - 1].m_rcWin.left, ptStart.y);
  MovePoint(ptEnd, iHalf, 0);
  int i;
  for (i = 0; i < m_lWeapCount; i++) {
    int iGunX = i * m_iGunWidth + ptStart.x;
    DWORD dwColor;
    if (m_cBtnArray.GetList()[i].m_bDown)
      dwColor = m_sOnColor.m_dwPacked;
    else
      dwColor = m_sWireColor.m_dwPacked;
    pcSurface->DrawVLine(iGunX, ptStart.y, -PLUG_HEIGHT, dwColor);
    pcSurface->DrawHLine(iGunX - 1, ptStart.y - PLUG_HEIGHT, PLUG_WIDTH,
                         dwColor);
    pcSurface->DrawHLine(iGunX - 1, ptStart.y - PLUG_HEIGHT - 1, PLUG_WIDTH,
                         dwColor);
    pcSurface->DrawHLine(iGunX - 1, ptStart.y + 1, PLUG_WIDTH,
                         m_sOffColor.m_dwPacked);
  }
  m_pcSurface->DrawHLine(ptStart.x - 1, ptStart.y, GetSpan(ptStart, ptEnd),
                         m_sOnColor.m_dwPacked);

  CShipSystemManager* pcSystems = GetSystems();
  HDC hDC = pcSurface->GetDC();
  CGdiText cText;
  cText.m_hDC = hDC;
  SetBkMode(hDC, TRANSPARENT);
  cText.m_hDC = hDC;
  cText.m_pcDefFont = GetFont();
  cText.SetFont(GetFont());
  CStr cName(GUN_NAME_LEN);
  for (i = 0; i < m_lWeapCount; i++) {
    cName.Empty();
    int iGunX = i * m_iGunWidth + ptStart.x;
    CGunSystemData* pcGun =
        (CGunSystemData*)pcSystems->GetSystem(ceSystemGun, i);
    if (pcGun) pcGun->AddGradeName(cName);
    if (m_cBtnArray[i].m_bDown)
      cText.SetColor(m_sOnColor.m_sColor.GetRef());
    else
      cText.SetColor(m_sOffColor.m_sColor.GetRef());
    TextOut(hDC, iGunX - GUN_NAME_LEFT, ptStart.y + GUN_NAME_TOP, cName.Str(),
            cName.GetLength());
  }
  pcSurface->ReleaseDC(hDC);
}

// FUNCTION: AOA_2_8_0 0x4221A0
// ?DrawContent@CWeaponGroupDisp@@UAE_NXZ
bool CWeaponGroupDisp::DrawContent() {
  m_bDirty = false;
  return true;
}

// FUNCTION: AOA_2_8_0 0x4221B0
// ?OnSelect@CWeaponGroupDisp@@UAEXKHK@Z
void CWeaponGroupDisp::OnSelect(unsigned long dwTag, int iRow,
                                unsigned long dwData) {
  if (iRow < WEAPON_GROUPS && m_pcShip) ShowGroupGuns(iRow);
}

// FUNCTION: AOA_2_8_0 0x422260
// ?OnPress@CWeaponGroupDisp@@UAEXK@Z
void CWeaponGroupDisp::OnPress(unsigned long dwTag) {
  CGunSystemData* pcGun = GetGun(dwTag);
  if (pcGun) {
    int iGroup = m_cTable.GetSelectedRow();
    if (iGroup >= 0) pcGun->AddToGroup(iGroup);
  }
}

// FUNCTION: AOA_2_8_0 0x422310
// ?OnRelease@CWeaponGroupDisp@@UAEXK@Z
void CWeaponGroupDisp::OnRelease(unsigned long dwTag) {
  CGunSystemData* pcGun = GetGun(dwTag);
  if (pcGun) {
    int iGroup = m_cTable.GetSelectedRow();
    if (iGroup >= 0) pcGun->RemoveFromGroup(iGroup);
  }
}

// FUNCTION: AOA_2_8_0 0x4223C0
// ?OnDrawBtnDown@CWeaponGroupDisp@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CWeaponGroupDisp::OnDrawBtnDown(unsigned long dwTag,
                                     CGfxWinSurface* pcSurface,
                                     SRect* prcClient) {
  if (dwTag < m_lWeapCount) DrawGuns();
}

void CWeaponGroupDisp::OnDrawBtnUp(unsigned long dwTag,
                                   CGfxWinSurface* pcSurface,
                                   SRect* prcClient) {
  if (dwTag < m_lWeapCount) DrawGuns();
}

// FUNCTION: AOA_2_8_0 0x4223E0
// ?SelectGroup@CWeaponGroupDisp@@QAEXH@Z
void CWeaponGroupDisp::SelectGroup(int iGroup) {
  if (iGroup < m_cTable.GetRowCount()) m_cTable.SelectRow(iGroup);
}

// FUNCTION: AOA_2_8_0 0x422400
// ?SetGroup@CWeaponGroupDisp@@QAEXH@Z
void CWeaponGroupDisp::SetGroup(int iGroup) {
  CShipSystemManager* pcSceneObj = GetSystems();
#line 510
  AOA_ASSERT(pcSceneObj);
  pcSceneObj->SetGunGroup(iGroup);
}

// FUNCTION: AOA_2_8_0 0x422450
// ?OnGunGroup@CWeaponGroupDisp@@UAEXH@Z
void CWeaponGroupDisp::OnGunGroup(int iGroup) {
  if (iGroup < m_cTable.GetRowCount()) m_cTable.SelectRow(iGroup);
}
