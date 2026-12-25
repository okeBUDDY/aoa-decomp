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
// NEAR MISS: 27 instructions; vVel and vTo have each other's place on the stack (in the exe vTo
// and the temporary of the first product are one variable), and the squares of vDiff another order.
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
    float fTime;
    float fTime1;
    float fTime2;
    float fA;
    float fB;
    float fRoot;
    {
        CVector vDiff(rvSelf.x - rvTgt.x, rvSelf.y - rvTgt.y, rvSelf.z - rvTgt.z);
        float fVel = vVel.GetLenRoot();
        fA = fSpeed * fSpeed - fVel * fVel;
        fB = DotProduct(vVel, vDiff) * 2.0f;
        float fC = -SquareMagnitude(vDiff);
        fRoot = fB * fB - fC * fA * 4.0f;
    }
    if (fRoot < 0)
    {
        psResult->SetMiss();
        return;
    }
    fRoot = (float)sqrt(fRoot);
    fTime1 = (fRoot - fB) / (fA * 2.0f);
    fTime2 = (-fB - fRoot) / (fA * 2.0f);
    if (fTime1 < 0 && fTime2 < 0)
    {
        psResult->SetMiss();
        return;
    }
    if (fTime1 >= 0 && fTime2 >= 0)
    {
        if (fTime1 < fTime2)
            fTime = fTime1;
        else
            fTime = fTime2;
    }
    else if (fTime2 < 0)
        fTime = fTime1;
    else
        fTime = fTime2;
    if (fTime < 0)
    {
        g_cLog.Printf("ASSERT_WARNING: Predictor Time1(%.2f) Time2 a(%.2f) b(%.2f)", fTime, fTime1, fTime2);
        psResult->SetMiss();
        return;
    }

    CVector vAim = vVel * fTime + rvTgt;
    CVector vTo(vAim.x - rvSelf.x, vAim.y - rvSelf.y, vAim.z - rvSelf.z);
    psResult->SetPos(vAim);
    psResult->SetDir(vTo);
    psResult->m_vDir /= psResult->m_vDir.GetLength();
    psResult->SetResult(SShotPrediction::SHOT_FAR);
    psResult->m_fTime = fTime;
    if (fTime <= m_fMaxTime)
        psResult->SetResult(SShotPrediction::SHOT_INRANGE);
    else if (m_fMaxTime + 2.0f > fTime)
        psResult->SetResult(SShotPrediction::SHOT_NEAR);

    if (m_fScale != 0)
    {
        CFrame* pcFrame = pcSelf->m_cNode.GetMatrix();
        if (SquareMagnitude(vVel) != 0)
        {
            vVel.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
            float fLen = vTo.GetLen();
            fLen *= (1.0f / 13.0f);
            vVel *= fLen;
            vTo += vVel;
            vTo.NormalizeLen();
        }
        pcFrame->TransformBack(&vTo);
        if (vTo.z <= 0)
        {
            psResult->SetMiss();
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
