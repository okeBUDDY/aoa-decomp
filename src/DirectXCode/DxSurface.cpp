// DirectXCode\DxSurface.cpp: the DirectDraw surface wrapper. Only the small
// functions are here so far.
#include "../AoAClientCode/StdAfx.h"
#include <ddraw.h>
#include "Dx7Api.hpp"

// running count of surfaces made; each takes the next value as its ID
// at 0x5de490
DWORD g_dwDxSurfaceCount;

// FUNCTION: 0x548660
CDxSurface::CDxSurface()
{
    m_dwId = g_dwDxSurfaceCount;
    g_dwDxSurfaceCount++;
    m_bLocked = false;
    m_bOpaque = false;
    m_dwBackBuffer = 0;
    m_adwUnk114[0] = 0;
    m_adwUnk114[1] = 0;
    m_adwUnk114[2] = 0;
    m_adwUnk114[3] = 0;
    m_adwUnk114[4] = 0;
    m_dwUnk14 = 0;
    Free();
    m_cUnk2c.m_uGrowBy = 1;
}

// FUNCTION: 0x548740
CDxSurface::~CDxSurface()
{
    Free();
}

// FUNCTION: 0x548720 ??_GCDxSurface@@UAEPAXI@Z

// FUNCTION: 0x5487e0
void CDxSurface::SetPrimary()
{
    Free();
    m_ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_3DDEVICE;
    m_ddsd.dwFlags = DDSD_CAPS;
    m_bUnk96 = true;
}

// FUNCTION: 0x548b10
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
    m_bUnk94 = true;
    m_bUnk96 = true;
}

// FUNCTION: 0x549d00
// In the original this is an inline in DxSurface.hpp (its assert names that
// file), emitted out of line because the pixel-op table takes its address.
void CDxSurface::Unsupported()
{
#line 432
    AOA_ASSERT(false);
}

// FUNCTION: 0x549d30
void CDxSurface::SetPixel16(int x, int y, WORD wColor)
{
    ((WORD*)m_pbBits)[m_uPitchPixels * y + x] = wColor;
}

// FUNCTION: 0x549d50
void CDxSurface::SetPixelRGBA16(int x, int y, DWORD dwColor)
{
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uCurrent];
    ((WORD*)m_pbBits)[m_uPitchPixels * y + x] = (WORD)(
        ((((dwColor >> 16) & 0xff) >> (8 - rcSurf.m_sRed.m_uBits)) << rcSurf.m_sRed.m_uShift) |
        ((((dwColor >> 8) & 0xff) >> (8 - rcSurf.m_sGreen.m_uBits)) << rcSurf.m_sGreen.m_uShift) |
        (((dwColor & 0xff) >> (8 - rcSurf.m_sBlue.m_uBits)) << rcSurf.m_sBlue.m_uShift) |
        (((dwColor >> 24) >> (8 - rcSurf.m_sAlpha.m_uBits)) << rcSurf.m_sAlpha.m_uShift));
}

// FUNCTION: 0x549e00
void CDxSurface::SetPixel24(int x, int y, DWORD dwColor)
{
    *(DWORD*)(m_pbBits + y * m_lPitch + x * 3) = dwColor;
}

// FUNCTION: 0x549e20
void CDxSurface::SetPixel32(int x, int y, DWORD dwColor)
{
    ((DWORD*)(m_pbBits + y * m_lPitch))[x] = dwColor;
}

// FUNCTION: 0x549e40
void CDxSurface::SetPixel16(unsigned int i, WORD wColor)
{
    if (m_uWidth == m_uPitchPixels)
        ((WORD*)m_pbBits)[i] = wColor;
    else
        ((WORD*)m_pbBits)[(i / m_uWidth) * m_uPitchPixels + i % m_uWidth] = wColor;
}

// FUNCTION: 0x549e90 ?SetPixelRGBA16@CDxSurface@@QAEXIK@Z
void CDxSurface::SetPixelRGBA16(unsigned int i, DWORD dwColor)
{
    if (m_uWidth == m_uPitchPixels)
    {
        SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uCurrent];
        ((WORD*)m_pbBits)[i] = (WORD)(
            ((((dwColor >> 16) & 0xff) >> (8 - rcSurf.m_sRed.m_uBits)) << rcSurf.m_sRed.m_uShift) |
            ((((dwColor >> 8) & 0xff) >> (8 - rcSurf.m_sGreen.m_uBits)) << rcSurf.m_sGreen.m_uShift) |
            (((dwColor & 0xff) >> (8 - rcSurf.m_sBlue.m_uBits)) << rcSurf.m_sBlue.m_uShift) |
            (((dwColor >> 24) >> (8 - rcSurf.m_sAlpha.m_uBits)) << rcSurf.m_sAlpha.m_uShift));
    }
    else
    {
        SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uCurrent];
        ((WORD*)m_pbBits)[(i / m_uWidth) * m_uPitchPixels + i % m_uWidth] = (WORD)(
            ((((dwColor >> 16) & 0xff) >> (8 - rcSurf.m_sRed.m_uBits)) << rcSurf.m_sRed.m_uShift) |
            ((((dwColor >> 8) & 0xff) >> (8 - rcSurf.m_sGreen.m_uBits)) << rcSurf.m_sGreen.m_uShift) |
            (((dwColor & 0xff) >> (8 - rcSurf.m_sBlue.m_uBits)) << rcSurf.m_sBlue.m_uShift) |
            (((dwColor >> 24) >> (8 - rcSurf.m_sAlpha.m_uBits)) << rcSurf.m_sAlpha.m_uShift));
    }
}

