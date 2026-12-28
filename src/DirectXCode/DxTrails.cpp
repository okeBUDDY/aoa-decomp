#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTrails.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxTrails.cpp"
#endif
// The trails of ships and missiles (original:
// D:\dv\aoa\src\DirectXCode\DxTrails.cpp, 0x55DE10-0x55EB70).
#include "DxTrails.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "AoA_DispMgr.hpp"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define TRAIL_TEXTURE "Msltr1.tga"
#define MAX_TRAIL_DIST 200000.0f  // farther trails are not drawn
#define MAX_TRAIL_STEP 10000.0f   // a longer one starts the path again
// where a trail is half as wide as it should be
#define FAR_TRAIL_DIST 22000.0f
#define SHIP_TRAIL_LIFE 750u  // ms that a point of the trail is seen
#define SHIP_PATH_AGE 1000u   // and is kept
#define MISSILE_TRAIL_LIFE 1500u
#define MISSILE_PATH_AGE 8000u
#define MIN_TRAIL_LINE_LEN 100.0f
#define MAX_TRAIL_LINE_LEN 1.0e9f  // so long that none is too long
#define LINE_ALPHA 160u
#define LINE_FADE 200u      // ms in which a line fades out
#define TRAIL_BEHIND 10.0f  // the trail goes this far past its first point
// degrees and ms after which the path gets a new point
#define MISSILE_BEND 1.0f
#define MISSILE_SPAN 150u
#define SHIP_BEND 0.2f
#define SHIP_SPAN 15u
#define DEGREES_PER_HALF_TURN 180.0f
#define UNUSED_TEXT_LEN 1024
#define TRAIL_GROWTH (30.0f / 255.0f)  // its width while it fades
#define TRAIL_COLOR 0xFFFFFFu
#define TRAIL_LINE_COLOR 0x696969u
#define TRAIL_LEFT_V 0.1953125f  // the trail's sides in the picture
#define TRAIL_RIGHT_V 0.8046875f
#define TRAIL_U_PER_UNIT 0.00125f

// FUNCTION: AOA_2_8_0 0x55DE10
// ??0CDxTrails@@QAE@XZ
CDxTrails::CDxTrails() {
  m_dwLastTime = 0u;
  m_dwTexture = 0u;
}

// Starts a trail behind a ship, at rvOffset on it.
// FUNCTION: AOA_2_8_0 0x55DE30
// ?Add@CDxTrails@@QAEXPAVCGameShip@@_NABVCVector@@@Z
void CDxTrails::Add(CGameShip* pcShip, bool bUnused, const CVector& rvOffset) {
  STrailInfo* psTrailInfo = Find(pcShip, rvOffset);
  CGfxLinePath* pcPath;
  // the trail of that place on the ship begins anew if there is one
  if (psTrailInfo) {
    pcPath = &psTrailInfo->m_cPath;
    pcPath->Clear();
    psTrailInfo->m_cLines.Empty();
    psTrailInfo->m_cStrip.Empty();
  } else {
    psTrailInfo = m_cTrails.AddNode()->m_pcItem;
    pcPath = &psTrailInfo->m_cPath;
    pcPath->m_fMinLineLen = MIN_TRAIL_LINE_LEN;
    pcPath->m_fMaxLineLen = MAX_TRAIL_LINE_LEN;
    if (pcShip->m_bMissile)
      psTrailInfo->m_cLines.SetupLines(true, false);
    else
      psTrailInfo->m_cLines.SetupLines(false, false);
    psTrailInfo->m_cStrip.SetupStrip(VERTEX_WORLD_COLOR_PICTURE);
  }
#line 42
  AOA_ASSERT(psTrailInfo);
  psTrailInfo->m_pcShip = pcShip;
  psTrailInfo->m_vOffset = rvOffset;
  psTrailInfo->m_bUnusedArg = bUnused;
  psTrailInfo->m_vLast.Clear();
  psTrailInfo->m_dwLastTime = 0u;
  psTrailInfo->m_bReleased = false;
  psTrailInfo->m_dwColor = g_cDispMgr.m_cInfos[pcShip->m_iDisposition]
                               .m_asColors[DISPCOLOR_PLAIN]
                               .m_sColor.GetARGB() &
                           COLOR_RGB_MASK;
  // a missile has a strip of smoke, a ship a line
  if (pcShip->m_bMissile) {
    psTrailInfo->m_cPath.m_dwMaxAge = MISSILE_PATH_AGE;
    pcPath->SetLimits(MISSILE_BEND * MATRIX_PI / DEGREES_PER_HALF_TURN,
                      MISSILE_SPAN);
    psTrailInfo->m_dwLife = MISSILE_TRAIL_LIFE;
    psTrailInfo->m_iKind = STrailInfo::KIND_MISSILE;
  } else {
    psTrailInfo->m_cPath.m_dwMaxAge = SHIP_PATH_AGE;
    pcPath->SetLimits(SHIP_BEND * PI_CUT_OFF / DEGREES_PER_HALF_TURN,
                      SHIP_SPAN);
    psTrailInfo->m_dwLife = SHIP_TRAIL_LIFE;
    psTrailInfo->m_iKind = STrailInfo::KIND_SHIP;
  }
}

