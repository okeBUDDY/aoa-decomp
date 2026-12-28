// D:\dv\aoa\Src\DirectXCode\Dx3DSurface.cpp: the Direct3D device and what it
// draws to.
#include "Dx3DSurface.hpp"
#include <math.h>
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "DxErrorString.hpp"
#include "GfxMesh.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#line 15 "D:\\dv\\aoa\\Src\\DirectXCode\\Dx3DSurface.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 15 "Z:\\src\\Dx7Api\\Dx3DSurface.cpp"
#endif

#define PIXEL_BITS_HIGH 32  // of a pixel's depth, or of its color
#define PIXEL_BITS_MIDDLE 24
#define PIXEL_BITS_LOW 16
#define DEFAULT_NEAR 10.0f
#define DEFAULT_FAR 70000.0f
#define DEVICE_TEXT_LEN 0x800u

// The asserts' name for g_pcGfx.

// FUNCTION: AOA_2_8_0 0x518750
// ??0CDx3DSurface@@QAE@XZ
CDx3DSurface::CDx3DSurface() {
  m_bManageRenderTarget = true;
  m_pcZBuffer = NULL;
  m_pcTarget = NULL;
  m_piD3D = NULL;
  m_piDevice = NULL;
  m_psHal = NULL;
  memset(&m_sCaps, 0, sizeof(m_sCaps));
  m_dwRenderDepths = 0u;
  m_dwZDepths = 0u;
  m_iX = 0;
  m_iY = 0;
  m_iWidth = 0;
  m_iHeight = 0;
  m_fFov = 0.0f;
  m_fViewDist = 0.0f;
  m_fNear = 0.0f;
  m_fFar = 0.0f;
  memset(&m_mProjection, 0, sizeof(m_mProjection));
  m_bUnused = false;
}

// FUNCTION: AOA_2_8_0 0x518840
// ??1CDxStageStates@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x5188E0
// ??1CDx3DSurface@@QAE@XZ
CDx3DSurface::~CDx3DSurface() { FreeAll(); }

// FUNCTION: AOA_2_8_0 0x5189E0
// ??1CDxRenderStates@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x518A50
// ?Destroy@CDx3DSurface@@QAEXXZ
#if AOA_VERSION >= AOA_2_9_2
void CDx3DSurface::Destroy() {
  FreeSurfaces();
  SAFE_RELEASE(m_piD3D);
}

// FUNCTION: AOA_2_9_2 0x553BE0
// ?FreeSurfaces@CDx3DSurface@@QAEXXZ
void CDx3DSurface::FreeSurfaces() {
  FreeZBuffer();
  FreeTarget();
}
#else
void CDx3DSurface::Destroy() { FreeAll(); }
#endif

// FUNCTION: AOA_2_8_0 0x518AB0
// ?ResetTargets@CDx3DSurface@@QAEXXZ
void CDx3DSurface::ResetTargets() {
  if (m_pcZBuffer) m_pcZBuffer->Reset(false, 0);
  if (m_pcTarget) m_pcTarget->Reset(false, 0);
}

// a value, or fDefault where it is 0
static inline float ValueOr(const float& rfValue, float fDefault) {
  if (rfValue != 0.0f) return rfValue;
  return fDefault;
}