// FUNCTION: 0x54a000 ?SetPixel24@CDxSurface@@QAEXIK@Z
void CDxSurface::SetPixel24(unsigned int i, DWORD dwColor)
{
    *(DWORD*)(m_pbBits + (i / m_uWidth) * m_lPitch + (i % m_uWidth) * 3) = dwColor;
}

// FUNCTION: 0x54a040 ?SetPixel32@CDxSurface@@QAEXIK@Z
void CDxSurface::SetPixel32(unsigned int i, DWORD dwColor)
{
    ((DWORD*)(m_pbBits + (i / m_uWidth) * m_lPitch))[i % m_uWidth] = dwColor;
}

// FUNCTION: 0x54a070
DWORD CDxSurface::GetPixel16(int x, int y)
{
    return *(DWORD*)(m_pbBits + y * m_lPitch + x * 2);
}

// FUNCTION: 0x54a090
DWORD CDxSurface::GetPixel24(int x, int y)
{
    return *(DWORD*)(m_pbBits + y * m_lPitch + x * 3);
}

// FUNCTION: 0x54a0b0
DWORD CDxSurface::GetPixel32(int x, int y)
{
    return ((DWORD*)(m_pbBits + y * m_lPitch))[x];
}

// FUNCTION: 0x54a6e0
void CDxSurface::Free()
{
    if (m_cSurfaceList.m_uCount)
    {
        if (m_cSurfaceList.m_pacList[0].m_piBackup)
        {
            m_cSurfaceList.m_pacList[0].m_piBackup->Release();
            m_cSurfaceList.m_pacList[0].m_piBackup = NULL;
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
    m_uCurrent = 0;
    m_dwSurfWidth = 0;
    m_dwSurfHeight = 0;
    m_uBitCount = 0;
    m_uBytesPerPixel = 0;
    m_uWidth = 0;
    m_uHeight = 0;
    m_dwUnk70 = 0;
    m_rcArea.left = 0;
    m_rcArea.top = 0;
    m_rcArea.right = 0;
    m_rcArea.bottom = 0;
    m_rcSurface.left = 0;
    m_rcSurface.top = 0;
    m_rcSurface.right = 0;
    m_rcSurface.bottom = 0;
    m_bUnk94 = false;
    m_bUnk96 = false;
    m_bLocked = false;
    m_pcCurrent = NULL;
    m_lPitch = 0;
    m_uPitchPixels = 0;
    m_pbBits = NULL;
    memset(&m_ddsd, 0, sizeof(m_ddsd));
    m_ddsd.dwFlags = DDSD_CAPS;
    m_ddsd.dwSize = sizeof(m_ddsd);
}

// FUNCTION: 0x54a7d0
bool CDxSurface::Reset(bool bRestore, HRESULT* phr)
{
    HRESULT hr = DD_OK;
    for (unsigned int i = 0; i < m_cSurfaceList.m_uCount; i++)
    {
        SDxSurfaceBuffer* psInfo = &m_cSurfaceList.m_pacList[i];
#line 972
        AOA_ASSERT(psInfo->piDxSurface);
        if (psInfo->piDxSurface->IsLost() != DD_OK)
        {
            psInfo->piDxSurface->Restore();
            bRestore = true;
        }
        if (IsVideoMemory(i) && psInfo->m_piBackup && bRestore)
        {
            DDBLTFX sFx;
            memset(&sFx, 0, sizeof(sFx));
            sFx.dwSize = sizeof(sFx);
            hr = psInfo->piDxSurface->Blt(NULL, psInfo->m_piBackup, NULL, 0, &sFx);
            if (hr != DD_OK)
#line 987
                DxReportError(hr, "(Warning) Restore surface blt failed", __FILE__, __LINE__);
        }
    }
    if (phr)
        *phr = hr;
    return hr == DD_OK;
}

HRESULT DxBltFast(IDirectDrawSurface7* piDest, POINT* psPos,
                  IDirectDrawSurface7* piSrc, RECT* psRect);

// FUNCTION: 0x54a900 ?Backup@CDxSurface@@QAEXH@Z
void CDxSurface::Backup(int iIndex)
{
    unsigned int uFirst, uLast;
    if (iIndex < 0)
    {
        uFirst = 0;
        uLast = m_cSurfaceList.m_uCount - 1;
    }
    else
        uFirst = uLast = iIndex;
    for (unsigned int i = uFirst; i <= uLast; i++)
    {
        if (IsVideoMemory(i))
        {
            SDxSurfaceBuffer* psInfo = &m_cSurfaceList.m_pacList[i];
            if (!psInfo->m_piBackup)
            {
                DxLog(g_pDx7Api, "Missing Backup Surface. size(%d, %d)",
                      m_dwSurfWidth, m_dwSurfHeight);
            }
            else
            {
                RECT rc = m_rcSurface;
                POINT sPos;
                sPos.x = 0;
                sPos.y = 0;
                DxBltFast(psInfo->m_piBackup, &sPos, psInfo->piDxSurface, &rc);
            }
        }
    }
}

// FUNCTION: 0x54aa00
HRESULT CDxSurface::Flip(bool bWait)
{
    HRESULT hr = DD_OK;
    if (m_cSurfaceList.m_pacList[0].m_ddsd.ddsCaps.dwCaps & DDSCAPS_FLIP)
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

// FUNCTION: 0x54aa60
void CDxSurface::SetCurrent(unsigned int uIndex)
{
#line 1060
    AOA_ASSERT(uIndex < m_cSurfaceList.GetCount());
    m_uCurrent = uIndex;
    m_pcCurrent = &m_cSurfaceList[uIndex];
    m_lPitch = m_cSurfaceList[uIndex].m_ddsd.lPitch;
    m_uPitchPixels = m_lPitch / (m_pcCurrent->m_ddsd.ddpfPixelFormat.dwRGBBitCount >> 3);
    m_pbBits = (BYTE*)m_cSurfaceList[uIndex].m_ddsd.lpSurface;
    m_pbBits = m_pbBits + m_rcArea.top * m_lPitch
        + m_lPitch / m_cSurfaceList[uIndex].m_ddsd.dwWidth * m_rcArea.left;
}

// FUNCTION: 0x54ab00 ?SetArea@CDxSurface@@QAEXPBUtagRECT@@@Z
void CDxSurface::SetArea(const RECT* prc)
{
    m_rcArea.left = prc->left;
    m_rcArea.top = prc->top;
    m_rcArea.right = prc->right;
    m_rcArea.bottom = prc->bottom;
    if (m_bLocked)
        m_pbBits = (BYTE*)m_cSurfaceList[m_uCurrent].m_ddsd.lpSurface
            + m_lPitch * m_rcArea.top + m_rcArea.left * m_uBytesPerPixel;
}

// FUNCTION: 0x54ace0
void CDxSurface::Unlock(int iIndex, RECT* prc)
{
    if (iIndex < 0)
        iIndex = m_uCurrent;
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[iIndex];
    IDirectDrawSurface7* piSurface = rcBuf.piDxSurface;
    if (!rcBuf.m_bLocked)
    {
        g_cLog.Printf("WARNING: atempting to unlock non-locked surface");
        return;
    }
    if (m_bUnk94 && rcBuf.m_piBackup && IsVideoMemory(iIndex))
        piSurface = rcBuf.m_piBackup;
    HRESULT hr = piSurface->Unlock(prc);
    if (hr)
    {
#line 1213
        DxReportError(hr, "(Warning) Unlock", __FILE__, __LINE__);
    }
}

// FUNCTION: 0x54af80
HRESULT CDxSurface::Fill(RECT* prc, int iArg)
{
    HRESULT hr = E_NOTIMPL;
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[m_uCurrent];
    if (IsVideoMemory(m_uCurrent) && !g_cDxSettings.m_bFlag3)
        return hr;
    IDirectDrawSurface7* piSurface = rcBuf.piDxSurface;
    if (piSurface)
    {
        DDBLTFX sFx;
        sFx.dwSize = sizeof(sFx);
        RECT rc = *prc;
        rc.left += m_rcArea.left;
        rc.right += m_rcArea.left;
        rc.top += m_rcArea.top;
        rc.bottom += m_rcArea.top;
        rc.right++;
        rc.bottom++;
        sFx.dwFillColor = iArg;
        hr = piSurface->Blt(&rc, NULL, NULL, DDBLT_COLORFILL, &sFx);
        if (hr != DD_OK && hr != DDERR_WASSTILLDRAWING)
        {
#line 1324
            DxLog(g_pDx7Api, "(Error:%s) File(%s) Line(%d) HRESULT(%s) ", m_cName.Str(), __FILE__, __LINE__, DxErrorString(hr));
            DxReportError(hr, "(Warning) FillRect", __FILE__, __LINE__);
        }
    }
    return hr;
}

// FUNCTION: 0x54b0a0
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
            DxLog(g_pDx7Api, "(Error) File(%s) Line(%d) INVALID RECT TgtPos(%d %d) SrcRect(%d %d %d %d)",
                  __FILE__, __LINE__, psPos->x, psPos->y,
                  psRect->left, psRect->top, psRect->right, psRect->bottom);
            return DDERR_INVALIDRECT;
        }
#line 1353
        DxLog(g_pDx7Api, "(Error) File(%s) Line(%d) HRESULT(%s) ", __FILE__, __LINE__, DxErrorString(hr));
    }
    return hr;
}
