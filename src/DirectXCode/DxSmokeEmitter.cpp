// The emitters of the .sfx effects and the groups they belong to (original:
// D:\dv\aoa\Src\DirectXCode\DxSmokeEmitter.cpp, 0x540CE0-0x5466DF).
// clang-format off: the headers need each other in this order
#if AOA_VERSION >= AOA_2_9_2
#include <windows.h>  // the graphics library of 2.9.2 has no MFC
#include <comdef.h>  // not used here, a guess: with it the copies of the header's
                     // inlines come last, as in the exe (docs/pch.md)
#else
#include "StdAfx.h"
#endif
#include <math.h>
#include <d3d.h>
// clang-format on
#include "DxSmokeEmitter.hpp"
#include "AoA_Notify.hpp"

#include "Random.hpp"
#line 116 "D:\\dv\\aoa\\Src\\DirectXCode\\DxSmokeEmitter.cpp"

#define MIN_STEP_TIME 15u         // ms, shorter steps are put off
#define MAX_STEP_TIME 250u        // longer ones are cut
#define DEFAULT_RATE 1.5f         // particles a second
#define DEFAULT_LIFETIME 15000u   // ms, of a particle
#define DEFAULT_DURATION 120000u  // ms
#define DEFAULT_PARTICLE_SIZE 1.5f, 3.0f
#define DEFAULT_PARTICLE_GROWTH 0.3f, 0.4f
#define DEFAULT_PARTICLE_SPREAD 1.2f
#define DEFAULT_PARTICLE_SCALE 0.75f  // of width and height
#define DEFAULT_START_COLOR 255u, 255u, 255u, 150u
#define DEFAULT_END_COLOR 202u, 201u, 181u, 5u
#define DEFAULT_EMITTER_OUTER_SIZE 10.0f
#define FULL_WHITE 255, 255, 255, 255
#define CLEAR_WHITE 255, 255, 255, 0
#define PICTURE_COLUMNS 4  // the texture has 4 x 4 pictures of smoke
#define PICTURE_FRAMES 16
#define PICTURE_PART 0.25f, 0.25f
#define PARTICLES_STEP 64u  // how the lists grow
#define VERTICES_STEP 2400u
#define INDICES_STEP 600u
#define EMITTERS_STEP 5u
#define MIN_PARTICLE_DIST 0.01f
#define GAP_OVERLAP 0.2f    // particles that overlap less get one between them
#define THIN_OVERLAP 0.8f   // of those that overlap more one goes earlier
#define THIN_OUT_TIME 500u  // ms
#define MIN_PARTICLE_ANGLE_SIZE 5.0f  // pixels, smaller ones count as points
// what each version of the effect files added
#define FX_VER_DELAY 2u
#define FX_VER_GROUP 3u  // and turned y and z round
#define FX_VER_GAPS 4u
#define FX_VER_FADE 5u
#define FX_VER_THERMAL 6u
#define FX_VER_CENTERED 7u
#define FX_VER_TEXTURE 8u
#define FX_VER_KEYS 9u  // width, height, rate and color over a particle's life
#define FX_VER_SPREAD_KEYS 10u
#define FX_VER_TURN_KEYS 11u
#define FX_VER_STATES 12u  // render and texture stage states
#if AOA_VERSION >= AOA_2_9_2
#define FX_VER_ENDLESS 13u  // a duration of 0 stands for no end
#define FX_VER_TEXTURE_ROWS 14u
#define SHORTEST_DURATION 100u  // ms, for 0 in older files
#define PICTURE_BIAS 0.05f      // how far puffs are drawn in front
#define MOST_START_ANGLE 89     // degrees, that a new puff is turned
#endif
// more than 60 degrees beside the view is not drawn
#define LEAST_VIEW_COS 0.5f
#define SMOKE_NEAREST 2.0f
#if AOA_VERSION >= AOA_2_9_2
// SYNTHETIC: AOA_2_9_2 0x571970
// $E
// SYNTHETIC: AOA_2_9_2 0x571980
// $E
static CRandom s_cRandom;
// which axis points up in new emitters; nothing sets it
extern int g_iUpAxis;
#else
extern CRandom* g_pcRandom;  // 0x5E34EC
#endif

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x571BB0
// ?ChangeUpAxis@@YAXHHPAVCVector@@@Z
// turns a vector for another axis that points up
void ChangeUpAxis(int iFrom, int iTo, CVector* pvVec) {
  if ((iFrom == FX_UP_AXIS_Y && iTo == FX_UP_AXIS_Z) ||
      (iFrom == FX_UP_AXIS_Z && iTo == FX_UP_AXIS_Y)) {
    pvVec->x = -pvVec->x;
    float fY = pvVec->y;
    pvVec->y = pvVec->z;
    pvVec->z = fY;
  } else if ((iFrom == FX_UP_AXIS_Y_BACK && iTo == FX_UP_AXIS_Y) ||
             (iFrom == FX_UP_AXIS_Y && iTo == FX_UP_AXIS_Y_BACK)) {
    pvVec->z = -pvVec->z;
  } else if ((iFrom == FX_UP_AXIS_Y_BACK && iTo == FX_UP_AXIS_Z) ||
             (iFrom == FX_UP_AXIS_Z && iTo == FX_UP_AXIS_Y_BACK)) {
    pvVec->x = -pvVec->x;
    float fY = pvVec->y;
    pvVec->y = pvVec->z;
    pvVec->z = -fY;
  }
}

#endif
// FUNCTION: AOA_2_8_0 0x540CE0
// ??0CDxSmokeEmitter@@QAE@H@Z
#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x571C30
// ??0CDxSmokeEmitter@@QAE@XZ
CDxSmokeEmitter::CDxSmokeEmitter()
#else
CDxSmokeEmitter::CDxSmokeEmitter(int iUpAxis)
#endif
    : m_cRenderStates(true),
      m_cWidths(true),
      m_cHeights(true),
      m_cRates(true),
      m_cSpreads(true),
      m_cDrags(true),
      m_cFollows(true),
      m_cColors(true),
      m_cTurns(true) {
#if AOA_VERSION >= AOA_2_9_2
  m_iUpAxis = g_iUpAxis;
  m_uId = 0u;
  m_uGroup = 0u;
#else
  m_uId = 0u;
  m_iUpAxis = iUpAxis;
#endif
  m_pcMgr = NULL;
  m_bDone = true;
  m_bSingle = false;
#if AOA_VERSION >= AOA_2_9_2
  m_bEnds = true;
#endif
  m_bUnused = true;
  m_bFillGaps = false;
  m_bPushed = false;
  m_bThinOut = false;
  m_bCentered = true;
#if AOA_VERSION >= AOA_2_9_2
  m_bTexByRows = true;
#endif
  m_fRate = DEFAULT_RATE;
  m_cParticles.SetSimpleCopy(true);
  m_cParticles.SetGrowBy(PARTICLES_STEP);
  m_dwLastTime = 0u;
  m_dwRest = 0u;
  m_dwLifetime = DEFAULT_LIFETIME;
  m_iDelayRange =
      0;  // set twice; the exe shows that one member is, but not which
  m_dwStart = 0u;
  m_iDelay = 0;
  m_iStartDelay = 0;
  m_iDelayRange = 0;
  m_sSize.Set(DEFAULT_PARTICLE_SIZE);
  m_sGrowth.Set(DEFAULT_PARTICLE_GROWTH);
  m_fFadePart = 1.0f;
  m_fPushFactor = 1.0f;
  m_dwVertices = 0u;
  m_uThermal = 0u;
  m_bPlaced = false;
  m_sTexSize.Set(PICTURE_PART);
#if AOA_VERSION < AOA_2_9_2
  m_iTexColumns = PICTURE_COLUMNS;
#endif
  m_iTexFrames = PICTURE_FRAMES;
  m_dwTexTime = 0u;
  m_bAlongPath = true;
  m_cFollows.Add(SFxKey(0.0f, 1.0f));
  m_cDrags.Add(SFxKey(0.0f, 0.0f));
  m_cSpreads.Add(SFxKey(0.0f, DEFAULT_PARTICLE_SPREAD));
  m_cRates.Add(SFxKey(0.0f, DEFAULT_RATE));
  m_cTurns.Add(SFxKey(0.0f, 0.0f));
  m_cWidths.Add(SFxKey(0.0f, DEFAULT_PARTICLE_SCALE));
  m_cHeights.Add(SFxKey(0.0f, DEFAULT_PARTICLE_SCALE));
  m_cColors.Add(SFxColorKey(0.0f, FULL_WHITE));
  m_cColors.Add(SFxColorKey(1.0f, CLEAR_WHITE));
  m_cTexture = "SmokeFx3b.tga";
  m_dwTexture = 0u;
  m_bNewTexture = true;
  m_dwDuration = DEFAULT_DURATION;
  m_dwAge = 0u;
#if AOA_VERSION < AOA_2_9_2
  m_sStartColor.Set(DEFAULT_START_COLOR);
  m_sEndColor.Set(DEFAULT_END_COLOR);
#endif
  m_cShape.m_vUnusedScale.SetAll(DEFAULT_PARTICLE_SPREAD);
  m_cShape.m_vOuter.SetAll(DEFAULT_EMITTER_OUTER_SIZE);
  m_cShape.m_vFalloff.Clear();
  SFxKey& rsKey = m_cShape.m_cKeys[0u];
  rsKey.m_fAt = 0.0f;
#if AOA_VERSION >= AOA_2_9_2
  rsKey.m_fValue = 0.5f;
#else
  rsKey.m_fValue = 0.0f;
#endif
  switch (m_iUpAxis) {
    case FX_UP_AXIS_Y:
#if AOA_VERSION >= AOA_2_9_2
    case FX_UP_AXIS_Y_BACK:
#endif
      m_cShape.SetDir(0.0f, 1.0f, 0.0f);
      break;
    case FX_UP_AXIS_Z:
      m_cShape.SetDir(0.0f, 0.0f, 1.0f);
      break;
  }
  CDxRenderStates::MakeList(&m_cRenderStates, true, true, NO_ALPHA_TEST);
  CDxStageStates::MakeList(&m_acStageStates[0], true, true, true, true);
  m_cRenderStates.Add(SMeshState(D3DRENDERSTATE_ZWRITEENABLE, FALSE));
  m_cRenderStates.Add(SMeshState(D3DRENDERSTATE_ZENABLE, TRUE));
  m_cRenderStates.Add(SMeshState(D3DRENDERSTATE_LIGHTING, FALSE));
#if AOA_VERSION >= AOA_2_9_2
  m_cList.Setup(false, true, false, 1u);
#else
  m_cList.m_ePrimType = D3DPT_TRIANGLELIST;
  m_cList.SetFVF(D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);
  m_cList.Rebuild();
#endif
  m_cList.m_cDataArray.SetGrowBy(VERTICES_STEP);
  m_cList.m_cIndices.SetGrowBy(INDICES_STEP);
#if AOA_VERSION >= AOA_2_9_2
  Start();
#else
  Restart();
#endif
}

