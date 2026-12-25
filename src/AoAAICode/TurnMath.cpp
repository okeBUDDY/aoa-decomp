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

// Near miss: two loads are scheduled elsewhere (15 bytes).
// FUNCTION: 0x4e1030 ?TurnShip@CTurnMath@@QAEXPAVCGameShip@@PBU_D3DVECTOR@@@Z
void CTurnMath::TurnShip(CGameShip* pcShip, const D3DVECTOR* pvDir)
{
    if (!pcShip)
        return;
    pcShip->m_sState.m_fTurnX = GetTurnRate(pvDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vRight,
        pcShip->m_sState.m_vUnk03c.x / TURN_UNITS, pcShip->m_sState.m_usTurnUnkX / TURN_UNITS,
        pcShip->m_sState.m_usTurnRateX / TURN_UNITS) * TURN_UNITS;
    pcShip->m_sState.m_dwControls |= 4;
    pcShip->m_sState.m_fTurnY = GetTurnRate(pvDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vDir, &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode.GetMatrix()->m_vUp,
        pcShip->m_sState.m_vUnk03c.y / TURN_UNITS, pcShip->m_sState.m_usTurnUnkY / TURN_UNITS,
        pcShip->m_sState.m_usTurnRateY / TURN_UNITS) * TURN_UNITS;
    pcShip->m_sState.m_dwControls |= 8;
    CGfxKtx* pcNode = &((CGfxItemBase*)pcShip->m_pLabel)->m_cNode;
    m_fAngle = (float)acos(((const CVector*)pvDir)->Dot(*(const CVector*)&pcNode->GetMatrix()->m_vDir));
}

inline float Length(float fX, float fY, float fZ)
{
    return (float)sqrt(fX * fX + fY * fY + fZ * fZ);
}

inline float GetTurretScale()
{
    return g_pGame->m_fTurretOcv;
}

// Near miss: the original works out the length of vVelocity and never uses
// it; ours leaves it out, which moves the stack slots.
// FUNCTION: 0x4e11a0 ?TurnFrame@CTurnMath@@QAEXPAVCGameShipLabel@@ABVCVector@@PBU_D3DVECTOR@@V3@@Z
void CTurnMath::TurnFrame(CGameShipLabel* pcGfx, const CVector& rvMaxRates, const D3DVECTOR* pvDir,
                          CVector vVelocity)
{
    if (!pcGfx)
        return;
    CModelFrame& rcFrame = ((CGfxItemBase*)pcGfx)->m_cNode.m_cFrame;
    float fLen = Length(vVelocity.x, vVelocity.y, vVelocity.z);
    CVector vDir = *(const CVector*)pvDir;
    CVector vCross;

    // about the up axis
    vCross.Cross(rcFrame.m_vUp, vDir);
    fLen = Length(vCross.x, vCross.y, vCross.z);
    vCross.DivideBy(fLen);
    float fSide = vDir.Dot(*(CVector*)&rcFrame.m_vRight);
    float fAhead = vDir.Dot(*(CVector*)&rcFrame.m_vDir);
    float fAngle = (float)acos(vCross.Dot(*(CVector*)&rcFrame.m_vRight));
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
    fLen = Length(vCross.x, vCross.y, vCross.z);
    vCross.DivideBy(fLen);
    fSide = vDir.Dot(*(CVector*)&rcFrame.m_vUp);
    fAngle = (float)acos(vCross.Dot(*(CVector*)&rcFrame.m_vUp));
    fRate = rvMaxRates.x;
    fSpeed = rcFrame.m_vSpeed.x;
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
    if (fSide >= 0.0f)
        fRate = -fRate;
    rcFrame.SetSpin(GetTurretScale() * fRate, 0.0f, false, 0.0f);
}
