#line 2 "D:\\dv\\aoa\\src\\AoAIncludeCode\\ShotPredictor.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAIncludeCode\\ShotPredictor.cpp"
#endif
// Where to aim to hit a moving ship: the original's
// D:\dv\aoa\src\AoAIncludeCode\ShotPredictor.cpp (0x4C4390-0x4C4910).

// the headers below need these first
#include <math.h>
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "GfxItemBase.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "ShotPredictor.hpp"

#define DEFAULT_RANGE_TIME 2.5f  // s, a shot that flies longer falls short
#define NEAR_RANGE_TIME 2.0f     // s more, which still counts as near
// of the way to the target, how far the aim is moved ahead of the ship
#define AIM_AHEAD_PART (1.0f / 13.0f)

// the way from one point to another
struct CDiffVector : public CVector {
  float GetSquare() const { return (float)(y * y) + x * x + z * z; }
};

// rvWorld seen from a ship with these axes; y points down as on the screen
inline void ToShipAxes(CVector& rvTo, const CVector& rvWorld,
                       const float aafAxis[3][3]) {
  rvTo.x = rvWorld.x * aafAxis[0][0] + rvWorld.y * aafAxis[1][0] +
           rvWorld.z * aafAxis[2][0];
  rvTo.y = -(rvWorld.x * aafAxis[0][1] + rvWorld.y * aafAxis[1][1] +
             rvWorld.z * aafAxis[2][1]);
  rvTo.z = rvWorld.x * aafAxis[0][2] + rvWorld.y * aafAxis[1][2] +
           rvWorld.z * aafAxis[2][2];
}

// FUNCTION: AOA_2_8_0 0x4C4390
// ??0CShotPredictor@@QAE@XZ
CShotPredictor::CShotPredictor() {
  m_fMaxTime = DEFAULT_RANGE_TIME;
  m_fCenterX = 0;
  m_fCenterY = 0;
  m_fScale = 0;
}

// FUNCTION: AOA_2_8_0 0x4C43B0
// ?SetView@CShotPredictor@@QAEXMMM@Z
void CShotPredictor::SetView(float fWidth, float fHeight, float fScale) {
  m_fCenterX = fWidth * 0.5f;
  m_fCenterY = fHeight * 0.5f;
  m_fScale = fScale;
}

// Not in the exe, the linker dropped it: the text is that of build 2.7.1
// (0x5235D0), which names the two states in its asserts (docs/guesses.md).
// There it is a second Predict of the class; one more name in ShotPredictor.hpp
// would turn functions of other files.
// Where to aim is worked out in the shooter's own axes. A target behind it is
// not looked for, and the point's place in the world is not stored.
void PredictFromStates(CShotPredictor* pcPredictor, SShotPrediction* psResult,
                       SShipState* psSelfKtx, SShipState* psTgtKtx,
                       float fSpeed) {
#line 28
  AOA_ASSERT(psSelfKtx);
  AOA_ASSERT(psTgtKtx);
  CVector vDiff(psTgtKtx->m_vTargetPos.x - psSelfKtx->m_vPos.x,
                psTgtKtx->m_vTargetPos.y - psSelfKtx->m_vPos.y,
                psTgtKtx->m_vTargetPos.z - psSelfKtx->m_vPos.z);
  CVector vTo;
  ToShipAxes(vTo, vDiff, psSelfKtx->m_aafAxis);
  if (vTo.z < 0) {
    psResult->Clear();
    return;
  }
  vDiff.Set(psTgtKtx->m_vTargetVelocity.x - psSelfKtx->m_vVelocity.x,
            psTgtKtx->m_vTargetVelocity.y - psSelfKtx->m_vVelocity.y,
            psTgtKtx->m_vTargetVelocity.z - psSelfKtx->m_vVelocity.z);
  CVector vVel;
  ToShipAxes(vVel, vDiff, psSelfKtx->m_aafAxis);
  float fCenterX = pcPredictor->m_fCenterX;
  float fCenterY = pcPredictor->m_fCenterY;
  float fScale = fCenterX / vTo.z;
  psResult->SetResult(SShotPrediction::SHOT_FAR);
  float fTime = vTo.z / (fSpeed - vVel.z);
  psResult->SetTime(fTime);
  if (fTime >= 0) {
    if (fTime <= pcPredictor->m_fMaxTime)
      psResult->SetResult(SShotPrediction::SHOT_INRANGE);
    else if (pcPredictor->m_fMaxTime + NEAR_RANGE_TIME > fTime)
      psResult->SetResult(SShotPrediction::SHOT_NEAR);
  }
  psResult->m_vScreen.x = (fTime * vVel.x + vTo.x) * fScale + fCenterX - 1.0f;
  psResult->m_vScreen.y = (fTime * vVel.y + vTo.y) * fScale + fCenterY - 1.0f;
  psResult->m_vScreen.z = pcPredictor->m_fScale;
}

