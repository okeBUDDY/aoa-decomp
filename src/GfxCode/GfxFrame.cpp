// Spinning frames (0x50ac70-0x50af03; the original's file name is unknown).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "../DirectXCode/Dx7Api.hpp"
#include "GfxMatrix.hpp"

// FUNCTION: 0x50ac70 ??0CModelFrame@@QAE@XZ
// Near miss: the store of 1000.0f to m_fMaxDist comes before the last four stores in the exe, after them here.
CModelFrame::CModelFrame()
    : CMatrix(true)
{
    m_dwTime = 0;
    m_vSpeed.x = 0.0f;
    m_vSpeed.y = 0.0f;
    m_vSpeed.z = 0.0f;
    m_vCenter.x = 0.0f;
    m_vCenter.y = 0.0f;
    m_vCenter.z = 0.0f;
    m_fDist = 0.0f;
    m_fDistSpeed = 0.0f;
    m_bOrbit = false;
    m_fMinDist = 0.0f;
    m_fMaxDist = 1000.0f;
    m_fAccel = 0.0f;
    m_fTarget = 0.0f;
    m_fTurned = 0.0f;
    m_bAccel = false;
}

// FUNCTION: 0x50acc0 ?CopyAxes@CModelFrame@@QAEXABVCFrame@@@Z
void CModelFrame::CopyAxes(const CFrame& rcFrame)
{
    for (int i = 0; i < 3; i++)
        *(D3DVECTOR*)(&m_vRight.x + i * 4) = *(const D3DVECTOR*)(&rcFrame.m_vRight.x + i * 4);
}

// FUNCTION: 0x50ad00 ?SetSpin@CModelFrame@@QAEXMM_NM@Z
void CModelFrame::SetSpin(float fSpeed, float fAccel, bool bAccel, float fTarget)
{
    m_vSpeed.x = fSpeed;
    m_fAccel = fAccel;
    if (bAccel)
        m_fTarget = fTarget;
    m_bAccel = bAccel;
}

// FUNCTION: 0x50ad30 ?Update@CModelFrame@@UAEXK@Z
void CModelFrame::Update(DWORD dwNow)
{
    DWORD dwElapsed = m_dwTime ? dwNow - m_dwTime : 0;
    m_dwTime = dwNow;
    if (!dwElapsed)
        return;
    float fTime = dwElapsed * 0.001f;
    float fAngle = fTime * m_vSpeed.x;
    if (m_bAccel)
    {
        if (m_vSpeed.x > 0.0f)
        {
            m_vSpeed.x += fTime * m_fAccel;
            if (m_fTurned < m_fTarget)
            {
                if (fAngle + m_fTurned > m_fTarget)
                    fAngle = m_fTarget - m_fTurned;
            }
            else
                fAngle = 0.0f;
        }
        else
        {
            m_vSpeed.x -= fTime * m_fAccel;
            if (m_fTurned > m_fTarget)
            {
                if (fAngle + m_fTurned < m_fTarget)
                    fAngle = m_fTarget - m_fTurned;
            }
            else
                fAngle = 0.0f;
        }
    }
    if (fAngle != 0.0f)
    {
        RotateRight(fAngle);
        m_fTurned += fAngle;
    }
    if (m_vSpeed.y != 0.0f)
        RotateUp(fTime * m_vSpeed.y);
    if (m_vSpeed.z != 0.0f)
        RotateDir(fTime * m_vSpeed.z);
    if (m_fDistSpeed != 0.0f)
    {
        m_fDist += fTime * m_fDistSpeed;
        if (m_fDist < m_fMinDist)
            m_fDist = m_fMinDist;
        if (m_fDist > m_fMaxDist)
            m_fDist = m_fMaxDist;
    }
    if (m_bOrbit)
    {
        D3DVECTOR* pvPos = &m_vPos;
        *pvPos = m_vCenter;
        *pvPos -= m_fDist * m_vDir;
    }
}
