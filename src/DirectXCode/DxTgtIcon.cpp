#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTgtIcon.cpp"
// The marks around the targets in the view (original:
// D:\dv\aoa\src\DirectXCode\DxTgtIcon.cpp, 0x5561E0-0x557DA2).
#include "DxTgtIcon.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "AoA_DispMgr.hpp"
#include "AoA_Gfx.hpp"
#include "GfxDummy.hpp"
#include "GfxMesh.hpp"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "TargetWindow.hpp"
#include "WinTypes.hpp"

extern CGfxList g_cGfxList;  // 0x607BD0

#define ICON_TEXTURE "TgtIcons.tga"
#define ICON_TEXTURE_SIZE 256.0f
#define BLIP_SIZE \
  10  // the first row of the picture: a sign for each kind of ship
#define MARK_SIZE \
  16  // the second: two parts of the aiming mark for each window
#define BRACKET_HEIGHT \
  32  // the first column below: the left and right bracket of each window
#define BRACKET_WIDTH 16
#define MARK_MARGIN 18
#define BAR_WIDTH 16  // over an attacker
#define BAR_HEIGHT 3
#define MAX_BAR_SHIP 21.0f  // only over ships that look smaller
#define MIN_BAR_DIST 12.0f
#define MAX_BAR_DIST 25.0f
#define CLOSE_LEAD_ALPHA 50
#define NEAR_LEAD_ALPHA 150
#define FAR_LEAD_ALPHA 200
#define ARROW_ALPHA 0x88
#define ARROW_WAY_X \
  96.0f  // half the axes of the ellipse that the arrows stand on
#define ARROW_WAY_Y 69.0f
#define ARROW_WAY_STEP 6  // more for each window
#define RING_SIZE 128.0f
#define RING_TEXTURE "ring128.tga"
#define RING_PART_SIZE 58  // a ring's picture has a part for each quad
#define PI_ABOUT 3.14f
#define LEAD_COLOR 0xB4FF8000
#define LINE_FAR_COLOR 0x69373737
#define LINE_NEAR_COLOR 0xCD9B9B9B
#define FOCUS_COLOR 0xFFA9FF98
#define NEAR_LEAD 20.0f  // a lead this close to its mark fades

#define ROUND_FLOAT(x) ((float)((x) >= 0.0f ? (x) + 0.5 : (x) - 0.5))

static inline float Distance(const CVector& rvVec, float fOtherX, float fOtherY,
                             float fOtherZ) {
  float fX = rvVec.x - fOtherX;
  float fY = rvVec.y - fOtherY;
  float fZ = rvVec.z - fOtherZ;
  return sqrtf(fX * fX + fY * fY + fZ * fZ);
}

// FUNCTION: AOA_2_8_0 0x5561E0
// ??0CDxTgtIcon@@QAE@XZ
CDxTgtIcon::CDxTgtIcon() {
  m_pcTarget = NULL;
  m_dwUnk118 = 0;
  m_dwUnk11c = 0;
  m_arcMarks[0].SetAll(0, 0, 0, 0);
  m_arcMarks[1].SetAll(0, 0, 0, 0);
  m_arcMarks[2].SetAll(0, 0, 0, 0);
  m_cLists.SetSize(ceListCount);
  m_cLists[ceListLines].SetupLines(false, true);
  m_cLists[ceListTriangles].Setup(true, true, false, 1);
  m_cLists[ceListIcons].Setup(true, true, false, 1);
  g_cGfxList.Setup(true, true, false, 0);
}

// FUNCTION: AOA_2_8_0 0x556360
// ?Clear@SShotPrediction@@QAEXXZ
// SYNTHETIC: AOA_2_8_0 0x556380
// ??_GCDxTgtIcon@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x5563A0
// ??1CDxTgtIcon@@UAE@XZ
CDxTgtIcon::~CDxTgtIcon() {}

