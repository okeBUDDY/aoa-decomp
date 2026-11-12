// D:\dv\aoa\Src\DirectXCode\Dx3DSurface.cpp (partial).
#include "../AoAClientCode/StdAfx.h"
#include <math.h>
#include "Dx3DSurface.hpp"

// FUNCTION: 0x518a50
void CDx3DSurface::Destroy()
{
    if (m_pBackBuffer)
    {
        m_pBackBuffer->Free();
        delete m_pBackBuffer;
        m_pBackBuffer = NULL;
    }
    if (m_bOwnTarget && m_pTarget)
    {
        m_pTarget->Free();
        delete m_pTarget;
        m_pTarget = NULL;
    }
    if (m_pZBuffer)
    {
        m_pZBuffer->Release();
        m_pZBuffer = NULL;
    }
}

// FUNCTION: 0x518ab0
void CDx3DSurface::ResetTargets()
{
    if (m_pBackBuffer)
        m_pBackBuffer->Reset(0, 0);
    if (m_pTarget)
        m_pTarget->Reset(0, 0);
}

// FUNCTION: 0x5193a0
void CDx3DSurface::SetPosition(int iX, int iY)
{
    m_iX = iX;
    m_iY = iY;
}

// FUNCTION: 0x5193c0
void CDx3DSurface::SetFov(float fFov)
{
    SetProjection(fFov, m_fNear, m_fFar, false);
}

// FUNCTION: 0x5193e0
void CDx3DSurface::SetClip(float fNear, float fFar)
{
    SetProjection(m_fFov, fNear, fFar, false);
}

// FUNCTION: 0x519400
void CDx3DSurface::SetSize(int iWidth, int iHeight, bool bUpdate)
{
    if (m_iWidth != iWidth || m_iHeight != iHeight)
    {
        m_iWidth = iWidth;
        m_iHeight = iHeight;
        if (bUpdate)
            SetProjection(m_fFov, m_fNear, m_fFar, true);
    }
}

// FUNCTION: 0x519460
void CDx3DSurface::SetProjection(float fFov, float fNear, float fFar, bool bForce)
{
    if (m_pTarget == NULL)
        return;
    if (!bForce && m_fFov == fFov && m_fNear == fNear && m_fFar == fFar)
        return;

    m_fFov = fFov;
    m_fNear = fNear;
    m_fFar = fFar;

    int iHalfW = m_iWidth / 2;
    int iHalfH = m_iHeight / 2;
    m_fViewDist = iHalfW / (float)tan(fFov * 0.5f);
    float fFovV = 2.0f * (float)atan(iHalfH / m_fViewDist);

    m_mProjection = ProjectionMatrix(fNear, fFar, fFov, fFovV);
    IDirect3DDevice7* pDevice = m_pDevice;
    if (pDevice != NULL)
        pDevice->SetTransform(D3DTRANSFORMSTATE_PROJECTION, &m_mProjection);
}
