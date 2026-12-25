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

static inline void SetScaled(CVector& rvTo, const CVector& rvVec, float fScale)
{
    rvTo.Set(rvVec.x * fScale, rvVec.y * fScale, rvVec.z * fScale);
}

static inline void SetScreenPart(float& rfPart, float fValue)
{
    rfPart = fValue;
}

// Solves the quadratic for the time of the hit: the earlier of the two times
// that are not in the past. False if there is none.
static inline bool SolveTime(float fRoot, float fA, float fB, float& fTime1, float& fTime2, float& fTime)
{
    if (fRoot < 0)
        return false;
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
        return false;
    return true;
}

// The shot leaves the shooter at fSpeed while the target keeps its velocity, so
// the time of the hit solves a quadratic.
// Near miss: the exits of the solving part lie elsewhere, and three sums of
// squares are added in another order (90 of 430 instructions).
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
        fB = DotProduct(vDiff, vVel) * 2.0f;
        float fC = -SquareMagnitude(vDiff);
        fRoot = fB * fB - fC * fA * 4.0f;
    }
    if (!SolveTime(fRoot, fA, fB, fTime1, fTime2, fTime))
    {
        psResult->Clear();
        return;
    }
    if (fTime < 0)
    {
        g_cLog.Printf("ASSERT_WARNING: Predictor Time1(%.2f) Time2 a(%.2f) b(%.2f)", fTime, fTime1, fTime2);
        psResult->Clear();
        return;
    }

    SetScaled(vTo, vVel, fTime);
    CVector vAim = vTo + rvTgt;
    vTo.x = vAim.x - rvSelf.x;
    vTo.y = vAim.y - rvSelf.y;
    vTo.z = vAim.z - rvSelf.z;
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
            vTo /= vTo.GetLen();
        }
        pcFrame->TransformBack(&vTo);
        if (vTo.z <= 0)
        {
            psResult->Clear();
            return;
        }
        float fCenterY = m_fCenterY;
        float fScale = m_fScale / vTo.z;
        SetScreenPart(psResult->m_vScreen.x, vTo.x * fScale + m_fCenterX - 0.5f);
        SetScreenPart(psResult->m_vScreen.y, -(vTo.y * fScale) + fCenterY - 0.5f);
        psResult->m_vScreen.z = m_fScale;
    }
}
