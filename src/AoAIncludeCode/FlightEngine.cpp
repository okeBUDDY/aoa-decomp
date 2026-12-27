// CFlightEngine, which also predicts how ships move (0x48d430-0x490b00; the original's
// file and names are unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "LogFile.hpp"
#include "Random.hpp"
#include "AoAGame.h"
#include "GfxMatrix.hpp"

extern CRandom* g_pcRandom;        // 0x5e34ec

#define SHAKE_ANGLE     45                  // degrees at full strength
#define DEGREE          0.01745329252f
#define TURN_STEP       0.0031f             // a turn rate's unit in radians per second

// An angle between two bounds in degrees, for a shake of some strength.
static inline int RandBetween(int iFrom, int iTo) { return (int)((iTo - iFrom + 1) * g_pcRandom->Ran1() + iFrom); }
static inline float ShakeAngle(float fStrength, int iFrom, int iTo)
{
    int iAngle = RandBetween(iFrom, iTo);
    return iAngle * fStrength * DEGREE;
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
static inline float SumSq(const D3DVECTOR& rvVec) { return SQ(rvVec.x) + SQ(rvVec.y) + SQ(rvVec.z); }
static inline float GetLenXyz(const D3DVECTOR& rvVec) { return sqrtf(SumSq(rvVec)); }

// What a ship's state keeps from its position on. (The original works on the axes
// through a pointer to something before them; which part of the state is a guess.)
struct SShipMotion
{
    D3DVECTOR m_avVectors[5];           // position, turning, velocity
    float     m_fUnk;
    D3DVECTOR m_vServerPos;
    D3DVECTOR m_vRight;                 // as the server sent them
    D3DVECTOR m_vDir;
    float     m_aafServerAxis[3][3];
    float     m_aafAxis[3][3];
};

// FUNCTION: AOA_2_8_0 0x48d3e0
CFlightEngine::CFlightEngine()
{
    m_fRotation = 0.1f;
    m_fPosition = 0.02f;
    m_fMaxPosError = 4500.0f;
    m_fSkewDivisor = 4.0f;
    m_bUnk1c = false;
    m_bUnk1d = false;
}

// FUNCTION: AOA_2_8_0 0x48d410
void CFlightEngine::SetCorrection(SCorrection sCorrection)
{
    m_fRotation = sCorrection.m_fRotation;
    m_fPosition = sCorrection.m_fPosition;
    m_fMaxPosError = sCorrection.m_fMaxPosError;
    m_fSkewDivisor = sCorrection.m_fSkewDivisor;
}

// GLOBAL: AOA_2_8_0 0x5e3934
float g_fDriftX = 0.0f;                 // angle the mouse look recentres by
// GLOBAL: AOA_2_8_0 0x5e3938
float g_fDriftY = 0.0f;

// GLOBAL: AOA_2_8_0 0x5ceb4c
static float s_fSlidePart = 0.2f;       // of the acceleration, to the sides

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

static inline void VZero(D3DVECTOR& r) { r.x = 0.0f; r.y = 0.0f; r.z = 0.0f; }
static inline void VClear(D3DVECTOR& r) { r.x = r.y = r.z = 0.0f; }
static inline void VCopy(D3DVECTOR& r, const D3DVECTOR& a) { r.x = a.x; r.y = a.y; r.z = a.z; }
static inline void VDiv(D3DVECTOR& r, const D3DVECTOR& a, float f) { r.x = a.x / f; r.y = a.y / f; r.z = a.z / f; }

static inline void VCross(D3DVECTOR& r, const D3DVECTOR& a, const D3DVECTOR& b)
{
    r.x = b.z * a.y - b.y * a.z;
    r.y = b.x * a.z - b.z * a.x;
    r.z = b.y * a.x - b.x * a.y;
}

static inline CVector operator/(const CVector& rvVec, float fScale)
{
    CVector vResult;
    vResult.Set(rvVec.x / fScale, rvVec.y / fScale, rvVec.z / fScale);
    return vResult;
}

static inline float Abs(float f)
{
    return f > 0.0f ? f : -f;
}

// The part of a speed across a direction, from the whole speed and the part along it
static inline float GetSide(float fSpeed, float fAlong)
{
    float fRest = fSpeed * fSpeed - fAlong * fAlong;
    float fSide = 0.0f;
    if (fRest > 0.0f)
        fSide = (float)sqrt(fRest);
    return fSide;
}

// Brings the ship's place nearer to the server's
static inline void NearServer(SShipState* psState, float fPart)
{
    if (psState->m_vPos.x != psState->m_vServerPos.x)
        psState->m_vPos.x += (psState->m_vServerPos.x - psState->m_vPos.x) * fPart;
    if (psState->m_vPos.y != psState->m_vServerPos.y)
        psState->m_vPos.y += (psState->m_vServerPos.y - psState->m_vPos.y) * fPart;
    if (psState->m_vPos.z != psState->m_vServerPos.z)
        psState->m_vPos.z += (psState->m_vServerPos.z - psState->m_vPos.z) * fPart;
}

// Takes the ship's speed for the server's
static inline void KeepServerSpeed(SShipState* psState)
{
    psState->m_vWantVelocity.x = psState->m_vVelocity.x;
    psState->m_vWantVelocity.y = psState->m_vVelocity.y;
    psState->m_vWantVelocity.z = psState->m_vVelocity.z;
}

// The same, but nothing where the ship flies straight along the direction
static inline float GetSideOf(float fSpeed, float fAlong)
{
    float fRest = fSpeed * fSpeed - fAlong * fAlong;
    float fSide = 0.0f;
    if (fRest > 0.0f && Abs(fAlong - fSpeed) > 0.01f)
        fSide = (float)sqrt(fRest);
    return fSide;
}

// Rocks the ship for a while after a hit
static inline void Shake(SShipState* psState, float fTime, float& fPitch, float& fYaw, float& fRoll)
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

// A square root that takes nothing below zero
static inline float RootOf(float f)
{
    float fRoot = f <= 0.0f ? 0.0f : (float)sqrt(f);
    return fRoot;
}

// Moves a ship on to the present: its speed by the controls, or toward the speed that
// the server gave, then its position, its turning and its attitude.
// FUNCTION: AOA_2_8_0 0x48d430
// ?ProcessKinetics@CFlightEngine@@QAEXPAUSShipState@@M_NM@Z
void CFlightEngine::ProcessKinetics(SShipState* psState, float fPing, bool bMode, float fDist)
{
    float fA;
    float fSin;
    float fCos;
    float fOld;
    if (fPing > 900.0f)
        fPing = 0.9f;
    else if (fPing < 50.0f)
        fPing = 0.05f;
    else
        fPing /= 1000.0f;

    DWORD dwNow = g_cFrameStats.m_dwTime;
    float fTime;
    if (psState->m_dwTime)
        fTime = (dwNow - psState->m_dwTime) / 1000.0f;
    else
        fTime = 0.0f;
    psState->m_dwTime = dwNow;

    DWORD dwControls = psState->m_dwControls;
    if (!dwControls
        && psState->m_vVelocity.x == 0.0f
        && psState->m_vVelocity.y == 0.0f
        && psState->m_vVelocity.z == 0.0f
        && psState->m_vWantVelocity.x == 0.0f
        && psState->m_vWantVelocity.y == 0.0f
        && psState->m_vWantVelocity.z == 0.0f
        && psState->m_fTurnY == 0.0f
        && psState->m_fTurnX == 0.0f
        && psState->m_fTurnZ == 0.0f
        && psState->m_vTurnNow.y == 0.0f
        && psState->m_vTurnNow.x == 0.0f
        && psState->m_vTurnNow.z == 0.0f
        && psState->m_sShake.m_fStrength == 0.0f)
        return;

    float fAccel = ((psState->m_wAccel * fTime) * psState->m_fEnginePower) * psState->m_sFlightScale.m_fAccel;
    float fMaxSpeed = (unsigned short)psState->m_sThrottle;
    CVector vVel(psState->m_vVelocity.x, psState->m_vVelocity.y, psState->m_vVelocity.z);
    CVector vDir(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
    CVector vRight(psState->m_vRight.x, psState->m_vRight.y, psState->m_vRight.z);
    CVector vUp;
    vUp.Set(0.0f, 0.0f, 0.0f);
    CVector vAside;
    vAside.x = vAside.y = vAside.z = 0.0f;
    CVector vOrth;
    VCross(vUp, vDir, vRight);
    float fSpeed = vVel.GetLenRoot();
    float fLimit = fMaxSpeed;
    float fSlide = s_fSlidePart * fAccel;
    float fSpeedSq;
    float fNow;
    float fPart;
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
        fSpeedSq = vVel.Dot(vVel);
        if (fSpeedSq != 0.0f)
        {
            fNow = RootOf(fSpeedSq);
            if (fAccel < fNow)
            {
                float fKeep = (fNow - fAccel) / fNow;
                vVel.x *= fKeep;
                vVel.y *= fKeep;
                vVel.z *= fKeep;
            }
            else
            {
                vVel.Set(0.0f, 0.0f, 0.0f);
            }
            VCopy(psState->m_vVelocity, vVel);
            KeepServerSpeed(psState);
        }
    }

    // (the original has the same slip in the test of the other controls)
    if (dwControls && !bBraked && ((dwControls & CONTROL_FORWARD) | CONTROL_OTHERS))
    {
        bool bMove = false;
        bool bStrafe = false;
        CVector vAlong;
        VZero(vAlong);
        CVector vOrth;
        CVector vMove;
        VClear(vMove);                  // (cleared twice: with one of the two the operands
        vMove.Clear();                  // of a later sum change places)
        vOrth.Clear();
        if (dwControls & CONTROL_LEFT)
        {
            bMove = bStrafe = true;
            vMove.Set(-vRight.x, -vRight.y, -vRight.z);
            VCopy(vOrth, vUp);
        }
        if (dwControls & CONTROL_RIGHT)
        {
            bMove = bStrafe = true;
            vMove += vRight;
            vOrth += vUp;
        }
        if (dwControls & CONTROL_UP)
        {
            bStrafe = true; bMove = true;
            vMove += vUp;
            vOrth += vRight;
        }
        if (dwControls & CONTROL_DOWN)
        {
            bMove = bStrafe = true;
            vMove -= vUp;
            vOrth += vRight;
        }
        fMoveSq = DotXyz(vMove, vMove);
        fOrthSq = DotXyz(vOrth, vOrth);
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
                VDiv(vAlong, vVel, fSpeed);
                CVector vAside;
                vAside.Clear();
                vAside.Cross(vAlong, vMove);
                fLength = vAside.GetLenDot();
                if (fLength != 0.0f)
                {
                    vOrth = vAside / fLength;
                }
            }
            fDot = DotProduct(vMove, vVel);
            fPart = fSlide;
            if (Abs(fDot + fSlide) > fMaxSpeed)
            {
                if (Abs(fDot) > fMaxSpeed)
                    fPart = -fSlide;
                else
                    fPart = fMaxSpeed - Abs(fDot);
                if (fDot < 0.0f)
                    fPart = -fPart;
            }
            vVel += vMove * fPart;
            fSpeed = vVel.GetLenRoot();
        }

        bMove = false;
        vOrth.Set(0.0f, 0.0f, 0.0f);
        vMove.Clear();
        if (dwControls & CONTROL_FORWARD)
        {
            VCopy(vMove, vDir);
            VCopy(vOrth, vUp);
            bTurned = bMove = true;
        }
        if (dwControls & CONTROL_BACK)
        {
            bMove = true; bTurned = true;
            vMove -= vDir;
            vOrth += vUp;
        }
        if (dwControls & CONTROL_HOLD)
        {
            vOrth += vUp;
            if (!bMove && !(dwControls & CONTROL_BRAKE))
            {
                bMove = true;
                if ((float)(int)psState->m_dwDirection > 0.0f)
                {
                    vMove += vDir;
                }
                else
                {
                    vMove -= vDir;
                }
                if (psState->m_fSpeed < fMaxSpeed)
                    fLimit = psState->m_fSpeed;
            }
        }
        fPart = DotXyz(vMove, vMove);
        fOrthSq = DotProduct(vOrth, vOrth);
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
                CVector vAlong = vVel / fSpeed;
                vAside.Cross(vAlong, vMove);
                fLengthAhead = GetLenXyz(vAside);
                if (fLengthAhead != 0.0f)
                {
                    vOrth = vAside / fLengthAhead;
                }
            }
            CVector vDrift;
            VCross(vDrift, vOrth, vMove);
            fLengthAhead = vDrift.GetLenDot();
            vDrift /= fLengthAhead;
            fDotAhead = DotXyz(vMove, vVel);
            fSide = GetSide(fSpeed, fDotAhead);
            if (fSide >= fAccel)
                fPart = fAccel;
            else
                fPart = fSide;
            if (fPart != 0.0f && !bStrafe)
            {
                if (vVel.Dot(vDrift) <= 0.0f)
                {
                    vVel += vDrift * fPart;
                }
                else
                {
                    CVector vStep;
                    vStep = vDrift * fPart;
                    vVel -= vStep;
                }
            }
            fPart = fAccel;
            if (Abs(fDotAhead + fAccel) > fLimit)
            {
                if (Abs(fDotAhead) > fLimit)
                    fPart = -fAccel;
                else
                    fPart = fLimit - Abs(fDotAhead);
                if (fDotAhead < 0.0f)
                    fPart = -fPart;
            }
            vVel += vMove * fPart;
        }
        if (bMoved)
        {
            VCopy(psState->m_vVelocity, vVel);
            VCopy(psState->m_vWantVelocity, psState->m_vVelocity);
        }
    }

    // toward the speed that the server gave
    vVel.Set(psState->m_vVelocity.x, psState->m_vVelocity.y, psState->m_vVelocity.z);
    CVector vGoal(psState->m_vWantVelocity.x, psState->m_vWantVelocity.y, psState->m_vWantVelocity.z);
    bool bChange = Differs(vVel, vGoal);
    if (bChange && !bBraked)
    {
        fSpeedNow = GetLenXyz(vVel);
        fGoal = GetLenXyz(vGoal);
        if (fGoal != 0.0f)
        {
            VDiv(vGoal, vGoal, fGoal);
        }
        else if (fSpeedNow != 0.0f)
        {
            vGoal = vVel / fSpeedNow;
        }
        CVector vNormal;
        vNormal.Cross(vVel, vGoal);
        fLengthGoal = GetLenXyz(vNormal);
        vOrth = vNormal / fLengthGoal;
        CVector vDrift;
        VCross(vDrift, vOrth, vGoal);
        fLengthGoal = GetLenXyz(vDrift);
        vDrift /= fLengthGoal;
        fDotGoal = vGoal.Dot(vVel);
        fSideGoal = GetSideOf(fSpeedNow, fDotGoal);
        if (fSideGoal >= fAccel)
            fNow = fAccel;
        else
            fNow = fSideGoal;
        if (fNow != 0.0f && fGoal > 0.0f)
        {
            if (vDrift.Dot(vVel) <= 0.0f)
            {
                vVel += vDrift * fNow;
            }
            else
                vVel -= vDrift * fNow;
        }
        if (fGoal > fLimit)
            fGoal = fLimit;
        fPart = fAccel;
        if (ABS(fDotGoal + fAccel) > fGoal)
        {
            fPart = Abs(fDotGoal);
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
            psState->m_vWantVelocity.x = psState->m_vVelocity.x;
            psState->m_vWantVelocity.y = psState->m_vVelocity.y;
            psState->m_vWantVelocity.z = psState->m_vVelocity.z;
        }
        else
        {
            vVel += vGoal * fPart;
            psState->m_vVelocity.x = vVel.x;
            psState->m_vVelocity.y = vVel.y;
            psState->m_vVelocity.z = vVel.z;
        }
    }
    if (bTurned || bChange || bBraked)
    {
        float& rfSpeed = psState->m_fSpeed;
        rfSpeed = vVel.GetLen();
        psState->m_dwDirection = 1;
    }

    if (psState->m_vVelocity.x != 0.0f)
    {
        float fMove = fTime * psState->m_vVelocity.x;
        psState->m_vPos.x += fMove;
        psState->m_vServerPos.x += fMove;
    }
    if (psState->m_vVelocity.y != 0.0f)
    {
        float fMove = fTime * psState->m_vVelocity.y;
        psState->m_vPos.y += fMove;
        psState->m_vServerPos.y += fMove;
    }
    if (psState->m_vVelocity.z != 0.0f)
    {
        float fMove = fTime * psState->m_vVelocity.z;
        psState->m_vPos.z += fMove;
        psState->m_vServerPos.z += fMove;
    }
    if (!bMode)
    {
        fLengthPos = SQ(psState->m_vPos.x - psState->m_vServerPos.x) + SQ(psState->m_vPos.y - psState->m_vServerPos.y) + SQ(psState->m_vPos.z - psState->m_vServerPos.z);
        if (fLengthPos > 0.0f)
        {
            fLengthPos = (float)sqrt(fLengthPos);
            fPartPos = (1.0f - fPing) * m_fPosition;
            if ((fDist > 0.0f && fLengthPos > fDist * 0.35 + 500.0) || fLengthPos > m_fMaxPosError)
            {
                psState->m_vPos.x = psState->m_vServerPos.x;
                psState->m_vPos.y = psState->m_vServerPos.y;
                psState->m_vPos.z = psState->m_vServerPos.z;
            }
            else
            {
                NearServer(psState, fPartPos);
            }
        }
    }
    else
    {
        NearServer(psState, 0.005f);
    }

    if ((float)sqrt((float)SQ(psState->m_vVelocity.x) + ((float)SQ(psState->m_vVelocity.z) + SQ(psState->m_vVelocity.y))) > fMaxSpeed && !bMode)
        psState->m_dwControls |= CONTROL_TOO_FAST;
    else
        psState->m_dwControls &= ~CONTROL_TOO_FAST;

    if (psState->m_dwCollisionEnd < dwNow && !(dwControls & CONTROL_KEEP_TURN))
    {
        float fRateX = psState->m_usTurnAccelX;
        if ((float)fabs(psState->m_vTurnNow.x - psState->m_fTurnX) < fRateX * fTime)
            psState->m_vTurnNow.x = psState->m_fTurnX;
        else if (psState->m_vTurnNow.x > psState->m_fTurnX)
            psState->m_vTurnNow.x -= fRateX * psState->m_fEnginePower * fTime;
        else
            psState->m_vTurnNow.x += fRateX * psState->m_fEnginePower * fTime;

        float fRateY = psState->m_usTurnAccelY;
        if ((float)fabs(psState->m_vTurnNow.y - psState->m_fTurnY) < fRateY * fTime)
            psState->m_vTurnNow.y = psState->m_fTurnY;
        else if (psState->m_vTurnNow.y > psState->m_fTurnY)
            psState->m_vTurnNow.y -= fRateY * psState->m_fEnginePower * fTime;
        else
            psState->m_vTurnNow.y += fRateY * psState->m_fEnginePower * fTime;

        float fRateZ = psState->m_usTurnAccelZ;
        if ((float)fabs(psState->m_vTurnNow.z - psState->m_fTurnZ) < fRateZ * fTime)
            psState->m_vTurnNow.z = psState->m_fTurnZ;
        else if (psState->m_vTurnNow.z > psState->m_fTurnZ)
            psState->m_vTurnNow.z -= fRateZ * psState->m_fEnginePower * fTime;
        else
            psState->m_vTurnNow.z += fRateZ * psState->m_fEnginePower * fTime;
    }

    float fSideX = 1.0f;
    float fSideY = 0.0f;
    float fSideZ = 0.0f;
    float fNoseX = 0.0f;
    float fNoseY = 0.0f;
    float fNoseZ = 1.0f;
    float fScale = fTime * TURN_STEP;
    float fYaw = fScale * psState->m_vTurnNow.x * psState->m_sFlightScale.m_fTurn;
    float fPitch = fScale * psState->m_vTurnNow.y * psState->m_sFlightScale.m_fTurn;
    float fRoll = (fScale * psState->m_vTurnNow.z) * psState->m_sFlightScale.m_fTurn;
    g_fDriftX = fYaw;
    g_fDriftY = fPitch;
    if (psState->m_sShake.m_fStrength > 0.0f)
    {
        Shake(psState, fTime, fPitch, fYaw, fRoll);
    }
    bool bTurn = false;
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

    bool bApart = memcmp(psState->m_aafServerAxis, psState->m_aafAxis, sizeof(psState->m_aafAxis)) != 0;
    SShipMotion* psMotion = (SShipMotion*)&psState->m_vPos;
    if (bApart)
    {
        fPartTurn = m_fRotation;
        psMotion->m_aafAxis[0][0] += (psMotion->m_aafServerAxis[0][0] - psMotion->m_aafAxis[0][0]) * fPartTurn;
        psMotion->m_aafAxis[1][0] += (psMotion->m_aafServerAxis[1][0] - psMotion->m_aafAxis[1][0]) * fPartTurn;
        psMotion->m_aafAxis[2][0] += (psMotion->m_aafServerAxis[2][0] - psMotion->m_aafAxis[2][0]) * fPartTurn;
        psMotion->m_aafAxis[0][1] += (psMotion->m_aafServerAxis[0][1] - psMotion->m_aafAxis[0][1]) * fPartTurn;
        psMotion->m_aafAxis[1][1] += (psMotion->m_aafServerAxis[1][1] - psMotion->m_aafAxis[1][1]) * fPartTurn;
        psMotion->m_aafAxis[2][1] += (psMotion->m_aafServerAxis[2][1] - psMotion->m_aafAxis[2][1]) * fPartTurn;
        psMotion->m_aafAxis[0][2] += (psMotion->m_aafServerAxis[0][2] - psMotion->m_aafAxis[0][2]) * fPartTurn;
        psMotion->m_aafAxis[1][2] += (psMotion->m_aafServerAxis[1][2] - psMotion->m_aafAxis[1][2]) * fPartTurn;
        psMotion->m_aafAxis[2][2] += (psMotion->m_aafServerAxis[2][2] - psMotion->m_aafAxis[2][2]) * fPartTurn;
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
        psState->m_vServerRight.x = fSideX * psMotion->m_aafServerAxis[0][0] + fSideY * psMotion->m_aafServerAxis[0][1] + fSideZ * psMotion->m_aafServerAxis[0][2];
        psState->m_vServerRight.y = fSideX * psMotion->m_aafServerAxis[1][0] + fSideY * psMotion->m_aafServerAxis[1][1] + fSideZ * psMotion->m_aafServerAxis[1][2];
        psState->m_vServerRight.z = fSideX * psMotion->m_aafServerAxis[2][0] + fSideY * psMotion->m_aafServerAxis[2][1] + fSideZ * psMotion->m_aafServerAxis[2][2];
        psState->m_vServerDir.x = fNoseX * psMotion->m_aafServerAxis[0][0] + fNoseY * psMotion->m_aafServerAxis[0][1] + fNoseZ * psMotion->m_aafServerAxis[0][2];
        psState->m_vServerDir.y = fNoseX * psMotion->m_aafServerAxis[1][0] + fNoseY * psMotion->m_aafServerAxis[1][1] + fNoseZ * psMotion->m_aafServerAxis[1][2];
        psState->m_vServerDir.z = fNoseX * psMotion->m_aafServerAxis[2][0] + fNoseY * psMotion->m_aafServerAxis[2][1] + fNoseZ * psMotion->m_aafServerAxis[2][2];
        FixServerAxes(psState);
    }
}