// FUNCTION: AOA_2_8_0 0x55E050
// ?Release@CDxTrails@@QAEXPAVCGameShip@@@Z
void CDxTrails::Release(CGameShip* pcShip) {
  CTrailNode* pcNode = m_cTrails.m_pcFirstNode;
  while (pcNode) {
    STrailInfo* psInfo = pcNode->GetItem();
    CTrailNode* pcDone = NULL;
    if (psInfo->m_pcShip == pcShip) {
      pcDone = pcNode;
      psInfo->m_bReleased = true;
    }
    pcNode = pcNode->m_pcNext;
    if (pcDone) delete pcDone;
  }
}

// goes on to the next vertex in each of the three
static inline void NextVertex(CVector*& rpvPos, DWORD*& rpdwColor,
                              float*& rpfUV, unsigned int uStride) {
  rpvPos = (CVector*)((float*)rpvPos + uStride);
  rpdwColor += uStride;
  rpfUV += uStride;
}

// copies a place into three floats
static inline void SetPoint(float* pfPos, const CVector& rvPos) {
  *(CVector*)pfPos = rvPos;
}

// Makes the trails longer, each with a color that fades with its age.
// FUNCTION: AOA_2_8_0 0x55E090
// ?Update@CDxTrails@@QAEXPAUSView@CDx7Api@@@Z
void CDxTrails::Update(CDx7Api::SView* psView) {
  for (CTrailNode* pcNode = m_cTrails.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    STrailInfo* psInfo = pcNode->GetItem();
    CGfxObj* pcGfxObj = psInfo->m_pcShip->GetGfxObj();
    psInfo->m_dwColor = g_cDispMgr.m_cInfos[psInfo->m_pcShip->m_iDisposition]
                            .m_asColors[DISPCOLOR_PLAIN]
                            .m_sColor.GetARGB() &
                        COLOR_RGB_MASK;
    // the way gets one more point: where on the ship the trail begins
    CVector vPos = psInfo->m_vOffset;
    CFrame* pcFrame = &pcGfxObj->m_cNode.m_cFrame;
    pcFrame->Transform(&vPos);
    vPos.x += pcGfxObj->m_cNode.m_cFrame.m_vPos.x;
    vPos.y += pcGfxObj->m_cNode.m_cFrame.m_vPos.y;
    vPos.z += pcGfxObj->m_cNode.m_cFrame.m_vPos.z;
    SLinePathPoint* psNew = psInfo->m_cPath.AddPoint(vPos, psView->m_dwTime);
    // a jump is not a way
    if (psInfo->m_iKind == STrailInfo::KIND_SHIP && psNew &&
        psNew->m_fLength > MAX_TRAIL_STEP)
      psInfo->m_cPath.Clear();
    DWORD dwLife = psInfo->m_dwLife;
    psInfo->m_cStrip.Empty();
    psInfo->m_cLines.Empty();
    int iFirst = -1;
    int iCount =
        psInfo->m_cPath.GetCountSince(psView->m_dwTime - dwLife, &iFirst);
    if (iCount > 0 && psInfo->m_pcShip->GetGfxObj()->m_fDist < MAX_TRAIL_DIST) {
      int i = 0;
      // a strip that turns its flat side to the camera
      if (psInfo->m_iKind == STrailInfo::KIND_MISSILE && iCount > 1) {
        float fScale = psView->m_fViewDist;
        float fNear = fScale * 0.5f;
        float fBase = fNear * 0.5f - FAR_TRAIL_DIST;
        float fRange = FAR_TRAIL_DIST - fNear;
        CGfxList* pcStrip = &psInfo->m_cStrip;
        pcStrip->AddVertices(iCount * 2 - 1, true);
        CVector* pvPos = (CVector*)pcStrip->GetVertex(0u);
        DWORD* pdwColor = pcStrip->GetDiffuse(0u);
        float* pfUV = pcStrip->GetUV(0u);
        unsigned int uStride = pcStrip->GetStride();
        psInfo->m_cPath.GetLast();
        SLinePathPoint* psPoint = psInfo->m_cPath.GetAt(iFirst);
        SLinePathPoint* psFirst = psPoint;
        float fLength = 0;
        psPoint = psInfo->m_cPath.GetNext();
        // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
        SetPoint((float*)pvPos,
                 psFirst->m_vPos - psPoint->m_vDir * TRAIL_BEHIND);
#else
        SetPoint((float*)pvPos,
                 psFirst->m_vPos - CVector(psPoint->m_vDir.x * TRAIL_BEHIND,
                                           psPoint->m_vDir.y * TRAIL_BEHIND,
                                           psPoint->m_vDir.z * TRAIL_BEHIND));
#endif
        *pdwColor = 0u;
        pfUV[0] = 0;
        pfUV[1] = 0.5f;
        NextVertex(pvPos, pdwColor, pfUV, uStride);
        CStr cText((unsigned int)UNUSED_TEXT_LEN);
        // two vertices for each point: the older, the paler and wider
        while (psPoint) {
          DWORD dwAge = psView->m_dwTime - psPoint->m_dwTime;
          if (dwAge > dwLife) dwAge = dwLife;
          DWORD dwAlpha = COLOR_MAX - dwAge * COLOR_MAX / dwLife;
          CVector vView(psPoint->m_vPos.x - psView->GetPos().x,
                        psPoint->m_vPos.y - psView->GetPos().y,
                        psPoint->m_vPos.z - psView->GetPos().z);
          float fDist = vView.Normalize();
          CVector vSide;
          vSide.Cross(psPoint->m_vDir, vView);
          vSide.Normalize();
          float fWidth;
          if (fDist > fNear)
            fWidth =
                ((fDist * -0.5f - fBase) / fRange) * (fDist / fScale * 2.0f);
          else
            fWidth = 1.0f;
          fWidth += (COLOR_MAX - dwAlpha) * TRAIL_GROWTH;
          vSide *= fWidth;
          SetPoint((float*)pvPos, psPoint->m_vPos - vSide);
          *pdwColor = (dwAlpha << ALPHA_SHIFT) | TRAIL_COLOR;
          pfUV[0] = fLength;
          pfUV[1] = TRAIL_LEFT_V;
          NextVertex(pvPos, pdwColor, pfUV, uStride);
          SetPoint((float*)pvPos, psPoint->m_vPos + vSide);
          *pdwColor = (dwAlpha << ALPHA_SHIFT) | TRAIL_COLOR;
          pfUV[0] = fLength;
          pfUV[1] = TRAIL_RIGHT_V;
          NextVertex(pvPos, pdwColor, pfUV, uStride);
          float fStep = psPoint->m_fLength;
          fLength += fStep * TRAIL_U_PER_UNIT;
          psPoint = psInfo->m_cPath.GetNext();
        }
      } else {
        // lines from point to point that fade at their end
        SLinePathPoint* psPrev = NULL;
        SLinePathPoint* psPoint = psInfo->m_cPath.GetLast();
        for (; psPoint && i < iCount; i++) {
          DWORD dwAge = psView->m_dwTime - psPoint->m_dwTime;
          if (dwAge > dwLife) dwAge = dwLife;
          DWORD dwFadeStart = dwLife - LINE_FADE;
          DWORD dwFade;
          if (dwAge < dwFadeStart)
            dwFade = 0u;
          else
            dwFade = dwAge - dwFadeStart;
          DWORD dwAlpha = (LINE_ALPHA - dwFade * LINE_ALPHA / LINE_FADE)
                          << ALPHA_SHIFT;
          if (psPrev)
            psInfo->m_cLines.AddLine(
                &psPrev->m_vPos, dwAlpha | TRAIL_LINE_COLOR, &psPoint->m_vPos,
                (psInfo->m_dwColor & COLOR_RGB_MASK) | dwAlpha);
          psPrev = psPoint;
          psPoint = psInfo->m_cPath.GetPrev();
        }
      }
    }
    psInfo->m_vLast = vPos;
    psInfo->m_dwLastTime = psView->m_dwTime;
  }
  SetLastTime(psView->m_dwTime);
}