// FUNCTION: AOA_2_8_0 0x518AE0
// ?Create@CDx3DSurface@@QAEXUSRect@@PAVCDxSurface@@@Z
void CDx3DSurface::Create(SRect rc, CDxSurface* pcTarget) {
#line 106
  AOA_ASSERT(g_pcGfx->IsInit());
  FreeAll();
  // draw on the surface given, or on one of its own
  if (pcTarget) {
    m_bManageRenderTarget = false;
    m_pcTarget = pcTarget;
  } else {
    m_bManageRenderTarget = true;
    m_pcTarget = new CDxSurface;
    m_pcTarget->SetPlain(rc.right - rc.left + 1, rc.bottom - rc.top + 1, 0,
                         true);
    m_pcTarget->Allocate(1u, false, false);
  }
  m_iWidth = m_pcTarget->GetSurfWidth();
  m_iHeight = m_pcTarget->GetSurfHeight();

  // Direct3D, and the device to use: the graphics card if it can
  HRESULT hr =
      g_pcGfx->m_piDD->QueryInterface(IID_IDirect3D7, (void**)&m_piD3D);
  if (hr != DD_OK) {
#line LINE_IN(129, 129, 130)
    DxReportError(hr, "(Error) D3D QueryInterface", __FILE__, __LINE__);
#line LINE_IN(129, 129, 130)
    AOA_ASSERT(false);
  }
  g_cLog.Printf("(LoginTrace) D3D interface query (%s)",
                DxErrorString(QUERY_RESULT(hr)));

  m_sDeviceEnum.Reset();
  hr = m_piD3D->EnumDevices(EnumDevice, &m_sDeviceEnum);
  if (hr != DD_OK) g_cLog.Printf("ERROR [Gfx] Failed to enum devices.");
#line 141
  AOA_ASSERT(m_sDeviceEnum.cDescArray.GetCount() > 0);
  D3DDEVICEDESC7* psDesc;
  if (m_sDeviceEnum.m_iHal < 0) {
    g_cLog.Printf("WARNING [Gfx]: HAL not detected. Using HEL.");
    psDesc = &m_sDeviceEnum.cDescArray[0u];
  } else {
    psDesc = &m_sDeviceEnum.cDescArray[m_sDeviceEnum.m_iHal];
    m_psHal = psDesc;
  }
  DWORD dwDepths = psDesc->dwDeviceRenderBitDepth;
  m_dwRenderDepths = dwDepths;
  m_dwZDepths = psDesc->dwDeviceZBufferBitDepth;

  // the depth buffer, as small as the device can
  int iZBits = 0;
  if (!(m_dwZDepths & DDBD_16)) {
    if (!(m_dwZDepths & DDBD_24)) {
      if (!(m_dwZDepths & DDBD_32))
        g_cLog.Printf("ERROR: Unsupported Z-Buffer depth [%x]", m_dwZDepths);
      else
        iZBits = PIXEL_BITS_HIGH;
    } else
      iZBits = PIXEL_BITS_MIDDLE;
  } else
    iZBits = PIXEL_BITS_LOW;

  g_cLog.Printf("(LoginTrace) Attaching Z-Buffer");
  IDirectDrawSurface7* piDDS =
      m_pcTarget->m_cSurfaceList[m_pcTarget->m_uActiveSurfaceIndex].piDxSurface;
#line 181
  AOA_ASSERT(piDDS);
  m_pcZBuffer = new CDxSurface;
  m_pcZBuffer->SetZBuffer(m_pcTarget->m_dwSurfWidth, m_pcTarget->m_dwSurfHeight,
                          iZBits);
  m_pcZBuffer->Allocate(1u, false, false);
  IDirectDrawSurface7* piZ = m_pcZBuffer->m_cSurfaceList[0u].piDxSurface;
  hr = piDDS->AddAttachedSurface(piZ);
  if (hr != DD_OK)
    DxLog(g_pcGfx, "Unable to attach Z-Buffer to Render Target [%s]",
          DxErrorString(hr));

  // the depth of the target, to tell why creating the device failed
  DWORD dwDepth = 0u;
  switch (m_pcTarget->m_uBitCount) {
    case PIXEL_BITS_HIGH:
      dwDepth = DDBD_32;
      break;
    case PIXEL_BITS_MIDDLE:
      dwDepth = DDBD_24;
      break;
    case PIXEL_BITS_LOW:
      dwDepth = DDBD_16;
      break;
  }

  g_cLog.Printf("(LoginTrace) Creating 3D Device");
  // the 3D device: the graphics card, then the two that calculate it
  bool bCreated = false;
  if (m_psHal) {
    hr = m_piD3D->CreateDevice(IID_IDirect3DHALDevice, piDDS, &m_piDevice);
    if (hr == DD_OK)
      bCreated = true;
    else {
#line LINE_IN(216, 216, 217)
      DxReportError(hr, "(Warning) CreateDevice", __FILE__, __LINE__);
    }
  } else
    g_cLog.Printf("WARNING: D3D Hardware Abstraction Layer unavailable.");
  if (!bCreated) {
    g_cLog.Printf("[Gfx] Trying MMX.");
    hr = m_piD3D->CreateDevice(IID_IDirect3DMMXDevice, piDDS, &m_piDevice);
    if (hr != DD_OK) {
      g_cLog.Printf("[Gfx] Trying RGB.");
      hr = m_piD3D->CreateDevice(IID_IDirect3DRGBDevice, piDDS, &m_piDevice);
      if (hr != DD_OK) {
        FreeAll();
        if ((dwDepth & m_dwRenderDepths) != dwDepth) {
          g_cLog.Printf("ERROR: Unsupported Render mode.");
          return;
        }
        FreeAll();
        g_cLog.Printf("ERROR: Unable to create D3D Device.");
#line LINE_IN(247, 247, 248)
        DxReportError(hr, "(Error) D3D CreateDevice", __FILE__, __LINE__);
#line LINE_IN(247, 247, 248)
        AOA_ASSERT(false);
        return;
      }
    }
  }

  // what it can do
  hr = m_piDevice->GetCaps(&m_sCaps);
  if (hr != DD_OK) {
#line LINE_IN(255, 255, 256)
    DxReportError(hr, "(Warning) D3D GetCaps", __FILE__, __LINE__);
  }
  if (!m_psHal && (m_sCaps.dwDevCaps & D3DDEVCAPS_HWRASTERIZATION))
    m_psHal = &m_sCaps;

  m_cStageStates.Init(m_piDevice);
  m_cRenderStates.Init(m_piDevice);

  // it draws on the whole surface
  D3DVIEWPORT7 sViewport;
  sViewport.dwX = 0u;
  sViewport.dwY = 0u;
  sViewport.dwWidth = m_iWidth;
  sViewport.dwHeight = m_iHeight;
  sViewport.dvMinZ = 0.0f;
  sViewport.dvMaxZ = 1.0f;
  hr = m_piDevice->SetViewport(&sViewport);
  if (hr != DD_OK) {
#line LINE_IN(282, 282, 283)
    DxReportError(hr, "(Error) D3D SetViewport", __FILE__, __LINE__);
#line LINE_IN(282, 282, 283)
    AOA_ASSERT(false);
  }
#if AOA_VERSION < AOA_2_9_2
  m_pcTarget->Fill(&m_pcTarget->m_rcArea, 0);
#endif

  SetProjection(ValueOr(m_fFov, QUARTER_PI), ValueOr(m_fNear, DEFAULT_NEAR),
                ValueOr(m_fFar, DEFAULT_FAR), false);
  g_cLog.Printf("[Gfx] D3D Initialized.");
}

