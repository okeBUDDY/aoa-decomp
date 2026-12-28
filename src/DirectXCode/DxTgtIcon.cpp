#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTgtIcon.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxTgtIcon.cpp"
#endif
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
#include "TargetBase.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#define NUMBER_WIDTH 16
#define NUMBER_X 5  // half of a window's number at the end of a tail
#define NUMBER_Y 8
#define NUMBER_WAY 0.7f            // more tail in front of it for each window
#define ATTACKER_COLOR 0xFF0000u   // the bar over the player's own attacker
#define ATTACKER_OTHER_BLUE 0xFFu  // more for one that attacks others
#define TGTICON_BAR_GAP 4.0f       // from an attacker to the bar over it
#define MARKED_WINDOWS 4  // windows with a bracket of their own in the picture
#define SUBTARGET_BRACKET 4  // the bracket for a part of a ship
#define LEAD_WINDOWS 5
#define LEAD_ATTACKER_COLOR 255u, 0u, 0u
#define LEAD_NEAR_COLOR 100u, 100u, 100u
#define LEAD_FAR_COLOR 200u, 200u, 140u
#define MIN_TEXT_GAP 10  // from the middle of a target to the text below it
#define FOCUS_TEXT_GAP 7
#define FOCUS_CORNERS (2 * TRIANGLE_CORNERS)
// the tips of the focus' triangles, from the bracket's sides
#define FOCUS_INSET 14
#define FOCUS_SIZE 4.0f
#define IN_VIEW_COS 0.8f  // no arrow for what lies this near to the middle
#define ARROW_SIZE 5.0f
// a tail's length is the window's number and this much more
#define TAIL_START 0.3f
#define TAIL_STEP 1.6f
#define TAIL_POINTS 4u  // of the tail and the cross line at its end
#define TAIL_COLOR 0x33FFFFFFu
#define RING_COLOR 255u, 255u, 255u, 160u
#define RING_SIZE_RANGE 30.0f, 160.0f  // on the screen
#define INNER_RING_RANGE 21.0f, 90.0f
// How each part of the ring turns.
#define OUTER_RING_SPIN (PI_ABOUT / 6.0f)
#define INNER_RING_SPIN (-PI_ABOUT / 6.0f)
#define FAST_RING_SPIN (-PI_ABOUT / 3.0f)

#define ICON_TEXTURE "TgtIcons.tga"
#define ICON_TEXTURE_SIZE 256.0f
// the first row of the picture: a sign for each kind of ship
#define BLIP_SIZE 10
// the second: two parts of the aiming mark for each window
#define TARGET_MARK_SIZE 16
// the first column below: the left and right bracket of each window
#define BRACKET_HEIGHT 32
#define BRACKET_WIDTH 16
#define MARK_MARGIN 18
#define BAR_WIDTH 16  // over an attacker
#define TGTICON_BAR_HEIGHT 3
#define MAX_BAR_SHIP 21.0f  // only over ships that look smaller
#define MIN_BAR_DIST 12.0f
#define MAX_BAR_DIST 25.0f
#define CLOSE_LEAD_ALPHA 50u
#define NEAR_LEAD_ALPHA 150u
#define FAR_LEAD_ALPHA 200u
#define ARROW_ALPHA 0x88u
// half the axes of the ellipse that the arrows stand on
#define ARROW_WAY_X 96.0f
#define ARROW_WAY_Y 69.0f
#define ARROW_WAY_STEP 6  // more for each window
#define RING_SIZE 128.0f
#define RING_TEXTURE "ring128.tga"
#define RING_PART_SIZE 58  // a ring's picture has a part for each quad
#define PI_ABOUT 3.14f
#define LEAD_COLOR 0xB4FF8000u
#define LINE_FAR_COLOR 0x69373737u
#define LINE_NEAR_COLOR 0xCD9B9B9Bu
#define FOCUS_COLOR 0xFFA9FF98u
#define NEAR_LEAD 20.0f  // a lead this close to its mark fades

