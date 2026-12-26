// The arithmetic of turning towards a direction (0x4e0e80-0x4e1518; the
// original file name is unknown, directory ..\..\Src\AoAAICode).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../AoAClientCode/AoAGame.h"
#include "../GfxCode/GfxItemBase.hpp"
#include "AutoPilot.hpp"

extern CAoAGame* g_pGame;               // 0x5e34f4

// what a ship's turn rates are multiplied by to give radians, about
#define TURN_UNITS      5.6868f
#define MIN_TURN_ANGLE  0.001745f       // a tenth of a degree
#define TURN_TICK       (1.0f / 30.0f)

inline float Abs(float f)
{
    return f > 0.0f ? f : -f;
}

// FUNCTION: 0x4e0e80 ?GetTurnRate@CTurnMath@@QAEMPBU_D3DVECTOR@@00MMM@Z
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
        fResult = Abs(fAngle) * fMaxRate * 0.1f;
    else if (fStop >= fTime)
        fResult = 0.0f;
    if (fAngle < 0.1f)
        fResult = 0.0f;
    if (fSide < 0.0f)
        fResult = -fResult;
    return fResult;
}

// FUNCTION: 0x4e1030 ?TurnShip@CTurnMath@@QAEXPAVCGameShip@@PBU_D3DVECTOR@@@Z
void CTurnMath::TurnShip(CGameShip* pcShip, const D3DVECTOR* pvDir)
{
    if (!pcShip)
        return;
    pcShip->m_sState.SetTurnRateX(GetTurnRate(pvDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vRight,
        pcShip->m_sState.m_vUnk03c.x / TURN_UNITS, pcShip->m_sState.m_usTurnUnkX / TURN_UNITS,
        pcShip->m_sState.m_usTurnRateX / TURN_UNITS));
    pcShip->m_sState.SetTurnRateY(GetTurnRate(pvDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vUp,
        pcShip->m_sState.m_vUnk03c.y / TURN_UNITS, pcShip->m_sState.m_usTurnUnkY / TURN_UNITS,
        pcShip->m_sState.m_usTurnRateY / TURN_UNITS));
    CGfxKtx* pcNode = &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode;
    m_fAngle = (float)acos(((const CVector*)pvDir)->Dot(*(const CVector*)&pcNode->GetMatrix()->m_vDir));
}

inline float GetTurretScale()
{
    return g_pGame->m_fTurretOcv;
}

// The length with the first square apart (placeholder name)
struct CWayVector : public CVector
{
    float GetSquare() const { return (float)(x * x) + y * y + z * z; }
    float GetLen() const { return sqrtf(GetSquare()); }
};

// NEAR MISS: the load of pvDir comes two instructions too late, everything else is the
// original's. The scaled vVelocity is never used there either.
// FUNCTION: 0x4e11a0 ?TurnFrame@CTurnMath@@QAEXPAVCGameShipLabel@@ABVCVector@@PBU_D3DVECTOR@@V3@@Z
void CTurnMath::TurnFrame(CGameShipLabel* pcGfx, const CVector& rvMaxRates, const D3DVECTOR* pvDir,
                          CVector vVelocity)
{
    if (!pcGfx)
        return;
    CModelFrame& rcFrame = ((CGfxItemBase*)pcGfx)->m_cNode.m_cFrame;
    float fLen = ((CWayVector&)vVelocity).GetLen();
    if (fLen > 0.0f)
        vVelocity.DivideBy(fLen);
    CVector vDir = *(const CVector*)pvDir;
    CVector vCross;

    // about the up axis
    vCross.Cross(rcFrame.m_vUp, vDir);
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
    vCross.Cross(vDir, rcFrame.m_vRight);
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
