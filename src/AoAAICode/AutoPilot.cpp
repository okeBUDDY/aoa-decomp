// Steers a ship or a missile (0x4e3e90-0x4e4d36; the original file name is
// unknown, directory ..\..\Src\AoAAICode).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAGame.h"
#include "Timer.hpp"
#include "GfxItemBase.hpp"
#include "GfxTxtWin.hpp"
#include "AutoPilot.hpp"

extern CTimer* g_pcTime;                // 0x5e350c
float SolveQuadratic(float fA, float fB, float fC);     // SolveQuadratic.cpp

#define ABS(x) ((x) > 0.0f ? (x) : -(x))

inline float Abs(float f)
{
    return f > 0.0f ? f : -f;
}

// FUNCTION: AOA_2_8_0 0x4e3e90
// ??0CAutoPilot@@QAE@XZ
CAutoPilot::CAutoPilot() : m_cGoals(true)
{
    m_fRange = 1000.0f;
    m_fDist = 0;
    m_fClosing = 0;
    m_fEta = 0;
    m_fStopTime = 0;
    m_fWantSpeed = 0;
    m_bClosing = false;
    m_bAccelerate = false;
    m_bMeet = false;
    m_bMatch = false;
    m_fTargetSize = 0;
    m_bOn = false;
    m_fDistLeft = 0;
    m_uFirstRow = 0;
    m_fLastTargetSpeed = 0;
    m_bBrake = false;
    m_vOffset.x = 0;
    m_vOffset.y = 0;
    m_vOffset.z = 0;
    m_bFromEdge = true;
    m_pTarget = NULL;
    m_dwTime = 0;
    m_vVelocity.x = 0;
    m_vVelocity.y = 0;
    m_vVelocity.z = 0;
    m_fSpeed = 30000.0f;
    m_iGoal = 0;
    m_vMatch.x = 0;
    m_vMatch.y = 0;
    m_vMatch.z = 0;
    m_pcWindow = NULL;
}

// FUNCTION: AOA_2_8_0 0x4e3f70
// ?SetRange@CAutoPilot@@QAEXM@Z
void CAutoPilot::SetRange(float fRange)
{
    m_fRange = fRange;
}

inline float GetRadius(CGfxItemBase* pcGfx)
{
    return pcGfx->m_fRadius;
}

// FUNCTION: AOA_2_8_0 0x4e3f80
// ?SetTarget@CAutoPilot@@QAEXPAVCGameShip@@@Z
void CAutoPilot::SetTarget(CGameShip* pcTarget)
{
    if (m_pTarget == pcTarget)
        return;
    m_pTarget = pcTarget;
    CGfxItemBase* pcGfx = (CGfxItemBase*)(pcTarget ? pcTarget->GetLabel() : NULL);
    if (pcGfx)
        m_fTargetSize = GetRadius(pcGfx);
    else
        m_fTargetSize = 0;
    m_bOn = pcTarget != NULL;
    m_dwTime = 0;
    m_fLastTargetSpeed = 0;
}

// FUNCTION: AOA_2_8_0 0x4e3fd0
// ?SetActive@CAutoPilot@@QAEX_NPAVCGameShip@@@Z
void CAutoPilot::SetActive(bool bOn, CGameShip* pcShip)
{
    m_bOn = bOn;
    if (!bOn && pcShip)
    {
        if (pcShip->m_sState.m_dwControls & 2)
            pcShip->m_sState.m_dwControls &= ~2;
        pcShip->m_sState.m_dwControls &= ~0xfad;
        pcShip->m_sState.m_vWantVelocity.x = pcShip->m_sState.m_vVelocity.x;
        pcShip->m_sState.m_vWantVelocity.y = pcShip->m_sState.m_vVelocity.y;
        pcShip->m_sState.m_vWantVelocity.z = pcShip->m_sState.m_vVelocity.z;
        pcShip->m_sState.m_fTurnY = pcShip->m_sState.m_vTurnNow.y;
        pcShip->m_sState.m_fTurnX = pcShip->m_sState.m_vTurnNow.x;
        pcShip->m_sState.m_fTurnZ = pcShip->m_sState.m_vTurnNow.z;
    }
}

