// Frames and matrices for the 3D code (0x50AC70-0x50B7AF; the original's file
// and class names are unknown).
#ifndef GFXMATRIX_HPP
#define GFXMATRIX_HPP

#define FAR_AWAY 1e10f  // the start of a search for the nearest

#include "GfxVector.hpp"

#define AXES 3  // x, y and z

// A row of a matrix: one axis of a frame.
struct SMatrixRow {
  D3DVECTOR m_vAxis;
  float m_fW;
};

// A frame: three axes and a position.
class CFrame {
 public:
  // rotates a vector into this frame
  void Transform(D3DVECTOR* pvVec)  // 0x53D690
  {
    float fZ =
        (m_vDir.z * pvVec->z + m_vUp.z * pvVec->y) + m_vRight.z * pvVec->x;
    float fY =
        (m_vDir.y * pvVec->z + m_vUp.y * pvVec->y) + m_vRight.y * pvVec->x;
    float fX =
        (m_vDir.x * pvVec->z + m_vUp.x * pvVec->y) + m_vRight.x * pvVec->x;
    pvVec->x = fX;
    pvVec->y = fY;
    pvVec->z = fZ;
  }
  // the other way: turns a vector into the frame's own axes, and with bMove
  // adds the position
  void TransformBack(D3DVECTOR* pvVec, bool bMove);  // 0x4F99E0
  // the same without the position
  void TransformBack(CVector* pvVec) {
    float fZ =
        (m_vDir.x * pvVec->x + m_vDir.y * pvVec->y) + m_vDir.z * pvVec->z;
    float fY = (m_vUp.x * pvVec->x + m_vUp.y * pvVec->y) + m_vUp.z * pvVec->z;
    pvVec->x =
        (m_vRight.y * pvVec->y + m_vRight.z * pvVec->z) + m_vRight.x * pvVec->x;
    pvVec->y = fY;
    pvVec->z = fZ;
  }
  // sets a vector to a point given from the frame's position
  void MoveTo(CVector* pvVec, float fX, float fY, float fZ) const {
    pvVec->x = fX + m_vPos.x;
    pvVec->y = fY + m_vPos.y;
    pvVec->z = fZ + m_vPos.z;
  }
  // Transform, and moves the vector to the frame's position
  void TransformPos(CVector* pvVec) {
    MoveTo(pvVec,
           m_vRight.x * pvVec->x + m_vUp.x * pvVec->y + m_vDir.x * pvVec->z,
           m_vRight.y * pvVec->x + m_vUp.y * pvVec->y + m_vDir.y * pvVec->z,
           m_vRight.z * pvVec->x + m_vUp.z * pvVec->y + m_vDir.z * pvVec->z);
  }
  void TurnAxis(D3DVECTOR& rvAxis);  // the same for one axis of a matrix,
                                     // inline in GfxMatrix.cpp
  // the same as Transform and TransformPos, for a copy of the vector
  void TurnVec(CVector* pvVec) const {
    float fZ = m_vDir.z * pvVec->z;
    fZ += m_vRight.z * pvVec->x;
    fZ += m_vUp.z * pvVec->y;
    pvVec->Set(
        (m_vRight.x * pvVec->x + m_vUp.x * pvVec->y) + m_vDir.x * pvVec->z,
        (m_vRight.y * pvVec->x + m_vUp.y * pvVec->y) + m_vDir.y * pvVec->z, fZ);
  }
  void TurnAndMove(CVector* pvVec) const {
    float fZ = m_vUp.z * pvVec->y;
    fZ += m_vDir.z * pvVec->z;
    fZ += m_vRight.z * pvVec->x;
    float fY = m_vDir.y * pvVec->z;
    fY += m_vRight.y * pvVec->x;
    fY += m_vUp.y * pvVec->y;
    float fX = m_vUp.x * pvVec->y;
    fX += m_vRight.x * pvVec->x;
    fX += m_vDir.x * pvVec->z;
    pvVec->x = fX + m_vPos.x;
    pvVec->y = fY + m_vPos.y;
    pvVec->z = fZ + m_vPos.z;
  }
  // and both for a list of vectors
  void TransformAll(CVector* pvVecs, unsigned int uNum) {
    for (unsigned int i = 0u; i < uNum; i++) {
      CVector& rvVec = pvVecs[i];
      float fZ =
          (m_vRight.z * rvVec.x) + (m_vUp.z * rvVec.y) + (m_vDir.z * rvVec.z);
      float fY =
          (m_vRight.y * rvVec.x) + (m_vUp.y * rvVec.y) + (m_vDir.y * rvVec.z);
      rvVec.x =
          (m_vRight.x * rvVec.x) + (m_vUp.x * rvVec.y) + (m_vDir.x * rvVec.z);
      rvVec.y = fY;
      rvVec.z = fZ;
    }
  }
  void TransformBackAll(CVector* pvVecs, unsigned char ucNum) {
    for (unsigned int i = 0u; i < ucNum; i++) {
      CVector& rvVec = pvVecs[i];
      float fZ =
          (m_vDir.x * rvVec.x) + (m_vDir.y * rvVec.y) + (m_vDir.z * rvVec.z);
      float fY =
          (m_vUp.x * rvVec.x) + (m_vUp.y * rvVec.y) + (m_vUp.z * rvVec.z);
      rvVec.x = (m_vRight.x * rvVec.x) + (m_vRight.y * rvVec.y) +
                (m_vRight.z * rvVec.z);
      rvVec.y = fY;
      rvVec.z = fZ;
    }
  }
  // the same as Transform, written another way
  void Rotate(CVector* pvVec) const {
    float fZ =
        (m_vDir.z * pvVec->z) + (m_vUp.z * pvVec->y) + (m_vRight.z * pvVec->x);
    float fY =
        (m_vDir.y * pvVec->z) + (m_vRight.y * pvVec->x) + (pvVec->y * m_vUp.y);
    pvVec->x =
        (m_vRight.x * pvVec->x) + (pvVec->z * m_vDir.x) + (pvVec->y * m_vUp.x);
    pvVec->y = fY;
    pvVec->z = fZ;
  }
  void RotateAll(CVector* pvVecs, unsigned int uNum) const {
    for (unsigned int i = 0u; i < uNum; i++) Rotate(&pvVecs[i]);
  }
  void GetPos(D3DVECTOR* pvPos) const;  // 0x4FA3D0
  void SetRightUpDir(const D3DVECTOR& rvRight, const D3DVECTOR& rvUp,
                     const D3DVECTOR& rvDir) {
#if AOA_VERSION >= AOA_2_9_2
    m_vRight = rvRight;
    m_vUp = rvUp;
    m_vDir = rvDir;
#else
    m_vRight.x = rvRight.x;
    m_vRight.y = rvRight.y;
    m_vRight.z = rvRight.z;
    m_vUp.x = rvUp.x;
    m_vUp.y = rvUp.y;
    m_vUp.z = rvUp.z;
    m_vDir.x = rvDir.x;
    m_vDir.y = rvDir.y;
    m_vDir.z = rvDir.z;
#endif
  }