// FUNCTION: AOA_2_8_0 0x556470
// ?Update@CDxTgtIcon@@QAEXPAV?$CLinkIDList@VCGfxLinkItem@@I@@PAV?$CVarArray@VCVector@@@@@Z
void CDxTgtIcon::Update(CShipMarkList* pcMarks, CVarArray<CVector>* pcPoints) {
  unsigned int i;
  for (i = 0; i < m_cLists.GetCount(); i++) m_cLists[i].Empty();
  g_cGfxList.Empty();
  if (m_cTexts.GetCount() == 0) {
    m_cTexts.SetSize(ceWindowCount);
    for (i = 0; i < m_cTexts.GetCount(); i++) {
      CDxTextMgr* pcMgr = g_pcGfx->m_pTextMgr;
      m_cTexts[i] = pcMgr->CreateText("0", DXFONT_BANK_GOTHIC, false, 16);
    }
  }
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  CGameShip* pcChased;
  if (pcSelf->m_bChaseTarget)
    pcChased = pcSelf->m_pTarget;
  else
    memset(&pcChased, 0, sizeof(pcChased));
  DWORD dwChasedId = pcChased ? pcChased->m_dwNetId : 0;
  for (CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode = pcMarks->m_pcLastNode;
       pcNode; pcNode = pcNode->m_pcPrev) {
    CGfxLinkItem* psMark = pcNode->m_pcItem;
    if (psMark->m_bInView) {
      SGfxPoint vPos;
      if (psMark->m_iWindow >= 0) {
        SRect* prc = &m_arcMarks[psMark->m_iWindow];
        if (!psMark->m_pcItem->GetScreenRect(prc, &vPos, &g_pcGfx->m_cView))
          continue;
        prc->left -= MARK_MARGIN;
        prc->right += MARK_MARGIN;
        prc->top--;
        prc->bottom++;
      } else {
        CVector* pvPoint = &(*pcPoints)[psMark->m_iPoint];
        vPos.x = pvPoint->x;
        vPos.y = pvPoint->y;
      }
      if (psMark->m_bDot) AddDot(psMark, &vPos);
      if (psMark->m_iWindow >= 0 && dwChasedId == 0) AddBrackets(psMark, &vPos);
      if (psMark->m_sLead.m_iResult != SShotPrediction::SHOT_NONE &&
          dwChasedId == 0)
        AddLead(psMark, &vPos);
      if (psMark->m_pcShip->m_dwLastAttacker) AddAttacker(psMark, &vPos);
    }
    if (psMark->m_iWindow >= 0 && psMark->m_pcShip->m_dwNetId != dwChasedId)
      AddArrow(psMark);
  }
  CAOATarget* pcArena = g_pcWorld->m_pcArena;
  for (i = 0; i < ceWindowCount; i++) {
    CGameShip* pcShip = pcArena->GetEntry((BYTE)i);
    bool bShown = false;
    if (pcShip && pcShip->m_pcSceneObj->m_iObjClass == OBJCLASS_CAPSHIP) {
      CShipSystem* pcSystem = pcArena->m_cWindows[(BYTE)i]->GetSystem();
      if (pcSystem) {
        CGfxItemBase* pcItem = (CGfxItemBase*)pcSystem->GetLinkByData(
            CGfxItemBase::ceLinkGfxItemBase);
        if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy) {
          CPlayer* pcOwn = g_pcWorld->GetSelf();
          CDx7Api::SView* psView = &g_pcGfx->m_cView;
          m_acRings[i].Update(psView, pcItem->GetWorldMatrix());
          m_asLeads[i].Clear();
          CGfxItemBase* pcOwnItem = pcOwn->m_pcGfxObj;
          m_cPredictor.Predict(
              &m_asLeads[i], pcOwnItem, pcItem,
              (float)((CShipSystemManager*)pcOwn->m_pcSceneObj)->Update());
          CVector vPos = *(CVector*)pcItem->GetWorldPos();
          vPos -= (CVector&)g_pcGfx->m_cView.m_vPos;
          ((CFrame*)&g_pcGfx->m_cView.m_cFrame.m_vRight)->TransformBack(&vPos);
          float fZoom = m_pcTarget->m_fViewDist / vPos.z;
          vPos.x *= fZoom;
          vPos.y *= fZoom;
          vPos.x += (int)m_pcTarget->m_pTarget->m_dwSurfWidth >> 1;
          vPos.y = ((int)m_pcTarget->m_pTarget->m_dwSurfHeight >> 1) - vPos.y;
          AddLead(&m_asLeads[i], i, LEAD_COLOR, (SGfxPoint*)&vPos);
          bShown = true;
        }
      }
    }
    m_acRings[i].Show(0, bShown);
    m_acRings[i].Show(1, bShown);
    m_acRings[i].Show(2, bShown);
  }
}