// FUNCTION: AOA_2_8_0 0x5191E0
// ?EnumDevice@CDx3DSurface@@SGJPAD0PAU_D3DDeviceDesc7@@PAX@Z
HRESULT CALLBACK CDx3DSurface::EnumDevice(LPSTR pcDesc, LPSTR pcName,
                                          LPD3DDEVICEDESC7 psDesc,
                                          LPVOID pArg) {
  SDx3DDeviceEnum* psEnum = (SDx3DDeviceEnum*)pArg;
  CStr cText(DEVICE_TEXT_LEN, true);
  BOOL bHal = (psDesc->dwDevCaps & D3DDEVCAPS_HWRASTERIZATION) != 0u;
  int iDevice = psEnum->cDescArray.Add(1u, NULL);
  // (the size of the older structure, 16 bytes too many)
  memcpy(&psEnum->cDescArray[iDevice], psDesc, sizeof(D3DDEVICEDESC));
  if (bHal) {
    if (psEnum->m_iHal >= 0)
      g_cLog.Printf("WARNING: Gfx Note: multiple HAL devices detected.");
    psEnum->m_iHal = iDevice;
  }
  return D3DENUMRET_OK;
}

// FUNCTION: AOA_2_8_0 0x5193A0
// ?SetPosition@CDx3DSurface@@QAEXHH@Z
void CDx3DSurface::SetPosition(int iX, int iY) {
  m_iX = iX;
  m_iY = iY;
}

