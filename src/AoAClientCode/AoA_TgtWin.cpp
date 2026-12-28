// AoAClientCode\AoA_TgtWin.cpp: the target windows of the flight view.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: the headers need each other in this order
#include "WinTypes.hpp"
#include "Timer.hpp"
#include "AoA_DispMgr.hpp"
#include "PlayerLoginInfo.hpp"
#include "TargetBase.hpp"
#include "Str.hpp"
#include "DxFVF.hpp"
#include "DataStream.hpp"
#include "GfxTgtBracket.hpp"
#include "AoA_TgtWin.hpp"
#include "GfxObj.hpp"
#include "AoAGame.h"
#pragma hdrstop
#include "GdiFont.hpp"
#include "Dx7Api.hpp"
// clang-format on
#line 125 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_TgtWin.cpp"

extern int g_iMissileLock;  // 0x6077CC how far the missile lock is, 0 to 15
#define MISSILE_LOCK_MOST 15

#define NAME_FONT_SIZE 9
#define NAME_FONT_WIDTH 5
#define TARGETWIN_TEXT_COLOR 0x79, 0x6C, 0x59
#define GRID_COLOR 0x34, 0x33, 0x0A
#define TARGETWIN_UNUSED_COLOR 0, 0xFF, 0
#define TARGETWIN_GRAPH_COLOR 0xA2, 0xFA, 0xBB
#define FOCUS_GROUND_COLOR 0x68, 0x74, 0x94
#define FOCUS_TEXT_COLOR 5, 0x42, 0x59
#define LOCK_LINE_COLOR 0x6D, 0x6F, 0x73
#define TARGETWIN_BTN_FACE_COLOR 0x20, 0x24, 0x30
#define BTN_UP_COLOR 0x2E, 0x36, 0x4A
#define LOCK_FILL_COLOR 0x3B, 0x44, 0x5D
#define LOCK_MARK_COLOR 0xA5, 0xA8, 0xAE
#define LOCK_EDGE_COLOR 0x8E, 0x7D, 0x5E
#define MARK_COLOR 0x77, 0x9E, 0x68
#define TARGETWIN_GROUND_COLOR 0x121212u
#define SHAPE_GROUND_COLOR 0xA0A0Au
#define NO_SHAPE_COLOR 0x808080u  // the line for "none" in the list
#define NUMBER_COLOR 0x54BDFFu    // of the window, blue first
#define FOCUS_NUMBER_COLOR 0x3FF4FFu

// the parts of the window on tdisp1.tga and tdisp2.tga
#define NAME_POS 30, 4
#define NAME_SIZE 105, 12
#define SHAPE_POS 144, 6
#define SHAPE_SIZE 11, 9
#define DISPOSITION_POS 163, 5
#define DISPOSITION_SIZE 8, 11
#define GRAPH_POS 4, 20
#define GRAPH_SIZE 40, 28
#define SYSTEM_POS 50, 20
#define SYSTEM_SIZE 78, 12
#define UNUSED_POS 4, 77
#define UNUSED_SIZE 14, 22
#define TIME_POS 145, 28
#define TIME_SIZE 28, 11
#define CLOSING_POS 145, 47
#define CLOSING_SIZE 31, 11
#define SPEED_POS 145, 66
#define SPEED_SIZE 30, 11
#define DISTANCE_POS 130, 88
#define DISTANCE_SIZE 52, 9
#define VIEW_POS 51, 34
#define VIEW_SIZE 76, 55
#define ECMSHIFT_POS 9, 58
#define ECMSHIFT_SIZE 27, 11
#define BOUNTY_POS 6, 84
#define BOUNTY_SIZE 36, 11
#define LOCK_BTN_POS 128, 22
#define LOCK_BTN_SIZE 7, 8
#define LOCK_POS 52, 24
#define LOCK_SIZE 42, 7
#define LOCK_TEXT_RECT 47, 34, 72, 44

#define NAME_BORDER 4  // beside the name, when it has the focus
#define TEXT_LEFT 2
#define TEXT_UP 1  // the texts begin above their places
#define DISTANCE_TEXT_UP 3
#define LOCK_NUMBER_LEFT 6  // beside the slider while it is on show
#define LOCK_NUMBER_UP 4
#define LOCK_NUMBER_DOWN 3  // else below the system's name
#define NARROW_LETTER 8     // narrower ones go one pixel to the right
#define TIME_TEXT_LEFT 12
#define INSIDE_TEXT_BACK 3
#define TIME_TEXT_LONG 2u  // more letters start further left
#define CLOSING_TEXT_LEFT 9
#define CLOSING_TEXT_LONG 3u
#define NUMBER_LEN 32

#define GRID_COLUMNS 10
#define GRID_ROWS 6
#define LOCK_BAR_HEIGHT 4
#define LOCK_BAR_FILL 2  // rows between its upper and lower edge
#define LOCK_BORDER_WIDTH 3
#define LOCK_BORDER_HEIGHT 1
#define LOCK_NUMBER_WIDTH 30
#define SLIDER_LEFT_SPACE 4  // the slider reaches further than the bar
#define SLIDER_RIGHT_SPACE 5
#define SLIDER_BORDER 3
#define TARGETWIN_THUMB_SMALLEST 11
#define LOCK_PERCENT_START 85
#define EMPTY_SHAPE_ITEM 0xFFu  // the first one in the list
#define MAX_DIST_SHOWN 1e8f     // 9999999 meters
#define MAX_BOUNTY_SHOWN 99999

