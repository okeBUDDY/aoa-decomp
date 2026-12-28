// A bounding box with its sphere (original:
// D:\dv\aoa\Src\GfxCode\GfxBox.cpp).

// the headers below need these first
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "Dx7Api.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "GfxBox.hpp"
#line 55 "D:\\dv\\aoa\\Src\\GfxCode\\GfxBox.cpp"

#define BOX_POINTS 8u

// FUNCTION: AOA_2_8_0 0x4F7350
// ?Reset@CGfxBox@@QAEXXZ
void CGfxBox::Reset() {
  m_vMin.x = 0;
  m_vMin.y = 0;
  m_vMin.z = 0;
  m_vMax.x = 0;
  m_vMax.y = 0;
  m_vMax.z = 0;
  m_dwSet = 0u;
  m_fRadius = 0;
  m_vCenter.x = 0;
  m_vCenter.y = 0;
  m_vCenter.z = 0;
}

// FUNCTION: AOA_2_8_0 0x4F7380
// ?Set@CGfxBox@@QAEXPBU_D3DVECTOR@@0@Z
void CGfxBox::Set(const D3DVECTOR* pvMin, const D3DVECTOR* pvMax) {
  *(D3DVECTOR*)&m_vMin = *pvMin;
  *(D3DVECTOR*)&m_vMax = *pvMax;
  Normalize();
}

// FUNCTION: AOA_2_8_0 0x4F73C0
// ?Normalize@CGfxBox@@QAEXXZ
void CGfxBox::Normalize() {
  float fOldMin;
  for (unsigned int i = 0u; i < AXIS_SET_FLAGS; i++) m_abSet[i] = true;
  if (m_vMax.x < m_vMin.x) {
    fOldMin = m_vMin.x;
    m_vMin.x = m_vMax.x;
    m_vMax.x = fOldMin;
  }
  if (m_vMax.y < m_vMin.y) {
    fOldMin = m_vMin.y;
    m_vMin.y = m_vMax.y;
    m_vMax.y = fOldMin;
  }
  if (m_vMax.z < m_vMin.z) {
    fOldMin = m_vMin.z;
    m_vMin.z = m_vMax.z;
    m_vMax.z = fOldMin;
  }
  UpdateCenter();
}

// FUNCTION: AOA_2_8_0 0x4F74C0
// ?GetCorners@CGfxBox@@QAEXAAV?$CVarArray@VCVector@@@@@Z
void CGfxBox::GetCorners(CVarArray<CVector>& rcPoints) {
  if (rcPoints.m_uCount < BOX_POINTS)
    rcPoints.Add(BOX_POINTS - rcPoints.m_uCount, NULL);
  rcPoints[BOX_ALL_HIGH] = m_vMax;
  rcPoints[BOX_ALL_LOW] = m_vMin;
  rcPoints[BOX_LOW_X].Set(m_vMin.x, m_vMax.y, m_vMax.z);
  rcPoints[BOX_LOW_Y].Set(m_vMax.x, m_vMin.y, m_vMax.z);
  rcPoints[BOX_LOW_Z].Set(m_vMax.x, m_vMax.y, m_vMin.z);
  rcPoints[BOX_HIGH_X].Set(m_vMax.x, m_vMin.y, m_vMin.z);
  rcPoints[BOX_HIGH_Y].Set(m_vMin.x, m_vMax.y, m_vMin.z);
  rcPoints[BOX_HIGH_Z].Set(m_vMin.x, m_vMin.y, m_vMax.z);
}

// FUNCTION: AOA_2_8_0 0x4F75A0
// ?GetCrossCorners@CGfxBox@@QAEXAAV?$CVarArray@VCVector@@@@@Z
void CGfxBox::GetCrossCorners(CVarArray<CVector>& rcPoints) {
  if (rcPoints.m_uCount < BOX_POINTS)
    rcPoints.Add(BOX_POINTS - rcPoints.m_uCount, NULL);
  rcPoints[0u].Set(m_vCenter.x, m_vMax.y, m_vMin.z);
  rcPoints[1u].Set(m_vCenter.x, m_vMax.y, m_vMax.z);
  rcPoints[2u].Set(m_vCenter.x, m_vMin.y, m_vMax.z);
  rcPoints[3u].Set(m_vCenter.x, m_vMin.y, m_vMin.z);
  rcPoints[4u].Set(m_vMin.x, m_vMax.y, m_vCenter.z);
  rcPoints[5u].Set(m_vMax.x, m_vMax.y, m_vCenter.z);
  rcPoints[6u].Set(m_vMax.x, m_vMin.y, m_vCenter.z);
  rcPoints[7u].Set(m_vMin.x, m_vMin.y, m_vCenter.z);
}

