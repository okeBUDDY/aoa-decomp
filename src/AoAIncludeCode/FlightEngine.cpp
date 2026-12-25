// CFlightEngine, which also predicts how ships move (0x48d430-0x490b00; the original's
// file and names are unknown).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/Random.hpp"
#include "../AoAClientCode/AoAGame.h"
#include "../GfxCode/GfxMatrix.hpp"

extern CRandomGen* g_pRandom;        // 0x5e34ec

#define SHAKE_ANGLE     45                  // degrees at full strength
#define DEGREE          0.01745329252f
#define TURN_STEP       0.0031f             // a turn rate's unit in radians per second

// An angle between two bounds in degrees, for a shake of some strength.
static inline float ShakeAngle(float fStrength, int iFrom, int iTo)
{
    return g_pRandom->RandRange(iFrom, iTo) * fStrength * DEGREE;
}

// The controls that move a ship (SShipState::m_dwControls; placeholder names).
enum
{
    CONTROL_FORWARD     = 0x1,
    CONTROL_HOLD        = 0x2,          // keep the speed
    CONTROL_BACK        = 0x20,
    CONTROL_BRAKE       = 0x80,
    CONTROL_LEFT        = 0x100,
    CONTROL_RIGHT       = 0x200,
    CONTROL_UP          = 0x400,
    CONTROL_DOWN        = 0x800,
    CONTROL_OTHERS      = CONTROL_HOLD | CONTROL_BACK | CONTROL_BRAKE | CONTROL_LEFT | CONTROL_RIGHT | CONTROL_UP | CONTROL_DOWN,
    CONTROL_KEEP_TURN   = 0x4000,
    CONTROL_TOO_FAST    = 0x10000,      // slow down first
};

// Vector helpers of this file, with the terms in order (placeholder names)
static inline float DotXyz(const CVector& rvA, const CVector& rvB)
{
    return rvA.x * rvB.x + rvA.y * rvB.y + rvA.z * rvB.z;
}
static inline float GetLenXyz(const CVector& rvVec) { return sqrtf(DotXyz(rvVec, rvVec)); }

// What a ship's state keeps from its position on. (The original works on the axes
// through a pointer to something before them; which part of the state is a guess.)
struct SShipMotion
{
    D3DVECTOR m_avVectors[5];           // position, turning, velocity
    float     m_fUnk;
    D3DVECTOR m_vUnk070;
    D3DVECTOR m_vRight;                 // of a moment ago
    D3DVECTOR m_vDir;
    float     m_aafUnk094[3][3];
    float     m_aafAxis[3][3];
};

// FUNCTION: 0x48d3e0
CFlightEngine::CFlightEngine()
{
    m_fRotation = 0.1f;
    m_fPosition = 0.02f;
    m_fMaxPosError = 4500.0f;
    m_fSkewDivisor = 4.0f;
    m_bUnk1c = false;
    m_bUnk1d = false;
}

// FUNCTION: 0x48d410
void CFlightEngine::SetCorrection(SCorrection sCorrection)
{
    m_fRotation = sCorrection.m_fRotation;
    m_fPosition = sCorrection.m_fPosition;
    m_fMaxPosError = sCorrection.m_fMaxPosError;
    m_fSkewDivisor = sCorrection.m_fSkewDivisor;
}

extern float g_fDriftX;                 // 0x5e3934
extern float g_fDriftY;                 // 0x5e3938

static float s_fSlidePart = 0.2f;       // 0x5ceb4c of the acceleration, to the sides

#define ABS(v)          ((v) > 0.0f ? (v) : -(v))

static inline bool Same(const CVector& rvA, const CVector& rvB)
{
    if (rvA.x == rvB.x && rvA.y == rvB.y && rvA.z == rvB.z)
        return true;
    return false;
}

static inline bool Differs(const CVector& rvA, const CVector& rvB)
{
    return !Same(rvA, rvB);
}

static inline float Length(float fX, float fY, float fZ)
{
    return (float)sqrt(fX * fX + fY * fY + fZ * fZ);
}

static inline float LengthSquared(float fX, float fY, float fZ)
{
    return fX * fX + fY * fY + fZ * fZ;
}