  D3DVECTOR m_vRight;  // +0x00
  float m_fUnusedRightW;
  D3DVECTOR m_vUp;  // +0x10
  float m_fUnusedUpW;
  D3DVECTOR m_vDir;  // +0x20
  float m_fUnusedDirW;
  D3DVECTOR m_vPos;  // +0x30
};

inline void CFrame::TransformBack(D3DVECTOR* pvVec, bool bMove) {
  float fZ =
      (m_vDir.x * pvVec->x) + (m_vDir.y * pvVec->y) + (m_vDir.z * pvVec->z);
  float fY = (m_vUp.x * pvVec->x) + (m_vUp.y * pvVec->y) + (m_vUp.z * pvVec->z);
  pvVec->x = (m_vRight.x * pvVec->x) + (m_vRight.y * pvVec->y) +
             (m_vRight.z * pvVec->z);
  pvVec->y = fY;
  pvVec->z = fZ;
  if (bMove) {
    pvVec->x += m_vPos.x;
    pvVec->y += m_vPos.y;
    pvVec->z += m_vPos.z;
  }
}

inline void CFrame::GetPos(D3DVECTOR* pvPos) const {
  pvPos->x = m_vPos.x;
  pvPos->y = m_vPos.y;
  pvPos->z = m_vPos.z;
}

inline void CFrame::TurnAxis(D3DVECTOR& rvAxis) {
  float fZ =
      (m_vDir.z * rvAxis.z) + (rvAxis.x * m_vRight.z) + (rvAxis.y * m_vUp.z);
  float fY =
      (m_vDir.y * rvAxis.z) + (rvAxis.x * m_vRight.y) + (rvAxis.y * m_vUp.y);
  rvAxis.x =
      (m_vDir.x * rvAxis.z) + (rvAxis.x * m_vRight.x) + (rvAxis.y * m_vUp.x);
  rvAxis.y = fY;
  rvAxis.z = fZ;
}

// Angles are looked up in sine and cosine tables, 9000 steps to pi.
#define MATRIX_PI 3.14159265f
#define MATRIX_ANGLES 18000

