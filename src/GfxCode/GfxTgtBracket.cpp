#line 2 "D:\\dv\\aoa\\src\\GfxCode\\GfxTgtBracket.cpp"
// The bracket drawn around a target ship (original:
// D:\dv\aoa\src\GfxCode\GfxTgtBracket.cpp).
// clang-format off: functions change places otherwise (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
// clang-format on
#include "GfxTgtBracket.hpp"
#include "AoAScene.h"
#include "GfxObj.hpp"

#define MIN_SHOWN_DIST 500  // meters, nearer ones have no text
#define KM_DIST 1200        // from there on kilometers are shown
#define TEXT_HEIGHT 20
// the name may be that much wider than the box on each side
#define BRACKET_TEXT_MARGIN 30
#define LOCKED_BRACKET_COLOR 0x00A2FABBu
// the box shrinks between these two distances
#define NEAR_BOX_DIST 500
#define FAR_BOX_DIST 8000
#define MAIN_COLOR 200u, 200u, 140u
#define ATTACK_SELF_COLOR 255u, 0u, 0u
#define ATTACK_OTHER_COLOR 200u, 7u, 200u
#define DEFAULT_MUZZLE_SPEED 4800.0f
#define DEFAULT_FAR_DIST 30000
#define MAX_SHOWN_TIME 9999.0f   // seconds until the ships meet
#define EXACT_TIME 9.0f          // up to there with one digit behind the point
#define SMALL_SCREEN_WIDTH 800u  // on larger ones the marks are a little larger
#define NEAR_BOX_MARGIN 10       // around a near ship, in pixels
#define FAR_BOX_MARGIN 5
#define SIDE_CUT 7  // half the height of a side's bracket
#define SIDE_MARGIN 3
#define SIDE_WIDTH 8
// the sides' height stays that far below the largest box
#define SIDE_TOP_MARGIN 15
#define SIDE_BEND 5  // a bracket is drawn by rows from its middle: thick up to
#define SIDE_THICK_ROWS 4  // this one, then a thin slanted end
#define SIDE_END_ROWS 3
// what the mark on top is wider than the sides are high
#define TOP_MARK_EXTRA 4
#define TOP_MARK_HEIGHT 5
#define ARROW_ROWS 3  // of an arrow head, at the bottom and over an attacker
#define ATTACK_MARK_TOP 4  // over the top mark
#define ATTACK_MARK_BOTTOM 2
#define ATTACK_MARK_EXTRA 4
#define LEAD_SIZE_SMALL 15
#define BRACKET_LEAD_SIZE 17
#define LEAD_CLIP_MARGIN 3
#define LEAD_DOT_SIZE 3
#define MAX_BOX_SHARE 8u  // of the screen's height
#define MIN_BOX_SHARE 32u
#define NAME_FONT_HEIGHT 8
#define VALUE_FONT_HEIGHT 7
#define TIME_TEXT_GAP 8  // from the right side to the time beside it

// FUNCTION: AOA_2_8_0 0x50B7B0
// ??0CGfxTgtBracket@@QAE@XZ
CGfxTgtBracket::CGfxTgtBracket() {
  m_pcGfx = NULL;
  m_pcTarget = NULL;
  m_pcSelf = NULL;
  m_cName = "---";
  SetMainColor(SGfxColor(MAIN_COLOR));
  SetTeamColor(&m_sMain.m_sColor);
  m_fMuzzleSpeed = DEFAULT_MUZZLE_SPEED;
  m_bNoUpdate = true;
  m_bUnusedA = false;
  m_iUnusedFarDist = 200000;
  m_iFarDist = DEFAULT_FAR_DIST;
  m_fUnusedFactor = 2.5f;
  m_iLeadState = 0;
  m_iMaxSize = 0;
  m_bSelected = false;
  m_bAttacker = false;
  m_bAttackerSelf = false;
  m_bUnusedB = true;
  m_bUnusedC = false;
  m_bUnusedD = true;
  m_sAttackSelf.m_sColor.SetRGB(ATTACK_SELF_COLOR);
  m_sAttackOther.m_sColor.SetRGB(ATTACK_OTHER_COLOR);
}

// FUNCTION: AOA_2_8_0 0x50B980
// ??1CGfxTgtBracket@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x50B960
// ??_GCGfxTgtBracket@@UAEPAXI@Z
CGfxTgtBracket::~CGfxTgtBracket() {}

