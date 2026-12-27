#line 2 "D:\\dv\\aoa\\Src\\DirectXCode\\Dx3DSurface.cpp"
// D:\dv\aoa\Src\DirectXCode\Dx3DSurface.cpp (partial).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "Dx7Api.hpp"
#include "Dx3DSurface.hpp"
#include "GfxMesh.hpp"
#include "DxErrorString.hpp"
#include "AoAAssert.hpp"

// The asserts' name for g_pcGfx.

// FUNCTION: AOA_2_8_0 0x518750
// ??0CDx3DSurface@@QAE@XZ
CDx3DSurface::CDx3DSurface()
{
    m_bOwnTarget = true;
    m_pBackBuffer = NULL;
    m_pTarget = NULL;
    m_piD3D = NULL;
    m_pDevice = NULL;
    m_psHal = NULL;
    memset(&m_sCaps, 0, sizeof(m_sCaps));
    m_dwRenderDepths = 0;
    m_dwZDepths = 0;
    m_iX = 0;
    m_iY = 0;
    m_iWidth = 0;
    m_iHeight = 0;
    m_fFov = 0.0f;
    m_fViewDist = 0.0f;
    m_fNear = 0.0f;
    m_fFar = 0.0f;
    memset(&m_mProjection, 0, sizeof(m_mProjection));
    m_bUnk184 = false;
}

// FUNCTION: AOA_2_8_0 0x518840
// ??1CDxStageStates@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x5188e0
// ??1CDx3DSurface@@QAE@XZ
CDx3DSurface::~CDx3DSurface()
{
    FreeAll();
}

// FUNCTION: AOA_2_8_0 0x5189e0
// ??1CDxRenderStates@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x518a50
// ?Destroy@CDx3DSurface@@QAEXXZ
void CDx3DSurface::Destroy()
{
    FreeAll();
}

// FUNCTION: AOA_2_8_0 0x518ab0
// ?ResetTargets@CDx3DSurface@@QAEXXZ
void CDx3DSurface::ResetTargets()
{
    if (m_pBackBuffer)
        m_pBackBuffer->Reset(0, 0);
    if (m_pTarget)
        m_pTarget->Reset(0, 0);
}

static inline float ValueOr(const float& rfValue, float fDefault)
{
    if (rfValue != 0.0f)
        return rfValue;
    return fDefault;
}