// FUNCTION: AOA_2_8_0 0x4e4050
// ?SetPos@CAutoPilot@@QAEXMMM@Z
void CAutoPilot::SetPos(float fX, float fY, float fZ)
{
    if (m_vGoal.x == fX && m_vGoal.y == fY && m_vGoal.z == fZ)
        return;
    m_pTarget = NULL;
    m_vGoal.Set(fX, fY, fZ);
    m_fTargetSize = 0;
    m_bOn = true;
    m_fLastTargetSpeed = 0;
    m_dwTime = 0;
    m_cGoals.SetSize(1);
    m_cGoals.m_pacList[0] = m_vGoal;
    m_iGoal = 0;
}

// FUNCTION: AOA_2_8_0 0x4e4100
// ?HasArrived@CAutoPilot@@QAE_NM@Z
bool CAutoPilot::HasArrived(float fRange)
{
    if (m_fClosing <= 40.0f && ABS(m_fDistLeft) < fRange)
        return true;
    return false;
}

inline float DotBack(const CVector& rvA, const CVector& rvB)
{
    return rvA.z * rvB.z + rvA.y * rvB.y + rvA.x * rvB.x;
}

inline float Dot(const CVector& rvA, const CVector& rvB)
{
    return (rvA.x * rvB.x + rvA.y * rvB.y) + rvA.z * rvB.z;
}

// The same with the first product apart (placeholder name)
inline float DotX(const CVector& rvA, const CVector& rvB)
{
    return (float)(rvA.x * rvB.x) + rvA.y * rvB.y + rvA.z * rvB.z;
}

// Turns a vector from the given axes, or from those of a frame, into the world.
inline void ToWorld(const CVector& rvRight, const CVector& rvUp, const CVector& rvDir, CVector& rv)
{
    float fZ = (rvRight.z * rv.x + rvUp.z * rv.y) + rvDir.z * rv.z;
    float fY = (rvRight.y * rv.x + rvDir.y * rv.z) + rvUp.y * rv.y;
    rv.x = (rvRight.x * rv.x + rvDir.x * rv.z) + rvUp.x * rv.y;
    rv.y = fY;
    rv.z = fZ;
}

inline void ToWorld(const CFrame* pcAxes, CVector* pv)
{
    float fZ = pcAxes->m_vRight.z * pv->x + pcAxes->m_vUp.z * pv->y + pcAxes->m_vDir.z * pv->z;
    float fY = pcAxes->m_vRight.y * pv->x + pcAxes->m_vUp.y * pv->y + pcAxes->m_vDir.y * pv->z;
    float fX = pcAxes->m_vRight.x * pv->x + pcAxes->m_vUp.x * pv->y + pcAxes->m_vDir.x * pv->z;
    pv->x = fX;
    pv->y = fY;
    pv->z = fZ;
}

// the way to the goal; its squares are added up in another order than in GetLengthSq
struct CWayVector : public CVector
{
    float GetSquare() const { return (float)(x * x) + y * y + z * z; }
};