// FUNCTION: AOA_2_8_0 0x556950
// ?AddAttacker@CDxTgtIcon@@QAEXPAVCGfxLinkItem@@PAUSGfxPoint@@@Z
void CDxTgtIcon::AddAttacker(CGfxLinkItem* psMark, SGfxPoint* pvPos) {
  CGameShip* pcShip = psMark->m_pcShip;
  float fSize = pcShip->m_pcGfxObj->m_fRadius *
                g_pcGfx->m_c3DSurface.m_fViewDist /
                (unsigned int)psMark->m_iDist;
  if (fSize <= MAX_BAR_SHIP) {
    if (fSize > MAX_BAR_DIST)
      fSize = MAX_BAR_DIST;
    else if (fSize < MIN_BAR_DIST)
      fSize = MIN_BAR_DIST;
    DWORD dwColor =
        0xFF0000 + (g_pcWorld->GetSelf()->m_dwNetId != pcShip->m_dwLastAttacker
                        ? 0xFF
                        : 0);
    WORD wFirst = g_cGfxList.Enable(true);
    float fTop = pvPos->y - fSize - 4.0f;
    float fY = ROUND_FLOAT(fTop);
    float fX = ROUND_FLOAT(pvPos->x);
    int iY = (int)fY;
    int iX = (int)fX - BAR_WIDTH / 2;
    SRect rc(iX, iY, iX + BAR_WIDTH, iY + BAR_HEIGHT);
    g_cGfxList.SetPosition(wFirst, &rc, 0.0f, 1.0f);
    g_cGfxList.SetColor(wFirst, 4, dwColor | 0xFF000000);
  }
}

// FUNCTION: AOA_2_8_0 0x556AB0
// ?AddDot@CDxTgtIcon@@QAEXPAVCGfxLinkItem@@PAUSGfxPoint@@@Z
void CDxTgtIcon::AddDot(CGfxLinkItem* psMark, SGfxPoint* pvPos) {
  CGfxList* pcIcons = &m_cLists[ceListIcons];
  int iFirst = pcIcons->AddVertices(4, true);
  WORD* pwIndices = pcIcons->AddIndices(6, true);
  SGfxColor sColor = g_cDispMgr.m_cInfos[psMark->m_pcShip->m_iDisposition]
                         .m_asColors[DISPCOLOR_PLAIN]
                         .m_sColor;
  pcIcons->SetColor(iFirst, 4, sColor.GetARGB());
  pwIndices[0] = iFirst;
  pwIndices[1] = iFirst + 1;
  pwIndices[2] = iFirst + 3;
  pwIndices[3] = iFirst + 3;
  pwIndices[4] = iFirst + 1;
  pwIndices[5] = iFirst + 2;
  SRect rcFrom;
  rcFrom.SetOrigin(psMark->m_pcShip->m_iBlipType * BLIP_SIZE - BLIP_SIZE, 0);
  rcFrom.SetSize(BLIP_SIZE, BLIP_SIZE);
  pcIcons->SetTexRect(iFirst, 0, &rcFrom, ICON_TEXTURE_SIZE, ICON_TEXTURE_SIZE);
  int iX = (int)pvPos->x;
  SRect rc;
  rc.left = iX - BLIP_SIZE / 2;
  int iY = (int)pvPos->y;
  rc.top = iY - BLIP_SIZE / 2;
  rc.bottom = iY + BLIP_SIZE / 2;
  rc.right = iX + BLIP_SIZE / 2;
  pcIcons->SetPosition(iFirst, &rc, 0.0f, 1.0f);
}