// FUNCTION: AOA_2_8_0 0x41A2F0
// ??0CAoATgtWin@@QAE@XZ
CAoATgtWin::CAoATgtWin() {
  m_pcTarget = NULL;
  m_bCurrent = false;
  m_pcBracket = NULL;
  m_iWindow = 0;
  m_bNameDirty = false;
  m_bSystemDirty = false;
  m_bLockDirty = false;
  m_bBracketDirty = false;
  m_bShapeDirty = false;
  m_bDispositionDirty = false;
  m_bView = false;
  m_bViewDirty = false;
  m_dwViewCount = 0u;
  m_pcImgView = NULL;
  m_pcImgFlat = NULL;
  m_iLockPercent = 0;
  m_iShape = 0;
  m_iDisposition = 0;
  SetFont(CStr("Tahoma"), NAME_FONT_SIZE, NAME_FONT_WIDTH);
  GetFont()->SetBold(true);
  SetSizable(false, false);
  m_sText.m_sColor.SetRGB(TARGETWIN_TEXT_COLOR);
  m_sGrid.m_sColor.SetRGB(GRID_COLOR);
  m_sUnusedGreen.m_sColor.SetRGB(TARGETWIN_UNUSED_COLOR);
  m_sGraph.m_sColor.SetRGB(TARGETWIN_GRAPH_COLOR);
  m_sFocusGround.m_sColor.SetRGB(FOCUS_GROUND_COLOR);
  m_sFocusText.m_sColor.SetRGB(FOCUS_TEXT_COLOR);
  m_iGraphPos = 0;
  m_dwGraphTime = 0u;
  m_dwGround = 0u;

  m_cShapeList.SetText("ShapeSelDropList");
  AddChild(&m_cShapeList, false);
  m_cShapeList.SetNotify(this);
  m_cShapeList.SetCloseOnLeave(true);
  m_cShapeList.SetHoverItems(true);

  CStr cName((unsigned int)OBJECT_NAME_LEN);
  m_cBtns.SetSize(ceNumBtns);
  unsigned int uCount = m_cBtns.GetCount();
  for (unsigned int i = 0u; i < uCount; i++) {
    cName.Format("TgtDispBtn%d", i);
    m_cBtns[i].SetText(cName);
    AddChild(&m_cBtns[i], false);
    m_cBtns[i].SetTag(i);
    m_cBtns[i].SetMode(false, true);
    m_cBtns[i].AddListener(this, this);
  }
  m_cBtns[TARGETBTN_LOCK].SetHasHover(true);

  m_cColors.SetSize(ceNumColors);
  m_cColors[ceLockLine].m_sColor.SetRGB(LOCK_LINE_COLOR);
  m_cColors[ceBtnFace].m_sColor.SetRGB(TARGETWIN_BTN_FACE_COLOR);
  m_cColors[ceBtnUp].m_sColor.SetRGB(BTN_UP_COLOR);
  m_cColors[ceLockFill].m_sColor.SetRGB(LOCK_FILL_COLOR);
  m_cColors[ceLockMark].m_sColor.SetRGB(LOCK_MARK_COLOR);
  m_cColors[ceLockEdge].m_sColor.SetRGB(LOCK_EDGE_COLOR);
  m_cColors[ceMark].m_sColor.SetRGB(MARK_COLOR);

  m_cLockSlider.SetText("TgtWinLockSetSlider");
  AddChild(&m_cLockSlider, false);
  m_cLockSlider.SetVertical(false);
  m_cLockSlider.SetNotify(this, this);
  m_cLockSlider.ClearBackColor();
  m_cLockSlider.SetVisibleParts(false, true, false);
  m_cLockSlider.Hide();
}

// SYNTHETIC: AOA_2_8_0 0x41A930
// ??_GCAoATgtWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x41A950
// ??1CAoATgtWin@@UAE@XZ
CAoATgtWin::~CAoATgtWin() {}

// FUNCTION: AOA_2_8_0 0x41AB20
// ?ShowView@CAoATgtWin@@QAEX_N@Z
void CAoATgtWin::ShowView(bool bOn) {
  if (m_bView != bOn) {
    m_bView = bOn;
    m_bViewDirty = true;
    Invalidate();
  }
}

// FUNCTION: AOA_2_8_0 0x41AB50
// ?Write@CAoATgtWin@@UAEXAAVCDataStream@@@Z
void CAoATgtWin::Write(CDataStream& rcStream) {
  CGfxWinBase::Write(rcStream);
  rcStream.Write((uint32)TGTWIN_MAGIC);
  rcStream.Write((uint32)TGTWIN_VERSION);
  rcStream.Write((uint32)m_bView);
}

// FUNCTION: AOA_2_8_0 0x41ACD0
// ?Read@CAoATgtWin@@UAE_NAAVCDataStream@@@Z
bool CAoATgtWin::Read(CDataStream& rcStream) {
  bool bRet = CGfxWinBase::Read(rcStream);
  if (rcStream.GetReadLeft() >= sizeof(uint32) &&
      *(uint32*)rcStream.GetReadPtr(0) == TGTWIN_MAGIC) {
    rcStream.Skip(sizeof(uint32));
    uint32 uVer;
    rcStream.Read(uVer);
    if (uVer == TGTWIN_VERSION) {
      uint32 uView;
      rcStream.Read(uView);
      m_bView = uView != 0u;
    }
  }
  return bRet;
}

// a frame's axes, copied out
static inline void GetRightAxis(const CFrame* pcFrame, CVector& rvVec) {
  rvVec.Set(pcFrame->m_vRight.x, pcFrame->m_vRight.y, pcFrame->m_vRight.z);
}
static inline void GetUpAxis(const CFrame* pcFrame, CVector& rvVec) {
  rvVec.Set(pcFrame->m_vUp.x, pcFrame->m_vUp.y, pcFrame->m_vUp.z);
}
static inline void GetDirAxis(const CFrame* pcFrame, CVector& rvVec) {
  rvVec.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
}
static inline float Abs(float f) { return f > 0 ? f : -f; }
// how far away something of that size fills the view
static inline float GetViewDist(int iWidth, float fSize, float fHalf) {
  float fTan = (float)tan(TGTVIEW_HALF_ANGLE);
  return (iWidth >> 1) / fTan * fSize * TGTVIEW_FILL / fHalf;
}

// Points the camera of the window at the target along the line from the own
// ship, so far away that the target fits into the picture, and turns it so that
// the own ship's up is up.
// FUNCTION: AOA_2_8_0 0x41AE50
// ?UpdateView@CAoATgtWin@@QAEXXZ
void CAoATgtWin::UpdateView() {
  m_dwViewCount++;
  if (!m_bView || !m_pcTarget) return;
  CGfxObj* pcGfxObj = m_pcTarget->GetGfxObj();
  if (!pcGfxObj) return;
  CGfxObj* pcSelf = g_pcWorld->GetSelf()->GetGfxObj();
  if (!pcSelf) return;
  CVector vDir = pcGfxObj->m_vToItem;
  CVector vUp(0, 1.0f, 0);
  CVector vRight;
  float fDot = Abs(vUp.Dot(vDir));
  if (fDot > STEEP_DOT) {
    CFrame* pcFrame = pcSelf->m_cNode.GetMatrix();
    GetRightAxis(pcFrame, vRight);
    vUp = vDir;
    vUp.CrossWith(vRight);
    if (vUp.x == 0 && vUp.y == 0 && vUp.z == 0) {
      pcFrame = pcSelf->m_cNode.GetMatrix();
      CVector vAxis;
      GetDirAxis(pcFrame, vAxis);
      vUp = vDir;
      vUp.CrossWith(vAxis);
    }
    vUp.NormalizeLen();
    vRight = vUp;
    vRight.CrossWith(vDir);
    vRight.NormalizeLen();
  } else {
    CFrame* pcFrame = pcSelf->m_cNode.GetMatrix();
    GetUpAxis(pcFrame, vUp);
    vRight = vUp;
    vRight.CrossWith(vDir);
    if (vRight.x == 0 && vRight.y == 0 && vRight.z == 0) {
      pcFrame = pcSelf->m_cNode.GetMatrix();
      CVector vAxis;
      GetDirAxis(pcFrame, vAxis);
      vRight = vDir;
      vRight.CrossWith(vAxis);
    }
    vRight.NormalizeLen();
    vUp = vDir;
    vUp.CrossWith(vRight);
    vUp.NormalizeLen();
  }
  float fHalf = (float)(m_rcView.GetWidth() >> 1);
  float fDist = GetViewDist(m_rcView.GetWidth(), pcGfxObj->m_fRadius, fHalf);
  CVector vPos = (CVector&)pcGfxObj->m_cNode.m_cFrame.m_vPos;
  vPos -= fDist * vDir;
  m_bViewDirty = true;
  m_cView.SetAxes(vDir, vRight, vUp, &vPos);
}