// Moves a ship on to the present: its speed by the controls, or toward the speed that
// the server gave, then its position, its turning and its attitude.
// FUNCTION: 0x48d430 ?ProcessKinetics@CFlightEngine@@QAEXPAUSShipState@@M_NM@Z
// NEAR MISS: a few dozen bytes short; the exe keeps bBraked and one dead cross product in memory and loads some products in
// another order.
void CFlightEngine::ProcessKinetics(SShipState* psState, float fPing, bool bMode, float fDist)
{
    if (fPing > 900.0f)
        fPing = 0.9f;
    else if (fPing < 50.0f)
        fPing = 0.05f;
    else
        fPing *= 0.001f;

    DWORD dwNow = g_cFrameStats.m_dwTime;
    float fTime;
    if (psState->m_dwTime)
        fTime = (dwNow - psState->m_dwTime) * 0.001f;
    else
        fTime = 0.0f;
    psState->m_dwTime = dwNow;

    DWORD dwControls = psState->m_dwControls;
    if (!dwControls
        && psState->m_vUnk054.x == 0.0f
        && psState->m_vUnk054.y == 0.0f
        && psState->m_vUnk054.z == 0.0f
        && psState->m_vUnk0e8.x == 0.0f
        && psState->m_vUnk0e8.y == 0.0f
        && psState->m_vUnk0e8.z == 0.0f
        && psState->m_fTurnY == 0.0f
        && psState->m_fTurnX == 0.0f
        && psState->m_fTurnZ == 0.0f
        && psState->m_vUnk03c.y == 0.0f
        && psState->m_vUnk03c.x == 0.0f
        && psState->m_vUnk03c.z == 0.0f
        && psState->m_sShake.m_fStrength == 0.0f)
        return;

    float fAccel = psState->m_wUnk10e * fTime * psState->m_fUnk06c * psState->m_sUnk144.m_f00;
    float fMaxSpeed = (unsigned short)psState->m_sThrottle;
    float fLimit = fMaxSpeed;
    CVector vVel, vDir, vRight, vUp, vMove, vOrth, vTwist;
    vVel.Set(psState->m_vUnk054.x, psState->m_vUnk054.y, psState->m_vUnk054.z);
    vDir.Set(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
    vRight.Set(psState->m_vRight.x, psState->m_vRight.y, psState->m_vRight.z);
    vUp.Cross(vDir, vRight);
    float fSpeed = GetLenXyz(vVel);
    float fSlide = s_fSlidePart * fAccel;
    float fStep, fDot, fPart, fLength, fSide, fMoveSq, fOrthSq;
    bool bMoved = false;
    bool bTurned = false;
    bool bBraked = false;

    if ((dwControls & CONTROL_BRAKE) || (dwControls & CONTROL_TOO_FAST))
    {
        bBraked = true;
        float fSpeedSq = vVel.Dot(vVel);
        if (fSpeedSq != 0.0f)
        {
            float fNow = fSpeedSq <= 0.0f ? 0.0f : (float)sqrt(fSpeedSq);
            if (fAccel < fNow)
            {
                fPart = (fNow - fAccel) / fNow;
                vVel *= fPart;
            }
            else
            {
                vVel.x = 0.0f;
                vVel.y = 0.0f;
                vVel.z = 0.0f;
            }
            psState->m_vUnk054.x = vVel.x;
            psState->m_vUnk054.y = vVel.y;
            psState->m_vUnk054.z = vVel.z;
            psState->m_vUnk0e8.x = psState->m_vUnk054.x;
            psState->m_vUnk0e8.y = psState->m_vUnk054.y;
            psState->m_vUnk0e8.z = psState->m_vUnk054.z;
        }
    }

    // (the original has the same slip in the test of the other controls)
    if (dwControls && !bBraked && ((dwControls & CONTROL_FORWARD) | CONTROL_OTHERS))
    {
        bool bMove = false;
        bool bStrafe = false;
        vMove.x = 0.0f;
        vMove.y = 0.0f;
        vMove.z = 0.0f;
        vTwist.x = 0.0f;
        vTwist.y = 0.0f;
        vTwist.z = 0.0f;
        if (dwControls & CONTROL_LEFT)
        {
            bMove = bStrafe = true;
            vMove = -vRight;
            vTwist.Set(vUp.x, vUp.y, vUp.z);
        }
        if (dwControls & CONTROL_RIGHT)
        {
            bMove = bStrafe = true;
            vMove += vRight;
            vTwist.x += vUp.x;
            vTwist.y += vUp.y;
            vTwist.z += vUp.z;
        }
        if (dwControls & CONTROL_UP)
        {
            bMove = bStrafe = true;
            vMove += vUp;
            vTwist.x += vRight.x;
            vTwist.y += vRight.y;
            vTwist.z += vRight.z;
        }
        if (dwControls & CONTROL_DOWN)
        {
            bMove = bStrafe = true;
            vMove -= vUp;
            vTwist.x += vRight.x;
            vTwist.y += vRight.y;
            vTwist.z += vRight.z;
        }
        fMoveSq = vMove.Dot(vMove);
        fOrthSq = vTwist.Dot(vTwist);
        if (bMove && (fMoveSq < 0.001f || fOrthSq < 0.001f))
            bMove = false;
        bMoved = bMove;
        if (bMove)
        {
            if (fMoveSq > 0.0f)
            {
                fLength = (float)sqrt(fMoveSq);
                vMove /= fLength;
            }
            else
                g_cLog.Printf("PANIC-- CFlightEngine::2.ProcessKinetics fMovAxisSqMag [%f]", fMoveSq);
            if (fOrthSq > 0.0f)
            {
                fLength = (float)sqrt(fOrthSq);
                vTwist /= fLength;
            }
            else
                g_cLog.Printf("PANIC-- CFlightEngine::2.ProcessKinetics fOrthUpSqMag [%f]", fOrthSq);
            if (fSpeed != 0.0f)
            {
                CVector vAlong;
                vAlong.x = vVel.x / fSpeed;
                vAlong.y = vVel.y / fSpeed;
                vAlong.z = vVel.z / fSpeed;
                vRight.Cross(vAlong, vMove);
                fLength = GetLenXyz(vRight);
                if (fLength != 0.0f)
                {
                    vTwist.x = vRight.x / fLength;
                    vTwist.y = vRight.y / fLength;
                    vTwist.z = vRight.z / fLength;
                }
            }
            fDot = vMove.Dot(vVel);
            fStep = fSlide;
            if (ABS(fDot + fSlide) > fMaxSpeed)
            {
                if (ABS(fDot) > fMaxSpeed)
                    fStep = -fSlide;
                else
                    fStep = fMaxSpeed - ABS(fDot);
                if (fDot < 0.0f)
                    fStep = -fStep;
            }
            vVel += vMove * fStep;
            fSpeed = GetLenXyz(vVel);
        }

        bMove = false;
        vOrth.x = 0.0f;
        vOrth.y = 0.0f;
        vOrth.z = 0.0f;
        vMove.x = 0.0f;
        vMove.y = 0.0f;
        vMove.z = 0.0f;
        if (dwControls & CONTROL_FORWARD)
        {
            vMove.x = vDir.x;
            vMove.y = vDir.y;
            vMove.z = vDir.z;
            vOrth.x = vUp.x;
            vOrth.y = vUp.y;
            vOrth.z = vUp.z;
            bTurned = bMove = true;
        }
        if (dwControls & CONTROL_BACK)
        {
            bTurned = bMove = true;
            vMove.x -= vDir.x;
            vMove.y -= vDir.y;
            vMove.z -= vDir.z;
            vOrth += vUp;
        }
        if (dwControls & CONTROL_HOLD)
        {
            vOrth += vUp;
            if (!bMove && !(dwControls & CONTROL_BRAKE))
            {
                bMove = true;
                if ((float)(int)psState->m_dwUnk02c > 0.0f)
                {
                    vMove.x += vDir.x;
                    vMove.y += vDir.y;
                    vMove.z += vDir.z;
                }
                else
                {
                    vMove.x -= vDir.x;
                    vMove.y -= vDir.y;
                    vMove.z -= vDir.z;
                }
                if (psState->m_fSpeed < fMaxSpeed)
                    fLimit = psState->m_fSpeed;
            }
        }
        fMoveSq = vMove.Dot(vMove);
        fOrthSq = vOrth.Dot(vOrth);
        if (bMove && (fMoveSq < 0.001f || fOrthSq < 0.001f))
            bMove = false;
        bMoved |= bMove;
        if (bMove)
        {
            if (fMoveSq > 0.0f)
            {
                fLength = (float)sqrt(fMoveSq);
                vMove /= fLength;
            }
            else
                g_cLog.Printf("PANIC-- CFlightEngine::ProcessKinetics fMovAxisSqMag [%f]", fMoveSq);
            if (fOrthSq > 0.0f)
            {
                fLength = (float)sqrt(fOrthSq);
                vOrth /= fLength;
            }
            else
                g_cLog.Printf("PANIC-- CFlightEngine::ProcessKinetics fOrthUpSqMag [%f]", fOrthSq);
            if (fSpeed != 0.0f)
            {
                CVector vAlong;
                vAlong.x = vVel.x / fSpeed;
                vAlong.y = vVel.y / fSpeed;
                vAlong.z = vVel.z / fSpeed;
                vDir.Cross(vAlong, vMove);
                fLength = GetLenXyz(vDir);
                if (fLength != 0.0f)
                {
                    vOrth = vDir / fLength;
                }
            }
            vDir.Cross(vOrth, vMove);
            fLength = GetLenXyz(vDir);
            vDir /= fLength;
            fDot = vMove.Dot(vVel);
            float fRest = fSpeed * fSpeed - fDot * fDot;
            fSide = 0.0f;
            if (fRest > 0.0f)
                fSide = (float)sqrt(fRest);
            float fTurn = fSide >= fAccel ? fAccel : fSide;
            if (fTurn != 0.0f && !bStrafe)
            {
                if (vDir.Dot(vVel) <= 0.0f)
                {
                    vVel += vDir * fTurn;
                }
                else
                {
                    vVel -= vDir * fTurn;
                }
            }
            fStep = fAccel;
            if (ABS(fDot + fAccel) > fLimit)
            {
                if (ABS(fDot) > fLimit)
                    fStep = -fAccel;
                else
                    fStep = fLimit - ABS(fDot);
                if (fDot < 0.0f)
                    fStep = -fStep;
            }
            vVel += vMove * fStep;
        }
        if (bMoved)
        {
            psState->m_vUnk054.x = vVel.x;
            psState->m_vUnk054.y = vVel.y;
            psState->m_vUnk054.z = vVel.z;
            psState->m_vUnk0e8.x = psState->m_vUnk054.x;
            psState->m_vUnk0e8.y = psState->m_vUnk054.y;
            psState->m_vUnk0e8.z = psState->m_vUnk054.z;
        }
    }

    // toward the speed that the server gave
    CVector vNow, vGoal;
    vNow.Set(psState->m_vUnk054.x, psState->m_vUnk054.y, psState->m_vUnk054.z);
    vGoal.Set(psState->m_vUnk0e8.x, psState->m_vUnk0e8.y, psState->m_vUnk0e8.z);
    bool bChange = Differs(vNow, vGoal);
    if (bChange && !bBraked)
    {
        float fNow = GetLenXyz(vNow);
        float fGoal = GetLenXyz(vGoal);
        if (fGoal != 0.0f)
        {
            vGoal /= fGoal;
        }
        else if (fNow != 0.0f)
        {
            vGoal = vNow / fNow;
        }
        vDir.Cross(vNow, vGoal);
        fLength = GetLenXyz(vDir);
        CVector vAcross;
        vAcross.x = vDir.x / fLength;
        vAcross.y = vDir.y / fLength;
        vAcross.z = vDir.z / fLength;
        vDir.Cross(vAcross, vGoal);
        fLength = GetLenXyz(vDir);
        vDir /= fLength;
        fDot = vGoal.Dot(vNow);
        float fRest = fNow * fNow - fDot * fDot;
        fSide = 0.0f;
        if (fRest > 0.0f && ABS(fDot - fNow) > 0.01f)
            fSide = (float)sqrt(fRest);
        float fTurn = fSide >= fAccel ? fAccel : fSide;
        if (fTurn != 0.0f && fGoal > 0.0f)
        {
            if (vDir.Dot(vNow) <= 0.0f)
            {
                vNow += vDir * fTurn;
            }
            else
            {
                vNow -= vDir * fTurn;
            }
        }
        if (fGoal > fLimit)
            fGoal = fLimit;
        fStep = fAccel;
        if (ABS(fDot + fAccel) > fGoal)
        {
            fStep = ABS(fDot);
            if (fStep > fGoal)
            {
                if (fStep > fAccel)
                    fStep = fAccel;
                fStep = -fStep;
            }
            else
                fStep = fGoal - fStep;
            if (fDot < 0.0f)
                fStep = -fStep;
        }
        if (fStep == 0.0f && fTurn == 0.0f)
        {
            psState->m_vUnk0e8.x = psState->m_vUnk054.x;
            psState->m_vUnk0e8.y = psState->m_vUnk054.y;
            psState->m_vUnk0e8.z = psState->m_vUnk054.z;
        }
        else
        {
            vNow += vGoal * fStep;
            psState->m_vUnk054.x = vNow.x;
            psState->m_vUnk054.y = vNow.y;
            psState->m_vUnk054.z = vNow.z;
        }
    }
    if (bTurned || bChange || bBraked)
    {
        psState->m_fSpeed = GetLenXyz(vNow);
        psState->m_dwUnk02c = 1;
    }

    if (psState->m_vUnk054.x != 0.0f)
    {
        fStep = fTime * psState->m_vUnk054.x;
        psState->m_vPos.x += fStep;
        psState->m_vUnk070.x += fStep;
    }
    if (psState->m_vUnk054.y != 0.0f)
    {
        fStep = fTime * psState->m_vUnk054.y;
        psState->m_vPos.y += fStep;
        psState->m_vUnk070.y += fStep;
    }
    if (psState->m_vUnk054.z != 0.0f)
    {
        fStep = fTime * psState->m_vUnk054.z;
        psState->m_vPos.z += fStep;
        psState->m_vUnk070.z += fStep;
    }
    if (!bMode)
    {
        fLength = LengthSquared(psState->m_vPos.x - psState->m_vUnk070.x, psState->m_vPos.y - psState->m_vUnk070.y,
            psState->m_vPos.z - psState->m_vUnk070.z);
        if (fLength > 0.0f)
        {
            fLength = (float)sqrt(fLength);
            fPart = (1.0f - fPing) * m_fPosition;
            if ((fDist > 0.0f && fLength > fDist * 0.35 + 500.0) || fLength > m_fMaxPosError)
            {
                psState->m_vPos.x = psState->m_vUnk070.x;
                psState->m_vPos.y = psState->m_vUnk070.y;
                psState->m_vPos.z = psState->m_vUnk070.z;
            }
            else
            {
                if (psState->m_vPos.x != psState->m_vUnk070.x)
                    psState->m_vPos.x += (psState->m_vUnk070.x - psState->m_vPos.x) * fPart;
                if (psState->m_vPos.y != psState->m_vUnk070.y)
                    psState->m_vPos.y += (psState->m_vUnk070.y - psState->m_vPos.y) * fPart;
                if (psState->m_vPos.z != psState->m_vUnk070.z)
                    psState->m_vPos.z += (psState->m_vUnk070.z - psState->m_vPos.z) * fPart;
            }
        }
    }
    else
    {
        if (psState->m_vPos.x != psState->m_vUnk070.x)
            psState->m_vPos.x += (psState->m_vUnk070.x - psState->m_vPos.x) * 0.005f;
        if (psState->m_vPos.y != psState->m_vUnk070.y)
            psState->m_vPos.y += (psState->m_vUnk070.y - psState->m_vPos.y) * 0.005f;
        if (psState->m_vPos.z != psState->m_vUnk070.z)
            psState->m_vPos.z += (psState->m_vUnk070.z - psState->m_vPos.z) * 0.005f;
    }

    if (Length(psState->m_vUnk054.x, psState->m_vUnk054.y, psState->m_vUnk054.z) > fMaxSpeed && !bMode)
        psState->m_dwControls |= CONTROL_TOO_FAST;
    else
        psState->m_dwControls &= ~CONTROL_TOO_FAST;

    if (psState->m_dwUnk104 < dwNow && !(dwControls & CONTROL_KEEP_TURN))
    {
        float fRate;
        fRate = psState->m_usTurnUnkX;
        if ((float)fabs(psState->m_vUnk03c.x - psState->m_fTurnX) < fRate * fTime)
            psState->m_vUnk03c.x = psState->m_fTurnX;
        else if (psState->m_vUnk03c.x > psState->m_fTurnX)
            psState->m_vUnk03c.x -= fRate * psState->m_fUnk06c * fTime;
        else
            psState->m_vUnk03c.x += fRate * psState->m_fUnk06c * fTime;

        fRate = psState->m_usTurnUnkY;
        if ((float)fabs(psState->m_vUnk03c.y - psState->m_fTurnY) < fRate * fTime)
            psState->m_vUnk03c.y = psState->m_fTurnY;
        else if (psState->m_vUnk03c.y > psState->m_fTurnY)
            psState->m_vUnk03c.y -= fRate * psState->m_fUnk06c * fTime;
        else
            psState->m_vUnk03c.y += fRate * psState->m_fUnk06c * fTime;

        fRate = psState->m_usTurnUnkZ;
        if ((float)fabs(psState->m_vUnk03c.z - psState->m_fTurnZ) < fRate * fTime)
            psState->m_vUnk03c.z = psState->m_fTurnZ;
        else if (psState->m_vUnk03c.z > psState->m_fTurnZ)
            psState->m_vUnk03c.z -= fRate * psState->m_fUnk06c * fTime;
        else
            psState->m_vUnk03c.z += fRate * psState->m_fUnk06c * fTime;
    }

    float fScale = fTime * TURN_STEP;
    CVector vSide, vNose;
    vSide.x = 1.0f;
    vSide.y = 0.0f;
    vSide.z = 0.0f;
    vNose.x = 0.0f;
    vNose.y = 0.0f;
    vNose.z = 1.0f;
    float fYaw = fScale * psState->m_vUnk03c.x * psState->m_sUnk144.m_f04;
    float fPitch = fScale * psState->m_vUnk03c.y * psState->m_sUnk144.m_f04;
    float fRoll = fScale * psState->m_vUnk03c.z * psState->m_sUnk144.m_f04;
    g_fDriftX = fYaw;
    g_fDriftY = fPitch;
    if (psState->m_sShake.m_fStrength > 0.0f)
    {
        float fSwing = fTime * psState->m_sShake.m_fStrength * 3.0f;
        if (psState->m_sShake.m_fOffsetX > 0.0f)
        {
            fPitch += fSwing;
            psState->m_sShake.m_fSwingX += fSwing;
            if (psState->m_sShake.m_fSwingX > psState->m_sShake.m_fOffsetX)
                psState->m_sShake.m_fOffsetX = ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
        }
        else
        {
            fPitch -= fSwing;
            psState->m_sShake.m_fSwingX -= fSwing;
            if (psState->m_sShake.m_fSwingX < psState->m_sShake.m_fOffsetX)
                psState->m_sShake.m_fOffsetX = ShakeAngle(psState->m_sShake.m_fStrength, 0, SHAKE_ANGLE);
        }

        if (psState->m_sShake.m_fOffsetY > 0.0f)
        {
            fYaw += fSwing;
            psState->m_sShake.m_fSwingY += fSwing;
            if (psState->m_sShake.m_fSwingY > psState->m_sShake.m_fOffsetY)
                psState->m_sShake.m_fOffsetY = ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
        }
        else
        {
            fYaw -= fSwing;
            psState->m_sShake.m_fSwingY -= fSwing;
            if (psState->m_sShake.m_fSwingY < psState->m_sShake.m_fOffsetY)
                psState->m_sShake.m_fOffsetY = ShakeAngle(psState->m_sShake.m_fStrength, 0, SHAKE_ANGLE);
        }


        if (psState->m_sShake.m_fOffsetZ > 0.0f)
        {
            fRoll += fSwing * 0.3f;
            psState->m_sShake.m_fSwingZ += fSwing * 0.3f;
            if (psState->m_sShake.m_fSwingZ > psState->m_sShake.m_fOffsetZ)
                psState->m_sShake.m_fOffsetZ = ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
        }
        else
        {
            fRoll -= fSwing * 0.3f;
            psState->m_sShake.m_fSwingZ -= fSwing * 0.3f;
            if (psState->m_sShake.m_fSwingZ < psState->m_sShake.m_fOffsetZ)
                psState->m_sShake.m_fOffsetZ = ShakeAngle(psState->m_sShake.m_fStrength, 0, SHAKE_ANGLE);
        }

        psState->m_sShake.m_fStrength -= (psState->m_sShake.m_fLimit * psState->m_sShake.m_fStrength) * fTime * 10.0f;
        if (psState->m_sShake.m_fStrength < 0.00001f)
            psState->m_sShake.m_fStrength = 0.0f;
    }

    bool bTurn = false;
    float fA, fSin, fCos, fOld;
    if (fRoll != 0.0f)
    {
        bTurn = true;
        fA = -fRoll;
        vSide.x = (float)cos(fA);
        vSide.y = (float)sin(fA);
    }
    if (fYaw != 0.0f)
    {
        bTurn = true;
        vNose.z = (float)cos(fYaw);
        vNose.x = (float)sin(fYaw);
        vSide.z = -(vNose.x * vSide.x);
        vSide.x = vNose.z * vSide.x;
    }
    if (fPitch != 0.0f)
    {
        bTurn = true;
        fA = -fPitch;
        fCos = (float)cos(fA);
        fSin = (float)sin(fA);
        fOld = vSide.y;
        vSide.y = fCos * vSide.y - fSin * vSide.z;
        vSide.z = fSin * fOld + fCos * vSide.z;
        vNose.y = -(fSin * vNose.z);
        vNose.z = fCos * vNose.z;
    }

    bool bApart = memcmp(psState->m_aafAxis, psState->m_aafUnk094, sizeof(psState->m_aafAxis)) != 0;
    SShipMotion* psMotion = (SShipMotion*)&psState->m_vPos;
    if (bApart)
    {
        fPart = m_fRotation;
        psMotion->m_aafAxis[0][0] += (psMotion->m_aafUnk094[0][0] - psMotion->m_aafAxis[0][0]) * fPart;
        psMotion->m_aafAxis[1][0] += (psMotion->m_aafUnk094[1][0] - psMotion->m_aafAxis[1][0]) * fPart;
        psMotion->m_aafAxis[2][0] += (psMotion->m_aafUnk094[2][0] - psMotion->m_aafAxis[2][0]) * fPart;
        psMotion->m_aafAxis[0][1] += (psMotion->m_aafUnk094[0][1] - psMotion->m_aafAxis[0][1]) * fPart;
        psMotion->m_aafAxis[1][1] += (psMotion->m_aafUnk094[1][1] - psMotion->m_aafAxis[1][1]) * fPart;
        psMotion->m_aafAxis[2][1] += (psMotion->m_aafUnk094[2][1] - psMotion->m_aafAxis[2][1]) * fPart;
        psMotion->m_aafAxis[0][2] += (psMotion->m_aafUnk094[0][2] - psMotion->m_aafAxis[0][2]) * fPart;
        psMotion->m_aafAxis[1][2] += (psMotion->m_aafUnk094[1][2] - psMotion->m_aafAxis[1][2]) * fPart;
        psMotion->m_aafAxis[2][2] += (psMotion->m_aafUnk094[2][2] - psMotion->m_aafAxis[2][2]) * fPart;
    }
    if (bTurn || bApart)
    {
        psState->m_vRight.x = vSide.x * psMotion->m_aafAxis[0][0] + vSide.y * psMotion->m_aafAxis[0][1] + vSide.z * psMotion->m_aafAxis[0][2];
        psState->m_vRight.y = vSide.x * psMotion->m_aafAxis[1][0] + vSide.y * psMotion->m_aafAxis[1][1] + vSide.z * psMotion->m_aafAxis[1][2];
        psState->m_vRight.z = vSide.x * psMotion->m_aafAxis[2][0] + vSide.y * psMotion->m_aafAxis[2][1] + vSide.z * psMotion->m_aafAxis[2][2];
        psState->m_vDir.x = vNose.x * psMotion->m_aafAxis[0][0] + vNose.y * psMotion->m_aafAxis[0][1] + vNose.z * psMotion->m_aafAxis[0][2];
        psState->m_vDir.y = vNose.x * psMotion->m_aafAxis[1][0] + vNose.y * psMotion->m_aafAxis[1][1] + vNose.z * psMotion->m_aafAxis[1][2];
        psState->m_vDir.z = vNose.x * psMotion->m_aafAxis[2][0] + vNose.y * psMotion->m_aafAxis[2][1] + vNose.z * psMotion->m_aafAxis[2][2];
        FixAxes(psState);
        psState->m_vUnk07c.x = vSide.x * psMotion->m_aafUnk094[0][0] + vSide.y * psMotion->m_aafUnk094[0][1] + vSide.z * psMotion->m_aafUnk094[0][2];
        psState->m_vUnk07c.y = vSide.x * psMotion->m_aafUnk094[1][0] + vSide.y * psMotion->m_aafUnk094[1][1] + vSide.z * psMotion->m_aafUnk094[1][2];
        psState->m_vUnk07c.z = vSide.x * psMotion->m_aafUnk094[2][0] + vSide.y * psMotion->m_aafUnk094[2][1] + vSide.z * psMotion->m_aafUnk094[2][2];
        psState->m_vUnk088.x = vNose.x * psMotion->m_aafUnk094[0][0] + vNose.y * psMotion->m_aafUnk094[0][1] + vNose.z * psMotion->m_aafUnk094[0][2];
        psState->m_vUnk088.y = vNose.x * psMotion->m_aafUnk094[1][0] + vNose.y * psMotion->m_aafUnk094[1][1] + vNose.z * psMotion->m_aafUnk094[1][2];
        psState->m_vUnk088.z = vNose.x * psMotion->m_aafUnk094[2][0] + vNose.y * psMotion->m_aafUnk094[2][1] + vNose.z * psMotion->m_aafUnk094[2][2];
        FixAxes094(psState);
    }
}

// Moves the ship on by a time in milliseconds: position, turn rates, shake and attitude.
// NEAR MISS: the original keeps fDirZ in the slot of psState and the turn step elsewhere.
// FUNCTION: 0x48f2f0 ?Fn48f2f0@CFlightEngine@@QAEXPAUSShipState@@M@Z
void CFlightEngine::Fn48f2f0(SShipState* psState, float fTime)
{
    float fDiff, fStep;

    fTime *= 0.001f;
    float fMove = psState->m_vUnk054.x * fTime;
    psState->m_vPos.x += fMove;
    psState->m_vUnk070.x += fMove;
    fMove = psState->m_vUnk054.y * fTime;
    psState->m_vPos.y += fMove;
    psState->m_vUnk070.y += fMove;
    fMove = psState->m_vUnk054.z * fTime;
    psState->m_vPos.z += fMove;
    psState->m_vUnk070.z += fMove;
    float fRightZ = 0.0f;
    float fRightX = 1.0f;
    float fRightY = 0.0f;
    float fDirY = 0.0f;
    float fDirZ = 1.0f;
    float fDirX = 0.0f;

    fDiff = psState->m_vUnk03c.x - psState->m_fTurnX;
    fDiff = fDiff > 0.0f ? fDiff : -fDiff;
    fStep = psState->m_usTurnUnkX * fTime;
    if (fDiff < fStep)
        psState->m_vUnk03c.x = psState->m_fTurnX;
    else if (psState->m_vUnk03c.x > psState->m_fTurnX)
        psState->m_vUnk03c.x -= fStep;
    else
        psState->m_vUnk03c.x += fStep;

    fDiff = psState->m_vUnk03c.y - psState->m_fTurnY;
    fDiff = fDiff > 0.0f ? fDiff : -fDiff;
    fStep = psState->m_usTurnUnkY * fTime;
    if (fDiff < fStep)
        psState->m_vUnk03c.y = psState->m_fTurnY;
    else if (psState->m_vUnk03c.y > psState->m_fTurnY)
        psState->m_vUnk03c.y -= fStep;
    else
        psState->m_vUnk03c.y += fStep;

    fDiff = psState->m_vUnk03c.z - psState->m_fTurnZ;
    fDiff = fDiff > 0.0f ? fDiff : -fDiff;
    fStep = psState->m_usTurnUnkZ * fTime;
    if (fDiff < fStep)
        psState->m_vUnk03c.z = psState->m_fTurnZ;
    else if (psState->m_vUnk03c.z > psState->m_fTurnZ)
        psState->m_vUnk03c.z -= fStep;
    else
        psState->m_vUnk03c.z += fStep;

    float fScale = fTime * TURN_STEP;
    float fPitch = fScale * psState->m_vUnk03c.y;
    float fYaw = fScale * psState->m_vUnk03c.x;
    float fRoll = fScale * psState->m_vUnk03c.z;
    if (psState->m_sShake.m_fStrength > 0.0f)
    {
        float fSwing = fTime * psState->m_sShake.m_fStrength * 3.0f;
        if (psState->m_sShake.m_fOffsetX > 0.0f)
        {
            fPitch += fSwing;
            psState->m_sShake.m_fSwingX += fSwing;
            if (psState->m_sShake.m_fSwingX > psState->m_sShake.m_fOffsetX)
                psState->m_sShake.m_fOffsetX = ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
        }
        else
        {
            fPitch -= fSwing;
            psState->m_sShake.m_fSwingX -= fSwing;
            if (psState->m_sShake.m_fSwingX < psState->m_sShake.m_fOffsetX)
                psState->m_sShake.m_fOffsetX = ShakeAngle(psState->m_sShake.m_fStrength, 0, SHAKE_ANGLE);
        }

        if (psState->m_sShake.m_fOffsetY > 0.0f)
        {
            fYaw += fSwing;
            psState->m_sShake.m_fSwingY += fSwing;
            if (psState->m_sShake.m_fSwingY > psState->m_sShake.m_fOffsetY)
                psState->m_sShake.m_fOffsetY = ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
        }
        else
        {
            fYaw -= fSwing;
            psState->m_sShake.m_fSwingY -= fSwing;
            if (psState->m_sShake.m_fSwingY < psState->m_sShake.m_fOffsetY)
                psState->m_sShake.m_fOffsetY = ShakeAngle(psState->m_sShake.m_fStrength, 0, SHAKE_ANGLE);
        }


        if (psState->m_sShake.m_fOffsetZ > 0.0f)
        {
            fRoll += fSwing * 0.3f;
            psState->m_sShake.m_fSwingZ += fSwing * 0.3f;
            if (psState->m_sShake.m_fSwingZ > psState->m_sShake.m_fOffsetZ)
                psState->m_sShake.m_fOffsetZ = ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
        }
        else
        {
            fRoll -= fSwing * 0.3f;
            psState->m_sShake.m_fSwingZ -= fSwing * 0.3f;
            if (psState->m_sShake.m_fSwingZ < psState->m_sShake.m_fOffsetZ)
                psState->m_sShake.m_fOffsetZ = ShakeAngle(psState->m_sShake.m_fStrength, 0, SHAKE_ANGLE);
        }

        psState->m_sShake.m_fStrength -= (psState->m_sShake.m_fLimit * psState->m_sShake.m_fStrength) * fTime * 10.0f;
        if (psState->m_sShake.m_fStrength < 0.00001f)
            psState->m_sShake.m_fStrength = 0.0f;
    }

    float fA, fSin, fCos, fOld;
    if (fRoll != 0.0f)
    {
        fA = -fRoll;
        fRightX = (float)cos(fA);
        fRightY = (float)sin(fA);
    }
    if (fYaw != 0.0f)
    {
        fDirZ = (float)cos(fYaw);
        fDirX = (float)sin(fYaw);
        fRightZ = -(fDirX * fRightX);
        fRightX = fDirZ * fRightX;
    }
    if (fPitch != 0.0f)
    {
        fA = -fPitch;
        fCos = (float)cos(fA);
        fSin = (float)sin(fA);
        fOld = fRightY;
        fRightY = fCos * fRightY - fSin * fRightZ;
        fRightZ = fSin * fOld + fCos * fRightZ;
        fDirY = -(fSin * fDirZ);
        fDirZ = fCos * fDirZ;
    }

    psState->m_vUnk07c.x = (fRightZ * psState->m_aafUnk094[0][2] + fRightX * psState->m_aafUnk094[0][0]) + fRightY * psState->m_aafUnk094[0][1];
    psState->m_vUnk07c.y = (fRightZ * psState->m_aafUnk094[1][2] + fRightX * psState->m_aafUnk094[1][0]) + fRightY * psState->m_aafUnk094[1][1];
    psState->m_vUnk07c.z = (fRightZ * psState->m_aafUnk094[2][2] + fRightX * psState->m_aafUnk094[2][0]) + fRightY * psState->m_aafUnk094[2][1];
    psState->m_vUnk088.x = (fDirZ * psState->m_aafUnk094[0][2] + fDirX * psState->m_aafUnk094[0][0]) + fDirY * psState->m_aafUnk094[0][1];
    psState->m_vUnk088.y = (fDirZ * psState->m_aafUnk094[1][2] + fDirX * psState->m_aafUnk094[1][0]) + fDirY * psState->m_aafUnk094[1][1];
    psState->m_vUnk088.z = (fDirZ * psState->m_aafUnk094[2][2] + fDirX * psState->m_aafUnk094[2][0]) + fDirY * psState->m_aafUnk094[2][1];
    Update48fef0(psState);
}

// Works out the attitude matrix from the ship's nose and right side.
// NEAR MISS: the original keeps the first and last sine in FPU registers, this the cosines.
// FUNCTION: 0x48fba0 ?Update48fba0@CFlightEngine@@QAEXPAUSShipState@@@Z
void CFlightEngine::Update48fba0(SShipState* psState)
{
    float fA;
    float fSin1, fCos1;                 // about the X axis: the nose goes to Y = 0
    float fSin2, fCos2;                 // about Y: the nose goes to X = 0
    float fSin3, fCos3;                 // about Z: the right side goes to Y = 0
    float fAbsY = (float)fabs(psState->m_vDir.y);
    float fAbsZ = (float)fabs(psState->m_vDir.z);
    if (psState->m_vDir.y == 0.0f)
    {
        fSin1 = 0.0f;
        if (psState->m_vDir.z < 0.0f)
            fCos1 = -1.0f;
        else
            fCos1 = 1.0f;
    }
    else if (psState->m_vDir.z == 0.0f)
    {
        fCos1 = 0.0f;
        if (psState->m_vDir.y > 0.0f)
            fSin1 = 1.0f;
        else
            fSin1 = -1.0f;
    }
    else if (psState->m_vDir.y > 0.0f)
    {
        fA = (float)atan2(fAbsY, fAbsZ);
        fSin1 = (float)sin(fA);
        if (psState->m_vDir.z > 0.0f)
            fCos1 = (float)cos(fA);
        else
            fCos1 = -(float)cos(fA);
    }
    else
    {
        fA = (float)atan2(fAbsY, fAbsZ);
        fSin1 = -(float)sin(fA);
        if (psState->m_vDir.z < 0.0f)
            fCos1 = -(float)cos(fA);
        else
            fCos1 = (float)cos(fA);
    }

    float fX = psState->m_vDir.x;
    float fZ = fCos1 * psState->m_vDir.z + fSin1 * psState->m_vDir.y;
    float fAbsX = (float)fabs(psState->m_vDir.x);
    fAbsZ = (float)fabs(fZ);
    if (fX == 0.0f)
    {
        fSin2 = 0.0f;
        fCos2 = 1.0f;
    }
    else if (fX > 0.0f)
    {
        if (fZ == 0.0f)
        {
            fSin2 = -1.0f;
            fCos2 = 0.0f;
        }
        else
        {
            fA = (float)atan2(fAbsX, fAbsZ);
            fSin2 = -(float)sin(fA);
            fCos2 = (float)cos(fA);
        }
    }
    else
    {
        if (fZ == 0.0f)
        {
            fSin2 = 1.0f;
            fCos2 = 0.0f;
        }
        else
        {
            fA = (float)atan2(fAbsX, fAbsZ);
            fSin2 = (float)sin(fA);
            fCos2 = (float)cos(fA);
        }
    }

    fX = fSin2 * psState->m_vRight.y * fSin1 + fSin2 * fCos1 * psState->m_vRight.z + fCos2 * psState->m_vRight.x;
    float fY = fCos1 * psState->m_vRight.y - fSin1 * psState->m_vRight.z;
    fAbsX = (float)fabs(fX);
    fAbsY = (float)fabs(fY);
    if (fY == 0.0f)
    {
        fSin3 = 0.0f;
        if (fX > 0.0f)
            fCos3 = 1.0f;
        else
            fCos3 = -1.0f;
    }
    else if (fY > 0.0f)
    {
        if (fX == 0.0f)
        {
            fSin3 = -1.0f;
            fCos3 = 0.0f;
        }
        else
        {
            fA = (float)atan2(fAbsY, fAbsX);
            fSin3 = -(float)sin(fA);
            if (fX < 0.0f)
                fCos3 = -(float)cos(fA);
            else
                fCos3 = (float)cos(fA);
        }
    }
    else
    {
        if (fX == 0.0f)
        {
            fSin3 = 1.0f;
            fCos3 = 0.0f;
        }
        else
        {
            fA = (float)atan2(fAbsY, fAbsX);
            fSin3 = (float)sin(fA);
            if (fX < 0.0f)
                fCos3 = -(float)cos(fA);
            else
                fCos3 = (float)cos(fA);
        }
    }

    psState->m_aafAxis[0][0] = fCos3 * fCos2;
    psState->m_aafAxis[0][1] = fSin3 * fCos2;
    psState->m_aafAxis[0][2] = -fSin2;
    psState->m_aafAxis[1][0] = fCos3 * fSin2 * fSin1 - fSin3 * fCos1;
    psState->m_aafAxis[1][1] = fSin3 * fSin2 * fSin1 + fCos3 * fCos1;
    psState->m_aafAxis[1][2] = fCos2 * fSin1;
    psState->m_aafAxis[2][0] = fCos3 * fSin2 * fCos1 + fSin3 * fSin1;
    psState->m_aafAxis[2][1] = fSin3 * fSin2 * fCos1 - fCos3 * fSin1;
    psState->m_aafAxis[2][2] = fCos2 * fCos1;
}

// The same for the nose and right side of a moment ago.
// NEAR MISS: the original keeps the first and last sine in FPU registers, this the cosines.
// FUNCTION: 0x48fef0 ?Update48fef0@CFlightEngine@@QAEXPAUSShipState@@@Z
void CFlightEngine::Update48fef0(SShipState* psState)
{
    float fA;
    float fSin1, fCos1;                 // about the X axis: the nose goes to Y = 0
    float fSin2, fCos2;                 // about Y: the nose goes to X = 0
    float fSin3, fCos3;                 // about Z: the right side goes to Y = 0
    float fAbsY = psState->m_vUnk088.y > 0.0f ? psState->m_vUnk088.y : -psState->m_vUnk088.y;
    float fAbsZ = psState->m_vUnk088.z > 0.0f ? psState->m_vUnk088.z : -psState->m_vUnk088.z;
    if (psState->m_vUnk088.y == 0.0f)
    {
        fSin1 = 0.0f;
        if (psState->m_vUnk088.z < 0.0f)
            fCos1 = -1.0f;
        else
            fCos1 = 1.0f;
    }
    else if (psState->m_vUnk088.z == 0.0f)
    {
        fCos1 = 0.0f;
        if (psState->m_vUnk088.y > 0.0f)
            fSin1 = 1.0f;
        else
            fSin1 = -1.0f;
    }
    else if (psState->m_vUnk088.y > 0.0f)
    {
        fA = (float)atan2(fAbsY, fAbsZ);
        fSin1 = (float)sin(fA);
        if (psState->m_vUnk088.z > 0.0f)
            fCos1 = (float)cos(fA);
        else
            fCos1 = -(float)cos(fA);
    }
    else
    {
        fA = (float)atan2(fAbsY, fAbsZ);
        fSin1 = -(float)sin(fA);
        if (psState->m_vUnk088.z < 0.0f)
            fCos1 = -(float)cos(fA);
        else
            fCos1 = (float)cos(fA);
    }

    float fX = psState->m_vUnk088.x;
    float fZ = fCos1 * psState->m_vUnk088.z + fSin1 * psState->m_vUnk088.y;
    float fAbsX = psState->m_vUnk088.x > 0.0f ? psState->m_vUnk088.x : -psState->m_vUnk088.x;
    fAbsZ = fZ > 0.0f ? fZ : -fZ;
    if (fX == 0.0f)
    {
        fSin2 = 0.0f;
        fCos2 = 1.0f;
    }
    else if (fX > 0.0f)
    {
        if (fZ == 0.0f)
        {
            fSin2 = -1.0f;
            fCos2 = 0.0f;
        }
        else
        {
            fA = (float)atan2(fAbsX, fAbsZ);
            fSin2 = -(float)sin(fA);
            fCos2 = (float)cos(fA);
        }
    }
    else
    {
        if (fZ == 0.0f)
        {
            fSin2 = 1.0f;
            fCos2 = 0.0f;
        }
        else
        {
            fA = (float)atan2(fAbsX, fAbsZ);
            fSin2 = (float)sin(fA);
            fCos2 = (float)cos(fA);
        }
    }

    fX = fSin2 * psState->m_vUnk07c.y * fSin1 + fSin2 * fCos1 * psState->m_vUnk07c.z + fCos2 * psState->m_vUnk07c.x;
    float fY = fCos1 * psState->m_vUnk07c.y - fSin1 * psState->m_vUnk07c.z;
    fAbsX = fX > 0.0f ? fX : -fX;
    fAbsY = fY > 0.0f ? fY : -fY;
    if (fY == 0.0f)
    {
        fSin3 = 0.0f;
        if (fX > 0.0f)
            fCos3 = 1.0f;
        else
            fCos3 = -1.0f;
    }
    else if (fY > 0.0f)
    {
        if (fX == 0.0f)
        {
            fSin3 = -1.0f;
            fCos3 = 0.0f;
        }
        else
        {
            fA = (float)atan2(fAbsY, fAbsX);
            fSin3 = -(float)sin(fA);
            if (fX < 0.0f)
                fCos3 = -(float)cos(fA);
            else
                fCos3 = (float)cos(fA);
        }
    }
    else
    {
        if (fX == 0.0f)
        {
            fSin3 = 1.0f;
            fCos3 = 0.0f;
        }
        else
        {
            fA = (float)atan2(fAbsY, fAbsX);
            fSin3 = (float)sin(fA);
            if (fX < 0.0f)
                fCos3 = -(float)cos(fA);
            else
                fCos3 = (float)cos(fA);
        }
    }

    psState->m_aafUnk094[0][0] = fCos3 * fCos2;
    psState->m_aafUnk094[0][1] = fSin3 * fCos2;
    psState->m_aafUnk094[0][2] = -fSin2;
    psState->m_aafUnk094[1][0] = fCos3 * fSin2 * fSin1 - fSin3 * fCos1;
    psState->m_aafUnk094[1][1] = fSin3 * fSin2 * fSin1 + fCos3 * fCos1;
    psState->m_aafUnk094[1][2] = fCos2 * fSin1;
    psState->m_aafUnk094[2][0] = fCos3 * fSin2 * fCos1 + fSin3 * fSin1;
    psState->m_aafUnk094[2][1] = fSin3 * fSin2 * fCos1 - fCos3 * fSin1;
    psState->m_aafUnk094[2][2] = fCos2 * fCos1;
}

// Starts a shake, or makes one that runs stronger.
// FUNCTION: 0x4902e0 ?Start@CFlightEngine@@QAEXPAUSShake@@MMM@Z
void CFlightEngine::Start(SShake* psShake, float fStrength, float fRate, float fLimit)
{
    if (psShake->m_fStrength > 0.0f)
    {
        psShake->m_fStrength = fStrength;
        psShake->m_fRate = fRate;
        psShake->m_fLimit = fLimit;
    }
    else
    {
        if (fStrength > psShake->m_fStrength)
            psShake->m_fStrength = fStrength;
        if (fRate > psShake->m_fRate)
            psShake->m_fRate = fRate;
        if (fLimit < psShake->m_fLimit || psShake->m_fLimit == 0.0f)
            psShake->m_fLimit = fLimit;
    }
    psShake->m_fOffsetX = ShakeAngle(psShake->m_fStrength, -SHAKE_ANGLE, SHAKE_ANGLE);
    psShake->m_fOffsetY = ShakeAngle(psShake->m_fStrength, -SHAKE_ANGLE, SHAKE_ANGLE);
    psShake->m_fOffsetZ = ShakeAngle(psShake->m_fStrength, -SHAKE_ANGLE, SHAKE_ANGLE);
}

// The cosine of the angle between the noses of two ships.
// FUNCTION: 0x490530 ?Aim@CFlightEngine@@QAEMPAUSShipState@@0@Z
float CFlightEngine::Aim(SShipState* psFrom, SShipState* psTo)
{
    return psFrom->m_vDir.x * psTo->m_vDir.x + psFrom->m_vDir.y * psTo->m_vDir.y + psFrom->m_vDir.z * psTo->m_vDir.z;
}

// Works out the attitude from the nose and the right side, and makes the axes
// one long and square to each other.
// FUNCTION: 0x490560 ?FixAxes@CFlightEngine@@SAXPAUSShipState@@@Z
void CFlightEngine::FixAxes(SShipState* psState)
{
    float fLength;
    SShipMotion* psMotion = (SShipMotion*)&psState->m_vPos;
    psMotion->m_aafAxis[0][2] = psState->m_vDir.x;
    psMotion->m_aafAxis[1][2] = psState->m_vDir.y;
    psMotion->m_aafAxis[2][2] = psState->m_vDir.z;
    psMotion->m_aafAxis[0][0] = psState->m_vRight.x;
    psMotion->m_aafAxis[1][0] = psState->m_vRight.y;
    psMotion->m_aafAxis[2][0] = psState->m_vRight.z;

    psMotion->m_aafAxis[0][1] = psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[1][2] - psMotion->m_aafAxis[1][0] * psMotion->m_aafAxis[2][2];
    psMotion->m_aafAxis[1][1] = psMotion->m_aafAxis[0][0] * psMotion->m_aafAxis[2][2] - psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[0][2];
    psMotion->m_aafAxis[2][1] = psMotion->m_aafAxis[1][0] * psMotion->m_aafAxis[0][2] - psMotion->m_aafAxis[1][2] * psMotion->m_aafAxis[0][0];
    fLength = psMotion->m_aafAxis[0][1] * psMotion->m_aafAxis[0][1] + psMotion->m_aafAxis[1][1] * psMotion->m_aafAxis[1][1] + psMotion->m_aafAxis[2][1] * psMotion->m_aafAxis[2][1];
    if (fLength != 1.0f)
    {
        fLength = (float)sqrt(fLength);
        psMotion->m_aafAxis[0][1] /= fLength;
        psMotion->m_aafAxis[1][1] /= fLength;
        psMotion->m_aafAxis[2][1] /= fLength;
    }

    psMotion->m_aafAxis[0][0] = psMotion->m_aafAxis[1][1] * psMotion->m_aafAxis[2][2] - psMotion->m_aafAxis[1][2] * psMotion->m_aafAxis[2][1];
    psMotion->m_aafAxis[1][0] = psMotion->m_aafAxis[2][1] * psMotion->m_aafAxis[0][2] - psMotion->m_aafAxis[0][1] * psMotion->m_aafAxis[2][2];
    psMotion->m_aafAxis[2][0] = psMotion->m_aafAxis[1][2] * psMotion->m_aafAxis[0][1] - psMotion->m_aafAxis[0][2] * psMotion->m_aafAxis[1][1];
    fLength = psMotion->m_aafAxis[0][0] * psMotion->m_aafAxis[0][0] + psMotion->m_aafAxis[1][0] * psMotion->m_aafAxis[1][0] + psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[2][0];
    if (fLength != 1.0f)
    {
        fLength = (float)sqrt(fLength);
        psMotion->m_aafAxis[0][0] /= fLength;
        psMotion->m_aafAxis[1][0] /= fLength;
        psMotion->m_aafAxis[2][0] /= fLength;
    }

    psMotion->m_aafAxis[0][2] = psMotion->m_aafAxis[2][1] * psMotion->m_aafAxis[1][0] - psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[1][1];
    psMotion->m_aafAxis[1][2] = psMotion->m_aafAxis[2][0] * psMotion->m_aafAxis[0][1] - psMotion->m_aafAxis[2][1] * psMotion->m_aafAxis[0][0];
    psMotion->m_aafAxis[2][2] = psMotion->m_aafAxis[1][1] * psMotion->m_aafAxis[0][0] - psMotion->m_aafAxis[1][0] * psMotion->m_aafAxis[0][1];
    fLength = psMotion->m_aafAxis[0][2] * psMotion->m_aafAxis[0][2] + psMotion->m_aafAxis[1][2] * psMotion->m_aafAxis[1][2] + psMotion->m_aafAxis[2][2] * psMotion->m_aafAxis[2][2];
    if (fLength != 1.0f)
    {
        fLength = (float)sqrt(fLength);
        psMotion->m_aafAxis[0][2] /= fLength;
        psMotion->m_aafAxis[1][2] /= fLength;
        psMotion->m_aafAxis[2][2] /= fLength;
    }
}

// FUNCTION: 0x4907d0 ?FixAxes094@CFlightEngine@@SAXPAUSShipState@@@Z
void CFlightEngine::FixAxes094(SShipState* psState)
{
    float fLength;
    SShipMotion* psMotion = (SShipMotion*)&psState->m_vPos;
    psMotion->m_aafUnk094[0][2] = psState->m_vUnk088.x;
    psMotion->m_aafUnk094[1][2] = psState->m_vUnk088.y;
    psMotion->m_aafUnk094[2][2] = psState->m_vUnk088.z;
    psMotion->m_aafUnk094[0][0] = psState->m_vUnk07c.x;
    psMotion->m_aafUnk094[1][0] = psState->m_vUnk07c.y;
    psMotion->m_aafUnk094[2][0] = psState->m_vUnk07c.z;

    psMotion->m_aafUnk094[0][1] = psMotion->m_aafUnk094[2][0] * psMotion->m_aafUnk094[1][2] - psMotion->m_aafUnk094[1][0] * psMotion->m_aafUnk094[2][2];
    psMotion->m_aafUnk094[1][1] = psMotion->m_aafUnk094[0][0] * psMotion->m_aafUnk094[2][2] - psMotion->m_aafUnk094[2][0] * psMotion->m_aafUnk094[0][2];
    psMotion->m_aafUnk094[2][1] = psMotion->m_aafUnk094[1][0] * psMotion->m_aafUnk094[0][2] - psMotion->m_aafUnk094[1][2] * psMotion->m_aafUnk094[0][0];
    fLength = psMotion->m_aafUnk094[0][1] * psMotion->m_aafUnk094[0][1] + psMotion->m_aafUnk094[1][1] * psMotion->m_aafUnk094[1][1] + psMotion->m_aafUnk094[2][1] * psMotion->m_aafUnk094[2][1];
    if (fLength != 1.0f)
    {
        fLength = (float)sqrt(fLength);
        psMotion->m_aafUnk094[0][1] /= fLength;
        psMotion->m_aafUnk094[1][1] /= fLength;
        psMotion->m_aafUnk094[2][1] /= fLength;
    }

    psMotion->m_aafUnk094[0][0] = psMotion->m_aafUnk094[1][1] * psMotion->m_aafUnk094[2][2] - psMotion->m_aafUnk094[1][2] * psMotion->m_aafUnk094[2][1];
    psMotion->m_aafUnk094[1][0] = psMotion->m_aafUnk094[2][1] * psMotion->m_aafUnk094[0][2] - psMotion->m_aafUnk094[0][1] * psMotion->m_aafUnk094[2][2];
    psMotion->m_aafUnk094[2][0] = psMotion->m_aafUnk094[1][2] * psMotion->m_aafUnk094[0][1] - psMotion->m_aafUnk094[0][2] * psMotion->m_aafUnk094[1][1];
    fLength = psMotion->m_aafUnk094[0][0] * psMotion->m_aafUnk094[0][0] + psMotion->m_aafUnk094[1][0] * psMotion->m_aafUnk094[1][0] + psMotion->m_aafUnk094[2][0] * psMotion->m_aafUnk094[2][0];
    if (fLength != 1.0f)
    {
        fLength = (float)sqrt(fLength);
        psMotion->m_aafUnk094[0][0] /= fLength;
        psMotion->m_aafUnk094[1][0] /= fLength;
        psMotion->m_aafUnk094[2][0] /= fLength;
    }

    psMotion->m_aafUnk094[0][2] = psMotion->m_aafUnk094[2][1] * psMotion->m_aafUnk094[1][0] - psMotion->m_aafUnk094[2][0] * psMotion->m_aafUnk094[1][1];
    psMotion->m_aafUnk094[1][2] = psMotion->m_aafUnk094[2][0] * psMotion->m_aafUnk094[0][1] - psMotion->m_aafUnk094[2][1] * psMotion->m_aafUnk094[0][0];
    psMotion->m_aafUnk094[2][2] = psMotion->m_aafUnk094[1][1] * psMotion->m_aafUnk094[0][0] - psMotion->m_aafUnk094[1][0] * psMotion->m_aafUnk094[0][1];
    fLength = psMotion->m_aafUnk094[0][2] * psMotion->m_aafUnk094[0][2] + psMotion->m_aafUnk094[1][2] * psMotion->m_aafUnk094[1][2] + psMotion->m_aafUnk094[2][2] * psMotion->m_aafUnk094[2][2];
    if (fLength != 1.0f)
    {
        fLength = (float)sqrt(fLength);
        psMotion->m_aafUnk094[0][2] /= fLength;
        psMotion->m_aafUnk094[1][2] /= fLength;
        psMotion->m_aafUnk094[2][2] /= fLength;
    }
}
