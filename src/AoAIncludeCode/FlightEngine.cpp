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
static inline float DotXyz(const D3DVECTOR& rvA, const D3DVECTOR& rvB)
{
    return rvA.x * rvB.x + rvA.y * rvB.y + rvA.z * rvB.z;
}
#define SQ(a)           ((a) * (a))
#define CROSS(r, a, b)                          \
    (r).x = (b).z * (a).y - (b).y * (a).z;      \
    (r).y = (b).x * (a).z - (b).z * (a).x;      \
    (r).z = (b).y * (a).x - (b).x * (a).y

// The same with the second vector's factors first, and with the parts in the order x, z, y
#define CROSS_BA(r, a, b)                       \
    (r).x = (b).z * (a).y - (a).z * (b).y;      \
    (r).y = (b).x * (a).z - (a).x * (b).z;      \
    (r).z = (b).y * (a).x - (a).y * (b).x

#define CROSS_XZY(r, a, b)                      \
    (r).x = (a).y * (b).z - (b).y * (a).z;      \
    (r).z = (a).x * (b).y - (b).x * (a).y;      \
    (r).y = (a).z * (b).x - (b).z * (a).x

static inline float GetLenXyz(const D3DVECTOR& rvVec) { return sqrtf(SQ(rvVec.x) + (SQ(rvVec.y) + SQ(rvVec.z))); }

// The same sums with the parts apart: the original starts the sum with x (placeholder names)
static inline float DotX(const D3DVECTOR& rvA, const D3DVECTOR& rvB)
{
    return (float)(rvA.x * rvB.x) + rvA.y * rvB.y + rvA.z * rvB.z;
}

static inline float DotSum(const D3DVECTOR& rvA, const D3DVECTOR& rvB)
{
    return ((float)(rvA.x * rvB.x) + rvA.y * rvB.y) + rvA.z * rvB.z;
}

static inline float DotXyz2(const D3DVECTOR& rvA, const D3DVECTOR& rvB)
{
    return (float)(rvA.x * rvB.x) + (float)(rvA.y * rvB.y) + (float)(rvA.z * rvB.z);
}

static inline float GetLenX(const D3DVECTOR& rvVec) { return sqrtf(DotX(rvVec, rvVec)); }
static inline float GetLenXzy(const D3DVECTOR& rvVec) { return sqrtf((SQ(rvVec.x) + SQ(rvVec.z)) + SQ(rvVec.y)); }

// The lengths that the original works out in methods of the vector (placeholder names)
struct CFlightVector : public D3DVECTOR
{
    float Dot(const D3DVECTOR& rvVec) const { return x * rvVec.x + y * rvVec.y + z * rvVec.z; }
    float GetLength() const { return sqrtf(Dot(*this)); }
    float GetLengthSq() const { return x * x + y * y + z * z; }
    float GetLen() const { return sqrtf(GetLengthSq()); }
    float GetLengthSqXzy() const { return ((float)(x * x) + (float)(z * z)) + (float)(y * y); }
    float GetLenXzy() const { return sqrtf(GetLengthSqXzy()); }
    float GetSpeedSq() const { return (float)(x * x) + (float)(z * z) + (float)(y * y); }
    float GetSpeed() const { return (float)sqrt(GetSpeedSq()); }
    float DotXzy(const D3DVECTOR& rvVec) const { return (float)(x * rvVec.x) + ((float)(z * rvVec.z) + y * rvVec.y); }
    float DotZxy(const D3DVECTOR& rvVec) const { return (float)(z * rvVec.z) + ((float)(x * rvVec.x) + y * rvVec.y); }
};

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

static inline bool Same(const D3DVECTOR& rvA, const D3DVECTOR& rvB)
{
    if (rvA.x == rvB.x && rvA.y == rvB.y && rvA.z == rvB.z)
        return true;
    return false;
}

static inline bool Differs(const D3DVECTOR& rvA, const D3DVECTOR& rvB)
{
    return !Same(rvA, rvB);
}

static inline float Length(float fX, float fY, float fZ)
{
    return sqrtf((float)(fX * fX) + ((float)(fZ * fZ) + fY * fY));
}

static inline float LengthSquared(float fX, float fY, float fZ)
{
    return fX * fX + fY * fY + fZ * fZ;
}

