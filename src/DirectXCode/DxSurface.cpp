#line 2 "D:\\dv\\aoa\\Src\\DirectXCode\\DxSurface.cpp"
// DirectXCode\DxSurface.cpp: the DirectDraw surface wrapper.
#include <time.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include <memory.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include <ddraw.h>
#include "Dx7Api.hpp"
#include "TgaReader.hpp"
#include "DxErrorString.hpp"

extern CLogFile g_cReportLog;            // 0x5e41c8

// running count of surfaces made; each takes the next value as its ID
// at 0x5de490
// GLOBAL: AOA_2_8_0 0x5de490
DWORD g_dwDxSurfaceCount = 1;

// FUNCTION: AOA_2_8_0 0x548660
// ??0CDxSurface@@QAE@XZ
CDxSurface::CDxSurface()
{
    m_dwId = g_dwDxSurfaceCount;
    g_dwDxSurfaceCount++;
    m_bLocked = false;
    m_bOpaque = false;
    m_dwBackBuffer = 0;
    m_hCurDC = NULL;
    m_iDCCount = 0;
    m_adwUnk11c[0] = 0;
    m_adwUnk11c[1] = 0;
    m_adwUnk11c[2] = 0;
    m_dwKind = 0;
    Free();
    m_cRowStarts.m_uGrowBy = 1;
}

// FUNCTION: AOA_2_8_0 0x548740
// ??1CDxSurface@@UAE@XZ
CDxSurface::~CDxSurface()
{
    Free();
}

// SYNTHETIC: AOA_2_8_0 0x548720
// ??_GCDxSurface@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x5487e0
// ?SetPrimary@CDxSurface@@QAEXXZ
void CDxSurface::SetPrimary()
{
    Free();
    m_ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_3DDEVICE;
    m_ddsd.dwFlags = DDSD_CAPS;
    m_bConfigInit = true;
}

// What the format searches below look for, and the best one found so far.
struct SDxFormatSearch
{
    unsigned int   uBits;                 // +0x00 bits per pixel wanted
    unsigned int   uMaxAlphaBits;         // +0x04
    unsigned int   uAlphaBits;            // +0x08 of the format found
    DDSURFACEDESC2 sDesc;                 // +0x0c the format found
    bool           bFound;                // +0x88 a perfect one: the search ends

    SDxFormatSearch()
    {
        uBits = 0;
        uMaxAlphaBits = 0;
        uAlphaBits = 0;
        bFound = false;
    }
};

HRESULT CALLBACK EnumTextureCallback(DDPIXELFORMAT* psFormat, void* pvSearch);        // 0x54b620
HRESULT CALLBACK EnumSurfaceCallback(IDirectDrawSurface7* piSurface, DDSURFACEDESC2* psDesc, void* pvSearch);  // 0x54b6e0
HRESULT CALLBACK EnumAlphaTextureCallback(DDPIXELFORMAT* psFormat, void* pvSearch);   // 0x54b770
HRESULT CALLBACK EnumZBufferCallback(DDPIXELFORMAT* psFormat, void* pvDest);          // 0x54b880

