#line 2 "D:\\dv\\aoa\\Src\\GfxCode\\ExplosionHdlr.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\GfxCode\\ExplosionHdlr.cpp"
#endif
// Explosions (original: D:\dv\aoa\src\GfxCode\ExplosionHdlr.cpp).
#if AOA_VERSION < AOA_2_8_2
#include <tchar.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#if AOA_VERSION >= AOA_2_9_2
#include <stddef.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
// clang-format off: the headers need each other in this order
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include <d3d.h>
#include "FaceInfo.hpp"
#include "Random.hpp"
#include "DxObj.hpp"
#include "ExplosionHdlr.hpp"
// clang-format on

#define BURN_TIME 9200u   // ms
#define BREAK_TIME 1200u  // pieces come off that long
#define PIECE_SPEED 45u   // units a second, and up to half as much more
#define PIECE_THICKNESS 15.0f
#define PIECE_WIDTH 22.0f  // half of it, across
#define PIECE_HEIGHT 18.0f
#define MISSILE_BURN_TIME 4200u
#define MISSILE_BREAK_TIME 500u
#define MISSILE_PIECE_SPEED 200u
#define PIECES_PER_FRAME 2        // and as many tries
#define MIN_SOLID_THICKNESS 2.0f  // thinner pieces are a sheet without sides
#define COLD_GRAY 100             // pieces go from white down to this
#define MIN_DELAY 100             // ms until it starts
#define MAX_DELAY 400
#define SPEED_UP_TIME 1000  // ms after which the pieces fly off faster
#define SPEED_UP_FACTOR 8.0f
#define MISSILE_SPIN 0.558f  // 32 degrees a second
#define MISSILE_SLOWDOWN 100.0f
#define NOTHING_NEAR 1e9f
#define MAX_NEAREST 1e8f
#define MAX_UPDATE_GAP 300u  // ms; after a longer pause no pieces come off
#define MIN_DIR_LEN 0.01f
#define MIN_PIECE_FACES 5u
#define PIECE_SPEED_PART 0.9f  // of the ship's speed
#define SAME_POINT_DIST 0.01f
// a capital ship's end
#define CAP_BURN_TIME 20000u
#define CAP_BREAK_FROM 600u
#define CAP_BREAK_TIME 8000u
#define CAP_PIECE_SPEED 150u
#define CAP_SPEED_UP_FACTOR 950.0f
#define CAP_PIECE_THICKNESS 120.0f
#define CAP_PIECE_WIDTH 160.0f  // half of it, across
#define CAP_PIECE_HEIGHT 100.0f
#define CAP_BACK_COLOR 0xFFFFFF33u  // light yellow
#define SPEED_PER_TUMBLE 1000.0f    // the faster it flew the more it tumbles
#define MAX_TUMBLE 1.0f
#define TEST_COLOR 0xFF00FF00u  // green
// ranges for RandLess, in degrees a second
#define TUMBLE_SPIN 119, 60  // -59 to 59, of the whole ship
#define TUMBLE_TURN_Y 83, 42
#define TUMBLE_TURN_Z 79, 40
#define CAP_SPIN 165, 83  // -82 to 82
#define CAP_TURN 139, 70  // -69 to 69
#define CAP_PIECE_TURN 99, 50
#define CAP_SPIN_SLOWER 5.0f
#define CAP_TURN_RADIUS 2500.0f  // bigger pieces turn slower
#define CAP_LEAST_TURN 0.2f      // but not slower than this
#define CAP_BREAK_PART 2.5f  // of the length, to each side of the ship's middle
#define PIECE_SPIN 119, 60
#define PIECE_TURN_Y 219, 110
#define PIECE_TURN_Z 179, 90

// how fast a piece flies
static inline void SetSpeed(SDebrisElement* ps, float f) { ps->m_fSpeed = f; }
#if AOA_VERSION >= AOA_2_9_2
// how long an object is
static inline float GetBoxLength(const CGfxBox& rcBox) {
  return rcBox.m_vMax.z - rcBox.m_vMin.z + 1.0f;
}
#endif
// the shape of a piece
static inline CGfxMesh& GetMesh(SDebrisElement* ps) { return ps->m_cMesh; }
// a dot product
static inline float GetDot(const CVector& a, const CVector& b) {
  return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
}
// FUNCTION: AOA_2_8_0 0x5078C0
// ??1SDebrisElement@@QAE@XZ
SDebrisElement::~SDebrisElement() {
  if (pcDxMesh) g_pcGfx->GetMeshMgr()->Remove(pcDxMesh, NULL);
}

// FUNCTION: AOA_2_8_0 0x507920
// ??0CExplosionHdlr@@QAE@XZ
CExplosionHdlr::CExplosionHdlr() {
  m_dwTime = 0u;
  m_pcObjMgr = NULL;
  m_dwUnused = 0u;
  m_pcSfxMgr = NULL;
  m_fNearest = 0.0f;
  m_fFarthest = 0.0f;
}

#if AOA_VERSION >= AOA_2_9_2
// a whole number from 1 to iMost, less iLess, as RandLess
inline int RandTumble(int iMost, int iLess) {
  iMost = g_pcRandom->RandRange(1, iMost) - iLess;
  return iMost;
}
// the same with RandInt, so that Ran1 stays a call
inline int RandTumbleCall(int iMost, int iLess) {
  iMost = g_pcRandom->RandInt(1, iMost) - iLess;
  return iMost;
}
#endif

// Lets a copy of the ship tumble and burn, with an effect, and breaks it up
// after a moment.
// FUNCTION: AOA_2_8_0 0x507950
// ?ExplodeFighter@CExplosionHdlr@@QAEXPAVCGfxObj@@K@Z
void CExplosionHdlr::ExplodeFighter(CGfxObj* pcObj, DWORD dwTime) {
  if (!m_pcObjMgr || !pcObj) return;
  CExplosionNode* pcNode = m_cExplosions.AddNode();
  CExplosion* pcExplosion = pcNode->m_pcItem;
  pcExplosion->m_eKind = CExplosion::ceFighter;
  pcExplosion->m_dwStart = dwTime;
  pcExplosion->m_dwDelay = g_pcRandom->RandInt(MIN_DELAY, MAX_DELAY);
  pcExplosion->m_dwLifetime = pcExplosion->m_dwDelay + BURN_TIME;
  pcExplosion->m_uEffectId = 0u;
  pcExplosion->m_dwBreakFrom = 0u;
  pcExplosion->m_dwBreakTime = BREAK_TIME;
  pcExplosion->m_dwDebrisSpeed = PIECE_SPEED;
  pcExplosion->m_iSpeedUpTime = SPEED_UP_TIME;
  pcExplosion->m_fSpeedUp = SPEED_UP_FACTOR;
  pcExplosion->m_fThickness = PIECE_THICKNESS;
  pcExplosion->m_dwLastTime = dwTime;
  pcExplosion->m_cObj.Copy(*pcObj);
  pcExplosion->m_cObj.SetEnabled(true);
  pcExplosion->m_cObj.SetVisible(true);
  pcExplosion->m_cObj.m_bMeshLimits = false;

  // it tumbles
  CModelFrame& rcFrame = pcExplosion->m_cObj.m_cNode.m_cFrame;
  rcFrame.CopyAxes(*pcObj->m_cNode.GetMatrix());
  rcFrame.SetSpin(g_pcRandom->RandLess(TUMBLE_SPIN) * DEGREE, 0.0f, false,
                  0.0f);
  rcFrame.m_vSpeed.y = g_pcRandom->RandLess(TUMBLE_TURN_Y) * DEGREE;
  rcFrame.m_vSpeed.z = g_pcRandom->RandLess(TUMBLE_TURN_Z) * DEGREE;
  m_pcObjMgr->AddRef(&pcExplosion->m_cObj, true);

  if (m_pcSfxMgr) {
    CGfxSfx* pcSfx =
        StartSfx("Fighter Explode_1.sfx", pcExplosion->m_cObj.m_iItemId);
    if (pcSfx) pcExplosion->m_uEffectId = pcSfx->m_uId;
  }
}