// Draws the picture of the window and has all fields drawn anew.
// FUNCTION: AOA_2_8_0 0x41B390
// ?DrawBackground@CAoATgtWin@@UAE_NXZ
bool CAoATgtWin::DrawBackground() {
  CDxSurface* pcImage = GetImage();
  m_dwGraphTime = 0u;
  if (pcImage) {
    {
      POINT pt = {0, 0};
      pcImage->m_bTransparent = false;
      pcImage->Blit(m_pcSurface, &pt, NULL);
      pcImage->m_bTransparent = true;
    }

    // the grid under the graph, on the picture itself
    int iHeight = m_rcGraph.GetHeight();
    int iWidth = m_rcGraph.GetWidth();
    int iStep = iWidth / GRID_COLUMNS;
    int i;
    for (i = m_rcGraph.left + ((iWidth - iStep * GRID_COLUMNS) >> 1);
         i < m_rcGraph.right; i += iStep)
      pcImage->DrawVLine(i, m_rcGraph.top, iHeight, m_sGrid.m_dwPacked);
    iStep = iHeight / GRID_ROWS;
    for (i = m_rcGraph.top + ((iHeight - iStep * GRID_ROWS) >> 1);
         i < m_rcGraph.bottom; i += iStep)
      pcImage->DrawHLine(m_rcGraph.left, i, iWidth, m_sGrid.m_dwPacked);
  } else
    m_pcSurface->FillArea(0);
  m_bNameDirty = true;
  m_bSystemDirty = true;
  m_bLockDirty = true;
  m_bBracketDirty = true;
  m_bShapeDirty = true;
  m_bDispositionDirty = true;
  m_sTime.m_bDirty = true;
  m_sDistance.m_bDirty = true;
  m_sClosing.m_bDirty = true;
  m_sSpeed.m_bDirty = true;
  m_sECMShift.m_bDirty = true;
  m_sBounty.m_bDirty = true;
  if (m_bView) m_bViewDirty = true;
  return true;
}

// FUNCTION: AOA_2_8_0 0x41B550
// ?OnChildHidden@CAoATgtWin@@UAEXPAVCGfxWinBase@@@Z
void CAoATgtWin::OnChildHidden(CGfxWinBase* pcChild) {
  if (pcChild->GetTag() == m_cShapeList.GetTag()) {
    SRect& rrc = m_cShapeList.m_rcWin;
    CDxSurface* pcImage = GetImage();
    pcImage->m_bTransparent = false;
    DrawPart(pcImage, rrc);
    pcImage->m_bTransparent = true;
    m_bShapeDirty = true;
  }
}

static inline RECT ToRect(const SRect& rs) {
  RECT r = {rs.left, rs.top, rs.right, rs.bottom};
  return r;
}

// the lock button is not pressed
static inline bool IsUp(CGfxWinBtn& rcBtn) { return !rcBtn.m_bDown; }