// from the target to the point to aim at
static inline void AddLeadLine(CGfxList* pcLines, const SGfxPoint* pvPos,
                               const CVector& rvLead) {
  int iLine = pcLines->AddVertices(2, true);
  WORD* pwIndices = pcLines->AddIndices(2, true);
  pwIndices[0] = iLine;
  pwIndices[1] = iLine + 1;
  pcLines->SetColor(iLine + 1, 1, LINE_FAR_COLOR);
  pcLines->SetColor(iLine, 1, LINE_NEAR_COLOR);
  pcLines->SetVertexRHW(iLine, pvPos->x, pvPos->y, 0.0f, 1.0f);
  pcLines->SetVertexRHW(iLine + 1, rvLead.x, rvLead.y, 0.0f, 1.0f);
}

// FUNCTION: AOA_2_8_0 0x556C00
// ?AddLead@CDxTgtIcon@@QAEXPAVCGfxLinkItem@@PAUSGfxPoint@@@Z
void CDxTgtIcon::AddLead(CGfxLinkItem* psMark, SGfxPoint* pvPos) {
  if (psMark->m_pcItem &&
      psMark->m_pcItem->m_eType == CGfxItemBase::ceTypeDummy)
    return;
  if (psMark->m_sLead.m_iResult == SShotPrediction::SHOT_NONE ||
      psMark->m_sLead.m_iResult == SShotPrediction::SHOT_FAR)
    return;
  if (psMark->m_iWindow < 0 || psMark->m_iWindow >= 5) return;
  CGfxList* pcIcons = &m_cLists[ceListIcons];
  for (unsigned int i = 0; i < 2; i++) {
    WORD wFirst = pcIcons->Enable(true);
    bool bNear = psMark->m_sLead.m_iResult == SShotPrediction::SHOT_NEAR;
    SGfxColor sColor;
    if (psMark->m_pcShip->m_dwLastAttacker)
      sColor.SetRGB(255, 0, 0);
    else if (i)
      sColor = g_cDispMgr.m_cInfos[psMark->m_pcShip->m_iDisposition]
                   .m_asColors[bNear ? DISPCOLOR_DARK : DISPCOLOR_PLAIN]
                   .m_sColor;
    else if (psMark->m_sLead.m_iResult == SShotPrediction::SHOT_NEAR)
      sColor.SetRGB(100, 100, 100);
    else
      sColor.SetRGB(200, 200, 140);
    if (Distance(psMark->m_sLead.m_vScreen, pvPos->x, pvPos->y,
                 psMark->m_sLead.m_vScreen.z) < NEAR_LEAD)
      sColor.m_ucAlpha = CLOSE_LEAD_ALPHA;
    else
      sColor.m_ucAlpha = bNear ? NEAR_LEAD_ALPHA : FAR_LEAD_ALPHA;
    pcIcons->SetColor(wFirst, 4, sColor.GetARGB());
    SRect rcFrom;
    int iLeft = i * MARK_SIZE;
    if (psMark->m_iWindow >= 0) iLeft += psMark->m_iWindow * (2 * MARK_SIZE);
    rcFrom.SetAll(iLeft, MARK_SIZE, iLeft + (MARK_SIZE - 1), 2 * MARK_SIZE - 1);
    pcIcons->SetTexRect(wFirst, 0, &rcFrom, ICON_TEXTURE_SIZE,
                        ICON_TEXTURE_SIZE);
    int iY = (int)psMark->m_sLead.m_vScreen.y - MARK_SIZE / 2;
    int iX = (int)psMark->m_sLead.m_vScreen.x - MARK_SIZE / 2;
    SRect rc;
    rc.SetAll(iX, iY, iX + (MARK_SIZE - 1), iY + (MARK_SIZE - 1));
    pcIcons->SetPosition(wFirst, &rc, 0.0f, 1.0f);
  }
  AddLeadLine(&m_cLists[ceListLines], pvPos, psMark->m_sLead.m_vScreen);
}