// FUNCTION: AOA_2_8_0 0x507B40
// ?ExplodeMine@CExplosionHdlr@@QAEXPAVCGfxObj@@K@Z
void CExplosionHdlr::ExplodeMine(CGfxObj* pcObj, DWORD dwTime) {
  if (!m_pcObjMgr || !pcObj) return;
  CExplosionNode* pcNode = m_cExplosions.AddNode();
  CExplosion* pcExplosion = pcNode->m_pcItem;
  pcExplosion->m_eKind = CExplosion::ceMine;
  pcExplosion->m_dwStart = dwTime;
  pcExplosion->m_dwDelay = 0u;
  pcExplosion->m_dwLifetime = BURN_TIME;
  pcExplosion->m_uEffectId = 0u;
  pcExplosion->m_dwBreakFrom = 0u;
  pcExplosion->m_dwBreakTime = BREAK_TIME;
  pcExplosion->m_dwDebrisSpeed = PIECE_SPEED;
  pcExplosion->m_iSpeedUpTime = 0;
  pcExplosion->m_fSpeedUp = SPEED_UP_FACTOR;
  pcExplosion->m_fThickness = PIECE_THICKNESS;
  pcExplosion->m_dwLastTime = dwTime;
  pcExplosion->m_cObj.Copy(*pcObj);
  pcExplosion->m_cObj.SetEnabled(true);
  CModelFrame& rcFrame = pcExplosion->m_cObj.m_cNode.m_cFrame;
  rcFrame.CopyAxes(*pcObj->m_cNode.GetMatrix());
  m_pcObjMgr->AddRef(&pcExplosion->m_cObj, true);

  if (m_pcSfxMgr) {
    CGfxSfx* pcSfx =
        StartSfx("TurretMine Explode_1.sfx", pcExplosion->m_cObj.m_iItemId);
    if (pcSfx) pcExplosion->m_uEffectId = pcSfx->m_uId;
  }
}

// The same for a missile, without the delay.
// FUNCTION: AOA_2_8_0 0x507C50
// ?ExplodeMissile@CExplosionHdlr@@QAEXPAVCGfxObj@@K@Z
void CExplosionHdlr::ExplodeMissile(CGfxObj* pcObj, DWORD dwTime) {
  if (!m_pcObjMgr || !pcObj) return;
  CExplosionNode* pcNode = m_cExplosions.AddNode();
  CExplosion* pcExplosion = pcNode->m_pcItem;
  pcExplosion->m_eKind = CExplosion::ceMissile;
  pcExplosion->m_dwStart = dwTime;
  pcExplosion->m_dwDelay = 0u;
  pcExplosion->m_dwLifetime = MISSILE_BURN_TIME;
  pcExplosion->m_uEffectId = 0u;
  pcExplosion->m_dwBreakFrom = 0u;
  pcExplosion->m_dwBreakTime = MISSILE_BREAK_TIME;
  pcExplosion->m_iSpeedUpTime = 0;
  pcExplosion->m_fSpeedUp = 1.0f;
  pcExplosion->m_fThickness = 1.0f;
  pcExplosion->m_dwLastTime = dwTime;
  pcExplosion->m_dwDebrisSpeed = MISSILE_PIECE_SPEED;
  pcExplosion->m_cObj.Copy(*pcObj);

  CModelFrame& rcFrame = pcExplosion->m_cObj.m_cNode.m_cFrame;
  rcFrame.CopyAxes(*pcObj->m_cNode.GetMatrix());
  rcFrame.SetSpin(MISSILE_SPIN, 0.0f, false, 0.0f);
  CVector vVelocity = pcExplosion->m_cObj.m_cNode.m_vVelocity;
  vVelocity /= MISSILE_SLOWDOWN;
  pcExplosion->m_cObj.m_cNode.m_vVelocity = vVelocity;
  m_pcObjMgr->AddRef(&pcExplosion->m_cObj, true);

  if (m_pcSfxMgr) {
    CGfxSfx* pcSfx =
        StartSfx("Missile Explode_1.sfx", pcExplosion->m_cObj.m_iItemId);
    if (pcSfx) pcExplosion->m_uEffectId = pcSfx->m_uId;
  }
}

#if AOA_VERSION >= AOA_2_9_2
// The same for a large ship, which burns longer and tumbles more the faster it
// was. The ship itself is no longer drawn.
// FUNCTION: AOA_2_9_2 0x50AD20
// ?ExplodeCapShip@CExplosionHdlr@@QAEXPAVCGfxObj@@K@Z
void CExplosionHdlr::ExplodeCapShip(CGfxObj* pcObj, DWORD dwTime) {
  if (!m_pcObjMgr || !pcObj) return;
  CExplosionNode* pcNode = m_cExplosions.AddNode();
  CExplosion* pcExplosion = pcNode->m_pcItem;
  pcExplosion->m_eKind = CExplosion::ceCapShip;
  pcExplosion->m_dwStart = dwTime;
  pcExplosion->m_dwDelay = g_pcRandom->RandInt(MIN_DELAY, MAX_DELAY);
  pcExplosion->m_dwLifetime = pcExplosion->m_dwDelay + CAP_BURN_TIME;
  pcExplosion->m_uEffectId = 0u;
  pcExplosion->m_dwBreakFrom = CAP_BREAK_FROM;
  pcExplosion->m_dwBreakTime = CAP_BREAK_TIME;
  pcExplosion->m_dwDebrisSpeed = CAP_PIECE_SPEED;
  pcExplosion->m_iSpeedUpTime = SPEED_UP_TIME;
  pcExplosion->m_fSpeedUp = CAP_SPEED_UP_FACTOR;
  pcExplosion->m_fThickness = CAP_PIECE_THICKNESS;
  pcExplosion->m_dwLastTime = dwTime;
  pcExplosion->m_cObj.Copy(*pcObj);
  pcExplosion->m_cObj.SetEnabled(true);
  pcExplosion->m_cObj.SetVisible(true);
  pcExplosion->m_cObj.m_bMeshLimits = false;

  CModelFrame& rcFrame = pcExplosion->m_cObj.m_cNode.m_cFrame;
  rcFrame.CopyAxes(*pcObj->m_cNode.GetMatrix());
  float fTumble = pcObj->m_cNode.m_vVelocity.GetLength() / SPEED_PER_TUMBLE;
  if (fTumble > MAX_TUMBLE) fTumble = MAX_TUMBLE;
  rcFrame.SetSpin((RandTumble(CAP_SPIN) * fTumble / PERCENT_PER_WHOLE) * DEGREE,
                  0.0f, false, 0.0f);
  rcFrame.m_vSpeed.y =
      (RandTumbleCall(CAP_TURN) * fTumble / PERCENT_PER_WHOLE) * DEGREE;
  rcFrame.m_vSpeed.z =
      (RandTumble(CAP_TURN) * fTumble / PERCENT_PER_WHOLE) * DEGREE;
  m_pcObjMgr->AddRef(&pcExplosion->m_cObj, true);
  pcObj->SetEnabled(false);
}

// sets a vector to another one times a number
static inline void SetScaled(CVector* pvScaled, const CVector& rvVec,
                             float fScale) {
  pvScaled->Set(rvVec.x * fScale, rvVec.y * fScale, rvVec.z * fScale);
}
// moves an item on by its velocity: CGfxItemBase::Move without the operator,
// since the exe calls CVector::Set for both vectors
static inline void MoveOn(CGfxItemBase* pcItem, float fTime) {
  CVector vVelocity = pcItem->GetVelocity();
  CVector vMove;
  SetScaled(&vMove, vVelocity, fTime);
  const CVector& rvPos = pcItem->m_cNode.GetPos();
  CVector vPos(vMove.x + rvPos.x, vMove.y + rvPos.y, vMove.z + rvPos.z);
  pcItem->SetPos(&vPos);
}
#endif