// Works out where the box and the marks around the target go.
// FUNCTION: AOA_2_8_0 0x50B9F0
// ?Update@CGfxTgtBracket@@UAEXXZ
void CGfxTgtBracket::Update() {
#line 185
  if (m_bNoUpdate) AOA_ASSERT(false);
  m_ptCenter = m_pcTarget->m_sScreenPos;
  // the box is as large as the target when it is near, and of a fixed size when
  // it is far; in between it changes evenly
  float fSize = m_pcTarget->m_fRadius;
  fSize += fSize;
  int iNear =
      (int)(fSize * (m_pcGfx->m_uWidth / 2u) / (int)m_pcTarget->m_fDist) +
      NEAR_BOX_MARGIN;
  int iFar = GetMinSize() + FAR_BOX_MARGIN;
  int iDist = (int)m_pcTarget->m_fEdgeDist;
  if (iDist > m_iFarDist) m_bNear = false;
  if (iDist > FAR_BOX_DIST) iDist = FAR_BOX_DIST;
  int iSize = (iFar - iNear) * (iDist - NEAR_BOX_DIST) /
                  (FAR_BOX_DIST - NEAR_BOX_DIST) +
              iNear;
  if (iSize > m_iMaxSize) iSize = m_iMaxSize;
  if (iSize < GetMinSize()) iSize = GetMinSize();
  iSize |= 1;
  m_rcBox.SetSize(iSize, iSize);
  m_rcBox.SetPos(m_ptCenter.x - (iSize >> 1), m_ptCenter.y - (iSize >> 1));

  // the marks at the sides
  SRect& rcTarget = m_pcTarget->m_sScreen;
  m_iSideGap = rcTarget.GetWidth() - iSize - BRACKET_TEXT_MARGIN;
  if (m_iSideGap < 0)
    m_iSideGap = 0;
  else if (m_iSideGap > iSize)
    m_iSideGap = iSize;
  m_iSideGap >>= 1;
  int iHigh = m_iMaxSize - GetMinSize() - SIDE_TOP_MARGIN;
  int iLow = GetMinSize() - SIDE_CUT;
  m_iSideHeight = (iSize - 2) >> 1;
  if (m_iSideHeight > iHigh) m_iSideHeight = iHigh;
  if (m_iSideHeight < iLow) m_iSideHeight = iLow;
  m_iStep = iSize / (GetMinSize() >> 1);
  m_iTopWidth = (m_iSideHeight + TOP_MARK_EXTRA) | 1;

  // both of them with the box between
  int iWidth = m_rcBox.GetWidth() + m_iSideGap * 2 + 2;
  m_rcSides.SetWidth(iWidth);
  m_rcSides.SetHeight(m_iSideHeight);
  m_rcSides.SetPos(m_ptCenter.x - (iWidth >> 1),
                   m_ptCenter.y - (m_iSideHeight >> 1));

  // the mark at the top
  int iHalf = m_iTopWidth >> 1;
  m_rcTop.Set(m_ptCenter.x - iHalf, (m_rcBox.top + m_iStep),
              m_ptCenter.x + iHalf, (m_rcBox.top + m_iStep) + 2);

  // and the one at the bottom, a bit wider
  int iUp = m_iStep - 2;
  int iMore = 1;
  if (m_iTopWidth > GetMinSize()) iMore = 2;
  m_rcBottom.left = m_rcTop.left - iMore - 1;
  m_rcBottom.right = m_rcTop.right + iMore + 1;
  m_rcBottom.SetHeight((m_iStep >> 1) + 1);
  m_rcBottom.SetPos(m_rcBottom.left,
                    m_rcBox.bottom - m_rcBottom.GetHeight() - iUp);
}

// whether a rectangle lies in the clip rectangle
#define IS_INSIDE(rcClip, iLeft, iTop, iRight, iBottom)         \
  ((iLeft) >= 0 && (iRight) <= (rcClip).right && (iTop) >= 0 && \
   (iBottom) <= (rcClip).bottom)

