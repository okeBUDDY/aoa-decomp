// Matrices (0x50AF10-0x50B7AF; the original's file name is unknown).

// the headers below need these first
#include <math.h>
#include "Dx7Api.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "GfxMatrix.hpp"

#define MATRIX_SIZE 4

// GLOBAL: AOA_2_8_0 0x5DC290
static float s_aafIdentity[MATRIX_SIZE][MATRIX_SIZE] = {
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
};

#if AOA_VERSION < AOA_2_9_2
// GLOBAL: AOA_2_8_0 0x5E4524
float CMatrix::s_afSin[MATRIX_ANGLES] = {0.0f};
#endif
// GLOBAL: AOA_2_8_0 0x5F5E64
float CMatrix::s_afCos[MATRIX_ANGLES] = {0.0f};
#if AOA_VERSION >= AOA_2_9_2
// GLOBAL: AOA_2_9_2 0x5FACAC
float CMatrix::s_afSin[MATRIX_ANGLES] = {0.0f};
#endif
// GLOBAL: AOA_2_8_0 0x6077A4
bool CMatrix::s_bTables = false;

// FUNCTION: AOA_2_8_0 0x50AF10
// ??0CMatrix@@QAE@_N@Z
CMatrix::CMatrix(bool bIdentity) {
#if AOA_VERSION >= AOA_2_9_2
  if (bIdentity) SetIdentity();
#else
  if (bIdentity) memcpy(this, s_aafIdentity, sizeof(s_aafIdentity));
#endif
  if (!s_bTables) InitTables();
}