// FUNCTION: AOA_2_8_0 0x507DD0
// ?Update@CExplosionHdlr@@QAEXPAUSView@CDx7Api@@@Z
void CExplosionHdlr::Update(CDx7Api::SView* psView) {
  DWORD dwElapsed = m_dwTime > 0u ? psView->m_dwTime - m_dwTime : 0u;
  if (dwElapsed == 0u && m_dwTime != 0u) return;
  m_dwTime = psView->m_dwTime;
  m_fNearest = NOTHING_NEAR;
  m_fFarthest = 0.0f;
  float fTime = dwElapsed / MS_PER_SECOND_F;

  CExplosionNode* pcNode;
  for (pcNode = m_cExplosions.m_pcFirstNode; pcNode;
       pcNode = pcNode->m_pcNext) {
    CExplosion* pcExplosion = pcNode->m_pcItem;
    CModelFrame* pcFrame = &pcExplosion->m_cObj.m_cNode.m_cFrame;
#if AOA_VERSION >= AOA_2_9_2
    MoveOn(&pcExplosion->m_cObj, fTime);
#else
    pcExplosion->m_cObj.Move(fTime);
#endif
    pcExplosion->m_cObj.SetTime(psView->m_dwTime);
    int iAge =
        psView->m_dwTime - pcExplosion->m_dwDelay - pcExplosion->m_dwStart;

    // how far the picture has to reach
    const D3DVECTOR* pvPos = pcExplosion->m_cObj.GetWorldPos();
    CVector vToObj;
#if AOA_VERSION >= AOA_2_9_2
    const CVector& rvEye = psView->GetPos();
#else
    const CVector& rvEye = (const CVector&)psView->m_vPos;
#endif
    vToObj.x = pvPos->x - rvEye.x;
    vToObj.y = pvPos->y - rvEye.y;
    vToObj.z = pvPos->z - rvEye.z;
    // 2.9.2 asks the view for its axes, since it knows which one is up
#if AOA_VERSION >= AOA_2_9_2
    float fDist = GetDot(vToObj, psView->GetDirAxis());
#else
    float fDist = (vToObj.y * psView->m_cFrame.m_vDir.y +
                   vToObj.z * psView->m_cFrame.m_vDir.z) +
                  vToObj.x * psView->m_cFrame.m_vDir.x;
#endif
    float fRadius = pcExplosion->m_cObj.m_fRadius;
    AddRange(fDist, fRadius);

    m_pcSfxMgr->SetMatrix(pcExplosion->m_cObj.m_iItemId, pcFrame);

    // for a while pieces break off, each with a trail of smoke
    int iSinceStart = psView->m_dwTime - pcExplosion->m_dwStart;
    DWORD dwSinceStart = ABS(iSinceStart);
    DWORD dwFrom = pcExplosion->m_dwBreakFrom + pcExplosion->m_dwDelay;
    if (psView->m_dwTime - pcExplosion->m_dwLastTime < MAX_UPDATE_GAP &&
        dwSinceStart > dwFrom &&
        dwSinceStart < pcExplosion->m_dwBreakTime + dwFrom) {
#if AOA_VERSION >= AOA_2_9_2
      CDebrisNode* pcNew;
      if (pcExplosion->m_eKind != CExplosion::ceCapShip) {
        pcNew = Break(&pcExplosion->m_cObj, pcExplosion,
                      CVector(0.0f, 0.0f, 0.0f), PIECES_PER_FRAME);
      } else {
        // anywhere along the middle part of the ship
        int iEnd =
            (int)(GetBoxLength(pcExplosion->m_cObj.m_cBox) / CAP_BREAK_PART);
        pcNew = BreakCapShip(
            &pcExplosion->m_cObj, pcExplosion,
            CVector(0.0f, 0.0f, (float)g_pcRandom->RandInside(-iEnd, iEnd)), 1);
      }
      for (; pcNew; pcNew = pcNew->m_pcNext) {
#else
      for (CDebrisNode* pcNew =
               Break(&pcExplosion->m_cObj, pcExplosion,
                     CVector(0.0f, 0.0f, 0.0f), PIECES_PER_FRAME);
           pcNew; pcNew = pcNew->m_pcNext) {
#endif
        SDebrisElement* psDebrisElement = pcNew->m_pcItem;
        psDebrisElement->m_dwStart = psView->m_dwTime;
        CGfxSfx* pcTrail = NULL;
        switch (pcExplosion->m_eKind) {
#if AOA_VERSION < AOA_2_9_2
          case CExplosion::ceFighter:
            pcTrail = StartSfx("Fighter Debris Trail_1.sfx",
                               psDebrisElement->m_cMesh.m_iItemId);
            break;
#endif
          case CExplosion::ceMine:
            pcTrail = StartSfx("TurretMine Debris Trail_1.sfx",
                               psDebrisElement->m_cMesh.m_iItemId);
            break;
          case CExplosion::ceMissile:
            pcTrail = StartSfx("Missile Debris Trail_1.sfx",
                               psDebrisElement->m_cMesh.m_iItemId);
            break;
#if AOA_VERSION >= AOA_2_9_2
          case CExplosion::ceFighter:
            pcTrail = StartSfx("Fighter Debris Trail_1.sfx",
                               psDebrisElement->m_cMesh.m_iItemId);
            break;
          case CExplosion::ceCapShip:
            pcTrail = StartSfx("Capship Debris Trail_1.sfx",
                               psDebrisElement->m_cMesh.m_iItemId);
            // as wide as half the piece
            if (pcTrail) {
              float fWidth = pcTrail->GetMostWidth();
              pcTrail->Scale(fWidth != 0.0f
                                 ? psDebrisElement->m_cMesh.m_fRadius * 0.5f /
                                       fWidth
                                 : 1.0f);
            }
            break;
#endif
        }
        psDebrisElement->m_uEffectId = pcTrail ? pcTrail->m_uId : 0u;
      }
    }
    pcExplosion->m_dwLastTime = psView->m_dwTime;

    // the pieces that fly already
    for (CDebrisNode* pcDebris = pcExplosion->m_cDebris.m_pcFirstNode; pcDebris;
         pcDebris = pcDebris->m_pcNext) {
      SDebrisElement* psDebrisElement = pcDebris->m_pcItem;
      CDxMat* pcMat = psDebrisElement->pcDxMesh->m_pcMat;
      if (pcMat && iAge >= 0) {
        // it cools down
        pcMat->SetGray((pcExplosion->m_dwLifetime * (COLOR_MAX - COLD_GRAY) -
                        iAge * (COLOR_MAX - COLD_GRAY)) /
                           pcExplosion->m_dwLifetime +
                       COLD_GRAY);
      }

      // once, after a moment: faster, and turning
      if (psDebrisElement->m_iSpedUp == 0 &&
          iAge > pcExplosion->m_iSpeedUpTime) {
        CModelFrame* pcDebrisFrame = &psDebrisElement->m_cMesh.m_cNode.m_cFrame;
        // 2.9.2 adds the gain in speed, older builds multiply with it
#if AOA_VERSION >= AOA_2_9_2
        psDebrisElement->m_fSpeed += pcExplosion->m_fSpeedUp;
#else
        psDebrisElement->m_fSpeed =
            pcExplosion->m_fSpeedUp * psDebrisElement->m_fSpeed;
#endif
#if AOA_VERSION >= AOA_2_9_2
        if (pcExplosion->m_eKind == CExplosion::ceCapShip) {
          // the bigger the piece the slower it turns
          float fSlow = CAP_TURN_RADIUS / psDebrisElement->m_cMesh.GetRadius();
          if (fSlow > 1.0f)
            fSlow = 1.0f;
          else if (fSlow < CAP_LEAST_TURN)
            fSlow = CAP_LEAST_TURN;
          pcDebrisFrame->SetSpin(
              (RandTumbleCall(CAP_PIECE_TURN) / CAP_SPIN_SLOWER) * fSlow *
                  DEGREE,
              0.0f, false, 0.0f);
          pcDebrisFrame->m_vSpeed.y =
              RandTumbleCall(CAP_PIECE_TURN) * fSlow * DEGREE;
          pcDebrisFrame->m_vSpeed.z =
              RandTumbleCall(CAP_PIECE_TURN) * fSlow * DEGREE;
        } else {
#endif
          pcDebrisFrame->m_vSpeed.z =
              g_pcRandom->RandLess(PIECE_TURN_Z) * DEGREE;
          pcDebrisFrame->m_vSpeed.y =
              g_pcRandom->RandLess(PIECE_TURN_Y) * DEGREE;
          pcDebrisFrame->SetSpin(g_pcRandom->RandLess(PIECE_SPIN) * DEGREE,
                                 0.0f, false, 0.0f);
#if AOA_VERSION >= AOA_2_9_2
        }
#endif
        psDebrisElement->m_iSpedUp++;
      }

      // it moves by its own speed and that of the ship
      CModelFrame* pcDebrisFrame = &psDebrisElement->m_cMesh.m_cNode.m_cFrame;
      float fSpeed = psDebrisElement->m_fSpeed;
      CVector vOwn(psDebrisElement->m_vDir.x * fSpeed,
                   psDebrisElement->m_vDir.y * fSpeed,
                   psDebrisElement->m_vDir.z * fSpeed);
      CVector vSpeed(vOwn.x + psDebrisElement->m_vSpeed.x,
                     vOwn.y + psDebrisElement->m_vSpeed.y,
                     vOwn.z + psDebrisElement->m_vSpeed.z);
      CVector vStep(vSpeed.x * fTime, vSpeed.y * fTime, vSpeed.z * fTime);
      CVector vNew(vStep.x + pcDebrisFrame->m_vPos.x,
                   vStep.y + pcDebrisFrame->m_vPos.y,
                   vStep.z + pcDebrisFrame->m_vPos.z);
      pcDebrisFrame->PutPos(vNew.x, vNew.y, vNew.z);
      psDebrisElement->m_cMesh.SetTime(psView->m_dwTime);

#if AOA_VERSION >= AOA_2_9_2
      vToObj.x = vNew.x - rvEye.x;
      vToObj.y = vNew.y - rvEye.y;
      vToObj.z = vNew.z - rvEye.z;
      fDist = GetDot(vToObj, psView->GetDirAxis());
#else
      CVector vToDebris(vNew.x - rvEye.x, vNew.y - rvEye.y, vNew.z - rvEye.z);
      fDist = ((vToDebris.x * psView->m_cFrame.m_vDir.x) +
               vToDebris.z * psView->m_cFrame.m_vDir.z) +
              vToDebris.y * psView->m_cFrame.m_vDir.y;
#endif
      AddRange(fDist, fRadius);

      // its trail goes with it
      if (psDebrisElement->m_uEffectId != 0u) {
        CMatrix cMatrix = *pcDebrisFrame;
#if AOA_VERSION < AOA_2_9_2
        cMatrix.m_vPos.x += psDebrisElement->m_vEffect.x;
        cMatrix.m_vPos.y += psDebrisElement->m_vEffect.y;
        cMatrix.m_vPos.z += psDebrisElement->m_vEffect.z;
#endif
        m_pcSfxMgr->SetMatrix(psDebrisElement->m_uEffectId, &cMatrix);
      }
    }
  }

  // drop the explosions that are over
  for (pcNode = m_cExplosions.m_pcFirstNode; pcNode;) {
    CExplosionNode* pcOld = NULL;
    if (psView->m_dwTime - pcNode->m_pcItem->m_dwStart >
        pcNode->m_pcItem->m_dwLifetime)
      pcOld = pcNode;
    pcNode = pcNode->m_pcNext;
    if (pcOld) {
      g_cLog.Printf("Removing Exploding object (%s)",
                    pcOld->m_pcItem->m_cObj.m_cName.Str());
      g_pcGfx->m_pcObjMgr->Remove(
          (CDxObj*)pcOld->m_pcItem->m_cObj.GetLinkByData(
              CGfxItemBase::ceLinkDxMesh));
      delete pcOld;
    }
  }
  if (m_fNearest < 0.0f || m_fNearest >= MAX_NEAREST) m_fNearest = 0.0f;
}

// a part of a random axis, before the axis is made one long
#define RANDOM_AXIS_PART ((float)g_pcRandom->RandRange(-100, 100))

// what is drawn of a piece
static inline CDxMesh*& GetDxMesh(SDebrisElement* ps) { return ps->pcDxMesh; }
// how thick the pieces of an explosion are
static inline float GetThickness(CExplosion* pc) { return pc->m_fThickness; }
// whether another face of the piece has a face's side i too
static inline bool IsShared(const SFaceEdges& rs, int i) {
  return rs.m_abShared[i];
}
// the same two and an item of a list for flat pieces; 2.9.2 reads the members
// without a function
#if AOA_VERSION >= AOA_2_9_2
#define FLAT_THICKNESS(pc) (pc)->m_fThickness
#define IS_FLAT_SHARED(rs, i) (rs).m_abShared[i]
#define FLAT_ITEM(rcList, i) (rcList)[i]
#else
#define FLAT_THICKNESS(pc) GetThickness(pc)
#define IS_FLAT_SHARED(rs, i) IsShared(rs, i)
#define FLAT_ITEM(rcList, i) (rcList).GetList()[i]
#endif
// the length of a vector
static inline float GetLength(const CVector& v) { return v.GetLen(); }
// whether corner i has the number of its new vertex already
static inline bool IsUsed(CVarArray<bool>& rc, unsigned int i) { return rc[i]; }
// sets the vertex of a corner
static inline void PutCorner(SMeshFace* pcFace, int iCorner, WORD wVertex) {
  WORD* pwCorner = &pcFace->m_awVertex[iCorner];
  *pwCorner = wVertex;
}
// and reads it
static inline WORD GetCorner(const SMeshFace* psFace, int iCorner) {
  const WORD* pwCorner = &psFace->m_awVertex[iCorner];
  return *pwCorner;
}
// shows or hides a mesh
static inline void SetObjShown(CDxMesh* pcMesh, bool b) {
  pcMesh->m_bObjShown = b;
}
// whether a mesh is drawn with a matrix of its own
static inline void SetUseMatrix(CDxMesh* pcMesh, bool b) {
  pcMesh->m_bUseMatrix = b;
}
// gives a piece the object's place and axes
static inline void CopyMatrix(const CMatrix* pcFrom, CModelFrame* pcTo) {
  *(CMatrix*)pcTo = *pcFrom;
}
// goes fScale times rvDir on
static inline void AddScaled(CVector& rvVec, const CVector& rvDir,
                             float fScale) {
  rvVec.x += rvDir.x * fScale;
  rvVec.y += rvDir.y * fScale;
  rvVec.z += rvDir.z * fScale;
}

// FUNCTION: AOA_2_8_0 0x508520
// ?Break@CExplosionHdlr@@QAEPAV?$CLinkIDNode@USDebrisElement@@I@@PAVCGfxObj@@PAVCExplosion@@ABVCVector@@H@Z
CDebrisNode* CExplosionHdlr::Break(CGfxObj* pcFrom, CExplosion* pcExplosion,
                                   const CVector& rvPos, int iMaxPieces) {
  if (!g_pcRandom) return NULL;
  unsigned int uPieces = 0u;
  unsigned int uTries = 0u;
  CDebrisNode* pcFirst = NULL;
#if AOA_VERSION >= AOA_2_9_2
  // no code comes of this test, but VC6 counts it
  if (uPieces) return pcFirst;
#endif
  for (CGfxMeshNode* pcMeshNode = pcFrom->m_cMeshes.m_pcFirstNode; pcMeshNode;
       pcMeshNode = pcMeshNode->m_pcNext) {
    CGfxMesh* pcMesh = pcMeshNode->m_pcItem;
    CVarArray<SMeshVertex> cVertices(true);
    CVarArray<SMeshFace> cFaces(true);
    cFaces = pcMesh->m_cFaces;
    cVertices = pcMesh->m_cVertices;
    while (uPieces < iMaxPieces && uTries < iMaxPieces) {
      unsigned int i;
      // the piece is what lies in a random beam from rvPos on
      CVector vDir(RANDOM_AXIS_PART, RANDOM_AXIS_PART, RANDOM_AXIS_PART);
#if AOA_VERSION >= AOA_2_9_2
      float fLen = vDir.GetLen();
#else
      float fLen = GetLength(vDir);
#endif
      if (fLen < MIN_DIR_LEN) {
        uTries++;
        continue;
      }
      vDir.DivideBy(fLen);
      CVector vUp(RANDOM_AXIS_PART, RANDOM_AXIS_PART, RANDOM_AXIS_PART);
      // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
      fLen = vUp.GetLen();
#else
      fLen = GetLength(vUp);
#endif
      if (fLen < MIN_DIR_LEN) {
        uTries++;
        continue;
      }
      vUp.x /= fLen;
      vUp.y /= fLen;
      vUp.z /= fLen;
      // two directions at right angles to the beam
      CVector vSide = vUp;
      vSide.CrossWith(vDir);
      vSide.NormalizeLen();
      vUp = vDir;
      vUp.CrossWith(vSide);
      vUp.NormalizeLen();

      CVarArray<SMeshFace> cNewFaces(true);
      cNewFaces.SetGrowBy(cFaces.m_uCount);
      CVarArray<DWORD> cIndices(true);
      cIndices.SetGrowBy(cFaces.m_uCount * TRIANGLE_CORNERS);
      float fDist =
          (float)g_pcRandom->RandRange(0, (unsigned int)pcMesh->m_fRadius >> 2);
      // the vertices in the beam
      for (i = 0u; i < cVertices.GetCount(); i++) {
        CVector vRel;
        vRel.SetDiff(cVertices.m_pacList[i].m_vPos, rvPos);
        // both versions do the same, worded differently
#if AOA_VERSION >= AOA_2_9_2
        float fAlong = vRel.Dot(vDir);
#else
        float fAlong = GetDot(vRel, vDir);
#endif
        if (fAlong < fDist) continue;
        float fSide = GetDot(vRel, vSide);
        if (fSide > PIECE_WIDTH || fSide < -PIECE_WIDTH) continue;
        float fUp = GetDot(vRel, vUp);
        if (fUp > PIECE_HEIGHT || fUp < -PIECE_HEIGHT) continue;
        // its triangles move over to the piece
        unsigned int uCount = cFaces.m_uCount;
        int iFace = 0;
        for (unsigned int j = 0u; j < uCount; j++) {
          SMeshFace& rsFace = cFaces.m_pacList[iFace];
          int iCorner = rsFace.FindCorner(i);
          if (iCorner != FACE_NO_CORNER) {
            cNewFaces.Add(rsFace);
            for (unsigned int k = 0u; k < TRIANGLE_CORNERS; k++)
              cIndices.Add((DWORD)rsFace.GetVertex(k));
            cFaces.Remove(iFace, iFace);
          } else
            iFace++;
        }
      }

      unsigned int uNewFaces = cNewFaces.GetCount();
      if (uNewFaces < MIN_PIECE_FACES) {
        uTries++;
        continue;
      }

      // only the vertices that the piece uses
      CVarArray<SMeshVertex> cNewVertices(true);
      unsigned int uMaxVertices = uNewFaces * TRIANGLE_CORNERS;
      cNewVertices.SetGrowBy(uMaxVertices);
      CVarArray<bool> cUsed(true);
      cUsed.SetSize(cIndices.m_uCount);
      cUsed.Fill(0u);
      CGfxBox cBox;
      for (unsigned int n = 0u; n < cIndices.m_uCount; n++) {
        if (FLAT_ITEM(cUsed, n)) continue;
        unsigned int uOld = cIndices[n];
        if (uOld == cNewVertices.GetCount()) {
          cNewVertices.Add(cVertices[uOld]);
          if (cNewVertices.GetCount() == 1u)
            cBox.Set(&cVertices[uOld].m_vPos,
                     &cVertices.m_pacList[uOld].m_vPos);
          else
            cBox.AddPoint(&cVertices[uOld].m_vPos);
          for (unsigned int k = n; k < cIndices.m_uCount; k++)
            if (cIndices[k] == uOld && !IsUsed(cUsed, k))
              FLAT_ITEM(cUsed, k) = true;
        } else {
          unsigned int uNew = cNewVertices.Add(cVertices[uOld]);
          for (unsigned int k = n; k < cIndices.m_uCount; k++) {
            if (cIndices[k] == uOld && !IsUsed(cUsed, k)) {
              cIndices[k] = uNew;
              FLAT_ITEM(cUsed, k) = true;
            }
          }
        }
      }

      // the piece: a mesh of its own that looks like the one it came from
      CDebrisNode* pcNode = pcExplosion->m_cDebris.AddNode();
      if (!pcFirst) pcFirst = pcNode;
      SDebrisElement* psDebrisElement = pcNode->m_pcItem;
      psDebrisElement->m_vEffect = cBox.m_vCenter;
      psDebrisElement->pcDxMesh = g_pcGfx->GetMeshMgr()->Add();
#line LINE_IN(654, 654, 754)
      AOA_ASSERT(psDebrisElement->pcDxMesh);
      SetObjShown(GetDxMesh(psDebrisElement), true);
      SetUseMatrix(GetDxMesh(psDebrisElement), true);
      psDebrisElement->m_cMesh.CopyLook(*pcMesh);
      GetDxMesh(psDebrisElement)->SetPlaceItem(&GetMesh(psDebrisElement));
      GetDxMesh(psDebrisElement)
          ->Link(&GetMesh(psDebrisElement), CGfxItemBase::ceLinkGfxItemBase,
                 true);
      GetMesh(psDebrisElement)
          .SetLinkData(GetDxMesh(psDebrisElement), CGfxItemBase::ceLinkDxMesh);
      GetMesh(psDebrisElement).m_bVisible = true;
      CopyMatrix(pcMesh->GetWorldMatrix(),
                 &GetMesh(psDebrisElement).m_cNode.m_cFrame);
      CGfxMat* pcMat = pcFrom->FindMat(pcMesh->m_cMatName.Str());
      if (pcMat) GetDxMesh(psDebrisElement)->SetMaterial(pcMat);
      // it flies off along the beam
      pcMesh->GetWorldMatrix()->Transform(&vDir);
      psDebrisElement->m_vSpeed =
          pcFrom->m_cNode.m_vVelocity * PIECE_SPEED_PART;
      psDebrisElement->m_vDir = vDir;
      SetSpeed(
          psDebrisElement,
          (float)(g_pcRandom->RandRange(0, pcExplosion->m_dwDebrisSpeed >> 1) +
                  pcExplosion->m_dwDebrisSpeed));

      // with the texture if there is one
      CGfxMatStage* pcStage =
          GetMesh(psDebrisElement).m_pcActiveRenderConfig->m_cMat.GetStage(0u);
      if (pcStage && !pcStage->m_cName.IsEmpty()) {
        GetMesh(psDebrisElement).RemoveStageState(0, ALL_STATE_TYPES);
        GetMesh(psDebrisElement).RemoveStageState(1, ALL_STATE_TYPES);
        GetMesh(psDebrisElement).RemoveStageState(2, ALL_STATE_TYPES);
        GetMesh(psDebrisElement)
            .SetStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        GetMesh(psDebrisElement)
            .SetStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        GetMesh(psDebrisElement)
            .SetStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        GetDxMesh(psDebrisElement)->Setup(VERTEX_WORLD_NORMAL_COLOR_PICTURE);
      } else {
        GetMesh(psDebrisElement).RemoveStageState(1, ALL_STATE_TYPES);
        GetMesh(psDebrisElement).RemoveStageState(2, ALL_STATE_TYPES);
        GetMesh(psDebrisElement)
            .SetStageState(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
        GetDxMesh(psDebrisElement)->Setup(VERTEX_WORLD_NORMAL_COLOR);
      }
      // its front
      GetDxMesh(psDebrisElement)->AddVertices(cNewVertices, true, false);
      if (GetDxMesh(psDebrisElement)->m_uVertexUVCount)
        GetDxMesh(psDebrisElement)
            ->SetAllColors(SGfxColor(COLOR_MAX, COLOR_MAX, COLOR_MAX));
      for (n = 0u; n < cIndices.m_uCount; n++)
        cNewFaces[n / TRIANGLE_CORNERS].SetVertex(n % TRIANGLE_CORNERS,
#if AOA_VERSION >= AOA_2_9_2
                                                  (WORD)cIndices[n]);
#else
                                                  (WORD)cIndices.m_pacList[n]);
#endif
      GetDxMesh(psDebrisElement)->AddFaces(cNewFaces, 0u, false);

      if (FLAT_THICKNESS(pcExplosion) > MIN_SOLID_THICKNESS) {
        // it gets a back, and sides along the edges that no other
        // triangle shares
        CVarArray<SFaceEdges> cEdges;
        FindSharedEdges(cEdges, cNewVertices, cNewFaces, SAME_POINT_DIST);
        unsigned int uFaces = cNewFaces.GetCount();
        WORD wBase = (WORD)cNewVertices.GetCount();
        for (i = 0u; i < uFaces; i++) {
          SFaceEdges& rsEdges = FLAT_ITEM(cEdges, i);
          if (rsEdges.IsAllShared()) continue;
          if (!IS_FLAT_SHARED(rsEdges, SFaceEdges::ceEdge01)) {
            SMeshFace* pcNewFace = &cNewFaces[cNewFaces.Add(2u, NULL)];
#line LINE_IN(747, 747, 847)
            AOA_ASSERT(pcNewFace);
            SMeshFace* psFace = &cNewFaces.GetList()[i];
            PutCorner(pcNewFace, 0, GetCorner(psFace, 0));
            PutCorner(pcNewFace, 1, GetCorner(psFace, 0) + wBase);
            PutCorner(pcNewFace, 2, GetCorner(psFace, 1));
            pcNewFace++;
            PutCorner(pcNewFace, 0, GetCorner(psFace, 0) + wBase);
            PutCorner(pcNewFace, 1, GetCorner(psFace, 1) + wBase);
            PutCorner(pcNewFace, 2, GetCorner(psFace, 1));
          }
          if (!IS_FLAT_SHARED(rsEdges, SFaceEdges::ceEdge02)) {
            SMeshFace* pcNewFace = &cNewFaces[cNewFaces.Add(2u, NULL)];
#line LINE_IN(770, 770, 870)
            AOA_ASSERT(pcNewFace);
            SMeshFace* psFace = &cNewFaces[i];
            PutCorner(pcNewFace, 0, GetCorner(psFace, 0));
            PutCorner(pcNewFace, 1, GetCorner(psFace, 2));
            PutCorner(pcNewFace, 2, GetCorner(psFace, 0) + wBase);
            pcNewFace++;
            PutCorner(pcNewFace, 0, GetCorner(psFace, 0) + wBase);
            PutCorner(pcNewFace, 1, GetCorner(psFace, 2));
            PutCorner(pcNewFace, 2, GetCorner(psFace, 2) + wBase);
          }
          if (!IS_FLAT_SHARED(rsEdges, SFaceEdges::ceEdge12)) {
            SMeshFace* pcNewFace = &cNewFaces[cNewFaces.Add(2u, NULL)];
#line LINE_IN(793, 793, 893)
            AOA_ASSERT(pcNewFace);
            SMeshFace* psFace = &cNewFaces[i];
            PutCorner(pcNewFace, 0, GetCorner(psFace, 1));
            PutCorner(pcNewFace, 1, GetCorner(psFace, 1) + wBase);
            PutCorner(pcNewFace, 2, GetCorner(psFace, 2));
            pcNewFace++;
            PutCorner(pcNewFace, 0, GetCorner(psFace, 1) + wBase);
            PutCorner(pcNewFace, 1, GetCorner(psFace, 2) + wBase);
            PutCorner(pcNewFace, 2, GetCorner(psFace, 2));
          }
        }
      }
      // the back is the front turned over and moved by the thickness
      unsigned int uBase = cNewVertices.GetCount();
      for (n = 0u; n < uNewFaces; n++) {
        cNewFaces.GetList()[n].Shift(0, (short)uBase);
        cNewFaces[n].Flip();
      }
      float fThick = -FLAT_THICKNESS(pcExplosion);
      for (n = 0u; n < uBase; n++) {
        AddScaled(cNewVertices[n].m_vPos, vDir, fThick);
      }
      GetDxMesh(psDebrisElement)->AddVertices(cNewVertices, true, false);
      GetDxMesh(psDebrisElement)->SetColor(uBase, uBase, TEST_COLOR);
      GetDxMesh(psDebrisElement)->AddFaces(cNewFaces, 0u, false);
      uPieces++;
    }
    // the mesh keeps the triangles that are left
    if (uPieces) {
      pcMesh->m_cFaces = cFaces;
      CDxMesh* pcDxMesh =
          (CDxMesh*)pcMesh->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
      if (pcDxMesh) {
        if (cFaces.m_uCount)
          pcDxMesh->AddFaces(cFaces, 0u, true);
        else
          pcDxMesh->Show(false);
      }
    }
  }
  return pcFirst;
}

#if AOA_VERSION >= AOA_2_9_2
// The exe calls it in this file; why VC6 did not expand it is not known.
#pragma auto_inline(off)
// FUNCTION: AOA_2_9_2 0x50D0F0
// ?FindCorner@SMeshFace@@QBEHH@Z
int SMeshFace::FindCorner(int iVertex) const {
  if (m_awVertex[0] == iVertex) return 0;
  if (m_awVertex[1] == iVertex) return 1;
  return m_awVertex[2] == iVertex ? 2 : FACE_NO_CORNER;
}
#pragma auto_inline(on)

// Break for capital ships: bigger pieces that turn around their own middle.
// FUNCTION: AOA_2_9_2 0x50D130
// ?BreakCapShip@CExplosionHdlr@@QAEPAV?$CLinkIDNode@USDebrisElement@@I@@PAVCGfxObj@@PAVCExplosion@@ABVCVector@@H@Z
CDebrisNode* CExplosionHdlr::BreakCapShip(CGfxObj* pcFrom,
                                          CExplosion* pcExplosion,
                                          const CVector& rvPos,
                                          int iMaxPieces) {
  if (!g_pcRandom) return NULL;
  unsigned int uPieces = 0u;
  unsigned int uTries = 0u;
  CDebrisNode* pcFirst = NULL;
  // no code comes of this test, but VC6 counts it
  if (uPieces) return pcFirst;
  for (CGfxMeshNode* pcMeshNode = pcFrom->m_cMeshes.m_pcFirstNode; pcMeshNode;
       pcMeshNode = pcMeshNode->m_pcNext) {
    CGfxMesh* pcMesh = pcMeshNode->m_pcItem;
    CVarArray<SMeshVertex> cVertices(true);
    CVarArray<SMeshFace> cFaces(true);
    cFaces = pcMesh->m_cFaces;
    cVertices = pcMesh->m_cVertices;
    while (uPieces < iMaxPieces && uTries < iMaxPieces) {
      unsigned int i;
      // the piece is what lies in a random beam from rvPos on
      CVector vDir(RANDOM_AXIS_PART, RANDOM_AXIS_PART, RANDOM_AXIS_PART);
      float fLen = vDir.GetLen();
      if (fLen < MIN_DIR_LEN) {
        uTries++;
        continue;
      }
      vDir.DivideBy(fLen);
      CVector vUp(RANDOM_AXIS_PART, RANDOM_AXIS_PART, RANDOM_AXIS_PART);
      fLen = vUp.GetLen();
      if (fLen < MIN_DIR_LEN) {
        uTries++;
        continue;
      }
      vUp.DivideBy(fLen);
      // two directions at right angles to the beam
      CVector vSide = vUp;
      vSide.CrossWith(vDir);
      vSide.NormalizeLen();
      vUp = vDir;
      vUp.CrossWith(vSide);
      vUp.NormalizeLen();

      CVarArray<SMeshFace> cNewFaces(true);
      cNewFaces.SetGrowBy(cFaces.m_uCount);
      CVarArray<DWORD> cIndices(true);
      cIndices.SetGrowBy(cFaces.m_uCount * TRIANGLE_CORNERS);
      float fDist =
          (float)g_pcRandom->RandRange(0, (unsigned int)pcMesh->m_fRadius >> 2);
      // the vertices in the beam
      for (i = 0u; i < cVertices.GetCount(); i++) {
        CVector vRel;
        vRel.SetDiff(cVertices.m_pacList[i].m_vPos, rvPos);
        float fAlong = GetDot(vRel, vDir);
        if (fAlong < fDist) continue;
        float fSide = GetDot(vRel, vSide);
        if (fSide > CAP_PIECE_WIDTH || fSide < -CAP_PIECE_WIDTH) continue;
        float fUp = vRel.Dot(vUp);
        if (fUp > CAP_PIECE_HEIGHT || fUp < -CAP_PIECE_HEIGHT) continue;
        // its triangles move over to the piece
        unsigned int uCount = cFaces.m_uCount;
        int iFace = 0;
        for (unsigned int j = 0u; j < uCount; j++) {
          SMeshFace& rsFace = cFaces.m_pacList[iFace];
          int iCorner = rsFace.FindCorner(i);
          if (iCorner != FACE_NO_CORNER) {
            cNewFaces.Add(rsFace);
            for (unsigned int k = 0u; k < TRIANGLE_CORNERS; k++) {
              cIndices.Add((DWORD)rsFace.GetVertex(k));
              cVertices.GetList()[rsFace.GetVertex(k)].m_sColor.Set(
                  COLOR_MAX, 0, 0, COLOR_MAX);
            }
            cFaces.Remove(iFace, iFace);
          } else
            iFace++;
        }
      }

      unsigned int uNewFaces = cNewFaces.GetCount();
      if (uNewFaces < MIN_PIECE_FACES) {
        uTries++;
        continue;
      }

      // only the vertices that the piece uses
      CVarArray<SMeshVertex> cNewVertices(true);
      unsigned int uMaxVertices = uNewFaces * TRIANGLE_CORNERS;
      cNewVertices.SetGrowBy(uMaxVertices);
      CVarArray<bool> cUsed(true);
      cUsed.SetSize(cIndices.m_uCount);
      cUsed.Fill(0u);
      // the piece's middle is that of its first triangle
      CVector vCenter = cVertices.GetList()[cIndices.GetList()[0]].m_vPos;
      vCenter += cVertices.GetList()[cIndices[1]].m_vPos;
      vCenter += cVertices.GetList()[cIndices[2]].m_vPos;
      float fPart = 1.0f / TRIANGLE_CORNERS;
      vCenter *= fPart;
      for (unsigned int n = 0u; n < cIndices.m_uCount; n++) {
        if (cUsed.GetList()[n]) continue;
        unsigned int uOld = cIndices.GetList()[n];
        if (uOld == cNewVertices.GetCount()) {
          cNewVertices.Add(cVertices[uOld]);
          cNewVertices.GetList()[cNewVertices.GetCount() - 1u].m_vPos -=
              vCenter;
          for (unsigned int k = n; k < cIndices.m_uCount; k++)
            if (cIndices.GetList()[k] == uOld && !cUsed.GetList()[k])
              cUsed.GetList()[k] = true;
        } else {
          unsigned int uNew = cNewVertices.Add(cVertices[uOld]);
          cNewVertices.GetList()[uNew].m_vPos -= vCenter;
          for (unsigned int k = n; k < cIndices.m_uCount; k++) {
            if (cIndices.GetList()[k] == uOld && !cUsed.GetList()[k]) {
              cIndices.GetList()[k] = uNew;
              cUsed.GetList()[k] = true;
            }
          }
        }
      }

      // the piece: a mesh of its own that looks like the one it came from
      CDebrisNode* pcNode = pcExplosion->m_cDebris.AddNode();
      if (!pcFirst) pcFirst = pcNode;
      SDebrisElement* psDebrisElement = pcNode->m_pcItem;
      psDebrisElement->m_vEffect = vCenter;
      psDebrisElement->pcDxMesh = g_pcGfx->GetMeshMgr()->Add();
#line 1163
      AOA_ASSERT(psDebrisElement->pcDxMesh);
      SetObjShown(GetDxMesh(psDebrisElement), true);
      SetUseMatrix(GetDxMesh(psDebrisElement), true);
      psDebrisElement->m_cMesh.CopyLook(*pcMesh);
      GetDxMesh(psDebrisElement)->SetPlaceItem(&GetMesh(psDebrisElement));
      GetDxMesh(psDebrisElement)
          ->Link(&GetMesh(psDebrisElement), CGfxItemBase::ceLinkGfxItemBase,
                 true);
      GetMesh(psDebrisElement)
          .SetLinkData(GetDxMesh(psDebrisElement), CGfxItemBase::ceLinkDxMesh);
      GetMesh(psDebrisElement).m_bVisible = true;
      CModelFrame* pcDebrisFrame = &GetMesh(psDebrisElement).m_cNode.m_cFrame;
      CopyMatrix(pcMesh->GetWorldMatrix(), pcDebrisFrame);
      (CVector&)pcDebrisFrame->m_vPos += vCenter;
      CGfxMat* pcMat = pcFrom->FindMat(pcMesh->m_cMatName.Str());
      if (pcMat) GetDxMesh(psDebrisElement)->SetMaterial(pcMat);
      // it flies off along the beam
      pcMesh->GetWorldMatrix()->Transform(&vDir);
      psDebrisElement->m_vSpeed =
          pcFrom->m_cNode.m_vVelocity * PIECE_SPEED_PART;
      psDebrisElement->m_vDir = vDir;
      SetSpeed(
          psDebrisElement,
          (float)(g_pcRandom->RandRange(0, pcExplosion->m_dwDebrisSpeed >> 2) +
                  pcExplosion->m_dwDebrisSpeed));

      // with the texture if there is one
      CGfxMatStage* pcStage =
          GetMesh(psDebrisElement).m_pcActiveRenderConfig->m_cMat.GetStage(0u);
      if (pcStage && !pcStage->m_cName.IsEmpty()) {
        unsigned int uTexCount = pcMesh->m_uTexCount;
        GetDxMesh(psDebrisElement)->Setup(false, true, true, uTexCount);
      } else {
        GetMesh(psDebrisElement).RemoveStageState(1, ALL_STATE_TYPES);
        GetMesh(psDebrisElement).RemoveStageState(2, ALL_STATE_TYPES);
        GetMesh(psDebrisElement)
            .SetStageState(0, D3DTSS_COLOROP, D3DTOP_DISABLE);
        GetDxMesh(psDebrisElement)->Setup(VERTEX_WORLD_NORMAL_COLOR);
      }
      // its front
      GetDxMesh(psDebrisElement)->AddVertices(cNewVertices, true, false);
      if (GetDxMesh(psDebrisElement)->m_uVertexUVCount)
        GetDxMesh(psDebrisElement)
            ->SetAllColors(SGfxColor(COLOR_MAX, COLOR_MAX, COLOR_MAX));
      for (n = 0u; n < cIndices.m_uCount; n++)
        cNewFaces[n / TRIANGLE_CORNERS].SetVertex(n % TRIANGLE_CORNERS,
                                                  (WORD)cIndices.m_pacList[n]);
      GetDxMesh(psDebrisElement)->AddFaces(cNewFaces, 0u, false);

      if (GetThickness(pcExplosion) > MIN_SOLID_THICKNESS) {
        // it gets a back, and sides along the edges that no other
        // triangle shares
        float fSamePoint = SAME_POINT_DIST;
        CVarArray<SFaceEdges> cEdges;
        FindSharedEdges(cEdges, cNewVertices, cNewFaces, fSamePoint);
        unsigned int uFaces = cNewFaces.GetCount();
        WORD wBase = (WORD)cNewVertices.GetCount();
        for (i = 0u; i < uFaces; i++) {
          SFaceEdges& rsEdges = cEdges.GetList()[i];
          if (rsEdges.IsAllShared()) continue;
          if (!IsShared(rsEdges, SFaceEdges::ceEdge01)) {
            SMeshFace* pcNewFace = &cNewFaces[cNewFaces.Add(2u, NULL)];
#line 1257
            AOA_ASSERT(pcNewFace);
            SMeshFace* psFace = &cNewFaces.GetList()[i];
            PutCorner(pcNewFace, 0, GetCorner(psFace, 0));
            PutCorner(pcNewFace, 1, GetCorner(psFace, 0) + wBase);
            PutCorner(pcNewFace, 2, GetCorner(psFace, 1));
            pcNewFace++;
            PutCorner(pcNewFace, 0, GetCorner(psFace, 0) + wBase);
            PutCorner(pcNewFace, 1, GetCorner(psFace, 1) + wBase);
            PutCorner(pcNewFace, 2, GetCorner(psFace, 1));
          }
          if (!IsShared(rsEdges, SFaceEdges::ceEdge02)) {
            SMeshFace* pcNewFace = &cNewFaces[cNewFaces.Add(2u, NULL)];
#line 1280
            AOA_ASSERT(pcNewFace);
            SMeshFace* psFace = &cNewFaces.GetList()[i];
            PutCorner(pcNewFace, 0, GetCorner(psFace, 0));
            PutCorner(pcNewFace, 1, GetCorner(psFace, 2));
            PutCorner(pcNewFace, 2, GetCorner(psFace, 0) + wBase);
            pcNewFace++;
            PutCorner(pcNewFace, 0, GetCorner(psFace, 0) + wBase);
            PutCorner(pcNewFace, 1, GetCorner(psFace, 2));
            PutCorner(pcNewFace, 2, GetCorner(psFace, 2) + wBase);
          }
          if (!IsShared(rsEdges, SFaceEdges::ceEdge12)) {
            SMeshFace* pcNewFace = &cNewFaces[cNewFaces.Add(2u, NULL)];
#line 1303
            AOA_ASSERT(pcNewFace);
            SMeshFace* psFace = &cNewFaces.GetList()[i];
            PutCorner(pcNewFace, 0, GetCorner(psFace, 1));
            PutCorner(pcNewFace, 1, GetCorner(psFace, 1) + wBase);
            PutCorner(pcNewFace, 2, GetCorner(psFace, 2));
            pcNewFace++;
            PutCorner(pcNewFace, 0, GetCorner(psFace, 1) + wBase);
            PutCorner(pcNewFace, 1, GetCorner(psFace, 2) + wBase);
            PutCorner(pcNewFace, 2, GetCorner(psFace, 2));
          }
        }
      }
      // the back is the front turned over and moved by the thickness
      unsigned int uBase = cNewVertices.GetCount();
      for (n = 0u; n < uNewFaces; n++) {
        cNewFaces.GetList()[n].Shift(0, (short)uBase);
        cNewFaces.GetList()[n].Flip();
      }
      float fThick = -GetThickness(pcExplosion);
      for (n = 0u; n < uBase; n++) {
        AddScaled(cNewVertices.GetList()[n].m_vPos, vDir, fThick);
      }
      GetDxMesh(psDebrisElement)->AddVertices(cNewVertices, true, false);
      GetDxMesh(psDebrisElement)->SetColor(uBase, uBase, CAP_BACK_COLOR);
      GetDxMesh(psDebrisElement)->AddFaces(cNewFaces, 0u, false);
      uPieces++;
    }
    // the mesh keeps the triangles that are left
    if (uPieces) {
      pcMesh->m_cFaces = cFaces;
      CDxMesh* pcDxMesh =
          (CDxMesh*)pcMesh->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
      if (pcDxMesh) {
        if (cFaces.m_uCount)
          pcDxMesh->AddFaces(cFaces, 0u, true);
        else
          pcDxMesh->Show(false);
      }
    }
  }
  return pcFirst;
}
#endif

// FUNCTION: AOA_2_8_0 0x509C10
// ??0SMeshFace@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x509FE0
// ??0?$CLinkIDNode@USDebrisElement@@I@@QAE@PAV?$CLinkIDList@USDebrisElement@@I@@@Z
// SYNTHETIC: AOA_2_8_0 0x50A120
// ??_G?$CLinkIDNode@USDebrisElement@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59EDB8
// class CLinkIDNode<SDebrisElement, unsigned int>

// TEMPLATE: AOA_2_8_0 0x509C30
// ?AddNode@?$CLinkIDList@VCExplosion@@I@@QAEPAV?$CLinkIDNode@VCExplosion@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x509DB0
// ??_G?$CLinkIDNode@VCExplosion@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59EDB0
// class CLinkIDNode<CExplosion, unsigned int>
// FUNCTION: AOA_2_8_0 0x509EE0
// ??1CExplosion@@QAE@XZ

// Compiled from headers in this file:
// FUNCTION: AOA_2_8_0 0x46A2D0
// ?Ran1@CRandomGen@@QAEMXZ

// In 2.9.2 the graphics library expands less, and the exe has the copies of
// this file:
// TEMPLATE: AOA_2_9_2 0x50F020
// ?Add@?$CVarArray@USMeshVertex@@@@QAEIIPBUSMeshVertex@@@Z
// TEMPLATE: AOA_2_9_2 0x50F310
// ?Add@?$CVarArray@USMeshFace@@@@QAEIIPBUSMeshFace@@@Z

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x50EF00
// ?Remove@?$CVarArray@USMeshVertex@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_9_2 0x50EFF0
// ?Set@?$CVarArray@USMeshVertex@@@@QAEXIPBUSMeshVertex@@@Z
// TEMPLATE: AOA_2_9_2 0x50F2E0
// ?Set@?$CVarArray@USMeshFace@@@@QAEXIPBUSMeshFace@@@Z
// TEMPLATE: AOA_2_9_2 0x50F4A0
// ?Remove@?$CVarArray@USFaceEdges@@@@QAEXJJ@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CExplosionSizeCheck
    [sizeof(CExplosion) == 0x37Cu && sizeof(SDebrisElement) == 0x2D8u ? 1 : -1];
#endif