// A frame as a 4x4 transform, and the operations on it.
class CMatrix : public CFrame {
 public:
  CMatrix(bool bIdentity = true);  // 0x50AF10
  void SetIdentity();              // 0x50AF50
#if AOA_VERSION >= AOA_2_9_2
  void SetZero();  // 2.9.2: 0x5450B0
#endif
  void InitTables();  // 0x50AF70
  // multiplies the matrix at pcMatrix by this one
  void Apply(CMatrix* pcMatrix);                               // 0x50B070
  void SetQuaternion(float fW, float fX, float fY, float fZ);  // 0x50B100
  // turn about the frame's own axes, in radians
  void RotateRight(float fAngle);  // 0x50B200
  void RotateUp(float fAngle);     // 0x50B410
  void RotateDir(float fAngle);    // 0x50B5E0
#if AOA_VERSION >= AOA_2_8_2
  void RotateAbout(const D3DVECTOR& rvAxis, float fAngle);  // 2.9.2: 0x5458C0
#endif
  // the axes, and the position unless pvPos is NULL
  void SetAxes(const D3DVECTOR& rvDir, const D3DVECTOR& rvRight,
               const D3DVECTOR& rvUp, const D3DVECTOR* pvPos)  // 0x41DF90
  {
#if AOA_VERSION >= AOA_2_9_2
    m_vRight = rvRight;
    m_vUp = rvUp;
    m_vDir = rvDir;
#else
    m_vRight.x = rvRight.x;
    m_vRight.y = rvRight.y;
    m_vRight.z = rvRight.z;
    m_vUp.x = rvUp.x;
    m_vUp.y = rvUp.y;
    m_vUp.z = rvUp.z;
    m_vDir.x = rvDir.x;
    m_vDir.y = rvDir.y;
    m_vDir.z = rvDir.z;
#endif
    if (pvPos) {
      m_vPos.x = pvPos->x;
      m_vPos.y = pvPos->y;
      m_vPos.z = pvPos->z;
    }
  }
  void SetPos(const D3DVECTOR* pvPos)  // 0x450CA0
  {
    m_vPos.x = pvPos->x;
    m_vPos.y = pvPos->y;
    m_vPos.z = pvPos->z;
  }
  // turns the axes into pcFrame; Turn is the same expanded inline
  CMatrix& SetFrame(CFrame* pcFrame)  // 0x450CC0
  {
    pcFrame->TurnAxis(m_vRight);
    pcFrame->TurnAxis(m_vUp);
    pcFrame->TurnAxis(m_vDir);
    return *this;
  }
  void Turn(CFrame* pcFrame) {
    pcFrame->Transform(&m_vRight);
    pcFrame->Transform(&m_vUp);
    pcFrame->Transform(&m_vDir);
  }
  void PutPos(const D3DVECTOR& rvPos)  // the same, expanded inline
  {
    m_vPos.x = rvPos.x;
    m_vPos.y = rvPos.y;
    m_vPos.z = rvPos.z;
  }
  void PlaceAt(float fX, float fY, float fZ)  // the same through a vector
  {
    CVector vPos(fX, fY, fZ);
    m_vPos.x = vPos.x;
    m_vPos.y = vPos.y;
    m_vPos.z = vPos.z;
  }
  void PutPos(float fX, float fY, float fZ) {
    m_vPos.x = fX;
    m_vPos.y = fY;
    m_vPos.z = fZ;
  }

  float m_fUnusedPosW;  // +0x3C

  static float s_afSin[MATRIX_ANGLES];  // 0x5E4524
  static float s_afCos[MATRIX_ANGLES];  // 0x5F5E64
  static bool s_bTables;                // 0x6077A4 the tables are filled in
};

// How near and how far something can be from a point.
struct SDistRange {
  void Set(float fMin, float fMax) {
    m_fMin = fMin;
    m_fMax = fMax;
  }

  float m_fMin;
  float m_fMax;
};

// The frame a model carries. It can spin about its axes, speeding up or
// slowing down about the first, and orbit a point (0x84 bytes).
// VTABLE: AOA_2_8_0 0x59EDC0
class CModelFrame : public CMatrix {
 public:
  CModelFrame();                     // 0x50AC70
  virtual void Update(DWORD dwNow);  // 0x50AD30, slot 0
  CMatrix* GetMatrix() { return (CMatrix*)this; }
  void CopyAxes(const CFrame& rcFrame);  // 0x50ACC0
  // the frame and how it moves; the speeding up is not copied
  CModelFrame& operator=(const CModelFrame& rcOther) {
    *(CMatrix*)this = rcOther;
    m_vCenter = rcOther.m_vCenter;
    m_vSpeed.x = rcOther.m_vSpeed.x;
    m_vSpeed.y = rcOther.m_vSpeed.y;
    m_vSpeed.z = rcOther.m_vSpeed.z;
    m_fDistSpeed = rcOther.m_fDistSpeed;
    m_sRange = rcOther.m_sRange;
    m_dwTime = rcOther.m_dwTime;
    m_bOrbit = rcOther.m_bOrbit;
    m_fDist = rcOther.m_fDist;
    return *this;
  }
  // turn about the right axis at fSpeed; with bAccel the speed changes by
  // fAccel per second until the frame has turned by fTarget
  void SetSpin(float fSpeed, float fAccel, bool bAccel,
               float fTarget);  // 0x50AD00

  CVector m_vCenter;    // +0x44 point to orbit
  CVector m_vSpeed;     // +0x50 radians a second about each axis
  float m_fAccel;       // +0x5C
  float m_fTarget;      // +0x60
  float m_fTurned;      // +0x64
  bool m_bAccel;        // +0x68
  float m_fDistSpeed;   // +0x6C
  SDistRange m_sRange;  // +0x70
  DWORD m_dwTime;       // +0x78 of the last Update
  bool m_bOrbit;        // +0x7C
  float m_fDist;        // +0x80 from m_vCenter
};

#endif