// FUNCTION: AOA_2_8_0 0x4F7680
// ?AddX@CGfxBox@@QAEXM@Z
void CGfxBox::AddX(float fX) {
  bool bChanged = false;
  if (!m_abSet[0] || m_vMax.x < fX) {
    m_vMax.x = fX;
    bChanged = true;
  }
  if (!m_abSet[0] || m_vMin.x > fX) {
    m_vMin.x = fX;
    bChanged = true;
  }
  m_abSet[0] = true;
  if (bChanged) UpdateCenter();
}

// FUNCTION: AOA_2_8_0 0x4F7770
// ?AddY@CGfxBox@@QAEXM@Z
void CGfxBox::AddY(float fY) {
  bool bChanged = false;
  if (!m_abSet[1] || m_vMax.y < fY) {
    m_vMax.y = fY;
    bChanged = true;
  }
  if (!m_abSet[1] || m_vMin.y > fY) {
    m_vMin.y = fY;
    bChanged = true;
  }
  m_abSet[1] = true;
  if (bChanged) UpdateCenter();
}

// FUNCTION: AOA_2_8_0 0x4F7860
// ?AddZ@CGfxBox@@QAEXM@Z
void CGfxBox::AddZ(float fZ) {
  bool bChanged = false;
  if (!m_abSet[2] || m_vMax.z < fZ) {
    m_vMax.z = fZ;
    bChanged = true;
  }
  if (!m_abSet[2] || m_vMin.z > fZ) {
    m_vMin.z = fZ;
    bChanged = true;
  }
  m_abSet[2] = true;
  if (bChanged) UpdateCenter();
}