// Draws the fields whose content has changed.
// FUNCTION: AOA_2_8_0 0x41B5D0
// ?DrawContent@CAoATgtWin@@UAE_NXZ
bool CAoATgtWin::DrawContent() {
  if (!m_bDirty) return true;
  // First the background of every field whose content has changed
  CDxSurface* pcImage = GetImage();
  if (m_bNameDirty) {
    SRect rc = m_rcName;
    rc.Inflate(NAME_BORDER, 0);
    if (m_bFocused)
      m_pcSurface->Fill(&rc, m_sFocusGround.m_dwPacked);
    else
      m_pcSurface->Fill(&rc, 0);
    DrawPart(pcImage, rc);
  }
  if (m_bSystemDirty) m_pcSurface->Fill(&m_rcSystem, 0);
  if (m_bDispositionDirty) m_pcSurface->Fill(&m_rcDisposition, 0);
  if (m_sTime.m_bDirty) m_pcSurface->Fill(&m_rcTime, 0);
  if (m_sDistance.m_bDirty) m_pcSurface->Fill(&m_rcDistance, 0);
  if (m_sBounty.m_bDirty) m_pcSurface->Fill(&m_rcBounty, 0);
  if (m_sClosing.m_bDirty) m_pcSurface->Fill(&m_rcClosing, 0);
  if (m_sSpeed.m_bDirty) m_pcSurface->Fill(&m_rcSpeed, 0);
  if (m_sECMShift.m_bDirty) m_pcSurface->Fill(&m_rcECMShift, 0);
  if (m_bLockDirty) {
    SRect rc;
    rc.SetAll(LOCK_TEXT_RECT);
    m_pcSurface->Fill(&rc, 0);
    if (m_cBtns[TARGETBTN_LOCK].m_bDown) DrawLock();
  }
  if (m_bShapeDirty && m_iDisposition) {
    m_pcSurface->FillRGBA(&m_rcShape, SHAPE_GROUND_COLOR);
    int iX = (m_rcShape.GetWidth() >> 1) + m_rcShape.left;
    int iY = (m_rcShape.GetHeight() >> 1) + m_rcShape.top;
    if (m_iShape)
      g_cDispMgr.DrawMark(m_iShape, m_iDisposition, m_pcSurface, iX, iY);
  }
  DrawGraph();

  // then the texts, all with one device context
  bool bText = m_sBounty.m_bDirty | m_bLockDirty | m_bSystemDirty |
               m_sECMShift.m_bDirty | m_sDistance.m_bDirty | m_bNameDirty |
               m_sSpeed.m_bDirty | m_sTime.m_bDirty | m_sClosing.m_bDirty |
               m_bDispositionDirty;
  if (m_pcTarget && bText && m_pcTarget->GetGfxObj()) {
    int iDisposition = m_pcTarget->GetDisposition();
    DWORD dwColor = g_cDispMgr.m_cInfos.GetList()[m_pcTarget->GetDisposition()]
                        .m_asColors[DISPCOLOR_PLAIN]
                        .m_sColor.GetRef();
    CGdiFont* pcFont = GetFont();
    HFONT hFont = pcFont->GetHandle();
    HDC hDC = m_pcSurface->GetDC();
    SetBkMode(hDC, TRANSPARENT);
    SelectObject(hDC, hFont);
    CStr cText((unsigned int)NUMBER_LEN);
    if (m_bNameDirty) {
      if (m_bFocused)
        SetTextColor(hDC, m_sFocusText.m_sColor.GetRef() & COLOR_RGB_MASK);
      else
        SetTextColor(hDC, m_sText.m_sColor.GetRef() & COLOR_RGB_MASK);
      RECT rcText = ToRect(m_rcName);
      DrawText(hDC, m_pcTarget->GetName(), strlen(m_pcTarget->GetName()),
               &rcText, DT_SINGLELINE | DT_CENTER);
      if (m_bFocused)
        SetTextColor(hDC, FOCUS_NUMBER_COLOR);
      else
        SetTextColor(hDC, NUMBER_COLOR);
      cText.Format("%d.", m_iWindow + 1);
      TextOut(hDC, m_rcName.left + TEXT_LEFT, m_rcName.top, cText,
              cText.GetLength());
    }
    SetTextColor(hDC, m_sText.m_sColor.GetRef() & COLOR_RGB_MASK);
    if (m_bSystemDirty && IsUp(m_cBtns[TARGETBTN_LOCK]))
      TextOut(hDC, m_rcSystem.left, m_rcSystem.top, m_cSystem,
              m_cSystem.GetLength());
    if (m_bLockDirty) {
      if (m_cBtns[TARGETBTN_LOCK].m_bDown) {
        int iPos = m_cLockSlider.m_iPos;
        cText.Format("%d", iPos);
        TextOut(hDC, m_rcLock.right + LOCK_NUMBER_LEFT,
                m_rcLock.top - LOCK_NUMBER_UP, cText, cText.GetLength());
      } else {
        cText.Format("%3d", m_iLockPercent);
        TextOut(hDC, m_rcSystem.left, m_rcSystem.bottom + LOCK_NUMBER_DOWN,
                cText, cText.GetLength());
      }
    }
    if (m_sTime.m_bDirty)
      TextOut(hDC, m_sTime.m_iX, m_rcTime.top - TEXT_UP, m_sTime.m_cText,
              m_sTime.m_cText.GetLength());
    if (m_sClosing.m_bDirty)
      TextOut(hDC, m_sClosing.m_iX, m_rcClosing.top - TEXT_UP,
              m_sClosing.m_cText, m_sClosing.m_cText.GetLength());
    if (m_sSpeed.m_bDirty)
      TextOut(hDC, m_sSpeed.m_iX, m_rcSpeed.top - TEXT_UP, m_sSpeed.m_cText,
              m_sSpeed.m_cText.GetLength());
    if (m_sDistance.m_bDirty)
      TextOut(hDC, m_rcDistance.left + TEXT_LEFT,
              m_rcDistance.top - DISTANCE_TEXT_UP, m_sDistance.m_cText,
              m_sDistance.m_cText.GetLength());
    if (m_sECMShift.m_bDirty)
      TextOut(hDC, m_rcECMShift.left + TEXT_LEFT, m_rcECMShift.top - TEXT_UP,
              m_sECMShift.m_cText, m_sECMShift.m_cText.GetLength());
    if (m_sBounty.m_bDirty)
      TextOut(hDC, m_rcBounty.left + TEXT_LEFT, m_rcBounty.top - TEXT_UP,
              m_sBounty.m_cText, m_sBounty.m_cText.GetLength());
    if (m_bDispositionDirty) {
      const char* pcName = g_cDispMgr.m_cInfos[iDisposition].m_acKey;
      SetTextColor(hDC, dwColor & COLOR_RGB_MASK);
      int iX = m_rcDisposition.left;
      if (GetFont()->m_aiCharWidth[*pcName] < NARROW_LETTER) iX++;
      TextOut(hDC, iX, m_rcDisposition.top - TEXT_UP, pcName, 1);
    }
    m_pcSurface->ReleaseDC(hDC);
  }
  if (m_cShapeList.m_bVisible && (m_sTime.m_bDirty || m_sDistance.m_bDirty ||
                                  m_sClosing.m_bDirty || m_sSpeed.m_bDirty))
    m_cShapeList.Invalidate();
  m_bNameDirty = false;
  m_bSystemDirty = false;
  m_bLockDirty = false;
  m_bShapeDirty = false;
  m_bDispositionDirty = false;
  m_sTime.SetDirty(false);
  m_sDistance.SetDirty(false);
  m_sClosing.SetDirty(false);
  m_sSpeed.SetDirty(false);
  m_sECMShift.SetDirty(false);
  m_sBounty.SetDirty(false);
  m_bBracketDirty = false;
  m_bDirty = true;  // the parts have flags of their own
  return true;
}

// FUNCTION: AOA_2_8_0 0x41BF10
// ?DrawGraph@CAoATgtWin@@QAEXXZ
// Three times a second another point of the target's shields and damage.
void CAoATgtWin::DrawGraph() {
  if (!m_pcSurface) return;
  DWORD dwNow = g_pcTime->GetNow();
  if (dwNow < m_dwGraphTime) return;
  m_dwGraphTime = dwNow + TGTWIN_GRAPH_STEP;
  CDxSurface* pcImage = GetImage();
  pcImage->m_bTransparent = false;
  {
    POINT pt;
    SetPoint(pt, m_rcGraph.left, m_rcGraph.top);
    pcImage->Blit(m_pcSurface, &pt, &m_rcGraph);
  }
  pcImage->m_bTransparent = true;
  if (!m_pcTarget || !m_pcTarget->GetSceneObj()->FindByName("Shield")) return;

  DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[m_pcTarget->GetDisposition()]
                      .m_asColors[DISPCOLOR_PLAIN]
                      .m_dwPacked;
  int iMax = (int)m_pcTarget->GetSceneObj()->FindByName("Shield")->GetMax();
  int iHeight = m_rcGraph.GetHeight() - 1;
  int iShields = m_pcTarget->GetShields();
  int iDamage = m_pcTarget->GetDamageLevel();
  if (iShields > iMax) iShields = iMax;
  if (iDamage > FULL_PERCENT) iDamage = FULL_PERCENT;
  m_aiShields[m_iGraphPos] =
      m_rcGraph.bottom - (iShields * iHeight + (iMax >> 1)) / iMax;
  m_aiDamage[m_iGraphPos] =
      m_rcGraph.bottom - (iDamage * iHeight + FULL_PERCENT / 2) / FULL_PERCENT;
  int iWidth = m_rcGraph.GetWidth();
  int iX = m_rcGraph.left;
  for (int i = m_iGraphPos - iWidth + 1; i <= m_iGraphPos; iX++, i++) {
    m_pcSurface->DrawPixel(iX, m_aiDamage[i], m_sGraph.m_dwPacked);
    m_pcSurface->DrawVLine(iX, m_aiDamage[i - 1],
                           m_aiDamage[i] - m_aiDamage[i - 1],
                           m_sGraph.m_dwPacked);
    m_pcSurface->DrawPixel(iX, m_aiShields[i], dwColor);
    m_pcSurface->DrawVLine(iX, m_aiShields[i - 1],
                           m_aiShields[i] - m_aiShields[i - 1], dwColor);
  }
  m_iGraphPos++;
  if (m_iGraphPos >= (int)m_aiShields.GetCount()) {
    // go on with the second half as the first
    m_iGraphPos = iWidth;
    memcpy(&m_aiShields[0u], &m_aiShields[iWidth], iWidth * sizeof(int));
    memcpy(&m_aiDamage[0u], &m_aiDamage[iWidth], iWidth * sizeof(int));
  }
}