// FUNCTION: AOA_2_8_0 0x541440
// ??1CDxSmokeEmitter@@QAE@XZ
CDxSmokeEmitter::~CDxSmokeEmitter() {
  if (m_pcMgr && !m_cGroup.IsEmpty()) {
    CGfxSfx* pcGroup = m_pcMgr->Find(m_cGroup, 0u);
    if (pcGroup) pcGroup->RemoveEmitter(GetId(), false);
  }
}

// FUNCTION: AOA_2_8_0 0x541640
// ?Assign@CDxSmokeEmitter@@QAEXABV1@@Z
void CDxSmokeEmitter::Assign(const CDxSmokeEmitter& rcOther) {
  m_cName = rcOther.m_cName;
  m_cTexture = rcOther.m_cTexture;
  m_dwTexture = rcOther.m_dwTexture;
  m_uThermal = rcOther.m_uThermal;
  m_cShape = rcOther.m_cShape;
  m_dwDuration = rcOther.m_dwDuration;
#if AOA_VERSION < AOA_2_9_2
  m_sStartColor = rcOther.m_sStartColor;
  m_sEndColor = rcOther.m_sEndColor;
#endif
  m_fRate = rcOther.m_fRate;
  m_sGrowth = rcOther.m_sGrowth;
  m_sSize = rcOther.m_sSize;
  m_dwLifetime = rcOther.m_dwLifetime;
  m_iDelay = rcOther.m_iDelay;
  m_iDelayRange = rcOther.m_iDelayRange;
  m_fFadePart = rcOther.m_fFadePart;
  m_bCentered = rcOther.m_bCentered;
#if AOA_VERSION >= AOA_2_9_2
  m_bTexByRows = rcOther.m_bTexByRows;
#endif
  m_bAlongPath = rcOther.m_bAlongPath;
  m_bPlaced = rcOther.m_bPlaced;
  m_fPushFactor = rcOther.m_fPushFactor;
  m_sTexSize = rcOther.m_sTexSize;
#if AOA_VERSION < AOA_2_9_2
  m_iTexColumns = rcOther.m_iTexColumns;
#endif
  m_iTexFrames = rcOther.m_iTexFrames;
  m_dwTexTime = rcOther.m_dwTexTime;
  m_cWidths = rcOther.m_cWidths;
  m_cHeights = rcOther.m_cHeights;
  m_cRates = rcOther.m_cRates;
  m_cTurns = rcOther.m_cTurns;
  m_cSpreads = rcOther.m_cSpreads;
  m_cDrags = rcOther.m_cDrags;
  m_cFollows = rcOther.m_cFollows;
  m_cColors = rcOther.m_cColors;
  m_vLastPos = rcOther.m_vLastPos;
  m_bNewTexture = true;
  m_bFillGaps = rcOther.m_bFillGaps;
  m_bThinOut = rcOther.m_bThinOut;
  m_bPushed = rcOther.m_bPushed;
#if AOA_VERSION >= AOA_2_9_2
  m_cList.Clear(false);
#else
  m_cList.Reset();
#endif
  m_dwVertices = 0u;
  m_dwAge = 0u;
  m_dwLastTime = 0u;
  m_dwRest = 0u;
  m_dwStart = 0u;
  m_iStartDelay = 0;
  m_vBoxMin = rcOther.m_vBoxMin;
  m_vUnusedA = rcOther.m_vUnusedA;
  m_vUnusedB = rcOther.m_vUnusedB;
  m_vUnusedC = rcOther.m_vUnusedC;
#if AOA_VERSION >= AOA_2_9_2
  m_cParticles.Remove(-1, -1);
  CVector vPos = m_cShape.m_vPos;
  ChangeUpAxis(rcOther.m_iUpAxis, m_iUpAxis, &vPos);
  m_cShape.SetPos(vPos);
  CVector vDir = m_cShape.m_vDir;
  ChangeUpAxis(rcOther.m_iUpAxis, m_iUpAxis, &vDir);
  m_cShape.SetDir(vDir);
#else
  m_cParticles.Remove(-1, -1);
  if (rcOther.m_iUpAxis == FX_UP_AXIS_Y && m_iUpAxis == FX_UP_AXIS_Z) {
    CVector vPos = m_cShape.m_vPos;
    vPos.x = -vPos.x;
    float fY = vPos.y;
    vPos.y = vPos.z;
    vPos.z = fY;
    m_cShape.SetPos(vPos.x, vPos.y, vPos.z);
    CVector vDir = m_cShape.m_vDir;
    vDir.x = -vDir.x;
    fY = vDir.y;
    vDir.y = vDir.z;
    vDir.z = fY;
    m_cShape.SetDir(vDir.x, vDir.y, vDir.z);
  }
#endif
  m_bSingle = rcOther.m_bSingle;
  m_bUnused = rcOther.m_bUnused;
#if AOA_VERSION >= AOA_2_9_2
  m_bEnds = rcOther.m_bEnds;
#endif
  m_cRenderStates = rcOther.m_cRenderStates;
  for (int i = 0; i < FX_TEXTURE_STAGES; i++)
    m_acStageStates[i] = rcOther.m_acStageStates[i];
}

// FUNCTION: AOA_2_8_0 0x541BB0
// ?Scale@CDxSmokeEmitter@@QAEXM@Z
void CDxSmokeEmitter::Scale(float fScale) {
  unsigned int i;
  m_cShape.Scale(fScale);
  m_sGrowth.x *= fScale;
  m_sGrowth.y *= fScale;
  m_sSize.x *= fScale;
  m_sSize.y *= fScale;
  m_vBoxMin *= fScale;
  for (i = 0u; i < m_cWidths.m_uCount; i++) m_cWidths[i].m_fValue *= fScale;
  for (i = 0u; i < m_cHeights.m_uCount; i++) m_cHeights[i].m_fValue *= fScale;
  for (i = 0u; i < m_cRates.m_uCount; i++) m_cRates[i].m_fAt *= fScale;
  for (i = 0u; i < m_cTurns.m_uCount; i++) m_cTurns[i].m_fAt *= fScale;
}