#if AOA_VERSION >= AOA_2_9_2
// The list of the rings' free places copies with memcpy from the start.
inline CVarArray<CIndexList<CDxPoster>::SFree>::CVarArray() {
  m_uCount = 0u;
  m_uFree = 0u;
  m_uGrowBy = 2u;
  m_pacList = NULL;
  m_bSimpleCopy = true;
}
inline CIndexList<CDxPoster>::CIndexList() : m_cPtrList(true) {
  m_cPtrList.SetGrowBy(INDEX_LIST_STEP);
  m_cFree.SetGrowBy(INDEX_LIST_STEP);
  m_uCurrent = (unsigned int)-1;
  SkipFirst(false);
}
#endif

// how a function keeps the first of its new vertices
#if AOA_VERSION >= AOA_2_9_2
typedef WORD VertexIndex;
#else
typedef int VertexIndex;
#endif

// the ring around target i; 2.9.2 has a list of them
#if AOA_VERSION >= AOA_2_9_2
#define TARGET_RING(i) (*m_cRings[i])
#define TARGET_RING_SLOT(i) (*m_cRings.GetSlot(i))
#else
#define TARGET_RING(i) m_acRings[i]
#define TARGET_RING_SLOT(i) m_acRings[i]
#endif

#define ROUND_FLOAT(x) ((float)((x) >= 0.0f ? (x) + 0.5 : (x) - 0.5))

// the distance of two points, the second by its parts
static inline float Distance(const CVector& rvVec, float fOtherX, float fOtherY,
                             float fOtherZ) {
  float fX = rvVec.x - fOtherX;
  float fY = rvVec.y - fOtherY;
  float fZ = rvVec.z - fOtherZ;
  return sqrtf(fX * fX + fY * fY + fZ * fZ);
}

// SYNTHETIC: AOA_2_8_0 0x5561B0
// $E
// SYNTHETIC: AOA_2_8_0 0x5561D0
// $E
// GLOBAL: AOA_2_8_0 0x607BD0
CGfxList g_cGfxList;

// FUNCTION: AOA_2_8_0 0x5561E0
// ??0CDxTgtIcon@@QAE@XZ
CDxTgtIcon::CDxTgtIcon() {
  m_pcTarget = NULL;
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_arcMarks[0].SetAll(0, 0, 0, 0);
  m_arcMarks[1].SetAll(0, 0, 0, 0);
  m_arcMarks[2].SetAll(0, 0, 0, 0);
  m_cLists.SetSize(ceListCount);
  m_cLists[ceListLines].SetupLines(false, true);
  m_cLists[ceListTriangles].Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_cLists[ceListIcons].Setup(VERTEX_SCREEN_COLOR_PICTURE);
  g_cGfxList.Setup(VERTEX_SCREEN_COLOR);
#if AOA_VERSION >= AOA_2_9_2
#line 63
  AOA_ASSERT(g_pcGfx);
  m_cRings.Add(new CDxPoster(g_pcGfx->GetVertexLists()));
  m_cRings.Add(new CDxPoster(g_pcGfx->GetVertexLists()));
  m_cRings.Add(new CDxPoster(g_pcGfx->GetVertexLists()));
#endif
}

// FUNCTION: AOA_2_8_0 0x556360
// ?Clear@SShotPrediction@@QAEXXZ
// SYNTHETIC: AOA_2_8_0 0x556380
// ??_GCDxTgtIcon@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x5563A0
// ??1CDxTgtIcon@@UAE@XZ
CDxTgtIcon::~CDxTgtIcon() {}