// reports the cause in the report log before the assert ends the program
#define DX_ASSERT_LOG(exp, args) \
    if (!(exp)) { g_cReportLog.Printf args; g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", #exp, __FILE__, __LINE__); _exit(2); }

#line 74
// FUNCTION: AOA_2_8_0 0x548810
// ?SetFormat@CDxSurface@@QAEPAU_DDPIXELFORMAT@@HHH_N@Z
DDPIXELFORMAT* CDxSurface::SetFormat(int iWidth, int iHeight, int iBits, bool b3DDevice)
{
#line 101
    AOA_ASSERT(g_pcGfx);
    AOA_ASSERT(g_pcGfx->GetDev());
    IDirect3DDevice7* pDevice = g_pcGfx->GetDev();
    Free();
    m_ddsd.ddsCaps.dwCaps |= DDSCAPS_TEXTURE;
    m_ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    m_ddsd.dwWidth = iWidth;
    m_ddsd.dwHeight = iHeight;
    if (b3DDevice || g_cDxSettings.m_bFlag2)
        m_ddsd.ddsCaps.dwCaps |= DDSCAPS_3DDEVICE;
    m_ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_TEXTURESTAGE;
    if (!b3DDevice)
        m_ddsd.ddsCaps.dwCaps2 |= DDSCAPS2_TEXTUREMANAGE | DDSCAPS2_HINTDYNAMIC;
    SDxFormatSearch sSearch;
    memset(&sSearch, 0, sizeof(sSearch));
    sSearch.uBits = iBits;
    sSearch.uMaxAlphaBits = (unsigned int)iBits >= 32 ? g_cDxSettings.m_uMaxAlphaBits : 0;
    if ((unsigned int)iBits >= 32)
        pDevice->EnumTextureFormats(EnumAlphaTextureCallback, &sSearch);
    else
        pDevice->EnumTextureFormats(EnumTextureCallback, &sSearch);
    DDPIXELFORMAT* psFormat = &m_ddsd.ddpfPixelFormat;
    *psFormat = sSearch.sDesc.ddpfPixelFormat;
    m_ddsd.dwFlags |= DDSD_PIXELFORMAT;
    m_bUseBackup = true;
    m_bConfigInit = true;
    return psFormat;
}

#line 130
// FUNCTION: AOA_2_8_0 0x5489a0
// ?SetAlphaFormat@CDxSurface@@QAEPAU_DDPIXELFORMAT@@HHH_N@Z
DDPIXELFORMAT* CDxSurface::SetAlphaFormat(int iWidth, int iHeight, int iAlphaBits, bool b3DDevice)
{
#line 143
    AOA_ASSERT(g_pcGfx);
    AOA_ASSERT(g_pcGfx->GetDev());
    IDirect3DDevice7* pDevice = g_pcGfx->GetDev();
    Free();
    m_ddsd.ddsCaps.dwCaps |= DDSCAPS_TEXTURE;
    m_ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    m_ddsd.dwWidth = iWidth;
    m_ddsd.dwHeight = iHeight;
    if (b3DDevice || g_cDxSettings.m_bFlag2)
        m_ddsd.ddsCaps.dwCaps |= DDSCAPS_3DDEVICE;
    m_ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_TEXTURESTAGE;
    if (!b3DDevice)
        m_ddsd.ddsCaps.dwCaps2 |= DDSCAPS2_TEXTUREMANAGE;
    SDxFormatSearch sSearch;
    memset(&sSearch, 0, sizeof(sSearch));
    sSearch.uMaxAlphaBits = iAlphaBits;
    sSearch.uBits = (unsigned int)iAlphaBits < 8 ? 16 : 32;
    pDevice->EnumTextureFormats(EnumAlphaTextureCallback, &sSearch);
    DDPIXELFORMAT* psFormat = &m_ddsd.ddpfPixelFormat;
    *psFormat = sSearch.sDesc.ddpfPixelFormat;
    m_ddsd.dwFlags |= DDSD_PIXELFORMAT;
    m_bUseBackup = true;
    m_bConfigInit = true;
    return psFormat;
}

// FUNCTION: AOA_2_8_0 0x548b10
// ?SetBumpMap@CDxSurface@@QAEXKK@Z
void CDxSurface::SetBumpMap(DWORD dwWidth, DWORD dwHeight)
{
    Free();
    m_ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    m_ddsd.ddsCaps.dwCaps = DDSCAPS_VIDEOMEMORY | DDSCAPS_TEXTURE;
    m_ddsd.dwWidth = dwWidth;
    m_ddsd.dwHeight = dwHeight;
    m_ddsd.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
    m_ddsd.ddpfPixelFormat.dwFlags = DDPF_BUMPDUDV;
    m_ddsd.ddpfPixelFormat.dwBumpBitCount = 16;
    m_ddsd.ddpfPixelFormat.dwBumpDuBitMask = 0xff;
    m_ddsd.ddpfPixelFormat.dwBumpDvBitMask = 0xff00;
    m_ddsd.ddpfPixelFormat.dwBumpLuminanceBitMask = 0;
    m_bUseBackup = true;
    m_bConfigInit = true;
}

#line 187
// FUNCTION: AOA_2_8_0 0x548b90
// ?SetPlain@CDxSurface@@QAEHHHH_N@Z
int CDxSurface::SetPlain(int iWidth, int iHeight, int iBits, bool b3DDevice)
{
#line 200
    AOA_ASSERT(g_pcGfx);
    AOA_ASSERT(g_pcGfx->GetDD());
    Free();
    m_ddsd.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN;
    if (b3DDevice)
        m_ddsd.ddsCaps.dwCaps |= DDSCAPS_3DDEVICE;
    m_ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
    m_ddsd.dwWidth = iWidth;
    m_ddsd.dwHeight = iHeight;
    if (iBits)
    {
        DDSURFACEDESC2 sDesc = m_ddsd;
        sDesc.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
        sDesc.dwFlags |= DDSD_PIXELFORMAT;
        sDesc.ddpfPixelFormat.dwFlags = DDPF_RGB;
        sDesc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
        SDxFormatSearch sSearch;
        memset(&sSearch, 0, sizeof(sSearch));
        sSearch.uBits = iBits;
        HRESULT hr = g_pcGfx->GetDD()->EnumSurfaces(DDENUMSURFACES_CANBECREATED | DDENUMSURFACES_MATCH,
            &sDesc, &sSearch, EnumSurfaceCallback);
        if (hr)
#line 226
            DxReportError(hr, "(Error) PlainSurface Enum", __FILE__, __LINE__);
        if (sSearch.sDesc.ddpfPixelFormat.dwRGBBitCount == iBits)
        {
            m_ddsd = sSearch.sDesc;
            m_ddsd.dwFlags |= DDSD_PIXELFORMAT;
        }
        else
            DxLog(g_pcGfx, "%dbit plain surface NOT available. Best Match(%d)", iBits,
                sSearch.sDesc.ddpfPixelFormat.dwRGBBitCount);
    }
    m_bUseBackup = false;
    m_bConfigInit = true;
    return m_ddsd.ddpfPixelFormat.dwRGBBitCount;
}

#line 241
// FUNCTION: AOA_2_8_0 0x548d70
// ?SetZBuffer@CDxSurface@@QAEXHHH@Z
void CDxSurface::SetZBuffer(int iWidth, int iHeight, int iBits)
{
#line 247
    AOA_ASSERT(g_pcGfx);
    IDirect3D7* piD3D = g_pcGfx->GetD3D();
    AOA_ASSERT(piD3D);
    Free();
    memset(&m_ddsd, 0, sizeof(m_ddsd));
    m_ddsd.dwSize = sizeof(m_ddsd);
    m_ddsd.ddpfPixelFormat.dwZBufferBitDepth = iBits;
    HRESULT hr = piD3D->EnumZBufferFormats(IID_IDirect3DHALDevice, EnumZBufferCallback, &m_ddsd.ddpfPixelFormat);
    if (hr == DDERR_NOZBUFFERHW)
    {
        DxLog(g_pcGfx, "[EnumZBufferFormats]: Attempting Emulation Z-buffer.");
        hr = piD3D->EnumZBufferFormats(IID_IDirect3DMMXDevice, EnumZBufferCallback, &m_ddsd.ddpfPixelFormat);
        if (hr)
        {
            hr = piD3D->EnumZBufferFormats(IID_IDirect3DRGBDevice, EnumZBufferCallback, &m_ddsd.ddpfPixelFormat);
            if (!hr)
                DxLog(g_pcGfx, "[EnumZBufferFormats]: Using RGB Emulation Z-buffer.");
        }
        else
            DxLog(g_pcGfx, "[EnumZBufferFormats]: Using MMX Emulation Z-buffer.");
    }
    if (hr)
    {
#line 272
        DxReportError(hr, "(Error) EnumZBufferFormats", __FILE__, __LINE__); AOA_ASSERT(false);
    }
    if (m_ddsd.ddpfPixelFormat.dwSize)
    {
        m_ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
        m_ddsd.dwWidth = iWidth;
        m_ddsd.dwHeight = iHeight;
        m_ddsd.ddsCaps.dwCaps = DDSCAPS_ZBUFFER;
        m_bConfigInit = true;
    }
}

#line 288
// FUNCTION: AOA_2_8_0 0x548f10
// ?Allocate@CDxSurface@@QAE_NI_N0@Z
bool CDxSurface::Allocate(unsigned int uSurfaceCount, bool bSystem, bool bBackup)
{
#line 319
    AOA_ASSERT(m_bConfigInit);
    AOA_ASSERT(uSurfaceCount);
    AOA_ASSERT(g_pcGfx);
    IDirectDraw7* piDD = g_pcGfx->GetDD(); AOA_ASSERT(g_pcGfx->GetDD());
    m_uWidth = m_ddsd.dwWidth;
    m_uHeight = m_ddsd.dwHeight;
    if (bSystem)
        SetSystemMemory();
    if (uSurfaceCount > 1)
    {
        m_ddsd.dwBackBufferCount = uSurfaceCount - 1;
        m_ddsd.dwFlags |= DDSD_BACKBUFFERCOUNT;
        if (!(m_ddsd.ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) || g_pcGfx->m_iMode == 2)
        {
            m_ddsd.ddsCaps.dwCaps |= DDSCAPS_COMPLEX;
            m_ddsd.ddsCaps.dwCaps |= DDSCAPS_FLIP;
        }
    }
    CStr cDesc(0x1000);
    m_cSurfaceList.SetSize(uSurfaceCount);
    m_cSurfaceList.Fill(0);
    SDxSurfaceBuffer* psInfo = m_cSurfaceList.m_pacList;
    HRESULT hr;
    do
    {
        hr = piDD->CreateSurface(&m_ddsd, &psInfo->piDxSurface, NULL);
        if (hr == DDERR_OUTOFVIDEOMEMORY)
        {
            DxLog(g_pcGfx, "[WARNING] Insufficient video memory for surface [W:%d, H:%d, Bpp:%d], creating using system memory.",
                m_ddsd.dwWidth, m_ddsd.dwHeight, m_ddsd.ddpfPixelFormat.dwRGBBitCount);
            SetSystemMemory();
        }
        else if (hr == DDERR_NOEXCLUSIVEMODE && uSurfaceCount > 1)
        {
            if ((m_ddsd.ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) == DDSCAPS_PRIMARYSURFACE)
            {
                DxLog(g_pcGfx, "ok Why? HRESULT(%s)", DxErrorString(hr));
                uSurfaceCount = 1;
                if (m_cSurfaceList.m_uCount > 1)
                    m_cSurfaceList.Remove(1, m_cSurfaceList.m_uCount - 1);
                m_ddsd.dwBackBufferCount = 0;
                m_ddsd.dwFlags &= ~DDSD_BACKBUFFERCOUNT;
                m_ddsd.ddsCaps.dwCaps &= ~(DDSCAPS_COMPLEX | DDSCAPS_FLIP);
            }
            else
            {
                DxLog(g_pcGfx, "[ERROR] Attempted to create a multi-surface chain without exclusive mode.");
                DxLog(g_pcGfx, "[CreateSurface] [%s]", DxSurfaceString(&cDesc, &m_ddsd));
#line 396
                AOA_ASSERT(false);
            }
        }
        else if (hr == DDERR_TOOBIGWIDTH)
        {
            g_cReportLog.Printf("(Warning) Surface(%d,%d,%d) too big for hardware caps.", m_ddsd.dwWidth, m_ddsd.dwHeight,
                m_ddsd.dwWidth, m_ddsd.ddpfPixelFormat.dwRGBBitCount);
            m_cSurfaceList.Remove(-1, -1);
            return false;
        }
        else if (hr == DDERR_NOZBUFFERHW)
        {
            g_cReportLog.Printf("(Warning) Unable to create Z-Buffer[%d] in video memory.", m_ddsd.ddpfPixelFormat.dwZBufferBitDepth);
            if (m_ddsd.ddsCaps.dwCaps & DDSCAPS_SYSTEMMEMORY)
            {
                g_cReportLog.Printf("(Error) Unable to create Z-Buffer[%d] in system memory.", m_ddsd.ddpfPixelFormat.dwZBufferBitDepth);
                return false;
            }
            SetSystemMemory();
        }
        else if (hr == DDERR_NOTEXTUREHW)
        {
            g_cReportLog.Printf("(WARNING) Unable to create texture (%d,%d,%d) in video memory, attempting system memory",
                m_ddsd.dwWidth, m_ddsd.dwHeight, m_ddsd.ddpfPixelFormat.dwRGBBitCount);
            m_ddsd.ddsCaps.dwCaps &= ~(DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM | DDSCAPS_ALLOCONLOAD);
            m_ddsd.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY | DDSCAPS_TEXTURE;
        }
        else if (hr)
        {
            g_cReportLog.Printf("(Error) CreateSurface(%s) failed (%d,%d,%d) : (%s)", m_cName.Str(), m_ddsd.dwWidth,
                m_ddsd.dwHeight, m_ddsd.ddpfPixelFormat.dwRGBBitCount, DxErrorString(hr));
            return false;
        }
    }
    while (hr);
#line 433
    AOA_ASSERT(psInfo->piDxSurface);
    if (!m_ddsd.dwWidth || !m_ddsd.dwHeight)
    {
        DDSURFACEDESC2 sDesc = m_ddsd;
        piDD->GetDisplayMode(&sDesc);
        m_ddsd.dwHeight = sDesc.dwHeight;
        m_ddsd.dwWidth = sDesc.dwWidth;
    }
    memset(&psInfo->sDDSD, 0, sizeof(psInfo->sDDSD));
    psInfo->sDDSD.dwSize = sizeof(psInfo->sDDSD);
    psInfo->piDxSurface->GetSurfaceDesc(&psInfo->sDDSD);
    m_rcSurface.SetPos(0, 0);
    m_rcSurface.SetSize(psInfo->sDDSD.dwWidth, psInfo->sDDSD.dwHeight);
    m_rcArea = m_rcSurface;
    DxLog(g_pcGfx, "(%s) surface(%d) created[%s]", m_cName.Str(), 0, DxSurfaceString(&cDesc, &psInfo->sDDSD));
    if (bBackup && (m_ddsd.ddsCaps.dwCaps & DDSCAPS_ZBUFFER) != DDSCAPS_ZBUFFER
        && (m_ddsd.ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) != DDSCAPS_PRIMARYSURFACE)
    {
        for (unsigned int i = 0; i < m_cSurfaceList.m_uCount; i++)
        {
            if (IsVideoMemory(i))
            {
                psInfo = &m_cSurfaceList[i];
                DDSURFACEDESC2 sDesc;
                memset(&sDesc, 0, sizeof(sDesc));
                sDesc.dwSize = sizeof(sDesc);
                sDesc.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
                sDesc.dwWidth = psInfo->sDDSD.dwWidth;
                sDesc.dwHeight = psInfo->sDDSD.dwHeight;
                sDesc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY | DDSCAPS_OFFSCREENPLAIN;
                if (psInfo->sDDSD.ddsCaps.dwCaps & DDSCAPS_3DDEVICE)
                    sDesc.ddsCaps.dwCaps |= DDSCAPS_3DDEVICE;
                sDesc.ddpfPixelFormat = psInfo->sDDSD.ddpfPixelFormat;
                psInfo->piDxSurfaceBkp = NULL;
                HRESULT ret = piDD->CreateSurface(&sDesc, &psInfo->piDxSurfaceBkp, NULL);
#line 504
                DX_ASSERT_LOG(ret == DD_OK, ("(Error) CreateSurface Backup failed : (%s) (%s)", DxErrorString(ret), DxSurfaceString(&cDesc, &sDesc)));
                DxLog(g_pcGfx, "Bkp Surface Created[%d]: [%s]", i, DxSurfaceString(&cDesc, &sDesc));
            }
        }
    }
    if (!(psInfo->sDDSD.ddsCaps.dwCaps & DDSCAPS_VIDEOMEMORY))
    {
        Lock(true, 0, NULL);
        Unlock(0, NULL);
    }
    SetCurrent(0);
    InitPixelMaskInfo(0);
    for (unsigned int i = 1; i < m_cSurfaceList.m_uCount; i++)
    {
        DDSCAPS2 sCaps;
        memset(&sCaps, 0, sizeof(sCaps));
        sCaps.dwCaps = DDSCAPS_BACKBUFFER;
        HRESULT hr = psInfo->piDxSurface->GetAttachedSurface(&sCaps, &m_cSurfaceList[i].piDxSurface);
        if (hr)
        {
            DxLog(g_pcGfx, "[FATAL ERROR] [%s] Unable to get attached surface interface.", DxErrorString(hr));
#line 540
            AOA_ASSERT(false);
        }
        memset(&m_cSurfaceList[i].sDDSD, 0, sizeof(m_cSurfaceList[i].sDDSD));
        m_cSurfaceList[i].sDDSD.dwSize = sizeof(m_cSurfaceList[i].sDDSD);
        m_cSurfaceList[i].piDxSurface->GetSurfaceDesc(&m_cSurfaceList[i].sDDSD);
        DxLog(g_pcGfx, "Attached surface Info [%d]: [%s]", i, DxSurfaceString(&cDesc, &m_cSurfaceList[i].sDDSD));
        Lock(true, i, NULL);
        Unlock(i, NULL);
        InitPixelMaskInfo(i);
        if (m_rcSurface.right <= 0 || (m_rcSurface.bottom <= 0 && i == 1))
        {
            m_rcSurface.SetAll(0, 0, m_cSurfaceList[i].sDDSD.dwWidth - 1, m_cSurfaceList[i].sDDSD.dwHeight - 1);
            m_rcArea = m_rcSurface;
        }
    }
    if ((m_ddsd.ddsCaps.dwCaps & DDSCAPS_PRIMARYSURFACE) && g_pcGfx->m_iMode == 2)
    {
        Fill(&m_rcArea, 0);
        if (m_cSurfaceList.m_uCount > 1)
        {
            SetCurrent(1);
            Fill(&m_rcArea, 0);
        }
    }
    m_uBitCount = m_cSurfaceList[m_uActiveSurfaceIndex].sDDSD.ddpfPixelFormat.dwRGBBitCount;
    m_dwSurfWidth = m_cSurfaceList[m_uActiveSurfaceIndex].sDDSD.dwWidth;
    m_dwSurfHeight = m_cSurfaceList[m_uActiveSurfaceIndex].sDDSD.dwHeight;
    m_uBytesPerPixel = m_uBitCount >> 3;
    switch (m_uBitCount)
    {
    case 32:
        m_pfnSetPixel = &CDxSurface::SetPixel32;
        m_pfnSetPixelRGBA = (void (CDxSurface::*)(int, int, DWORD))(void (CDxSurface::*)(unsigned int, unsigned int, DWORD))&CDxSurface::SetPixel32;
        m_pfnSetPixelAt = &CDxSurface::SetPixel32;
        m_pfnSetPixelRGBAAt = &CDxSurface::SetPixel32;
        m_pfnGetPixel = &CDxSurface::GetPixel32;
        m_pfnLine = &CDxSurface::Line32;
        m_pfnLineRGBA = &CDxSurface::Line32;
        m_pfnHLine = &CDxSurface::HLine32;
        m_pfnHLineRGBA = &CDxSurface::HLine32;
        m_pfnVLine = &CDxSurface::VLine32;
        m_pfnVLineRGBA = &CDxSurface::VLine32;
        m_pfnGradient = &CDxSurface::NoGradient;
        m_pfnUnk158 = &CDxSurface::NoUnk158;
        m_pfnCopy16 = (PFN_COPY)&CDxSurface::Unsupported;
        m_pfnCopy24 = &CDxSurface::SetImage24To32;
        m_pfnCopy32 = &CDxSurface::CopyImage32;
        break;
    case 24:
        m_pfnSetPixel = &CDxSurface::SetPixel24;
        m_pfnSetPixelRGBA = (void (CDxSurface::*)(int, int, DWORD))(void (CDxSurface::*)(unsigned int, unsigned int, DWORD))&CDxSurface::SetPixel24;
        m_pfnSetPixelAt = &CDxSurface::SetPixel24;
        m_pfnSetPixelRGBAAt = &CDxSurface::SetPixel24;
        m_pfnGetPixel = &CDxSurface::GetPixel24;
        m_pfnLine = &CDxSurface::Line24;
        m_pfnLineRGBA = &CDxSurface::Line24;
        m_pfnHLine = &CDxSurface::HLine24;
        m_pfnHLineRGBA = &CDxSurface::HLine24;
        m_pfnVLine = &CDxSurface::VLine24;
        m_pfnVLineRGBA = &CDxSurface::VLine24;
        m_pfnGradient = &CDxSurface::NoGradient;
        m_pfnUnk158 = &CDxSurface::NoUnk158;
        m_pfnCopy16 = (PFN_COPY)&CDxSurface::Unsupported;
        m_pfnCopy24 = &CDxSurface::NoCopy;
        m_pfnCopy32 = &CDxSurface::SetImage32To24;
        break;
    case 16:
        m_pfnSetPixel = &CDxSurface::SetPixel16;
        m_pfnSetPixelRGBA = &CDxSurface::SetPixelRGBA16;
        m_pfnSetPixelAt = &CDxSurface::SetPixel16;
        m_pfnSetPixelRGBAAt = &CDxSurface::SetPixelRGBA16;
        m_pfnGetPixel = &CDxSurface::GetPixel16;
        m_pfnLine = &CDxSurface::Line16;
        m_pfnLineRGBA = &CDxSurface::LineRGBA16;
        m_pfnHLine = &CDxSurface::HLine16;
        m_pfnHLineRGBA = &CDxSurface::HLineRGBA16;
        m_pfnVLine = &CDxSurface::VLine16;
        m_pfnVLineRGBA = &CDxSurface::VLineRGBA16;
        m_pfnGradient = &CDxSurface::Gradient16;
        m_pfnUnk158 = &CDxSurface::NoUnk158;
        m_pfnCopy16 = &CDxSurface::CopyImage16;
        m_pfnCopy24 = &CDxSurface::SetImage_16From24;
        m_pfnCopy32 = &CDxSurface::SetImage32To16;
        break;
    default:
#line 667
        AOA_ASSERT(false);
    }
    m_cRowStarts.SetSize(m_dwSurfHeight);
    for (int y = 0; y < (int)m_dwSurfHeight; y++)
        m_cRowStarts[y] = y * m_lPitch;
    m_bLocked = true;
    return true;
}

#line 676
// FUNCTION: AOA_2_8_0 0x549d00
// ?Unsupported@CDxSurface@@QAEXXZ
// In the original this is an inline in DxSurface.hpp (its assert names that
// file), emitted out of line because the pixel-op table takes its address.
void CDxSurface::Unsupported()
{
#line 432 "D:\\dv\\aoa\\Src\\DirectXCode\\DxSurface.hpp"
    AOA_ASSERT(false);
}

// FUNCTION: AOA_2_8_0 0x549d30
// ?SetPixel16@CDxSurface@@QAEXIIK@Z
void CDxSurface::SetPixel16(unsigned int x, unsigned int y, DWORD dwColor)
{
    ((WORD*)m_pbBits)[m_uPitchPixels * y + x] = (WORD)dwColor;
}

// FUNCTION: AOA_2_8_0 0x549d50
// ?SetPixelRGBA16@CDxSurface@@QAEXHHK@Z
void CDxSurface::SetPixelRGBA16(int x, int y, DWORD dwColor)
{
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
    ((WORD*)m_pbBits)[m_uPitchPixels * y + x] = (WORD)(
        ((((dwColor >> 16) & 0xff) >> (8 - rcSurf.m_sRed.m_uBits)) << rcSurf.m_sRed.m_uShift) |
        ((((dwColor >> 8) & 0xff) >> (8 - rcSurf.m_sGreen.m_uBits)) << rcSurf.m_sGreen.m_uShift) |
        (((dwColor & 0xff) >> (8 - rcSurf.m_sBlue.m_uBits)) << rcSurf.m_sBlue.m_uShift) |
        (((dwColor >> 24) >> (8 - rcSurf.m_sAlpha.m_uBits)) << rcSurf.m_sAlpha.m_uShift));
}

// FUNCTION: AOA_2_8_0 0x549e00
// ?SetPixel24@CDxSurface@@QAEXIIK@Z
void CDxSurface::SetPixel24(unsigned int x, unsigned int y, DWORD dwColor)
{
    *(DWORD*)(m_pbBits + y * m_lPitch + x * 3) = dwColor;
}

// FUNCTION: AOA_2_8_0 0x549e20
// ?SetPixel32@CDxSurface@@QAEXIIK@Z
void CDxSurface::SetPixel32(unsigned int x, unsigned int y, DWORD dwColor)
{
    ((DWORD*)(m_pbBits + y * m_lPitch))[x] = dwColor;
}

// FUNCTION: AOA_2_8_0 0x549e40
// ?SetPixel16@CDxSurface@@QAEXIK@Z
void CDxSurface::SetPixel16(unsigned int i, DWORD dwColor)
{
    if (m_uWidth == m_uPitchPixels)
        ((WORD*)m_pbBits)[i] = (WORD)dwColor;
    else
        ((WORD*)m_pbBits)[(i / m_uWidth) * m_uPitchPixels + i % m_uWidth] = (WORD)dwColor;
}

// FUNCTION: AOA_2_8_0 0x549e90
// ?SetPixelRGBA16@CDxSurface@@QAEXIK@Z
void CDxSurface::SetPixelRGBA16(unsigned int i, DWORD dwColor)
{
    if (m_uWidth == m_uPitchPixels)
    {
        SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
        ((WORD*)m_pbBits)[i] = (WORD)(
            ((((dwColor >> 16) & 0xff) >> (8 - rcSurf.m_sRed.m_uBits)) << rcSurf.m_sRed.m_uShift) |
            ((((dwColor >> 8) & 0xff) >> (8 - rcSurf.m_sGreen.m_uBits)) << rcSurf.m_sGreen.m_uShift) |
            (((dwColor & 0xff) >> (8 - rcSurf.m_sBlue.m_uBits)) << rcSurf.m_sBlue.m_uShift) |
            (((dwColor >> 24) >> (8 - rcSurf.m_sAlpha.m_uBits)) << rcSurf.m_sAlpha.m_uShift));
    }
    else
    {
        SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
        ((WORD*)m_pbBits)[(i / m_uWidth) * m_uPitchPixels + i % m_uWidth] = (WORD)(
            ((((dwColor >> 16) & 0xff) >> (8 - rcSurf.m_sRed.m_uBits)) << rcSurf.m_sRed.m_uShift) |
            ((((dwColor >> 8) & 0xff) >> (8 - rcSurf.m_sGreen.m_uBits)) << rcSurf.m_sGreen.m_uShift) |
            (((dwColor & 0xff) >> (8 - rcSurf.m_sBlue.m_uBits)) << rcSurf.m_sBlue.m_uShift) |
            (((dwColor >> 24) >> (8 - rcSurf.m_sAlpha.m_uBits)) << rcSurf.m_sAlpha.m_uShift));
    }
}

// FUNCTION: AOA_2_8_0 0x54a000
// ?SetPixel24@CDxSurface@@QAEXIK@Z
void CDxSurface::SetPixel24(unsigned int i, DWORD dwColor)
{
    *(DWORD*)(m_pbBits + (i / m_uWidth) * m_lPitch + (i % m_uWidth) * 3) = dwColor;
}

// FUNCTION: AOA_2_8_0 0x54a040
// ?SetPixel32@CDxSurface@@QAEXIK@Z
void CDxSurface::SetPixel32(unsigned int i, DWORD dwColor)
{
    ((DWORD*)(m_pbBits + (i / m_uWidth) * m_lPitch))[i % m_uWidth] = dwColor;
}

// FUNCTION: AOA_2_8_0 0x54a070
// ?GetPixel16@CDxSurface@@QAEKHH@Z
DWORD CDxSurface::GetPixel16(int x, int y)
{
    return *(DWORD*)(m_pbBits + y * m_lPitch + x * 2);
}

// FUNCTION: AOA_2_8_0 0x54a090
// ?GetPixel24@CDxSurface@@QAEKHH@Z
DWORD CDxSurface::GetPixel24(int x, int y)
{
    return *(DWORD*)(m_pbBits + y * m_lPitch + x * 3);
}

// FUNCTION: AOA_2_8_0 0x54a0b0
// ?GetPixel32@CDxSurface@@QAEKHH@Z
DWORD CDxSurface::GetPixel32(int x, int y)
{
    return ((DWORD*)(m_pbBits + y * m_lPitch))[x];
}

#line 597 "D:\\dv\\aoa\\Src\\DirectXCode\\DxSurface.cpp"
// FUNCTION: AOA_2_8_0 0x54a0d0
// ?CreateLike@CDxSurface@@QAE_NPAUIDirectDrawSurface7@@HH_N1@Z
bool CDxSurface::CreateLike(IDirectDrawSurface7* piDDSurface, int cx, int cy, bool bTexture, bool bSystem)
{
#line 685
    AOA_ASSERT(piDDSurface);
    Free();
    DDSURFACEDESC2 sDesc;
    memset(&sDesc, 0, sizeof(sDesc));
    sDesc.dwSize = sizeof(sDesc);
    piDDSurface->GetSurfaceDesc(&sDesc);
    sDesc.ddpfPixelFormat.dwSize = sizeof(DDPIXELFORMAT);
    piDDSurface->GetPixelFormat(&sDesc.ddpfPixelFormat);
    memset(&m_ddsd, 0, sizeof(m_ddsd));
    m_ddsd.dwSize = sizeof(m_ddsd);
    m_ddsd.ddpfPixelFormat = sDesc.ddpfPixelFormat;
    m_ddsd.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH | DDSD_PIXELFORMAT;
    m_ddsd.dwWidth = cx;
    m_ddsd.dwHeight = cy;
    bool b3DDevice = (sDesc.ddsCaps.dwCaps & DDSCAPS_3DDEVICE) != 0;
    DWORD dwMemory;
    if (b3DDevice)
    {
        m_ddsd.ddsCaps.dwCaps |= DDSCAPS_3DDEVICE;
        dwMemory = sDesc.ddsCaps.dwCaps & (DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM | DDSCAPS_NONLOCALVIDMEM);
    }
    else
        dwMemory = 0;
    if (bTexture)
    {
        m_ddsd.dwFlags |= DDSD_TEXTURESTAGE;
        m_ddsd.ddsCaps.dwCaps |= DDSCAPS_TEXTURE;
        if (!b3DDevice)
            m_ddsd.ddsCaps.dwCaps2 |= DDSCAPS2_TEXTUREMANAGE;
    }
    else
        m_ddsd.ddsCaps.dwCaps |= DDSCAPS_OFFSCREENPLAIN;
    if (bSystem)
        m_ddsd.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
    else
        m_ddsd.ddsCaps.dwCaps |= dwMemory;
    m_bUseBackup = bTexture;
    m_bConfigInit = true;
    return Allocate(1, bSystem, false);
}

#line 726
// FUNCTION: AOA_2_8_0 0x54a250
// ?CreateFrom@CDxSurface@@QAE_NPBDHHH_N1@Z
bool CDxSurface::CreateFrom(const char* pcPixels, int iWidth, int iHeight, int iBits, bool bSystem, bool b3DDevice)
{
    if (iBits == 32)
        SetFormat(iWidth, iHeight, iBits, b3DDevice);
    else
        SetFormat(iWidth, iHeight, g_pcGfx->m_uBitCount, b3DDevice);
    bool bOK = Allocate(1, bSystem, true);
    if (bOK)
    {
        SRect rcImage;
        rcImage.SetAll(0, 0, iWidth - 1, iHeight - 1);
        switch (iBits)
        {
        case 32:
            (this->*m_pfnCopy32)(pcPixels, &rcImage, iWidth, &CPoint(0, 0));
            break;
        case 24:
            (this->*m_pfnCopy24)(pcPixels, &rcImage, iWidth, &CPoint(0, 0));
            break;
        case 16:
            (this->*m_pfnCopy16)(pcPixels, &rcImage, iWidth, &CPoint(0, 0));
            break;
        default:
#line 794
            AOA_ASSERT(false);
        }
    }
    else
        DxLog(g_pcGfx, "WARNING: unable to create texture surface [%d %d]", iWidth, iHeight);
    return bOK;
}

#line 802
// FUNCTION: AOA_2_8_0 0x54a3b0
// ?LoadFile@CDxSurface@@QAE_NPBD_N1@Z
bool CDxSurface::LoadFile(const char* pcFile, bool bSystem, bool b3DDevice)
{
    CTgaInfo cInfo;
    char* pcPixels = NULL;
    cInfo.Load(pcPixels, pcFile);
    int iWidth = cInfo.GetWidth();
    int iHeight = cInfo.GetHeight();
    int iBits = cInfo.GetBits();
    SetPlain(iWidth, iHeight, 0, b3DDevice);
    bool bOK = Allocate(1, bSystem, true);
    if (bOK)
    {
        SRect rcImage;
        rcImage.SetAll(0, 0, iWidth - 1, iHeight - 1);
        switch (iBits)
        {
        case 32:
            (this->*m_pfnCopy32)(pcPixels, &rcImage, iWidth, &CPoint(0, 0));
            break;
        case 24:
            (this->*m_pfnCopy24)(pcPixels, &rcImage, iWidth, &CPoint(0, 0));
            break;
        case 16:
            (this->*m_pfnCopy16)(pcPixels, &rcImage, iWidth, &CPoint(0, 0));
            break;
        default:
#line 856
            AOA_ASSERT(false);
        }
    }
    else
        DxLog(g_pcGfx, "WARNING: unable to create plain surface [%d %d]", iWidth, iHeight);
    if (pcPixels)
    {
        delete pcPixels;
        pcPixels = NULL;
    }
    return bOK;
}

#line 869
// FUNCTION: AOA_2_8_0 0x54a540
// ?Load@CDxSurface@@QAE_NHHHPBD_N1@Z
bool CDxSurface::Load(int iWidth, int iHeight, int iBits, const char* pubRGBData, bool bSystem, bool b3DDevice)
{
#line 871
    AOA_ASSERT(pubRGBData);
    int iFormat = iBits == 32 ? iBits : 0;
    if (g_cDxSettings.m_uMaxAlphaBits < 8)
        iFormat = iBits == 32 ? 16 : 0;
    SetPlain(iWidth, iHeight, iFormat, b3DDevice);
    bool bOK = Allocate(1, bSystem, true);
    if (bOK)
    {
        SRect rcImage;
        rcImage.SetAll(0, 0, iWidth - 1, iHeight - 1);
        switch (iBits)
        {
        case 32:
            (this->*m_pfnCopy32)(pubRGBData, &rcImage, iWidth, &CPoint(0, 0));
            break;
        case 24:
            (this->*m_pfnCopy24)(pubRGBData, &rcImage, iWidth, &CPoint(0, 0));
            break;
        case 16:
            (this->*m_pfnCopy16)(pubRGBData, &rcImage, iWidth, &CPoint(0, 0));
            break;
        default:
#line 908
            AOA_ASSERT(false);
        }
    }
    else
        DxLog(g_pcGfx, "(Error) Unable to create plain surface(%s:%d %d)", m_cName.Str(), iWidth, iHeight);
    return bOK;
}

// FUNCTION: AOA_2_8_0 0x54a6e0
// ?Free@CDxSurface@@UAEXXZ
void CDxSurface::Free()
{
    if (m_cSurfaceList.m_uCount)
    {
        if (m_cSurfaceList.m_pacList[0].piDxSurfaceBkp)
        {
            m_cSurfaceList.m_pacList[0].piDxSurfaceBkp->Release();
            m_cSurfaceList.m_pacList[0].piDxSurfaceBkp = NULL;
        }
        m_cSurfaceList.m_pacList[0].piDxSurface->DeleteAttachedSurface(0, NULL);
        if (m_cSurfaceList.m_pacList[0].piDxSurface)
        {
            m_cSurfaceList.m_pacList[0].piDxSurface->Release();
            m_cSurfaceList.m_pacList[0].piDxSurface = NULL;
        }
    }
    if (m_cSurfaceList.m_pacList)
    {
        delete m_cSurfaceList.m_pacList;
        m_cSurfaceList.m_pacList = NULL;
    }
    m_cSurfaceList.m_uCount = 0;
    m_cSurfaceList.m_uFree = 0;
    m_uActiveSurfaceIndex = 0;
    m_dwSurfWidth = 0;
    m_dwSurfHeight = 0;
    m_uBitCount = 0;
    m_uBytesPerPixel = 0;
    m_uWidth = 0;
    m_uHeight = 0;
    m_dwUnk70 = 0;
    m_rcArea.SetAll(0, 0, 0, 0);
    m_rcSurface.SetAll(0, 0, 0, 0);
    m_bUseBackup = false;
    m_bConfigInit = false;
    m_bLocked = false;
    m_pcCurrent = NULL;
    m_lPitch = 0;
    m_uPitchPixels = 0;
    m_pbBits = NULL;
    memset(&m_ddsd, 0, sizeof(m_ddsd));
    m_ddsd.dwFlags = DDSD_CAPS;
    m_ddsd.dwSize = sizeof(m_ddsd);
}

#line 962
// FUNCTION: AOA_2_8_0 0x54a7d0
// ?Reset@CDxSurface@@QAE_N_NPAJ@Z
bool CDxSurface::Reset(bool bRestore, HRESULT* phr)
{
    HRESULT hr = DD_OK;
    unsigned int i = 0;
    if (m_cSurfaceList.m_uCount > 0)
    {
        for (; i < m_cSurfaceList.m_uCount; i++)
        {
            SDxSurfaceBuffer* psInfo = &m_cSurfaceList.m_pacList[i];
#line 972
            AOA_ASSERT(psInfo->piDxSurface);
            if (psInfo->piDxSurface->IsLost() != DD_OK)
            {
                psInfo->piDxSurface->Restore();
                bRestore = true;
            }
            if (IsVideoMemory(i) && psInfo->piDxSurfaceBkp && bRestore)
            {
                DDBLTFX sFx;
                memset(&sFx, 0, sizeof(sFx));
                sFx.dwSize = sizeof(sFx);
                hr = psInfo->piDxSurface->Blt(NULL, psInfo->piDxSurfaceBkp, NULL, 0, &sFx);
                if (hr != DD_OK)
#line 987
                    DxReportError(hr, "(Warning) Restore surface blt failed", __FILE__, __LINE__);
            }
        }
    }
    if (phr)
        *phr = hr;
    return hr == DD_OK;
}

HRESULT DxBltFast(IDirectDrawSurface7* piDest, POINT* psPos,
                  IDirectDrawSurface7* piSrc, RECT* psRect);

// FUNCTION: AOA_2_8_0 0x54a900
// ?Backup@CDxSurface@@QAEXH@Z
void CDxSurface::Backup(int iIndex)
{
    unsigned int uFirst, uLast;
    if (iIndex >= 0)
        uFirst = uLast = iIndex;
    else
    {
        uFirst = 0;
        uLast = m_cSurfaceList.m_uCount - 1;
    }
    for (unsigned int i = uFirst; i <= uLast; i++)
    {
        SDxSurfaceBuffer* psInfo = &m_cSurfaceList.m_pacList[i];
        if (IsVideoMemory(i))
        {
            if (psInfo->piDxSurfaceBkp)
            {
                SRect rcAll;
                rcAll = m_rcSurface;
                SRect rc;
                rc = rcAll;
                POINT sPos;
                sPos.x = 0;
                sPos.y = 0;
                DxBltFast(psInfo->piDxSurfaceBkp, &sPos, psInfo->piDxSurface, (RECT*)&rc);
            }
            else
                DxLog(g_pcGfx, "Missing Backup Surface. size(%d, %d)",
                      m_dwSurfWidth, m_dwSurfHeight);
        }
    }
}

#line 1033
// FUNCTION: AOA_2_8_0 0x54aa00
// ?Flip@CDxSurface@@QAEJ_N@Z
HRESULT CDxSurface::Flip(bool bWait)
{
    HRESULT hr = DD_OK;
    if (m_cSurfaceList.m_pacList[0].sDDSD.ddsCaps.dwCaps & DDSCAPS_FLIP)
    {
        IDirectDrawSurface7* piSurface = m_cSurfaceList.m_pacList[0].piDxSurface;
        hr = piSurface->Flip(NULL, bWait ? DDFLIP_WAIT : DDFLIP_NOVSYNC);
        if (hr != DD_OK)
#line 1049
            DxReportError(hr, "(Warning) Flip", __FILE__, __LINE__);
        m_dwBackBuffer = ~m_dwBackBuffer & 1;
    }
    return hr;
}

#line 1055
// FUNCTION: AOA_2_8_0 0x54aa60
// ?SetCurrent@CDxSurface@@QAEXI@Z
void CDxSurface::SetCurrent(unsigned int uIndex)
{
#line 1060
    AOA_ASSERT(uIndex < m_cSurfaceList.GetCount());
    m_uActiveSurfaceIndex = uIndex;
    m_pcCurrent = &m_cSurfaceList[m_uActiveSurfaceIndex];
    m_lPitch = m_cSurfaceList[uIndex].sDDSD.lPitch;
    m_uPitchPixels = m_lPitch / (m_pcCurrent->sDDSD.ddpfPixelFormat.dwRGBBitCount >> 3);
    m_pbBits = (BYTE*)m_cSurfaceList[uIndex].sDDSD.lpSurface;
    m_pbBits = m_pbBits + m_rcArea.top * m_lPitch
        + m_lPitch / m_cSurfaceList[uIndex].sDDSD.dwWidth * m_rcArea.left;
}

// FUNCTION: AOA_2_8_0 0x54ab00
// ?SetArea@CDxSurface@@QAEXPBUSRect@@@Z
void CDxSurface::SetArea(const SRect* prc)
{
    m_rcArea = *prc;
    if (m_bLocked)
        m_pbBits = (BYTE*)m_cSurfaceList[m_uActiveSurfaceIndex].sDDSD.lpSurface
            + m_lPitch * m_rcArea.top + m_rcArea.left * m_uBytesPerPixel;
}

#line 1079
// FUNCTION: AOA_2_8_0 0x54ab60
// ?Lock@CDxSurface@@QAEPAX_NHPAUSRect@@@Z
void* CDxSurface::Lock(bool bWait, int iIndex, SRect* prc)
{
    if (iIndex < 0)
        iIndex = m_uActiveSurfaceIndex;
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[iIndex];
    IDirectDrawSurface7* piSurface = rcBuf.piDxSurface;
    if (!piSurface)
        return NULL;
    if (m_bUseBackup && rcBuf.piDxSurfaceBkp && IsVideoMemory(iIndex))
        piSurface = rcBuf.piDxSurfaceBkp;
    void* pvBack = m_cSurfaceList[m_dwBackBuffer].sDDSD.lpSurface;
    DWORD dwFlags = DDLOCK_NOSYSLOCK;
    if (bWait)
        dwFlags = DDLOCK_NOSYSLOCK | DDLOCK_WAIT;
    DDSURFACEDESC2 ddsd;
    memset(&ddsd, 0, sizeof(ddsd));
    ddsd.dwSize = sizeof(ddsd);
    HRESULT hr = piSurface->Lock(NULL, &ddsd, dwFlags, NULL);
    if (hr == DDERR_WASSTILLDRAWING)
    {
        g_cLog.Printf("WARNING: DDERR_WASSTILLDRAWING on [%d %d]", m_dwSurfWidth, m_dwSurfHeight);
        m_pcCurrent = &m_cSurfaceList[m_dwBackBuffer];
        m_lPitch = m_cSurfaceList[m_dwBackBuffer].sDDSD.lPitch;
        m_uPitchPixels = m_lPitch / (m_pcCurrent->sDDSD.ddpfPixelFormat.dwRGBBitCount >> 3);
        m_pbBits = (BYTE*)m_cSurfaceList[m_dwBackBuffer].sDDSD.lpSurface;
        return pvBack;
    }
    if (hr)
#line 1126
        DxReportError(hr, "(Warning) Lock", __FILE__, __LINE__);
    rcBuf.m_bLocked = true;
    rcBuf.sDDSD.lpSurface = ddsd.lpSurface;
    if (iIndex == m_uActiveSurfaceIndex)
        SetCurrent(iIndex);
    return rcBuf.sDDSD.lpSurface;
}

#line 1134
// FUNCTION: AOA_2_8_0 0x54ace0
// ?Unlock@CDxSurface@@QAEXHPAUSRect@@@Z
void CDxSurface::Unlock(int iIndex, SRect* prc)
{
    if (iIndex < 0)
    {
        iIndex = m_uActiveSurfaceIndex;
    }
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[iIndex];
    IDirectDrawSurface7* piSurface = rcBuf.piDxSurface;
    if (!rcBuf.m_bLocked)
    {
        g_cLog.Printf("WARNING: atempting to unlock non-locked surface");
        return;
    }
    if (m_bUseBackup && rcBuf.piDxSurfaceBkp && IsVideoMemory(iIndex))
    {
        piSurface = rcBuf.piDxSurfaceBkp;
    }
    HRESULT hr = piSurface->Unlock((RECT*)prc);
    if (hr != DD_OK)
    {
#line 1213
        DxReportError(hr, "(Warning) Unlock", __FILE__, __LINE__);
    }
}

#line 1217
// FUNCTION: AOA_2_8_0 0x54ad90
// ?BlendRect@CDxSurface@@QAEJPAUSRect@@K@Z
HRESULT CDxSurface::BlendRect(SRect* prc, DWORD dwColor)
{
    HRESULT hr = E_NOTIMPL;
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[m_uActiveSurfaceIndex];
    if (IsVideoMemory(-1) && !g_cDxSettings.m_bFlag3)
        return hr;
    IDirectDrawSurface7* piSurface;
    if (rcBuf.piDxSurfaceBkp && IsVideoMemory(m_uActiveSurfaceIndex))
        piSurface = rcBuf.piDxSurfaceBkp;
    else
        piSurface = rcBuf.piDxSurface;
    if (piSurface)
    {
        SRect rcFrom;
        RECT rc;
        if (prc)
        {
            rcFrom = *prc;
            rc = *(RECT*)&rcFrom;
            rc.left += m_rcArea.left;
            rc.top += m_rcArea.top;
            rc.right += m_rcArea.left;
            rc.bottom += m_rcArea.top;
        }
        else
        {
            rcFrom = m_rcArea;
            rc = *(RECT*)&rcFrom;
        }
        rc.right++;
        rc.bottom++;
        DDBLTFX sFx;
        sFx.dwSize = sizeof(sFx);
        sFx.dwFillColor = PackColor(dwColor);
        hr = piSurface->Blt(&rc, NULL, NULL, DDBLT_COLORFILL, &sFx);
        if (hr != DD_OK && hr != DDERR_WASSTILLDRAWING)
        {
#line 1271
            DxLog(g_pcGfx, "(Error:%s) File(%s) Line(%d) HRESULT(%s) ", m_cName.Str(), __FILE__, __LINE__, DxErrorString(hr));
            DxReportError(hr, "(Warning) FillRect", __FILE__, __LINE__);
        }
    }
    return hr;
}

#line 1278
// FUNCTION: AOA_2_8_0 0x54af80
// ?Fill@CDxSurface@@QAEJPAUSRect@@H@Z
HRESULT CDxSurface::Fill(SRect* prc, int iColor)
{
    HRESULT hr = E_NOTIMPL;
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[m_uActiveSurfaceIndex];
    if (IsVideoMemory(m_uActiveSurfaceIndex) && !g_cDxSettings.m_bFlag3)
        return hr;
    IDirectDrawSurface7* piSurface = rcBuf.piDxSurface;
    if (piSurface)
    {
        DWORD dwFill = iColor;
        DDBLTFX sFx;
        SRect rc;
        sFx.dwSize = sizeof(sFx);
        rc = *prc;
        rc.left += m_rcArea.left;
        rc.right += m_rcArea.left;
        rc.top += m_rcArea.top;
        rc.bottom += m_rcArea.top;
        rc.right++;
        rc.bottom++;
        sFx.dwFillColor = dwFill;
        hr = piSurface->Blt((RECT*)&rc, NULL, NULL, DDBLT_COLORFILL, &sFx);
        if (hr != DD_OK && hr != DDERR_WASSTILLDRAWING)
        {
#line 1324
            DxLog(g_pcGfx, "(Error:%s) File(%s) Line(%d) HRESULT(%s) ", m_cName.Str(), __FILE__, __LINE__, DxErrorString(hr));
            DxReportError(hr, "(Warning) FillRect", __FILE__, __LINE__);
        }
    }
    return hr;
}

#line 1331
// FUNCTION: AOA_2_8_0 0x54b0a0
// ?DxBltFast@@YAJPAUIDirectDrawSurface7@@PAUtagPOINT@@0PAUtagRECT@@@Z
// BltFast with an inclusive source rect; logs failures other than
// DDERR_WASSTILLDRAWING.
HRESULT DxBltFast(IDirectDrawSurface7* piDest, POINT* psPos,
                  IDirectDrawSurface7* piSrc, RECT* psRect)
{
    psRect->right++;
    psRect->bottom++;
    HRESULT hr = piDest->BltFast(psPos->x, psPos->y, piSrc, psRect, DDBLTFAST_NOCOLORKEY);
    if (hr != DD_OK && hr != DDERR_WASSTILLDRAWING)
    {
        if (hr == DDERR_INVALIDRECT)
        {
#line 1349
            DxLog(g_pcGfx, "(Error) File(%s) Line(%d) INVALID RECT TgtPos(%d %d) SrcRect(%d %d %d %d)",
                  __FILE__, __LINE__, psPos->x, psPos->y,
                  psRect->left, psRect->top, psRect->right, psRect->bottom);
            return hr;
        }
#line 1353
        DxLog(g_pcGfx, "(Error) File(%s) Line(%d) HRESULT(%s) ", __FILE__, __LINE__, DxErrorString(hr));
    }
    return hr;
}

#line 1358
// FUNCTION: AOA_2_8_0 0x54b150
// ?Blit@CDxSurface@@QAEJPAV1@PAUtagPOINT@@PAUSRect@@@Z
HRESULT CDxSurface::Blit(CDxSurface* pcDest, POINT* ppt, SRect* prc)
{
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[m_uActiveSurfaceIndex];
    DWORD dwKey = rcBuf.m_bColorKey && m_bOpaque ? DDBLTFAST_SRCCOLORKEY : DDBLTFAST_NOCOLORKEY;
    SRect rcFrom;
    RECT rc;
    if (prc)
    {
        rcFrom = *prc;
        rc = *(RECT*)&rcFrom;
        rc.left += m_rcArea.left;
        rc.top += m_rcArea.top;
        rc.right += m_rcArea.left;
        rc.bottom += m_rcArea.top;
    }
    else
    {
        rcFrom = m_rcArea;
        rc = *(RECT*)&rcFrom;
    }
    rc.bottom++;
    rc.right++;
    HRESULT hr = pcDest->m_cSurfaceList[pcDest->m_uActiveSurfaceIndex].piDxSurface->BltFast(ppt->x, ppt->y,
        rcBuf.piDxSurface, &rc, dwKey);
    if (hr != DD_OK && hr != DDERR_WASSTILLDRAWING)
    {
        if (hr == DDERR_INVALIDRECT)
        {
#line 1453
            DxLog(g_pcGfx, "(Error) File(%s) Line(%d) INVALID RECT(%s) TgtPos(%d %d) sTagRect(%d %d %d %d)",
                  __FILE__, 1453, m_cName.Str(), ppt->x, ppt->y, rc.left, rc.top, rc.right, rc.bottom);
        }
        else
#line 1457
            DxLog(g_pcGfx, "(Error) File(%s) Line(%d) HRESULT(%s) ", __FILE__, __LINE__, DxErrorString(hr));
        DxReportError(hr, "(Warning) BltFast", __FILE__, __LINE__);
    }
    return hr;
}

#line 1463
// FUNCTION: AOA_2_8_0 0x54b2d0
// ?BltTo@CDxSurface@@QAEJPAUIDirectDrawSurface7@@PAUSRect@@H1@Z
HRESULT CDxSurface::BltTo(IDirectDrawSurface7* piDest, SRect* prcDest, int iIndex, SRect* prcSrc)
{
    DDBLTFX sFx;
    memset(&sFx, 0, sizeof(sFx));
    sFx.dwSize = sizeof(sFx);
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[iIndex];
    SRect rcFrom;
    RECT rc;
    if (prcSrc)
    {
        rcFrom = *prcSrc;
        rc = *(RECT*)&rcFrom;
        rc.left += m_rcArea.left;
        rc.top += m_rcArea.top;
        rc.right += m_rcArea.left;
        rc.bottom += m_rcArea.top;
    }
    else
    {
        rcFrom = m_rcArea;
        rc = *(RECT*)&rcFrom;
    }
    prcDest->right++;
    prcDest->bottom++;
    rc.right++;
    rc.bottom++;
    HRESULT hr = piDest->Blt((RECT*)prcDest, rcBuf.piDxSurface, &rc, 0, &sFx);
    if (hr)
#line 1579
        DxReportError(hr, "(Warning) Blt( N )", __FILE__, __LINE__);
    return hr;
}

// FUNCTION: AOA_2_8_0 0x54b3c0
// ?SetTransparencyColor@CDxSurface@@QAEXKKH@Z
void CDxSurface::SetTransparencyColor(DWORD dwColor, DWORD dwLow, int iIndex)
{
    SDxSurfaceBuffer& rcBuf = GetSurface(iIndex);
    if (!dwLow)
        dwLow = dwColor;
    DDCOLORKEY* psKey = &rcBuf.m_sColorKey;
    rcBuf.m_sColorKey.dwColorSpaceHighValue = dwColor;
    psKey->dwColorSpaceLowValue = dwLow;
    if (!rcBuf.piDxSurface)
    {
        g_cLog.Printf("Error (CDxSurface::SetTransparencyColor) surface(%s) does not exist.", m_cName.Str());
        return;
    }
    rcBuf.piDxSurface->SetColorKey(DDCKEY_SRCBLT, psKey);
    rcBuf.m_bColorKey = true;
    m_bOpaque = true;
    if (rcBuf.piDxSurfaceBkp)
        rcBuf.piDxSurfaceBkp->SetColorKey(DDCKEY_SRCBLT, psKey);
}

#line 1604
// FUNCTION: AOA_2_8_0 0x54b460
// ?InitPixelMaskInfo@CDxSurface@@QAEXH@Z
void CDxSurface::InitPixelMaskInfo(int iIndex)
{
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[iIndex];
    DDPIXELFORMAT* psFormat = &rcBuf.sDDSD.ddpfPixelFormat;
    memset(psFormat, 0, sizeof(*psFormat));
    psFormat->dwSize = sizeof(*psFormat);
    HRESULT hr = rcBuf.piDxSurface->GetPixelFormat(psFormat);
    if (hr)
    {
#line 1634
        DxReportError(hr, "(Error) InitPixelMaskInfo", __FILE__, __LINE__); AOA_ASSERT(false);
    }
    rcBuf.m_sRed.m_dwMask = psFormat->dwRBitMask;
    rcBuf.m_sGreen.m_dwMask = psFormat->dwGBitMask;
    rcBuf.m_sBlue.m_dwMask = psFormat->dwBBitMask;
    rcBuf.m_sAlpha.m_dwMask = psFormat->dwRGBAlphaBitMask;
    unsigned int uBits, uShift;
    CalcShiftBits(rcBuf.m_sRed.m_dwMask, uBits, uShift);
    rcBuf.m_sRed.m_uBits = uBits;
    rcBuf.m_sRed.m_uShift = uShift;
    CalcShiftBits(rcBuf.m_sGreen.m_dwMask, uBits, uShift);
    rcBuf.m_sGreen.m_uBits = uBits;
    rcBuf.m_sGreen.m_uShift = uShift;
    CalcShiftBits(rcBuf.m_sBlue.m_dwMask, uBits, uShift);
    rcBuf.m_sBlue.m_uBits = uBits;
    rcBuf.m_sBlue.m_uShift = uShift;
    CalcShiftBits(rcBuf.m_sAlpha.m_dwMask, uBits, uShift);
    rcBuf.m_sAlpha.m_uBits = uBits;
    rcBuf.m_sAlpha.m_uShift = uShift;
    rcBuf.m_dwBitCounts = (((rcBuf.m_sAlpha.m_uBits << 4 | rcBuf.m_sRed.m_uBits) << 4
                        | rcBuf.m_sGreen.m_uBits) << 4) | rcBuf.m_sBlue.m_uBits;
}

// Line routines for the current format (m_pfnHLine / m_pfnVLine). The line
// starts at (x, y) and runs iLen pixels right (down); a negative iLen runs
// left (up) from there. Both are clipped to the surface.

// FUNCTION: AOA_2_8_0 0x54b620
// ?EnumTextureCallback@@YGJPAU_DDPIXELFORMAT@@PAX@Z
HRESULT CALLBACK EnumTextureCallback(DDPIXELFORMAT* psFormat, void* pvSearch)
{
    if (psFormat->dwFlags & (DDPF_ALPHAPIXELS | DDPF_ALPHA))
        return DDENUMRET_OK;
    if (psFormat->dwRGBBitCount <= 8)
        return DDENUMRET_OK;
    DWORD dwRGB = psFormat->dwFlags & DDPF_RGB ? psFormat->dwFlags & DDPF_RGB : 0;
    if (dwRGB)
    {
        CStr cDesc(0x1000);
        SDxFormatSearch* psSearch = (SDxFormatSearch*)pvSearch;
        if (!psSearch->sDesc.ddpfPixelFormat.dwRGBBitCount || (psFormat->dwRGBBitCount >= psSearch->uBits
            && psFormat->dwRGBBitCount - psSearch->uBits <= psSearch->sDesc.ddpfPixelFormat.dwRGBBitCount - psSearch->uBits))
        {
            if (psSearch->sDesc.ddpfPixelFormat.dwRGBBitCount <= psSearch->uBits && psFormat->dwRGBBitCount == psSearch->uBits
                && psFormat->dwGBitMask < psSearch->sDesc.ddpfPixelFormat.dwGBitMask)
                return DDENUMRET_OK;
            psSearch->sDesc.ddpfPixelFormat = *psFormat;
        }
    }
    return DDENUMRET_OK;
}

// FUNCTION: AOA_2_8_0 0x54b6e0
// ?EnumSurfaceCallback@@YGJPAUIDirectDrawSurface7@@PAU_DDSURFACEDESC2@@PAX@Z
HRESULT CALLBACK EnumSurfaceCallback(IDirectDrawSurface7* piSurface, DDSURFACEDESC2* psDesc, void* pvSearch)
{
    SDxFormatSearch* psSearch = (SDxFormatSearch*)pvSearch;
    if (psSearch->bFound)
        return DDENUMRET_CANCEL;
    if (psDesc->ddpfPixelFormat.dwFlags & DDPF_ALPHA)
        return DDENUMRET_OK;
    if (psDesc->ddpfPixelFormat.dwRGBBitCount <= 8)
        return DDENUMRET_OK;
    DWORD dwRGB = psDesc->ddpfPixelFormat.dwFlags & DDPF_RGB ? psDesc->ddpfPixelFormat.dwFlags & DDPF_RGB : 0;
    if (dwRGB)
    {
        if (!psSearch->sDesc.ddpfPixelFormat.dwRGBBitCount || (psDesc->ddpfPixelFormat.dwRGBBitCount >= psSearch->uBits
            && psDesc->ddpfPixelFormat.dwRGBBitCount - psSearch->uBits <= psSearch->sDesc.ddpfPixelFormat.dwRGBBitCount - psSearch->uBits))
        {
            if (psSearch->sDesc.ddpfPixelFormat.dwRGBBitCount > psSearch->uBits || psDesc->ddpfPixelFormat.dwRGBBitCount != psSearch->uBits
                || psDesc->ddpfPixelFormat.dwGBitMask >= psSearch->sDesc.ddpfPixelFormat.dwGBitMask)
                psSearch->sDesc = *psDesc;
        }
        else if (psSearch->sDesc.ddpfPixelFormat.dwRGBBitCount == psSearch->uBits)
        {
            psSearch->bFound = true;
            return DDENUMRET_CANCEL;
        }
    }
    return DDENUMRET_OK;
}

// FUNCTION: AOA_2_8_0 0x54b770
// ?EnumAlphaTextureCallback@@YGJPAU_DDPIXELFORMAT@@PAX@Z
HRESULT CALLBACK EnumAlphaTextureCallback(DDPIXELFORMAT* psFormat, void* pvSearch)
{
    SDxFormatSearch* psSearch = (SDxFormatSearch*)pvSearch;
    if (psSearch->bFound == true)
        return DDENUMRET_CANCEL;
    if (psFormat->dwFlags & (DDPF_ALPHA | DDPF_FOURCC | DDPF_YUV | DDPF_ZBUFFER | DDPF_ZPIXELS))
        return DDENUMRET_OK;
    if (!(psFormat->dwFlags & DDPF_RGB))
        return DDENUMRET_OK;
    if (!(psFormat->dwFlags & DDPF_ALPHAPIXELS))
        return DDENUMRET_OK;
    if (psFormat->dwFlags & (DDPF_PALETTEINDEXED1 | DDPF_PALETTEINDEXED2 | DDPF_PALETTEINDEXED4 | DDPF_PALETTEINDEXED8))
        return DDENUMRET_OK;
    if (psFormat->dwRGBBitCount < 8)
        return DDENUMRET_OK;
    CStr cDesc(0x1000);
    unsigned int uAlphaBits = 0;
    for (unsigned int i = 0; i < 32; i++)
        if (psFormat->dwRGBAlphaBitMask & (1 << i))
            uAlphaBits++;
    if (uAlphaBits && (!psSearch->sDesc.ddpfPixelFormat.dwRGBAlphaBitMask || uAlphaBits >= psSearch->uAlphaBits)
        && uAlphaBits <= psSearch->uMaxAlphaBits)
    {
        if (psFormat->dwRGBBitCount == 16 && uAlphaBits == 8)
            return DDENUMRET_OK;
        if (uAlphaBits == psSearch->uMaxAlphaBits)
            psSearch->bFound = true;
        psSearch->uAlphaBits = uAlphaBits;
        psSearch->sDesc.ddpfPixelFormat = *psFormat;
    }
    return DDENUMRET_OK;
}

// TEMPLATE: AOA_2_8_0 0x54e120
// ?Remove@?$CVarArray@USDxSurfaceBuffer@@@@QAEXJJ@Z

// TEMPLATE: AOA_2_8_0 0x54e230
// ?Add@?$CVarArray@USDxSurfaceBuffer@@@@QAEIIPBUSDxSurfaceBuffer@@@Z

// Describes a DirectDraw pixel format into rcOut and returns its text (not yet decompiled).

// FUNCTION: AOA_2_8_0 0x54b880
// ?EnumZBufferCallback@@YGJPAU_DDPIXELFORMAT@@PAX@Z
// Z-buffer enumeration callback: keeps the deepest format up to 16 bits, stops at 16.
HRESULT WINAPI EnumZBufferCallback(DDPIXELFORMAT* pddpf, void* pContext)
{
    if (pddpf->dwFlags == DDPF_ZBUFFER)
    {
        CStr cDesc(0x1000);
        DxLog(g_pcGfx, "EnumZBufferCallback: %s", DxFormatString(&cDesc, pddpf));
        if (pddpf->dwZBufferBitDepth <= 16)
        {
            *(DDPIXELFORMAT*)pContext = *pddpf;
            if (pddpf->dwZBufferBitDepth >= 16)
                return D3DENUMRET_CANCEL;
        }
    }
    return D3DENUMRET_OK;
}

// Lines from (x1, y1) to (x2, y2), both drawn (Bresenham), for m_pfnLine.

// FUNCTION: AOA_2_8_0 0x54b980
// ?Line16@CDxSurface@@QAEXHHHHK@Z
void CDxSurface::Line16(int x1, int y1, int x2, int y2, DWORD dwColor)
{
    WORD* pwBits = (WORD*)m_pbBits;
    unsigned int uPitch = (unsigned int)m_lPitch >> 1;
    int iDX = x2 - x1;
    int iDY = y2 - y1;
    // whether x and y grow together
    bool bSame;
    if (iDX > 0 && iDY < 0)
        bSame = false;
    else if (iDX > 0 && iDY > 0)
        bSame = true;
    else if (iDX < 0 && iDY > 0)
        bSame = false;
    else
        bSame = true;
    int iAbsY = abs(iDY);
    int iAbsX = abs(iDX);
    int iBoth;
    if (iAbsX > iAbsY)
    {
        int x, y, iEnd;
        if (iDX > 0)
        {
            x = x1;
            y = y1;
            iEnd = x2;
        }
        else
        {
            x = x2;
            y = y2;
            iEnd = x1;
        }
        int iOne = 2 * iAbsY;
        int iError = iOne - iAbsX;
        iBoth = 2 * (iAbsY - iAbsX);
        if (bSame)
        {
            while (x <= iEnd)
            {
                pwBits[y * uPitch + x] = (WORD)dwColor;
                x++;
                if (iError >= 0)
                {
                    y++;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
        else
        {
            while (x <= iEnd)
            {
                pwBits[y * uPitch + x] = (WORD)dwColor;
                x++;
                if (iError > 0)
                {
                    y--;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
    }
    else
    {
        int x, y, iEnd;
        if (iDY > 0)
        {
            y = y1;
            x = x1;
            iEnd = y2;
        }
        else
        {
            y = y2;
            x = x2;
            iEnd = y1;
        }
        int iOne = 2 * iAbsX;
        int iError = iOne - iAbsY;
        iBoth = 2 * (iAbsX - iAbsY);
        if (bSame)
        {
            while (y <= iEnd)
            {
                pwBits[y * uPitch + x] = (WORD)dwColor;
                y++;
                if (iError >= 0)
                {
                    x++;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
        else
        {
            while (y <= iEnd)
            {
                pwBits[y * uPitch + x] = (WORD)dwColor;
                y++;
                if (iError > 0)
                {
                    x--;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x54bb70
// ?LineRGBA16@CDxSurface@@QAEXHHHHK@Z
void CDxSurface::LineRGBA16(int x1, int y1, int x2, int y2, DWORD dwColor)
{
    WORD* pwBits = (WORD*)m_pbBits;
    unsigned int uPitch = (unsigned int)m_lPitch >> 1;
    WORD wColor = (WORD)PackColor(dwColor);
    if (x1 < 0 || x2 < 0 || x1 >= (int)m_dwSurfWidth || x2 >= (int)m_dwSurfWidth
        || y1 < 0 || y2 < 0 || y1 >= (int)m_dwSurfHeight || y2 >= (int)m_dwSurfHeight)
        DxLog(g_pcGfx, "WARNING: Line drawing error Width[%d] Height[%d] Xa[%d] Xb[%d] Ya[%d] Yb[%d]",
            m_dwSurfWidth, m_dwSurfHeight, x1, x2, y1, y2);
    int iDX = x2 - x1;
    int iDY = y2 - y1;
    // whether x and y grow together
    bool bSame;
    if (iDX > 0 && iDY < 0)
        bSame = false;
    else if (iDX > 0 && iDY > 0)
        bSame = true;
    else if (iDX < 0 && iDY > 0)
        bSame = false;
    else
        bSame = true;
    int iAbsY = abs(iDY);
    int iAbsX = abs(iDX);
    int iBoth;
    if (iAbsX > iAbsY)
    {
        int x, y, iEnd;
        if (iDX > 0)
        {
            x = x1;
            y = y1;
            iEnd = x2;
        }
        else
        {
            x = x2;
            y = y2;
            iEnd = x1;
        }
        int iOne = 2 * iAbsY;
        int iError = iOne - iAbsX;
        iBoth = 2 * (iAbsY - iAbsX);
        if (bSame)
        {
            while (x <= iEnd)
            {
                pwBits[y * uPitch + x] = wColor;
                x++;
                if (iError >= 0)
                {
                    y++;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
        else
        {
            while (x <= iEnd)
            {
                pwBits[y * uPitch + x] = wColor;
                x++;
                if (iError > 0)
                {
                    y--;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
    }
    else
    {
        int x, y, iEnd;
        if (iDY > 0)
        {
            y = y1;
            x = x1;
            iEnd = y2;
        }
        else
        {
            y = y2;
            x = x2;
            iEnd = y1;
        }
        int iOne = 2 * iAbsX;
        int iError = iOne - iAbsY;
        iBoth = 2 * (iAbsX - iAbsY);
        if (bSame)
        {
            while (y <= iEnd)
            {
                pwBits[y * uPitch + x] = wColor;
                y++;
                if (iError >= 0)
                {
                    x++;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
        else
        {
            while (y <= iEnd)
            {
                pwBits[y * uPitch + x] = wColor;
                y++;
                if (iError > 0)
                {
                    x--;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x54be50
// ?Line24@CDxSurface@@QAEXHHHHK@Z
void CDxSurface::Line24(int x1, int y1, int x2, int y2, DWORD dwColor)
{
    int iDX = x2 - x1;
    int iDY = y2 - y1;
    // whether x and y grow together
    bool bSame;
    if (iDX > 0 && iDY < 0)
        bSame = false;
    else if (iDX > 0 && iDY > 0)
        bSame = true;
    else if (iDX < 0 && iDY > 0)
        bSame = false;
    else
        bSame = true;
    int iAbsY = abs(iDY);
    int iAbsX = abs(iDX);
    if (iAbsX > iAbsY)
    {
        int x, y, iEnd;
        if (iDX > 0)
        {
            x = x1;
            y = y1;
            iEnd = x2;
        }
        else
        {
            x = x2;
            y = y2;
            iEnd = x1;
        }
        int iOne = 2 * iAbsY;
        int iError = iOne - iAbsX;
        int iBoth = 2 * (iAbsY - iAbsX);
        if (bSame)
        {
            while (x <= iEnd)
            {
                DrawPixel(x, y, dwColor);
                x++;
                if (iError >= 0)
                {
                    y++;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
        else
        {
            while (x <= iEnd)
            {
                DrawPixel(x, y, dwColor);
                x++;
                if (iError > 0)
                {
                    y--;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
    }
    else
    {
        int x, y, iEnd;
        if (iDY > 0)
        {
            y = y1;
            x = x1;
            iEnd = y2;
        }
        else
        {
            y = y2;
            x = x2;
            iEnd = y1;
        }
        int iOne = 2 * iAbsX;
        int iError = iOne - iAbsY;
        int iBoth = 2 * (iAbsX - iAbsY);
        if (bSame)
        {
            while (y <= iEnd)
            {
                DrawPixel(x, y, dwColor);
                y++;
                if (iError >= 0)
                {
                    x++;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
        else
        {
            while (y <= iEnd)
            {
                DrawPixel(x, y, dwColor);
                y++;
                if (iError > 0)
                {
                    x--;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x54c000
// ?Line32@CDxSurface@@QAEXHHHHK@Z
void CDxSurface::Line32(int x1, int y1, int x2, int y2, DWORD dwColor)
{
    DWORD* pdwBits = (DWORD*)m_pbBits;
    unsigned int uPitch = (unsigned int)m_lPitch >> 2;
    int iDX = x2 - x1;
    int iDY = y2 - y1;
    // whether x and y grow together
    bool bSame;
    if (iDX > 0 && iDY < 0)
        bSame = false;
    else if (iDX > 0 && iDY > 0)
        bSame = true;
    else if (iDX < 0 && iDY > 0)
        bSame = false;
    else
        bSame = true;
    int iAbsY = abs(iDY);
    int iAbsX = abs(iDX);
    int iBoth;
    if (iAbsX > iAbsY)
    {
        int x, y, iEnd;
        if (iDX > 0)
        {
            x = x1;
            y = y1;
            iEnd = x2;
        }
        else
        {
            x = x2;
            y = y2;
            iEnd = x1;
        }
        int iOne = 2 * iAbsY;
        int iError = iOne - iAbsX;
        iBoth = 2 * (iAbsY - iAbsX);
        if (bSame)
        {
            while (x <= iEnd)
            {
                pdwBits[y * uPitch + x] = dwColor;
                x++;
                if (iError >= 0)
                {
                    y++;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
        else
        {
            while (x <= iEnd)
            {
                pdwBits[y * uPitch + x] = dwColor;
                x++;
                if (iError > 0)
                {
                    y--;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
    }
    else
    {
        int x, y, iEnd;
        if (iDY > 0)
        {
            y = y1;
            x = x1;
            iEnd = y2;
        }
        else
        {
            y = y2;
            x = x2;
            iEnd = y1;
        }
        int iOne = 2 * iAbsX;
        int iError = iOne - iAbsY;
        iBoth = 2 * (iAbsX - iAbsY);
        if (bSame)
        {
            while (y <= iEnd)
            {
                pdwBits[y * uPitch + x] = dwColor;
                y++;
                if (iError >= 0)
                {
                    x++;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
        else
        {
            while (y <= iEnd)
            {
                pdwBits[y * uPitch + x] = dwColor;
                y++;
                if (iError > 0)
                {
                    x--;
                    iError += iBoth;
                }
                else
                    iError += iOne;
            }
        }
    }
}

#line 2232
// FUNCTION: AOA_2_8_0 0x54c1e0
// ?HLine16@CDxSurface@@QAEXHHHK@Z
void CDxSurface::HLine16(int x, int y, int iLen, DWORD dwColor)
{
    unsigned int uPitch = (unsigned int)m_lPitch >> 1;
    WORD* pVid = (WORD*)m_pbBits;
#line 2609
    AOA_ASSERT(pVid);
    if (y < 0 || y >= (int)m_dwSurfHeight)
        return;
    if (iLen > 0)
    {
        if (x < 0)
        {
            iLen += x;
            x = 0;
        }
        if (x + iLen > (int)m_dwSurfWidth)
            iLen = m_dwSurfWidth - x;
        if (iLen <= 0)
            return;
        WORD* p = pVid + (uPitch * y + x);
        WORD* pEnd = p + iLen;
        for (; p < pEnd; p++)
            *p = (WORD)dwColor;
    }
    else
    {
        if (x < 0)
            return;
        if (x >= (int)m_dwSurfWidth)
        {
            iLen += x - m_dwSurfWidth + 1;
            x = m_dwSurfWidth - 1;
        }
        if (iLen >= 0)
            return;
        WORD* pEnd = pVid + (uPitch * y + x);
        for (WORD* p = pEnd + iLen + 1; p <= pEnd; p++)
            *p = (WORD)dwColor;
    }
}

#line 2645
// FUNCTION: AOA_2_8_0 0x54c2c0
// ?HLineRGBA16@CDxSurface@@QAEXHHHK@Z
void CDxSurface::HLineRGBA16(int x, int y, int iLen, DWORD dwColor)
{
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
    dwColor = (
        ((((dwColor >> 16) & 0xff) >> (8 - rcSurf.m_sRed.m_uBits)) << rcSurf.m_sRed.m_uShift) |
        ((((dwColor >> 8) & 0xff) >> (8 - rcSurf.m_sGreen.m_uBits)) << rcSurf.m_sGreen.m_uShift) |
        (((dwColor & 0xff) >> (8 - rcSurf.m_sBlue.m_uBits)) << rcSurf.m_sBlue.m_uShift) |
        (((dwColor >> 24) >> (8 - rcSurf.m_sAlpha.m_uBits)) << rcSurf.m_sAlpha.m_uShift));
    WORD* pVid = (WORD*)m_pbBits;
    unsigned int uPitch = (unsigned int)m_lPitch >> 1;
#line 2661
    AOA_ASSERT(pVid);
    if (y < 0 || y >= (int)m_dwSurfHeight)
        return;
    if (iLen > 0)
    {
        if (x < 0)
        {
            iLen += x;
            x = 0;
        }
        if (x + iLen > (int)m_dwSurfWidth)
            iLen = m_dwSurfWidth - x;
        if (iLen <= 0)
            return;
        WORD* p = pVid + (uPitch * y + x);
        WORD* pEnd = p + iLen;
        for (; p < pEnd; p++)
            *p = (WORD)dwColor;
    }
    else
    {
        if (x < 0)
            return;
        if (x >= (int)m_dwSurfWidth)
        {
            iLen += x - m_dwSurfWidth + 1;
            x = m_dwSurfWidth - 1;
        }
        if (iLen >= 0)
            return;
        WORD* pEnd = pVid + (uPitch * y + x);
        for (WORD* p = pEnd + iLen + 1; p <= pEnd; p++)
            *p = (WORD)dwColor;
    }
}

#line 2697
// FUNCTION: AOA_2_8_0 0x54c430
// ?HLine24@CDxSurface@@QAEXHHHK@Z
void CDxSurface::HLine24(int x, int y, int iLen, DWORD dwColor)
{
    LONG lPitch = m_lPitch;
    BYTE* pVid = m_pbBits;
#line 2711
    AOA_ASSERT(pVid);
    if (y < 0 || y >= (int)m_dwSurfHeight)
        return;
    if (iLen > 0)
    {
        if (x < 0)
        {
            iLen += x;
            x = 0;
        }
        if (x + iLen > (int)m_dwSurfWidth)
            iLen = m_dwSurfWidth - x;
        if (iLen <= 0)
            return;
        pVid += x * 3 + lPitch * y;
        BYTE* pEnd = pVid + iLen * 3;
        for (; pVid < pEnd; pVid += 3)
            *(DWORD*)pVid = dwColor;
    }
    else
    {
        if (x < 0)
            return;
        if (x >= (int)m_dwSurfWidth)
        {
            iLen += x - m_dwSurfWidth + 1;
            x = m_dwSurfWidth - 1;
        }
        if (iLen >= 0)
            return;
        pVid += x * 3 + lPitch * y;
        for (BYTE* p = pVid + iLen * 3 + 1; p <= pVid; p += 3)
            *(DWORD*)p = dwColor;
    }
}

#line 2747
// FUNCTION: AOA_2_8_0 0x54c510
// ?HLine32@CDxSurface@@QAEXHHHK@Z
void CDxSurface::HLine32(int x, int y, int iLen, DWORD dwColor)
{
    unsigned int uPitch = (unsigned int)m_lPitch >> 2;
    DWORD* pVid = (DWORD*)m_pbBits;
#line 2761
    AOA_ASSERT(pVid);
    if (y < 0 || y >= (int)m_dwSurfHeight)
        return;
    if (iLen > 0)
    {
        if (x < 0)
        {
            iLen += x;
            x = 0;
        }
        if (x + iLen > (int)m_dwSurfWidth)
            iLen = m_dwSurfWidth - x;
        if (iLen <= 0)
            return;
        DWORD* p = pVid + (uPitch * y + x);
        DWORD* pEnd = p + iLen;
        for (; p < pEnd; p++)
            *p = dwColor;
    }
    else
    {
        if (x < 0)
            return;
        if (x >= (int)m_dwSurfWidth)
        {
            iLen += x - m_dwSurfWidth + 1;
            x = m_dwSurfWidth - 1;
        }
        if (iLen >= 0)
            return;
        DWORD* pEnd = pVid + (uPitch * y + x);
        for (DWORD* p = pEnd + iLen + 1; p <= pEnd; p++)
            *p = dwColor;
    }
}

#line 2797
// FUNCTION: AOA_2_8_0 0x54c5f0
// ?VLine16@CDxSurface@@QAEXHHHK@Z
void CDxSurface::VLine16(int x, int y, int iLen, DWORD dwColor)
{
    unsigned int uPitch = (unsigned int)m_lPitch >> 1;
    WORD* pVid = (WORD*)m_pbBits;
#line 2811
    AOA_ASSERT(pVid);
    if (x < 0 || x >= (int)m_dwSurfWidth)
        return;
    if (iLen > 0)
    {
        if (y < 0)
        {
            iLen += y;
            y = 0;
        }
        if (y + iLen > (int)m_dwSurfHeight)
            iLen = m_dwSurfHeight - y;
        if (iLen <= 0)
            return;
        WORD* p = pVid + (uPitch * y + x);
        WORD* pEnd = p + uPitch * iLen;
        for (; p < pEnd; p += uPitch)
            *p = (WORD)dwColor;
    }
    else
    {
        if (y < 0)
            return;
        if (y >= (int)m_dwSurfHeight)
        {
            iLen += y - m_dwSurfHeight + 1;
            y = m_dwSurfHeight - 1;
        }
        if (iLen >= 0)
            return;
        WORD* pEnd = pVid + (uPitch * y + x);
        for (WORD* p = pEnd + (iLen + 1) * uPitch; p <= pEnd; p += uPitch)
            *p = (WORD)dwColor;
    }
}

#line 2847
// FUNCTION: AOA_2_8_0 0x54c6e0
// ?VLineRGBA16@CDxSurface@@QAEXHHHK@Z
void CDxSurface::VLineRGBA16(int x, int y, int iLen, DWORD dwColor)
{
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
    dwColor = (
        ((((dwColor >> 16) & 0xff) >> (8 - rcSurf.m_sRed.m_uBits)) << rcSurf.m_sRed.m_uShift) |
        ((((dwColor >> 8) & 0xff) >> (8 - rcSurf.m_sGreen.m_uBits)) << rcSurf.m_sGreen.m_uShift) |
        (((dwColor & 0xff) >> (8 - rcSurf.m_sBlue.m_uBits)) << rcSurf.m_sBlue.m_uShift) |
        (((dwColor >> 24) >> (8 - rcSurf.m_sAlpha.m_uBits)) << rcSurf.m_sAlpha.m_uShift));
    WORD* pVid = (WORD*)m_pbBits;
    unsigned int uPitch = (unsigned int)m_lPitch >> 1;
#line 2863
    AOA_ASSERT(pVid);
    if (x < 0 || x >= (int)m_dwSurfWidth)
        return;
    if (iLen > 0)
    {
        if (y < 0)
        {
            iLen += y;
            y = 0;
        }
        if (y + iLen > (int)m_dwSurfHeight)
            iLen = m_dwSurfHeight - y;
        if (iLen <= 0)
            return;
        WORD* p = pVid + (uPitch * y + x);
        WORD* pEnd = p + uPitch * iLen;
        for (; p < pEnd; p += uPitch)
            *p = (WORD)dwColor;
    }
    else
    {
        if (y < 0)
            return;
        if (y >= (int)m_dwSurfHeight)
        {
            iLen += y - m_dwSurfHeight + 1;
            y = m_dwSurfHeight - 1;
        }
        if (iLen >= 0)
            return;
        WORD* pEnd = pVid + (uPitch * y + x);
        for (WORD* p = pEnd + (iLen + 1) * uPitch; p <= pEnd; p += uPitch)
            *p = (WORD)dwColor;
    }
}

#line 2899
// FUNCTION: AOA_2_8_0 0x54c860
// ?VLine24@CDxSurface@@QAEXHHHK@Z
void CDxSurface::VLine24(int x, int y, int iLen, DWORD dwColor)
{
    BYTE* pVid = m_pbBits;
    LONG lPitch = m_lPitch;
#line 2913
    AOA_ASSERT(pVid);
    if (x < 0 || x >= (int)m_dwSurfWidth)
        return;
    if (iLen > 0)
    {
        if (y < 0)
        {
            iLen += y;
            y = 0;
        }
        if (y + iLen > (int)m_dwSurfHeight)
            iLen = m_dwSurfHeight - y;
        if (iLen <= 0)
            return;
        pVid += x * 3 + lPitch * y;
        BYTE* pEnd = pVid + lPitch * iLen;
        for (; pVid < pEnd; pVid += lPitch)
            *(DWORD*)pVid = dwColor;
    }
    else
    {
        if (y < 0)
            return;
        if (y >= (int)m_dwSurfHeight)
        {
            iLen += y - m_dwSurfHeight + 1;
            y = m_dwSurfHeight - 1;
        }
        if (iLen >= 0)
            return;
        pVid += x * 3 + lPitch * y;
        for (BYTE* p = pVid + (iLen + 1) * lPitch; p <= pVid; p += lPitch)
            *(DWORD*)p = dwColor;
    }
}

#line 2949
// FUNCTION: AOA_2_8_0 0x54c940
// ?VLine32@CDxSurface@@QAEXHHHK@Z
void CDxSurface::VLine32(int x, int y, int iLen, DWORD dwColor)
{
    unsigned int uPitch = (unsigned int)m_lPitch >> 2;
    DWORD* pVid = (DWORD*)m_pbBits;
#line 2963
    AOA_ASSERT(pVid);
    if (x < 0 || x >= (int)m_dwSurfWidth)
        return;
    if (iLen > 0)
    {
        if (y < 0)
        {
            iLen += y;
            y = 0;
        }
        if (y + iLen > (int)m_dwSurfHeight)
            iLen = m_dwSurfHeight - y;
        if (iLen <= 0)
            return;
        DWORD* p = pVid + (uPitch * y + x);
        DWORD* pEnd = p + uPitch * iLen;
        for (; p < pEnd; p += uPitch)
            *p = dwColor;
    }
    else
    {
        if (y < 0)
            return;
        if (y >= (int)m_dwSurfHeight)
        {
            iLen += y - m_dwSurfHeight + 1;
            y = m_dwSurfHeight - 1;
        }
        if (iLen >= 0)
            return;
        DWORD* pEnd = pVid + (uPitch * y + x);
        for (DWORD* p = pEnd + (iLen + 1) * uPitch; p <= pEnd; p += uPitch)
            *p = dwColor;
    }
}

// For the routines a format has not got. The exe shares them with CSquadTreatyDlg::OnSkinEvent (0x402060), not with
// the inline IGfxTableNotify::OnClick (0x465b80), so they were ordinary functions; their place in the file is not known.
void CDxSurface::NoGradient(SRect* prc, DWORD dwLeft, DWORD dwRight, SRect* prcAll)
{
}

void CDxSurface::NoUnk158(SRect* prc, DWORD dwLeft, DWORD dwRight, SRect* prcAll)
{
}

void CDxSurface::NoCopy(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch, POINT* pptDest)
{
}

#line 2999
// FUNCTION: AOA_2_8_0 0x54ca30
// ?Gradient16@CDxSurface@@QAEXPAUSRect@@KK0@Z
void CDxSurface::Gradient16(SRect* prc, DWORD dwLeft, DWORD dwRight, SRect* prcAll)
{
    WORD* pVid = (WORD*)m_pbBits;
    unsigned int uPitch = (unsigned int)m_lPitch >> 1;
#line 3014
    AOA_ASSERT(pVid);
    int iWidth = prc->right - prc->left + 1;
    if (iWidth <= 0)
        return;
    int iX = prc->left;
    int iY = prc->top;
    if (iY < 0 || iY >= (int)m_dwSurfHeight || iX >= (int)m_dwSurfWidth)
        return;
    if (!prcAll)
        prcAll = prc;
    if (iX < 0)
    {
        iWidth += iX;
        iX = 0;
    }
    if (iX + iWidth > (int)m_dwSurfWidth)
        iWidth = m_dwSurfWidth - iX;
    if (iWidth <= 0)
        return;
    BYTE ucBlue1 = (BYTE)dwLeft;
    BYTE ucGreen1 = (BYTE)(dwLeft >> 8);
    BYTE ucRed1 = (BYTE)(dwLeft >> 16);
    BYTE ucBlue = (BYTE)dwRight;
    BYTE ucRed = (BYTE)(dwRight >> 16);
    BYTE ucGreen = (BYTE)(dwRight >> 8);
    int iBlue = ucBlue - ucBlue1;
    int iRed = ucRed - ucRed1;
    int iGreen = ucGreen - ucGreen1;
    // one row, copied to all of them
    CVarArray<WORD> cRow;
    cRow.SetSize(iWidth);
    int iAll = prcAll->right - prcAll->left + 1;
    if (!iAll)
        return;
    int iPos = iX - prcAll->left + iWidth - 1;
    unsigned int i = iWidth;
    int iHalf = iAll >> 1;
    int iRedStep = -iRed;
    int iBlueStep = -iBlue;
    int iGreenStep = -iGreen;
    int iB = iPos * iBlue + iHalf;
    int iG = iPos * iGreen + iHalf;
    int iR = iPos * iRed + iHalf;
    do
    {
        if (iPos >= 0 && iPos <= iAll)
        {
            ucRed = (BYTE)(iR / iAll + ucRed1);
            ucGreen = (BYTE)(iG / iAll + ucGreen1);
            ucBlue = (BYTE)(iB / iAll + ucBlue1);
        }
        iPos--;
        iR += iRedStep;
        iG += iGreenStep;
        iB += iBlueStep;
        cRow[--i] = (WORD)PackColor(ucRed, ucGreen, ucBlue, 0);
    } while (i);
    unsigned int uDest = iY * uPitch + iX;
    WORD* pwRow = pVid + uDest;
    int iRows = prc->bottom - prc->top + 1;
    WORD* pwDest = pwRow + (iRows - 1) * uPitch;
    while (iRows--)
    {
        memcpy(pwDest, cRow.GetList(), iWidth * sizeof(WORD));
        pwDest -= uPitch;
    }
}

#line 3082
// FUNCTION: AOA_2_8_0 0x54cdd0
// ?CopyImage16@CDxSurface@@QAEXPBXPAUSRect@@HPAUtagPOINT@@@Z
void CDxSurface::CopyImage16(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch, POINT* pptDest)
{
    int iIndex = m_uActiveSurfaceIndex;
    SDxSurfaceBuffer* psInfo = &m_cSurfaceList.m_pacList[iIndex];
    if (m_bUseBackup == true && IsVideoMemory(iIndex))
    {
#line 3141
        AOA_ASSERT(psInfo->piDxSurfaceBkp);
    }
    Lock(true, iIndex, NULL);
#line 3145
    AOA_ASSERT(psInfo->sDDSD.lpSurface);
    WORD* pwSurface = (WORD*)psInfo->sDDSD.lpSurface;
    LONG lPitch = GetSurface(iIndex).sDDSD.lPitch;
    int iDestSkip = (lPitch - (prcSrc->right - prcSrc->left + 1) * sizeof(WORD)) / sizeof(WORD);
    const WORD* pwSrc = (const WORD*)pSrcBuf + prcSrc->top * iSrcPitch + prcSrc->left;
    WORD* pwDest = pwSurface + m_dwSurfWidth * pptDest->y + pptDest->x;
    int iSrcSkip = iSrcPitch - (prcSrc->right - prcSrc->left + 1);
    for (int y = 0; y < prcSrc->bottom - prcSrc->top + 1; y++)
    {
        for (int x = 0; x < prcSrc->right - prcSrc->left + 1; x++)
            *pwDest++ = *pwSrc++;
        pwDest += iDestSkip;
        pwSrc += iSrcSkip;
    }
    Unlock(iIndex, NULL);
    if (IsVideoMemory(iIndex))
    {
        if (m_bUseBackup == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
}

#line 3169
// FUNCTION: AOA_2_8_0 0x54cfb0
// ?SetImage_16From24@CDxSurface@@QAEXPBXPAUSRect@@HPAUtagPOINT@@@Z
void CDxSurface::SetImage_16From24(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch, POINT* pptDest)
{
    int iIndex = m_uActiveSurfaceIndex;
    SDxSurfaceBuffer* psInfo = &m_cSurfaceList[iIndex];
    if (m_bUseBackup == true && IsVideoMemory(iIndex))
    {
        g_cLog.Printf("WARNING (CDxSurface::SetImage_16From24) Name(%s) VisMem(%d) TexManage(%d)", m_cName.Str(),
            IsVideoMemory(iIndex), m_pcCurrent->sDDSD.ddsCaps.dwCaps2 & DDSCAPS2_TEXTUREMANAGE);
#line 3190
        AOA_ASSERT(psInfo->piDxSurfaceBkp);
    }
    Lock(true, iIndex, NULL);
#line 3194
    AOA_ASSERT(psInfo->sDDSD.lpSurface);
    BYTE* pbSurface = (BYTE*)psInfo->sDDSD.lpSurface;
    DWORD dwPitch = GetSurface(iIndex).sDDSD.lPitch;
    int iWidth = prcSrc->GetWidth();
    int iDestSkip = dwPitch - dwPitch / m_dwSurfWidth * iWidth;
    const BYTE* pbSrc = (const BYTE*)pSrcBuf + (prcSrc->top * iSrcPitch + prcSrc->left) * 3;
    WORD* pwDest = (WORD*)(pbSurface + (m_dwSurfWidth * pptDest->y + pptDest->x) * m_uBytesPerPixel);
    unsigned int uSrcSkip = (iSrcPitch - prcSrc->GetWidth()) * sizeof(RGBTRIPLE);
    for (int y = 0; y < prcSrc->GetHeight(); y++)
    {
        for (int x = 0; x < prcSrc->GetWidth(); x++)
        {
            *pwDest = (WORD)PackColor(*(const DWORD*)pbSrc | 0xff000000);
            pbSrc += 3;
            pwDest++;
        }
        pwDest = (WORD*)((BYTE*)pwDest + iDestSkip);
        pbSrc += uSrcSkip;
    }
    Unlock(iIndex, NULL);
    if (IsVideoMemory(iIndex))
    {
        if (m_bUseBackup == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
}

#line 3223
// FUNCTION: AOA_2_8_0 0x54d2b0
// ?SetImage32To24@CDxSurface@@QAEXPBXPAUSRect@@HPAUtagPOINT@@@Z
void CDxSurface::SetImage32To24(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch, POINT* pptDest)
{
    int iIndex = m_uActiveSurfaceIndex;
    SDxSurfaceBuffer* psInfo = &m_cSurfaceList[iIndex];
    if (m_bUseBackup == true && IsVideoMemory(iIndex))
    {
#line 3288
        AOA_ASSERT(psInfo->piDxSurfaceBkp);
    }
    Lock(true, iIndex, NULL);
#line 3292
    AOA_ASSERT(psInfo->sDDSD.lpSurface);
    BYTE* pbDest = (BYTE*)psInfo->sDDSD.lpSurface;
    DWORD dwPitch = GetSurface(iIndex).sDDSD.lPitch;
    int iWidth = prcSrc->GetWidth();
    int iDestSkip = dwPitch - dwPitch / m_dwSurfWidth * iWidth;
    const BYTE* pbSrc = (const BYTE*)pSrcBuf + (prcSrc->top * iSrcPitch + prcSrc->left) * 4;
    pbDest += (m_dwSurfWidth * pptDest->y + pptDest->x) * m_uBytesPerPixel;
    unsigned int uSrcSkip = (iSrcPitch - prcSrc->GetWidth()) * sizeof(DWORD);
    for (int y = 0; y < prcSrc->GetHeight(); y++)
    {
        for (int x = 0; x < prcSrc->GetWidth(); x++)
        {
            *(DWORD*)pbDest = (DWORD)PackColor(*(const DWORD*)pbSrc);
            pbSrc += 4;
            pbDest += 3;
        }
        pbDest += iDestSkip;
        pbSrc += uSrcSkip;
    }
    Unlock(iIndex, NULL);
    if (IsVideoMemory(iIndex))
    {
        if (m_bUseBackup == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
}

// FUNCTION: AOA_2_8_0 0x54d570
// ?CopyImage32@CDxSurface@@QAEXPBXPAUSRect@@HPAUtagPOINT@@@Z
void CDxSurface::CopyImage32(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch, POINT* pptDest)
{
    int iIndex = m_uActiveSurfaceIndex;
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList.m_pacList[iIndex];
    Lock(true, iIndex, NULL);
    BYTE* pbSurface = (BYTE*)rcBuf.sDDSD.lpSurface;
    if (!pbSurface)
        return;
    LONG lPitch = GetSurface(iIndex).sDDSD.lPitch;
    const BYTE* pbSrc = (const BYTE*)pSrcBuf + (prcSrc->top * iSrcPitch + prcSrc->left) * sizeof(DWORD);
    BYTE* pbDest = pbSurface + (m_dwSurfWidth * pptDest->y + pptDest->x) * m_uBytesPerPixel;
    int iSrcStride = iSrcPitch * sizeof(DWORD);
    int iRowBytes = (prcSrc->right - prcSrc->left + 1) * sizeof(DWORD);
    for (int y = 0; y < prcSrc->bottom - prcSrc->top + 1; y++)
    {
        memcpy(pbDest, pbSrc, iRowBytes);
        pbDest += lPitch;
        pbSrc += iSrcStride;
    }
    Unlock(iIndex, NULL);
    if (IsVideoMemory(iIndex))
    {
        if (m_bUseBackup == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
}

#line 3351
// FUNCTION: AOA_2_8_0 0x54d6d0
// ?SetImage24To32@CDxSurface@@QAEXPBXPAUSRect@@HPAUtagPOINT@@@Z
void CDxSurface::SetImage24To32(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch, POINT* pptDest)
{
    int iIndex = m_uActiveSurfaceIndex;
    SDxSurfaceBuffer* psInfo = &m_cSurfaceList[iIndex];
    if (m_bUseBackup == true && IsVideoMemory(iIndex))
    {
#line 3410
        AOA_ASSERT(psInfo->piDxSurfaceBkp);
    }
    Lock(true, iIndex, NULL);
#line 3414
    AOA_ASSERT(psInfo->sDDSD.lpSurface);
    BYTE* pbDest = (BYTE*)psInfo->sDDSD.lpSurface;
    DWORD dwPitch = GetSurface(iIndex).sDDSD.lPitch;
    int iWidth = prcSrc->GetWidth();
    int iDestSkip = dwPitch - dwPitch / m_dwSurfWidth * iWidth;
    const BYTE* pbSrc = (const BYTE*)pSrcBuf + (prcSrc->top * iSrcPitch + prcSrc->left) * 3;
    pbDest += (m_dwSurfWidth * pptDest->y + pptDest->x) * m_uBytesPerPixel;
    unsigned int uSrcSkip = (iSrcPitch - prcSrc->GetWidth()) * sizeof(RGBTRIPLE);
    for (int y = 0; y < prcSrc->GetHeight(); y++)
    {
        for (int x = 0; x < prcSrc->GetWidth(); x++)
        {
            *(DWORD*)pbDest = (DWORD)PackColor(*(const DWORD*)pbSrc | 0xff000000);
            pbSrc += 3;
            pbDest += 4;
        }
        pbDest += iDestSkip;
        pbSrc += uSrcSkip;
    }
    Unlock(iIndex, NULL);
    if (IsVideoMemory(iIndex))
    {
        if (m_bUseBackup == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
}

#line 3443
// FUNCTION: AOA_2_8_0 0x54d990
// ?SetImage32To16@CDxSurface@@QAEXPBXPAUSRect@@HPAUtagPOINT@@@Z
void CDxSurface::SetImage32To16(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch, POINT* pptDest)
{
    int iIndex = m_uActiveSurfaceIndex;
    SDxSurfaceBuffer* psInfo = &m_cSurfaceList[iIndex];
    if (!psInfo->m_sAlpha.m_dwMask)
    {
        SetImage_32to4444(pSrcBuf, prcSrc, iSrcPitch, pptDest);
        return;
    }
    if (m_bUseBackup == true && IsVideoMemory(iIndex))
    {
#line 3466
        AOA_ASSERT(psInfo->piDxSurfaceBkp);
    }
    Lock(true, iIndex, NULL);
#line 3470
    AOA_ASSERT(psInfo->sDDSD.lpSurface);
    BYTE* pbSurface = (BYTE*)psInfo->sDDSD.lpSurface;
    DWORD dwPitch = GetSurface(iIndex).sDDSD.lPitch;
    int iWidth = prcSrc->GetWidth();
    int iDestSkip = dwPitch - dwPitch / m_dwSurfWidth * iWidth;
    const DWORD* pdwSrc = (const DWORD*)pSrcBuf + prcSrc->top * iSrcPitch + prcSrc->left;
    WORD* pwDest = (WORD*)(pbSurface + (m_dwSurfWidth * pptDest->y + pptDest->x) * m_uBytesPerPixel);
    unsigned int uSrcSkip = (iSrcPitch - prcSrc->GetWidth()) * sizeof(DWORD);
    for (int y = 0; y < prcSrc->GetHeight(); y++)
    {
        for (int x = 0; x < prcSrc->GetWidth(); x++)
        {
            *pwDest = (WORD)PackColor(*pdwSrc);
            pdwSrc++;
            pwDest++;
        }
        pwDest = (WORD*)((BYTE*)pwDest + iDestSkip);
        pdwSrc = (const DWORD*)((const BYTE*)pdwSrc + uSrcSkip);
    }
    Unlock(iIndex, NULL);
    if (IsVideoMemory(iIndex))
    {
        if (m_bUseBackup == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
    DxLog(g_pcGfx, "Image loaded");
}

#line 3500
// FUNCTION: AOA_2_8_0 0x54dc80
// ?FillBumpMap@CDxSurface@@QAEXPBDHHH@Z
void CDxSurface::FillBumpMap(const char* pcPixels, int iWidth, int iHeight, int iIndex)
{
    SDxSurfaceBuffer* psInfo = &m_cSurfaceList[iIndex];
    Lock(true, iIndex, NULL);
    BYTE* pbDest = (BYTE*)psInfo->sDDSD.lpSurface;
#line 3519
    AOA_ASSERT(psInfo->sDDSD.lpSurface);
    const BYTE* pbSrc = (const BYTE*)pcPixels;
    int iRow = iWidth * 3;
    int iPitch = GetSurface(iIndex).sDDSD.lPitch;
    int iBytes = iPitch / m_dwSurfWidth;
    int iSkip = iPitch - iBytes * iWidth;
    int iLastX = iWidth - 1;
    for (int y = 0; y < iHeight - 1; y++)
    {
        for (int x = 0; x < iLastX; x++)
        {
            WORD wPixel = pbSrc[0];
            WORD wRight = pbSrc[3];
            WORD wBelow = pbSrc[iRow];
            *(WORD*)pbDest = ((wRight - wPixel) << 8) | (wBelow - wPixel);
            pbSrc += 3;
            pbDest += iBytes;
        }
        WORD wPixel = pbSrc[0];
        WORD wBelow = pbSrc[iRow];
        *(WORD*)pbDest = wBelow - wPixel;
        pbSrc += 3;
        pbDest += iBytes + iSkip;
    }
    for (int x = 0; x < iLastX; x++)
    {
        WORD wPixel = pbSrc[0];
        WORD wRight = pbSrc[3];
        *(WORD*)pbDest = (wRight - wPixel) << 8;
        pbSrc += 3;
        pbDest += iBytes;
    }
    *(WORD*)pbDest = 0;
    Unlock(iIndex, NULL);
    if (IsVideoMemory(iIndex))
    {
        if (m_bUseBackup == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
}

#line 3562
// FUNCTION: AOA_2_8_0 0x54de40
// ?CopyFromBuffer@CDxSurface@@QAEXPBXHPAUSRect@@HPAUtagPOINT@@@Z
void CDxSurface::CopyFromBuffer(const void* pSrcBuf, int iBits, SRect* prcDest, int iPitch, POINT* pptSrc)
{
#line 3596
    AOA_ASSERT(pSrcBuf);
    switch (iBits)
    {
    case 16:
        (this->*m_pfnCopy16)(pSrcBuf, prcDest, iPitch, pptSrc);
        break;
    case 24:
        (this->*m_pfnCopy24)(pSrcBuf, prcDest, iPitch, pptSrc);
        break;
    case 32:
        (this->*m_pfnCopy32)(pSrcBuf, prcDest, iPitch, pptSrc);
        break;
    }
}

#line 3611
// FUNCTION: AOA_2_8_0 0x54ded0
// ?SetImage_32to4444@CDxSurface@@QAEXPBXPAUSRect@@HPAUtagPOINT@@@Z
void CDxSurface::SetImage_32to4444(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch, POINT* pptDest)
{
    DxLog(g_pcGfx, "(Status) entering SetImage_32to4444");
    int iIndex = m_uActiveSurfaceIndex;
    SDxSurfaceBuffer* psInfo = &m_cSurfaceList[iIndex];
    if (m_bUseBackup == true && IsVideoMemory(iIndex))
    {
#line 3621
        AOA_ASSERT(psInfo->piDxSurfaceBkp);
    }
    WORD* puiTarget = (WORD*)Lock(true, iIndex, NULL);
#line 3625
    AOA_ASSERT(puiTarget);
    DWORD dwPitch = GetSurface(iIndex).sDDSD.lPitch;
    int iWidth = prcSrc->GetWidth();
    int iDestSkip = dwPitch - dwPitch / m_dwSurfWidth * iWidth;
    const DWORD* pdwSrc = (const DWORD*)pSrcBuf + prcSrc->top * iSrcPitch + prcSrc->left;
    WORD* pwDest = puiTarget + m_dwSurfWidth * pptDest->y + pptDest->x;
    unsigned int uSrcSkip = (iSrcPitch - prcSrc->GetWidth()) * sizeof(DWORD);
    for (int y = 0; y < prcSrc->GetHeight(); y++)
    {
        for (int x = 0; x < prcSrc->GetWidth(); x++)
        {
            DWORD dwColor = *pdwSrc++;
            *pwDest++ = (WORD)(((dwColor >> 16) & 0xf000) | ((dwColor >> 12) & 0xf00) | ((dwColor >> 8) & 0xf0)
                | ((dwColor >> 4) & 0xf));
        }
        pwDest += iDestSkip;
        pdwSrc = (const DWORD*)((const BYTE*)pdwSrc + uSrcSkip);
    }
    Unlock(iIndex, NULL);
    if (IsVideoMemory(iIndex))
    {
        if (m_bUseBackup == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
    DxLog(g_pcGfx, "(Status) (SetImage_32to4444) Image(%s) loaded.", m_cName.Str());
}