// The shot leaves the shooter at fSpeed while the target keeps its velocity, so
// the time of the hit solves a quadratic.
// FUNCTION: AOA_2_8_0 0x4C43E0
// ?Predict@CShotPredictor@@QAEXPAUSShotPrediction@@PAVCGfxItemBase@@1M@Z
void CShotPredictor::Predict(SShotPrediction* psResult, CGfxItemBase* pcSelf,
                             CGfxItemBase* pcTgt, float fSpeed) {
#line 109
  AOA_ASSERT(pcSelf);
  AOA_ASSERT(pcTgt);
  // The shot meets the target when |distance + velocity * t| = speed * t, a
  // quadratic equation for the time t
  CVector vVel(pcTgt->m_cNode.m_vVelocity);
  vVel.D3DVECTOR::operator-=(pcSelf->m_cNode.m_vVelocity);
  const CVector& rvTgt = *(CVector*)pcTgt->GetWorldPos();
  const CVector& rvSelf = *(CVector*)pcSelf->GetWorldPos();
  float fTime;
  float fTime1;
  float fTime2;
  float fA;
  float fB;
  float fRoot;
  {
    CDiffVector vDiff;
    vDiff.Set(rvSelf.x - rvTgt.x, rvSelf.y - rvTgt.y, rvSelf.z - rvTgt.z);
    float fVel = vVel.GetLenRoot();
    fA = fSpeed * fSpeed - fVel * fVel;
    fB = vDiff.Dot(vVel) * 2.0f;
    float fC = -vDiff.GetSquare();
    fRoot = fB * fB - fC * fA * 4.0f;
  }
  if (fRoot < 0) {
    psResult->Clear();
    return;
  }
  fRoot = (float)sqrt(fRoot);
  fTime1 = (fRoot - fB) / (fA * 2.0f);
  fTime2 = (-fB - fRoot) / (fA * 2.0f);
  if (fTime1 < 0 && fTime2 < 0) {
    psResult->Clear();
    return;
  }
  // the earlier of the two times that lie ahead
  if (fTime1 >= 0 && fTime2 >= 0) {
    if (fTime1 < fTime2)
      fTime = fTime1;
    else
      fTime = fTime2;
  } else if (fTime2 < 0)
    fTime = fTime1;
  else
    fTime = fTime2;
  if (fTime < 0) {
    g_cLog.Printf("ASSERT_WARNING: Predictor Time1(%.2f) Time2 a(%.2f) b(%.2f)",
                  fTime, fTime1, fTime2);
    psResult->Clear();
    return;
  }

  // where the target is by then, and the way there
  CVector vAim = vVel * fTime + rvTgt;
  CVector vTo;
  vTo.SetDiff(vAim, rvSelf);
  psResult->SetPos(vAim);
  psResult->SetDir(vTo);
  psResult->m_vDir /= psResult->m_vDir.GetLength();
  psResult->SetResult(SShotPrediction::SHOT_FAR);
  psResult->m_fTime = fTime;
  if (fTime <= m_fMaxTime)
    psResult->SetResult(SShotPrediction::SHOT_INRANGE);
  else if (m_fMaxTime + NEAR_RANGE_TIME > fTime)
    psResult->SetResult(SShotPrediction::SHOT_NEAR);

  // where that point is on the screen
  if (m_fScale != 0) {
    CFrame* pcFrame = pcSelf->m_cNode.GetMatrix();
    if (SquareMagnitude(vVel) != 0) {
      CVector vDir(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
      float fLen = vTo.GetLen();
      fLen *= AIM_AHEAD_PART;
      vDir *= fLen;
      vTo += vDir;
      vTo.NormalizeLen();
    }
    pcFrame->TransformBack(&vTo);
    if (vTo.z <= 0) {
      psResult->Clear();
      return;
    }
    float fCenterY = m_fCenterY;
    float fScale = m_fScale / vTo.z;
    psResult->m_vScreen.x = vTo.x * fScale + m_fCenterX - 0.5f;
    float fY = -(vTo.y * fScale);
    psResult->m_vScreen.y = fY + fCenterY - 0.5f;
    psResult->m_vScreen.z = m_fScale;
  }
}
