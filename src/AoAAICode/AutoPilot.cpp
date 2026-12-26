// Steers a ship or a missile (0x4e3e90-0x4e4d36; the original file name is
// unknown, directory ..\..\Src\AoAAICode).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../AoAClientCode/AoAGame.h"
#include "../UtilCode/Str.hpp"
#include "../UtilCode/Timer.hpp"
#include "../GfxCode/GfxItemBase.hpp"
#include "../GfxCode/GfxTxtWin.hpp"
#include "AutoPilot.hpp"

extern CTimer* g_pTimer;                // 0x5e350c
float SolveQuadratic(float fA, float fB, float fC);     // SolveQuadratic.cpp

#define ABS(x) ((x) > 0.0f ? (x) : -(x))

inline float Abs(float f)
{
    return f > 0.0f ? f : -f;
}

// FUNCTION: 0x4e3e90 ??0CAutoPilot@@QAE@XZ
CAutoPilot::CAutoPilot() : m_cGoals(true)
{
    m_fUnk04 = 1000.0f;
    m_fUnk0c = 0;
    m_fUnk10 = 0;
    m_fUnk14 = 0;
    m_fUnk18 = 0;
    m_fUnk2c = 0;
    m_bUnk1c = false;
    m_bUnk1d = false;
    m_bUnk4c = false;
    m_bUnk1e = false;
    m_fTargetSize = 0;
    m_bUnk60 = false;
    m_fUnk64 = 0;
    m_uFirstRow = 0;
    m_fUnk9c = 0;
    m_bUnk3c = false;
    m_vOffset.x = 0;
    m_vOffset.y = 0;
    m_vOffset.z = 0;
    m_bUnk08 = true;
    m_pTarget = NULL;
    m_dwTime = 0;
    m_vVelocity.x = 0;
    m_vVelocity.y = 0;
    m_vVelocity.z = 0;
    m_fSpeed = 30000.0f;
    m_iGoal = 0;
    m_vUnk68.x = 0;
    m_vUnk68.y = 0;
    m_vUnk68.z = 0;
    m_pcWindow = NULL;
}

// FUNCTION: 0x4e3f70 ?SetUnk04@CAutoPilot@@QAEXM@Z
void CAutoPilot::SetUnk04(float fArg)
{
    m_fUnk04 = fArg;
}

inline float GetRadius(CGfxItemBase* pcGfx)
{
    return pcGfx->m_fRadius;
}

// FUNCTION: 0x4e3f80 ?SetTarget@CAutoPilot@@QAEXPAVCGameShip@@@Z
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
    m_bUnk60 = pcTarget != NULL;
    m_dwTime = 0;
    m_fUnk9c = 0;
}

// FUNCTION: 0x4e3fd0 ?SetActive@CAutoPilot@@QAEX_NPAVCGameShip@@@Z
void CAutoPilot::SetActive(bool bOn, CGameShip* pcShip)
{
    m_bUnk60 = bOn;
    if (!bOn && pcShip)
    {
        if (pcShip->m_sState.m_dwControls & 2)
            pcShip->m_sState.m_dwControls &= ~2;
        pcShip->m_sState.m_dwControls &= ~0xfad;
        pcShip->m_sState.m_vUnk0e8.x = pcShip->m_sState.m_vUnk054.x;
        pcShip->m_sState.m_vUnk0e8.y = pcShip->m_sState.m_vUnk054.y;
        pcShip->m_sState.m_vUnk0e8.z = pcShip->m_sState.m_vUnk054.z;
        pcShip->m_sState.m_fTurnY = pcShip->m_sState.m_vUnk03c.y;
        pcShip->m_sState.m_fTurnX = pcShip->m_sState.m_vUnk03c.x;
        pcShip->m_sState.m_fTurnZ = pcShip->m_sState.m_vUnk03c.z;
    }
}

// FUNCTION: 0x4e4050 ?SetPos@CAutoPilot@@QAEXMMM@Z
void CAutoPilot::SetPos(float fX, float fY, float fZ)
{
    if (m_vGoal.x == fX && m_vGoal.y == fY && m_vGoal.z == fZ)
        return;
    m_pTarget = NULL;
    m_vGoal.Set(fX, fY, fZ);
    m_fTargetSize = 0;
    m_bUnk60 = true;
    m_fUnk9c = 0;
    m_dwTime = 0;
    m_cGoals.SetSize(1);
    m_cGoals.m_pacList[0] = m_vGoal;
    m_iGoal = 0;
}

