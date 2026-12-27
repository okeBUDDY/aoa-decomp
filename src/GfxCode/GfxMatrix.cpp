// Matrices (0x50AF10-0x50B7AF; the original's file name is unknown).
// clang-format off: the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "Dx7Api.hpp"
// clang-format on
#include "GfxMatrix.hpp"

#define MATRIX_SIZE 4

// GLOBAL: AOA_2_8_0 0x5DC290
static float s_aafIdentity[MATRIX_SIZE][MATRIX_SIZE] = {
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 0.0f, 1.0f},
};

// GLOBAL: AOA_2_8_0 0x5E4524
float CMatrix::s_afSin[MATRIX_ANGLES] = {0.0f};
// GLOBAL: AOA_2_8_0 0x5F5E64
float CMatrix::s_afCos[MATRIX_ANGLES] = {0.0f};
// GLOBAL: AOA_2_8_0 0x6077A4
bool CMatrix::s_bTables = false;

// FUNCTION: AOA_2_8_0 0x50AF10
// ??0CMatrix@@QAE@_N@Z
CMatrix::CMatrix(bool bIdentity) {
  if (bIdentity) memcpy(this, s_aafIdentity, sizeof(s_aafIdentity));
  if (!s_bTables) InitTables();
}

// FUNCTION: AOA_2_8_0 0x50AF50
// ?SetIdentity@CMatrix@@QAEXXZ
void CMatrix::SetIdentity() {
  memcpy(this, s_aafIdentity, sizeof(s_aafIdentity));
}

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
  const float (*pafThis)[4] = (const float (*)[4]) & m_vRight;
  float (*pafDst)[MATRIX_SIZE] = (float (*)[MATRIX_SIZE]) & pcMatrix->m_vRight;
  memcpy(aafSrc, pcMatrix, sizeof(aafSrc));
  memset(pcMatrix, 0, sizeof(aafSrc));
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