static inline void VZero(D3DVECTOR& r) { r.x = 0.0f; r.y = 0.0f; r.z = 0.0f; }
static inline void VCopy(D3DVECTOR& r, const D3DVECTOR& a) { r.x = a.x; r.y = a.y; r.z = a.z; }
static inline void VNeg(D3DVECTOR& r, const D3DVECTOR& a) { r.x = -a.x; r.y = -a.y; r.z = -a.z; }
static inline void VAdd(D3DVECTOR& r, const D3DVECTOR& a) { r.x += a.x; r.y += a.y; r.z += a.z; }
static inline void VSub(D3DVECTOR& r, const D3DVECTOR& a) { r.x -= a.x; r.y -= a.y; r.z -= a.z; }
static inline void VMul(D3DVECTOR& r, const D3DVECTOR& a, float f) { r.x = a.x * f; r.y = a.y * f; r.z = a.z * f; }
static inline void VDiv(D3DVECTOR& r, const D3DVECTOR& a, float f) { r.x = a.x / f; r.y = a.y / f; r.z = a.z / f; }
static inline void VCross(D3DVECTOR& r, const D3DVECTOR& a, const D3DVECTOR& b) { CROSS(r, a, b); }
static inline void VCross_BA(D3DVECTOR& r, const D3DVECTOR& a, const D3DVECTOR& b) { CROSS_BA(r, a, b); }
static inline void VCross_XZY(D3DVECTOR& r, const D3DVECTOR& a, const D3DVECTOR& b) { CROSS_XZY(r, a, b); }