// Draws the round brackets left and right of the target.
// FUNCTION: AOA_2_8_0 0x50BD10
// ?DrawSides@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawSides(CDxSurface* pcSurface) {
  const SRect& rcClip = m_pcGfx->m_rcClip;
  SRect rc = m_rcSides;
  int i = rc.GetHeight() / 2 -
          SIDE_CUT;  // what is cut off, later the line of a bracket
  rc.top += i;
  rc.bottom -= i;
  rc.left -= SIDE_MARGIN;
  rc.right += SIDE_MARGIN;
  if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom)) {
    DWORD wColor = m_sTeam.m_dwPacked;

    // a "(" with its middle at pt
    POINT pt;
    pt.x = rc.left;
    pt.y = m_ptCenter.y;
    for (i = SIDE_BEND; i < SIDE_BEND + SIDE_END_ROWS; i++)
      pcSurface->DrawHLine(pt.x + i, pt.y - i, 2, wColor);
    int x2 = pt.x + SIDE_BEND;
    pcSurface->DrawPixel(x2 - 1, pt.y - SIDE_THICK_ROWS, wColor);
    for (i = 0; i < SIDE_THICK_ROWS; i++)
      pcSurface->DrawHLine(pt.x + i, pt.y - i, SIDE_BEND - i, wColor);
    for (i = 1; i < SIDE_THICK_ROWS; i++)
      pcSurface->DrawHLine(pt.x + i, pt.y + i, SIDE_BEND - i, wColor);
    pcSurface->DrawPixel(x2 - 1, pt.y + SIDE_THICK_ROWS, wColor);
    for (i = SIDE_BEND; i < SIDE_BEND + SIDE_END_ROWS; i++)
      pcSurface->DrawHLine(pt.x + i, pt.y + i, 2, wColor);

    // a ")" with its inner column at pt.x
    pt.x = rc.right - SIDE_THICK_ROWS;
    pt.y = m_ptCenter.y;
    for (i = 0; i < SIDE_END_ROWS; i++)
      pcSurface->DrawHLine(pt.x - 1 - i, pt.y - SIDE_BEND - i, -2, wColor);
    pcSurface->DrawPixel(pt.x, pt.y - SIDE_THICK_ROWS, wColor);
    for (i = 0; i < SIDE_THICK_ROWS; i++)
      pcSurface->DrawHLine(pt.x, pt.y - i, SIDE_BEND - i, wColor);
    for (i = 1; i < SIDE_THICK_ROWS; i++)
      pcSurface->DrawHLine(pt.x, pt.y + i, SIDE_BEND - i, wColor);
    int iBendY = pt.y + SIDE_BEND;
    pcSurface->DrawPixel(pt.x, iBendY - 1, wColor);
    int iRowY = iBendY;
    int iRowX = pt.x - 1;
    for (int j = 0; j < SIDE_END_ROWS; j++) {
      pcSurface->DrawHLine(iRowX, iRowY, -2, wColor);
      iRowY++;
      iRowX--;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x50BFC0
// ?DrawTopMark@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawTopMark(CDxSurface* pcSurface) {
  SRect rc;
  rc.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right,
         m_rcTop.top + TOP_MARK_HEIGHT);
  const SRect& rcClip = m_pcGfx->m_rcClip;
  if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom)) {
    pcSurface->DrawVLine(m_ptCenter.x, rc.top + 1, 3, m_sDark.m_dwPacked);
    DWORD dwColor = m_sTeam.m_dwPacked;
    pcSurface->DrawPixel(m_ptCenter.x, rc.top + 1, dwColor);
    pcSurface->DrawHLine(m_ptCenter.x - 1, rc.top + 2, 3, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x50C050
// ?DrawTop@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawTop(CDxSurface* pcSurface) {
  SRect rcAll;
  rcAll.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right, m_rcBottom.bottom);
  const SRect& rcClip = m_pcGfx->m_rcClip;
  if (IS_INSIDE(rcClip, rcAll.left, rcAll.top, rcAll.right, rcAll.bottom)) {
    DWORD dwColor = m_sDark.m_dwPacked;
    SRect rc;
    rc = m_rcTop;
    pcSurface->DrawHLine(rc.left, rc.top, m_iTopWidth, dwColor);
    pcSurface->DrawPixel(rc.left - 1, rc.top + 1, dwColor);
    pcSurface->DrawPixel(rc.right + 1, rc.top + 1, dwColor);
    if (m_iTopWidth > m_iMinSize) {
      pcSurface->DrawPixel(rc.left - 2, rc.top + 2, dwColor);
      pcSurface->DrawPixel(rc.right + 2, rc.top + 2, dwColor);
    }
    dwColor = m_sMain.m_dwPacked;
    pcSurface->DrawPixel(m_ptCenter.x, rc.top + 1, dwColor);
    pcSurface->DrawHLine(m_ptCenter.x - 1, rc.top + 2, 3, dwColor);
  }
}