// FUNCTION: 0x4e4100 ?HasArrived@CAutoPilot@@QAE_NM@Z
bool CAutoPilot::HasArrived(float fRange)
{
    if (m_fUnk10 <= 40.0f && ABS(m_fUnk64) < fRange)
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

// FUNCTION: 0x4e4140 ?Steer@CAutoPilot@@QAEXPAVCGameShipLabel@@M0@Z
void CAutoPilot::Steer(CGameShipLabel* pcGfxLabel, float fAccel, CGameShipLabel* pcTargetLabel)
{
    CGfxItemBase* pcTarget = (CGfxItemBase*)pcTargetLabel;
    m_bUnk3c = false;
    m_bUnk1d = false;
    m_bUnk1e = false;
    if (!m_dwTime || m_dwTime + 500 < g_pTimer->GetNow())
    {
        m_vVelocity = ((CGfxItemBase*)pcGfxLabel)->m_cNode.m_vVelocity;
        m_dwTime = g_pTimer->GetNow();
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
        m_vUnk20.SetDiff(pcTarget->m_cNode.GetPos(), ((CGfxItemBase*)pcGfxLabel)->m_cNode.GetPos());
    }
    else
        m_vUnk20.SetDiff(m_vGoal, ((CGfxItemBase*)pcGfxLabel)->m_cNode.GetPos());
    m_vUnk20 += vOffset;
    float fDist = sqrtf(((CWayVector&)m_vUnk20).GetSquare());
    m_fUnk0c = fDist;
    if (fDist == 0.0f)
    {
        m_bUnk1e = true;
        m_fUnk2c = 0;
        m_fUnk9c = 0;
        return;
    }

    float fLead = 0.0f;
    float fOffWay = 0.0f;
    float fFactor = 0.0f;
    m_vUnk68 = vTarget;
    if (fTargetSpeed != 0.0f && m_bUnk4c)
    {
        // meet the target on its way
        CVector vBack;
        vBack = -m_vUnk20;
        float fAlong = DotX(vBack, vTarget) / fTargetSpeed;
        float fSq = fDist * fDist - fAlong * fAlong;
        if (fSq > 0.0f)
            fOffWay = (float)sqrt(fSq);
        else
            fOffWay = 0.0f;
        float fScale = fAlong / fTargetSpeed;
        CVector vWay = vTarget * fScale + m_vUnk20;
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
            m_vUnk20 += vLead * fFactor;
        }
    }
    float fLen = sqrtf(m_vUnk20.GetLengthSq());
    m_fUnk0c = fLen;
    if (fLen == 0.0f)
        return;
    m_vDir = m_vUnk20;
    m_vUnk20 /= fLen;
    float fMatch = fLead > 2.5f ? 1.0f - fFactor : 1.0f;
    m_vUnk68 *= fMatch;
    float fWant = sqrtf(m_vUnk68.GetLengthSq());
    float fClose = DotBack(m_vUnk20, m_vVelocity);
    float fTargetClose = vTarget.Dot(m_vUnk20);
    float fMatchTime;
    if (fWant != 0.0f)
    {
        float fAlong = DotBack(m_vUnk68, m_vVelocity) / fWant;
        fWant -= fAlong;
        fMatchTime = Abs(fWant) / fAccel;
    }
    else
        fMatchTime = SolveQuadratic(fAccel * 0.5f, fClose, m_fUnk0c * 0.5f) * 2.0f;
    float fSpeedUp = fTargetSpeed - m_fUnk9c;
    m_fUnk64 = m_fUnk0c - m_fUnk04;
    if (m_bUnk08)
        m_fUnk64 -= ((CGfxItemBase*)pcGfxLabel)->m_fRadius + m_fTargetSize;
    float fRelative = fClose - fTargetClose;
    m_fUnk10 = fRelative;
    float fStop = fSpeed / fAccel;
    float fTargetStop = fTargetSpeed / fAccel;
    m_fUnk18 = fStop;
    float fRelStop = fRelative / fAccel;
    float fEta;
    if (fRelative != 0.0f)
        fEta = m_fUnk64 / fRelative;
    else
        fEta = -1.0f;
    m_fUnk14 = fEta;
    float fBrake = (float)(fRelStop * fRelStop) * fAccel * 0.125f + fRelStop * fClose * 0.5f;
    if (m_fUnk64 > 10.0f)
    {
        if (fEta > 0.0f && fEta < fMatchTime)
            m_bUnk1e = true;
        else if (fEta < 0.0f || (fSpeedUp < 0.0f && fStop < fTargetStop) || fBrake < m_fUnk64)
            m_bUnk1d = true;
        else
        {
            m_bUnk1e = true;
            if (m_fUnk64 < 1000.0f && m_iGoal < (int)m_cGoals.GetCount() - 1)
            {
                m_iGoal++;
                m_vGoal = m_cGoals[m_iGoal];
            }
        }
    }
    else
    {
        m_bUnk1e = true;
        if (m_fUnk64 > 0.0f && fSpeed > 50.0f)
            m_vDir = m_vVelocity;
    }
    m_bUnk1c = fRelative > 0.0f;
    m_fUnk2c = m_fSpeed;
    if (m_bUnk1d)
    {
        float fSq = fAccel * m_fUnk64 * 2.0f + fSpeed * fSpeed;
        if (fSq >= 0.0f)
            m_fUnk2c = (float)sqrt(fSq);
        else
            m_fUnk2c = 0;
    }
    else if (m_bUnk3c)
        m_fUnk2c = 0;
    else
        m_fUnk2c = fTargetClose;
    if (m_pcWindow)
    {
        unsigned int uRow = m_uFirstRow;
        CStr cText;
        cText.Format("A(%d) B(%d) M(%d)", m_bUnk1d, m_bUnk3c, m_bUnk1e);
        m_pcWindow->SetRow(uRow++, cText.m_pcStr);
        cText.Format("Eti(%.1f) Match(%.1f) Meet(%.1f)", m_fUnk14, fMatchTime, fRelStop);
        m_pcWindow->SetRow(uRow++, cText.m_pcStr);
        cText.Format("CS(%.1f) Sm(%.1f) Fac(%.2f)", m_fUnk10 * 0.1f, fClose * 0.1f, fFactor);
        m_pcWindow->SetRow(uRow++, cText.m_pcStr);
        cText.Format("Dist(%.1f) Dp(%.1f) DE(%.1f)", m_fUnk0c * 0.1f, fOffWay * 0.1f, fBrake * 0.1f);
        m_pcWindow->SetRow(uRow++, cText.m_pcStr);
        cText.Format("Speed  %.1f  %.1f  Match %.1f)", fSpeed * 0.1f, fTargetSpeed * 0.1f, fMatchTime);
        m_pcWindow->SetRow(uRow, cText.m_pcStr);
    }
    m_fUnk9c = fTargetSpeed;
}

