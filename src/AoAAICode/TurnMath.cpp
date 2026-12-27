// The arithmetic of turning towards a direction (0x4e0e80-0x4e1518; the
// original file name is unknown, directory ..\..\Src\AoAAICode).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAGame.h"
#include "GfxItemBase.hpp"
#include "AutoPilot.hpp"

extern CAOAWorld* g_pcWorld;               // 0x5e34f4

// what a ship's turn rates are multiplied by to give radians, about
#define TURN_UNITS      5.6868f
#define MIN_TURN_ANGLE  0.001745f       // a tenth of a degree
#define TURN_TICK       (1.0f / 30.0f)

inline float Abs(float f)
{
    return f > 0.0f ? f : -f;
}

// FUNCTION: AOA_2_8_0 0x4e0e80
// ?GetTurnRate@CTurnMath@@QAEMPBU_D3DVECTOR@@00MMM@Z
float CTurnMath::GetTurnRate(const D3DVECTOR* pvDir, const D3DVECTOR* pvAhead, const D3DVECTOR* pvSide,
                             float fRate, float fAccel, float fMaxRate)
{
    float fAhead = ((const CVector*)pvDir)->Dot(*(const CVector*)pvAhead);
    float fSide = ((const CVector*)pvDir)->Dot(*(const CVector*)pvSide);
    float fAngle;
    if (fAhead != 0.0f)
        fAngle = (float)atan(Abs(fSide / fAhead)) * 57.29578f;
    else
        fAngle = 90.0f;
    if (fAhead < 0.0f)
        fAngle = 180.0f - fAngle;
    float fStop = Abs(fRate / fAccel);
    float fTime;
    if (fRate != 0.0f)
        fTime = Abs(fAngle / fRate);
    else
        fTime = fStop + 1.0f;
    float fResult = fMaxRate;
    if (Abs(fStop - fTime) < TURN_TICK)
        fResult = fRate;
    else if (Abs(fAngle) < 5.0f)
        fResult = Abs(fAngle) * fMaxRate / 10.0f;
    else if (fStop >= fTime)
        fResult = 0.0f;
    if (fAngle < 0.1f)
        fResult = 0.0f;
    if (fSide < 0.0f)
        fResult = -fResult;
    return fResult;
}

// FUNCTION: AOA_2_8_0 0x4e1030
// ?TurnShip@CTurnMath@@QAEXPAVCGameShip@@PBU_D3DVECTOR@@@Z
void CTurnMath::TurnShip(CGameShip* pcShip, const D3DVECTOR* pvDir)
{
    if (!pcShip)
        return;
    pcShip->m_sState.SetTurnRateX(GetTurnRate(pvDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vRight,
        pcShip->m_sState.m_vTurnNow.x / TURN_UNITS, pcShip->m_sState.m_usTurnAccelX / TURN_UNITS,
        pcShip->m_sState.m_usTurnRateX / TURN_UNITS));
    pcShip->m_sState.SetTurnRateY(GetTurnRate(pvDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vUp,
        pcShip->m_sState.m_vTurnNow.y / TURN_UNITS, pcShip->m_sState.m_usTurnAccelY / TURN_UNITS,
        pcShip->m_sState.m_usTurnRateY / TURN_UNITS));
    CGfxKtx* pcNode = &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode;
    m_fAngle = (float)acos(((const CVector*)pvDir)->Dot(*(const CVector*)&pcNode->GetMatrix()->m_vDir));
}

inline float GetTurretScale()
{
    return g_pcWorld->m_fTurretOcv;
}

// FUNCTION: AOA_2_8_0 0x4e11a0
// ?TurnFrame@CTurnMath@@QAEXPAVCGfxObj@@ABVCVector@@PBU_D3DVECTOR@@V3@@Z
void CTurnMath::TurnFrame(CGfxObj* pcGfx, const CVector& rvMaxRates, const D3DVECTOR* pvDir,
                          CVector vVelocity)
{
    if (!pcGfx)
        return;
    CModelFrame& rcFrame = ((CGfxItemBase*)pcGfx)->m_cNode.m_cFrame;
    float fLen = vVelocity.GetLenRoot();
    if (fLen > 0.0f)
        vVelocity.DivideBy(fLen);
    CVector vDir = *(const CVector*)pvDir;
    CVector vCross;

    // about the up axis
    vCross.x = rcFrame.m_vUp.y * vDir.z - rcFrame.m_vUp.z * vDir.y;
    vCross.y = rcFrame.m_vUp.z * vDir.x - rcFrame.m_vUp.x * vDir.z;
    vCross.z = rcFrame.m_vUp.x * vDir.y - rcFrame.m_vUp.y * vDir.x;
    fLen = vCross.GetLenRoot();
    vCross.DivideBy(fLen);
    float fSide = vDir.Dot(*(CVector*)&rcFrame.m_vRight);
    float fAhead = vDir.Dot(*(CVector*)&rcFrame.m_vDir);
    float fAngle = (float)acos(((CVector*)&rcFrame.m_vRight)->Dot(vCross));
    m_fAngle = (float)acos(fAhead);
    float fRate = rvMaxRates.y;
    float fSpeed = rcFrame.m_vSpeed.y;
    float fTime = 0.0f;
    if (fAngle >= MIN_TURN_ANGLE)
    {
        if (fSpeed != 0.0f)
            fTime = Abs(fAngle / fSpeed);
        else
            fTime = 999.0f;
    }
    if (fAhead >= 0.0f && fTime <= TURN_TICK)
        fRate *= fAngle;
    if (fAngle < MIN_TURN_ANGLE)
        fRate = 0.0f;
    if (fSide < 0.0f)
        fRate = -fRate;
    rcFrame.m_vSpeed.y = GetTurretScale() * fRate;

    // about the right axis
    vCross.x = vDir.y * rcFrame.m_vRight.z - vDir.z * rcFrame.m_vRight.y;
    vCross.y = vDir.z * rcFrame.m_vRight.x - vDir.x * rcFrame.m_vRight.z;
    vCross.z = vDir.x * rcFrame.m_vRight.y - vDir.y * rcFrame.m_vRight.x;
    fLen = vCross.GetLenRoot();
    vCross.DivideBy(fLen);
    fSide = vDir.Dot(*(CVector*)&rcFrame.m_vUp);
    fAngle = (float)acos(((CVector*)&rcFrame.m_vUp)->Dot(vCross));
    fRate = rvMaxRates.x;
    float fSpeed2 = rcFrame.m_vSpeed.x;
    if (fAngle >= MIN_TURN_ANGLE)
    {
        if (fSpeed2 != 0.0f)
            fTime = Abs(fAngle / fSpeed2);
        else
            fTime = 999.0f;
    }
    if (fAhead >= 0.0f && fTime <= TURN_TICK)
        fRate *= fAngle;
    if (fAngle < MIN_TURN_ANGLE)
        fRate = 0.0f;
    if (fSide >= 0.0f)
        fRate = -fRate;
    rcFrame.SetSpin(GetTurretScale() * fRate, 0.0f, false, 0.0f);
}

// Folded with 0x4c49d0 in the exe.
CTurnMath::CTurnMath()
{
    m_fAngle = 0;
}