// FUNCTION: AOA_2_8_0 0x541CE0
// ?IsDone@CDxSmokeEmitter@@QAE_NXZ
bool CDxSmokeEmitter::IsDone() {
#if AOA_VERSION >= AOA_2_9_2
  if (!m_bEnds) return false;
#endif
  if (m_dwDuration && m_dwStart > 0u && m_dwAge > m_dwDuration + m_dwLifetime &&
      m_cParticles.m_uCount == 0u)
    return true;
  return false;
}
// where the smoke comes out, in the world
static inline const CVector& GetWorldPos(const CFxShape& rcShape) {
  const CVector& rvPos = rcShape.m_vWorldPos;
  return rvPos;
}

// FUNCTION: AOA_2_8_0 0x541D20
// ?Restart@CDxSmokeEmitter@@QAEXXZ
void CDxSmokeEmitter::Restart() {
  m_cParticles.Empty();
#if AOA_VERSION >= AOA_2_9_2
  m_cList.Empty();
#else
  m_cList.Reset();
#endif
  m_dwLastTime = 0u;
  m_dwRest = 0u;
  m_dwAge = 0u;
  m_dwStart = 0u;
  m_dwVertices = 0u;
  m_bDone = false;
  m_vLastPos = m_cShape.GetWorldPos();
#if AOA_VERSION >= AOA_2_9_2
  m_iStartDelay = m_iDelay + s_cRandom.RandRange(0, m_iDelayRange);
#else
  m_iStartDelay = m_iDelay + g_pcRandom->RandRange(0, m_iDelayRange);
#endif
}
#if AOA_VERSION >= AOA_2_9_2

// FUNCTION: AOA_2_9_2 0x572C10
// ?RemoveOldParticles@CDxSmokeEmitter@@QAEXXZ
void CDxSmokeEmitter::RemoveOldParticles() {
  unsigned int uAt = 0u;
  for (unsigned int uLeft = m_cParticles.m_uCount; uLeft > 0u; uLeft--) {
    SFxParticle* psParticle = m_cParticles.m_pacList + uAt;
    if (psParticle->m_dwAge > psParticle->m_dwLifetime)
      m_cParticles.Remove(uAt, uAt);
    else
      uAt++;
  }
}
#endif

inline CVector operator/(const CVector& rvVec, float fDivisor) {
  return CVector(rvVec.x / fDivisor, rvVec.y / fDivisor, rvVec.z / fDivisor);
}

// half the way
static inline CVector GetHalf(const CVector& rvVec) { return rvVec * 0.5f; }

// turns a new puff to the camera
static inline void Look(SFxParticle* psNew, CDx7Api::SView* psView) {
#if AOA_VERSION >= AOA_2_9_2
  psNew->m_vRight = (psView->*psView->m_pfnGetRight)();
  psNew->m_vUp = (psView->*psView->m_pfnGetUp)();
#else
  psNew->m_vRight = (const CVector&)psView->m_cFrame.m_vRight;
  psNew->m_vUp = (const CVector&)psView->m_cFrame.m_vUp;
#endif
}

// the next of the shapes that push puffs away
static inline CFxShape* GetNextShape(CFxShapeList& rcShapes) {
  return rcShapes.GetNext();
}
// moves a puff to another place in the list
static inline void MoveParticle(CVarArray<SFxParticle>& rcParticles, int iFrom,
                                int iTo) {
  rcParticles.MoveItem(iFrom, iTo);
}
// copies a vector of a puff
static inline void CopyVector(CVector& rvPlace, const CVector& rvPos) {
  rvPlace = rvPos;
}
// whether a puff has lived its time
static inline bool IsTooOld(const SFxParticle& rsParticle) {
  return rsParticle.m_dwAge > rsParticle.m_dwLifetime;
}
// drops a puff from the list
static inline void RemoveParticle(CVarArray<SFxParticle>& rcParticles,
                                  unsigned int uIndex) {
  rcParticles.Remove(uIndex, uIndex);
}

// the way in which the smoke comes out
static inline const CVector& GetDir(const CFxShape& rcShape) {
#if AOA_VERSION >= AOA_2_9_2
  return rcShape.m_vWorldDir;
#else
  return rcShape.m_vDir;
#endif
}
// how a shape changes with time
static inline const CFxKeys& GetKeys(const CFxShape& rcShape) {
  return rcShape.m_cKeys;
}
// the size of a puff
static inline float GetSize(const SFxParticle* psParticle) {
  return psParticle->m_fSize;
}
// how long a puff is to live, in ms
static inline void SetLifetime(SFxParticle* psParticle, DWORD dwLifetime) {
  psParticle->m_dwLifetime = dwLifetime;
}

// the length of a vector, by way of its parts
static inline float GetVectorLen(const CVector& rvVec) {
  float fY = rvVec.y;
  float fZ = rvVec.z;
  float fX = rvVec.x;
  return (float)sqrt((fX * fX + fY * fY) + fZ * fZ);
}

// a dot product, summed up in the order z, y, x
static inline float GetDot(const D3DVECTOR& rvA, const D3DVECTOR& rvB) {
  return ((rvA.z * rvB.z) + rvA.y * rvB.y) + rvA.x * rvB.x;
}