// FUNCTION: AOA_2_8_0 0x5193C0
// ?SetFov@CDx3DSurface@@QAEXM@Z
void CDx3DSurface::SetFov(float fFov) {
  SetProjection(fFov, m_fNear, m_fFar, false);
}

// FUNCTION: AOA_2_8_0 0x5193E0
// ?SetClip@CDx3DSurface@@QAEXMM@Z
void CDx3DSurface::SetClip(float fNear, float fFar) {
  SetProjection(m_fFov, fNear, fFar, false);
}

// FUNCTION: AOA_2_8_0 0x519400
// ?SetSize@CDx3DSurface@@QAEXHH_N@Z
void CDx3DSurface::SetSize(int iWidth, int iHeight, bool bUpdate) {
  if (m_iWidth != iWidth || m_iHeight != iHeight) {
    m_iWidth = iWidth;
    m_iHeight = iHeight;
    if (bUpdate) SetProjection(m_fFov, m_fNear, m_fFar, true);
  }
}

// FUNCTION: AOA_2_8_0 0x519460
// ?SetProjection@CDx3DSurface@@QAEXMMM_N@Z
void CDx3DSurface::SetProjection(float fFov, float fNear, float fFar,
                                 bool bForce) {
  if (m_pcTarget == NULL) return;
  if (!bForce && m_fFov == fFov && m_fNear == fNear && m_fFar == fFar) return;

  m_fFov = fFov;
  m_fNear = fNear;
  int iHalfW = m_iWidth / 2;
  int iHalfH = m_iHeight / 2;
  m_fViewDist = iHalfW / (float)tan(fFov * 0.5f);
  m_fFar = fFar;
  float fFovV = 2.0f * (float)atan(iHalfH / m_fViewDist);

  m_mProjection = ProjectionMatrix(fNear, fFar, fFov, fFovV);
  IDirect3DDevice7* pDevice = m_piDevice;
  if (pDevice != NULL)
    pDevice->SetTransform(D3DTRANSFORMSTATE_PROJECTION, &m_mProjection);
}

// a copy of a rectangle
static inline SRect CopyOf(const SRect& rcFrom) {
  SRect rc;
  rc = rcFrom;
  return rc;
}

// Copies the finished picture to pDest: to its place on the screen if pDest is
// the primary surface, else to (iX, iY).
// FUNCTION: AOA_2_8_0 0x519570
// ?Present@CDx3DSurface@@QAEHPAVCDxSurface@@HH@Z
int CDx3DSurface::Present(CDxSurface* pDest, int iX, int iY) {
  if (pDest->m_cSurfaceList[0u].sDDSD.ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) {
    const SRect& rcTarget = m_pcTarget->m_rcArea;
#if AOA_VERSION >= AOA_2_9_2
    SRect rc;
    rc.left = iX;
    rc.top = iY;
    rc.right = rc.left + (rcTarget.right - rcTarget.left);
    rc.bottom = rc.top + (rcTarget.bottom - rcTarget.top);
#else
    SRect rc = CopyOf(pDest->m_rcArea);
    rc.left += m_iX;
    rc.right = rc.left + (rcTarget.right - rcTarget.left);
    rc.top += m_iY;
    rc.bottom = rc.top + (rcTarget.bottom - rcTarget.top);
#endif
    return m_pcTarget->BltTo(pDest->m_cSurfaceList[0u].piDxSurface, &rc, 0,
                             NULL);
  } else {
    POINT pt;
    pt.x = iX;
    pt.y = iY;
    return m_pcTarget->Blit(pDest, &pt, NULL);
  }
}

// TEMPLATE: AOA_2_8_0 0x519630
// ?Remove@?$CVarArray@U_D3DDeviceDesc7@@@@QAEXJJ@Z