// FUNCTION: AOA_2_8_0 0x556EA0
// ?AddLead@CDxTgtIcon@@QAEXPAUSShotPrediction@@HKPAUSGfxPoint@@@Z
void CDxTgtIcon::AddLead(SShotPrediction* psLead, int iWindow, DWORD dwColor,
                         SGfxPoint* pvPos) {
  if (psLead->m_iResult == SShotPrediction::SHOT_NONE ||
      psLead->m_iResult == SShotPrediction::SHOT_FAR)
    return;
  CGfxList* pcIcons = &m_cLists[ceListIcons];
  for (unsigned int i = 0; i < 2; i++) {
    WORD wFirst = pcIcons->Enable(true);
    if (Distance(psLead->m_vScreen, pvPos->x, pvPos->y, psLead->m_vScreen.z) <
        NEAR_LEAD)
      dwColor |= (DWORD)CLOSE_LEAD_ALPHA << 24;
    else if (psLead->m_iResult == SShotPrediction::SHOT_NEAR)
      dwColor |= (DWORD)NEAR_LEAD_ALPHA << 24;
    pcIcons->SetColor(wFirst, 4, dwColor);
    SRect rcFrom;
    rcFrom.left = iWindow * (2 * MARK_SIZE) + i * MARK_SIZE;
    rcFrom.right = rcFrom.left + (MARK_SIZE - 1);
    rcFrom.top = MARK_SIZE;
    rcFrom.bottom = 2 * MARK_SIZE - 1;
    pcIcons->SetTexRect(wFirst, 0, &rcFrom, ICON_TEXTURE_SIZE,
                        ICON_TEXTURE_SIZE);
    int iY = (int)psLead->m_vScreen.y - MARK_SIZE / 2;
    int iX = (int)psLead->m_vScreen.x - MARK_SIZE / 2;
    SRect rc;
    rc.SetAll(iX, iY, iX + (MARK_SIZE - 1), iY + (MARK_SIZE - 1));
    pcIcons->SetPosition(wFirst, &rc, 0.0f, 1.0f);
  }
  AddLeadLine(&m_cLists[ceListLines], pvPos, psLead->m_vScreen);
}