// FUNCTION: AOA_2_8_0 0x541ED0
// ?Update@CDxSmokeEmitter@@QAE_NPAUSView@CDx7Api@@@Z
bool CDxSmokeEmitter::Update(CDx7Api::SView* psView) {
  if (!IsStrEmpty(m_cGroup) && !m_bPlaced) return false;
  DWORD dwNow = psView->m_dwTime;
  DWORD dwTime = dwNow;
  // when it starts and when it is done
  if (m_dwStart == 0u) {
    Restart();
    m_dwStart = psView->m_dwTime;
  }
  if (m_dwDuration != 0u && m_dwAge >= m_dwDuration &&
      m_cParticles.GetCount() == 0u)
    m_bDone = true;
  if (dwNow - m_dwStart < (DWORD)m_iStartDelay) return true;
  dwTime = m_dwLastTime != 0u ? dwNow - m_dwLastTime : 0u;
  float fSeconds = dwTime / MS_PER_SECOND_F;
  float fAt = (float)m_dwAge / m_dwDuration;
  // the first one
  if (dwTime == 0u && !m_bSingle) {
    unsigned int uNew = m_cParticles.AddNew(1u);
    SFxParticle* psNew = &m_cParticles[uNew];
    CopyVector(psNew->m_vPos, GetWorldPos(m_cShape));
    psNew->m_dwAge = 0u;
    float fSize = m_sSize.y * 0.5f;
    psNew->m_fSize = fSize;
    SetLifetime(psNew, m_dwLifetime);
    CopyVector(psNew->m_vDir, GetDir(m_cShape));
    m_cShape.Spread(psNew, GetKeyValue(m_cSpreads, fAt, 0.0f));
    CopyVector(psNew->m_vSpeed, m_cShape.m_vSpeed);
    Look(psNew, psView);
  }
#if AOA_VERSION < AOA_2_9_2
  if (m_dwLastTime != 0u && dwTime < MIN_STEP_TIME) return false;
#endif
  if (dwTime > MAX_STEP_TIME) dwTime = MAX_STEP_TIME;
  // how far it has moved, and how many new ones that makes
  float fFollow = GetKeyValue(m_cFollows, 0.0f, 0.0f);
  const CVector& rvPos = GetWorldPos(m_cShape);
  CVector vMove = rvPos - m_vLastPos;
  float fWay = (1.0f - fFollow) * vMove.GetLength() / fSeconds;
  float fRate = GetKeyValue(m_cRates, fWay, 0.0f);
  DWORD dwDue = dwTime + m_dwRest;
  DWORD dwNew = (DWORD)(dwDue * fRate / MS_PER_SECOND_F);
  if (!m_bSingle && dwNew != 0u && m_dwAge < m_dwDuration) {
    // new ones along the way since the last picture
    CVector vStep = vMove / dwNew;
    CVector vPos = m_vLastPos + vStep;
    DWORD dwFirst = m_cParticles.AddNew(dwNew);
    for (DWORD i = 0u; i < dwNew; i++) {
      SFxParticle* psNew = &m_cParticles[dwFirst + i];
      CopyVector(psNew->m_vPos, vPos);
      psNew->m_dwAge = 0u;
      float fSize = m_sSize.y * 0.5f;
      psNew->m_fSize = fSize;
      SetLifetime(psNew, m_dwLifetime);
      CopyVector(psNew->m_vDir, GetDir(m_cShape));
      m_cShape.Spread(psNew, GetKeyValue(m_cSpreads, fAt, 0.0f));
#if AOA_VERSION >= AOA_2_9_2
      psNew->m_fAngle =
          s_cRandom.RandRange(-MOST_START_ANGLE, MOST_START_ANGLE) * DEGREE;
#endif
      CopyVector(psNew->m_vSpeed, vMove / fSeconds);
      Look(psNew, psView);
      vPos += vStep;
    }
  }
  // how much it is seen from the front or back
  float fViewY = rvPos.y - psView->GetPos().y;
  CVector vView(rvPos.x - psView->GetPos().x, fViewY,
                rvPos.z - psView->GetPos().z);
#if AOA_VERSION >= AOA_2_9_2
  float fStretch = ABS(GetDot(vView, m_cShape.m_vWorldDir));
  float fDist = vView.GetLenRoot();
#else
  float fStretch = ABS(vView.Dot(m_cShape.m_vWorldDir));
  float fDist = vView.GetLen();
#endif
  if (fDist < MIN_PARTICLE_DIST) return false;
  fStretch /= fDist;
  // move them: by their speed, with the emitter, and by what pushes them
  m_dwVertices = 0u;
  m_cList.Clear(false);
  if (m_cParticles.GetCount() != 0u) {
    if (!m_bSingle) {
      int i;
      for (i = 0; i < (int)m_cParticles.GetCount(); i++) {
        SFxParticle* psParticle = &m_cParticles[i];
#if AOA_VERSION < AOA_2_9_2
        CVector vPush;
        if (m_bPushed)
          vPush = GetDir(m_cShape) * GetKeyValue(GetKeys(m_cShape), 0.0f, 0.0f);
#endif
        float fAge = (float)psParticle->m_dwAge / psParticle->m_dwLifetime;
        float fSpeed = GetKeyValue(m_cDrags, fAge, 0.0f);
        if (fSpeed != 0.0f && psParticle->m_dwAge > 0u)
          psParticle->m_vPos += psParticle->m_vSpeed * (fSpeed * fSeconds);
        float fWith = GetKeyValue(m_cFollows, fAge, 0.0f);
        if (fWith != 0.0f && psParticle->m_dwAge > 0u)
          psParticle->m_vPos += vMove * fWith;
        m_cShape.Push(dwTime, fAge, psParticle, 1.0f);
#if AOA_VERSION >= AOA_2_9_2
        if (m_pcMgr != NULL && m_fPushFactor != 0.0f)
          for (CFxShape* pcShape = m_pcMgr->m_cShapes.GetFirst(); pcShape;
               pcShape = GetNextShape(m_pcMgr->m_cShapes))
            pcShape->PushAway(dwTime, 0.0f, psParticle, m_fPushFactor);
#else
        if (m_pcMgr != NULL) {
          CGfxSfx* pcGroup = m_pcMgr->FindGroup(m_cGroup.m_pcStr);
          if (pcGroup != NULL) {
            CFxShapeList& rcShapes = pcGroup->m_cShapes;
            for (CFxShape* pcShape = rcShapes.GetFirst(); pcShape;
                 pcShape = GetNextShape(rcShapes))
              if (pcShape->Push(dwTime, 0.0f, psParticle, 1.0f) && m_bPushed)
                vPush += GetDir(*pcShape) *
                         GetKeyValue(GetKeys(*pcShape), 0.0f, 0.0f);
          }
        }
        // nothing else uses vPush; the exe shows that x and z are named here,
        // not the text of the line
        TRACE("Push %f %f\n", vPush.x, vPush.z);
#endif
      }
      // close the gaps between them, or mark the ones that are too near
      int iCount = m_cParticles.GetCount();
      int iAdded = 0;
      for (i = 0; i < iCount; i++) {
        SFxParticle* psParticle = &m_cParticles[iAdded + i];
        if (psParticle->m_dwShorten > 0u || i + 1 >= iCount) continue;
        SFxParticle* psNext = &m_cParticles[iAdded + i + 1];
#if AOA_VERSION >= AOA_2_9_2
        const CVector& rvHere = psParticle->m_vPos;
        const CVector& rvThere = psNext->m_vPos;
        float fX = rvHere.x - rvThere.x;
        float fY = rvHere.y - rvThere.y;
        float fZ = rvHere.z - rvThere.z;
        if (psParticle->m_fSize / psNext->m_fSize <= 2.0f) {
          float fDist = (float)sqrt(fX * fX + fY * fY + fZ * fZ);
          float fTouch = GetSize(psParticle) + psNext->m_fSize;
          float fOverlap = 1.0f - fDist / fTouch;
#else
        float fX = psParticle->m_vPos.x - psNext->m_vPos.x;
        float fY = psParticle->m_vPos.y - psNext->m_vPos.y;
        float fZ = psParticle->m_vPos.z - psNext->m_vPos.z;
        if (GetSize(psParticle) / GetSize(psNext) <= 2.0f) {
          float fOverlap = 1.0f - (float)sqrt(fX * fX + fY * fY + fZ * fZ) /
                                      (GetSize(psParticle) + psNext->m_fSize);
#endif
          if (fOverlap <= GAP_OVERLAP) {
            if (m_bFillGaps) {
              unsigned int uNew = m_cParticles.AddNew(1u);
              SFxParticle* psNew = &m_cParticles[uNew];
              *psNew = m_cParticles[iAdded + i + 1];
              SetLifetime(psNew, m_dwLifetime);
#if AOA_VERSION >= AOA_2_9_2
              psNew->m_vPos +=
                  (m_cParticles[iAdded + i].m_vPos - psNew->m_vPos) * 0.5f;
              m_cParticles.MoveItem(uNew, iAdded + i + 1);
#else
              CVector vGap = m_cParticles[iAdded + i].m_vPos - psNew->m_vPos;
              psNew->m_vPos += GetHalf(vGap);
              MoveParticle(m_cParticles, uNew, iAdded + i + 1);
#endif
              iAdded = iAdded + 1;
            }
#if AOA_VERSION >= AOA_2_9_2
          }
#else
          } else if (fOverlap > THIN_OVERLAP && m_bThinOut)
            psNext->m_dwShorten = THIN_OUT_TIME;
#endif
        }
      }
    }
    // draw them, the newest first
    float fFade = 1.0f;
    if (m_pcMgr != NULL)
      fFade = m_pcMgr->GetFade(&m_cShape.m_vPos) * m_fFadePart +
              (1.0f - m_fFadePart);
    for (int i = m_cParticles.GetCount() - 1u; i >= 0; i--)
      if (AddQuad(psView, &m_cParticles[i], m_dwVertices,
                  m_bSingle ? 0u : dwTime, fFade, fStretch))
        m_dwVertices = m_dwVertices + RECT_CORNERS;
    if (!m_bSingle) {
      // drop the ones that are too old
#if AOA_VERSION >= AOA_2_9_2
      RemoveOldParticles();
#else
      unsigned int uAt = 0u;
      for (unsigned int uLeft = m_cParticles.GetCount(); uLeft > 0u; uLeft--) {
        if (IsTooOld(m_cParticles[uAt]))
          RemoveParticle(m_cParticles, uAt);
        else
          uAt++;
      }
#endif
    }
  }
  if (!m_bSingle) {
    // the time that was not enough for another one counts next time
    if (fRate > 0.0f)
      m_dwRest += dwTime - (DWORD)(dwNew * MS_PER_SECOND_F / fRate);
    m_dwLastTime = dwNow;
    m_dwAge = m_dwAge + dwTime;
  }
  CopyVector(m_vLastPos, rvPos);
  return true;
}

// FUNCTION: AOA_2_8_0 0x5430F0
// ?GetNext@CFxShapeList@@QAEPAVCFxShape@@XZ
// one corner of a puff's quad
static inline void SetCorner(CGfxList& rcList, int iVertex, float fX, float fY,
                             float fZ) {
  rcList.SetVertex(iVertex, fX, fY, fZ);
}

// turns the puff the way of rcFrame
static inline void SetAxes(SFxParticle* psParticle, const CMatrix& rcFrame) {
  psParticle->m_vUp = (const CVector&)rcFrame.m_vDir;
  psParticle->m_vRight = (const CVector&)rcFrame.m_vRight;
}

// the same, y first
static inline float GetDotFromY(const D3DVECTOR& rvA, const D3DVECTOR& rvB) {
  return ((float)(rvA.y * rvB.y) + rvA.z * rvB.z) + rvA.x * rvB.x;
}

// adds to a sum
static inline void AddTo(float& rfSum, float fBy) { rfSum = rfSum + fBy; }