// FUNCTION: 0x4e4bb0 ?Update@CAutoPilot@@QAEXPAVCGameShip@@@Z
void CAutoPilot::Update(CGameShip* pcShip)
{
    if (!m_bUnk60)
        return;
    CGameShipLabel* pcGfx = pcShip->m_pLabel;
    CGameShipLabel* pcTargetGfx = m_pTarget ? m_pTarget->m_pLabel : NULL;
    if (!pcGfx)
        return;
    Steer(pcGfx, pcShip->m_sState.m_wUnk10e * pcShip->m_sState.m_fUnk06c, pcTargetGfx);
    m_cTurn.TurnShip(pcShip, &m_vDir);
    if (!m_bUnk1e && m_bUnk1d && !m_bUnk3c)
    {
        CVector vDir = m_vDir;
        float fLen = vDir.GetLenDot();
        if (fLen != 0.0f)
            vDir *= m_fUnk2c / fLen;
        pcShip->m_sState.m_vUnk0e8.x = vDir.x;
        pcShip->m_sState.m_vUnk0e8.y = vDir.y;
        pcShip->m_sState.m_vUnk0e8.z = vDir.z;
        pcShip->m_sState.m_sThrottle = (short)m_fSpeed;
        pcShip->m_sState.m_dwControls &= ~0x82;
        pcShip->m_sState.m_dwControls |= 1;
    }
    else
    {
        pcShip->m_sState.m_dwControls &= ~0x83;
        if (m_pTarget)
        {
            pcShip->m_sState.m_vUnk0e8.x = m_vUnk68.x;
            pcShip->m_sState.m_vUnk0e8.y = m_vUnk68.y;
            pcShip->m_sState.m_vUnk0e8.z = m_vUnk68.z;
        }
        else
        {
            pcShip->m_sState.m_vUnk0e8.x = 0;
            pcShip->m_sState.m_vUnk0e8.y = 0;
            pcShip->m_sState.m_vUnk0e8.z = 0;
        }
    }
}