// FUNCTION: AOA_2_8_0 0x4F7950
// ?AddPoint@CGfxBox@@QAEXPBU_D3DVECTOR@@@Z
void CGfxBox::AddPoint(const D3DVECTOR* pvPoint) {
  AddX(pvPoint->x);
  AddY(pvPoint->y);
  AddZ(pvPoint->z);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x544380
// ?UpdateCenter@CGfxBox@@QAEMXZ
float CGfxBox::UpdateCenter() {
  m_vCenter = m_vMax - m_vMin;
  m_vCenter *= 0.5f;
  m_vCenter += m_vMin;
  m_fRadius = m_vMin.GetDistance(m_vCenter);
  return m_fRadius;
}
#endif

// FUNCTION: AOA_2_8_0 0x4F7B70
// ?Inflate@CGfxBox@@QAEXMMM@Z
void CGfxBox::Inflate(float fX, float fY, float fZ) {
  m_vMin.x -= fX;
  m_vMin.y -= fY;
  m_vMin.z -= fZ;
  float fNewX = m_vMax.x + fX;
  m_vMax.x = fNewX;
  float fNewY = m_vMax.y + fY;
  m_vMax.y = fNewY;
  float fNewZ = m_vMax.z + fZ;
  m_vMax.z = fNewZ;
  UpdateCenter();
}

// FUNCTION: AOA_2_8_0 0x4F7C60
// ?Scale@CGfxBox@@QAEXMMM@Z
void CGfxBox::Scale(float fX, float fY, float fZ) {
  m_vMin.x *= fX;
  m_vMin.y *= fY;
  m_vMin.z *= fZ;
  float fNewX = m_vMax.x * fX;
  m_vMax.x = fNewX;
  float fNewY = m_vMax.y * fY;
  m_vMax.y = fNewY;
  float fNewZ = m_vMax.z * fZ;
  m_vMax.z = fNewZ;
  UpdateCenter();
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5444D0
// ?IsInside@CGfxBox@@QBE_NABVCVector@@@Z
bool CGfxBox::IsInside(const CVector& rvPoint) const {
  if (rvPoint.x >= m_vMin.x && rvPoint.x <= m_vMax.x && rvPoint.y >= m_vMin.y &&
      rvPoint.y <= m_vMax.y && rvPoint.z >= m_vMin.z && rvPoint.z <= m_vMax.z)
    return true;
  return false;
}
#endif

// FUNCTION: AOA_2_8_0 0x4F7D50
// ?Contains@CGfxBox@@QAE_NMMM@Z
bool CGfxBox::Contains(float fX, float fY, float fZ) {
  if (fX >= m_vMin.x && fX <= m_vMax.x && fY >= m_vMin.y && fY <= m_vMax.y &&
      fZ >= m_vMin.z && fZ <= m_vMax.z)
    return true;
  return false;
}

// Looks at the places where the line goes through the planes of the six sides.
// FUNCTION: AOA_2_8_0 0x4F7DB0
// ?CrossesLine@CGfxBox@@QAE_NABVCVector@@0@Z
bool CGfxBox::CrossesLine(const CVector& rvStart, const CVector& rvEnd) {
  float fDirX = rvEnd.x - rvStart.x;
  float fDirY = rvEnd.y - rvStart.y;
  float fDirZ = rvEnd.z - rvStart.z;
  float fLen = (float)sqrt(fDirX * fDirX + fDirY * fDirY + fDirZ * fDirZ);
  if (fLen == 0.0f) return false;
  fDirX /= fLen;
  fDirY /= fLen;
  fDirZ /= fLen;
  // where the line goes through the two sides across x: is it inside the box
  // there?
  const CVector* pvLow;
  const CVector* pvHigh;
  if (rvStart.x < rvEnd.x) {
    pvLow = &rvStart;
    pvHigh = &rvEnd;
  } else {
    pvHigh = &rvStart;
    pvLow = &rvEnd;
  }
  if (fDirX != 0.0f) {
    bool bCrossed = false;
    if (m_vMax.x > pvLow->x && m_vMax.x < pvHigh->x) {
      bCrossed = true;
      float fDist = (m_vMax.x - pvLow->x) / fDirX;
      float fY = fDist * fDirY + pvLow->y;
      float fZ = fDist * fDirZ + pvLow->z;
      if (fY >= m_vMin.y && fY <= m_vMax.y && fZ >= m_vMin.z && fZ <= m_vMax.z)
        return true;
    }
    if (m_vMin.x > pvLow->x && m_vMin.x < pvHigh->x) {
      float fDist = (m_vMin.x - pvLow->x) / fDirX;
      float fY = fDist * fDirY + pvLow->y;
      float fZ = fDist * fDirZ + pvLow->z;
      if (fY >= m_vMin.y && fY <= m_vMax.y && fZ >= m_vMin.z && fZ <= m_vMax.z)
        return true;
    } else if (!bCrossed && (pvLow->x < m_vMin.x || pvHigh->x > m_vMax.x))
      return false;
  }
  // the same across y
  if (rvStart.y < rvEnd.y) {
    pvLow = &rvStart;
    pvHigh = &rvEnd;
  } else {
    pvHigh = &rvStart;
    pvLow = &rvEnd;
  }
  if (fDirY != 0.0f) {
    bool bCrossed = false;
    if (m_vMax.y > pvLow->y && m_vMax.y < pvHigh->y) {
      bCrossed = true;
      float fDist = (m_vMax.y - pvLow->y) / fDirY;
      float fX = fDist * fDirX + pvLow->x;
      float fZ = fDist * fDirZ + pvLow->z;
      if (fX >= m_vMin.x && fX <= m_vMax.x && fZ >= m_vMin.z && fZ <= m_vMax.z)
        return true;
    }
    if (m_vMin.y > pvLow->y && m_vMin.y < pvHigh->y) {
      float fDist = (m_vMin.y - pvLow->y) / fDirY;
      float fX = fDist * fDirX + pvLow->x;
      float fZ = fDist * fDirZ + pvLow->z;
      if (fX >= m_vMin.x && fX <= m_vMax.x && fZ >= m_vMin.z && fZ <= m_vMax.z)
        return true;
    } else if (!bCrossed && (pvLow->y < m_vMin.y || pvHigh->y > m_vMax.y))
      return false;
  }
  // and across z
  if (rvStart.z < rvEnd.z) {
    pvLow = &rvStart;
    pvHigh = &rvEnd;
  } else {
    pvHigh = &rvStart;
    pvLow = &rvEnd;
  }
  if (fDirZ != 0.0f) {
    bool bCrossed = false;
    if (m_vMax.z > pvLow->z && m_vMax.z < pvHigh->z) {
      bCrossed = true;
      float fDist = (m_vMax.z - pvLow->z) / fDirZ;
      float fX = fDist * fDirX + pvLow->x;
      float fY = fDist * fDirY + pvLow->y;
      if (fY >= m_vMin.y && fY <= m_vMax.y && fX >= m_vMin.x && fX <= m_vMax.x)
        return true;
    }
    if (m_vMin.z > pvLow->z && m_vMin.z < pvHigh->z) {
      float fDist = (m_vMin.z - pvLow->z) / fDirZ;
      float fX = fDist * fDirX + pvLow->x;
      float fY = fDist * fDirY + pvLow->y;
      if (fY >= m_vMin.y && fY <= m_vMax.y && fX >= m_vMin.x && fX <= m_vMax.x)
        return true;
    } else if (!bCrossed && (pvLow->z < m_vMin.z || pvHigh->z > m_vMax.z))
      return false;
  }
  return IsInside(rvStart) || IsInside(rvEnd);
}

// Helpers of HitEllipsoid. The brackets around single products matter: each one
// is an expression more for VC6 and turns the order of the sums.
inline float GetHalfSize(float fMin, float fMax) {
  return (fMax - fMin + 1.0f) * 0.5f;
}

// a vector with a factor for each part
inline void ScaleVec(CVector& rvOut, const CVector& rvVec, float fX, float fY,
                     float fZ) {
  rvOut.Set((rvVec.x * fX), rvVec.y * fY, rvVec.z * fZ);
}
// a dot product
inline float DotXYZ(const CVector& rvA, const CVector& rvB) {
#if AOA_VERSION >= AOA_2_9_2
  return (rvA.x * rvB.x + (rvA.z * rvB.z)) + rvA.y * rvB.y;
#else
  return (rvA.x * rvB.x + (rvA.y * rvB.y)) + rvA.z * rvB.z;
#endif
}

// Not in the exe, as nothing calls it. The build of September 2001 (2.7.1) has
// a function here that holds only this assert (docs/guesses.md); its name and
// its arguments can't be told. Here it shows by this file's name, which stands
// in front of the texts of HitEllipsoid.
void HitBoxUnfinished() { AOA_ASSERT(false); }

// FUNCTION: AOA_2_8_0 0x4F82C0
// ?HitEllipsoid@CGfxBox@@QAEMPAVCVector@@ABV2@1M_N@Z
float CGfxBox::HitEllipsoid(CVector* pcHitPos, const CVector& rvStart,
                            const CVector& rvDir, float fMax, bool bSphere) {
#line 397
  AOA_ASSERT(pcHitPos);
  // first half the size along each axis, then one by its square
  float fX = GetHalfSize(m_vMin.x, m_vMax.x);
  float fY = GetHalfSize(m_vMin.y, m_vMax.y);
  float fZ = GetHalfSize(m_vMin.z, m_vMax.z);
  float fRatio = (GetRadius() / fZ);
  fX = 1.0f / (fX * fX);
  fY = 1.0f / (fY * fY);
  fZ = 1.0f / (fZ * fZ);
  if (bSphere) {
    fRatio *= fRatio;
    fX = fX / fRatio;
    fY = fY / fRatio;
    fZ = fZ / fRatio;
  }
  // a quadratic equation for the distance: fA * t * t + 2 * fB * t + fC = 0
  CVector vRel;
  vRel = rvStart - GetCenter();
  float afHit[2];
  CVector vScaledDir;
  ScaleVec(vScaledDir, rvDir, fX, fY, fZ);
  CVector vScaledRel;
  ScaleVec(vScaledRel, vRel, fX, fY, fZ);
  float fA = DotXYZ(vScaledDir, rvDir);
  float fB = DotXYZ(vScaledRel, rvDir);
  float fDist = -1.0f;
  float fC = vRel.Dot(vScaledRel) - 1.0f;
  float fRoot = fB * fB - fC * fA;
  if (fRoot < 0.0f) return -1.0f;
  if (fRoot > 0.0f) {
    fRoot = sqrtf(fRoot);
    float fScale = 1.0f / fA;
    float fNear = (-fB - fRoot) * fScale;
    float fFar = (fRoot - fB) * fScale;
    afHit[0] = fNear;
    afHit[1] = fFar;
    if (afHit[0] >= 0.0f) {
      if (afHit[0] < afHit[1]) {
        if (afHit[0] > fMax) return -1.0f;
        *pcHitPos = rvStart + rvDir * afHit[0];
        fDist = afHit[0];
      } else {
        if (afHit[1] > fMax) return -1.0f;
        *pcHitPos = rvStart + rvDir * afHit[1];
        fDist = afHit[1];
      }
    } else if (afHit[1] >= 0.0f) {
      if (afHit[1] > fMax) return -1.0f;
      *pcHitPos = rvStart + rvDir * afHit[1];
      fDist = afHit[1];
    }
  } else {
    afHit[0] = -(fB / fA);
    if (afHit[0] >= 0.0f) {
      if (afHit[0] > fMax) return -1.0f;
      *pcHitPos = rvStart + rvDir * afHit[0];
      fDist = afHit[0];
    }
  }
  return fDist;
}

// FUNCTION: AOA_2_8_0 0x4F8730
// ?HitSphere@CGfxBox@@QAEMPAVCVector@@ABV2@1M@Z
float CGfxBox::HitSphere(CVector* pcHitPos, const CVector& rvStart,
                         const CVector& rvDir, float fMax) {
  float fSize = m_vMax.x > m_vMax.y ? m_vMax.x : m_vMax.y;
  if (fSize < m_vMax.z) fSize = m_vMax.z;
  CVector vRel = m_vCenter - rvStart;
  float fLen = vRel.GetLength();
  float fAlong = vRel.Dot(rvDir);
  float fRoot = fSize * fSize - (fLen * fLen - fAlong * fAlong);
  if (fRoot < 0.0f) return -1.0f;
  float fDist = fAlong - (float)sqrt(fRoot);
  if (fDist > fMax) return -1.0f;
  if (pcHitPos) *pcHitPos = rvStart + rvDir * fDist;
  return fDist;
}

// CVector::GetDistance, out of line in AddPoint
// FUNCTION: AOA_2_8_0 0x4E9F70
// ?GetDistance@CVector@@QBEMABV1@@Z
// FUNCTION: AOA_2_8_0 0x44D380
// ??G@YA?AVCVector@@ABV0@0@Z
// FUNCTION: AOA_2_8_0 0x44D3E0
// ??YCVector@@QAEAAV0@ABV0@@Z

// FUNCTION: AOA_2_8_0 0x4F8840
// ?Write@CGfxBox@@QAEXAAVCDataStream@@@Z
void CGfxBox::Write(CDataStream& rcStream) {
  rcStream.Write((const CXYZ_f&)m_vMin);
  rcStream.Write((const CXYZ_f&)m_vMax);
}

// FUNCTION: AOA_2_8_0 0x4F8950
// ?Read@CGfxBox@@QAEXAAVCDataStream@@@Z
void CGfxBox::Read(CDataStream& rcStream) {
  rcStream.Read((CXYZ_f&)m_vMin);
  rcStream.Read((CXYZ_f&)m_vMax);
  Normalize();
}
// TEMPLATE: AOA_2_8_0 0x441DE0
// ?Add@?$CVarArray@VCVector@@@@QAEIIPBVCVector@@@Z

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x544430
// ?Inflate@CGfxBox@@QAEXMMM@Z
// FUNCTION: AOA_2_9_2 0x544480
// ?Scale@CGfxBox@@QAEXMMM@Z

#if AOA_VERSION >= AOA_2_9_2
// here and not in the header, where one more name turns functions of other
// files
typedef char CGfxBoxSizeCheck[sizeof(CGfxBox) == 0x2Cu ? 1 : -1];
#endif
