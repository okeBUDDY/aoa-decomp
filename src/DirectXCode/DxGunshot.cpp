#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxGunshot.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxGunshot.cpp"
#endif
// The shots in flight (original: D:\dv\aoa\src\DirectXCode\DxGunshot.cpp,
// 0x531700-0x53307A).
#include "DxGunshot.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "AoA_Gunshot.hpp"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define SHOT_VERTEX (D3DFVF_XYZ | D3DFVF_DIFFUSE)
#define SHOT_TEXTURE "gs3.tga"
#define SHOT_TEXTURE_SIZE 256.0f
#define TIP_SIZE 56               // the picture of a shot from in front
#define TIP_LIT_SIZE 36           // the shot itself in it
#define BEAM_TOP 100              // where the picture of its side begins
#define TRACER_COLOR 0xFFFF9700u  // grades 5 and 6
#define TRACER_END_COLOR 0x32F54D19u
#define BEAM_COLOR 0xFFFFFFFFu  // the lower ones
#define BEAM_END_COLOR 0x64FFFFFFu
#define TRACER_LINE_COLOR 0xFFFFE1A8u
#define LINE_END_COLOR 0x64F08148u
#define MAX_SHOT_DIST 150000.0f
#define MIN_OTHER_AHEAD 140.0f  // nearer shots of other ships are left out
#define GROW_TIME 50            // ms until a shot has its full length
#define FAR_SHOT_DIST 22000.0f  // where a shot is half as wide as it should be
#define MIN_SHOT_WIDTH 0.8f     // in pixels
#define MAX_BLOBS 4
#define BLOB_SHRINK 0.85f
#define BLOB_TEXTURE 0.21875f
#define NEAR_SHOT 10.0f
#define END_ON_COS 0.99619f  // 5 degrees
#define MIN_BEAM_ANGLE 0.0010471975f
#define TRACER_GRADE 5u  // from this grade on shots glow
#define BLOB_GRADE 7u    // from this one on they are blobs
#define BEST_BLOB_GRADE 8u
#define CALIBER_PER_WIDTH 100.0f
// a shot's length is that part of its way in a frame
#define LENGTH_PER_SPEED 2.5f
#define FRAME_RATE 60.0f
#define START_LENGTH_PART 12.0f  // it starts with one 12th of it
#define HEAVY_SHOT_COLOR 255u, 180u, 180u, 255u
#define SHOT_COLOR 255u, 255u, 255u, 255u
#define BEST_BLOB_COLOR 0x2Eu, 0xFFu, 0xE9u, 255u
#define BLOB_COLOR 255u, 0xA8u, 0u, 255u
#define BLOB_LINE_ALPHA 0xB4000000u
#define TRAIL_TIME 0.1f  // seconds
#define BEAM_WIDTH 0.8f  // against the width that the caliber gives
#define BLOB_WIDTH 1.2f
#define BLOB_FULL_DIST 0.3125f  // up to there a blob has its true width
#define BLOB_DIST_SCALE 3.2f    // the same the other way round
#define BLOB_STEP 1.5f          // between blobs, in widths
#define TRAIL_WIDTH 1.1f
// pixels beside the middle; there a short beam is dimmer
#define DIM_SCREEN_DIST 100.0f
#define NEAR_CUT_DIST 11.0f
#define TIP_PLACE 0.0898f  // where the picture from in front stands on the beam
#define FAR_SHOT_WIDTH 0.5f

// the cosine of the widest angle from the view's axis at which a shot shows
// GLOBAL: AOA_2_8_0 0x59F35C
const float MIN_VIEW_COS = 0.62469506f;

// the value at fX of the line through two points
static inline float Interpolate(float fX, float fX1, float fY1, float fX2,
                                float fY2) {
  return ((fY2 - fY1) * fX - (fX1 * fY2 - fX2 * fY1)) / (fX2 - fX1);
}

// a number without its sign
static inline float Abs(float f) { return f > 0.0f ? f : -f; }

// FUNCTION: AOA_2_8_0 0x531700
// ??0CDxGunshot@@QAE@XZ
CDxGunshot::CDxGunshot() {
  m_pcTarget = NULL;
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_cLists.SetSize(ceListCount);
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++) {
    DWORD dwFVF = SHOT_VERTEX;
    D3DPRIMITIVETYPE eType = D3DPT_TRIANGLELIST;
    switch (i) {
      case ceListLines:
        eType = D3DPT_LINELIST;
        break;
      case ceListQuads:
        dwFVF = SHOT_VERTEX | D3DFVF_TEX1;
        break;
    }
    m_cLists[i].m_ePrimType = eType;
    m_cLists[i].SetFVF(dwFVF);
    m_cLists[i].Rebuild();
  }
}

