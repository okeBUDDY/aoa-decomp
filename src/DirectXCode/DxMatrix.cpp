// Direct3D matrix helpers, after the examples in the DirectX 7 documentation
// (0x518260-0x518750).
#include <math.h>
#include "Dx3DSurface.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#define MATRIX_SIZE 4

// GLOBAL: AOA_2_8_0 0x59F0B8
extern const float g_fPi = 3.14159265358979323846f;

#if AOA_VERSION >= AOA_2_9_2
D3DMATRIX RotateZMatrix(const float fAngle);

// FUNCTION: AOA_2_9_2 0x569770
// ?MakeZero@@YA?AU_D3DMATRIX@@XZ
D3DMATRIX MakeZero() {
  D3DMATRIX sRet;
  memset(&sRet, 0, sizeof(sRet));
  return sRet;
}
#else
// a matrix with nothing but zeros
static inline D3DMATRIX MakeZero() {
  D3DMATRIX sRet;
  for (int i = 0; i < MATRIX_SIZE; i++)
    for (int j = 0; j < MATRIX_SIZE; j++) sRet(i, j) = 0.0f;
  return sRet;
}
#endif

// FUNCTION: AOA_2_8_0 0x518260
// ?IdentityMatrix@@YA?AU_D3DMATRIX@@XZ
D3DMATRIX IdentityMatrix() {
  D3DMATRIX sRet;
  for (int i = 0; i < MATRIX_SIZE; i++) {
    for (int j = 0; j < MATRIX_SIZE; j++) sRet(i, j) = 0.0f;
    sRet(i, i) = 1.0f;
  }
  return sRet;
}

// a dot product, summed up in the order x, z, y (2.9.2: z, y, x)
static inline float AxisDot(const D3DVECTOR& rvA, const D3DVECTOR& rvB) {
#if AOA_VERSION >= AOA_2_9_2
  float fSum = rvA.z * rvB.z;
  fSum += rvA.y * rvB.y;
  fSum += rvA.x * rvB.x;
  return fSum;
#else
  float fSum = rvA.x * rvB.x;
  fSum += rvA.z * rvB.z;
  fSum += rvA.y * rvB.y;
  return fSum;
#endif
}

// FUNCTION: AOA_2_8_0 0x5182B0
// ?ProjectionMatrix@@YA?AU_D3DMATRIX@@MMMM@Z
D3DMATRIX ProjectionMatrix(float fNear, float fFar, float fFovH, float fFovV) {
  float fScaleX = 1.0f / (float)tan(fFovH * 0.5);
  float fScaleY = 1.0f / (float)tan(fFovV * 0.5);
  float fDepthScale = fFar / (fFar - fNear);

  D3DMATRIX sRet = MakeZero();
  sRet(0, 0) = fScaleX;
  sRet(1, 1) = fScaleY;
  sRet(2, 2) = fDepthScale;
  sRet(3, 2) = -fDepthScale * fNear;
  sRet(2, 3) = 1.0f;
  return sRet;
}

#if AOA_VERSION < AOA_2_9_2
// a turn about the z axis
static inline D3DMATRIX RotateZMatrix(const float fAngle) {
  float fCos = (float)cos(fAngle);
  float fSin = (float)sin(fAngle);
  D3DMATRIX sRet = IdentityMatrix();
  sRet(0, 0) = fCos;
  sRet(1, 1) = fCos;
  sRet(0, 1) = -fSin;
  sRet(1, 0) = fSin;
  return sRet;
}
#endif

// FUNCTION: AOA_2_8_0 0x518350
// ?ViewMatrix@@YA?AU_D3DMATRIX@@ABU_D3DVECTOR@@00M@Z
D3DMATRIX ViewMatrix(const D3DVECTOR& rvFrom, const D3DVECTOR& rvDir,
                     const D3DVECTOR& rvRight, const float fRoll) {
  D3DMATRIX sView = IdentityMatrix();
  D3DVECTOR vDir = rvDir;
  D3DVECTOR vRight = rvRight;
  D3DVECTOR vUp = CrossProduct(vDir, vRight);

  sView(0, 0) = vRight.x;
  sView(1, 0) = vRight.y;
  sView(2, 0) = vRight.z;
  sView(0, 1) = vUp.x;
  sView(1, 1) = vUp.y;
  sView(2, 1) = vUp.z;
  sView(0, 2) = vDir.x;
  sView(1, 2) = vDir.y;
  sView(2, 2) = vDir.z;
  sView(3, 0) = -AxisDot(vRight, rvFrom);
  sView(3, 1) = -AxisDot(vUp, rvFrom);
  sView(3, 2) = -AxisDot(vDir, rvFrom);

  if (fRoll != 0.0f) sView = MultiplyMatrix(RotateZMatrix(-fRoll), sView);
  return sView;
}

#if AOA_VERSION >= AOA_2_9_2
// a turn about the z axis
// FUNCTION: AOA_2_9_2 0x569A00
// ?RotateZMatrix@@YA?AU_D3DMATRIX@@M@Z
D3DMATRIX RotateZMatrix(const float fAngle) {
  float fCos = (float)cos(fAngle);
  float fSin = (float)sin(fAngle);
  D3DMATRIX sRet = IdentityMatrix();
  sRet(0, 0) = fCos;
  sRet(1, 1) = fCos;
  sRet(0, 1) = -fSin;
  sRet(1, 0) = fSin;
  return sRet;
}
#endif

// FUNCTION: AOA_2_8_0 0x5185D0
// ?TranslateMatrix@@YA?AU_D3DMATRIX@@MMM@Z
D3DMATRIX TranslateMatrix(const float fX, const float fY, const float fZ) {
  D3DMATRIX sRet = IdentityMatrix();
  sRet(3, 0) = fX;
  sRet(3, 1) = fY;
  sRet(3, 2) = fZ;
  return sRet;
}

// FUNCTION: AOA_2_8_0 0x518640
// ?ScaleMatrix@@YA?AU_D3DMATRIX@@M@Z
D3DMATRIX ScaleMatrix(const float fScale) {
  D3DMATRIX sRet = IdentityMatrix();
  sRet(0, 0) = fScale;
  sRet(1, 1) = fScale;
  sRet(2, 2) = fScale;
  return sRet;
}

// FUNCTION: AOA_2_8_0 0x5186B0
// ?MultiplyMatrix@@YA?AU_D3DMATRIX@@ABU1@0@Z
D3DMATRIX MultiplyMatrix(const D3DMATRIX& rsA, const D3DMATRIX& rsB) {
  D3DMATRIX sRet = MakeZero();
  for (int i = 0; i < MATRIX_SIZE; i++)
    for (int j = 0; j < MATRIX_SIZE; j++)
      for (int k = 0; k < MATRIX_SIZE; k++)
        sRet(i, j) = sRet(i, j) + rsA(k, j) * rsB(i, k);
  return sRet;
}
