// The other shapes a target bracket can have. The original file isn't known.

// the headers below need these first
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAScene.h"
#include "TgtBracketKinds.hpp"

// pixels of the mark at the place to aim at, with a screen wider than 800
#define LEAD_SIZE 15
#define LEAD_SIZE_WIDE 17
#define NARROW_SCREEN 800u
#define LEAD_CLIP_MARGIN 3  // nearer to the edge it is drawn clipped

// The brackets are drawn pixel by pixel: the small plain numbers below are the
// places and lengths of the strokes, from an edge or the middle of the bracket.
#define SIDES_INSET 2  // the sides end so far from the corners
#define HOOK_REACH 4   // the hooks at a side's ends go beyond it
#define HOOK_LEN (HOOK_REACH + 1)
#define SAMPLE_INSET 6  // of the picture in the options
#define ARROW_OUTSET 3  // the arrows stand outside of the sides
#define ARROW_INSET 3
#define ARROW_LEAST_LEN 4   // of an arrow's slanted edge
#define BOTTOM_RISE 3       // of the brackets at the bottom
#define ATTACK_MARK_SIZE 3  // a square on the lead mark: the target attacks us

// whether a rectangle lies in the clip rectangle
#define IS_INSIDE(rcClip, iLeft, iTop, iRight, iBottom)         \
  ((iLeft) >= 0 && (iRight) <= (rcClip).right && (iTop) >= 0 && \
   (iBottom) <= (rcClip).bottom)

// Draws the brackets left and right of the target, if they are on the screen.
// FUNCTION: AOA_2_8_0 0x45FF60
// ?DrawSides@CTgtBracketSquare@@UAEXPAVCDxSurface@@@Z
void CTgtBracketSquare::DrawSides(CDxSurface* pcSurface) {
  const SRect& rcClip = m_pcGfx->m_rcClip;
  const SRect& rcSides = m_rcSides;
  DWORD dwColor = m_sTeam.m_dwPacked;
  if (IS_INSIDE(rcClip, rcSides.left, rcSides.top, rcSides.right,
                rcSides.bottom)) {
    SRect rc = rcSides;
    rc.top += SIDES_INSET;
    rc.bottom -= SIDES_INSET;
    pcSurface->DrawVLine(rc.left, rc.top, rc.GetHeight(), dwColor);
    int yT = rc.top - HOOK_REACH;
    pcSurface->DrawVLine(rc.left + 1, yT, HOOK_LEN, dwColor);
    pcSurface->DrawVLine(rc.left + 1, rc.bottom, HOOK_LEN, dwColor);
    pcSurface->DrawHLine(rc.left + 2, yT, 3, dwColor);
    pcSurface->DrawHLine(rc.left + 2, yT + 2, 3, dwColor);
    pcSurface->DrawHLine(rc.left + 3, yT + 1, 2, dwColor);
    int yB = rc.bottom + HOOK_REACH;
    pcSurface->DrawHLine(rc.left + 2, yB, 3, dwColor);
    pcSurface->DrawHLine(rc.left + 2, yB - 2, 3, dwColor);
    pcSurface->DrawHLine(rc.left + 3, yB - 1, 2, dwColor);
    pcSurface->DrawVLine(rc.right, rc.top, rc.GetHeight(), dwColor);
    pcSurface->DrawVLine(rc.right - 1, yT, HOOK_LEN, dwColor);
    pcSurface->DrawVLine(rc.right - 1, rc.bottom, HOOK_LEN, dwColor);
    pcSurface->DrawHLine(rc.right - 2, yT, -3, dwColor);
    pcSurface->DrawHLine(rc.right - 2, yT + 2, -3, dwColor);
    pcSurface->DrawHLine(rc.right - 3, yT + 1, -2, dwColor);
    pcSurface->DrawHLine(rc.right - 2, yB, -3, dwColor);
    pcSurface->DrawHLine(rc.right - 2, yB - 2, -3, dwColor);
    pcSurface->DrawHLine(rc.right - 3, yB - 1, -2, dwColor);
  }
}