// Moves the ship on by a time in milliseconds: position, turn rates, shake and attitude.
// FUNCTION: AOA_2_8_0 0x48f2f0
// ?Advance@CFlightEngine@@QAEXPAUSShipState@@M@Z
void CFlightEngine::Advance(SShipState* psState, float fTime)
{
    fTime /= 1000.0f;
    float fMove = psState->m_vVelocity.x * fTime;
    psState->m_vPos.x += fMove;
    psState->m_vServerPos.x += fMove;
    fMove = psState->m_vVelocity.y * fTime;
    psState->m_vPos.y += fMove;
    psState->m_vServerPos.y += fMove;
    fMove = psState->m_vVelocity.z * fTime;
    psState->m_vPos.z += fMove;
    psState->m_vServerPos.z += fMove;
    float fRightX = 1.0f;
    float fRightY = 0.0f;
    float fRightZ = 0.0f;
    float fDirX = 0.0f;
    float fDirY = 0.0f;
    float fDirZ = 1.0f;

    float fDiffX = psState->m_vTurnNow.x - psState->m_fTurnX;
    fDiffX = fDiffX > 0.0f ? fDiffX : -fDiffX;
    float fStepX = psState->m_usTurnAccelX * fTime;
    if (fDiffX < fStepX)
        psState->m_vTurnNow.x = psState->m_fTurnX;
    else if (psState->m_vTurnNow.x > psState->m_fTurnX)
        psState->m_vTurnNow.x -= fStepX;
    else
        psState->m_vTurnNow.x += fStepX;

    float fDiffY = psState->m_vTurnNow.y - psState->m_fTurnY;
    fDiffY = fDiffY > 0.0f ? fDiffY : -fDiffY;
    float fStepY = psState->m_usTurnAccelY * fTime;
    if (fDiffY < fStepY)
        psState->m_vTurnNow.y = psState->m_fTurnY;
    else if (psState->m_vTurnNow.y > psState->m_fTurnY)
        psState->m_vTurnNow.y -= fStepY;
    else
        psState->m_vTurnNow.y += fStepY;

    float fDiffZ = psState->m_vTurnNow.z - psState->m_fTurnZ;
    fDiffZ = fDiffZ > 0.0f ? fDiffZ : -fDiffZ;
    float fStepZ = psState->m_usTurnAccelZ * fTime;
    if (fDiffZ < fStepZ)
        psState->m_vTurnNow.z = psState->m_fTurnZ;
    else if (psState->m_vTurnNow.z > psState->m_fTurnZ)
        psState->m_vTurnNow.z -= fStepZ;
    else
        psState->m_vTurnNow.z += fStepZ;

    float fScale = fTime * TURN_STEP;
    float fPitch = fScale * psState->m_vTurnNow.y;
    float fYaw = fScale * psState->m_vTurnNow.x;
    float fRoll = fScale * psState->m_vTurnNow.z;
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

    psState->m_vServerRight.x = fRightX * psState->m_aafServerAxis[0][0] + fRightY * psState->m_aafServerAxis[0][1] + fRightZ * psState->m_aafServerAxis[0][2];
    psState->m_vServerRight.y = fRightX * psState->m_aafServerAxis[1][0] + fRightY * psState->m_aafServerAxis[1][1] + fRightZ * psState->m_aafServerAxis[1][2];
    psState->m_vServerRight.z = fRightX * psState->m_aafServerAxis[2][0] + fRightY * psState->m_aafServerAxis[2][1] + fRightZ * psState->m_aafServerAxis[2][2];
    psState->m_vServerDir.x = fDirX * psState->m_aafServerAxis[0][0] + fDirY * psState->m_aafServerAxis[0][1] + fDirZ * psState->m_aafServerAxis[0][2];
    psState->m_vServerDir.y = fDirX * psState->m_aafServerAxis[1][0] + fDirY * psState->m_aafServerAxis[1][1] + fDirZ * psState->m_aafServerAxis[1][2];
    psState->m_vServerDir.z = fDirX * psState->m_aafServerAxis[2][0] + fDirY * psState->m_aafServerAxis[2][1] + fDirZ * psState->m_aafServerAxis[2][2];
    UpdateServerAxes(psState);
}