// FUNCTION: AOA_2_8_0 0x55E780
// ?LoadTexture@CDxTrails@@QAEXXZ
void CDxTrails::LoadTexture() {
  m_dwTexture = g_pcGfx->m_pcImageMgr->Load(TRAIL_TEXTURE, false, false, false);
}

// FUNCTION: AOA_2_8_0 0x55E7B0
// ?Draw@CDxTrails@@QAEXPAUIDirect3DDevice7@@@Z
void CDxTrails::Draw(IDirect3DDevice7* piDevice) {
  if (!piDevice || !g_pcGfx) return;
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  CDxStageStates* pcStages = &g_pcGfx->m_c3DSurface.m_cStageStates;
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
  pcStages->SetModulate(0u);
  g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_dwTexture, 0, 0);
  pcStages->Set(0u, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
  pcStages->Set(0u, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  pcStages->Set(0u, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  for (CTrailNode* pcNode = m_cTrails.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    STrailInfo* psInfo = pcNode->GetItem();
    psInfo->m_cLines.Draw(piDevice, 0u);
    psInfo->m_cStrip.Draw(piDevice, 0u);
  }
  pcStates->Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  pcStates->Set(D3DRENDERSTATE_ZENABLE, TRUE);
  pcStates->Set(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
}

// TEMPLATE: AOA_2_8_0 0x55E8B0
// ?AddNode@?$CLinkIDList@USTrailInfo@@I@@QAEPAV?$CLinkIDNode@USTrailInfo@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x55EA40
// ??_G?$CLinkIDNode@USTrailInfo@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F754
// class CLinkIDNode<STrailInfo, unsigned int>
// FUNCTION: AOA_2_8_0 0x55EB70
// ??1STrailInfo@@QAE@XZ

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x507030
// ?Remove@?$CVarArray@USLinePathPoint@@@@QAEXJJ@Z