// Draws the bar that shows how far the lock on the target is.
// FUNCTION: AOA_2_8_0 0x41C1B0
// ?DrawLock@CAoATgtWin@@QAEXXZ
void CAoATgtWin::DrawLock() {
  SRect rc = m_rcLock;
  rc.Inflate(LOCK_BORDER_WIDTH, LOCK_BORDER_HEIGHT);
  rc.right += LOCK_NUMBER_WIDTH;
  m_pcSurface->Fill(&rc, 0);
  m_pcSurface->DrawVLine(m_rcLock.left, m_rcLock.top, LOCK_BAR_HEIGHT,
                         m_cColors[ceLockEdge].m_dwPacked);
  DWORD dwColor = m_cColors[ceBtnUp].m_dwPacked;
  m_pcSurface->DrawVLine(m_rcLock.right, m_rcLock.top, LOCK_BAR_HEIGHT,
                         dwColor);
  int iX = m_rcLock.left + 1;
  m_pcSurface->DrawHLine(iX, m_rcLock.top, m_rcLock.GetRange() - 1, dwColor);
  m_pcSurface->DrawHLine(iX, m_rcLock.top + LOCK_BAR_HEIGHT - 1,
                         m_rcLock.GetRange() - 1, dwColor);
  m_pcSurface->DrawHLine(iX, m_rcLock.top + 1, m_rcLock.GetRange() - 1,
                         m_cColors[ceLockFill].m_dwPacked);
  m_pcSurface->DrawHLine(iX, m_rcLock.top + 2, m_rcLock.GetRange() - 1,
                         m_cColors[ceLockFill].m_dwPacked);
  int iPos = m_rcLock.GetRange() * m_iLockPercent / FULL_PERCENT + iX - 1;
  m_pcSurface->DrawPixel(iPos, m_rcLock.top, m_cColors[ceLockLine].m_dwPacked);
  m_pcSurface->DrawPixel(iPos, m_rcLock.top + LOCK_BAR_HEIGHT - 1,
                         m_cColors[ceLockLine].m_dwPacked);
  m_pcSurface->DrawVLine(iPos, m_rcLock.top + 1, LOCK_BAR_FILL,
                         m_cColors[ceLockMark].m_dwPacked);
  m_pcSurface->DrawHLine(iX, m_rcLock.top + 1, iPos - iX,
                         m_cColors[ceLockLine].m_dwPacked);
  m_pcSurface->DrawHLine(iX, m_rcLock.top + 2, iPos - iX,
                         m_cColors[ceLockLine].m_dwPacked);
}

// FUNCTION: AOA_2_8_0 0x41C3B0
// ?SetSize@CAoATgtWin@@UAE_NHH_N@Z
bool CAoATgtWin::SetSize(int iWidth, int iHeight, bool bForce) {
  CDxSurface* pcImage = GetImage();
  if (pcImage && pcImage->m_bAllocated) {
    iWidth = pcImage->GetSurfWidth();
    iHeight = pcImage->GetSurfHeight();
  }
  return CGfxWinBase::SetSize(iWidth, iHeight, bForce);
}

// Loads the two pictures, one with a hole for the 3D view, and sets where the
// parts of the window stand.
// FUNCTION: AOA_2_8_0 0x41C410
// ?SetGfxEngine@CAoATgtWin@@UAEXPAX@Z
void CAoATgtWin::SetGfxEngine(void* pcGfxEngine) {
  if (m_pcGfxEngine) return;
  CGfxWinBase::SetGfxEngine(pcGfxEngine);
  CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
  DWORD uSurfaceID = pcImageMgr->LoadPicture("tdisp1.tga", false, true, false);
  AOA_ASSERT(uSurfaceID);
  m_pcImgFlat = pcImageMgr->GetSurface(uSurfaceID, NULL);
  uSurfaceID = pcImageMgr->LoadPicture("tdisp2.tga", false, true, false);
#line 709
  AOA_ASSERT(uSurfaceID);
  m_pcImgView = pcImageMgr->GetSurface(uSurfaceID, NULL);
  SetSize(m_pcImgFlat->GetSurfWidth(), m_pcImgFlat->GetSurfHeight(), true);
  m_pcImgFlat->SetTransparencyColor(0u, 0u, 0);
  m_pcImgView->SetTransparencyColor(0u, 0u, 0);
  m_dwGround = m_pcImgFlat->PackColor(TARGETWIN_GROUND_COLOR);

  m_rcName.SetPos(NAME_POS);
  m_rcName.SetSize(NAME_SIZE);
  m_rcShape.SetPos(SHAPE_POS);
  m_rcShape.SetSize(SHAPE_SIZE);
  m_rcDisposition.SetPos(DISPOSITION_POS);
  m_rcDisposition.SetSize(DISPOSITION_SIZE);
  m_rcGraph.SetPos(GRAPH_POS);
  m_rcGraph.SetSize(GRAPH_SIZE);
  m_aiShields.SetSize(m_rcGraph.GetWidth() * 2);
  m_aiDamage.SetSize(m_rcGraph.GetWidth() * 2);
  m_rcSystem.SetPos(SYSTEM_POS);
  m_rcSystem.SetSize(SYSTEM_SIZE);
  m_rcUnusedPart.SetPos(UNUSED_POS);
  m_rcUnusedPart.SetSize(UNUSED_SIZE);
  m_rcTime.SetPos(TIME_POS);
  m_rcTime.SetSize(TIME_SIZE);
  m_rcClosing.SetPos(CLOSING_POS);
  m_rcClosing.SetSize(CLOSING_SIZE);
  m_rcSpeed.SetPos(SPEED_POS);
  m_rcSpeed.SetSize(SPEED_SIZE);
  m_rcDistance.SetPos(DISTANCE_POS);
  m_rcDistance.SetSize(DISTANCE_SIZE);
  m_rcView.SetPos(VIEW_POS);
  m_rcView.SetSize(VIEW_SIZE);
  m_rcECMShift.SetPos(ECMSHIFT_POS);
  m_rcECMShift.SetSize(ECMSHIFT_SIZE);
  m_rcBounty.SetPos(BOUNTY_POS);
  m_rcBounty.SetSize(BOUNTY_SIZE);

  m_cShapeList.SetRect(&m_rcShape);
  m_cShapeList.SetOpenRect(
      SRect(0, 0, m_rcShape.GetRange(), m_rcShape.GetHeight() - 1));
  m_cShapeList.AddItem(EMPTY_SHAPE_ITEM, m_rcShape.GetHeight(), NULL);
  for (unsigned int i = 1u; i < ceNumShapes; i++)
    m_cShapeList.AddItem(i, m_rcShape.GetHeight(), NULL);

  m_cBtns[TARGETBTN_LOCK].SetWinPos(LOCK_BTN_POS, true);
  m_cBtns[TARGETBTN_LOCK].SetSize(LOCK_BTN_SIZE, true);
  m_cBtns[TARGETBTN_LOCK].Show();
  m_rcLock.SetPos(LOCK_POS);
  m_rcLock.SetSize(LOCK_SIZE);
  SRect& rcLock = m_rcLock;
  SRect rc = rcLock;
  rc.left -= SLIDER_LEFT_SPACE;
  rc.top -= SLIDER_BORDER;
  rc.right += SLIDER_RIGHT_SPACE;
  rc.bottom += SLIDER_BORDER;
  rc.Offset(0, SLIDER_BORDER);
  GetLockSlider().SetMinThumb(TARGETWIN_THUMB_SMALLEST);
  GetLockSlider().SetRect(&rc);
  GetLockSlider().SetRange(1, FULL_PERCENT);
  GetLockSlider().SetPos(LOCK_PERCENT_START, false);
}