// FUNCTION: AOA_2_8_0 0x518ae0
// ?Create@CDx3DSurface@@QAEXUSRect@@PAVCDxSurface@@@Z
void CDx3DSurface::Create(SRect rc, CDxSurface* pcTarget)
{
#line 106
    AOA_ASSERT(g_pcGfx->IsInit());
    FreeAll();
    if (pcTarget)
    {
        m_bOwnTarget = false;
        m_pTarget = pcTarget;
    }
    else
    {
        m_bOwnTarget = true;
        m_pTarget = new CDxSurface;
        m_pTarget->SetPlain(rc.right - rc.left + 1, rc.bottom - rc.top + 1, 0, true);
        m_pTarget->Allocate(1, false, false);
    }
    m_iWidth = m_pTarget->GetSurfWidth();
    m_iHeight = m_pTarget->GetSurfHeight();

    HRESULT hr = g_pcGfx->m_piDD->QueryInterface(IID_IDirect3D7, (void**)&m_piD3D);
    if (hr != DD_OK)
    {
#line 129
        DxReportError(hr, "(Error) D3D QueryInterface", __FILE__, __LINE__);
#line 129
        AOA_ASSERT(false);
    }
    g_cLog.Printf("(LoginTrace) D3D interface query (%s)", DxErrorString(DD_OK));

    m_sDeviceEnum.Reset();
    hr = m_piD3D->EnumDevices(EnumDevice, &m_sDeviceEnum);
    if (hr != DD_OK)
        g_cLog.Printf("ERROR [Gfx] Failed to enum devices.");
#line 141
    AOA_ASSERT(m_sDeviceEnum.cDescArray.GetCount() > 0);
    D3DDEVICEDESC7* psDesc;
    if (m_sDeviceEnum.m_iHal < 0)
    {
        g_cLog.Printf("WARNING [Gfx]: HAL not detected. Using HEL.");
        psDesc = &m_sDeviceEnum.cDescArray[0];
    }
    else
    {
        psDesc = &m_sDeviceEnum.cDescArray[m_sDeviceEnum.m_iHal];
        m_psHal = psDesc;
    }
    DWORD dwDepths = psDesc->dwDeviceRenderBitDepth;
    m_dwRenderDepths = dwDepths;
    m_dwZDepths = psDesc->dwDeviceZBufferBitDepth;

    int iZBits = 0;
    if (!(m_dwZDepths & DDBD_16))
    {
        if (!(m_dwZDepths & DDBD_24))
        {
            if (!(m_dwZDepths & DDBD_32))
                g_cLog.Printf("ERROR: Unsupported Z-Buffer depth [%x]", m_dwZDepths);
            else
                iZBits = 32;
        }
        else
            iZBits = 24;
    }
    else
        iZBits = 16;

    g_cLog.Printf("(LoginTrace) Attaching Z-Buffer");
    IDirectDrawSurface7* piDDS = m_pTarget->m_cSurfaceList[m_pTarget->m_uCurrent].piDxSurface;
#line 181
    AOA_ASSERT(piDDS);
    m_pBackBuffer = new CDxSurface;
    m_pBackBuffer->SetZBuffer(m_pTarget->m_dwSurfWidth, m_pTarget->m_dwSurfHeight, iZBits);
    m_pBackBuffer->Allocate(1, false, false);
    IDirectDrawSurface7* piZ = m_pBackBuffer->m_cSurfaceList[0].piDxSurface;
    hr = piDDS->AddAttachedSurface(piZ);
    if (hr != DD_OK)
        DxLog(g_pcGfx, "Unable to attach Z-Buffer to Render Target [%s]", DxErrorString(hr));

    DWORD dwDepth = 0;
    switch (m_pTarget->m_uBitCount)
    {
    case 32:
        dwDepth = DDBD_32;
        break;
    case 24:
        dwDepth = DDBD_24;
        break;
    case 16:
        dwDepth = DDBD_16;
        break;
    }

    g_cLog.Printf("(LoginTrace) Creating 3D Device");
    bool bCreated = false;
    if (m_psHal)
    {
        hr = m_piD3D->CreateDevice(IID_IDirect3DHALDevice, piDDS, &m_pDevice);
        if (hr == DD_OK)
            bCreated = true;
        else
        {
#line 216
            DxReportError(hr, "(Warning) CreateDevice", __FILE__, __LINE__);
        }
    }
    else
        g_cLog.Printf("WARNING: D3D Hardware Abstraction Layer unavailable.");
    if (!bCreated)
    {
        g_cLog.Printf("[Gfx] Trying MMX.");
        hr = m_piD3D->CreateDevice(IID_IDirect3DMMXDevice, piDDS, &m_pDevice);
        if (hr != DD_OK)
        {
            g_cLog.Printf("[Gfx] Trying RGB.");
            hr = m_piD3D->CreateDevice(IID_IDirect3DRGBDevice, piDDS, &m_pDevice);
            if (hr != DD_OK)
            {
                FreeAll();
                if ((dwDepth & m_dwRenderDepths) != dwDepth)
                {
                    g_cLog.Printf("ERROR: Unsupported Render mode.");
                    return;
                }
                FreeAll();
                g_cLog.Printf("ERROR: Unable to create D3D Device.");
#line 247
                DxReportError(hr, "(Error) D3D CreateDevice", __FILE__, __LINE__);
#line 247
                AOA_ASSERT(false);
            }
        }
    }

    hr = m_pDevice->GetCaps(&m_sCaps);
    if (hr != DD_OK)
    {
#line 255
        DxReportError(hr, "(Warning) D3D GetCaps", __FILE__, __LINE__);
    }
    if (!m_psHal && (m_sCaps.dwDevCaps & D3DDEVCAPS_HWRASTERIZATION))
        m_psHal = &m_sCaps;

    m_cStageStates.Init(m_pDevice);
    m_cRenderStates.Init(m_pDevice);

    D3DVIEWPORT7 sViewport;
    sViewport.dwX = 0;
    sViewport.dwY = 0;
    sViewport.dwWidth = m_iWidth;
    sViewport.dwHeight = m_iHeight;
    sViewport.dvMinZ = 0.0f;
    sViewport.dvMaxZ = 1.0f;
    hr = m_pDevice->SetViewport(&sViewport);
    if (hr != DD_OK)
    {
#line 282
        DxReportError(hr, "(Error) D3D SetViewport", __FILE__, __LINE__);
#line 282
        AOA_ASSERT(false);
    }
    m_pTarget->Fill((RECT*)&m_pTarget->m_rcArea, 0);

    SetProjection(ValueOr(m_fFov, 0.785398185f), ValueOr(m_fNear, 10.0f), ValueOr(m_fFar, 70000.0f), false);
    g_cLog.Printf("[Gfx] D3D Initialized.");
}