// Makes what is drawn over the ships in sight: points, brackets, aims and the
// arrows to targets out of sight.
// FUNCTION: AOA_2_8_0 0x556470
// ?Update@CDxTgtIcon@@QAEXPAV?$CLinkIDList@VCGfxLinkItem@@I@@PAV?$CVarArray@VCVector@@@@@Z
void CDxTgtIcon::Update(CShipMarkList* pcMarks, CVarArray<CVector>* pcPoints) {
  unsigned int i;
  for (i = 0u; i < m_cLists.GetCount(); i++) m_cLists[i].Empty();
  g_cGfxList.Empty();
  // a text for each target window, made once
  if (m_cTexts.GetCount() == 0u) {
    m_cTexts.SetSize(ceWindowCount);
    for (i = 0u; i < m_cTexts.GetCount(); i++) {
      CDxTextMgr* pcMgr = g_pcGfx->m_pcTextMgr;
      m_cTexts[i] =
          pcMgr->CreateText("0", DXFONT_BANK_GOTHIC, false, NUMBER_WIDTH);
    }
  }
  // the ship that is watched gets no marks
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  CGameShip* pcChased;
  if (pcSelf->m_bChaseTarget)
    pcChased = pcSelf->m_pcTarget;
  else
    memset(&pcChased, 0, sizeof(pcChased));
  DWORD dwChasedId = pcChased ? pcChased->m_dwNetId : 0u;
  for (CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode = pcMarks->m_pcLastNode;
       pcNode; pcNode = pcNode->m_pcPrev) {
    CGfxLinkItem* psMark = pcNode->m_pcItem;
#if AOA_VERSION >= AOA_2_9_2
    if (!psMark->m_pcShip || !g_pcWorld->IsVisible(psMark->m_pcShip)) continue;
#endif
    if (psMark->m_bInView) {
      SGfxPoint vPos;
      // a target gets a frame as large as it is, any other just a point
      if (psMark->m_iWindow >= 0) {
        SRect* prc = &m_arcMarks[psMark->m_iWindow];
        if (!psMark->m_pcGfxObj->GetScreenRect(prc, &vPos, &g_pcGfx->m_cView))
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
      if (psMark->m_iWindow >= 0 && dwChasedId == 0u)
        AddBrackets(psMark, &vPos);
      if (psMark->m_sLead.m_iResult != SShotPrediction::SHOT_NONE &&
          dwChasedId == 0u)
        AddLead(psMark, &vPos);
      if (psMark->m_pcShip->m_dwLastAttacker) AddAttacker(psMark, &vPos);
    }
    if (psMark->m_iWindow >= 0 && psMark->m_pcShip->m_dwNetId != dwChasedId)
      AddArrow(psMark);
  }
  // a part of a large ship that is aimed at: turning rings around it
  CAOATarget* pcTargets = g_pcWorld->m_pcTargets;
  for (i = 0u; i < ceWindowCount; i++) {
    CGameShip* pcShip = pcTargets->GetEntry((BYTE)i);
    bool bShown = false;
#if AOA_VERSION >= AOA_2_9_2
    if (pcShip && g_pcWorld->IsVisible(pcShip) &&
        pcShip->m_pcSceneObj->m_iObjClass == OBJCLASS_CAPSHIP) {
#else
    if (pcShip && pcShip->m_pcSceneObj->m_iObjClass == OBJCLASS_CAPSHIP) {
#endif
      CShipSystem* pcSystem = pcTargets->m_cWindows[(BYTE)i]->GetSystem();
      if (pcSystem) {
        CGfxItemBase* pcItem = (CGfxItemBase*)pcSystem->GetLinkByData(
            CGfxItemBase::ceLinkGfxItemBase);
        if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy) {
          CPlayer* pcOwn = g_pcWorld->GetSelf();
          CDx7Api::SView* psView = &g_pcGfx->m_cView;
          CDxPoster* pcRing = &TARGET_RING(i);
          pcRing->Update(psView, pcItem->GetWorldMatrix());
          // and where to aim to hit it
          m_asLeads[i].Clear();
          CShipSystemManager* pcSystems =
              (CShipSystemManager*)pcOwn->m_pcSceneObj;
          CGfxItemBase* pcOwnItem = pcOwn->m_pcGfxObj;
          m_cPredictor.Predict(&m_asLeads[i], pcOwnItem, pcItem,
                               (float)pcSystems->UpdateMuzzleSpeed());
          CVector vPos = *(CVector*)pcItem->GetWorldPos();
          vPos -= g_pcGfx->m_cView.GetPos();
          ((CFrame*)&g_pcGfx->m_cView.m_cFrame.m_vRight)->TransformBack(&vPos);
          float fZoom = m_pcTarget->m_fViewDist / vPos.z;
          vPos.x *= fZoom;
          vPos.y *= fZoom;
          vPos.x += (int)m_pcTarget->m_pcTarget->m_dwSurfWidth >> 1;
          vPos.y = ((int)m_pcTarget->m_pcTarget->m_dwSurfHeight >> 1) - vPos.y;
          AddLead(&m_asLeads[i], i, LEAD_COLOR, (SGfxPoint*)&vPos);
          bShown = true;
        }
      }
    }
    TARGET_RING(i).Show(0u, bShown);
    TARGET_RING(i).Show(1u, bShown);
    TARGET_RING(i).Show(2u, bShown);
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
    DWORD dwColor = ATTACKER_COLOR +
                    (g_pcWorld->GetSelf()->m_dwNetId != pcShip->m_dwLastAttacker
                         ? ATTACKER_OTHER_BLUE
                         : 0u);
    WORD wFirst = g_cGfxList.AddRect(true);
    float fTop = pvPos->y - fSize - TGTICON_BAR_GAP;
    float fY = ROUND_FLOAT(fTop);
    float fX = ROUND_FLOAT(pvPos->x);
    int iY = (int)fY;
    int iX = (int)fX - BAR_WIDTH / 2;
    SRect rc(iX, iY, iX + BAR_WIDTH, iY + TGTICON_BAR_HEIGHT);
    g_cGfxList.SetPosition(wFirst, &rc, 0.0f, 1.0f);
    g_cGfxList.SetColor(wFirst, RECT_CORNERS, dwColor | COLOR_OPAQUE);
  }
}

// FUNCTION: AOA_2_8_0 0x556AB0
// ?AddDot@CDxTgtIcon@@QAEXPAVCGfxLinkItem@@PAUSGfxPoint@@@Z
void CDxTgtIcon::AddDot(CGfxLinkItem* psMark, SGfxPoint* pvPos) {
  CGfxList* pcIcons = &m_cLists[ceListIcons];
  VertexIndex iFirst = pcIcons->AddVertices(RECT_CORNERS, true);
  WORD* pwIndices = pcIcons->AddIndices(INDICES_PER_RECT, true);
  SGfxColor sColor = g_cDispMgr.m_cInfos[psMark->m_pcShip->m_iDisposition]
                         .m_asColors[DISPCOLOR_PLAIN]
                         .m_sColor;
  pcIcons->SetColor(iFirst, RECT_CORNERS, sColor.GetARGB());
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
  VertexIndex iLine = pcLines->AddVertices(2u, true);
  WORD* pwIndices = pcLines->AddIndices(2u, true);
  pwIndices[0] = iLine;
  pwIndices[1] = iLine + 1;
  pcLines->SetColor(iLine + 1, 1, LINE_FAR_COLOR);
  pcLines->SetColor(iLine, 1, LINE_NEAR_COLOR);
  pcLines->SetVertexRHW(iLine, pvPos->x, pvPos->y, 0.0f, 1.0f);
  pcLines->SetVertexRHW(iLine + 1, rvLead.x, rvLead.y, 0.0f, 1.0f);
}

// Marks where to aim to hit a ship, with a line from the ship to that place.
// FUNCTION: AOA_2_8_0 0x556C00
// ?AddLead@CDxTgtIcon@@QAEXPAVCGfxLinkItem@@PAUSGfxPoint@@@Z
void CDxTgtIcon::AddLead(CGfxLinkItem* psMark, SGfxPoint* pvPos) {
  if (psMark->m_pcGfxObj &&
      psMark->m_pcGfxObj->m_eType == CGfxItemBase::ceTypeDummy)
    return;
  if (psMark->m_sLead.m_iResult == SShotPrediction::SHOT_NONE ||
      psMark->m_sLead.m_iResult == SShotPrediction::SHOT_FAR)
    return;
  if (psMark->m_iWindow < 0 || psMark->m_iWindow >= LEAD_WINDOWS) return;
  CGfxList* pcIcons = &m_cLists[ceListIcons];
  // two pictures on top of each other: one tells how near, the other friend or
  // foe
  for (unsigned int i = 0u; i < 2u; i++) {
    WORD wFirst = pcIcons->AddRect(true);
    bool bNear = psMark->m_sLead.m_iResult == SShotPrediction::SHOT_NEAR;
    SGfxColor sColor;
    if (psMark->m_pcShip->m_dwLastAttacker)
      sColor.SetRGB(LEAD_ATTACKER_COLOR);
    else if (i)
      sColor = g_cDispMgr.m_cInfos[psMark->m_pcShip->m_iDisposition]
                   .m_asColors[bNear ? DISPCOLOR_DARK : DISPCOLOR_PLAIN]
                   .m_sColor;
    else if (psMark->m_sLead.m_iResult == SShotPrediction::SHOT_NEAR)
      sColor.SetRGB(LEAD_NEAR_COLOR);
    else
      sColor.SetRGB(LEAD_FAR_COLOR);
    if (Distance(psMark->m_sLead.m_vScreen, pvPos->x, pvPos->y,
                 psMark->m_sLead.m_vScreen.z) < NEAR_LEAD)
      sColor.m_ucAlpha = CLOSE_LEAD_ALPHA;
    else
      sColor.m_ucAlpha = bNear ? NEAR_LEAD_ALPHA : FAR_LEAD_ALPHA;
    pcIcons->SetColor(wFirst, RECT_CORNERS, sColor.GetARGB());
    SRect rcFrom;
    int iLeft = i * TARGET_MARK_SIZE;
    if (psMark->m_iWindow >= 0)
      iLeft += psMark->m_iWindow * (2 * TARGET_MARK_SIZE);
    rcFrom.SetAll(iLeft, TARGET_MARK_SIZE, iLeft + (TARGET_MARK_SIZE - 1),
                  2 * TARGET_MARK_SIZE - 1);
    pcIcons->SetTexRect(wFirst, 0, &rcFrom, ICON_TEXTURE_SIZE,
                        ICON_TEXTURE_SIZE);
    int iY = (int)psMark->m_sLead.m_vScreen.y - TARGET_MARK_SIZE / 2;
    int iX = (int)psMark->m_sLead.m_vScreen.x - TARGET_MARK_SIZE / 2;
    SRect rc;
    rc.SetAll(iX, iY, iX + (TARGET_MARK_SIZE - 1), iY + (TARGET_MARK_SIZE - 1));
    pcIcons->SetPosition(wFirst, &rc, 0.0f, 1.0f);
  }
  // and a line from the ship to it
  AddLeadLine(&m_cLists[ceListLines], pvPos, psMark->m_sLead.m_vScreen);
}

// The same for a part of a ship.
// FUNCTION: AOA_2_8_0 0x556EA0
// ?AddLead@CDxTgtIcon@@QAEXPAUSShotPrediction@@HKPAUSGfxPoint@@@Z
void CDxTgtIcon::AddLead(SShotPrediction* psLead, int iWindow, DWORD dwColor,
                         SGfxPoint* pvPos) {
  if (psLead->m_iResult == SShotPrediction::SHOT_NONE ||
      psLead->m_iResult == SShotPrediction::SHOT_FAR)
    return;
  CGfxList* pcIcons = &m_cLists[ceListIcons];
  for (unsigned int i = 0u; i < 2u; i++) {
    WORD wFirst = pcIcons->AddRect(true);
    if (Distance(psLead->m_vScreen, pvPos->x, pvPos->y, psLead->m_vScreen.z) <
        NEAR_LEAD)
      dwColor |= (DWORD)CLOSE_LEAD_ALPHA << ALPHA_SHIFT;
    else if (psLead->m_iResult == SShotPrediction::SHOT_NEAR)
      dwColor |= (DWORD)NEAR_LEAD_ALPHA << ALPHA_SHIFT;
    pcIcons->SetColor(wFirst, RECT_CORNERS, dwColor);
    SRect rcFrom;
    rcFrom.left = iWindow * (2 * TARGET_MARK_SIZE) + i * TARGET_MARK_SIZE;
    rcFrom.right = rcFrom.left + (TARGET_MARK_SIZE - 1);
    rcFrom.top = TARGET_MARK_SIZE;
    rcFrom.bottom = 2 * TARGET_MARK_SIZE - 1;
    pcIcons->SetTexRect(wFirst, 0, &rcFrom, ICON_TEXTURE_SIZE,
                        ICON_TEXTURE_SIZE);
    int iY = (int)psLead->m_vScreen.y - TARGET_MARK_SIZE / 2;
    int iX = (int)psLead->m_vScreen.x - TARGET_MARK_SIZE / 2;
    SRect rc;
    rc.SetAll(iX, iY, iX + (TARGET_MARK_SIZE - 1), iY + (TARGET_MARK_SIZE - 1));
    pcIcons->SetPosition(wFirst, &rc, 0.0f, 1.0f);
  }
  AddLeadLine(&m_cLists[ceListLines], pvPos, psLead->m_vScreen);
}

// Puts brackets around the target of a window.
// FUNCTION: AOA_2_8_0 0x557080
// ?AddBrackets@CDxTgtIcon@@QAEXPAVCGfxLinkItem@@PAUSGfxPoint@@@Z
void CDxTgtIcon::AddBrackets(CGfxLinkItem* psMark, SGfxPoint* pvPos) {
  CGfxItemBase* pcItem = psMark->m_pcGfxObj;
  if (pcItem && pcItem->m_eType == CGfxItemBase::ceTypeDummy) return;
  if (psMark->m_iWindow < 0 || psMark->m_iWindow >= MARKED_WINDOWS) return;
  CGfxList* pcIcons = &m_cLists[ceListIcons];
  DWORD dwColor = g_cDispMgr.m_cInfos[psMark->m_pcShip->m_iDisposition]
                      .m_asColors[DISPCOLOR_PLAIN]
                      .m_sColor.GetARGB();
  SRect& rrcMark = m_arcMarks[psMark->m_iWindow];
  // each window has its own form of brackets, a part of a ship another one
  int iWindow = psMark->m_iWindow;
  if (pcItem != psMark->m_pcShip->m_pcGfxObj) iWindow = SUBTARGET_BRACKET;
  iWindow++;
  if (rrcMark.bottom - pvPos->y < (float)MIN_TEXT_GAP)
    rrcMark.bottom = (int)pvPos->y + MIN_TEXT_GAP;
  SRect rcFrom, rc;
  // left and right
  for (WORD i = 0u; i < 2u; i++) {
    WORD wFirst = pcIcons->AddRect(true);
    pcIcons->SetColor(wFirst, RECT_CORNERS, dwColor);
    if (i == 0u) {
      rcFrom.SetAll(0, iWindow * BRACKET_HEIGHT, BRACKET_WIDTH - 1,
                    iWindow * BRACKET_HEIGHT + (BRACKET_HEIGHT - 1));
      int iY = (int)pvPos->y - BRACKET_HEIGHT / 2;
      rc.left = rrcMark.left;
      rc.right = rc.left + (BRACKET_WIDTH - 1);
      rc.top = iY;
      rc.bottom = iY + (BRACKET_HEIGHT - 1);
    } else if (i == 1u) {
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
  // two triangles that point at the target of the window in use
  if (psMark->m_bFocus) {
    rrcMark.bottom += FOCUS_TEXT_GAP;
    CGfxList* pcTriangles = &m_cLists[ceListTriangles];
    VertexIndex iFirst = pcTriangles->AddVertices(FOCUS_CORNERS, true);
    WORD* pwIndices = pcTriangles->AddIndices(INDICES_PER_RECT, true);
    for (WORD i = 0u; i < FOCUS_CORNERS; i++) pwIndices[i] = iFirst + i;
    pcTriangles->SetColor(iFirst, FOCUS_CORNERS, FOCUS_COLOR);
    CVector vAt;
    vAt.x = (float)(rrcMark.right - FOCUS_INSET);
    vAt.y = pvPos->y;
    pcTriangles->SetVertexRHW(iFirst, vAt.x, vAt.y, 0.0f, 1.0f);
    vAt.x += FOCUS_SIZE;
    float fTop = vAt.y - FOCUS_SIZE;
    pcTriangles->SetVertexRHW(iFirst + 1, vAt.x, fTop, 0.0f, 1.0f);
    float fBottom = vAt.y + FOCUS_SIZE;
    pcTriangles->SetVertexRHW(iFirst + 2, vAt.x, fBottom, 0.0f, 1.0f);
    vAt.x = (float)(rrcMark.left + FOCUS_INSET);
    pcTriangles->SetVertexRHW(iFirst + 3, vAt.x, vAt.y, 0.0f, 1.0f);
    vAt.x -= FOCUS_SIZE;
    pcTriangles->SetVertexRHW(iFirst + 4, vAt.x, fBottom, 0.0f, 1.0f);
    pcTriangles->SetVertexRHW(iFirst + 5, vAt.x, fTop, 0.0f, 1.0f);
  }
}

// Adds an arrow that points to a target beside the view or behind.
// FUNCTION: AOA_2_8_0 0x5573B0
// ?AddArrow@CDxTgtIcon@@QAEXPAVCGfxLinkItem@@@Z
void CDxTgtIcon::AddArrow(CGfxLinkItem* psMark) {
  CGfxObj* pcGfxObj = psMark->m_pcShip->m_pcGfxObj;
  int iWindow = psMark->m_iWindow;
  if (iWindow < 0 || iWindow >= ceWindowCount) return;
  if (((CGfxItemBase*)pcGfxObj)->m_fEdgeCos >= IN_VIEW_COS) return;
  SGfxPoint vStep;
  SGfxPoint vEnd;
  VertexIndex iFirst;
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
    iFirst = pcTriangles->AddVertices(TRIANGLE_CORNERS, true);
    pwIndices = pcTriangles->AddIndices(TRIANGLE_CORNERS, true);
    CGameShip* pcShip = psMark->m_pcShip;
    dwColor = g_cDispMgr.m_cInfos[pcShip->m_iDisposition]
                  .m_asColors[DISPCOLOR_PLAIN]
                  .m_sColor.GetARGB();
    dwColor = (dwColor & COLOR_RGB_MASK) | (ARROW_ALPHA << ALPHA_SHIFT);
    pwIndices[0] = iFirst;
    pwIndices[1] = iFirst + 1;
    pwIndices[2] = iFirst + 2;
    pcTriangles->SetColor(iFirst, TRIANGLE_CORNERS, dwColor);
    vOn.x = fX;
    vOn.y = fX * fSlope;
    float fLen = sqrtf((vWay.x * vWay.x) + (vWay.y * vWay.y));
    vStep.Set((vWay.x * ARROW_SIZE) / fLen, (vWay.y * ARROW_SIZE) / fLen);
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
    iFirst = pcLines->AddVertices(TAIL_POINTS, true);
    pwIndices = pcLines->AddIndices(TAIL_POINTS, true);
    float fTail = psMark->m_iWindow + TAIL_START;
    vEnd.Set(vMid.x - (fTail * vStep.x * TAIL_STEP),
             vMid.y - (fTail * vStep.y * TAIL_STEP));
    pcLines->SetColor(iFirst, TAIL_POINTS, TAIL_COLOR);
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
    for (WORD i = 0u; i < TAIL_POINTS; i++) pwIndices[i] = iFirst + i;
  }
  {
    float fText = psMark->m_iWindow * NUMBER_WAY;
    POINT pt;
    pt.x = (int)(fText * vStep.x + vEnd.x) - NUMBER_X;
    pt.y = (int)(fText * vStep.y + vEnd.y) - NUMBER_Y;
    g_pcGfx->m_pcTextMgr->PlaceNumber(
        0, m_cTexts[psMark->m_iWindow], psMark->m_iWindow + 1,
        dwColor | COLOR_OPAQUE, NUMBER_WIDTH, &pt, true, DXTEXT_LEFT);
  }
}

// Says where to draw, and makes the rings that turn around a part of a ship.
// FUNCTION: AOA_2_8_0 0x5577B0
// ?SetTarget@CDxTgtIcon@@QAEXPAVCDx3DSurface@@@Z
void CDxTgtIcon::SetTarget(CDx3DSurface* pcTarget) {
#line LINE_IN(775, 775, 789)
  AOA_ASSERT(pcTarget);
  m_pcTarget = pcTarget;
  SetTexture(ICON_TEXTURE, true);
  float fViewDist = pcTarget->m_fViewDist;
  int iHeight = pcTarget->m_pcTarget->m_dwSurfHeight;
  int iWidth = pcTarget->m_pcTarget->m_dwSurfWidth;
  m_cPredictor.SetView((float)iWidth, (float)iHeight, fViewDist);

  // the rings around a part of a ship: how they are drawn
  CGfxDummy cDummy;
  CDxStageStates::MakeList((CVarArray<SMeshState>*)&cDummy.m_cStageStates[0u],
                           true, true, true, true);
  CDxRenderStates::MakeList((CVarArray<SMeshState>*)&cDummy.m_cStates, true,
                            true, 0.0f);
  cDummy.SetState(D3DRENDERSTATE_ZENABLE, FALSE);
  cDummy.SetState(D3DRENDERSTATE_LIGHTING, FALSE);
  cDummy.SetImage(RING_TEXTURE);
  cDummy.SetTurns(true);
  cDummy.SetUpright(true);
  SGfxColor sColor;
  sColor.Set(RING_COLOR);
  cDummy.SetColor(sColor);
  // three for each window, each from its part of the texture and with its own
  // spin
  for (unsigned int i = 0u; i < ceWindowCount; i++) {
    SRect rc;
    rc.SetPosSize(0, 0, RING_PART_SIZE, RING_PART_SIZE);
    cDummy.SetSource(rc);
    CDxQuad* pcQuad = TARGET_RING_SLOT(i).AddDummy(&cDummy);
    pcQuad->SetPos(0.0f, 0.0f, 0.0f);
    pcQuad->SetAxes(CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f));
    pcQuad->SetSize(RING_SIZE, RING_SIZE);
    pcQuad->SetSizeRange(RING_SIZE_RANGE);
    pcQuad->SetSpin(OUTER_RING_SPIN);

    rc.SetPosSize(RING_PART_SIZE, 0, RING_PART_SIZE, RING_PART_SIZE);
    cDummy.SetSource(rc);
    pcQuad = TARGET_RING_SLOT(i).AddDummy(&cDummy);
    pcQuad->SetPos(0.0f, 0.0f, 0.0f);
    pcQuad->SetAxes(CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f));
    pcQuad->SetSize(RING_SIZE, RING_SIZE);
    pcQuad->SetSpin(INNER_RING_SPIN);
    pcQuad->SetSizeRange(INNER_RING_RANGE);

    rc.SetPosSize(0, RING_PART_SIZE, RING_PART_SIZE, RING_PART_SIZE);
    cDummy.SetSource(rc);
    pcQuad = TARGET_RING_SLOT(i).AddDummy(&cDummy);
    pcQuad->SetPos(0.0f, 0.0f, 0.0f);
    pcQuad->SetAxes(CVector(1.0f, 0.0f, 0.0f), CVector(0.0f, 1.0f, 0.0f));
    pcQuad->SetSize(RING_SIZE, RING_SIZE);
    pcQuad->SetSpin(FAST_RING_SPIN);
    pcQuad->SetSizeRange(RING_SIZE_RANGE);
  }
}