// FUNCTION: AOA_2_8_0 0x4e4140
// ?Steer@CAutoPilot@@QAEXPAVCGfxObj@@M0@Z
void CAutoPilot::Steer(CGfxObj* pcGfxLabel, float fAccel, CGfxObj* pcTargetLabel)
{
    CGfxItemBase* pcTarget = (CGfxItemBase*)pcTargetLabel;
    m_bBrake = false;
    m_bAccelerate = false;
    m_bMatch = false;
    if (!m_dwTime || m_dwTime + 500 < g_pcTime->GetNow())
    {
        m_vVelocity = ((CGfxItemBase*)pcGfxLabel)->m_cNode.m_vVelocity;
        m_dwTime = g_pcTime->GetNow();
    }
    CVector vTarget(0, 0, 0);
    if (pcTarget)
        vTarget = pcTarget->m_cNode.m_vVelocity;
    float fSpeed = sqrtf(m_vVelocity.GetLengthSq());
    CVector vOffset = m_vOffset;
    float fTargetSpeed = sqrtf(DotBack(vTarget, vTarget));
    if (pcTarget)
    {
        if (fTargetSpeed != 0.0f)
        {
            // the offset is in axes along the target's way
            CMatrix cAxes(true);
            CVector& rvDir = *(CVector*)&cAxes.m_vDir;
            CVector* pvUp = (CVector*)&cAxes.m_vUp;
            CVector& rvRight = *(CVector*)&cAxes.m_vRight;
            rvDir = vTarget;
            rvDir /= fTargetSpeed;
            pvUp->x = rvDir.x;
            pvUp->y = rvDir.z;
            pvUp->z = -rvDir.y;
            rvRight.Cross((CVector&)cAxes.m_vUp, rvDir);
            ToWorld(rvRight, (CVector&)cAxes.m_vUp, rvDir, vOffset);
        }
        else
            ToWorld(pcTarget->m_cNode.GetMatrix(), &vOffset);
        m_vWay.SetDiff(pcTarget->m_cNode.GetPos(), ((CGfxItemBase*)pcGfxLabel)->m_cNode.GetPos());
    }
    else
        m_vWay.SetDiff(m_vGoal, ((CGfxItemBase*)pcGfxLabel)->m_cNode.GetPos());
    m_vWay += vOffset;
    float fDist = sqrtf(((CWayVector&)m_vWay).GetSquare());
    m_fDist = fDist;
    if (fDist == 0.0f)
    {
        m_bMatch = true;
        m_fWantSpeed = 0;
        m_fLastTargetSpeed = 0;
        return;
    }

    float fLead = 0.0f;
    float fOffWay = 0.0f;
    float fFactor = 0.0f;
    m_vMatch = vTarget;
    if (fTargetSpeed != 0.0f && m_bMeet)
    {
        // meet the target on its way
        CVector vBack;
        vBack = -m_vWay;
        float fAlong = DotX(vBack, vTarget) / fTargetSpeed;
        float fSq = fDist * fDist - fAlong * fAlong;
        if (fSq > 0.0f)
            fOffWay = (float)sqrt(fSq);
        else
            fOffWay = 0.0f;
        float fScale = fAlong / fTargetSpeed;
        CVector vWay = vTarget * fScale + m_vWay;
        float fX = vWay.x;
        float fY = vWay.y;
        float fZ = vWay.z;
        float fClosing;
        if (fOffWay != 0.0f)
            fClosing = ((fY * m_vVelocity.y + fZ * m_vVelocity.z) + fX * m_vVelocity.x) / fOffWay;
        else
            fClosing = fSpeed;
        fLead = SolveQuadratic(fAccel * 0.5f, fClosing, -fOffWay) * 2.0f;
        if (fLead >= 0.4f)
        {
            CVector vLead = vTarget * fLead;
            fFactor = 1.0f - (float)exp(fOffWay * -0.000125f);
            m_vWay += vLead * fFactor;
        }
    }
    float fLen = sqrtf(m_vWay.GetLengthSq());
    m_fDist = fLen;
    if (fLen == 0.0f)
        return;
    m_vDir = m_vWay;
    m_vWay /= fLen;
    float fMatch = fLead > 2.5f ? 1.0f - fFactor : 1.0f;
    m_vMatch *= fMatch;
    float fWant = sqrtf(m_vMatch.GetLengthSq());
    float fClose = DotBack(m_vWay, m_vVelocity);
    float fTargetClose = vTarget.Dot(m_vWay);
    float fMatchTime;
    if (fWant != 0.0f)
    {
        float fAlong = DotBack(m_vMatch, m_vVelocity) / fWant;
        fWant -= fAlong;
        fMatchTime = Abs(fWant) / fAccel;
    }
    else
        fMatchTime = SolveQuadratic(fAccel * 0.5f, fClose, m_fDist * 0.5f) * 2.0f;
    float fSpeedUp = fTargetSpeed - m_fLastTargetSpeed;
    m_fDistLeft = m_fDist - m_fRange;
    if (m_bFromEdge)
        m_fDistLeft -= ((CGfxItemBase*)pcGfxLabel)->m_fRadius + m_fTargetSize;
    float fRelative = fClose - fTargetClose;
    m_fClosing = fRelative;
    float fStop = fSpeed / fAccel;
    float fTargetStop = fTargetSpeed / fAccel;
    m_fStopTime = fStop;
    float fRelStop = fRelative / fAccel;
    float fEta;
    if (fRelative != 0.0f)
        fEta = m_fDistLeft / fRelative;
    else
        fEta = -1.0f;
    m_fEta = fEta;
    float fBrake = (float)(fRelStop * fRelStop) * fAccel * 0.125f + fRelStop * fClose * 0.5f;
    if (m_fDistLeft > 10.0f)
    {
        if (fEta > 0.0f && fEta < fMatchTime)
            m_bMatch = true;
        else if (fEta < 0.0f || (fSpeedUp < 0.0f && fStop < fTargetStop) || fBrake < m_fDistLeft)
            m_bAccelerate = true;
        else
        {
            m_bMatch = true;
            if (m_fDistLeft < 1000.0f && m_iGoal < (int)m_cGoals.GetCount() - 1)
            {
                m_iGoal++;
                m_vGoal = m_cGoals[m_iGoal];
            }
        }
    }
    else
    {
        m_bMatch = true;
        if (m_fDistLeft > 0.0f && fSpeed > 50.0f)
            m_vDir = m_vVelocity;
    }
    m_bClosing = fRelative > 0.0f;
    m_fWantSpeed = m_fSpeed;
    if (m_bAccelerate)
    {
        float fSq = fAccel * m_fDistLeft * 2.0f + fSpeed * fSpeed;
        if (fSq >= 0.0f)
            m_fWantSpeed = (float)sqrt(fSq);
        else
            m_fWantSpeed = 0;
    }
    else if (m_bBrake)
        m_fWantSpeed = 0;
    else
        m_fWantSpeed = fTargetClose;
    if (m_pcWindow)
    {
        unsigned int uRow = m_uFirstRow;
        CStr cText;
        cText.Format("A(%d) B(%d) M(%d)", m_bAccelerate, m_bBrake, m_bMatch);
        m_pcWindow->SetRow(uRow++, cText.m_pcStr);
        cText.Format("Eti(%.1f) Match(%.1f) Meet(%.1f)", m_fEta, fMatchTime, fRelStop);
        m_pcWindow->SetRow(uRow++, cText.m_pcStr);
        cText.Format("CS(%.1f) Sm(%.1f) Fac(%.2f)", m_fClosing / 10.0f, fClose / 10.0f, fFactor);
        m_pcWindow->SetRow(uRow++, cText.m_pcStr);
        cText.Format("Dist(%.1f) Dp(%.1f) DE(%.1f)", m_fDist / 10.0f, fOffWay / 10.0f, fBrake / 10.0f);
        m_pcWindow->SetRow(uRow++, cText.m_pcStr);
        cText.Format("Speed  %.1f  %.1f  Match %.1f)", fSpeed / 10.0f, fTargetSpeed / 10.0f, fMatchTime);
        m_pcWindow->SetRow(uRow, cText.m_pcStr);
    }
    m_fLastTargetSpeed = fTargetSpeed;
}