// FUNCTION: AOA_2_8_0 0x557080
// ?AddBrackets@CDxTgtIcon@@QAEXPAVCGfxLinkItem@@PAUSGfxPoint@@@Z
void CDxTgtIcon::AddBrackets(CGfxLinkItem* psMark, SGfxPoint* pvPos) {
  CGfxItemBase* pcItem = psMark->m_pcItem;
  if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy) return;
  if (psMark->m_iWindow < 0 || psMark->m_iWindow >= 4) return;
  CGfxList* pcIcons = &m_cLists[ceListIcons];
  DWORD dwColor = g_cDispMgr.m_cInfos[psMark->m_pcShip->m_iDisposition]
                      .m_asColors[DISPCOLOR_PLAIN]
                      .m_sColor.GetARGB();
  SRect& rrcMark = m_arcMarks[psMark->m_iWindow];
  int iWindow = psMark->m_iWindow;
  if (pcItem != psMark->m_pcShip->m_pcGfxObj) iWindow = 4;
  iWindow++;
  if (rrcMark.bottom - pvPos->y < 10.0f) rrcMark.bottom = (int)pvPos->y + 10;
  SRect rcFrom, rc;
  for (WORD i = 0; i < 2; i++) {
    WORD wFirst = pcIcons->Enable(true);
    pcIcons->SetColor(wFirst, 4, dwColor);
    if (i == 0) {
      rcFrom.SetAll(0, iWindow * BRACKET_HEIGHT, BRACKET_WIDTH - 1,
                    iWindow * BRACKET_HEIGHT + (BRACKET_HEIGHT - 1));
      int iY = (int)pvPos->y - BRACKET_HEIGHT / 2;
      rc.left = rrcMark.left;
      rc.right = rc.left + (BRACKET_WIDTH - 1);
      rc.top = iY;
      rc.bottom = iY + (BRACKET_HEIGHT - 1);
    } else if (i == 1) {
      rcFrom.SetAll(BRACKET_WIDTH, iWindow * BRACKET_HEIGHT, -1,
                    iWindow * BRACKET_HEIGHT + (BRACKET_HEIGHT - 1));
      int iY = (int)pvPos->y - BRACKET_HEIGHT / 2;
      rc.left = rrcMark.right - BRACKET_WIDTH;
      rc.right = rc.left + (BRACKET_WIDTH - 1);
      rc.top = iY;
      rc.bottom = iY + (BRACKET_HEIGHT - 1);
    }
    pcIcons->SetTexRect(wFirst, 0, &rcFrom, ICON_TEXTURE_SIZE,
                        ICON_TEXTURE_SIZE);
    pcIcons->SetPosition(wFirst, &rc, 0.0f, 1.0f);
  }
  if (psMark->m_bFocus) {
    rrcMark.bottom += 7;
    CGfxList* pcTriangles = &m_cLists[ceListTriangles];
    int iFirst = pcTriangles->AddVertices(6, true);
    WORD* pwIndices = pcTriangles->AddIndices(6, true);
    for (WORD i = 0; i < 6; i++) pwIndices[i] = iFirst + i;
    pcTriangles->SetColor(iFirst, 6, FOCUS_COLOR);
    CVector vAt;
    vAt.x = (float)(rrcMark.right - 14);
    vAt.y = pvPos->y;
    pcTriangles->SetVertexRHW(iFirst, vAt.x, vAt.y, 0.0f, 1.0f);
    vAt.x += 4.0f;
    float fTop = vAt.y - 4.0f;
    pcTriangles->SetVertexRHW(iFirst + 1, vAt.x, fTop, 0.0f, 1.0f);
    float fBottom = vAt.y + 4.0f;
    pcTriangles->SetVertexRHW(iFirst + 2, vAt.x, fBottom, 0.0f, 1.0f);
    vAt.x = (float)(rrcMark.left + 14);
    pcTriangles->SetVertexRHW(iFirst + 3, vAt.x, vAt.y, 0.0f, 1.0f);
    vAt.x -= 4.0f;
    pcTriangles->SetVertexRHW(iFirst + 4, vAt.x, fBottom, 0.0f, 1.0f);
    pcTriangles->SetVertexRHW(iFirst + 5, vAt.x, fTop, 0.0f, 1.0f);
  }
}