// FUNCTION: AOA_2_8_0 0x543230
// ?AddQuad@CDxSmokeEmitter@@QAE_NPAUSView@CDx7Api@@PAUSFxParticle@@KKMM@Z
bool CDxSmokeEmitter::AddQuad(CDx7Api::SView* psView, SFxParticle* psParticle,
                              DWORD dwVertex, DWORD dwTime, float fFade,
                              float fStretch) {
  // it grows older, and changes its size and color with its age
  psParticle->m_dwAge += dwTime;
#if AOA_VERSION < AOA_2_9_2
  if (m_bThinOut) psParticle->m_dwLifetime -= psParticle->m_dwShorten;
#endif
  DWORD dwAge = psParticle->m_dwAge;
  DWORD dwLifetime = psParticle->m_dwLifetime;
  if (dwAge > dwLifetime) return false;
  float fAt = (float)dwAge / dwLifetime;
  SFloatPair sSize;
  float fWidth = GetKeyValue(m_cWidths, fAt, 0.0f);
  sSize.x = fWidth;
  float fHeight = GetKeyValue(m_cHeights, fAt, 0.0f);
  sSize.y = fHeight;
  if (fWidth <= 0.0f || fHeight <= 0.0f) return false;
#if AOA_VERSION >= AOA_2_9_2
  SGfxColor sColor;
  GetKeyColor(m_cColors, fAt, &sColor);
#else
  DWORD dwColor = GetKeyColor(m_cColors, fAt);
#endif
  SFloatPair sHalf = sSize;
  sHalf.x *= 0.5f;
  sHalf.y *= 0.5f;
  // is it in sight?
  CVector vDir;
  vDir = psParticle->m_vPos - psView->GetPos();
  float fDist = GetVectorLen(vDir);
  if (fDist < SMOKE_NEAREST) return false;
  vDir /= fDist;
  float fSize = max(sHalf.x, sHalf.y);
#if AOA_VERSION >= AOA_2_9_2
  float fAngleSize = fSize * psView->m_fViewDist / fDist;
  float fCos =
      GetDot(vDir, (psView->*psView->m_pfnGetDir)()) / vDir.GetLength();
#else
  float fCos = GetDot(vDir, psView->m_cFrame.m_vDir) / vDir.GetLength();
#endif
  if (fCos <= LEAST_VIEW_COS) return false;
#if AOA_VERSION >= AOA_2_9_2
  if (fAngleSize > MIN_PARTICLE_ANGLE_SIZE)
#else
  if (fSize * psView->m_fViewDist / fDist > MIN_PARTICLE_ANGLE_SIZE)
#endif
    fCos = (float)cos((float)acos(fCos) - (float)asin(fSize / fDist));
  if (fCos != 0.0f && fCos < psView->m_fMinCos) return false;
  if (m_bAlongPath) {
    // along its path
#if AOA_VERSION >= AOA_2_9_2
    const CVector& rvViewRight = (psView->*psView->m_pfnGetRight)();
    const CVector& rvViewUp = (psView->*psView->m_pfnGetUp)();
    float fRight = GetDotFromY(rvViewRight, psParticle->m_vDir);
    float fUp = rvViewUp.x * psParticle->m_vDir.x +
                rvViewUp.y * psParticle->m_vDir.y +
                rvViewUp.z * psParticle->m_vDir.z;
#else
    float fRight = GetDotFromY(psParticle->m_vDir, psView->m_cFrame.m_vRight);
    float fUp = ((CVector&)psView->m_cFrame.m_vUp).Dot(psParticle->m_vDir);
#endif
    fStretch *= fStretch;
    fStretch *= fStretch;
    fUp += (1.0f - fUp) * ABS(fStretch);
    CVector vUp;
#if AOA_VERSION >= AOA_2_9_2
    vUp = (CVector&)rvViewRight * fRight + (CVector&)rvViewUp * fUp;
#else
    vUp = (CVector&)psView->m_cFrame.m_vRight * fRight +
          (CVector&)psView->m_cFrame.m_vUp * fUp;
#endif
#if AOA_VERSION >= AOA_2_9_2
    float fLen = vUp.GetLenDot();
#else
    float fLen = GetVectorLen(vUp);
#endif
    if (fLen != 0.0f) vUp /= fLen;
#if AOA_VERSION >= AOA_2_9_2
    if (m_iUpAxis == FX_UP_AXIS_Y_BACK)
      psParticle->m_vRight.Cross(vDir, vUp);
    else
#endif
      psParticle->m_vRight.Cross(vUp, vDir);
    psParticle->m_vRight.Normalize();
    psParticle->m_vUp = vUp;
    sHalf.y -= (sHalf.y - sHalf.x) * fStretch;
#if AOA_VERSION >= AOA_2_9_2
    // and turns by the keys, from the angle that it had at first
    float fTurn = GetKeyValue(m_cTurns, fAt, 0.0f);
    if (fTurn != 0.0f || psParticle->m_fAngle != 0.0f) {
      CVector vAxis;
      vAxis.Cross(psParticle->m_vUp, psParticle->m_vRight);
      CMatrix cTurn;
      const CVector& rvOldRight = psParticle->m_vRight;
      const CVector& rvOldUp = psParticle->m_vUp;
      cTurn.m_vRight = rvOldRight;
      cTurn.m_vUp = rvOldUp;
      cTurn.m_vDir = vAxis;
      psParticle->m_fAngle += (float)(dwTime / MS_PER_SECOND_F) * fTurn;
      cTurn.RotateAbout(vAxis, psParticle->m_fAngle);
      psParticle->m_vRight = (const CVector&)cTurn.m_vRight;
      psParticle->m_vUp = (const CVector&)cTurn.m_vUp;
    }
#endif
  } else {
    // it turns by the keys
    m_cShape.m_cFrame.RotateUp((float)(dwTime / MS_PER_SECOND_F) *
                               GetKeyValue(m_cTurns, fAt, 0.0f));
    SetAxes(psParticle, m_cShape.m_cFrame);
  }
  psParticle->m_fSize = max(sHalf.x, sHalf.y);
#if AOA_VERSION >= AOA_2_9_2
  sColor.ScaleRGB(fFade);
#endif
  // its four corners
  int iFirst = m_cList.AddRect(true);
#if AOA_VERSION >= AOA_2_9_2
  m_cList.SetColor(iFirst, RECT_CORNERS, sColor.GetARGB());
#else
  m_cList.SetColor(iFirst, RECT_CORNERS, dwColor);
#endif
  {
    CVector vPos;
    vPos = psParticle->m_vPos;
#if AOA_VERSION >= AOA_2_9_2
    // a little nearer, so that it is drawn in front
    float fBias =
        (fDist / (psView->m_fFarZ - psView->m_fNearZ) + PICTURE_BIAS) * 2.0f;
    vPos -= vDir * fBias;
#endif
    CVector vRight = psParticle->m_vRight * sHalf.x;
    CVector vUp = psParticle->m_vUp * sHalf.y;
    if (!m_bCentered) {
      AddTo(vPos.x, vUp.x);
      AddTo(vPos.y, vUp.y);
      AddTo(vPos.z, vUp.z);
    }
    float fZ = -vRight.z + vPos.z;
    float fY = -vRight.y + vPos.y;
    float fX = -vRight.x + vPos.x;
    SetCorner(m_cList, iFirst, fX + vUp.x, fY + vUp.y, fZ + vUp.z);
    SetCorner(m_cList, iFirst + 1, vPos.x + vRight.x + vUp.x,
              vPos.y + vRight.y + vUp.y, vPos.z + vRight.z + vUp.z);
    SetCorner(m_cList, iFirst + 2, vPos.x + vRight.x - vUp.x,
              vPos.y + vRight.y - vUp.y, vPos.z + vRight.z - vUp.z);
    SetCorner(m_cList, iFirst + 3, fX - vUp.x, fY - vUp.y, fZ - vUp.z);
  }
  // which picture of the texture it shows
  unsigned int uFrame;
  if (m_dwTexTime)
    uFrame = m_iTexFrames * dwAge / m_dwTexTime % m_iTexFrames;
  else
    uFrame = m_iTexFrames * dwAge / dwLifetime % m_iTexFrames;
#if AOA_VERSION >= AOA_2_9_2
  float fMinU;
  float fMinV;
  if (m_bTexByRows) {
    unsigned int uColumns = (unsigned int)(1.0f / m_sTexSize.x);
    fMinU = (uFrame % uColumns) * m_sTexSize.x;
    fMinV = (uFrame / uColumns) * m_sTexSize.y;
  } else {
    unsigned int uRows = (unsigned int)(1.0f / m_sTexSize.y);
    fMinU = (uFrame / uRows) * m_sTexSize.x;
    fMinV = (uFrame % uRows) * m_sTexSize.y;
  }
  SFVFUV sMax;
  sMax.u = fMinU + m_sTexSize.x;
  sMax.v = fMinV + m_sTexSize.y;
  m_cList.SetVertexUV(iFirst, 0u, fMinU, fMinV);
  m_cList.SetVertexUV(iFirst + 1, 0u, sMax.u, fMinV);
  m_cList.SetVertexUV(iFirst + 2, 0u, sMax.u, sMax.v);
  m_cList.SetVertexUV(iFirst + 3, 0u, fMinU, sMax.v);
#else
  unsigned int uColumn = uFrame % m_iTexColumns;
  unsigned int uRow = uFrame / m_iTexColumns;
  SFVFUV sMin;
  sMin.u = uColumn * m_sTexSize.x;
  sMin.v = uRow * m_sTexSize.y;
  SFVFUV sMax;
  sMax.u = sMin.u + m_sTexSize.x;
  sMax.v = sMin.v + m_sTexSize.y;
  m_cList.SetVertexUV(iFirst, 0u, sMin.u, sMin.v);
  m_cList.SetVertexUV(iFirst + 1, 0u, sMax.u, sMin.v);
  m_cList.SetVertexUV(iFirst + 2, 0u, sMax.u, sMax.v);
  m_cList.SetVertexUV(iFirst + 3, 0u, sMin.u, sMax.v);
#endif
  return true;
}