static inline float AbsFloat(float f) { return (float)fabs(f); }

// Works out the attitude matrix from the ship's nose and right side.
// FUNCTION: AOA_2_8_0 0x48fba0
// ?UpdateAxes@CFlightEngine@@QAEXPAUSShipState@@@Z
void CFlightEngine::UpdateAxes(SShipState* psState)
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

// The same for the nose and right side that the server sent.
// FUNCTION: AOA_2_8_0 0x48fef0
// ?UpdateServerAxes@CFlightEngine@@QAEXPAUSShipState@@@Z
void CFlightEngine::UpdateServerAxes(SShipState* psState)
{
    float fA;
    float fSin1, fCos1;                 // about the X axis: the nose goes to Y = 0
    float fSin2, fCos2;                 // about Y: the nose goes to X = 0
    float fSin3, fCos3;                 // about Z: the right side goes to Y = 0
    float fAbsY = psState->m_vServerDir.y > 0.0f ? psState->m_vServerDir.y : -psState->m_vServerDir.y;
    float fAbsZ = psState->m_vServerDir.z > 0.0f ? psState->m_vServerDir.z : -psState->m_vServerDir.z;
    if (psState->m_vServerDir.y == 0.0f)
    {
        if (psState->m_vServerDir.z < 0.0f)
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
    else if (psState->m_vServerDir.z == 0.0f)
    {
        fSin1 = psState->m_vServerDir.y > 0.0f ? 1.0f : -1.0f;
        fCos1 = 0.0f;
    }
    else if (psState->m_vServerDir.y > 0.0f)
    {
        if (psState->m_vServerDir.z <= 0.0f)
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
        if (psState->m_vServerDir.z < 0.0f)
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

    float fX = psState->m_vServerDir.x;
    float fZ = (float)(fCos1 * psState->m_vServerDir.z) + fSin1 * psState->m_vServerDir.y;
    float fAbsX = ABS(psState->m_vServerDir.x);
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

    fX = (float)(fSin2 * fCos1 * psState->m_vServerRight.z) + fCos2 * psState->m_vServerRight.x + fSin2 * psState->m_vServerRight.y * fSin1;
    float fY = fCos1 * psState->m_vServerRight.y - fSin1 * psState->m_vServerRight.z;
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

    psState->m_aafServerAxis[0][0] = fCos3 * fCos2;
    psState->m_aafServerAxis[0][1] = fSin3 * fCos2;
    psState->m_aafServerAxis[0][2] = -fSin2;
    psState->m_aafServerAxis[1][0] = fCos3 * fSin2 * fSin1 - fSin3 * fCos1;
    psState->m_aafServerAxis[1][1] = fSin3 * fSin2 * fSin1 + fCos3 * fCos1;
    psState->m_aafServerAxis[1][2] = fCos2 * fSin1;
    psState->m_aafServerAxis[2][0] = fCos3 * fSin2 * fCos1 + fSin3 * fSin1;
    psState->m_aafServerAxis[2][1] = fSin3 * fSin2 * fCos1 - fCos3 * fSin1;
    psState->m_aafServerAxis[2][2] = fCos2 * fCos1;
}

// Starts a shake, or makes one that runs stronger.
// FUNCTION: AOA_2_8_0 0x4902e0
// ?Start@CFlightEngine@@QAEXPAUSShake@@MMM@Z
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
// FUNCTION: AOA_2_8_0 0x490530
// ?Aim@CFlightEngine@@QAEMPAUSShipState@@0@Z
float CFlightEngine::Aim(SShipState* psFrom, SShipState* psTo)
{
    return psFrom->m_vDir.x * psTo->m_vDir.x + psFrom->m_vDir.y * psTo->m_vDir.y + psFrom->m_vDir.z * psTo->m_vDir.z;
}

// Works out the attitude from the nose and the right side, and makes the axes
// one long and square to each other.
// FUNCTION: AOA_2_8_0 0x490560
// ?FixAxes@CFlightEngine@@SAXPAUSShipState@@@Z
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

// FUNCTION: AOA_2_8_0 0x4907d0
// ?FixServerAxes@CFlightEngine@@SAXPAUSShipState@@@Z
void CFlightEngine::FixServerAxes(SShipState* psState)
{
    float fLength;
    SShipMotion* psMotion = (SShipMotion*)&psState->m_vPos;
    psMotion->m_aafServerAxis[0][2] = psState->m_vServerDir.x;
    psMotion->m_aafServerAxis[1][2] = psState->m_vServerDir.y;
    psMotion->m_aafServerAxis[2][2] = psState->m_vServerDir.z;
    psMotion->m_aafServerAxis[0][0] = psState->m_vServerRight.x;
    psMotion->m_aafServerAxis[1][0] = psState->m_vServerRight.y;
    psMotion->m_aafServerAxis[2][0] = psState->m_vServerRight.z;

    psMotion->m_aafServerAxis[0][1] = psMotion->m_aafServerAxis[2][0] * psMotion->m_aafServerAxis[1][2] - psMotion->m_aafServerAxis[1][0] * psMotion->m_aafServerAxis[2][2];
    psMotion->m_aafServerAxis[1][1] = psMotion->m_aafServerAxis[0][0] * psMotion->m_aafServerAxis[2][2] - psMotion->m_aafServerAxis[2][0] * psMotion->m_aafServerAxis[0][2];
    psMotion->m_aafServerAxis[2][1] = psMotion->m_aafServerAxis[1][0] * psMotion->m_aafServerAxis[0][2] - psMotion->m_aafServerAxis[1][2] * psMotion->m_aafServerAxis[0][0];
    fLength = psMotion->m_aafServerAxis[0][1] * psMotion->m_aafServerAxis[0][1] + psMotion->m_aafServerAxis[1][1] * psMotion->m_aafServerAxis[1][1] + psMotion->m_aafServerAxis[2][1] * psMotion->m_aafServerAxis[2][1];
    if (fLength != 1.0f)
    {
        fLength = (float)sqrt(fLength);
        psMotion->m_aafServerAxis[0][1] /= fLength;
        psMotion->m_aafServerAxis[1][1] /= fLength;
        psMotion->m_aafServerAxis[2][1] /= fLength;
    }

    psMotion->m_aafServerAxis[0][0] = psMotion->m_aafServerAxis[1][1] * psMotion->m_aafServerAxis[2][2] - psMotion->m_aafServerAxis[1][2] * psMotion->m_aafServerAxis[2][1];
    psMotion->m_aafServerAxis[1][0] = psMotion->m_aafServerAxis[2][1] * psMotion->m_aafServerAxis[0][2] - psMotion->m_aafServerAxis[0][1] * psMotion->m_aafServerAxis[2][2];
    psMotion->m_aafServerAxis[2][0] = psMotion->m_aafServerAxis[1][2] * psMotion->m_aafServerAxis[0][1] - psMotion->m_aafServerAxis[0][2] * psMotion->m_aafServerAxis[1][1];
    fLength = psMotion->m_aafServerAxis[0][0] * psMotion->m_aafServerAxis[0][0] + psMotion->m_aafServerAxis[1][0] * psMotion->m_aafServerAxis[1][0] + psMotion->m_aafServerAxis[2][0] * psMotion->m_aafServerAxis[2][0];
    if (fLength != 1.0f)
    {
        fLength = (float)sqrt(fLength);
        psMotion->m_aafServerAxis[0][0] /= fLength;
        psMotion->m_aafServerAxis[1][0] /= fLength;
        psMotion->m_aafServerAxis[2][0] /= fLength;
    }

    psMotion->m_aafServerAxis[0][2] = psMotion->m_aafServerAxis[2][1] * psMotion->m_aafServerAxis[1][0] - psMotion->m_aafServerAxis[2][0] * psMotion->m_aafServerAxis[1][1];
    psMotion->m_aafServerAxis[1][2] = psMotion->m_aafServerAxis[2][0] * psMotion->m_aafServerAxis[0][1] - psMotion->m_aafServerAxis[2][1] * psMotion->m_aafServerAxis[0][0];
    psMotion->m_aafServerAxis[2][2] = psMotion->m_aafServerAxis[1][1] * psMotion->m_aafServerAxis[0][0] - psMotion->m_aafServerAxis[1][0] * psMotion->m_aafServerAxis[0][1];
    fLength = psMotion->m_aafServerAxis[0][2] * psMotion->m_aafServerAxis[0][2] + psMotion->m_aafServerAxis[1][2] * psMotion->m_aafServerAxis[1][2] + psMotion->m_aafServerAxis[2][2] * psMotion->m_aafServerAxis[2][2];
    if (fLength != 1.0f)
    {
        fLength = (float)sqrt(fLength);
        psMotion->m_aafServerAxis[0][2] /= fLength;
        psMotion->m_aafServerAxis[1][2] /= fLength;
        psMotion->m_aafServerAxis[2][2] /= fLength;
    }
}

// Folded with 0x448020 in the exe.
CFlightEngine::~CFlightEngine()
{
}