// FUNCTION: AOA_2_8_0 0x41CA40
// ?SetSurface@CAoATgtWin@@UAEXK@Z
void CAoATgtWin::SetSurface(unsigned long dwSurface) {
  CDxSurface* pcSurface = (CDxSurface*)dwSurface;
  CGfxWinBase::SetSurface(dwSurface);
  pcSurface->PackColor(&m_sText);
  pcSurface->PackColor(&m_sGrid);
  pcSurface->PackColor(&m_sUnusedGreen);
  pcSurface->PackColor(&m_sGraph);
  pcSurface->PackColor(&m_sFocusGround);
  pcSurface->PackColor(&m_sFocusText);
  unsigned int uCount = m_cColors.GetCount();
  for (unsigned int i = 0u; i < uCount; i++)
    pcSurface->PackColor(&m_cColors[i]);
}

// FUNCTION: AOA_2_8_0 0x41CDB0
// ?SetLockPercent@CAoATgtWin@@QAEXH@Z
void CAoATgtWin::SetLockPercent(int iPercent) {
  if (m_bCurrent) {
    int iMax = m_cLockSlider.m_iPos;
    if (iMax)
      g_iMissileLock =
          ((iPercent > iMax ? iMax : iPercent) * MISSILE_LOCK_MOST +
           (iMax >> 1)) /
          iMax;
  }
  if (m_iLockPercent != iPercent) {
    m_iLockPercent = iPercent;
    m_bLockDirty = true;
  }
}

// Shows a target, or none for NULL. It is called again and again for the same
// one and then takes over only what has changed.
// FUNCTION: AOA_2_8_0 0x41CE00
// ?SetTarget@CAoATgtWin@@QAEXPAVCGameShip@@_N@Z
void CAoATgtWin::SetTarget(CGameShip* pcTarget, bool bCurrent) {
  m_bViewDirty = false;
  // the target is gone: empty all fields
  if (m_pcTarget && !pcTarget) {
    m_cSystem.Empty();
    m_bLockDirty = true;
    m_bSystemDirty = true;
    m_bBracketDirty = true;
    m_bShapeDirty = true;
    m_bDispositionDirty = true;
    m_sTime.Empty();
    m_sDistance.Empty();
    m_sClosing.Empty();
    m_sSpeed.Empty();
    m_sECMShift.Empty();
    m_sBounty.Empty();
    m_iShape = 0;
    Invalidate();
  }
  if (!m_pcTarget && pcTarget) Invalidate();
  // another target: the graph of shields and damage starts anew
  if (m_pcTarget != pcTarget) {
    m_pcTarget = pcTarget;
    int i;
    int iCount = m_aiShields.GetCount();
    for (i = 0; i < iCount; i++) m_aiShields[i] = m_rcGraph.bottom;
    iCount = m_aiDamage.GetCount();
    for (i = 0; i < iCount; i++) m_aiDamage[i] = m_rcGraph.bottom;
    m_bNameDirty = true;
    m_iGraphPos = m_rcGraph.right - m_rcGraph.left + 1;
  }
  if (m_bCurrent != bCurrent) {
    m_bCurrent = bCurrent;
    m_bNameDirty = true;
  }
  if (bCurrent && m_bVisible) Focus();
  if (!m_pcTarget) return;

  UpdateView();
  // From here on each field is only marked as changed when its text differs.
  // The name of the chosen system, or else the type of the ship
  CStr cUnused;
  CGfxObj* pcGfxObj = m_pcTarget->GetGfxObj();
  if (!pcGfxObj) return;
  CShipSystem* pcSystem =
      g_pcWorld->GetTargets()->GetWindow(m_iWindow)->GetSystem();
  if (pcSystem) {
    if (!(m_cSystem == pcSystem->m_cName)) {
      m_cSystem = pcSystem->m_cName;
      m_bSystemDirty = true;
    }
  } else if (!(m_cSystem == *m_pcTarget->GetSceneObj()->GetTypeNamePtr())) {
    m_cSystem = *m_pcTarget->GetSceneObj()->GetTypeNamePtr();
    m_bSystemDirty = true;
  }
  if (m_iShape != m_pcTarget->m_iBlipType) {
    m_iShape = m_pcTarget->m_iBlipType;
    m_bShapeDirty = true;
  }
  if (m_pcTarget->m_iDisposition != m_iDisposition) {
    m_iDisposition = m_pcTarget->m_iDisposition;
    m_bNameDirty = true;
    m_bShapeDirty = true;
    m_bBracketDirty = true;
    m_bDispositionDirty = true;
  }

  CStr cText((unsigned int)OBJECT_NAME_LEN);
  // the time until the ships meet; "ins" means inside the target
  float fShown = pcGfxObj->m_fTimeToMeet;
  m_sTime.m_iX = m_rcTime.left + TIME_TEXT_LEFT;
  if (fShown < TGTWIN_MAX_SHOWN && fShown >= 0) {
    if (pcGfxObj->GetDist() < pcGfxObj->GetRadius()) {
      cText = "ins";
      m_sTime.MoveX(-INSIDE_TEXT_BACK);
    } else {
      if (fShown <= TGTWIN_EXACT_TIME)
        cText.Format("%.1f", fShown);
      else
        cText.Format("%d", (int)fShown);
      if (cText.GetLength() > TIME_TEXT_LONG && fShown > TGTWIN_EXACT_TIME)
        m_sTime.MoveX(-TIME_TEXT_LEFT);
    }
  } else
    cText = "---";
  if (!(m_sTime.m_cText == cText)) {
    m_sTime.m_cText = cText;
    m_sTime.SetDirty(true);
  }

  // how fast the distance shrinks, in m/s
  fShown = pcGfxObj->m_fClosing / UNITS_PER_METER_F;
  m_sClosing.m_iX = m_rcClosing.left + CLOSING_TEXT_LEFT;
  if (fShown < TGTWIN_MAX_SHOWN && fShown > -TGTWIN_MAX_SHOWN) {
    cText.Format("%d", (int)fShown);
    if (cText.GetLength() > CLOSING_TEXT_LONG)
      m_sClosing.MoveX(-CLOSING_TEXT_LEFT);
  } else {
    if (fShown > 0)
      cText = ">";
    else
      cText = "<";
  }
  if (!(m_sClosing.m_cText == cText)) {
    m_sClosing.m_cText = cText;
    m_sClosing.SetDirty(true);
  }

  m_sSpeed.m_iX = m_rcSpeed.left + TEXT_LEFT;
  fShown = pcGfxObj->m_fSpeed / UNITS_PER_METER_F;
  if (fShown < TGTWIN_MAX_SHOWN)
    cText.Format("%d", (int)fShown);
  else
    cText = "na";
  if (!(m_sSpeed.m_cText == cText)) {
    m_sSpeed.m_cText = cText;
    m_sSpeed.SetDirty(true);
  }

  // the distance to its surface, in m
  fShown = pcGfxObj->m_fEdgeDist;
  if (fShown <= MAX_DIST_SHOWN)
    cText.Format("%d", (int)fShown / UNITS_PER_METER);
  else
    cText = ">9999999";
  if (!(m_sDistance.m_cText == cText)) {
    m_sDistance.m_cText = cText;
    m_sDistance.SetDirty(true);
  }

  cText.Format("%3d", (signed char)m_pcTarget->m_fECMShift);
  if (!(m_sECMShift.m_cText == cText)) {
    m_sECMShift.m_cText = cText;
    m_sECMShift.SetDirty(true);
  }

  int iBounty = (int)m_pcTarget->m_fBounty;
  if (iBounty <= MAX_BOUNTY_SHOWN)
    cText.Format("%5d", iBounty);
  else
    cText = " > ";
  if (!(m_sBounty.m_cText == cText)) {
    m_sBounty.m_cText = cText;
    m_sBounty.SetDirty(true);
  }
}