// FUNCTION: AOA_2_8_0 0x50AF50
// ?SetIdentity@CMatrix@@QAEXXZ
void CMatrix::SetIdentity() {
  memcpy(this, s_aafIdentity, sizeof(s_aafIdentity));
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5450B0
// ?SetZero@CMatrix@@QAEXXZ
void CMatrix::SetZero() { memset(this, 0, sizeof(s_aafIdentity)); }
#endif

// FUNCTION: AOA_2_8_0 0x50AF70
// ?InitTables@CMatrix@@QAEXXZ
void CMatrix::InitTables() {
  for (unsigned int i = 0u; i < MATRIX_ANGLES; i++) {
    float fAngle = i * MATRIX_PI;
    fAngle /= MATRIX_ANGLES / 2.0f;
    float fSin, fCos;
    if (fAngle <= MATRIX_PI) {
      if (fAngle <= MATRIX_PI / 2) {
        fSin = (float)cos(MATRIX_PI / 2 - fAngle);
        fCos = (float)cos(fAngle);
      } else {
        fAngle = MATRIX_PI - fAngle;
        fSin = (float)cos(MATRIX_PI / 2 - fAngle);
        fCos = -(float)cos(fAngle);
      }
    } else if (fAngle <= MATRIX_PI * 1.5f) {
      fAngle -= MATRIX_PI;
      fSin = -(float)cos(MATRIX_PI / 2 - fAngle);
      fCos = -(float)cos(fAngle);
    } else {
      fAngle = MATRIX_PI * 2 - fAngle;
      fSin = -(float)cos(MATRIX_PI / 2 - fAngle);
      fCos = (float)cos(fAngle);
    }
    s_afSin[i] = fSin;
    s_afCos[i] = fCos;
  }
  s_bTables = true;
}

// FUNCTION: AOA_2_8_0 0x50B070
// ?Apply@CMatrix@@QAEXPAV1@@Z
void CMatrix::Apply(CMatrix* pcMatrix) {
  float aafSrc[MATRIX_SIZE][MATRIX_SIZE];
  const float (*pafThis)[MATRIX_SIZE] =
      (const float (*)[MATRIX_SIZE]) & m_vRight;
  float (*pafDst)[MATRIX_SIZE] = (float (*)[MATRIX_SIZE]) & pcMatrix->m_vRight;
  memcpy(aafSrc, pcMatrix, sizeof(aafSrc));
#if AOA_VERSION >= AOA_2_9_2
  pcMatrix->SetZero();
#else
  memset(pcMatrix, 0, sizeof(aafSrc));
#endif
  for (int i = 0; i < MATRIX_SIZE; i++)
    for (int j = 0; j < MATRIX_SIZE; j++)
      for (int k = 0; k < MATRIX_SIZE; k++)
        pafDst[i][j] += aafSrc[i][k] * pafThis[k][j];
}

// FUNCTION: AOA_2_8_0 0x50B100
// ?SetQuaternion@CMatrix@@QAEXMMMM@Z
void CMatrix::SetQuaternion(float fW, float fX, float fY, float fZ) {
  float fX2 = fX + fX;
  float fY2 = fY + fY;
  float fZ2 = fZ + fZ;
  float fXX = fX2 * fX;
  float fXY = fY2 * fX;
  float fXZ = fZ2 * fX;
  float fYY = fY2 * fY;
  float fYZ = fZ2 * fY;
  float fZZ = fZ2 * fZ;
  float fWX = fX2 * fW;
  float fWY = fY2 * fW;
  float fWZ = fZ2 * fW;
  m_vRight.x = 1.0f - (fYY + fZZ);
  m_vUp.x = fXY - fWZ;
  m_vDir.x = fXZ + fWY;
  m_vPos.x = 0.0f;
  m_vRight.y = fXY + fWZ;
  m_vUp.y = 1.0f - (fXX + fZZ);
  m_vDir.y = fYZ - fWX;
  m_vPos.y = 0.0f;
  m_vRight.z = fXZ - fWY;
  m_vUp.z = fYZ + fWX;
  m_vDir.z = 1.0f - (fXX + fYY);
  m_vPos.z = 0.0f;
  m_fUnusedRightW = 0.0f;
  m_fUnusedUpW = 0.0f;
  m_fUnusedDirW = 0.0f;
  m_fUnusedPosW = 1.0f;
}

// the table entry for an angle, whatever its sign
static inline int AngleIndex(float fAngle) {
  float fIndex = ABS(fAngle);
  fIndex *= MATRIX_ANGLES / 2.0f;
  fIndex /= MATRIX_PI;
  return (int)fIndex % MATRIX_ANGLES;
}

// FUNCTION: AOA_2_8_0 0x50B200
// ?RotateRight@CMatrix@@QAEXM@Z
void CMatrix::RotateRight(float fAngle) {
  CVector vNew;
  int iAngle = AngleIndex(fAngle);
  CVector& rvRight = (CVector&)m_vRight;
  CVector& rvDir = (CVector&)m_vDir;
  if (fAngle >= 0.0f)
    vNew = rvDir * s_afSin[iAngle] + ((CVector&)m_vUp) * s_afCos[iAngle];
  else
    vNew = rvDir * -s_afSin[iAngle] + ((CVector&)m_vUp) * s_afCos[iAngle];
  vNew.Normalize();
  m_vUp = vNew;
  rvDir.Cross(rvRight, vNew);
}

// FUNCTION: AOA_2_8_0 0x43E660
// ?Set@CVector@@QAEXMMM@Z
// FUNCTION: AOA_2_8_0 0x50B3D0
// ?Cross@CVector@@QAEXABU_D3DVECTOR@@0@Z

// FUNCTION: AOA_2_8_0 0x50B410
// ?RotateUp@CMatrix@@QAEXM@Z
void CMatrix::RotateUp(float fAngle) {
  CVector vNew;
  int iAngle = AngleIndex(fAngle);
  CVector& rvRight = (CVector&)m_vRight;
  CVector& rvUp = (CVector&)m_vUp;
  if (fAngle >= 0.0f)
    vNew = rvRight * s_afSin[iAngle] + ((CVector&)m_vDir) * s_afCos[iAngle];
  else
    vNew = rvRight * -s_afSin[iAngle] + ((CVector&)m_vDir) * s_afCos[iAngle];
  vNew.Normalize();
  m_vDir = vNew;
  rvRight.Cross(rvUp, vNew);
}

// FUNCTION: AOA_2_8_0 0x50B5E0
// ?RotateDir@CMatrix@@QAEXM@Z
void CMatrix::RotateDir(float fAngle) {
  CVector vNew;
  int iAngle = AngleIndex(fAngle);
  CVector& rvRight = (CVector&)m_vRight;
  CVector& rvDir = (CVector&)m_vDir;
  if (fAngle >= 0.0f)
    vNew = rvRight * s_afSin[iAngle] + ((CVector&)m_vUp) * s_afCos[iAngle];
  else
    vNew = rvRight * -s_afSin[iAngle] + ((CVector&)m_vUp) * s_afCos[iAngle];
  vNew.Normalize();
  m_vUp = vNew;
  rvRight.Cross(vNew, rvDir);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5458C0
// ?RotateAbout@CMatrix@@QAEXABU_D3DVECTOR@@M@Z
// turns the axes about any axis of length 1, by an angle in radians
void CMatrix::RotateAbout(const D3DVECTOR& rvAxis, float fAngle) {
  float fCos = (float)cos(fAngle);
  float fSin = (float)sin(fAngle);
  D3DVECTOR& rvRight = m_vRight;
  D3DVECTOR& rvUp = m_vUp;
  D3DVECTOR& rvDir = m_vDir;
  D3DVECTOR vRight = rvRight;
  D3DVECTOR vUp = rvUp;
  D3DVECTOR vDir = rvDir;
  float fXX = ((1.0f - fCos) * rvAxis.x * rvAxis.x) + fCos;
  float fXY = (1.0f - fCos) * rvAxis.x * rvAxis.y - rvAxis.z * fSin;
  float fXZ = (1.0f - fCos) * rvAxis.x * rvAxis.z + rvAxis.y * fSin;
  float fYX = (1.0f - fCos) * rvAxis.x * rvAxis.y + rvAxis.z * fSin;
  float fYY = ((1.0f - fCos) * rvAxis.y * rvAxis.y) + fCos;
  float fYZ = (1.0f - fCos) * rvAxis.y * rvAxis.z - rvAxis.x * fSin;
  float fZX = (1.0f - fCos) * rvAxis.x * rvAxis.z - rvAxis.y * fSin;
  float fZY = (1.0f - fCos) * rvAxis.y * rvAxis.z + rvAxis.x * fSin;
  float fZZ = ((1.0f - fCos) * rvAxis.z * rvAxis.z) + fCos;
  rvRight.x = vRight.x * fXX + vRight.y * fXY + (vRight.z * fXZ);
  rvRight.y = vRight.x * fYX + vRight.y * fYY + (vRight.z * fYZ);
  rvRight.z = vRight.x * fZX + vRight.y * fZY + (vRight.z * fZZ);
  rvUp.x = vUp.x * fXX + vUp.y * fXY + (vUp.z * fXZ);
  rvUp.y = vUp.x * fYX + vUp.y * fYY + (vUp.z * fYZ);
  rvUp.z = vUp.x * fZX + vUp.y * fZY + (vUp.z * fZZ);
  rvDir.x = vDir.x * fXX + vDir.y * fXY + (vDir.z * fXZ);
  rvDir.y = vDir.x * fYX + vDir.y * fYY + (vDir.z * fYZ);
  rvDir.z = vDir.x * fZX + vDir.y * fZY + (vDir.z * fZZ);
}
#endif