// FUNCTION: AOA_2_8_0 0x5191e0
// ?EnumDevice@CDx3DSurface@@SGJPAD0PAU_D3DDeviceDesc7@@PAX@Z
HRESULT CALLBACK CDx3DSurface::EnumDevice(LPSTR pcDesc, LPSTR pcName, LPD3DDEVICEDESC7 psDesc, LPVOID pArg)
{
    SDx3DDeviceEnum* psEnum = (SDx3DDeviceEnum*)pArg;
    CStr cText(0x800u);
    BOOL bHal = (psDesc->dwDevCaps & D3DDEVCAPS_HWRASTERIZATION) != 0;
    int iDevice = psEnum->cDescArray.Add(1, NULL);
    // (the size of the older structure, 16 bytes too many)
    memcpy(&psEnum->cDescArray[iDevice], psDesc, sizeof(D3DDEVICEDESC));
    if (bHal)
    {
        if (psEnum->m_iHal >= 0)
            g_cLog.Printf("WARNING: Gfx Note: multiple HAL devices detected.");
        psEnum->m_iHal = iDevice;
    }
    return D3DENUMRET_OK;
}

// FUNCTION: AOA_2_8_0 0x5193a0
// ?SetPosition@CDx3DSurface@@QAEXHH@Z
void CDx3DSurface::SetPosition(int iX, int iY)
{
    m_iX = iX;
    m_iY = iY;
}

// FUNCTION: AOA_2_8_0 0x5193c0
// ?SetFov@CDx3DSurface@@QAEXM@Z
void CDx3DSurface::SetFov(float fFov)
{
    SetProjection(fFov, m_fNear, m_fFar, false);
}

// FUNCTION: AOA_2_8_0 0x5193e0
// ?SetClip@CDx3DSurface@@QAEXMM@Z
void CDx3DSurface::SetClip(float fNear, float fFar)
{
    SetProjection(m_fFov, fNear, fFar, false);
}

// FUNCTION: AOA_2_8_0 0x519400
// ?SetSize@CDx3DSurface@@QAEXHH_N@Z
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

// FUNCTION: AOA_2_8_0 0x519460
// ?SetProjection@CDx3DSurface@@QAEXMMM_N@Z
void CDx3DSurface::SetProjection(float fFov, float fNear, float fFar, bool bForce)
{
    if (m_pTarget == NULL)
        return;
    if (!bForce && m_fFov == fFov && m_fNear == fNear && m_fFar == fFar)
        return;

    m_fFov = fFov;
    m_fNear = fNear;
    int iHalfW = m_iWidth / 2;
    int iHalfH = m_iHeight / 2;
    m_fViewDist = iHalfW / (float)tan(fFov * 0.5f);
    m_fFar = fFar;
    float fFovV = 2.0f * (float)atan(iHalfH / m_fViewDist);

    m_mProjection = ProjectionMatrix(fNear, fFar, fFov, fFovV);
    IDirect3DDevice7* pDevice = m_pDevice;
    if (pDevice != NULL)
        pDevice->SetTransform(D3DTRANSFORMSTATE_PROJECTION, &m_mProjection);
}

static inline SRect CopyOf(const SRect& rcFrom)
{
    SRect rc;
    rc = rcFrom;
    return rc;
}

// FUNCTION: AOA_2_8_0 0x519570
// ?Present@CDx3DSurface@@QAEHPAVCDxSurface@@HH@Z
int CDx3DSurface::Present(CDxSurface* pDest, int iX, int iY)
{
    if (pDest->m_cSurfaceList[0].sDDSD.ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE)
    {
        const SRect& rcTarget = m_pTarget->m_rcArea;
        SRect rc = CopyOf(pDest->m_rcArea);
        rc.left += m_iX;
        rc.right = rc.left + (rcTarget.right - rcTarget.left);
        rc.top += m_iY;
        rc.bottom = rc.top + (rcTarget.bottom - rcTarget.top);
        return m_pTarget->BltTo(pDest->m_cSurfaceList[0].piDxSurface, (RECT*)&rc, 0, NULL);
    }
    else
    {
        POINT pt;
        pt.x = iX;
        pt.y = iY;
        return m_pTarget->Blit(pDest, &pt, NULL);
    }
}

// TEMPLATE: AOA_2_8_0 0x519630
// ?Remove@?$CVarArray@U_D3DDeviceDesc7@@@@QAEXJJ@Z