// FUNCTION: AOA_2_8_0 0x4e4bb0
// ?Update@CAutoPilot@@QAEXPAVCGameShip@@@Z
void CAutoPilot::Update(CGameShip* pcShip)
{
    if (!m_bOn)
        return;
    CGfxObj* pcGfx = pcShip->m_pLabel;
    CGfxObj* pcTargetGfx = m_pTarget ? m_pTarget->m_pLabel : NULL;
    if (!pcGfx)
        return;
    Steer(pcGfx, pcShip->m_sState.m_wAccel * pcShip->m_sState.m_fEnginePower, pcTargetGfx);
    m_cTurn.TurnShip(pcShip, &m_vDir);
    if (!m_bMatch && m_bAccelerate && !m_bBrake)
    {
        CVector vDir = m_vDir;
        float fLen = vDir.GetLenDot();
        if (fLen != 0.0f)
            vDir *= m_fWantSpeed / fLen;
        pcShip->m_sState.m_vWantVelocity.x = vDir.x;
        pcShip->m_sState.m_vWantVelocity.y = vDir.y;
        pcShip->m_sState.m_vWantVelocity.z = vDir.z;
        pcShip->m_sState.m_sThrottle = (short)m_fSpeed;
        pcShip->m_sState.m_dwControls &= ~0x82;
        pcShip->m_sState.m_dwControls |= 1;
    }
    else
    {
        pcShip->m_sState.m_dwControls &= ~0x83;
        if (m_pTarget)
        {
            pcShip->m_sState.m_vWantVelocity.x = m_vMatch.x;
            pcShip->m_sState.m_vWantVelocity.y = m_vMatch.y;
            pcShip->m_sState.m_vWantVelocity.z = m_vMatch.z;
        }
        else
        {
            pcShip->m_sState.m_vWantVelocity.x = 0;
            pcShip->m_sState.m_vWantVelocity.y = 0;
            pcShip->m_sState.m_vWantVelocity.z = 0;
        }
    }
}
