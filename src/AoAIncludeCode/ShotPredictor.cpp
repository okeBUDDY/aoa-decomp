// Where to aim to hit a moving ship: the original's
// D:\dv\aoa\src\AoAIncludeCode\ShotPredictor.cpp (0x4c4390-0x4c4910).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../UtilCode/AoAAssert.hpp"
#include "../GfxCode/GfxItemBase.hpp"
#include "ShotPredictor.hpp"

// FUNCTION: 0x4c4390 ??0CShotPredictor@@QAE@XZ
CShotPredictor::CShotPredictor()
{
    m_fMaxTime = 2.5f;
    m_fCenterX = 0;
    m_fCenterY = 0;
    m_fScale = 0;
}

// FUNCTION: 0x4c43b0 ?SetView@CShotPredictor@@QAEXMMM@Z
void CShotPredictor::SetView(float fWidth, float fHeight, float fScale)
{
    m_fCenterX = fWidth * 0.5f;
    m_fCenterY = fHeight * 0.5f;
    m_fScale = fScale;
}

// The shot leaves the shooter at fSpeed while the target keeps its velocity, so
// the time of the hit solves a quadratic.
// Not matching yet (1,216 bytes against 1,329): the original loads vVel's three
// parts before squaring them, which pushes vTo.z out of the FPU stack.
// Near miss: the exe has more inline calls after the aim point, which keeps CVector::Set a call there.
// FUNCTION: 0x4c43e0 ?Predict@CShotPredictor@@QAEXPAUSShotPrediction@@PAVCGfxItemBase@@1M@Z
void CShotPredictor::Predict(SShotPrediction* psResult, CGfxItemBase* pcSelf, CGfxItemBase* pcTgt, float fSpeed)
{
#line 109 "D:\\dv\\aoa\\src\\AoAIncludeCode\\ShotPredictor.cpp"
    AOA_ASSERT(pcSelf);
    AOA_ASSERT(pcTgt);
    CVector vVel = pcTgt->m_cNode.m_vVelocity;
    vVel -= pcSelf->m_cNode.m_vVelocity;
    const CVector& rvTgt = *(CVector*)pcTgt->GetWorldPos();
    const CVector& rvSelf = *(CVector*)pcSelf->GetWorldPos();
    CVector vTo;
    vTo.x = rvSelf.x - rvTgt.x;
    vTo.y = rvSelf.y - rvTgt.y;
    vTo.z = rvSelf.z - rvTgt.z;
    float fTime;
    float fTime1;
    float fTime2;
    float fVel = vVel.GetLength();
    float fA = fSpeed * fSpeed - fVel * fVel;
    float fB = DotProduct(vTo, vVel) * 2.0f;
    float fC = -SquareMagnitude(vTo);
    float fRoot = fB * fB - fC * fA * 4.0f;
    if (fRoot < 0)
        goto fail;
    fRoot = (float)sqrt(fRoot);
    fTime1 = (fRoot - fB) / (fA * 2.0f);
    fTime2 = (-fB - fRoot) / (fA * 2.0f);
    if (fTime1 >= 0 && fTime2 >= 0)
    {
        if (fTime1 < fTime2)
            fTime = fTime1;
        else
            fTime = fTime2;
    }
    else if (fTime1 >= 0)
        fTime = fTime1;
    else if (fTime2 >= 0)
        fTime = fTime2;
    else
        goto fail;
    if (fTime < 0)
    {
        g_cLog.Printf("ASSERT_WARNING: Predictor Time1(%.2f) Time2 a(%.2f) b(%.2f)", fTime, fTime1, fTime2);
fail:
        psResult->Clear();
        return;
    }

    vTo.Set(vVel.x * fTime, vVel.y * fTime, vVel.z * fTime);
    CVector vAim(vTo.x + rvTgt.x, vTo.y + rvTgt.y, vTo.z + rvTgt.z);
    vTo.x = vAim.x - rvSelf.x;
    vTo.y = vAim.y - rvSelf.y;
    vTo.z = vAim.z - rvSelf.z;
    psResult->m_vPos = vAim;
    psResult->m_vDir = vTo;
    psResult->m_vDir /= psResult->m_vDir.GetLength();
    psResult->m_iResult = SShotPrediction::SHOT_FAR;
    psResult->m_fTime = fTime;
    if (fTime <= m_fMaxTime)
        psResult->m_iResult = SShotPrediction::SHOT_INRANGE;
    else if (m_fMaxTime + 2.0f > fTime)
        psResult->m_iResult = SShotPrediction::SHOT_NEAR;

    if (m_fScale != 0)
    {
        CFrame* pcFrame = pcSelf->m_cNode.GetMatrix();
        if (SquareMagnitude(vVel) != 0)
        {
            vVel = *(CVector*)&pcFrame->m_vDir;
            vVel *= vTo.GetLength() * (1.0f / 13.0f);
            vTo += vVel;
            vTo /= vTo.GetLength();
        }
        pcFrame->TransformBack(&vTo);
        if (vTo.z <= 0)
        {
            psResult->Clear();
            return;
        }
        float fScale = m_fScale / vTo.z;
        psResult->m_vScreen.x = vTo.x * fScale + m_fCenterX - 0.5f;
        psResult->m_vScreen.y = -(vTo.y * fScale) + m_fCenterY - 0.5f;
        psResult->m_vScreen.z = m_fScale;
    }
}