// FUNCTION: AOA_2_8_0 0x5573B0
// ?AddArrow@CDxTgtIcon@@QAEXPAVCGfxLinkItem@@@Z
void CDxTgtIcon::AddArrow(CGfxLinkItem* psMark) {
  CGfxObj* pcGfxObj = psMark->m_pcShip->m_pcGfxObj;
  int iWindow = psMark->m_iWindow;
  if (iWindow < 0 || iWindow >= ceWindowCount) return;
  if (((CGfxItemBase*)pcGfxObj)->m_fEdgeCos >= 0.8f) return;
  SGfxPoint vStep;
  SGfxPoint vEnd;
  int iFirst;
  WORD* pwIndices;
  CGfxList* pcLines;
  SGfxPoint vOn;
  DWORD dwColor;
  CGfxList* pcTriangles;
  {
    // on an ellipse around the middle, a wider one for each window
    SGfxPoint vWay;
    vWay = pcGfxObj->m_sView;
    float fWidth = iWindow * ARROW_WAY_STEP + ARROW_WAY_X;
    float fHeight = iWindow * ARROW_WAY_STEP + ARROW_WAY_Y;
    float fSlope = vWay.y / vWay.x;
    float fX = (float)sqrt(1.0f / (fSlope * fSlope / (fHeight * fHeight) +
                                   1.0f / (fWidth * fWidth)));
    if (vWay.x < 0.0f) fX = -fX;
    pcTriangles = &m_cLists[ceListTriangles];
    iFirst = pcTriangles->AddVertices(3, true);
    pwIndices = pcTriangles->AddIndices(3, true);
    dwColor = g_cDispMgr.m_cInfos[psMark->m_pcShip->m_iDisposition]
                  .m_asColors[DISPCOLOR_PLAIN]
                  .m_sColor.GetARGB();
    dwColor = (dwColor & 0xFFFFFF) | (ARROW_ALPHA << 24);
    pwIndices[0] = iFirst;
    pwIndices[1] = iFirst + 1;
    pwIndices[2] = iFirst + 2;
    pcTriangles->SetColor(iFirst, 3, dwColor);
    vOn.x = fX;
    vOn.y = fX * fSlope;
    float fLen = sqrtf((vWay.x * vWay.x) + (vWay.y * vWay.y));
    vStep.Set(vWay.x * 5.0f / fLen, vWay.y * 5.0f / fLen);
  }
  {
    // the arrow, in the ship's color
    CVector vMid;
    vMid.x = (int)(g_pcGfx->m_uWidth >> 1) + vOn.x;
    vMid.y = (int)(g_pcGfx->m_uHeight >> 1) + vOn.y;
    pcTriangles->SetVertexRHW(iFirst, vMid.x + vStep.x, vMid.y + vStep.y, 0.0f,
                              1.0f);
    pcTriangles->SetVertexRHW(iFirst + 1, vMid.x + vStep.y, vMid.y - vStep.x,
                              0.0f, 1.0f);
    pcTriangles->SetVertexRHW(iFirst + 2, vMid.x - vStep.y, vMid.y + vStep.x,
                              0.0f, 1.0f);
    // its tail, a line for the window's number
    pcLines = &m_cLists[ceListLines];
    iFirst = pcLines->AddVertices(4, true);
    pwIndices = pcLines->AddIndices(4, true);
    float fTail = psMark->m_iWindow + 0.3f;
    vEnd.Set(vMid.x - (fTail * vStep.x * 1.6f),
             vMid.y - (fTail * vStep.y * 1.6f));
    pcLines->SetColor(iFirst, 4, 0x33FFFFFF);
    pcLines->SetVertexRHW(iFirst, vMid.x, vMid.y, 0.0f, 1.0f);
    pcLines->SetVertexRHW(iFirst + 1, vEnd.x - vStep.x, vEnd.y - vStep.y, 0.0f,
                          1.0f);
  }
  {
    // the end of the tail, a cross line
    SGfxPoint vTail;
    vTail.Set(vEnd.x - vStep.x, vEnd.y - vStep.y);
    vTail.x -= vStep.y * 0.5f;
    vTail.y += vStep.x * 0.5f;
    pcLines->SetVertexRHW(iFirst + 2, vTail.x, vTail.y, 0.0f, 1.0f);
    pcLines->SetVertexRHW(iFirst + 3, vTail.x + vStep.y, vTail.y - vStep.x,
                          0.0f, 1.0f);
    for (WORD i = 0; i < 4; i++) pwIndices[i] = iFirst + i;
  }
  {
    float fText = psMark->m_iWindow * 0.7f;
    POINT pt;
    pt.x = (int)(fText * vStep.x + vEnd.x) - 5;
    pt.y = (int)(fText * vStep.y + vEnd.y) - 8;
    g_pcGfx->m_pTextMgr->PlaceNumber(0, m_cTexts[psMark->m_iWindow],
                                     psMark->m_iWindow + 1,
                                     dwColor | 0xFF000000, 16, &pt, true, 0);
  }
}

