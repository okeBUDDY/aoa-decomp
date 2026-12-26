// Matrices (0x50af10-0x50b7af; the original's file name is unknown).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../DirectXCode/Dx7Api.hpp"
#include "GfxMatrix.hpp"

static const float s_aafIdentity[4][4] =
{
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
};

float CMatrix::s_afSin[MATRIX_ANGLES];
float CMatrix::s_afCos[MATRIX_ANGLES];
bool  CMatrix::s_bTables;

// FUNCTION: 0x50af10 ??0CMatrix@@QAE@_N@Z
CMatrix::CMatrix(bool bIdentity)
{
    if (bIdentity)
        memcpy(this, s_aafIdentity, sizeof(s_aafIdentity));
    if (!s_bTables)
        InitTables();
}

// FUNCTION: 0x50af50 ?SetIdentity@CMatrix@@QAEXXZ
void CMatrix::SetIdentity()
{
    memcpy(this, s_aafIdentity, sizeof(s_aafIdentity));
}

// FUNCTION: 0x50af70 ?InitTables@CMatrix@@QAEXXZ
void CMatrix::InitTables()
{
    for (unsigned int i = 0; i < MATRIX_ANGLES; i++)
    {
        float fAngle = i * MATRIX_PI;
        fAngle /= 9000.0f;
        float fSin, fCos;
        if (fAngle <= MATRIX_PI)
        {
            if (fAngle <= MATRIX_PI / 2)
            {
                fSin = (float)cos(MATRIX_PI / 2 - fAngle);
                fCos = (float)cos(fAngle);
            }
            else
            {
                fAngle = MATRIX_PI - fAngle;
                fSin = (float)cos(MATRIX_PI / 2 - fAngle);
                fCos = -(float)cos(fAngle);
            }
        }
        else if (fAngle <= MATRIX_PI * 1.5f)
        {
            fAngle -= MATRIX_PI;
            fSin = -(float)cos(MATRIX_PI / 2 - fAngle);
            fCos = -(float)cos(fAngle);
        }
        else
        {
            fAngle = MATRIX_PI * 2 - fAngle;
            fSin = -(float)cos(MATRIX_PI / 2 - fAngle);
            fCos = (float)cos(fAngle);
        }
        s_afSin[i] = fSin;
        s_afCos[i] = fCos;
    }
    s_bTables = true;
}

// FUNCTION: 0x50b070 ?Apply@CMatrix@@QAEXPAV1@@Z
void CMatrix::Apply(CMatrix* pcMatrix)
{
    float aafSrc[4][4];
    const float (*pafThis)[4] = (const float (*)[4])&m_vRight;
    float (*pafDst)[4] = (float (*)[4])&pcMatrix->m_vRight;
    memcpy(aafSrc, pcMatrix, sizeof(aafSrc));
    memset(pcMatrix, 0, sizeof(aafSrc));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                pafDst[i][j] += aafSrc[i][k] * pafThis[k][j];
}

// FUNCTION: 0x50b100 ?SetQuaternion@CMatrix@@QAEXMMMM@Z
void CMatrix::SetQuaternion(float fW, float fX, float fY, float fZ)
{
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
    m_fPad0c = 0.0f;
    m_fPad1c = 0.0f;
    m_fPad2c = 0.0f;
    m_fPad3c = 1.0f;
}

// the table entry for an angle, whatever its sign
static inline int AngleIndex(float fAngle)
{
    float fIndex = fAngle > 0.0f ? fAngle : -fAngle;
    fIndex *= 9000.0f;
    fIndex /= MATRIX_PI;
    return (int)fIndex % MATRIX_ANGLES;
}

// FUNCTION: 0x50b200 ?RotateRight@CMatrix@@QAEXM@Z
void CMatrix::RotateRight(float fAngle)
{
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

// FUNCTION: 0x43e660 ?Set@CVector@@QAEXMMM@Z
// FUNCTION: 0x50b3d0 ?Cross@CVector@@QAEXABU_D3DVECTOR@@0@Z

// FUNCTION: 0x50b410 ?RotateUp@CMatrix@@QAEXM@Z
void CMatrix::RotateUp(float fAngle)
{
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

// FUNCTION: 0x50b5e0 ?RotateDir@CMatrix@@QAEXM@Z
void CMatrix::RotateDir(float fAngle)
{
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

// The next four are inline in the original, with copies in other objects.
// FUNCTION: 0x41df90 ?SetAxes@CMatrix@@QAEXABU_D3DVECTOR@@00PBU2@@Z
void CMatrix::SetAxes(const D3DVECTOR& rvDir, const D3DVECTOR& rvRight, const D3DVECTOR& rvUp, const D3DVECTOR* pvPos)
{
    m_vRight.x = rvRight.x;
    m_vRight.y = rvRight.y;
    m_vRight.z = rvRight.z;
    m_vUp.x = rvUp.x;
    m_vUp.y = rvUp.y;
    m_vUp.z = rvUp.z;
    m_vDir.x = rvDir.x;
    m_vDir.y = rvDir.y;
    m_vDir.z = rvDir.z;
    if (pvPos)
    {
        m_vPos.x = pvPos->x;
        m_vPos.y = pvPos->y;
        m_vPos.z = pvPos->z;
    }
}

// FUNCTION: 0x450ca0 ?SetPos@CMatrix@@QAEXPBU_D3DVECTOR@@@Z
void CMatrix::SetPos(const D3DVECTOR* pvPos)
{
    m_vPos.x = pvPos->x;
    m_vPos.y = pvPos->y;
    m_vPos.z = pvPos->z;
}

inline void CFrame::TurnAxis(D3DVECTOR& rvAxis)
{
    float fZ = (m_vDir.z * rvAxis.z) + (rvAxis.x * m_vRight.z) + (rvAxis.y * m_vUp.z);
    float fY = (m_vDir.y * rvAxis.z) + (rvAxis.x * m_vRight.y) + (rvAxis.y * m_vUp.y);
    rvAxis.x = (m_vDir.x * rvAxis.z) + (rvAxis.x * m_vRight.x) + (rvAxis.y * m_vUp.x);
    rvAxis.y = fY;
    rvAxis.z = fZ;
}

// FUNCTION: 0x450cc0 ?SetFrame@CMatrix@@QAEAAV1@PAVCFrame@@@Z
CMatrix& CMatrix::SetFrame(CFrame* pcFrame)
{
    pcFrame->TurnAxis(m_vRight);
    pcFrame->TurnAxis(m_vUp);
    pcFrame->TurnAxis(m_vDir);
    return *this;
}

// FUNCTION: 0x44d350 ?AddVectors@@YA?AVCVector@@ABV1@0@Z
CVector AddVectors(const CVector& rvA, const CVector& rvB)
{
    return CVector(rvA.x + rvB.x, rvA.y + rvB.y, rvA.z + rvB.z);
}