// FUNCTION: AOA_2_8_0 0x543C70
// ?Blend@SGfxColor@@QAEXABU1@M@Z
void SGfxColor::Blend(const SGfxColor& rsOther, float fOwn) {
  float fOther = 1.0f - fOwn;
  m_ucRed = (BYTE)(rsOther.m_ucRed * fOther + m_ucRed * fOwn + 0.5f);
  m_ucGreen = (BYTE)(rsOther.m_ucGreen * fOther + m_ucGreen * fOwn + 0.5f);
  m_ucBlue = (BYTE)(rsOther.m_ucBlue * fOther + m_ucBlue * fOwn + 0.5f);
  m_ucAlpha = (BYTE)(rsOther.m_ucAlpha * fOther + m_ucAlpha * fOwn + 0.5f);
}

// FUNCTION: AOA_2_8_0 0x543D50
// ?Draw@CDxSmokeEmitter@@QAEXPAUIDirect3DDevice7@@@Z
void CDxSmokeEmitter::Draw(IDirect3DDevice7* piDevice) {
  if (!m_pcMgr) return;
  if (m_bNewTexture) {
    m_dwTexture = m_pcMgr->LoadTexture(m_cTexture);
    m_bNewTexture = false;
  }
  if (m_dwTexture) m_pcMgr->BindTexture(m_dwTexture);
  g_pcGfx->m_c3DSurface.m_cRenderStates.SetAll(&m_cRenderStates, true);
  g_pcGfx->m_c3DSurface.m_cStageStates.SetAll(0u, &m_acStageStates[0], true);
  g_pcGfx->m_c3DSurface.m_cStageStates.Set(1u, D3DTSS_COLOROP, D3DTOP_DISABLE);
  m_cList.Draw(piDevice, (DWORD)-1);
}

#define FX_GROUP_VERSION 0x10000u

#define FX_EMITTER_MAGIC 0xE876DA7Au

// frees a list of keys, in 2.9.2 without the wrapper around Remove
#if AOA_VERSION >= AOA_2_9_2
#define FREE_KEYS(cKeys) cKeys.Remove(-1, -1)
#else
#define FREE_KEYS(cKeys) cKeys.RemoveAll()
#endif

#if AOA_VERSION >= AOA_2_9_2
inline SFxColorKey::SFxColorKey(float fAt, const SGfxColor& rsColor) {
  m_fAt = fAt;
  m_sColor = rsColor;
}
#endif