// FUNCTION: AOA_2_8_0 0x5577B0
// ?SetTarget@CDxTgtIcon@@QAEXPAVCDx3DSurface@@@Z
void CDxTgtIcon::SetTarget(CDx3DSurface* pcTarget) {
#line 775
  AOA_ASSERT(pcTarget);
  m_pcTarget = pcTarget;
  SetTexture(ICON_TEXTURE, true);
  float fViewDist = pcTarget->m_fViewDist;
  int iHeight = pcTarget->m_pTarget->m_dwSurfHeight;
  int iWidth = pcTarget->m_pTarget->m_dwSurfWidth;
  m_cPredictor.SetView((float)iWidth, (float)iHeight, fViewDist);

  CGfxDummy cDummy;
  CDxStageStates::MakeList((CVarArray<SMeshState>*)&cDummy.m_cStageStates[0],
                           true, true, true, true);
  CDxRenderStates::MakeList((CVarArray<SMeshState>*)&cDummy.m_cStates, true,
                            true, 0.0f);
  cDummy.SetState(D3DRENDERSTATE_ZENABLE, FALSE);
  cDummy.SetState(D3DRENDERSTATE_LIGHTING, FALSE);
  cDummy.SetImage(RING_TEXTURE);
  cDummy.SetTurns(true);
  cDummy.SetUpright(true);
  SGfxColor sColor;
  sColor.Set(255, 255, 255, 160);
  cDummy.SetColor(sColor);
  for (unsigned int i = 0; i < ceWindowCount; i++) {
    SRect rc;
    rc.SetPosSize(0, 0, RING_PART_SIZE, RING_PART_SIZE);
    cDummy.SetSource(rc);
    CDxQuad* pcQuad = m_acRings[i].AddDummy(&cDummy);
    pcQuad->SetPos(0.0f, 0.0f, 0.0f);
    pcQuad->SetAxes(CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f));
    pcQuad->SetSize(RING_SIZE, RING_SIZE);
    pcQuad->SetSizeRange(30.0f, 160.0f);
    pcQuad->SetSpin(PI_ABOUT / 6.0f);

    rc.SetPosSize(RING_PART_SIZE, 0, RING_PART_SIZE, RING_PART_SIZE);
    cDummy.SetSource(rc);
    pcQuad = m_acRings[i].AddDummy(&cDummy);
    pcQuad->SetPos(0.0f, 0.0f, 0.0f);
    pcQuad->SetAxes(CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f));
    pcQuad->SetSize(RING_SIZE, RING_SIZE);
    pcQuad->SetSpin(-PI_ABOUT / 6.0f);
    pcQuad->SetSizeRange(21.0f, 90.0f);

    rc.SetPosSize(0, RING_PART_SIZE, RING_PART_SIZE, RING_PART_SIZE);
    cDummy.SetSource(rc);
    pcQuad = m_acRings[i].AddDummy(&cDummy);
    pcQuad->SetPos(0.0f, 0.0f, 0.0f);
    pcQuad->SetAxes(CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f));
    pcQuad->SetSize(RING_SIZE, RING_SIZE);
    pcQuad->SetSpin(-PI_ABOUT / 3.0f);
    pcQuad->SetSizeRange(30.0f, 160.0f);
  }
}

// FUNCTION: AOA_2_8_0 0x557C60
// ?Draw@CDxTgtIcon@@QAEXPAUIDirect3DDevice7@@@Z
void CDxTgtIcon::Draw(IDirect3DDevice7* piDevice) {
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  CDxStageStates* pcStages = &m_pcTarget->m_cStageStates;
  pcStages->Set(0, D3DTSS_MINFILTER, D3DTFN_POINT);
  pcStages->Set(0, D3DTSS_MAGFILTER, D3DTFG_POINT);
  g_pcGfx->m_pcImageMgr->UnbindAll();
  g_cGfxList.DrawCount(piDevice, -1, 0, (DWORD)-1);
  for (unsigned int i = 0; i < m_cLists.GetCount(); i++) {
    CGfxList* pcList = &m_cLists[i];
    if (pcList->GetVertexCount()) {
      if (i == ceListIcons) {
        pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        pcStages->Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        pcStages->Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        pcStages->Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        pcStages->Set(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        Select(0);
      } else {
        pcStages->Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        pcStages->Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
      }
      pcList->Draw(piDevice, 0);
    }
  }
}
