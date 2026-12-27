// The chase camera (0x50d830-0x50e12f; the original's file name is unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "ChaseView.hpp"

#define ABS(val)  ((val) > 0.0f ? (val) : -(val))

// FUNCTION: AOA_2_8_0 0x50d830
// ??0CChaseView@@QAE@XZ
CChaseView::CChaseView()
    : CMatrix(true), m_cMoves(true)
{
    m_pvRight = &m_vRight;
    m_pvUp = &m_vUp;
    m_pvDir = &m_vDir;
    m_pvPos = &m_vPos;
    m_dwTime = 0;
    m_fPitchSpeed = 0.0f;
    m_fYawSpeed = 0.0f;
    m_fRollSpeed = 0.0f;
    m_fPitchLimit = MATRIX_PI / 2;
    m_fYawLimit = MATRIX_PI / 2;
    m_fRollLimit = MATRIX_PI / 2;
    m_fPitchTurned = 0.0f;
    m_fYawTurned = 0.0f;
    m_fRollTurned = 0.0f;
    m_vTarget.x = 0.0f;
    m_vTarget.y = 0.0f;
    m_vTarget.z = 0.0f;
    m_fDist = 0.0f;
    m_fDistSpeed = 0.0f;
    m_bFollow = false;
    m_sRange.Set(0.0f, 1000.0f);
    m_iMove = 0;
    m_bLoop = false;
}

// FUNCTION: AOA_2_8_0 0x50d8f0
// ?Reset@CChaseView@@QAEXXZ
void CChaseView::Reset()
{
    SetIdentity();
    m_iMove = 0;
    m_cMoves.RemoveAll();
    m_fPitchTurned = 0.0f;
    m_fYawTurned = 0.0f;
    m_fRollTurned = 0.0f;
    m_dwTime = 0;
}