// FUNCTION: AOA_2_8_0 0x41D680
// ?SetBracket@CAoATgtWin@@QAEXPAVCGfxTgtBracket@@@Z
void CAoATgtWin::SetBracket(CGfxTgtBracket* pcBracket) {
  if (pcBracket != m_pcBracket) {
    m_pcBracket = pcBracket;
    m_bBracketDirty = true;
  }
}

// FUNCTION: AOA_2_8_0 0x41D6A0
// ?Unfocus@CAoATgtWin@@UAEX_N@Z
void CAoATgtWin::Unfocus(bool bChildOnly) {
  m_bCurrent = false;
  CGfxWinBase::Unfocus(bChildOnly);
}

void CAoATgtWin::OnHover(unsigned long dwTag, SDropItem* pcItem) {}

void CAoATgtWin::OnLeave(unsigned long dwTag, SDropItem* pcItem) {}

// Another mark was chosen for the target; the choice is kept for a player.
// FUNCTION: AOA_2_8_0 0x41D6C0
// ?OnDown@CAoATgtWin@@UAEXKPAUSDropItem@@@Z
void CAoATgtWin::OnDown(unsigned long dwTag, SDropItem* pcItem) {
  if (pcItem->m_iIndex >= 1) {
    m_iShape = pcItem->m_dwData;
    if (m_pcTarget) {
      m_pcTarget->m_iBlipType = m_iShape;
      if (m_pcTarget->IsPlayer() && !g_pcWorld->m_bServer) {
        CPlayer* pcPlayer = (CPlayer*)m_pcTarget;
        if (pcPlayer->m_pcPlayer)
          g_cLoginInfo.StorePlayerBlipType(pcPlayer->m_pcPlayer->m_dwId,
                                           m_iShape);
      }
    }
    m_pcSurface->FillRGBA(&m_rcShape, SHAPE_GROUND_COLOR);
    g_cDispMgr.DrawMark(pcItem->m_dwData, m_pcTarget->m_iDisposition,
                        m_pcSurface,
                        (m_rcShape.GetWidth() >> 1) + m_rcShape.left,
                        (m_rcShape.GetHeight() >> 1) + m_rcShape.top);
  }
}

void CAoATgtWin::OnUp(unsigned long dwTag, SDropItem* pcItem) {}

// FUNCTION: AOA_2_8_0 0x41D790
// ?OnDrawHover@CAoATgtWin@@UAEXKPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CAoATgtWin::OnDrawHover(unsigned long dwTag, SDropItem* pcItem,
                             CGfxWinSurface* pcSurface) {
  if (m_pcTarget && pcItem->m_iIndex >= 1) {
    DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[m_pcTarget->m_iDisposition]
                        .m_asColors[DISPCOLOR_PLAIN]
                        .m_dwPacked;
    pcSurface->DrawVLine(pcItem->m_rc.left, pcItem->m_rc.top,
                         pcItem->m_rc.bottom - pcItem->m_rc.top + 1, dwColor);
    pcSurface->DrawVLine(pcItem->m_rc.right, pcItem->m_rc.top,
                         pcItem->m_rc.bottom - pcItem->m_rc.top + 1, dwColor);
    pcSurface->DrawPixel(pcItem->m_rc.left + 1, pcItem->m_rc.top, dwColor);
    pcSurface->DrawPixel(pcItem->m_rc.left + 1, pcItem->m_rc.bottom, dwColor);
    pcSurface->DrawPixel(pcItem->m_rc.right - 1, pcItem->m_rc.top, dwColor);
    pcSurface->DrawPixel(pcItem->m_rc.right - 1, pcItem->m_rc.bottom, dwColor);
    g_cDispMgr.DrawMark(pcItem->m_dwData, m_pcTarget->m_iDisposition, pcSurface,
                        (pcItem->m_rc.GetWidth() >> 1) + pcItem->m_rc.left,
                        (pcItem->m_rc.GetHeight() >> 1) + pcItem->m_rc.top);
  }
}

// FUNCTION: AOA_2_8_0 0x41D880
// ?OnDrawDown@CAoATgtWin@@UAEXKPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CAoATgtWin::OnDrawDown(unsigned long dwTag, SDropItem* pcItem,
                            CGfxWinSurface* pcSurface) {
  if (m_pcTarget && pcItem->m_iIndex >= 1) {
    pcSurface->Fill(&pcItem->m_rc, m_sGrid.m_dwPacked);
    g_cDispMgr.DrawMark(pcItem->m_dwData, m_pcTarget->m_iDisposition, pcSurface,
                        (pcItem->m_rc.GetWidth() >> 1) + pcItem->m_rc.left,
                        (pcItem->m_rc.GetHeight() >> 1) + pcItem->m_rc.top);
  }
}

// FUNCTION: AOA_2_8_0 0x41D900
// ?OnDrawUp@CAoATgtWin@@UAEXKPAUSDropItem@@PAVCGfxWinSurface@@@Z
void CAoATgtWin::OnDrawUp(unsigned long dwTag, SDropItem* pcItem,
                          CGfxWinSurface* pcSurface) {
  if (m_pcTarget && pcItem->m_iIndex >= 1) {
    pcSurface->FillRGBA(&pcItem->m_rc, SHAPE_GROUND_COLOR);
    if (!pcItem->m_dwData)
      pcSurface->DrawHLineRGBA(pcItem->m_rc.left, pcItem->m_rc.top,
                               pcItem->m_rc.GetWidth(), NO_SHAPE_COLOR);
    g_cDispMgr.DrawMark(pcItem->m_dwData, m_pcTarget->m_iDisposition, pcSurface,
                        (pcItem->m_rc.GetWidth() >> 1) + pcItem->m_rc.left,
                        (pcItem->m_rc.GetHeight() >> 1) + pcItem->m_rc.top);
  }
}