// Draws the mark for where to aim, with a line to the target.
// FUNCTION: AOA_2_8_0 0x460160
// ?DrawLead@CTgtBracketSquare@@UAEXPAVCDxSurface@@@Z
void CTgtBracketSquare::DrawLead(CDxSurface* pcSurface) {
  int iSize = LEAD_SIZE;
  if (m_pcGfx->m_uWidth > NARROW_SCREEN) iSize = LEAD_SIZE_WIDE;
  SRect rc(0, 0, iSize - 1, iSize + 1);
  int xL = m_ptLead.x;
  int yL = m_ptLead.y;
  rc.Offset(xL, yL);
  iSize >>= 1;
  rc.Offset(-iSize, -1 - iSize);
  if (rc.left >= LEAD_CLIP_MARGIN &&
      rc.right <= m_pcGfx->m_rcClip.right - LEAD_CLIP_MARGIN &&
      rc.top >= LEAD_CLIP_MARGIN &&
      rc.bottom <= m_pcGfx->m_rcClip.bottom - LEAD_CLIP_MARGIN) {
    DWORD dwColor = m_sMain.m_dwPacked;
    DWORD dwDark = m_sDark.m_dwPacked;
    DWORD dwTeam = m_sTeam.m_dwPacked;
    if (m_iLeadState >= 0) dwColor = dwDark;
    POINT ptCenter = m_ptCenter;
    if (ptCenter.x >= m_pcGfx->m_rcClip.left &&
        ptCenter.x <= m_pcGfx->m_rcClip.right &&
        ptCenter.y >= m_pcGfx->m_rcClip.top &&
        ptCenter.y <= m_pcGfx->m_rcClip.bottom)
      pcSurface->DrawLine(m_ptLead.x, m_ptLead.y, ptCenter.x, ptCenter.y,
                          dwDark);
    pcSurface->DrawPixel(m_ptLead.x, m_ptLead.y, dwColor);
    pcSurface->DrawPixel(rc.left + 2, m_ptLead.y, dwTeam);
    pcSurface->DrawPixel(rc.right - 2, m_ptLead.y, dwTeam);
    int i;
    for (i = 0; i < 2; i++) {
      pcSurface->DrawPixel(rc.left + i, m_ptLead.y + i - 2, dwTeam);
      pcSurface->DrawPixel(rc.left + i, m_ptLead.y - i + 2, dwTeam);
      pcSurface->DrawPixel(rc.right - i, m_ptLead.y + i - 2, dwTeam);
      pcSurface->DrawPixel(rc.right - i, m_ptLead.y - i + 2, dwTeam);
    }
    pcSurface->DrawHLine(rc.left + 3, rc.top + 2, 4, dwColor);
    pcSurface->DrawHLine(rc.right - 3, rc.top + 2, -4, dwColor);
    pcSurface->DrawHLine(rc.left + 3, rc.bottom - 2, 4, dwColor);
    pcSurface->DrawHLine(rc.right - 3, rc.bottom - 2, -4, dwColor);
    pcSurface->DrawVLine(m_ptLead.x, rc.top, 2, dwTeam);
    pcSurface->DrawPixel(m_ptLead.x - 1, rc.top + 3, dwColor);
    pcSurface->DrawPixel(m_ptLead.x + 1, rc.top + 3, dwColor);
    pcSurface->DrawHLine(m_ptLead.x - 1, rc.top + 4, 3, dwColor);
    pcSurface->DrawVLine(m_ptLead.x, rc.bottom, -2, dwTeam);
    pcSurface->DrawPixel(m_ptLead.x - 1, rc.bottom - 3, dwColor);
    pcSurface->DrawPixel(m_ptLead.x + 1, rc.bottom - 3, dwColor);
    pcSurface->DrawHLine(m_ptLead.x - 1, rc.bottom - 4, 3, dwColor);
    for (i = 1; i < 3; i++) {
      pcSurface->DrawPixel(rc.left - i + 3, rc.top + i + 2, dwColor);
      pcSurface->DrawPixel(rc.right + i - 3, rc.top + i + 2, dwColor);
      pcSurface->DrawPixel(rc.left - i + 3, rc.bottom - i - 2, dwColor);
      pcSurface->DrawPixel(rc.right + i - 3, rc.bottom - i - 2, dwColor);
    }
    if (m_bAttacker && m_bAttackerSelf) {
      DWORD dwAttack = m_sAttackSelf.m_dwPacked;
      pcSurface->DrawHLine(m_ptLead.x - 1, m_ptLead.y, ATTACK_MARK_SIZE,
                           dwAttack);
      pcSurface->DrawHLine(m_ptLead.x - 1, m_ptLead.y - 1, ATTACK_MARK_SIZE,
                           dwAttack);
      pcSurface->DrawHLine(m_ptLead.x - 1, m_ptLead.y + 1, ATTACK_MARK_SIZE,
                           dwAttack);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x460550
// ?DrawBottom@CTgtBracketSquare@@UAEXPAVCDxSurface@@@Z
void CTgtBracketSquare::DrawBottom(CDxSurface* pcSurface) {
  const POINT& ptCenter = m_ptCenter;
  SRect rc;
  rc.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right, m_rcBottom.bottom);
  const SRect& rcClip = m_pcGfx->m_rcClip;
  if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom)) {
    DWORD dwColor = m_sTeam.m_dwPacked;
    int y = rc.bottom - BOTTOM_RISE;
    int iWidth = m_rcBox.bottom - rc.bottom;
    iWidth += (m_iStep >> 1) - (iWidth >> 1) + 3;
    int iLen = (iWidth >> 1) + 1;
    pcSurface->DrawVLine(ptCenter.x - iWidth, y, -iLen, dwColor);
    pcSurface->DrawHLine(ptCenter.x - iWidth + 1, y, iLen - 2, dwColor);
    pcSurface->DrawHLine(ptCenter.x - iWidth + iLen - 1, y + 1, iLen - 2,
                         dwColor);
    pcSurface->DrawVLine(ptCenter.x + iWidth, y, -iLen, dwColor);
    pcSurface->DrawHLine(ptCenter.x + iWidth - 1, y, 2 - iLen, dwColor);
    pcSurface->DrawHLine(ptCenter.x - iLen + iWidth + 1, y + 1, 2 - iLen,
                         dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x4606B0
// ?DrawSample@CTgtBracketSquare@@UAEXPAVCDxSurface@@PAUSRect@@@Z
void CTgtBracketSquare::DrawSample(CDxSurface* pcSurface, SRect* prcArea) {
  DWORD dwColor = m_sTeam.m_dwPacked;
  int x = prcArea->left + ((prcArea->right - prcArea->left - 4) >> 1);
  SRect rc = *prcArea;
  rc.top += SAMPLE_INSET;
  rc.bottom -= SAMPLE_INSET;
  pcSurface->DrawVLine(x, rc.top, rc.GetHeight(), dwColor);
  int yT = rc.top - HOOK_REACH;
  pcSurface->DrawVLine(x + 1, yT, HOOK_LEN, dwColor);
  pcSurface->DrawVLine(x + 1, rc.bottom, HOOK_LEN, dwColor);
  pcSurface->DrawHLine(x + 2, yT, 3, dwColor);
  pcSurface->DrawHLine(x + 2, yT + 2, 3, dwColor);
  pcSurface->DrawHLine(x + 3, yT + 1, 2, dwColor);
  int yB = rc.bottom + HOOK_REACH;
  pcSurface->DrawHLine(x + 2, yB, 3, dwColor);
  pcSurface->DrawHLine(x + 2, yB - 2, 3, dwColor);
  pcSurface->DrawHLine(x + 3, yB - 1, 2, dwColor);
}

// Draws the brackets, each with an arrow to the target in its middle.
// FUNCTION: AOA_2_8_0 0x4607B0
// ?DrawSides@CTgtBracketArrow@@UAEXPAVCDxSurface@@@Z
void CTgtBracketArrow::DrawSides(CDxSurface* pcSurface) {
  const SRect& rcClip = m_pcGfx->m_rcClip;
  SRect rc = m_rcSides;
  DWORD dwColor = m_sTeam.m_dwPacked;
  const POINT& ptCenter = m_ptCenter;
  rc.left -= ARROW_OUTSET;
  rc.right += ARROW_OUTSET;
  if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom)) {
    rc.top += ARROW_INSET;
    rc.bottom -= ARROW_INSET;
    int iBase = ((rc.GetHeight() >> 3) + 5) | 1;
    int iHalf = iBase >> 1;
    int iLen = (rc.GetHeight() - iBase) >> 2;
    if (iLen < ARROW_LEAST_LEN) iLen = ARROW_LEAST_LEN;
    int iTip = ptCenter.y - iLen - iHalf - rc.top;
    if (iTip < 1) iTip = 1;
    int i;
    pcSurface->DrawVLine(rc.left, ptCenter.y - iHalf + 1, iBase - 2, dwColor);
    pcSurface->DrawVLine(rc.left + 1, ptCenter.y - iHalf, iBase, dwColor);
    for (i = 0; i < iLen; i++) {
      pcSurface->DrawPixel(rc.left + i + 2, ptCenter.y - i - iHalf - 1,
                           dwColor);
      pcSurface->DrawPixel(rc.left + i + 2, ptCenter.y + i + iHalf + 1,
                           dwColor);
    }
    pcSurface->DrawHLine(rc.left + 2, ptCenter.y, iLen >> 1, dwColor);
    int iUp = iLen + iHalf + 1;
    int iEnd = iUp + iTip - 1;
    pcSurface->DrawVLine(rc.left + iLen + 2, ptCenter.y - iUp, -iTip, dwColor);
    pcSurface->DrawPixel(rc.left + iLen + 3, ptCenter.y - iEnd, dwColor);
    pcSurface->DrawPixel(rc.left + iLen + 4, ptCenter.y - iEnd + 1, dwColor);
    pcSurface->DrawVLine(rc.left + iLen + 2, ptCenter.y + iUp, iTip, dwColor);
    pcSurface->DrawPixel(rc.left + iLen + 3, ptCenter.y + iEnd, dwColor);
    pcSurface->DrawPixel(rc.left + iLen + 4, ptCenter.y + iEnd - 1, dwColor);
    pcSurface->DrawVLine(rc.left + 4, ptCenter.y - iHalf - 2, 3, dwColor);
    pcSurface->DrawVLine(rc.left + 5, ptCenter.y - iHalf - 3, 4, dwColor);
    pcSurface->DrawVLine(rc.left + 4, ptCenter.y + iHalf + 2, -3, dwColor);
    pcSurface->DrawVLine(rc.left + 5, ptCenter.y + iHalf + 3, -4, dwColor);
    pcSurface->DrawVLine(rc.right, ptCenter.y - iHalf + 1, iBase - 2, dwColor);
    pcSurface->DrawVLine(rc.right - 1, ptCenter.y - iHalf, iBase, dwColor);
    for (i = 0; i < iLen; i++) {
      pcSurface->DrawPixel(rc.right - i - 2, ptCenter.y - i - iHalf - 1,
                           dwColor);
      pcSurface->DrawPixel(rc.right - i - 2, ptCenter.y + i + iHalf + 1,
                           dwColor);
    }
    pcSurface->DrawHLine(rc.right - 2, ptCenter.y, -(iLen >> 1), dwColor);
    pcSurface->DrawVLine(rc.right - iLen - 2, ptCenter.y - iUp, -iTip, dwColor);
    pcSurface->DrawPixel(rc.right - iLen - 3, ptCenter.y - iEnd, dwColor);
    pcSurface->DrawPixel(rc.right - iLen - 4, ptCenter.y - iEnd + 1, dwColor);
    pcSurface->DrawVLine(rc.right - iLen - 2, ptCenter.y + iUp, iTip, dwColor);
    pcSurface->DrawPixel(rc.right - iLen - 3, ptCenter.y + iEnd, dwColor);
    pcSurface->DrawPixel(rc.right - iLen - 4, ptCenter.y + iEnd - 1, dwColor);
    pcSurface->DrawVLine(rc.right - 4, ptCenter.y - iHalf - 2, 3, dwColor);
    pcSurface->DrawVLine(rc.right - 5, ptCenter.y - iHalf - 3, 4, dwColor);
    pcSurface->DrawVLine(rc.right - 4, ptCenter.y + iHalf + 2, -3, dwColor);
    pcSurface->DrawVLine(rc.right - 5, ptCenter.y + iHalf + 3, -4, dwColor);
  }
}

// Draws the mark where to aim and a line from it to the target.
// FUNCTION: AOA_2_8_0 0x460CB0
// ?DrawLead@CTgtBracketArrow@@UAEXPAVCDxSurface@@@Z
void CTgtBracketArrow::DrawLead(CDxSurface* pcSurface) {
  int iSize = LEAD_SIZE;
  if (m_pcGfx->m_uWidth > NARROW_SCREEN) iSize = LEAD_SIZE_WIDE;
  SRect rc;
  rc.SetPosSize(0, 0, iSize, iSize + 2);
  rc.SetPos(m_ptLead.x, m_ptLead.y);
  int iHalf = iSize >> 1;
  rc.Offset(-iHalf, -1 - iHalf);
  if (rc.left >= LEAD_CLIP_MARGIN &&
      rc.right <= m_pcGfx->m_rcClip.right - LEAD_CLIP_MARGIN &&
      rc.top >= LEAD_CLIP_MARGIN &&
      rc.bottom <= m_pcGfx->m_rcClip.bottom - LEAD_CLIP_MARGIN) {
    DWORD dwTeam = m_sTeam.m_dwPacked;
    DWORD dwDark = m_sDark.m_dwPacked;
    DWORD dwColor = m_sMain.m_dwPacked;
    if (m_iLeadState >= 0) dwColor = dwDark;
    if (m_ptCenter.x >= m_pcGfx->m_rcClip.left &&
        m_ptCenter.x <= m_pcGfx->m_rcClip.right &&
        m_ptCenter.y >= m_pcGfx->m_rcClip.top &&
        m_ptCenter.y <= m_pcGfx->m_rcClip.bottom)
      pcSurface->DrawLine(m_ptLead.x, m_ptLead.y, m_ptCenter.x, m_ptCenter.y,
                          dwDark);
    pcSurface->DrawPixel(m_ptLead.x, m_ptLead.y, dwColor);
    pcSurface->DrawPixel(m_ptLead.x - 1, m_ptLead.y, dwDark);
    pcSurface->DrawPixel(m_ptLead.x + 1, m_ptLead.y, dwDark);
    const POINT& ptLead = m_ptLead;
    int iBase = ((iSize - 5) | 2) >> 1;
    iHalf = iBase >> 1;
    pcSurface->DrawVLine(rc.left, ptLead.y - iHalf + 1, iBase - 2, dwTeam);
    pcSurface->DrawVLine(rc.left + 1, ptLead.y - iHalf + 1, iBase - 2, dwColor);
    pcSurface->DrawVLine(rc.left + 2, ptLead.y - iHalf - 1, iHalf + 1, dwColor);
    pcSurface->DrawVLine(rc.left + 2, ptLead.y + iHalf + 1, -1 - iHalf,
                         dwColor);
    pcSurface->DrawPixel(rc.left + 3, ptLead.y - iHalf - 1, dwColor);
    pcSurface->DrawPixel(rc.left + 3, ptLead.y + iHalf + 1, dwColor);
    pcSurface->DrawHLine(rc.left + 2, ptLead.y - iHalf - 2, 2, dwDark);
    pcSurface->DrawHLine(rc.left + 2, ptLead.y - iHalf - 3, 2, dwDark);
    pcSurface->DrawHLine(rc.left + 2, ptLead.y + iHalf + 2, 2, dwDark);
    pcSurface->DrawHLine(rc.left + 2, ptLead.y + iHalf + 3, 2, dwDark);
    pcSurface->DrawHLine(ptLead.x - iHalf + 1, rc.top + 1, iBase - 2, dwTeam);
    pcSurface->DrawHLine(ptLead.x - iHalf + 1, rc.bottom - 1, iBase - 2,
                         dwTeam);
    pcSurface->DrawHLine(ptLead.x - iHalf, rc.bottom - 2, iBase, dwColor);
    pcSurface->DrawHLine(ptLead.x - iHalf, rc.top + 2, iBase, dwColor);
    pcSurface->DrawPixel(rc.left + 5, rc.top + 3, dwColor);
    pcSurface->DrawPixel(rc.right - 5, rc.top + 3, dwColor);
    pcSurface->DrawHLine(rc.left + 5, rc.bottom - 2, iHalf + 3, dwColor);
    pcSurface->DrawPixel(rc.left + 5, rc.bottom - 3, dwColor);
    pcSurface->DrawPixel(rc.right - 5, rc.bottom - 3, dwColor);
    pcSurface->DrawVLine(rc.right, ptLead.y - iHalf + 1, iBase - 2, dwTeam);
    pcSurface->DrawVLine(rc.right - 1, ptLead.y - iHalf + 1, iBase - 2,
                         dwColor);
    pcSurface->DrawVLine(rc.right - 2, ptLead.y - iHalf - 1, iHalf + 1,
                         dwColor);
    pcSurface->DrawHLine(rc.right - 2, ptLead.y - iHalf - 2, -2, dwDark);
    pcSurface->DrawHLine(rc.right - 2, ptLead.y - iHalf - 3, -2, dwDark);
    pcSurface->DrawVLine(rc.right - 2, ptLead.y + iHalf + 1, -1 - iHalf,
                         dwColor);
    pcSurface->DrawHLine(rc.right - 2, ptLead.y + iHalf + 2, -2, dwDark);
    pcSurface->DrawHLine(rc.right - 2, ptLead.y + iHalf + 3, -2, dwDark);
    pcSurface->DrawPixel(rc.right - 3, ptLead.y - iHalf - 1, dwColor);
    pcSurface->DrawPixel(rc.right - 3, ptLead.y + iHalf + 1, dwColor);
    if (m_bAttacker && m_bAttackerSelf) {
      DWORD dwAttack = m_sAttackSelf.m_dwPacked;
      pcSurface->DrawHLine(ptLead.x - 1, ptLead.y, ATTACK_MARK_SIZE, dwAttack);
      pcSurface->DrawHLine(ptLead.x - 1, ptLead.y - 1, ATTACK_MARK_SIZE,
                           dwAttack);
      pcSurface->DrawHLine(ptLead.x - 1, ptLead.y + 1, ATTACK_MARK_SIZE,
                           dwAttack);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x461220
// ?DrawBottom@CTgtBracketArrow@@UAEXPAVCDxSurface@@@Z
void CTgtBracketArrow::DrawBottom(CDxSurface* pcSurface) {
  SRect rc;
  rc.Set(m_rcBottom.left, m_rcTop.top, m_rcBottom.right, m_rcBottom.bottom);
  const SRect& rcClip = m_pcGfx->m_rcClip;
  if (IS_INSIDE(rcClip, rc.left, rc.top, rc.right, rc.bottom)) {
    int y = rc.bottom - BOTTOM_RISE;
    DWORD dwColor = m_sTeam.m_dwPacked;
    int iHeight = m_rcBox.bottom - rc.bottom;
    rc.left = (m_iStep >> 1) - (iHeight >> 1);
    int iWidth = rc.left + iHeight + 3;
    int iLen = (iWidth >> 1) + 1;
    pcSurface->DrawVLine(m_ptCenter.x - iWidth, y, -iLen, dwColor);
    pcSurface->DrawHLine(m_ptCenter.x - iWidth + 1, y, iLen - 2, dwColor);
    pcSurface->DrawHLine(m_ptCenter.x - iWidth + iLen - 1, y + 1, iLen - 2,
                         dwColor);
    pcSurface->DrawVLine(m_ptCenter.x + iWidth, y, -iLen, dwColor);
    pcSurface->DrawHLine(m_ptCenter.x + iWidth - 1, y, 2 - iLen, dwColor);
    pcSurface->DrawHLine(m_ptCenter.x - iLen + iWidth + 1, y + 1, 2 - iLen,
                         dwColor);
    pcSurface->DrawPixel(m_ptCenter.x, y, dwColor);
    pcSurface->DrawHLine(m_ptCenter.x - 1, y - 1, 3, dwColor);
    pcSurface->DrawHLine(m_ptCenter.x - 3, y - 2, 7, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x4613C0
// ?DrawSample@CTgtBracketArrow@@UAEXPAVCDxSurface@@PAUSRect@@@Z
void CTgtBracketArrow::DrawSample(CDxSurface* pcSurface, SRect* prcArea) {
  DWORD dwColor = m_sTeam.m_dwPacked;
  int iTop = prcArea->top;
  int iBase = (prcArea->bottom - iTop - 3) >> 1;
  int iHalf = iBase >> 1;
  int iUp = iHalf + 5;
  int x = prcArea->left + ((prcArea->GetWidth() - 8) >> 1);
  int y = prcArea->top + ((prcArea->bottom - prcArea->top + 1) >> 1);
  pcSurface->DrawVLine(x, y - iHalf + 1, iBase - 2, dwColor);
  pcSurface->DrawVLine(x + 1, y - iHalf, iBase, dwColor);
  for (int i = 0; i < 4; i++) {
    pcSurface->DrawPixel(x + i + 2, y - i - iHalf - 1, dwColor);
    pcSurface->DrawPixel(x + i + 2, y + i + iHalf + 1, dwColor);
  }
  pcSurface->DrawHLine(x + 2, y, 4, dwColor);
  int iTip = y - prcArea->top - iHalf - 6;
  int iEnd = iTip + iUp - 1;
  int xT = x + 4;
  pcSurface->DrawVLine(xT + 2, y - iUp, -iTip, dwColor);
  pcSurface->DrawPixel(xT + 3, y - iEnd, dwColor);
  pcSurface->DrawPixel(xT + 4, y - iEnd + 1, dwColor);
  pcSurface->DrawVLine(xT + 2, y + iUp, iTip, dwColor);
  pcSurface->DrawPixel(xT + 3, y + iEnd, dwColor);
  pcSurface->DrawPixel(xT + 4, y + iEnd - 1, dwColor);
  pcSurface->DrawVLine(xT, y - iHalf - 2, 3, dwColor);
  pcSurface->DrawVLine(x + 5, y - iHalf - 3, 4, dwColor);
  pcSurface->DrawVLine(xT, y + iHalf + 2, -3, dwColor);
  pcSurface->DrawVLine(x + 5, y + iHalf + 3, -4, dwColor);
}