// FUNCTION: AOA_2_8_0 0x50d940
// ?TurnYaw@CChaseView@@QAEXMM@Z
void CChaseView::TurnYaw(float fSpeed, float fLimit)
{
    m_fYawSpeed = fSpeed;
    m_fYawLimit = fSpeed < 0.0f ? -ABS(fLimit) : ABS(fLimit);
    m_fYawTurned = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x50d9a0
// ?TurnPitch@CChaseView@@QAEXMM@Z
void CChaseView::TurnPitch(float fSpeed, float fLimit)
{
    m_fPitchSpeed = fSpeed;
    m_fPitchLimit = fSpeed < 0.0f ? -ABS(fLimit) : ABS(fLimit);
    m_fPitchTurned = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x50da00
// ?TurnRoll@CChaseView@@QAEXMM@Z
void CChaseView::TurnRoll(float fSpeed, float fLimit)
{
    m_fRollSpeed = fSpeed;
    m_fRollLimit = fSpeed < 0.0f ? -ABS(fLimit) : ABS(fLimit);
    m_fRollTurned = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x50da60
// ?SetEye@CChaseView@@QAEXMMM@Z
void CChaseView::SetEye(float fX, float fY, float fZ)
{
    ((CVector*)m_pvPos)->Set(fX, fY, fZ);
    m_bFollow = false;
}

// FUNCTION: AOA_2_8_0 0x50da90
// ?SetDist@CChaseView@@QAEXM_N@Z
void CChaseView::SetDist(float fDist, bool bFollow)
{
    m_fDist = fDist;
    m_bFollow = bFollow;
    if (m_bFollow)
        Follow();
}

// FUNCTION: AOA_2_8_0 0x50db10
// ?SetView@CChaseView@@QAEXPBU_D3DVECTOR@@00@Z
void CChaseView::SetView(const D3DVECTOR* pvDir, const D3DVECTOR* pvUp, const D3DVECTOR* pvRight)
{
    *m_pvDir = *pvDir;
    *m_pvUp = *pvUp;
    *m_pvRight = *pvRight;
}

// FUNCTION: AOA_2_8_0 0x50db60
// ?AddMove@CChaseView@@QAEXHMMK@Z
void CChaseView::AddMove(int iAxis, float fSpeed, float fLimit, DWORD dwWait)
{
    const float fNone = 0.0f;
    m_cMoves.Add(1, NULL);
    SChaseMove* psMove = &m_cMoves[m_cMoves.m_uCount - 1];
    psMove->m_iAxis = iAxis;
    psMove->m_fSpeed = fSpeed;
    psMove->m_fLimit = fSpeed < fNone ? -ABS(fLimit) : ABS(fLimit);
    psMove->m_fTurned = fNone;
    psMove->m_dwWait = dwWait;
    psMove->m_bDone = false;
}

// FUNCTION: AOA_2_8_0 0x50dcd0
// ?Step@CChaseView@@QAE_NPAUSChaseMove@@M@Z
bool CChaseView::Step(SChaseMove* psMove, float fTime)
{
    if (psMove->m_fSpeed == 0.0f)
        return true;
    float fAngle = fTime * psMove->m_fSpeed;
    if (psMove->m_fLimit != 0.0f)
        if (ABS(fAngle + psMove->m_fTurned) > ABS(psMove->m_fLimit))
            fAngle = psMove->m_fLimit - psMove->m_fTurned;
    if (fAngle == 0.0f)
    {
        psMove->m_bDone = true;
        return true;
    }
    switch (psMove->m_iAxis)
    {
    case 0:
        RotateUp(fAngle);
        break;
    case 1:
        RotateRight(fAngle);
        break;
    case 2:
        RotateDir(fAngle);
        break;
    }
    psMove->m_fTurned += fAngle;
    return false;
}

// FUNCTION: AOA_2_8_0 0x50ddd0
// ?Update@CChaseView@@UAEXK@Z
void CChaseView::Update(DWORD dwNow)
{
    DWORD dwElapsed = m_dwTime ? dwNow - m_dwTime : 0;
    m_dwTime = dwNow;
    if (!dwElapsed)
        return;
    float fTime = (float)dwElapsed;
    fTime /= 1000.0f;
    int iCount = m_cMoves.m_uCount;
    if (m_iMove < iCount)
    {
        SChaseMove* psMove = &m_cMoves[m_iMove];
        if (psMove->m_bDone && psMove->m_dwWait)
            m_dwWaited += dwElapsed;
        else if (Step(psMove, fTime))
            m_dwWaited = 0;
        if (psMove->m_bDone && m_dwWaited >= psMove->m_dwWait)
        {
            psMove->m_fTurned = 0.0f;
            psMove->m_bDone = false;
            m_iMove++;
        }
        if (m_bLoop && m_iMove >= iCount)
            m_iMove = 0;
    }
    if (m_fPitchSpeed != 0.0f)
    {
        float fAngle = fTime * m_fPitchSpeed;
        if (m_fPitchLimit != 0.0f)
            if (ABS(fAngle + m_fPitchTurned) > ABS(m_fPitchLimit))
                fAngle = m_fPitchLimit - m_fPitchTurned;
        if (fAngle != 0.0f)
        {
            RotateRight(fAngle);
            m_fPitchTurned += fAngle;
        }
    }
    if (m_fYawSpeed != 0.0f)
    {
        float fAngle = fTime * m_fYawSpeed;
        if (m_fYawLimit != 0.0f)
            if (ABS(fAngle + m_fYawTurned) > ABS(m_fYawLimit))
                fAngle = m_fYawLimit - m_fYawTurned;
        if (fAngle != 0.0f)
        {
            RotateUp(fAngle);
            m_fYawTurned += fAngle;
        }
    }
    if (m_fRollSpeed != 0.0f)
    {
        float fAngle = fTime * m_fRollSpeed;
        if (m_fRollLimit != 0.0f)
            if (ABS(fAngle + m_fRollTurned) > ABS(m_fRollLimit))
                fAngle = m_fRollLimit - m_fRollTurned;
        if (fAngle != 0.0f)
        {
            RotateDir(fAngle);
            m_fRollTurned += fAngle;
        }
    }
    if (m_fDistSpeed != 0.0f)
    {
        m_fDist += fTime * m_fDistSpeed;
        if (m_fDist < m_sRange.m_fMin)
            m_fDist = m_sRange.m_fMin;
        if (m_fDist > m_sRange.m_fMax)
            m_fDist = m_sRange.m_fMax;
    }
    if (m_bFollow)
        Follow();
}