// FUNCTION: AOA_2_8_0 0x41D9A0
// ?OnPress@CAoATgtWin@@UAEXK@Z
void CAoATgtWin::OnPress(unsigned long dwTag) {
  if (dwTag == TARGETBTN_LOCK) {
    m_bLockDirty = true;
    m_cLockSlider.Show();
  }
}

// FUNCTION: AOA_2_8_0 0x41D9C0
// ?OnRelease@CAoATgtWin@@UAEXK@Z
void CAoATgtWin::OnRelease(unsigned long dwTag) {
  if (dwTag == TARGETBTN_LOCK) {
    m_bLockDirty = true;
    m_cLockSlider.Hide();
  }
}

void CAoATgtWin::OnChange(unsigned long dwTag, int iPos) {}

// FUNCTION: AOA_2_8_0 0x41D9E0
// ?OnDrawBtnDown@CAoATgtWin@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CAoATgtWin::OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                               SRect* prcClient) {
  if (dwTag == TARGETBTN_LOCK) {
    // an arrow head to the left
    int iY = ((prcClient->bottom - prcClient->top + 1) >> 1) + prcClient->top;
    int iX = prcClient->left + 1;
    DWORD dwColor = m_cColors[ceBtnFace].m_dwPacked;
    pcSurface->DrawHLine(iX + 2, iY - 3, 3, dwColor);
    pcSurface->DrawHLine(iX + 1, iY - 2, 2, dwColor);
    pcSurface->DrawHLine(iX, iY - 1, 2, dwColor);
    pcSurface->DrawPixel(iX, iY, dwColor);
    pcSurface->DrawHLine(iX, iY + 1, 2, dwColor);
    pcSurface->DrawHLine(iX + 1, iY + 2, 2, dwColor);
    pcSurface->DrawHLine(iX + 2, iY + 3, 3, dwColor);
    pcSurface->DrawVLine(iX + 5, iY - 2, 5, dwColor);
    dwColor = m_cColors[ceLockLine].m_dwPacked;
    pcSurface->DrawHLine(iX + 3, iY - 2, 2, dwColor);
    pcSurface->DrawHLine(iX + 2, iY - 1, 3, dwColor);
    pcSurface->DrawHLine(iX + 1, iY, 4, dwColor);
    pcSurface->DrawHLine(iX + 2, iY + 1, 3, dwColor);
    pcSurface->DrawHLine(iX + 3, iY + 2, 2, dwColor);
  } else if (dwTag == m_cLockSlider.m_cThumb.GetTag()) {
    int iX = ((prcClient->right - prcClient->left + 1) >> 1) + prcClient->left;
    DWORD dwColor = m_cColors[ceMark].m_dwPacked;
    pcSurface->DrawPixel(iX, prcClient->bottom - 7, dwColor);
    pcSurface->DrawHLine(iX - 1, prcClient->bottom - 6, 3, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x41DB90
// ?OnDrawBtnHover@CAoATgtWin@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CAoATgtWin::OnDrawBtnHover(unsigned long dwTag, CGfxWinSurface* pcSurface,
                                SRect* prcClient) {
  if (dwTag == TARGETBTN_LOCK) {
    int iY = ((prcClient->bottom - prcClient->top + 1) >> 1) + prcClient->top;
    int iX = prcClient->left + 1;
    DWORD dwColor = m_cColors[ceMark].m_dwPacked;
    pcSurface->DrawHLine(iX + 2, iY - 3, 3, dwColor);
    pcSurface->DrawHLine(iX + 1, iY - 2, 2, dwColor);
    pcSurface->DrawHLine(iX, iY - 1, 2, dwColor);
    pcSurface->DrawPixel(iX, iY, dwColor);
    pcSurface->DrawHLine(iX, iY + 1, 2, dwColor);
    pcSurface->DrawHLine(iX + 1, iY + 2, 2, dwColor);
    pcSurface->DrawHLine(iX + 2, iY + 3, 3, dwColor);
    pcSurface->DrawVLine(iX + 5, iY - 2, 5, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x41DC70
// ?OnDrawBtnUp@CAoATgtWin@@UAEXKPAVCGfxWinSurface@@PAUSRect@@@Z
void CAoATgtWin::OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient) {
  if (dwTag == TARGETBTN_LOCK) {
    int iY = ((prcClient->bottom - prcClient->top + 1) >> 1) + prcClient->top;
    int iX = prcClient->left + 1;
    DWORD dwColor = m_cColors[ceBtnFace].m_dwPacked;
    pcSurface->DrawHLine(iX + 2, iY - 3, 3, dwColor);
    pcSurface->DrawHLine(iX + 1, iY - 2, 2, dwColor);
    pcSurface->DrawHLine(iX, iY - 1, 2, dwColor);
    pcSurface->DrawPixel(iX, iY, dwColor);
    pcSurface->DrawHLine(iX, iY + 1, 2, dwColor);
    pcSurface->DrawHLine(iX + 1, iY + 2, 2, dwColor);
    pcSurface->DrawHLine(iX + 2, iY + 3, 3, dwColor);
    pcSurface->DrawVLine(iX + 5, iY - 2, 5, dwColor);
    dwColor = m_cColors[ceBtnUp].m_dwPacked;
    pcSurface->DrawHLine(iX + 3, iY - 2, 2, dwColor);
    pcSurface->DrawHLine(iX + 2, iY - 1, 3, dwColor);
    pcSurface->DrawHLine(iX + 1, iY, 4, dwColor);
    pcSurface->DrawHLine(iX + 2, iY + 1, 3, dwColor);
    pcSurface->DrawHLine(iX + 3, iY + 2, 2, dwColor);
  } else if (dwTag == m_cLockSlider.m_cThumb.GetTag()) {
    int iX = ((prcClient->right - prcClient->left + 1) >> 1) + prcClient->left;
    DWORD dwColor = m_cColors[ceMark].m_dwPacked;
    pcSurface->DrawPixel(iX, prcClient->bottom - 7, dwColor);
    pcSurface->DrawHLine(iX - 1, prcClient->bottom - 6, 3, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x41DE20
// ?GetViewRect@CAoATgtWin@@QAE?AUSRect@@XZ
SRect CAoATgtWin::GetViewRect() { return m_rcView; }

// Inline functions whose out-of-line copies ended up in this obj:
// FUNCTION: AOA_2_8_0 0x41DE50
// ??D@YA?AVCVector@@MABV0@@Z
// FUNCTION: AOA_2_8_0 0x41DE80
// ??ZCVector@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x41DEB0
// ?Set@SRect@@QAEXHHHH@Z
// FUNCTION: AOA_2_8_0 0x41DEF0
// ?PackColor@CDxSurface@@QAEKPAUSGfxPackedColor@@@Z
// FUNCTION: AOA_2_8_0 0x41DF90
// ?SetAxes@CMatrix@@QAEXABU_D3DVECTOR@@00PBU2@@Z