// FUNCTION: AOA_2_8_0 0x557C60
// ?Draw@CDxTgtIcon@@QAEXPAUIDirect3DDevice7@@@Z
void CDxTgtIcon::Draw(IDirect3DDevice7* piDevice) {
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  CDxStageStates* pcStages = &m_pcTarget->m_cStageStates;
  pcStages->Set(0u, D3DTSS_MINFILTER, D3DTFN_POINT);
  pcStages->Set(0u, D3DTSS_MAGFILTER, D3DTFG_POINT);
  g_pcGfx->m_pcImageMgr->UnbindAll();
  g_cGfxList.DrawCount(piDevice, -1, 0, (DWORD)-1);
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++) {
    CGfxList* pcList = &m_cLists[i];
    if (pcList->GetVertexCount()) {
      if (i == ceListIcons) {
        pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
        pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        pcStages->Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
        Select(0u);
      } else {
        pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
        pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
      }
      pcList->Draw(piDevice, 0u);
    }
  }
}

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x4FDD50
// ??0SShotPrediction@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x4FF840
// ??1?$_Tree@VCStr@@U?$pair@$$CBVCStr@@K@std@@U_Kfn@?$map@VCStr@@KU?$less@VCStr@@@std@@V?$allocator@K@3@@3@U?$less@VCStr@@@3@V?$allocator@K@3@@std@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x4FF930
// ??1?$CIndexList@VCDxPoster@@@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x4FFA00
// ?Add@?$CIndexList@VCDxPoster@@@@QAEPAVCDxPoster@@PAV2@PAI@Z
// TEMPLATE: AOA_2_9_2 0x4FFBA0
// ?SkipFirst@?$CIndexList@VCDxPoster@@@@QAEX_N@Z
// SYNTHETIC: AOA_2_9_2 0x4FFB60
// ??_GCDxPoster@@QAEPAXI@Z

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x4FDD90
// ??1CDxTgtIcon@@UAE@XZ

// here and not in the header, where one more name turns functions of other
// files
#if AOA_VERSION >= AOA_2_9_2
typedef char CDxTgtIconSizeCheck[sizeof(CDxTgtIcon) == 0x1A0u ? 1 : -1];
#else
typedef char CDxTgtIconSizeCheck[sizeof(CDxTgtIcon) == 0x344u ? 1 : -1];
#endif