// Moves a ship on to the present: its speed by the controls, or toward the speed that
// the server gave, then its position, its turning and its attitude.
// FUNCTION: 0x48d430 ?ProcessKinetics@CFlightEngine@@QAEXPAUSShipState@@M_NM@Z
// NEAR MISS: 44 lines in eight places. The compiler's numbers for the y and z parts begin at 2612 here; the
// original's cross 2048 (where the sort key wraps) at vDir.y in the first cross product, so it needs some
// 565 numbers fewer, about 18 inline calls (a copy, a root or a loose sum costs 32).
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

    float fAccel = ((psState->m_wUnk10e * fTime) * psState->m_fUnk06c) * psState->m_sUnk144.m_f00;
    float fMaxSpeed = (unsigned short)psState->m_sThrottle;
    D3DVECTOR vVel(psState->m_vUnk054.x, psState->m_vUnk054.y, psState->m_vUnk054.z);
    D3DVECTOR vDir(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
    D3DVECTOR vRight(psState->m_vRight.x, psState->m_vRight.y, psState->m_vRight.z);
    D3DVECTOR vUp, vMove, vOrth;
    VCross_BA(vUp, vDir, vRight);
    float fSpeed = GetLenXyz(vVel);
    float fSlide = s_fSlidePart * fAccel;
    float fLimit = fMaxSpeed;
    float fSpeedSq;
    float fNow;
    float fPart;
    float fStep;
    float fRest;
    float fRest2;
    float fSpeedNow;
    float fGoal;
    float fDot;
    float fLength;
    float fSide;
    float fMoveSq;
    float fOrthSq;
    float fDotAhead;
    float fDotGoal;
    float fSideGoal;
    float fLengthAhead;
    float fLengthGoal;
    float fLengthPos;
    float fPartPos;
    float fPartTurn;
    bool bMoved = false;
    bool bTurned = false;
    bool bBraked = false;

    if ((dwControls & CONTROL_BRAKE) || (dwControls & CONTROL_TOO_FAST))
    {
        bBraked = true;
        fSpeedSq = DotXyz2(vVel, vVel);
        if (fSpeedSq != 0.0f)
        {
            fNow = fSpeedSq <= 0.0f ? 0.0f : (float)sqrt(fSpeedSq);
            if (fAccel < fNow)
            {
                fPart = (fNow - fAccel) / fNow;
                vVel *= fPart;
            }
            else
            {
                VZero(vVel);
            }
            VCopy(psState->m_vUnk054, vVel);
            VCopy(psState->m_vUnk0e8, psState->m_vUnk054);
        }
    }

    // (the original has the same slip in the test of the other controls)
    if (dwControls && !bBraked && ((dwControls & CONTROL_FORWARD) | CONTROL_OTHERS))
    {
        bool bMove = false;
        bool bStrafe = false;
        D3DVECTOR vMove;
        VZero(vMove);
        VZero(vOrth);
        if (dwControls & CONTROL_LEFT)
        {
            bMove = bStrafe = true;
            VNeg(vMove, vRight);
            VCopy(vOrth, vUp);
        }
        if (dwControls & CONTROL_RIGHT)
        {
            bMove = bStrafe = true;
            vMove += vRight;
            VAdd(vOrth, vUp);
        }
        if (dwControls & CONTROL_UP)
        {
            bMove = bStrafe = true;
            vMove += vUp;
            VAdd(vOrth, vRight);
        }
        if (dwControls & CONTROL_DOWN)
        {
            bMove = bStrafe = true;
            vMove -= vUp;
            VAdd(vOrth, vRight);
        }
        fMoveSq = DotSum(vMove, vMove);
        fOrthSq = DotX(vOrth, vOrth);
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
                vOrth /= fLength;
            }
            else
                g_cLog.Printf("PANIC-- CFlightEngine::2.ProcessKinetics fOrthUpSqMag [%f]", fOrthSq);
            if (fSpeed != 0.0f)
            {
                D3DVECTOR vAlong;
                VDiv(vAlong, vVel, fSpeed);
                D3DVECTOR vAside;
                VCross_XZY(vAside, vAlong, vMove);
                fLength = GetLenXyz(vAside);
                if (fLength != 0.0f)
                {
                    vOrth = vAside / fLength;
                }
            }
            fDot = DotX(vMove, vVel);
            fPart = fSlide;
            if (ABS(fDot + fSlide) > fMaxSpeed)
            {
                if (ABS(fDot) > fMaxSpeed)
                    fPart = -fSlide;
                else
                    fPart = fMaxSpeed - ABS(fDot);
                if (fDot < 0.0f)
                    fPart = -fPart;
            }
            {
                D3DVECTOR vStep;
                VMul(vStep, vMove, fPart);
                vVel += vStep;
            }
            fSpeed = ((CFlightVector&)vVel).GetLength();
        }

        bMove = false;
        VZero(vOrth);
        VZero(vMove);
        if (dwControls & CONTROL_FORWARD)
        {
            VCopy(vMove, vDir);
            VCopy(vOrth, vUp);
            bTurned = bMove = true;
        }
        if (dwControls & CONTROL_BACK)
        {
            bTurned = bMove = true;
            VSub(vMove, vDir);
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
                    VAdd(vMove, vDir);
                }
                else
                {
                    VSub(vMove, vDir);
                }
                if (psState->m_fSpeed < fMaxSpeed)
                    fLimit = psState->m_fSpeed;
            }
        }
        fPart = ((CFlightVector&)vMove).DotZxy(vMove);
        fOrthSq = DotX(vOrth, vOrth);
        if (bMove && (fPart < 0.001f || fOrthSq < 0.001f))
            bMove = false;
        bMoved |= bMove;
        if (bMove)
        {
            if (fPart > 0.0f)
            {
                fLengthAhead = (float)sqrt(fPart);
                vMove /= fLengthAhead;
            }
            else
                g_cLog.Printf("PANIC-- CFlightEngine::ProcessKinetics fMovAxisSqMag [%f]", fPart);
            if (fOrthSq > 0.0f)
            {
                fLengthAhead = (float)sqrt(fOrthSq);
                vOrth /= fLengthAhead;
            }
            else
                g_cLog.Printf("PANIC-- CFlightEngine::ProcessKinetics fOrthUpSqMag [%f]", fOrthSq);
            if (fSpeed != 0.0f)
            {
                D3DVECTOR vAlong;
                vAlong = vVel / fSpeed;
                D3DVECTOR vAside;
                VCross(vAside, vAlong, vMove);
                fLengthAhead = ((CFlightVector&)vAside).GetLength();
                if (fLengthAhead != 0.0f)
                {
                    vOrth = vAside / fLengthAhead;
                }
            }
            D3DVECTOR vDrift;
            VCross(vDrift, vOrth, vMove);
            fLengthAhead = GetLenXyz(vDrift);
            vDrift /= fLengthAhead;
            fDotAhead = DotX(vMove, vVel);
            fRest = fSpeed * fSpeed - fDotAhead * fDotAhead;
            fSide = 0.0f;
            if (fRest > 0.0f)
                fSide = (float)sqrt(fRest);
            fPart = fSide >= fAccel ? fAccel : fSide;
            if (fPart != 0.0f && !bStrafe)
            {
                if (DotXyz2(vDrift, vVel) <= 0.0f)
                {
                    vVel += vDrift * fPart;
                }
                else
                {
                    vVel -= vDrift * fPart;
                }
            }
            fPart = fAccel;
            if (ABS(fDotAhead + fAccel) > fLimit)
            {
                if (ABS(fDotAhead) > fLimit)
                    fPart = -fAccel;
                else
                    fPart = fLimit - ABS(fDotAhead);
                if (fDotAhead < 0.0f)
                    fPart = -fPart;
            }
            {
                D3DVECTOR vStep;
                vStep = vMove * fPart;
                vVel += vStep;
            }
        }
        if (bMoved)
        {
            VCopy(psState->m_vUnk054, vVel);
            VCopy(psState->m_vUnk0e8, psState->m_vUnk054);
        }
    }

    // toward the speed that the server gave
    VCopy(vVel, psState->m_vUnk054);
    D3DVECTOR vGoal(psState->m_vUnk0e8.x, psState->m_vUnk0e8.y, psState->m_vUnk0e8.z);
    bool bChange = Differs(vVel, vGoal);
    if (bChange && !bBraked)
    {
        fSpeedNow = ((CFlightVector&)vVel).GetLength();
        fGoal = ((CFlightVector&)vGoal).GetLength();
        if (fGoal != 0.0f)
        {
            VDiv(vGoal, vGoal, fGoal);
        }
        else if (fSpeedNow != 0.0f)
        {
            vGoal = vVel / fSpeedNow;
        }
        D3DVECTOR vNormal;
        VCross(vNormal, vVel, vGoal);
        fLengthGoal = ((CFlightVector&)vNormal).GetLen();
        vOrth = vNormal / fLengthGoal;
        D3DVECTOR vDrift;
        VCross(vDrift, vOrth, vGoal);
        fLengthGoal = ((CFlightVector&)vDrift).GetLenXzy();
        vDrift /= fLengthGoal;
        fDotGoal = ((CFlightVector&)vGoal).DotXzy(vVel);
        fRest2 = fSpeedNow * fSpeedNow - fDotGoal * fDotGoal;
        fSideGoal = 0.0f;
        if (fRest2 > 0.0f && ABS(fDotGoal - fSpeedNow) > 0.01f)
            fSideGoal = (float)sqrt(fRest2);
        fNow = fSideGoal >= fAccel ? fAccel : fSideGoal;
        if (fNow != 0.0f && fGoal > 0.0f)
        {
            if (((CFlightVector&)vDrift).DotXzy(vVel) <= 0.0f)
            {
                vVel += vDrift * fNow;
            }
            else
            {
                vVel -= vDrift * fNow;
            }
        }
        if (fGoal > fLimit)
            fGoal = fLimit;
        fPart = fAccel;
        if (ABS(fDotGoal + fAccel) > fGoal)
        {
            fPart = ABS(fDotGoal);
            if (fPart > fGoal)
            {
                if (fPart > fAccel)
                    fPart = fAccel;
                fPart = -fPart;
            }
            else
                fPart = fGoal - fPart;
            if (fDotGoal < 0.0f)
                fPart = -fPart;
        }
        if (fPart == 0.0f && fNow == 0.0f)
        {
            VCopy(psState->m_vUnk0e8, psState->m_vUnk054);
        }
        else
        {
            {
                D3DVECTOR vStep;
                VMul(vStep, vGoal, fPart);
                vVel += vStep;
            }
            VCopy(psState->m_vUnk054, vVel);
        }
    }
    if (bTurned || bChange || bBraked)
    {
        psState->m_fSpeed = ((CFlightVector&)vVel).GetSpeed();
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
        fLengthPos = LengthSquared(psState->m_vPos.x - psState->m_vUnk070.x, psState->m_vPos.y - psState->m_vUnk070.y,
            psState->m_vPos.z - psState->m_vUnk070.z);
        if (fLengthPos > 0.0f)
        {
            fLengthPos = (float)sqrt(fLengthPos);
            fPartPos = (1.0f - fPing) * m_fPosition;
            if ((fDist > 0.0f && fLengthPos > fDist * 0.35 + 500.0) || fLengthPos > m_fMaxPosError)
            {
                VCopy(psState->m_vPos, psState->m_vUnk070);
            }
            else
            {
                if (psState->m_vPos.x != psState->m_vUnk070.x)
                    psState->m_vPos.x += (psState->m_vUnk070.x - psState->m_vPos.x) * fPartPos;
                if (psState->m_vPos.y != psState->m_vUnk070.y)
                    psState->m_vPos.y += (psState->m_vUnk070.y - psState->m_vPos.y) * fPartPos;
                if (psState->m_vPos.z != psState->m_vUnk070.z)
                    psState->m_vPos.z += (psState->m_vUnk070.z - psState->m_vPos.z) * fPartPos;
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
        float fRateX = psState->m_usTurnUnkX;
        if ((float)fabs(psState->m_vUnk03c.x - psState->m_fTurnX) < fRateX * fTime)
            psState->m_vUnk03c.x = psState->m_fTurnX;
        else if (psState->m_vUnk03c.x > psState->m_fTurnX)
            psState->m_vUnk03c.x -= fRateX * psState->m_fUnk06c * fTime;
        else
            psState->m_vUnk03c.x += fRateX * psState->m_fUnk06c * fTime;

        float fRateY = psState->m_usTurnUnkY;
        if ((float)fabs(psState->m_vUnk03c.y - psState->m_fTurnY) < fRateY * fTime)
            psState->m_vUnk03c.y = psState->m_fTurnY;
        else if (psState->m_vUnk03c.y > psState->m_fTurnY)
            psState->m_vUnk03c.y -= fRateY * psState->m_fUnk06c * fTime;
        else
            psState->m_vUnk03c.y += fRateY * psState->m_fUnk06c * fTime;

        float fRateZ = psState->m_usTurnUnkZ;
        if ((float)fabs(psState->m_vUnk03c.z - psState->m_fTurnZ) < fRateZ * fTime)
            psState->m_vUnk03c.z = psState->m_fTurnZ;
        else if (psState->m_vUnk03c.z > psState->m_fTurnZ)
            psState->m_vUnk03c.z -= fRateZ * psState->m_fUnk06c * fTime;
        else
            psState->m_vUnk03c.z += fRateZ * psState->m_fUnk06c * fTime;
    }

    float fSwing = 0.0f;
    float fSideX = 1.0f;
    float fSideY = 0.0f;
    float fSideZ = 0.0f;
    float fNoseX = 0.0f;
    float fNoseY = 0.0f;
    float fNoseZ = 1.0f;
    float fScale = fTime * TURN_STEP;
    float fYaw = fScale * psState->m_vUnk03c.x * psState->m_sUnk144.m_f04;
    float fPitch = fScale * psState->m_vUnk03c.y * psState->m_sUnk144.m_f04;
    float fRoll = (fScale * psState->m_vUnk03c.z) * psState->m_sUnk144.m_f04;
    g_fDriftX = fYaw;
    g_fDriftY = fPitch;
    if (psState->m_sShake.m_fStrength > 0.0f)
    {
        fSwing = fTime * psState->m_sShake.m_fStrength * 3.0f;
        if (psState->m_sShake.m_fOffsetX > 0.0f)
        {
            fPitch += fSwing;
            psState->m_sShake.m_fSwingX += fSwing;
            if (psState->m_sShake.m_fSwingX > psState->m_sShake.m_fOffsetX)
                psState->m_sShake.m_fOffsetX = ShakeAngle(psState->m_sShake.m_fStrength, -SHAKE_ANGLE, 0);
        }
        else
        {
            fPitch = fPitch - fSwing;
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
        fSideX = (float)cos(fA);
        fSideY = (float)sin(fA);
    }
    if (fYaw != 0.0f)
    {
        bTurn = true;
        fNoseZ = (float)cos(fYaw);
        fNoseX = (float)sin(fYaw);
        fSideZ = -(fNoseX * fSideX);
        fSideX = fNoseZ * fSideX;
    }
    if (fPitch != 0.0f)
    {
        bTurn = true;
        fA = -fPitch;
        fCos = (float)cos(fA);
        fSin = (float)sin(fA);
        fOld = fSideY;
        fSideY = fCos * fSideY - fSin * fSideZ;
        fSideZ = fSin * fOld + fCos * fSideZ;
        fNoseY = -(fSin * fNoseZ);
        fNoseZ = fCos * fNoseZ;
    }

    bool bApart = memcmp(psState->m_aafUnk094, psState->m_aafAxis, sizeof(psState->m_aafAxis)) != 0;
    SShipMotion* psMotion = (SShipMotion*)&psState->m_vPos;
    if (bApart)
    {
        fPartTurn = m_fRotation;
        psMotion->m_aafAxis[0][0] += (psMotion->m_aafUnk094[0][0] - psMotion->m_aafAxis[0][0]) * fPartTurn;
        psMotion->m_aafAxis[1][0] += (psMotion->m_aafUnk094[1][0] - psMotion->m_aafAxis[1][0]) * fPartTurn;
        psMotion->m_aafAxis[2][0] += (psMotion->m_aafUnk094[2][0] - psMotion->m_aafAxis[2][0]) * fPartTurn;
        psMotion->m_aafAxis[0][1] += (psMotion->m_aafUnk094[0][1] - psMotion->m_aafAxis[0][1]) * fPartTurn;
        psMotion->m_aafAxis[1][1] += (psMotion->m_aafUnk094[1][1] - psMotion->m_aafAxis[1][1]) * fPartTurn;
        psMotion->m_aafAxis[2][1] += (psMotion->m_aafUnk094[2][1] - psMotion->m_aafAxis[2][1]) * fPartTurn;
        psMotion->m_aafAxis[0][2] += (psMotion->m_aafUnk094[0][2] - psMotion->m_aafAxis[0][2]) * fPartTurn;
        psMotion->m_aafAxis[1][2] += (psMotion->m_aafUnk094[1][2] - psMotion->m_aafAxis[1][2]) * fPartTurn;
        psMotion->m_aafAxis[2][2] += (psMotion->m_aafUnk094[2][2] - psMotion->m_aafAxis[2][2]) * fPartTurn;
    }
    if (bTurn || bApart)
    {
        psState->m_vRight.x = fSideX * psMotion->m_aafAxis[0][0] + fSideY * psMotion->m_aafAxis[0][1] + fSideZ * psMotion->m_aafAxis[0][2];
        psState->m_vRight.y = fSideX * psMotion->m_aafAxis[1][0] + fSideY * psMotion->m_aafAxis[1][1] + fSideZ * psMotion->m_aafAxis[1][2];
        psState->m_vRight.z = fSideX * psMotion->m_aafAxis[2][0] + fSideY * psMotion->m_aafAxis[2][1] + fSideZ * psMotion->m_aafAxis[2][2];
        psState->m_vDir.x = fNoseX * psMotion->m_aafAxis[0][0] + fNoseY * psMotion->m_aafAxis[0][1] + fNoseZ * psMotion->m_aafAxis[0][2];
        psState->m_vDir.y = fNoseX * psMotion->m_aafAxis[1][0] + fNoseY * psMotion->m_aafAxis[1][1] + fNoseZ * psMotion->m_aafAxis[1][2];
        psState->m_vDir.z = fNoseX * psMotion->m_aafAxis[2][0] + fNoseY * psMotion->m_aafAxis[2][1] + fNoseZ * psMotion->m_aafAxis[2][2];
        FixAxes(psState);
        psState->m_vUnk07c.x = fSideX * psMotion->m_aafUnk094[0][0] + fSideY * psMotion->m_aafUnk094[0][1] + fSideZ * psMotion->m_aafUnk094[0][2];
        psState->m_vUnk07c.y = fSideX * psMotion->m_aafUnk094[1][0] + fSideY * psMotion->m_aafUnk094[1][1] + fSideZ * psMotion->m_aafUnk094[1][2];
        psState->m_vUnk07c.z = fSideX * psMotion->m_aafUnk094[2][0] + fSideY * psMotion->m_aafUnk094[2][1] + fSideZ * psMotion->m_aafUnk094[2][2];
        psState->m_vUnk088.x = fNoseX * psMotion->m_aafUnk094[0][0] + fNoseY * psMotion->m_aafUnk094[0][1] + fNoseZ * psMotion->m_aafUnk094[0][2];
        psState->m_vUnk088.y = fNoseX * psMotion->m_aafUnk094[1][0] + fNoseY * psMotion->m_aafUnk094[1][1] + fNoseZ * psMotion->m_aafUnk094[1][2];
        psState->m_vUnk088.z = fNoseX * psMotion->m_aafUnk094[2][0] + fNoseY * psMotion->m_aafUnk094[2][1] + fNoseZ * psMotion->m_aafUnk094[2][2];
        FixAxes094(psState);
    }
}

// Moves the ship on by a time in milliseconds: position, turn rates, shake and attitude.
// FUNCTION: 0x48f2f0 ?Fn48f2f0@CFlightEngine@@QAEXPAUSShipState@@M@Z
void CFlightEngine::Fn48f2f0(SShipState* psState, float fTime)
{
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
    float fRightX = 1.0f;
    float fRightY = 0.0f;
    float fRightZ = 0.0f;
    float fDirX = 0.0f;
    float fDirY = 0.0f;
    float fDirZ = 1.0f;

    float fDiffX = psState->m_vUnk03c.x - psState->m_fTurnX;
    fDiffX = fDiffX > 0.0f ? fDiffX : -fDiffX;
    float fStepX = psState->m_usTurnUnkX * fTime;
    if (fDiffX < fStepX)
        psState->m_vUnk03c.x = psState->m_fTurnX;
    else if (psState->m_vUnk03c.x > psState->m_fTurnX)
        psState->m_vUnk03c.x -= fStepX;
    else
        psState->m_vUnk03c.x += fStepX;

    float fDiffY = psState->m_vUnk03c.y - psState->m_fTurnY;
    fDiffY = fDiffY > 0.0f ? fDiffY : -fDiffY;
    float fStepY = psState->m_usTurnUnkY * fTime;
    if (fDiffY < fStepY)
        psState->m_vUnk03c.y = psState->m_fTurnY;
    else if (psState->m_vUnk03c.y > psState->m_fTurnY)
        psState->m_vUnk03c.y -= fStepY;
    else
        psState->m_vUnk03c.y += fStepY;

    float fDiffZ = psState->m_vUnk03c.z - psState->m_fTurnZ;
    fDiffZ = fDiffZ > 0.0f ? fDiffZ : -fDiffZ;
    float fStepZ = psState->m_usTurnUnkZ * fTime;
    if (fDiffZ < fStepZ)
        psState->m_vUnk03c.z = psState->m_fTurnZ;
    else if (psState->m_vUnk03c.z > psState->m_fTurnZ)
        psState->m_vUnk03c.z -= fStepZ;
    else
        psState->m_vUnk03c.z += fStepZ;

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

    psState->m_vUnk07c.x = fRightX * psState->m_aafUnk094[0][0] + fRightY * psState->m_aafUnk094[0][1] + fRightZ * psState->m_aafUnk094[0][2];
    psState->m_vUnk07c.y = fRightX * psState->m_aafUnk094[1][0] + fRightY * psState->m_aafUnk094[1][1] + fRightZ * psState->m_aafUnk094[1][2];
    psState->m_vUnk07c.z = fRightX * psState->m_aafUnk094[2][0] + fRightY * psState->m_aafUnk094[2][1] + fRightZ * psState->m_aafUnk094[2][2];
    psState->m_vUnk088.x = fDirX * psState->m_aafUnk094[0][0] + fDirY * psState->m_aafUnk094[0][1] + fDirZ * psState->m_aafUnk094[0][2];
    psState->m_vUnk088.y = fDirX * psState->m_aafUnk094[1][0] + fDirY * psState->m_aafUnk094[1][1] + fDirZ * psState->m_aafUnk094[1][2];
    psState->m_vUnk088.z = fDirX * psState->m_aafUnk094[2][0] + fDirY * psState->m_aafUnk094[2][1] + fDirZ * psState->m_aafUnk094[2][2];
    Update48fef0(psState);
}

static inline float AbsFloat(float f) { return (float)fabs(f); }

// Works out the attitude matrix from the ship's nose and right side.
// FUNCTION: 0x48fba0 ?Update48fba0@CFlightEngine@@QAEXPAUSShipState@@@Z
void CFlightEngine::Update48fba0(SShipState* psState)
{
    float fSin1, fCos1;                 // about the X axis: the nose goes to Y = 0
    float fSin2, fCos2;                 // about Y: the nose goes to X = 0
    float fSin3, fCos3;                 // about Z: the right side goes to Y = 0
    float fAbsY = AbsFloat(psState->m_vDir.y);
    float fAbsZ = AbsFloat(psState->m_vDir.z);
    if (0.0f == psState->m_vDir.y)
    {
        if (0.0f > psState->m_vDir.z)
        {
            fSin1 = 0.0f;
            fCos1 = -1.0f;
        }
        else
        {
            fSin1 = 0.0f;
            fCos1 = 1.0f;
        }
    }
    else if (0.0f == psState->m_vDir.z)
    {
        fSin1 = 0.0f < psState->m_vDir.y ? 1.0f : -1.0f;
        fCos1 = 0.0f;
    }
    else if (0.0f < psState->m_vDir.y)
    {
        if (0.0f < psState->m_vDir.z)
        {
            fAbsY = (float)atan2(fAbsY, fAbsZ);
            fSin1 = (float)sin(fAbsY);
            fCos1 = (float)cos(fAbsY);
        }
        else
        {
            fAbsY = (float)atan2(fAbsY, fAbsZ);
            fSin1 = (float)sin(fAbsY);
            fCos1 = -(float)cos(fAbsY);
        }
    }
    else
    {
        if (0.0f > psState->m_vDir.z)
        {
            fAbsY = (float)atan2(fAbsY, fAbsZ);
            fSin1 = (float)-sin(fAbsY);
            fCos1 = -(float)cos(fAbsY);
        }
        else
        {
            fAbsY = (float)atan2(fAbsY, fAbsZ);
            fSin1 = (float)-sin(fAbsY);
            fCos1 = (float)cos(fAbsY);
        }
    }

    float fX = psState->m_vDir.x;
    float fZ = (float)(fCos1 * psState->m_vDir.z) + fSin1 * psState->m_vDir.y;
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
            fAbsY = (float)atan2(fAbsX, fAbsZ);
            fSin2 = -(float)sin(fAbsY);
            fCos2 = (float)cos(fAbsY);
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
            fAbsY = (float)atan2(fAbsX, fAbsZ);
            fSin2 = (float)sin(fAbsY);
            fCos2 = (float)cos(fAbsY);
        }
    }

    fX = (float)(fSin2 * psState->m_vRight.y * fSin1) + fSin2 * fCos1 * psState->m_vRight.z + fCos2 * psState->m_vRight.x;
    float fY = fCos1 * psState->m_vRight.y - fSin1 * psState->m_vRight.z;
    fAbsX = (float)fabs(fX);
    fAbsY = (float)fabs(fY);
    if (fY == 0.0f)
    {
        if (fX > 0.0f)
        {
            fSin3 = 0.0f;
            fCos3 = 1.0f;
        }
        else
        {
            fSin3 = 0.0f;
            fCos3 = -1.0f;
        }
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
            if (fX >= 0.0f)
            {
                fAbsY = (float)atan2(fAbsY, fAbsX);
                fSin3 = (float)-sin(fAbsY);
                fCos3 = (float)cos(fAbsY);
            }
            else
            {
                fAbsY = (float)atan2(fAbsY, fAbsX);
                fSin3 = (float)-sin(fAbsY);
                fCos3 = -(float)cos(fAbsY);
            }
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
            if (fX < 0.0f)
            {
                fAbsY = (float)atan2(fAbsY, fAbsX);
                fSin3 = (float)sin(fAbsY);
                fCos3 = (float)-cos(fAbsY);
            }
            else
            {
                fAbsY = (float)atan2(fAbsY, fAbsX);
                fSin3 = (float)sin(fAbsY);
                fCos3 = (float)cos(fAbsY);
            }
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
        if (psState->m_vUnk088.z < 0.0f)
        {
            fSin1 = 0.0f;
            fCos1 = -1.0f;
        }
        else
        {
            fSin1 = 0.0f;
            fCos1 = 1.0f;
        }
    }
    else if (psState->m_vUnk088.z == 0.0f)
    {
        fSin1 = psState->m_vUnk088.y > 0.0f ? 1.0f : -1.0f;
        fCos1 = 0.0f;
    }
    else if (psState->m_vUnk088.y > 0.0f)
    {
        if (psState->m_vUnk088.z <= 0.0f)
        {
            fA = (float)atan2(fAbsY, fAbsZ);
            fSin1 = (float)sin(fA);
            fCos1 = -(float)cos(fA);
        }
        else
        {
            fA = (float)atan2(fAbsY, fAbsZ);
            fSin1 = (float)sin(fA);
            fCos1 = (float)cos(fA);
        }
    }
    else
    {
        if (psState->m_vUnk088.z < 0.0f)
        {
            fA = (float)atan2(fAbsY, fAbsZ);
            fSin1 = -(float)sin(fA);
            fCos1 = (float)-cos(fA);
        }
        else
        {
            fA = (float)atan2(fAbsY, fAbsZ);
            fSin1 = -(float)sin(fA);
            fCos1 = (float)cos(fA);
        }
    }

    float fX = psState->m_vUnk088.x;
    float fZ = (float)(fCos1 * psState->m_vUnk088.z) + fSin1 * psState->m_vUnk088.y;
    float fAbsX = ABS(psState->m_vUnk088.x);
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

    fX = (float)(fSin2 * fCos1 * psState->m_vUnk07c.z) + fCos2 * psState->m_vUnk07c.x + fSin2 * psState->m_vUnk07c.y * fSin1;
    float fY = fCos1 * psState->m_vUnk07c.y - fSin1 * psState->m_vUnk07c.z;
    fAbsX = fX > 0.0f ? fX : -fX;
    fAbsY = fY > 0.0f ? fY : -fY;
    if (fY == 0.0f)
    {
        if (fX > 0.0f)
        {
            fSin3 = 0.0f;
            fCos3 = 1.0f;
        }
        else
        {
            fSin3 = 0.0f;
            fCos3 = -1.0f;
        }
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
            if (fX >= 0.0f)
            {
                fA = (float)atan2(fAbsY, fAbsX);
                fSin3 = (float)-sin(fA);
                fCos3 = (float)cos(fA);
            }
            else
            {
                fA = (float)atan2(fAbsY, fAbsX);
                fSin3 = (float)-sin(fA);
                fCos3 = -(float)cos(fA);
            }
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
            if (fX < 0.0f)
            {
                fA = (float)atan2(fAbsY, fAbsX);
                fSin3 = (float)sin(fA);
                fCos3 = -(float)cos(fA);
            }
            else
            {
                fA = (float)atan2(fAbsY, fAbsX);
                fSin3 = (float)sin(fA);
                fCos3 = (float)cos(fA);
            }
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