// Writes the target's name, how far away it is and when they meet.
// FUNCTION: AOA_2_8_0 0x50C160
// ?DrawTexts@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawTexts(CDxSurface* pcSurface) {
  HDC hDC = pcSurface->GetDC();
  SetBkColor(hDC, 0u);
  CGdiText cText;
  cText.m_hDC = hDC;
  cText.SetFont(&m_acFont[0]);
  cText.SetColor(m_sTeam.m_sColor.GetRef());
  // the name below the box
  RECT rc;
  rc.left = m_rcBox.left - BRACKET_TEXT_MARGIN;
  rc.right = m_rcBox.right + (BRACKET_TEXT_MARGIN + 1);
  rc.top = m_rcBox.bottom;
  rc.bottom = m_rcBox.bottom + TEXT_HEIGHT;
  DrawText(hDC, m_cName.Str(), m_cName.GetLength(), &rc,
           DT_NOCLIP | DT_SINGLELINE | DT_CENTER);

  // how far away it is above the box, in meters or kilometers
  cText.SetFont(&m_acFont[1]);
  rc.bottom = m_rcBox.top;
  rc.top = m_rcBox.top - TEXT_HEIGHT;
  CStr cValue(NAME_LEN);
  int iDist = (int)(m_pcTarget->m_fEdgeDist / UNITS_PER_METER_F);
  if (iDist > MIN_SHOWN_DIST) {
    if (iDist < KM_DIST)
      cValue.Format("%d", iDist);
    else
      cValue.Format("%.1fk", m_pcTarget->m_fEdgeDist * KM_PER_UNIT);
    DrawText(hDC, cValue, cValue.GetLength(), &rc,
             DT_NOCLIP | DT_SINGLELINE | DT_BOTTOM | DT_CENTER);
  }

  // the seconds until they meet, right of the box
  rc.top = m_rcSides.top;
  rc.bottom = m_rcSides.bottom + 1;
  rc.left = m_rcSides.right + TIME_TEXT_GAP;
  rc.right = m_rcSides.right + (BRACKET_TEXT_MARGIN + 1);
  float fTime = m_pcTarget->m_fTimeToMeet;
  if (fTime < MAX_SHOWN_TIME && fTime >= 0.0f) {
    if (m_pcTarget->m_fRadius > m_pcTarget->m_fDist)
      cValue = "ins";
    else if (fTime <= EXACT_TIME)
      cValue.Format("%.1f", fTime);
    else
      cValue.Format("%d", (int)fTime);
  } else
    cValue = ">";
  DrawText(hDC, cValue, cValue.GetLength(), &rc,
           DT_NOCLIP | DT_SINGLELINE | DT_VCENTER);
  pcSurface->ReleaseDC(hDC);
}

