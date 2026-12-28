// A bounding box with its sphere (original:
// D:\dv\aoa\Src\GfxCode\GfxBox.cpp, 0x4F7350-0x4F8A63). The original's names
// here: pcHitPos and the file's.
#ifndef GFXBOX_HPP
#define GFXBOX_HPP

#include <math.h>
#include "GfxVector.hpp"
#include "VarArray.hpp"

#define AXIS_SET_FLAGS 4u

// The corners of GetCorners and CDxBox: two opposite ones, and each of the
// others by the one coordinate in which it differs from one of these.
#define BOX_ALL_HIGH 0u
#define BOX_ALL_LOW 1u
#define BOX_LOW_X 2u
#define BOX_HIGH_X 3u
#define BOX_HIGH_Y 4u
#define BOX_LOW_Y 5u
#define BOX_LOW_Z 6u
#define BOX_HIGH_Z 7u

class CDataStream;

class CGfxBox {
 public:
  CGfxBox() { Reset(); }
  void Reset();                               // 0x4F7350
  CGfxBox& operator=(const CGfxBox& rcOther)  // 0x442490
  {
    m_vMin = rcOther.m_vMin;
    m_vMax = rcOther.m_vMax;
    Normalize();
    return *this;
  }
  void Set(const D3DVECTOR* pvMin, const D3DVECTOR* pvMax);  // 0x4F7380
  // puts the corners in order and works out the centre and the radius
  void Normalize();                               // 0x4F73C0
  void GetCorners(CVarArray<CVector>& rcPoints);  // 0x4F74C0
  // the corners of the two rectangles that cross in the middle
  void GetCrossCorners(CVarArray<CVector>& rcPoints);  // 0x4F75A0
  // grow the box to hold a value or a point
  void AddX(float fX);  // 0x4F7680
  void AddY(float fY);  // 0x4F7770
  void AddZ(float fZ);  // 0x4F7860
  void AddPoint(float fX, float fY, float fZ) {
    AddX(fX);
    AddY(fY);
    AddZ(fZ);
  }
  void AddPoint(const D3DVECTOR* pvPoint);      // 0x4F7950
  void Inflate(float fX, float fY, float fZ);   // 0x4F7B70
  void Scale(float fX, float fY, float fZ);     // 0x4F7C60
  bool Contains(float fX, float fY, float fZ);  // 0x4F7D50
  // whether the line between two points touches the box
  bool CrossesLine(const CVector& rvStart, const CVector& rvEnd);  // 0x4F7DB0
  // how far a ray from rvStart along rvDir goes to the box's ellipsoid, or
  // to its sphere with bSphere; -1 when it misses or fMax is too short
  float HitEllipsoid(CVector* pcHitPos, const CVector& rvStart,
                     const CVector& rvDir, float fMax,
                     bool bSphere);  // 0x4F82C0
  // the same for a sphere as wide as the largest of m_vMax
  float HitSphere(CVector* pcHitPos, const CVector& rvStart,
                  const CVector& rvDir, float fMax);  // 0x4F8730
  void Write(CDataStream& rcStream);                  // 0x4F8840
  void Read(CDataStream& rcStream);                   // 0x4F8950

#if AOA_VERSION >= AOA_2_9_2
  bool IsInside(const CVector& rvPoint) const;
#else
  bool IsInside(const CVector& rvPoint) const {
    return rvPoint.x >= m_vMin.x && rvPoint.x <= m_vMax.x &&
           rvPoint.y >= m_vMin.y && rvPoint.y <= m_vMax.y &&
           rvPoint.z >= m_vMin.z && rvPoint.z <= m_vMax.z;
  }
#endif

  // from the box's sizes, each one longer, to a length of about one
  void DivideBySize(CVector* pvVec) const {
    pvVec->x /= m_vMax.x - m_vMin.x + 1.0f;
    pvVec->y /= m_vMax.y - m_vMin.y + 1.0f;
    pvVec->z /= m_vMax.z - m_vMin.z + 1.0f;
  }
  float GetRadius() const { return m_fRadius; }
  const CVector& GetCenter() const { return m_vCenter; }
  const CVector& GetMin() const { return m_vMin; }
  const CVector& GetMax() const { return m_vMax; }
#if AOA_VERSION >= AOA_2_9_2
  float UpdateCenter();  // 2.9.2: 0x544380, returns the radius
#else
  void UpdateCenter() {
    m_vCenter = m_vMax - m_vMin;
    m_vCenter *= 0.5f;
    m_vCenter += m_vMin;
    m_fRadius = m_vMin.GetDistance(m_vCenter);
  }
#endif

  CVector m_vMin;  // +0x00
  CVector m_vMax;  // +0x0C
  union            // +0x18
  {
    bool m_abSet[AXIS_SET_FLAGS];  // x, y and z have a value; the fourth is
                                   // unused
    DWORD m_dwSet;
  };
  float m_fRadius;    // +0x1C
  CVector m_vCenter;  // +0x20
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CGfxBoxSizeCheck[sizeof(CGfxBox) == 0x2Cu ? 1 : -1];
#endif

#endif
