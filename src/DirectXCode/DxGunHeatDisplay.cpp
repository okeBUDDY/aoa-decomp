#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxGunHeatDisplay.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxGunHeatDisplay.cpp"
#endif
// The round heat gauges of the guns (original:
// D:\dv\aoa\src\DirectXCode\DxGunHeatDisplay.cpp, 0x52FD60-0x5316FB).
#if AOA_VERSION >= AOA_2_8_2
#include <time.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#include <math.h>
#include "DxGunHeatDisplay.hpp"
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete can't throw
#endif
#include "AoAAssert.hpp"
#include "AoA_ShipSystem.hpp"
#include "Dx7Api.hpp"
#include "GunSystemData.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#define GAUGE_WIDTH 22
#define DISC_SEGMENTS 28  // of the disc and the ring
#define OFF_DISC_GRAY 0x55u
#define OFF_RING_GRAY 0x37u
#define GAUGE_TEXT_COLOR 0x964870BBu
#define MOVED_COLOR 0x963C7ACEu    // after the first move
#define CHARGED_INNER 0x505079D4u  // the ring as far as the gun is charged
#define CHARGED_OUTER 0x968585ADu
#define EMPTY_INNER 0x1E8E7212u
#define EMPTY_OUTER 0x6E8E7212u
#define DISC_ALPHA 0x5Au
// the disc's color at half the heat; from blue to it, then to red
#define HALF_HEAT_RED 164
#define HALF_HEAT_GREEN 162
#define HALF_HEAT_BLUE 114
#define NO_GUN (-2)
#define GAUGE_TEXT_FONT DXFONT_SMALLEST
#define TEXT_LENGTH 32
#define GAUGE_STEP 2.5f  // from one gauge to the next, in radii
#define EMPTY_HEIGHT 10
#define INNER_RADIUS 7.0f
#define RING_WIDTH 3.0f
#define RING_GAP 1.0f
#define FIRST_GAUGE_POS 100.0f, 300.0f
#define MAX_SLICE_ALPHA 0xBEu

// FUNCTION: AOA_2_8_0 0x52FD60
// ??0CDxGunHeatDisplay@@QAE@XZ
CDxGunHeatDisplay::CDxGunHeatDisplay() {
  m_pcSystems = NULL;
  SetSizable(false, false);
  m_bRedrawOnFocus = false;
  m_bTakesMouse = false;
  m_cText.Set("GunDisplay");
}

// SYNTHETIC: AOA_2_8_0 0x52FE30
// ??_GCDxGunHeatDisplay@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x52FE50
// ??1CDxGunHeatDisplay@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x530050
// ?OnUnlink@CDxGunHeatDisplay@@UAEXKK_N@Z
void CDxGunHeatDisplay::OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                                 bool bByPartner) {
  m_pcSystems = NULL;
  m_cGauges.RemoveAll();
}

// one below the other from the top left of the window
inline void CDxGunHeatDisplay::PlaceGauges() {
  CVector vPos;
  vPos = CVector((float)m_rcWin.left, (float)m_rcWin.top, 0.0f);
  for (CLinkIDNode<CDxGunHeat, unsigned int>* pcNode = m_cGauges.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CDxGunHeat* pcGauge = pcNode->m_pcItem;
    float fRadius = pcGauge->GetRadius();
    pcGauge->SetPos(vPos.x + fRadius, vPos.y + fRadius);
    vPos.y += fRadius * GAUGE_STEP;
  }
}

// FUNCTION: AOA_2_8_0 0x530110
// ?MoveBy@CDxGunHeatDisplay@@UAE_NHH_N@Z
bool CDxGunHeatDisplay::MoveBy(int iX, int iY, bool bForce) {
  bool bMoved = CGfxWinBase::MoveBy(iX, iY, bForce);
  if (bMoved) {
    PlaceGauges();
    UpdateGauges();
  }
  return bMoved;
}

bool CDxGunHeatDisplay::DrawBackground() {
  return CGfxWinBase::DrawBackground();
}