// SYNTHETIC: AOA_2_8_0 0x5317E0
// ??_GCDxGunshot@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x531800
// ??1CDxGunshot@@UAE@XZ
CDxGunshot::~CDxGunshot() {}

// FUNCTION: AOA_2_8_0 0x531880
// ?SetTarget@CDxGunshot@@QAEXPAVCDx3DSurface@@@Z
void CDxGunshot::SetTarget(CDx3DSurface* pcTarget) {
#line 77
  AOA_ASSERT(pcTarget);
  m_pcTarget = pcTarget;
  SetTexture(SHOT_TEXTURE, true);
}

// Makes what is drawn for the shots in sight, beams or blobs as the grade of
// the gun has it.
// FUNCTION: AOA_2_8_0 0x5318C0
// ?Update@CDxGunshot@@QAEXPAVCGameShip@@PAV?$CLinkIDNode@VCGunshotItem@@I@@PAUSView@CDx7Api@@@Z
void CDxGunshot::Update(CGameShip* pcSelf,
                        CLinkIDNode<CGunshotItem, unsigned int>* pcNode,
                        CDx7Api::SView* psView) {
#line 88
  AOA_ASSERT(m_pcTarget);
  AOA_ASSERT(pcSelf);

  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++) m_cLists[i].Empty();

  if (!pcNode) return;
  SInfo sInfo;
  for (CLinkIDNode<CGunshotItem, unsigned int>* pcCur = pcNode; pcCur;
       pcCur = pcCur->m_pcNext) {
    // how far away it is and in which direction
    CGunshotItem* pcShot = pcCur->m_pcItem;
    CGfxObj* pcGfxObj = pcSelf->m_pcGfxObj;
    sInfo.vDir.SetDiff((CVector&)pcShot->m_vPos,
                       (CVector&)pcGfxObj->m_cNode.m_cFrame.m_vPos);
    sInfo.fDistFromSelf = sInfo.vDir.GetLenDot();
    CFrame* pcFrame = pcGfxObj->m_cNode.GetMatrix();
    sInfo.vAxis.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
    sInfo.fAhead = sInfo.vDir.Dot(sInfo.vAxis);
    if (sInfo.fDistFromSelf < MAX_SHOT_DIST &&
        (pcShot->m_pcShooter->m_dwNetId == pcSelf->m_dwNetId ||
         sInfo.fAhead >= MIN_OTHER_AHEAD)) {
      // its width by the caliber, its length by the speed
      sInfo.fWidth = pcShot->m_dwCaliber / CALIBER_PER_WIDTH;
      sInfo.fWidth *= TIP_SIZE;
      sInfo.fWidth /= TIP_LIT_SIZE;
      sInfo.fLength = pcShot->m_dwMuzzleSpeed * LENGTH_PER_SPEED;
      sInfo.fLength /= FRAME_RATE;
      float fStart = sInfo.fLength / START_LENGTH_PART;
      if (pcShot->m_dwAge < GROW_TIME) {
        sInfo.fLength =
            (sInfo.fLength - fStart) * pcShot->m_dwAge / GROW_TIME + fStart;
      }
      sInfo.vDir /= sInfo.fDistFromSelf;
      sInfo.fCos = sInfo.fAhead / sInfo.fDistFromSelf;
      if ((DWORD)pcShot->m_iGrade >= BLOB_GRADE)
        sInfo.sColor.Set(HEAVY_SHOT_COLOR);
      else
        sInfo.sColor.Set(SHOT_COLOR);

      // the grade of the gun decides how it looks
      if (sInfo.fCos >= MIN_VIEW_COS) {
        if ((DWORD)pcShot->m_iGrade >= TRACER_GRADE &&
            (DWORD)pcShot->m_iGrade < BLOB_GRADE) {
          sInfo.fTrailTime = TRAIL_TIME;
          sInfo.dwColor = TRACER_COLOR;
          sInfo.dwEndColor = TRACER_END_COLOR;
          sInfo.dwLineColor = TRACER_COLOR;
          sInfo.dwLineEndColor = TRACER_END_COLOR;
          AddBeam(pcSelf, pcShot, &sInfo, psView);
        } else if ((DWORD)pcShot->m_iGrade >= BLOB_GRADE) {
          if ((DWORD)pcShot->m_iGrade >= BEST_BLOB_GRADE)
            sInfo.sColor.Set(BEST_BLOB_COLOR);
          else
            sInfo.sColor.Set(BLOB_COLOR);
          sInfo.dwLineColor = sInfo.sColor.GetARGB();
          sInfo.dwLineEndColor = (sInfo.dwColor & COLOR_RGB_MASK) |
                                 BLOB_LINE_ALPHA;  // dwColor has no value yet
          AddBlobs(pcSelf, pcShot, &sInfo, psView);
        } else {
          sInfo.fWidth *= BEAM_WIDTH;
          sInfo.fTrailTime = TRAIL_TIME;
          sInfo.dwColor = BEAM_COLOR;
          sInfo.dwEndColor = BEAM_END_COLOR;
          sInfo.dwLineColor = TRACER_LINE_COLOR;
          sInfo.dwLineEndColor = LINE_END_COLOR;
          AddBeam(pcSelf, pcShot, &sInfo, psView);
        }
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x531C40
// ?SetVertex@CGfxList@@QAEXHABVCVector@@@Z

// the way from rvB to rvA
static inline void SetWay(CVector& rvTo, const CVector& rvA,
                          const CVector& rvB) {
  float fX = rvA.x - rvB.x;
  float fY = rvA.y - rvB.y;
  float fZ = rvA.z - rvB.z;
  rvTo.Set(fX, fY, fZ);
}
// the opposite of a vector
static inline void SetNegative(CVector& rvTo, const CVector& rvVec) {
  float fX = -rvVec.x;
  float fY = -rvVec.y;
  float fZ = -rvVec.z;
  rvTo.Set(fX, fY, fZ);
}
// the same as a value
static inline CVector Negated(const CVector& rvVec) {
  CVector vOut;
  float fX = -rvVec.x;
  float fY = -rvVec.y;
  float fZ = -rvVec.z;
  vOut.Set(fX, fY, fZ);
  return vOut;
}
// a vector times a number
static inline CVector Scaled(const CVector& rvVec, float fScale) {
  float fX = rvVec.x * fScale;
  float fY = rvVec.y * fScale;
  float fZ = rvVec.z * fScale;
  CVector vOut;
  vOut.Set(fX, fY, fZ);
  return vOut;
}
// one color for the four corners of a square
static inline void SetQuadColor(CGfxList* pcList, int iFirst,
                                const SGfxColor& rsColor) {
  pcList->SetColor(iFirst, RECT_CORNERS, rsColor.GetARGB());
}

// the place in the texture for a corner
static inline void SetCornerUV(CGfxList* pcList, int iVertex, float fU,
                               float fV) {
  pcList->SetVertexUV(iVertex, 0u, fU, fV);
}

// FUNCTION: AOA_2_8_0 0x531C60
// ?AddBlobs@CDxGunshot@@QAEXPAVCGameShip@@PAVCGunshotItem@@PAUSInfo@1@PAUSView@CDx7Api@@@Z
void CDxGunshot::AddBlobs(CGameShip* pcSelf, CGunshotItem* pcShot,
                          SInfo* psInfo, CDx7Api::SView* psView) {
  CGfxList* pcList = &m_cLists[ceListQuads];
#line 407
  AOA_ASSERT(psInfo->fDistFromSelf);
  float fWidth = psInfo->fWidth * BLOB_WIDTH;
  float fLength = psInfo->fLength;
  float fNear = m_pcTarget->m_fNear + 2.0f;
  if (psInfo->fAhead < fNear) return;

  // wider when far away; a line when even that is too thin
  float fDist = psInfo->fDistFromSelf;
  float fView = psView->m_fViewDist;
  float fMinDist = fWidth;
  fMinDist *= fView * BLOB_FULL_DIST;
  if (fDist > fMinDist)
    fWidth = Interpolate(fDist, fMinDist, 1.0f, FAR_SHOT_DIST, FAR_SHOT_WIDTH) *
             (fDist / fView * BLOB_DIST_SCALE);

  if (fView * fWidth / fDist < MIN_SHOT_WIDTH) {
    CVector vEnd;
    SetWay(vEnd, (CVector&)pcShot->m_vPos,
           Scaled((CVector&)pcShot->m_vAim, fLength));
    m_cLists[ceListLines].AddLine(&vEnd, psInfo->dwLineEndColor,
                                  &pcShot->m_vPos, psInfo->dwLineColor);
    return;
  }

  // the squares face the camera
  CVector vRight;
  CVector vUp;
  {
    CVector vDir;
    vDir = Negated(psInfo->vDir);
    CFrame* pcFrame = pcSelf->m_pcGfxObj->m_cNode.GetMatrix();
    vUp.Set(pcFrame->m_vUp.x, pcFrame->m_vUp.y, pcFrame->m_vUp.z);
    vRight = vDir;
    vRight.CrossWith(vUp);
    vRight.NormalizeLen();
    vUp = vRight;
    vUp.CrossWith(vDir);
    vUp.NormalizeLen();
  }
  CVector vPos = (CVector&)pcShot->m_vPos;
  vUp *= fWidth;
  vRight *= fWidth;
  CVector vStep;
  {
    CVector vBack;
    SetNegative(vBack, (CVector&)pcShot->m_vAim);
    vStep = Scaled(vBack, fWidth * BLOB_STEP);
  }
  // one behind the other, each smaller than the one before
  for (int i = 0; i < MAX_BLOBS; i++) {
    int iFirst = pcList->AddRect(true);
    SetQuadColor(pcList, iFirst, psInfo->sColor);
    pcList->SetVertex(iFirst, vPos - vRight + vUp);
    pcList->SetVertex(iFirst + 1, vPos + vRight + vUp);
    pcList->SetVertex(iFirst + 2, vPos + vRight - vUp);
    pcList->SetVertex(iFirst + 3, vPos - vRight - vUp);
    SetCornerUV(pcList, iFirst, 0, 0);
    SetCornerUV(pcList, iFirst + 1, BLOB_TEXTURE, 0);
    SetCornerUV(pcList, iFirst + 2, BLOB_TEXTURE, BLOB_TEXTURE);
    SetCornerUV(pcList, iFirst + 3, 0, BLOB_TEXTURE);
    vPos += vStep;
    vRight *= BLOB_SHRINK;
    vUp *= BLOB_SHRINK;
  }
}

// FUNCTION: AOA_2_8_0 0x5322C0
// ??XCVector@@QAEAAV0@M@Z

// written out, so that it stays inside the function that calls it
static inline void SetScaled(CVector& rvTo, const CVector& rvFrom,
                             float fScale) {
  float fX = rvFrom.x * fScale;
  float fY = rvFrom.y * fScale;
  float fZ = rvFrom.z * fScale;
  rvTo.Set(fX, fY, fZ);
}

// like SetWay, without locals for the parts
static inline void SetDifference(CVector& rvTo, const CVector& rvA,
                                 const CVector& rvB) {
  rvTo.Set(rvA.x - rvB.x, rvA.y - rvB.y, rvA.z - rvB.z);
}

// like Scaled, without locals for the parts
static inline CVector GetScaled(const CVector& rvFrom, float fScale) {
  CVector vTo;
  vTo.Set(rvFrom.x * fScale, rvFrom.y * fScale, rvFrom.z * fScale);
  return vTo;
}

// a dot product, summed up in the order x, z, y
static inline float DotXZY(const CVector& rvA, const CVector& rvB) {
  return (rvA.x * rvB.x + rvA.z * rvB.z) + rvA.y * rvB.y;
}

// the same in the order x, y, z
static inline float DotXYZ(const CVector& rvA, const CVector& rvB) {
  return (rvA.x * rvB.x + rvA.y * rvB.y) + rvA.z * rvB.z;
}

// the first vector by its parts, as locals or handed over one by one
static inline float DotParts(const CVector& rvA, const CVector& rvB) {
  float fX = rvA.x;
  float fY = rvA.y;
  float fZ = rvA.z;
  return fX * rvB.x + fY * rvB.y + fZ * rvB.z;
}

// the same with the parts of the first vector handed over
static inline float DotProduct(float fZ, float fY, float fX,
                               const CVector& rvB) {
  return fX * rvB.x + fY * rvB.y + fZ * rvB.z;
}

// and that in the order x, z, y
static inline float DotAhead(float fY, float fZ, float fX, const CVector& rvB) {
  return (fX * rvB.x + fZ * rvB.z) + fY * rvB.y;
}

// one color for nCount corners
static inline void SetQuadColor(CGfxList* pcList, int iFirst, int nCount,
                                DWORD dwColor) {
  pcList->SetColor(iFirst, nCount, dwColor);
}

// the place of a corner
static inline void SetCorner(CGfxList* pcList, int iVertex,
                             const CVector& rvPos) {
  pcList->SetVertex(iVertex, rvPos);
}

// the other three corners of the beam
static inline void SetCorners(CGfxList* pcList, int iFirst, const CVector& vPos,
                              const CVector& vRight, const CVector& vBack) {
  pcList->SetVertex(iFirst + 1, vPos + vRight + vBack);
  pcList->SetVertex(iFirst + 2, vPos - vRight + vBack);
  pcList->SetVertex(iFirst + 3, vPos - vRight);
}

// FUNCTION: AOA_2_8_0 0x5322F0
// ?AddBeam@CDxGunshot@@QAEXPAVCGameShip@@PAVCGunshotItem@@PAUSInfo@1@PAUSView@CDx7Api@@@Z
void CDxGunshot::AddBeam(CGameShip* pcSelf, CGunshotItem* pcShot, SInfo* psInfo,
                         CDx7Api::SView* psView) {
  float fWidth = psInfo->fWidth * TRAIL_WIDTH;
  CModelFrame* pcFrame = &pcSelf->m_pcGfxObj->m_cNode.m_cFrame;
  DWORD dwAge = pcShot->m_dwAge;
  CVector vAim = (CVector&)pcShot->m_vAim;
  CVector vTo;
  {
    CVector vRel;
    SetScaled(vRel, psInfo->vDir, psInfo->fDistFromSelf);
    vTo = vRel;
  }
  bool bAway = true;  // the shot flies away from the camera
  float fView = psView->m_fViewDist;
  if (DotParts(vAim, (CVector&)pcFrame->m_vDir) < 0.0f) bAway = false;
  // nothing can be said of a shot right beside the camera
  float fToAhead =
      DotAhead(pcFrame->m_vDir.y, pcFrame->m_vDir.z, pcFrame->m_vDir.x, vTo);
  CVector vToCam;
  vToCam.x = DotProduct(pcFrame->m_vRight.z, pcFrame->m_vRight.y,
                        pcFrame->m_vRight.x, vTo);
  if (fToAhead == 0.0f || (bAway && fToAhead < NEAR_SHOT)) return;

  // the trail is no longer than the way flown so far
  float fScreenX = fView / fToAhead * vToCam.x;
  float fSpeed = (float)pcShot->m_dwMuzzleSpeed;
  float fTrail;
  float fLength = fTrail = fSpeed * psInfo->fTrailTime;
  float fTravel = fSpeed * (float)dwAge / MS_PER_SECOND_F;
  float fBright = 1.0f;
  if (fTrail > fTravel) {
    fLength = fTravel;
    if (fTravel < fTrail && Abs(fScreenX) > DIM_SCREEN_DIST)
      fBright = fTravel / fTrail;
  }

  // where it ends
  CVector vTail = (CVector&)pcShot->m_vPos - GetScaled(vAim, fLength);
  CVector vFrom;
  {
    CVector vRel;
    SetDifference(vRel, vTail, (CVector&)pcFrame->m_vPos);
    vFrom = vRel;
  }
  CVector vCam;
  vCam.z = DotXZY(vFrom, (CVector&)pcFrame->m_vDir);
  if (vCam.z == 0.0f || (!bAway && vCam.z < NEAR_SHOT)) return;

  // from which side it is seen
  float fDist = vTo.GetLenRoot();
  if (fDist < MIN_VECTOR_LEN) return;
  vTo /= fDist;
  vFrom.NormalizeLen();
  float fToCos = Abs(DotXYZ(vTo, vAim));
  float fFromCos = Abs(DotXYZ(vFrom, vAim));
  DWORD dwColor = psInfo->dwColor;
  DWORD dwEndColor = psInfo->dwEndColor;

  // the directions of its square, across and along
  CVector vRight;
  CVector vUp;
  CVector vBack;
  float fToAngle = acosf(fToCos);
  float fFromAngle = acosf(fFromCos);
  bAway = true;  // from here on: the beam is seen from the side
  if (ABS(fToAngle - fFromAngle) >= MIN_BEAM_ANGLE && fFromCos >= 0.0f) {
    vRight.Cross(vAim, vFrom);
    vRight.NormalizeLen();
    vUp.Cross(vRight, pcFrame->m_vDir);
    vUp.NormalizeLen();
    vBack = -(CVector&)pcShot->m_vAim;
  } else {
    bAway = false;
    vRight.Cross(vAim, pcFrame->m_vRight);
    vRight.NormalizeLen();
    vUp.Cross(vRight, pcFrame->m_vDir);
    vUp.NormalizeLen();
    vBack = -(CVector&)pcShot->m_vAim;
  }

  // wider when far away; a line when even that is too thin
  float fFullWidth = fWidth;
  float fMinDist = fView * fFullWidth * 0.5f;
  if (fDist > fMinDist)
    fWidth = Interpolate(fDist, fMinDist, 1.0f, FAR_SHOT_DIST, FAR_SHOT_WIDTH) *
             (fDist / fView * 2.0f);
  if (fView * fWidth / fDist < MIN_SHOT_WIDTH) {
    m_cLists[ceListLines].AddLine(&vTail, psInfo->dwLineEndColor,
                                  &pcShot->m_vPos, psInfo->dwLineColor);
    return;
  }

  // cut off what reaches behind the camera
  if (vCam.z <= NEAR_CUT_DIST) fLength -= NEAR_SHOT - vCam.z + 1.0f;
  SRect rcTip;
  SRect rcBeam;
  rcTip.SetPosSize(0, 0, TIP_SIZE, TIP_SIZE);
  rcBeam.SetPosSize(0, BEAM_TOP, -(int)(fBright * -(float)COLOR_MAX), TIP_SIZE);
  vRight *= fWidth;
  vUp *= fWidth;
  vBack *= fLength;
  CVector vPos = (CVector&)pcShot->m_vPos;
  CGfxList* pcList = &m_cLists[ceListQuads];
  // seen from its end: a round spot
  if (fToCos > END_ON_COS && fFromCos > END_ON_COS) {
    CVector vCenter = vPos + vBack * TIP_PLACE * fBright;
    int iFirst = pcList->AddRect(true);
    pcList->SetVertex(iFirst, vCenter + vRight - vUp);
    pcList->SetVertex(iFirst + 1, vCenter + vRight + vUp);
    pcList->SetVertex(iFirst + 2, vCenter - vRight + vUp);
    pcList->SetVertex(iFirst + 3, vCenter - vRight - vUp);
    SetQuadColor(pcList, iFirst, RECT_CORNERS, dwColor);
    pcList->SetTexRect(iFirst, 0, &rcTip, SHOT_TEXTURE_SIZE, SHOT_TEXTURE_SIZE);
  }
  // seen from the side: the beam
  if (bAway) {
    int iFirst = pcList->AddRect(true);
    SetCorner(pcList, iFirst, vPos + vRight);
    SetCorners(pcList, iFirst, vPos, vRight, vBack);
    SetQuadColor(pcList, iFirst, 1, dwColor);
    SetQuadColor(pcList, iFirst + 1, 2, dwEndColor);
    SetQuadColor(pcList, iFirst + 3, 1, dwColor);
    pcList->SetTexRect(iFirst, 0, &rcBeam, SHOT_TEXTURE_SIZE,
                       SHOT_TEXTURE_SIZE);
  }
}

// FUNCTION: AOA_2_8_0 0x532F60
// ?Draw@CDxGunshot@@QAEXPAUIDirect3DDevice7@@@Z
void CDxGunshot::Draw(IDirect3DDevice7* piDevice) {
  CDxRenderStates* pcStates = &g_pcGfx->m_c3DSurface.m_cRenderStates;
  pcStates->Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  pcStates->Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  CDxStageStates* pcStages = &m_pcTarget->m_cStageStates;
  pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  pcStages->Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  pcStages->Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  pcStages->Set(0u, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  pcStages->Set(0u, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  g_pcGfx->GetImageMgr()->UnbindAll();
  for (unsigned int i = 0u; i < m_cLists.GetCount(); i++) {
    CGfxList* pcList = &m_cLists[i];
    if (pcList->GetVertexCount()) {
      if (i == ceListLines)
        pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
      else if (i == ceListQuads) {
        pcStages->Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
        Select(0u);
      }
      pcList->Draw(piDevice, 0u);
    }
  }
}