// FUNCTION: AOA_2_8_0 0x543E00
// ?Read@CDxSmokeEmitter@@QAE_NPAVCDataStream@@@Z
bool CDxSmokeEmitter::Read(CDataStream* pcStream) {
  unsigned int uMagic;
  pcStream->Read(uMagic);
  if (uMagic != FX_EMITTER_MAGIC) {
    pcStream->Rewind(sizeof(uMagic));
    return false;
  }
  unsigned int uVersion;
  pcStream->Read(uVersion);
  // a version that is not known is left out as a whole
#if AOA_VERSION >= AOA_2_9_2
  if (VERSION_MAJOR(uVersion) != FX_GROUP_VERSION)
    return ReadOther(pcStream, uVersion);
#else
  if (VERSION_MAJOR(uVersion) != FX_GROUP_VERSION) {
    pcStream->SkipBlock();
    return false;
  }
#endif
  unsigned int uSize;
  pcStream->Read(uSize);
  // what every version has
  pcStream->Read(m_cName);
  CVector vPos;
  pcStream->Read((CXYZ_f&)vPos);
  pcStream->Read((unsigned int&)m_dwDuration);
#if AOA_VERSION >= AOA_2_9_2
  unsigned int uStartColor;
  unsigned int uEndColor;
  pcStream->Read(uStartColor);
  pcStream->Read(uEndColor);
#else
  pcStream->Read(m_sStartColor);
  pcStream->Read(m_sEndColor);
#endif
  pcStream->Read(m_fRate);
  pcStream->ReadPair(m_sGrowth);
  pcStream->ReadPair(m_sSize);
  pcStream->Read((unsigned int&)m_dwLifetime);
  m_cShape.Read(pcStream);
  if (vPos.x != 0.0f || vPos.y != 0.0f || vPos.z != 0.0f) m_cShape.SetPos(vPos);
#if AOA_VERSION >= AOA_2_9_2
  pcStream->Skip(sizeof(unsigned int));  // an old count, always 0
#else
  unsigned int uLegacyCount;
  pcStream->Read(uLegacyCount);
  AOA_ASSERT(uLegacyCount == 0);
#endif
  // what came in later; an older file gets what matches it best
  unsigned int uMinor = VERSION_MINOR(uVersion);
  if (uMinor >= FX_VER_DELAY) {
    pcStream->Read((unsigned int&)m_iDelay);
    pcStream->Read((unsigned int&)m_iDelayRange);
    pcStream->Read(m_cTexture);
#if AOA_VERSION >= AOA_2_9_2
    if (m_cTexture.IsEmpty()) {
      g_cLog.Printf(
          "Warning (CDxSmokeEmitter::Read) texture name not specified in "
          "emitter(%s). Using default Smokefx3b.tga.",
          m_cName.Str());
      m_cTexture = "Smokefx3b.tga";
    }
#endif
  }
  if (uMinor >= FX_VER_GROUP) {
    unsigned int uFlag;
    pcStream->Read(uFlag);
#if AOA_VERSION >= AOA_2_9_2
    CVector vOld = m_cShape.GetPos();
    ChangeUpAxis(uFlag, m_iUpAxis, &vOld);
    m_cShape.SetPos(vOld);
    CVector vOldDir = m_cShape.GetDir();
    ChangeUpAxis(uFlag, m_iUpAxis, &vOldDir);
    m_cShape.SetDir(vOldDir);
#else
    if (uFlag == 0u && m_iUpAxis == FX_UP_AXIS_Z) {
      // the older files have y and z the other way round
      CVector vOld = m_cShape.GetPos();
      vOld.x = -vOld.x;
      float fY = vOld.y;
      vOld.y = vOld.z;
      vOld.z = fY;
      m_cShape.SetPos(vOld);
      vOld = m_cShape.GetDir();
      vOld.x = -vOld.x;
      fY = vOld.y;
      vOld.y = vOld.z;
      vOld.z = fY;
      m_cShape.SetDir(vOld);
    }
#endif
    pcStream->Read(m_cGroup);
  }
  if (uMinor >= FX_VER_GAPS) {
    unsigned int uFlag;
    pcStream->Read(uFlag);
    m_bFillGaps = uFlag != 0u;
    pcStream->Read(uFlag);
    m_bThinOut = uFlag != 0u;
    pcStream->Read(uFlag);
    m_bPushed = uFlag != 0u;
  } else {
    m_bFillGaps = false;
    m_bThinOut = true;
    m_bPushed = true;
  }
  if (uMinor >= FX_VER_FADE)
    pcStream->Read(m_fFadePart);
  else
    m_fFadePart = 1.0f;
  if (uMinor >= FX_VER_THERMAL) {
    unsigned int uThermal;
    pcStream->Read(uThermal);
    m_uThermal = uThermal;
  } else
    m_uThermal = 0u;
  if (uMinor >= FX_VER_CENTERED) {
    unsigned int uFlag;
    pcStream->Read(uFlag);
    m_bCentered = uFlag != 0u;
    pcStream->Read(m_fPushFactor);
  } else {
    m_bCentered = true;
    m_fPushFactor = 1.0f;
  }
  if (uMinor >= FX_VER_TEXTURE) {
    pcStream->ReadPair(m_sTexSize);
#if AOA_VERSION >= AOA_2_9_2
    pcStream->Skip(sizeof(unsigned int));  // the count of columns
#else
    pcStream->Read((unsigned int&)m_iTexColumns);
#endif
    pcStream->Read((unsigned int&)m_iTexFrames);
    pcStream->Read((unsigned int&)m_dwTexTime);
  } else {
    m_sTexSize.Set(PICTURE_PART);
#if AOA_VERSION < AOA_2_9_2
    m_iTexColumns = PICTURE_COLUMNS;
#endif
    m_iTexFrames = PICTURE_FRAMES;
#if AOA_VERSION >= AOA_2_9_2
    m_dwTexTime = 0u;
#endif
  }
  if (uMinor >= FX_VER_KEYS) {
    unsigned int uCount;
    pcStream->Read(uCount);
    if (uCount != 0u) {
      m_cWidths.Set(uCount, NULL);
      pcStream->ReadData(&m_cWidths[0u], m_cWidths.m_uCount * sizeof(SFxKey));
    } else
      FREE_KEYS(m_cWidths);
    pcStream->Read(uCount);
    if (uCount != 0u) {
      m_cHeights.Set(uCount, NULL);
      pcStream->ReadData(&m_cHeights[0u], m_cHeights.m_uCount * sizeof(SFxKey));
    } else
      FREE_KEYS(m_cHeights);
    pcStream->Read(uCount);
    if (uCount != 0u) {
      m_cRates.Set(uCount, NULL);
      pcStream->ReadData(&m_cRates[0u], m_cRates.m_uCount * sizeof(SFxKey));
    } else
      FREE_KEYS(m_cRates);
    pcStream->Read(uCount);
    if (uCount != 0u) {
      m_cColors.Set(uCount, NULL);
      pcStream->ReadData(&m_cColors[0u],
                         m_cColors.m_uCount * sizeof(SFxColorKey));
    } else
      FREE_KEYS(m_cColors);
  } else {
    // the keys from the start and end values
    float fLife = m_dwLifetime / MS_PER_SECOND_F;
    float fWidth = fLife * m_sGrowth.x + m_sSize.x;
    float fHeight = fLife * m_sGrowth.y + m_sSize.y;
    m_cWidths.Empty();
    m_cWidths.Add(SFxKey(0.0f, m_sSize.x));
    m_cWidths.Add(SFxKey(1.0f, fWidth));
    m_cHeights.Empty();
    m_cHeights.Add(SFxKey(0.0f, m_sSize.y));
    m_cHeights.Add(SFxKey(1.0f, fHeight));
    m_cRates.Empty();
    m_cRates.Add(SFxKey(0.0f, m_fRate));
    m_cColors.Empty();
#if AOA_VERSION >= AOA_2_9_2
    m_cColors.Add(SFxColorKey(0.0f, *(SGfxColor*)&uStartColor));
    m_cColors.Add(SFxColorKey(1.0f, *(SGfxColor*)&uEndColor));
#else
    m_cColors.Add(SFxColorKey(0.0f, m_sStartColor));
    m_cColors.Add(SFxColorKey(1.0f, m_sEndColor));
#endif
  }
  if (uMinor >= FX_VER_SPREAD_KEYS) {
    unsigned int uCount;
    pcStream->Read(uCount);
    if (uCount != 0u) {
      m_cSpreads.Set(uCount, NULL);
      pcStream->ReadData(&m_cSpreads[0u], m_cSpreads.m_uCount * sizeof(SFxKey));
    } else
      FREE_KEYS(m_cSpreads);
    pcStream->Read(uCount);
    if (uCount != 0u) {
      m_cDrags.Set(uCount, NULL);
      pcStream->ReadData(&m_cDrags[0u], m_cDrags.m_uCount * sizeof(SFxKey));
    } else
      FREE_KEYS(m_cDrags);
    pcStream->Read(uCount);
    if (uCount != 0u) {
      m_cFollows.Set(uCount, NULL);
      pcStream->ReadData(&m_cFollows[0u], m_cFollows.m_uCount * sizeof(SFxKey));
    } else
      FREE_KEYS(m_cFollows);
  } else {
    m_cFollows.Empty();
    m_cFollows.Add(SFxKey(0.0f, 0.0f));
    m_cDrags.Empty();
    m_cDrags.Add(SFxKey(0.0f, 0.0f));
    m_cSpreads.Empty();
    m_cSpreads.Add(SFxKey(0.0f, DEFAULT_PARTICLE_SPREAD));
  }
  if (uMinor >= FX_VER_TURN_KEYS) {
    unsigned int uCount;
    pcStream->Read(uCount);
    if (uCount != 0u) {
      m_cTurns.Set(uCount, NULL);
      pcStream->ReadData(&m_cTurns[0u], m_cTurns.m_uCount * sizeof(SFxKey));
    } else
      FREE_KEYS(m_cTurns);
    unsigned int uFlag;
    pcStream->Read(uFlag);
    m_bAlongPath = uFlag != 0u;
  } else {
    m_cTurns.Empty();
    m_cTurns.Add(SFxKey(0.0f, 0.0f));
  }
  if (uMinor >= FX_VER_STATES) {
    unsigned int uCount;
    pcStream->Read(uCount);
    m_cRenderStates.Set(uCount, NULL);
    if (uCount != 0u)
      pcStream->ReadData(&m_cRenderStates[0u],
                         m_cRenderStates.GetCount() * sizeof(SMeshState));
#if AOA_VERSION >= AOA_2_9_2
    SetMeshState(m_cRenderStates, D3DRENDERSTATE_LIGHTING, FALSE);
#else
    SetState(&m_cRenderStates, D3DRENDERSTATE_LIGHTING, FALSE);
#endif
#if AOA_VERSION >= AOA_2_9_2
    pcStream->Skip(sizeof(uCount));  // the count of stages
#else
    pcStream->Read(uCount);
#line 1335
    AOA_ASSERT(uCount == 3);
#endif
    for (int i = 0; i < FX_TEXTURE_STAGES; i++) {
      pcStream->Read(uCount);
      m_acStageStates[i].Set(uCount, NULL);
      if (uCount != 0u)
        pcStream->ReadData(&m_acStageStates[i][0u],
                           m_acStageStates[i].GetCount() * sizeof(SMeshState));
    }
  }
#if AOA_VERSION >= AOA_2_9_2
  if (uMinor < FX_VER_ENDLESS && m_dwDuration == 0u)
    m_dwDuration = SHORTEST_DURATION;
  if (uMinor >= FX_VER_TEXTURE_ROWS) {
    unsigned int uFlag;
    pcStream->Read(uFlag);
    m_bTexByRows = uFlag != 0u;
  }
#endif
  Restart();
  return true;
}
#if AOA_VERSION >= AOA_2_9_2

// Folded with CFxShapeList's in the exe.
bool CDxSmokeEmitter::ReadOther(CDataStream* pcStream, unsigned int uVersion) {
  pcStream->SkipBlock();
  return false;
}
#endif

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x5453C0
// ??0SFxColorKey@@QAE@MABUSGfxColor@@@Z
SFxColorKey::SFxColorKey(float fAt, const SGfxColor& rsColor) {
  m_fAt = fAt;
  m_sColor = rsColor;
}
#endif

// FUNCTION: AOA_2_8_0 0x5453E0
// ?SetMeshState@@YAXAAV?$CVarArray@USMeshState@@@@KK@Z

// expanded where it is called, so not in the exe
void CDxSmokeEmitter::SetState(CVarArray<SMeshState>* pcStates, DWORD dwType,
                               DWORD dwValue) {
  SetMeshState(*pcStates, dwType, dwValue);
}

// FUNCTION: AOA_2_8_0 0x545440
// ??0CGfxSfx@@QAE@XZ
CGfxSfx::CGfxSfx() {
  m_pcMgr = NULL;
  m_uId = 0u;
  m_fLoad = 0.0f;
  m_vPos.Clear();
  m_cMatrix.SetIdentity();
  m_cEmitters.SetGrowBy(EMITTERS_STEP);
  m_cEmitters.SetSimpleCopy(true);
}