bool CDxGunHeatDisplay::DrawContent() { return CGfxWinBase::DrawContent(); }

// FUNCTION: AOA_2_8_0 0x530220
// ?SetSystems@CDxGunHeatDisplay@@QAEXPAVCShipSystemManager@@@Z
void CDxGunHeatDisplay::SetSystems(CShipSystemManager* pcSceneObj) {
#line 84
  AOA_ASSERT(pcSceneObj);
  if (m_pcSystems) Unlink(m_pcSystems, true);
  Link(pcSceneObj, 1u, true);
  m_pcSystems = pcSceneObj;

  int iHeight = 0;
  for (CShipSystem* pcSystem = m_pcSystems->Get(ANY_SYSTEM); pcSystem;
       pcSystem = m_pcSystems->GetNext()) {
    if (pcSystem->IsGunSystem()) {
      CDxGunHeat* pcGauge = m_cGauges.AddNode()->m_pcItem;
      iHeight += ROUND(pcGauge->GetRadius() * GAUGE_STEP);
    }
  }
  SetSize(GAUGE_WIDTH, iHeight ? iHeight : EMPTY_HEIGHT, true);
  PlaceGauges();
  UpdateGauges();
}

// FUNCTION: AOA_2_8_0 0x530500
// ?UpdateGauges@CDxGunHeatDisplay@@QAEXXZ
void CDxGunHeatDisplay::UpdateGauges() {
  if (m_pcSystems) {
    CLinkIDNode<CDxGunHeat, unsigned int>* pcNode = m_cGauges.m_pcFirstNode;
    for (CShipSystem* pcSystem = m_pcSystems->Get(ANY_SYSTEM);
         pcSystem && pcNode; pcSystem = m_pcSystems->GetNext()) {
      if (pcSystem->IsGunSystem()) {
        pcNode->m_pcItem->Update((CGunSystemData*)pcSystem);
        pcNode = pcNode->m_pcNext;
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x530560
// ?DrawGauges@CDxGunHeatDisplay@@QAEXPAUIDirect3DDevice7@@@Z
void CDxGunHeatDisplay::DrawGauges(IDirect3DDevice7* piDevice) {
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
  g_pcGfx->GetImageMgr()->UnbindAll();
  CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
  pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  for (CLinkIDNode<CDxGunHeat, unsigned int>* pcNode = m_cGauges.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext)
    pcNode->m_pcItem->Draw(piDevice);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
}

// FUNCTION: AOA_2_8_0 0x530630
// ??0CDxGunHeat@@QAE@XZ
CDxGunHeat::CDxGunHeat()
    : m_cOuterEdge(true), m_cDiscEdge(true), m_cInnerEdge(true) {
  m_cDisc.Setup(true, true, false, 0u);
  m_cRing.SetupStrip(true, true, false, 0u);
  m_iHeat = -1;
  m_iCharge = -1;
  m_dwText = 0u;
  m_iSegments = DISC_SEGMENTS;
  m_fInner = INNER_RADIUS;
  m_fGap = RING_GAP;
  m_fWidth = RING_WIDTH;
  Build();
  m_vPos.Set(-1.0f, -1.0f, 0.0f);
  SetPos(FIRST_GAUGE_POS);
}

// FUNCTION: AOA_2_8_0 0x530770
// ??1CDxGunHeat@@QAE@XZ
CDxGunHeat::~CDxGunHeat() {
  if (g_pcGfx && m_dwText) g_pcGfx->m_pcTextMgr->RemoveText(m_dwText);
  m_dwText = 0u;
}

// FUNCTION: AOA_2_8_0 0x5308B0
// ?Build@CDxGunHeat@@QAEXXZ
void CDxGunHeat::Build() {
  int iDiscVertices = m_iSegments + 2;
  unsigned int uDisc = m_cDisc.AddVertices(m_iSegments + 2, false);
  unsigned int uRing = m_cRing.AddVertices(m_iSegments * 2 + 2, false);
  int iIndices = m_iSegments * TRIANGLE_CORNERS;
  WORD* pwIndex = m_cDisc.AddIndices(iIndices, false);
  WORD i;
  for (i = 0u; i < iIndices; i++) {
    // each triangle starts at the center
    WORD wCorner = i % TRIANGLE_CORNERS;
    if (wCorner == 0u)
      *pwIndex++ = 0u;
    else
      *pwIndex++ = i / TRIANGLE_CORNERS - wCorner + TRIANGLE_CORNERS;
  }

  int iQuarter = m_iSegments >> 2;
  float fStep = MATRIX_PI / (iQuarter * 2.0f);
#if AOA_VERSION >= AOA_2_9_2
  int iPoints = iQuarter + 1;
#else
#define iPoints (iQuarter + 1)
#endif
  m_cDiscEdge.SetSimpleCopy(true);
  m_cDiscEdge.SetSize(iPoints);
  m_cInnerEdge.SetSimpleCopy(true);
  m_cInnerEdge.SetSize(iPoints);
  m_cOuterEdge.SetSimpleCopy(true);
  m_cOuterEdge.SetSize(iPoints);
  float fRadius = GetRadius();
  float fAngle = 0.0f;
#if AOA_VERSION >= AOA_2_9_2
  for (i = 0u; i < m_cDiscEdge.m_uCount; i++) {
#else
  for (i = 0u; i < m_cDiscEdge.GetCount(); i++) {
#endif
    float fSin = (float)sin(fAngle);
    float fCos = (float)cos(fAngle);
    m_cDiscEdge[i].x = fSin * m_fInner;
    m_cDiscEdge[i].y = fCos * m_fInner;
    m_cInnerEdge[i].x = (m_fInner + m_fGap) * fSin;
    m_cInnerEdge[i].y = (m_fInner + m_fGap) * fCos;
    m_cOuterEdge[i].x = fSin * fRadius;
    m_cOuterEdge[i].y = fCos * fRadius;
    fAngle += fStep;
  }

  float* pfDisc = m_cDisc.GetVertex(uDisc);
  float* pfRing = m_cRing.GetVertex(uRing);
  WORD wDiscStride = m_cDisc.GetStride();
  WORD wRingStride = m_cRing.GetStride();
  for (i = 0u; i < iDiscVertices; i++) {
#if AOA_VERSION >= AOA_2_9_2
    WORD wAt = i * wDiscStride;
    pfDisc[wAt + 2u] = 0.0f;
    pfDisc[wAt + POSITION_FLOATS] = 1.0f;
#else
    pfDisc[(WORD)(i * wDiscStride) + 2u] = 0.0f;
    pfDisc[(WORD)(i * wDiscStride) + POSITION_FLOATS] = 1.0f;
#endif
  }
  for (i = 0u; i < m_cRing.GetVertexCount(); i++) {
    pfRing[(WORD)(i * wRingStride) + 2u] = 0.0f;
    pfRing[(WORD)(i * wRingStride) + POSITION_FLOATS] = 1.0f;
  }
}

// a point of a quarter circle
static inline CVector& GetPoint(CVarArray<CVector>& rcEdge, int iPoint) {
  unsigned int uPoint = iPoint;
  return rcEdge[uPoint];
}

// FUNCTION: AOA_2_8_0 0x530B60
// ?SetPos@CDxGunHeat@@QAEXMM@Z
void CDxGunHeat::SetPos(float fX, float fY) {
  if (fX == m_vPos.x && fY == m_vPos.y) return;
  m_vPos.Set(fX, fY, 0.0f);
  if (m_dwText && g_pcGfx) {
    POINT ptText;
    ptText.x = (int)(GetRadius() + m_vPos.x + 2.0f);
    ptText.y = (int)m_vPos.y - GAUGE_TEXT_RISE;
    g_pcGfx->m_pcTextMgr->PlaceText(0, m_dwText, NULL, MOVED_COLOR,
                                    TEXT_SIZE_UNUSED, &ptText, false,
                                    DXTEXT_LEFT);
  }

  float* pfDisc = m_cDisc.GetVertex(0u);
  WORD wDiscSkip = m_cDisc.GetStride() - 2u;
  WORD wRingSkip = m_cRing.GetStride() - 2u;
  WORD wQuarter = m_iSegments >> 2;

  float* pfRing = m_cRing.GetVertex(0u);
#define PUT_POINT(pf, wSkip, fPointX, fPointY) \
  *pf++ = fPointX;                             \
  *pf = fPointY;                               \
  pf += wSkip + 1

  int i;
  CVector& rvCenter = m_vPos;
  PUT_POINT(pfDisc, wDiscSkip, rvCenter.x, rvCenter.y);
  for (i = 0; i < wQuarter; i++) {
    PUT_POINT(pfRing, wRingSkip, m_vPos.x - GetPoint(m_cOuterEdge, i).x,
              m_vPos.y - GetPoint(m_cOuterEdge, i).y);
    PUT_POINT(pfRing, wRingSkip, m_vPos.x - GetPoint(m_cInnerEdge, i).x,
              m_vPos.y - GetPoint(m_cInnerEdge, i).y);
    PUT_POINT(pfDisc, wDiscSkip, m_vPos.x - GetPoint(m_cDiscEdge, i).x,
              m_vPos.y - GetPoint(m_cDiscEdge, i).y);
  }
  for (i = wQuarter; i > 0; i--) {
    PUT_POINT(pfRing, wRingSkip, m_vPos.x - GetPoint(m_cOuterEdge, i).x,
              m_vPos.y + GetPoint(m_cOuterEdge, i).y);
    PUT_POINT(pfRing, wRingSkip, m_vPos.x - GetPoint(m_cInnerEdge, i).x,
              m_vPos.y + GetPoint(m_cInnerEdge, i).y);
    PUT_POINT(pfDisc, wDiscSkip, m_vPos.x - GetPoint(m_cDiscEdge, i).x,
              m_vPos.y + GetPoint(m_cDiscEdge, i).y);
  }
  for (i = 0; i < wQuarter; i++) {
    PUT_POINT(pfRing, wRingSkip, m_vPos.x + GetPoint(m_cOuterEdge, i).x,
              m_vPos.y + GetPoint(m_cOuterEdge, i).y);
    PUT_POINT(pfRing, wRingSkip, m_vPos.x + GetPoint(m_cInnerEdge, i).x,
              m_vPos.y + GetPoint(m_cInnerEdge, i).y);
    PUT_POINT(pfDisc, wDiscSkip, m_vPos.x + GetPoint(m_cDiscEdge, i).x,
              m_vPos.y + GetPoint(m_cDiscEdge, i).y);
  }
  for (i = wQuarter; i > 0; i--) {
    PUT_POINT(pfRing, wRingSkip, m_vPos.x + GetPoint(m_cOuterEdge, i).x,
              m_vPos.y - GetPoint(m_cOuterEdge, i).y);
    PUT_POINT(pfRing, wRingSkip, m_vPos.x + GetPoint(m_cInnerEdge, i).x,
              m_vPos.y - GetPoint(m_cInnerEdge, i).y);
    PUT_POINT(pfDisc, wDiscSkip, m_vPos.x + GetPoint(m_cDiscEdge, i).x,
              m_vPos.y - GetPoint(m_cDiscEdge, i).y);
  }
  // the last points close the circles
  float fRadius = GetRadius();
  PUT_POINT(pfRing, wRingSkip, m_vPos.x, m_vPos.y - fRadius);
  *pfRing++ = *pfDisc++ = m_vPos.x;
  *pfRing = *pfDisc = m_vPos.y - m_fInner;
}

// FUNCTION: AOA_2_8_0 0x530FB0
// ?Update@CDxGunHeat@@QAEXPAVCGunSystemData@@@Z
void CDxGunHeat::Update(CGunSystemData* pcGun) {
  if (m_cDisc.GetVertexCount() == 0u || m_cRing.GetVertexCount() == 0u) return;

  // no gun: gray
  if ((char)pcGun->m_iGrade == GUNGRADE_NONE) {
    if (m_iCharge != NO_GUN) {
      m_cDisc.SetAllColors(SGfxColor(OFF_DISC_GRAY, OFF_DISC_GRAY,
                                     OFF_DISC_GRAY, OFF_DISC_GRAY));
      m_cRing.SetAllColors(SGfxColor(OFF_RING_GRAY, OFF_RING_GRAY,
                                     OFF_RING_GRAY, OFF_RING_GRAY));
    }
    m_iCharge = NO_GUN;
  }

  // the grade of the gun beside it
  CStr cGrade((unsigned int)TEXT_LENGTH);
  pcGun->AddGradeName(cGrade);
  if (m_dwText) g_pcGfx->GetTextMgr()->SetText(m_dwText, cGrade.m_pcStr);
#if AOA_VERSION >= AOA_2_9_2
  else if (CDx7Api::IsReady()) {
#else
  else if (g_pcGfx && g_pcGfx->m_bActive) {
#endif
    m_dwText = g_pcGfx->GetTextMgr()->CreateText(
        cGrade.m_pcStr, GAUGE_TEXT_FONT, true, TEXT_LENGTH);
#if AOA_VERSION >= AOA_2_8_2
    POINT ptText;
    ptText.x = (int)(GetRadius() + m_vPos.x + 2.0f);
    ptText.y = (int)m_vPos.y - GAUGE_TEXT_RISE;
#else
    int iTextX = (int)(GetRadius() + m_vPos.x + 2.0f);
    int iTextY = (int)m_vPos.y - GAUGE_TEXT_RISE;
    POINT ptText = {iTextX, iTextY};
#endif
    g_pcGfx->GetTextMgr()->PlaceText(0, m_dwText, NULL, GAUGE_TEXT_COLOR,
                                     TEXT_SIZE_UNUSED, &ptText, false,
                                     DXTEXT_LEFT);
  }

  // the ring shows how much of the charge is there
  float fCharge = pcGun->GetCurrentCharge();
#if AOA_VERSION >= AOA_2_9_2
  WORD wLit =
      (WORD)(m_cRing.GetVertexCount() * fCharge / pcGun->GetMaxCharge());
  DWORD* pdwColor = m_cRing.GetDiffuse(0u);
  WORD wStride = m_cRing.GetStride();
  if (wLit > (WORD)m_cRing.GetVertexCount()) wLit = m_cRing.GetVertexCount();
  WORD i;
  for (i = 0u; i < wLit; i++) {
    WORD wAt = (WORD)(i * wStride);
    if (i % 2)
      pdwColor[wAt] = CHARGED_OUTER;
    else
      pdwColor[wAt] = CHARGED_INNER;
  }
  for (i = wLit; i < (WORD)m_cRing.GetVertexCount(); i++) {
    WORD wAt = (WORD)(i * wStride);
    if (i % 2)
      pdwColor[wAt] = EMPTY_OUTER;
    else
      pdwColor[wAt] = EMPTY_INNER;
  }
#else
  int iLit = (int)(m_cRing.GetVertexCount() * fCharge / pcGun->GetMaxCharge());
  DWORD* pdwColor = m_cRing.GetDiffuse(0u);
  WORD wStride = m_cRing.GetStride();
  if (iLit > (int)m_cRing.GetVertexCount()) iLit = m_cRing.GetVertexCount();
  for (int i = 0; i < iLit; i++) {
    WORD wAt = (WORD)(i * wStride);
    if (i % 2)
      pdwColor[wAt] = CHARGED_OUTER;
    else
      pdwColor[wAt] = CHARGED_INNER;
  }
  for (; iLit < (int)m_cRing.GetVertexCount(); iLit++) {
    WORD wAt = (WORD)(iLit * wStride);
    if (iLit % 2)
      pdwColor[wAt] = EMPTY_OUTER;
    else
      pdwColor[wAt] = EMPTY_INNER;
  }
#endif
  m_iCharge = (int)pcGun->GetCurrentCharge();

  // the disc shows the heat, from blue to red
  PALETTEENTRY sDisc;
  int iHeat = pcGun->m_sHeat;
  int iHigh = pcGun->m_sHeatHigh;
  if (iHeat != m_iHeat && iHigh != 0) {
    if (iHeat > iHigh) iHeat = iHigh;
    // a slice as large as the heat, from blue over yellow to red
    int iSegment = m_iSegments * iHeat / iHigh;
    int iWarm = pcGun->m_sHeatWarm;
    SGfxColor sSlice;
    if (iHeat <= iWarm) {
      BYTE ucPart = iHeat * COLOR_MAX / iWarm;
      sSlice.SetRGB(ucPart, ucPart, COLOR_MAX - ucPart);
    } else {
      sSlice.SetRGB(COLOR_MAX,
                    COLOR_MAX + (iWarm - iHeat) * COLOR_MAX / (iHigh - iWarm),
                    0u);
    }

    // the disc behind it, from blue over a middle color to red
    sDisc.peFlags = DISC_ALPHA;
    int iHalf = iHigh >> 1;
    int iPart = iHeat;
    if (iPart < 0) iPart = 0;
    if (iPart <= iHalf) {
      sDisc.peBlue = COLOR_MAX - iPart * (COLOR_MAX - HALF_HEAT_BLUE) / iHalf;
      sDisc.peGreen = iPart * HALF_HEAT_GREEN / iHalf;
      sDisc.peRed = iPart * HALF_HEAT_RED / iHalf;
    } else {
      iPart -= iHalf;
#if AOA_VERSION >= AOA_2_8_2
      int iRest = iHigh - iHalf;
      sDisc.peBlue = HALF_HEAT_BLUE - iPart * HALF_HEAT_BLUE / iRest;
      sDisc.peGreen = HALF_HEAT_GREEN - iPart * HALF_HEAT_GREEN / iRest;
      sDisc.peRed = HALF_HEAT_RED + iPart * (COLOR_MAX - HALF_HEAT_RED) / iRest;
#else
      sDisc.peBlue = HALF_HEAT_BLUE - iPart * HALF_HEAT_BLUE / (iHigh - iHalf);
      sDisc.peGreen =
          HALF_HEAT_GREEN - iPart * HALF_HEAT_GREEN / (iHigh - iHalf);
      sDisc.peRed =
          HALF_HEAT_RED + iPart * (COLOR_MAX - HALF_HEAT_RED) / (iHigh - iHalf);
#endif
    }

    BYTE ucAlpha = iHeat * COLOR_MAX / iHigh;
    m_cDisc.SetAllColors((SGfxColor&)sDisc);
    sSlice.m_ucAlpha = ucAlpha;
    m_cDisc.SetColor(0, 1, sSlice.GetARGB());
    sSlice.m_ucAlpha = MAX_SLICE_ALPHA - (ucAlpha >> 2);
    if (iSegment) m_cDisc.SetColor(1, iSegment + 1, sSlice.GetARGB());
    m_iHeat = iHeat;
    return;
  }
}

// TEMPLATE: AOA_2_8_0 0x531460
// ?AddNode@?$CLinkIDList@VCDxGunHeat@@I@@QAEPAV?$CLinkIDNode@VCDxGunHeat@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x5315C0
// ??_G?$CLinkIDNode@VCDxGunHeat@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F354
// class CLinkIDNode<CDxGunHeat, unsigned int>

// emitted here from headers
// SYNTHETIC: AOA_2_8_0 0x5316F0
// ??_ECDxGunHeatDisplay@@WBCM@AEPAXI@Z

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x4F5590
// ?DrawBackground@CDxGunHeatDisplay@@UAE_NXZ