// Marks where to aim to hit the target.
// FUNCTION: AOA_2_8_0 0x50C570
// ?DrawLead@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawLead(CDxSurface* pcSurface) {
  int iSize = LEAD_SIZE_SMALL;
  if (m_pcGfx->m_uWidth > SMALL_SCREEN_WIDTH) iSize = BRACKET_LEAD_SIZE;
  SRect rc(0, 0, iSize - 1, iSize - 1);
  rc.SetPos(m_ptLead.x, m_ptLead.y);
  iSize >>= 1;
  rc.Offset(-iSize, -iSize);
  DWORD dwDark = m_sDark.m_dwPacked;
  DWORD dwColor = m_sMain.m_dwPacked;
  if (m_iLeadState >= 0) dwColor = dwDark;
  // only when it is on the screen as a whole
  if (rc.left >= LEAD_CLIP_MARGIN &&
      rc.right <= m_pcGfx->m_rcClip.right - LEAD_CLIP_MARGIN &&
      rc.top >= LEAD_CLIP_MARGIN &&
      rc.bottom <= m_pcGfx->m_rcClip.bottom - LEAD_CLIP_MARGIN) {
    // a line to the ship that it belongs to
    if (m_ptCenter.x >= m_pcGfx->m_rcClip.left &&
        m_ptCenter.x <= m_pcGfx->m_rcClip.right &&
        m_ptCenter.y >= m_pcGfx->m_rcClip.top &&
        m_ptCenter.y <= m_pcGfx->m_rcClip.bottom)
      pcSurface->DrawLine(m_ptLead.x, m_ptLead.y, m_ptCenter.x, m_ptCenter.y,
                          dwDark);
    // a square standing on its corner, with a dot in the middle
    pcSurface->DrawLine(rc.left, m_ptLead.y - 1, m_ptLead.x - 1, rc.top,
                        dwColor);
    pcSurface->DrawLine(rc.left, m_ptLead.y + 1, m_ptLead.x - 1, rc.bottom,
                        dwColor);
    pcSurface->DrawLine(rc.right, m_ptLead.y - 1, m_ptLead.x + 1, rc.top,
                        dwColor);
    pcSurface->DrawLine(rc.right, m_ptLead.y + 1, m_ptLead.x + 1, rc.bottom,
                        dwColor);
    pcSurface->DrawPixel(m_ptLead.x, m_ptLead.y, dwColor);

    // the corners left and right
    pcSurface->DrawHLine(m_ptLead.x + 4, m_ptLead.y, 2, dwColor);
    pcSurface->DrawPixel(m_ptLead.x + 3, m_ptLead.y - 1, dwColor);
    pcSurface->DrawPixel(m_ptLead.x + 2, m_ptLead.y - 2, dwColor);
    pcSurface->DrawPixel(m_ptLead.x + 3, m_ptLead.y + 1, dwColor);
    pcSurface->DrawPixel(m_ptLead.x + 2, m_ptLead.y + 2, dwColor);
    pcSurface->DrawHLine(m_ptLead.x - 4, m_ptLead.y, -2, dwColor);
    pcSurface->DrawPixel(m_ptLead.x - 3, m_ptLead.y - 1, dwColor);
    pcSurface->DrawPixel(m_ptLead.x - 2, m_ptLead.y - 2, dwColor);
    pcSurface->DrawPixel(m_ptLead.x - 3, m_ptLead.y + 1, dwColor);
    pcSurface->DrawPixel(m_ptLead.x - 2, m_ptLead.y + 2, dwColor);

    iSize >>= 1;
    int x = rc.left + iSize;
    pcSurface->DrawPixel(x, m_ptLead.y - iSize, dwColor);
    pcSurface->DrawPixel(x, m_ptLead.y + iSize, dwColor);
    int x2 = rc.right - iSize;
    pcSurface->DrawPixel(x2, m_ptLead.y - iSize, dwColor);
    pcSurface->DrawPixel(x2, m_ptLead.y + iSize, dwColor);

    // the sides in the color of the team
    dwColor = m_sTeam.m_dwPacked;
    pcSurface->DrawHLine(x - 1, m_ptLead.y - iSize + 1, 2, dwColor);
    pcSurface->DrawVLine(x + 1, m_ptLead.y - iSize - 1, 2, dwColor);
    pcSurface->DrawHLine(x - 1, m_ptLead.y + iSize - 1, 2, dwColor);
    pcSurface->DrawVLine(x + 1, m_ptLead.y + iSize, 2, dwColor);
    pcSurface->DrawHLine(x2, m_ptLead.y - iSize + 1, 2, dwColor);
    pcSurface->DrawVLine(x2 - 1, m_ptLead.y - iSize - 1, 2, dwColor);
    pcSurface->DrawHLine(x2, m_ptLead.y + iSize - 1, 2, dwColor);
    pcSurface->DrawVLine(x2 - 1, m_ptLead.y + iSize, 2, dwColor);

    // the middle when it attacks the player
    if (m_bAttacker && m_bAttackerSelf) {
      dwColor = m_sAttackSelf.m_dwPacked;
      pcSurface->DrawHLine(m_ptLead.x - 1, m_ptLead.y, LEAD_DOT_SIZE, dwColor);
      pcSurface->DrawHLine(m_ptLead.x - 1, m_ptLead.y - 1, LEAD_DOT_SIZE,
                           dwColor);
      pcSurface->DrawHLine(m_ptLead.x - 1, m_ptLead.y + 1, LEAD_DOT_SIZE,
                           dwColor);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x50C9F0
// ?DrawArrows@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawArrows(CDxSurface* pcSurface) {
  const SRect& rcClip = m_pcGfx->m_rcClip;
  const SRect& rcBox = m_rcBox;
  if (IS_INSIDE(rcClip, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom)) {
    DWORD dwDark = m_sDark.m_dwPacked;
    DWORD dwColor = m_sTeam.m_dwPacked;
    pcSurface->DrawHLine(rcBox.left, m_ptCenter.y, m_iStep + 1, dwDark);
    int x = rcBox.left + m_iStep + 1;
    pcSurface->DrawPixel(x++, m_ptCenter.y, dwColor);
    pcSurface->DrawPixel(x, m_ptCenter.y - 1, dwColor);
    pcSurface->DrawPixel(x, m_ptCenter.y + 1, dwColor);
    pcSurface->DrawPixel(x, m_ptCenter.y, dwColor);
    int iEnd = (m_iStep >> 2) + 4;
    int i;
    for (i = 1; i < iEnd; i++) {
      int iX = x + i;
      pcSurface->DrawVLine(iX, m_ptCenter.y - i, i * 2 + 1, dwColor);
      pcSurface->DrawPixel(iX, m_ptCenter.y - i - 1, dwDark);
      pcSurface->DrawPixel(iX, m_ptCenter.y + i + 1, dwDark);
    }
    int x2 = x + iEnd;
    pcSurface->DrawVLine(x2, m_ptCenter.y - iEnd + 2, iEnd * 2 - 3, dwColor);
    for (i = iEnd; i < ((m_iStep + 2) >> 2) + iEnd; i++) {
      pcSurface->DrawVLine(x + i, m_ptCenter.y - i, 2, dwColor);
      pcSurface->DrawVLine(x + i, m_ptCenter.y + i, -2, dwColor);
      pcSurface->DrawVLine(x + i + 1, m_ptCenter.y - i, 2, dwColor);
      pcSurface->DrawVLine(x + i + 1, m_ptCenter.y + i, -2, dwColor);
    }
  }
}

// a slanted line, right or left and down or up
static inline void DrawSlant(CDxSurface* pcSurface, int x, int y, int iAcross,
                             int iDown, DWORD dwColor) {
  (pcSurface->*pcSurface->m_pfnLine)(x, y, x + iAcross, y + iDown, dwColor);
}
// FUNCTION: AOA_2_8_0 0x50CC50
// ?DrawLock@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawLock(CDxSurface* pcSurface) {
  CAOAGfx* pcGfx = m_pcGfx;
  SRect rc = m_rcBox;
  int iCut = (m_rcBox.GetHeight() - m_iSideHeight) >> 1;
  rc.left += iCut;
  rc.right -= iCut;
  rc.top += iCut;
  rc.bottom -= iCut;
  if (rc.left >= 0 && rc.right <= pcGfx->m_rcClip.right && rc.top >= 0 &&
      rc.bottom <= pcGfx->m_rcClip.bottom) {
    WORD dwColor = pcSurface->PackColor(LOCKED_BRACKET_COLOR);
    int iLen = 2;
    if (pcGfx->m_uWidth <= SMALL_SCREEN_WIDTH) iLen = 1;
    int iLeft = rc.left + 1;
    DrawSlant(pcSurface, iLeft, rc.top + 1, iLen, iLen, dwColor);
    DrawSlant(pcSurface, rc.left + 1, rc.top, iLen, iLen, dwColor);
    DrawSlant(pcSurface, rc.left, rc.top + 1, iLen, iLen, dwColor);
    DrawSlant(pcSurface, rc.left + 1, rc.bottom - 1, iLen, -iLen, dwColor);
    DrawSlant(pcSurface, rc.left + 1, rc.bottom, iLen, -iLen, dwColor);
    DrawSlant(pcSurface, rc.left, rc.bottom - 1, iLen, -iLen, dwColor);
    DrawSlant(pcSurface, rc.right - 1, rc.top + 1, -iLen, iLen, dwColor);
    DrawSlant(pcSurface, rc.right - 1, rc.top, -iLen, iLen, dwColor);
    DrawSlant(pcSurface, rc.right, rc.top + 1, -iLen, iLen, dwColor);
    DrawSlant(pcSurface, rc.right - 1, rc.bottom - 1, -iLen, -iLen, dwColor);
    DrawSlant(pcSurface, rc.right - 1, rc.bottom, -iLen, -iLen, dwColor);
    DrawSlant(pcSurface, rc.right, rc.bottom - 1, -iLen, -iLen, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x50CEE0
// ?DrawCorners@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawCorners(CDxSurface* pcSurface) {
  const SRect& rcClip = m_pcGfx->m_rcClip;
  const SRect& rcBox = m_rcBox;
  if (IS_INSIDE(rcClip, rcBox.left, rcBox.top, rcBox.right, rcBox.bottom)) {
    DWORD dwColor = m_sMain.m_dwPacked;
    int iLen = m_iStep + 1;
    int iHalf = rcBox.GetWidth() >> 1;
    pcSurface->DrawLine(rcBox.left, rcBox.top + iHalf,
                        rcBox.left - iLen + iHalf, rcBox.top + iLen, dwColor);
    pcSurface->DrawLine(rcBox.right, rcBox.top + iHalf,
                        rcBox.right - iHalf + iLen, rcBox.top + iLen, dwColor);
    iLen--;
    pcSurface->DrawLine(rcBox.right, rcBox.bottom - iHalf,
                        rcBox.right - iHalf + iLen, rcBox.bottom - iLen,
                        dwColor);
    pcSurface->DrawLine(rcBox.left, rcBox.bottom - iHalf,
                        rcBox.left - iLen + iHalf, rcBox.bottom - iLen,
                        dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x50CFD0
// ?DrawBottom@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawBottom(CDxSurface* pcSurface) {
  SRect rc;
  rc.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right, m_rcBottom.bottom);
  const SRect& rcClip = m_pcGfx->m_rcClip;
  if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom)) {
    DWORD dwColor = m_sTeam.m_dwPacked;
    int y = rc.bottom - ARROW_ROWS;
    pcSurface->DrawPixel(m_ptCenter.x, y, dwColor);
    int i;
    for (i = 1; i < ARROW_ROWS; i++)
      pcSurface->DrawHLine(m_ptCenter.x - i, y - i, i * 2 + 1, dwColor);
    for (i = ARROW_ROWS; i < m_iStep + ARROW_ROWS; i++) {
      pcSurface->DrawPixel(m_ptCenter.x - i, y - i, dwColor);
      pcSurface->DrawPixel(m_ptCenter.x + i, y - i, dwColor);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x50D0E0
// ?DrawAttacker@CGfxTgtBracket@@UAEXPAVCDxSurface@@@Z
void CGfxTgtBracket::DrawAttacker(CDxSurface* pcSurface) {
  const SRect& rcClip = m_pcGfx->m_rcClip;
  SRect rc;
  rc.Set(m_rcTop.left, m_rcTop.top - ATTACK_MARK_TOP, m_rcTop.right,
         m_rcTop.top - ATTACK_MARK_BOTTOM);
  if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom)) {
    DWORD dwColor;
    if (m_bAttackerSelf == true)
      dwColor = m_sAttackSelf.m_dwPacked;
    else
      dwColor = m_sAttackOther.m_dwPacked;
    int iWidth = ((rc.GetWidth() | 2) >> 1) + ATTACK_MARK_EXTRA;
    int iHalf = iWidth >> 1;
    int x = m_ptCenter.x;
    for (int i = 0; i < ARROW_ROWS; i++)
      pcSurface->DrawHLine(i - iHalf + x, rc.bottom - i, iWidth - (i << 1) - 1,
                           dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x50D180
// ?SetGfx@CGfxTgtBracket@@QAEXPAVCAOAGfx@@@Z
void CGfxTgtBracket::SetGfx(CAOAGfx* pcGfx) {
#line 682
  AOA_ASSERT(pcGfx);
  m_pcGfx = pcGfx;
  AOA_ASSERT(pcGfx->IsActive());
  m_iMaxSize = pcGfx->GetHeight() / MAX_BOX_SHARE;
  m_iMinSize = pcGfx->GetHeight() / MIN_BOX_SHARE;
  m_acFont[0].Create("Tahoma", NAME_FONT_HEIGHT, 0);
  m_acFont[0].m_iSpacing = 1;
  m_acFont[1].Create("Small Fonts", VALUE_FONT_HEIGHT, 0);
  m_acFont[1].m_iSpacing = 1;
  m_acFont[1].ClearColor();
#if AOA_VERSION < AOA_2_9_2
  for (int i = 0; i < 2; i++) m_acFont[i].SetSurface(&m_pcGfx->m_cPrimary);
#endif
  CDxSurface* pcSurface = &m_pcGfx->m_cPrimary;
  pcSurface->PackColor(&m_sAttackSelf);
  pcSurface->PackColor(&m_sAttackOther);
  pcSurface->PackColor(&m_sTeam);
  pcSurface->PackColor(&m_sMain);
  pcSurface->PackColor(&m_sDark);
}

// FUNCTION: AOA_2_8_0 0x50D540
// ?SetSelf@CGfxTgtBracket@@QAEXPAVCGfxObj@@@Z
void CGfxTgtBracket::SetSelf(CGfxObj* pcSelf) {
  if (m_pcSelf != pcSelf) m_pcSelf = pcSelf;
}

// FUNCTION: AOA_2_8_0 0x50D560
// ?SetTarget@CGfxTgtBracket@@QAEXPAVCGfxObj@@@Z
void CGfxTgtBracket::SetTarget(CGfxObj* pcTarget) {
  if (pcTarget != m_pcTarget) m_pcTarget = pcTarget;
}

// FUNCTION: AOA_2_8_0 0x50D580
// ?SetName@CGfxTgtBracket@@QAEXPBD@Z
void CGfxTgtBracket::SetName(const char* pcName) {
  if (!(m_cName == pcName) && pcName) m_cName = pcName;
}

// FUNCTION: AOA_2_8_0 0x50D5F0
// ?SetTeamColor@CGfxTgtBracket@@QAEXPBUSGfxColor@@@Z
void CGfxTgtBracket::SetTeamColor(const SGfxColor* psColor) {
  m_sTeam = SGfxPackedColor(*psColor);
  if (m_pcGfx && m_pcGfx->IsActive()) m_pcGfx->m_cPrimary.PackColor(&m_sTeam);
}

// FUNCTION: AOA_2_8_0 0x50D6C0
// ?DrawSample@CGfxTgtBracket@@UAEXPAVCDxSurface@@PAUSRect@@@Z
void CGfxTgtBracket::DrawSample(CDxSurface* pcSurface, SRect* prcArea) {
  SRect rc = *prcArea;
  DWORD dwColor = m_sTeam.m_dwPacked;
  POINT pt;
  pt.x = rc.left + ((prcArea->right - prcArea->left - SIDE_WIDTH) >> 1);
  pt.y = prcArea->top + (prcArea->GetHeight() >> 1);
  int i;
  for (i = SIDE_BEND; i < SIDE_BEND + SIDE_END_ROWS; i++)
    pcSurface->DrawHLine(pt.x + i, pt.y - i, 2, dwColor);
  int x2 = pt.x + SIDE_BEND;
  pcSurface->DrawPixel(x2 - 1, pt.y - SIDE_THICK_ROWS, dwColor);
  for (i = 0; i < SIDE_THICK_ROWS; i++)
    pcSurface->DrawHLine(pt.x + i, pt.y - i, SIDE_BEND - i, dwColor);
  for (i = 1; i < SIDE_THICK_ROWS; i++)
    pcSurface->DrawHLine(pt.x + i, pt.y + i, SIDE_BEND - i, dwColor);
  pcSurface->DrawPixel(x2 - 1, pt.y + SIDE_THICK_ROWS, dwColor);
  for (i = SIDE_BEND; i < SIDE_BEND + SIDE_END_ROWS; i++)
    pcSurface->DrawHLine(pt.x + i, pt.y + i, 2, dwColor);
}

void CGfxTgtBracket::DrawUnused(CDxSurface* pcSurface) {}

// here and not in the header, where one more name turns functions of other
// files
#if AOA_VERSION >= AOA_2_9_2
typedef char CGfxTgtBracketSizeCheck[sizeof(CGfxTgtBracket) == 0x940u ? 1 : -1];
#else
typedef char CGfxTgtBracketSizeCheck[sizeof(CGfxTgtBracket) == 0x948u ? 1 : -1];
#endif