// SYNTHETIC: AOA_2_8_0 0x545530
// ??_GCGfxSfx@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x545550
// ??1CGfxSfx@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x545750
// ?SetMgr@CGfxSfx@@QAEXPAVCGfxSfxMgr@@@Z
void CGfxSfx::SetMgr(CGfxSfxMgr* pcMgr) {
  m_pcMgr = pcMgr;
  for (unsigned int i = 0u; i < m_cEmitters.m_uCount; i++) {
    CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
    if (pcEmitter) {
#if AOA_VERSION >= AOA_2_9_2
      pcEmitter->SetGroup(m_uId, m_cName);
#else
      pcEmitter->m_cGroup = m_cName.m_pcStr;
#endif
      pcEmitter->m_cShape.SetMatrix(&m_cMatrix);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x5457C0
// ?SetName@CGfxSfx@@QAEXPBD@Z
void CGfxSfx::SetName(const char* pcName) {
  m_cName = pcName;
  for (unsigned int i = 0u; i < m_cEmitters.m_uCount; i++) {
    CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
#if AOA_VERSION >= AOA_2_9_2
    if (pcEmitter) pcEmitter->SetGroup(m_uId, m_cName);
#else
    if (pcEmitter) pcEmitter->m_cGroup = m_cName.m_pcStr;
#endif
  }
}

// FUNCTION: AOA_2_8_0 0x545830
// ?SetId@CGfxSfx@@QAEXI@Z
#if AOA_VERSION >= AOA_2_9_2
void CGfxSfx::SetId(unsigned int uId) {
  m_uId = uId;
  for (unsigned int i = 0u; i < m_cEmitters.m_uCount; i++) {
    CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
    if (pcEmitter) pcEmitter->SetGroup(m_uId, m_cName);
  }
}
#else
void CGfxSfx::SetId(unsigned int uId) { m_uId = uId; }
#endif
// FUNCTION: AOA_2_8_0 0x545840
// ?Attach@CGfxSfx@@QAEXPAVCGfxItemBase@@@Z
void CGfxSfx::Attach(CGfxItemBase* pcGfxItem) {
#line 1423
  AOA_ASSERT(pcGfxItem);
  CLifeLinker* pcOld = GetLinkByData(CGfxItemBase::ceLinkGfxItemBase);
  if (pcOld) Unlink(pcOld, true);
  Link(pcGfxItem, CGfxItemBase::ceLinkGfxItemBase, true);
  pcGfxItem->SetLinkData(this, ceLinkGfxSfx);
}

// FUNCTION: AOA_2_8_0 0x545A10
// ?AddEmitter@CGfxSfx@@QAEXPAVCDxSmokeEmitter@@@Z
void CGfxSfx::AddEmitter(CDxSmokeEmitter* pcEmitter) {
  if (!pcEmitter) return;
  unsigned int uId = pcEmitter->m_uId;
  for (unsigned int i = 0u; i < m_cEmitters.m_uCount; i++)
    if (m_cEmitters[i] == uId) return;
  m_cEmitters.Add(uId);
#if AOA_VERSION >= AOA_2_9_2
  pcEmitter->SetGroup(m_uId, m_cName);
#else
  pcEmitter->m_cGroup = m_cName.m_pcStr;
#endif
  OnEmittersChanged();
}

// FUNCTION: AOA_2_8_0 0x545A80
// ?RemoveEmitter@CGfxSfx@@QAEXI_N@Z
void CGfxSfx::RemoveEmitter(unsigned int uId, bool bDelete) {
  for (int i = 0; i < m_cEmitters.GetCount(); i++) {
    if (m_cEmitters[i] == uId) {
      m_cEmitters.Remove(i, i);
      OnEmittersChanged();
      if (m_pcMgr) {
        CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(uId);
        if (pcEmitter) {
          if (bDelete)
#if AOA_VERSION >= AOA_2_9_2
            m_pcMgr->RemoveEmitter(pcEmitter->m_uId);
          else
            pcEmitter->SetGroup(0u, "");
#else
            m_pcMgr->RemoveEmitter(NULL, pcEmitter->m_uId);
          else
            pcEmitter->m_cGroup = "";
#endif
          return;
        }
      }
    }
  }
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x575F10
// ?Scale@CGfxSfx@@QAEXM@Z
void CGfxSfx::Scale(float fScale) {
  if (m_pcMgr) {
    for (unsigned int i = 0u; i < m_cEmitters.m_uCount; i++) {
      CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
      if (pcEmitter) pcEmitter->Scale(fScale);
    }
  }
}

#endif
// FUNCTION: AOA_2_8_0 0x545BE0
// ?SetMatrix@CGfxSfx@@QAEXPBVCMatrix@@@Z
void CGfxSfx::SetMatrix(const CMatrix* pcMatrix) {
  m_cMatrix = *pcMatrix;
  m_cMatrix.GetPos(&m_vPos);
  if (m_pcMgr) {
    for (unsigned int i = 0u; i < m_cEmitters.m_uCount; i++) {
      CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
      if (pcEmitter) {
        pcEmitter->m_cShape.SetMatrix(&m_cMatrix);
        pcEmitter->m_bPlaced = true;
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x545C70
// ?UpdateLoad@CGfxSfx@@QAEMXZ
float CGfxSfx::UpdateLoad() {
  m_fLoad = 0.0f;
  for (unsigned int i = 0u; i < m_cEmitters.GetCount(); i++) {
    CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[i]);
    if (pcEmitter != NULL) {
      float fHeight;
      if (pcEmitter->m_cHeights.GetCount() != 0u)
        fHeight = pcEmitter->m_cHeights[pcEmitter->m_cHeights.GetCount() - 1u]
                      .m_fValue;
      else
        fHeight = 0.0f;
#if AOA_VERSION >= AOA_2_9_2
      m_fLoad +=
          pcEmitter->m_dwLifetime * pcEmitter->m_cShape.m_cKeys[0u].m_fValue +
          fHeight * 0.5f;
#else
      m_fLoad += pcEmitter->m_dwLifetime * pcEmitter->m_cShape.m_fStrength +
                 fHeight * 0.5f;
#endif
    }
  }
  return m_fLoad;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5760B0
// ?GetMostWidth@CGfxSfx@@QAEMXZ
float CGfxSfx::GetMostWidth() {
  if (m_cEmitters.m_uCount) {
    CDxSmokeEmitter* pcEmitter = m_pcMgr->FindEmitter(m_cEmitters[0u]);
    if (pcEmitter) {
      const SFxKey* psMost = pcEmitter->m_cWidths.m_uCount
                                 ? &pcEmitter->m_cWidths.m_pacList[0]
                                 : NULL;
      for (int i = 1; i < (int)pcEmitter->m_cWidths.m_uCount; i++)
        if (psMost->m_fValue < pcEmitter->m_cWidths[i].m_fValue)
          psMost = &pcEmitter->m_cWidths[i];
      return psMost ? psMost->m_fValue : 0.0f;
    }
  }
  return 0.0f;
}

#endif
#define FX_GROUP_MAGIC 0x5609DA7Au

// FUNCTION: AOA_2_8_0 0x545D20
// ?Read@CGfxSfx@@QAE_NPAVCDataStream@@@Z
bool CGfxSfx::Read(CDataStream* pcStream) {
  unsigned int uMagic;
  pcStream->Read(uMagic);
  if (uMagic != FX_GROUP_MAGIC) {
    pcStream->Rewind(sizeof(uMagic));
    return false;
  }
  unsigned int uVersion;
  pcStream->Read(uVersion);
  unsigned int uSize;
#if AOA_VERSION >= AOA_2_9_2
  if (VERSION_MAJOR(uVersion) != FX_GROUP_VERSION)
    return ReadOther(pcStream, uVersion);
#else
  if (VERSION_MAJOR(uVersion) != FX_GROUP_VERSION) {
    pcStream->SkipBlock();
    return false;
  }
#endif
  pcStream->Read(uSize);
  pcStream->Read(m_cName);
  return true;
}
#if AOA_VERSION >= AOA_2_9_2

// Folded with CFxShapeList's in the exe.
bool CGfxSfx::ReadOther(CDataStream* pcStream, unsigned int uVersion) {
  pcStream->SkipBlock();
  return false;
}
#endif

// template instances and inline functions with a copy in this file
// FUNCTION: AOA_2_8_0 0x543080
// ?Clear@CGfxList@@QAEX_N@Z
// FUNCTION: AOA_2_8_0 0x543110
// ?RandRange@CRandomGen@@QAEHHH@Z
// TEMPLATE: AOA_2_8_0 0x545F70
// ?Set@?$CVarArray@USFxColorKey@@@@QAEXIPBUSFxColorKey@@@Z
// TEMPLATE: AOA_2_8_0 0x546090
// ?Add@?$CVarArray@USFxColorKey@@@@QAEIIPBUSFxColorKey@@@Z
// TEMPLATE: AOA_2_8_0 0x546200
// ?Remove@?$CVarArray@USFxParticle@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x546540
// ?Add@?$CVarArray@USFxParticle@@@@QAEIIPBUSFxParticle@@@Z
// TEMPLATE: AOA_2_8_0 0x546300
// ?MoveItem@?$CVarArray@USFxParticle@@@@QAEXII@Z

// TEMPLATE: AOA_2_9_2 0x5761A0
// ?Add@?$CVarArray@USFxKey@@@@QAEIIPBUSFxKey@@@Z

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x576140
// ?Read@CGfxSfx@@QAE_NPAVCDataStream@@@Z
// FUNCTION: AOA_2_9_2 0x576680
// ??0SFxParticle@@QAE@ABU0@@Z
