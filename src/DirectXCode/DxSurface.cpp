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
            if (!psInfo->piDxSurfaceBkp)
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
                DxBltFast(psInfo->piDxSurfaceBkp, &sPos, psInfo->piDxSurface, &rc);
            }
        }
    }
}

// FUNCTION: 0x54aa00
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

// FUNCTION: 0x54aa60
void CDxSurface::SetCurrent(unsigned int uIndex)
{
#line 1060
    AOA_ASSERT(uIndex < m_cSurfaceList.GetCount());
    m_uCurrent = uIndex;
    m_pcCurrent = &m_cSurfaceList[uIndex];
    m_lPitch = m_cSurfaceList[uIndex].sDDSD.lPitch;
    m_uPitchPixels = m_lPitch / (m_pcCurrent->sDDSD.ddpfPixelFormat.dwRGBBitCount >> 3);
    m_pbBits = (BYTE*)m_cSurfaceList[uIndex].sDDSD.lpSurface;
    m_pbBits = m_pbBits + m_rcArea.top * m_lPitch
        + m_lPitch / m_cSurfaceList[uIndex].sDDSD.dwWidth * m_rcArea.left;
}

// FUNCTION: 0x54ab00 ?SetArea@CDxSurface@@QAEXPBUtagRECT@@@Z
void CDxSurface::SetArea(const RECT* prc)
{
    m_rcArea.left = prc->left;
    m_rcArea.top = prc->top;
    m_rcArea.right = prc->right;
    m_rcArea.bottom = prc->bottom;
    if (m_bLocked)
        m_pbBits = (BYTE*)m_cSurfaceList[m_uCurrent].sDDSD.lpSurface
            + m_lPitch * m_rcArea.top + m_rcArea.left * m_uBytesPerPixel;
}

// FUNCTION: 0x54ab60 ?Lock@CDxSurface@@QAEPAX_NHPAUtagRECT@@@Z
void* CDxSurface::Lock(bool bWait, int iIndex, RECT* prc)
{
    if (iIndex < 0)
        iIndex = m_uCurrent;
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[iIndex];
    IDirectDrawSurface7* piSurface = rcBuf.piDxSurface;
    if (!piSurface)
        return NULL;
    if (m_bUnk94 && rcBuf.piDxSurfaceBkp && IsVideoMemory(iIndex))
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
    if (iIndex == m_uCurrent)
        SetCurrent(iIndex);
    return rcBuf.sDDSD.lpSurface;
}

// the original calls Unlock everywhere; keep /Ob2 from inlining it
#pragma auto_inline(off)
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
    if (m_bUnk94 && rcBuf.piDxSurfaceBkp && IsVideoMemory(iIndex))
        piSurface = rcBuf.piDxSurfaceBkp;
    HRESULT hr = piSurface->Unlock(prc);
    if (hr)
    {
#line 1213
        DxReportError(hr, "(Warning) Unlock", __FILE__, __LINE__);
    }
}
#pragma auto_inline(on)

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

// FUNCTION: 0x54b2d0 ?BltTo@CDxSurface@@QAEJPAUIDirectDrawSurface7@@PAUtagRECT@@H1@Z
HRESULT CDxSurface::BltTo(IDirectDrawSurface7* piDest, RECT* prcDest, int iIndex, RECT* prcSrc)
{
    DDBLTFX sFx;
    memset(&sFx, 0, sizeof(sFx));
    sFx.dwSize = sizeof(sFx);
    SDxSurfaceBuffer& rcBuf = m_cSurfaceList[iIndex];
    RECT rc;
    if (prcSrc)
    {
        rc = *prcSrc;
        rc.left += m_rcArea.left;
        rc.top += m_rcArea.top;
        rc.right += m_rcArea.left;
        rc.bottom += m_rcArea.top;
    }
    else
        rc = m_rcArea;
    prcDest->right++;
    prcDest->bottom++;
    rc.right++;
    rc.bottom++;
    HRESULT hr = piDest->Blt(prcDest, rcBuf.piDxSurface, &rc, 0, &sFx);
    if (hr)
#line 1579
        DxReportError(hr, "(Warning) Blt( N )", __FILE__, __LINE__);
    return hr;
}

// FUNCTION: 0x54b3c0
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

// FUNCTION: 0x54b460 ?InitPixelMaskInfo@CDxSurface@@QAEXH@Z
// Near miss (113 bytes): the original schedules each channel's next mask load
// above the previous channel's m_uBits/m_uShift stores; ours stores first.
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
    rcBuf.m_sRed.CalcShiftBits();
    rcBuf.m_sGreen.CalcShiftBits();
    rcBuf.m_sBlue.CalcShiftBits();
    rcBuf.m_sAlpha.CalcShiftBits();
    rcBuf.m_dwUnkc0 = (((rcBuf.m_sAlpha.m_uBits << 4 | rcBuf.m_sRed.m_uBits) << 4
                        | rcBuf.m_sGreen.m_uBits) << 4) | rcBuf.m_sBlue.m_uBits;
}

// Line routines for the current format (m_pfnHLine / m_pfnVLine). The line
// starts at (x, y) and runs iLen pixels right (down); a negative iLen runs
// left (up) from there. Both are clipped to the surface.

// FUNCTION: 0x54c1e0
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

// FUNCTION: 0x54c2c0 ?HLineRGBA16@CDxSurface@@QAEXHHHK@Z
void CDxSurface::HLineRGBA16(int x, int y, int iLen, DWORD dwColor)
{
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uCurrent];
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

// FUNCTION: 0x54c430 ?HLine24@CDxSurface@@QAEXHHHK@Z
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
        BYTE* p = pVid + x * 3 + lPitch * y;
        BYTE* pEnd = p + iLen * 3;
        for (; p < pEnd; p += 3)
            *(DWORD*)p = dwColor;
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
        BYTE* pEnd = pVid + x * 3 + lPitch * y;
        for (BYTE* p = pEnd + iLen * 3 + 1; p <= pEnd; p += 3)
            *(DWORD*)p = dwColor;
    }
}

// FUNCTION: 0x54c510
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

// FUNCTION: 0x54c5f0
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

// FUNCTION: 0x54c6e0 ?VLineRGBA16@CDxSurface@@QAEXHHHK@Z
void CDxSurface::VLineRGBA16(int x, int y, int iLen, DWORD dwColor)
{
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uCurrent];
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

// FUNCTION: 0x54c860 ?VLine24@CDxSurface@@QAEXHHHK@Z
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
        BYTE* p = pVid + x * 3 + lPitch * y;
        BYTE* pEnd = p + lPitch * iLen;
        for (; p < pEnd; p += lPitch)
            *(DWORD*)p = dwColor;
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
        BYTE* pEnd = pVid + x * 3 + lPitch * y;
        for (BYTE* p = pEnd + (iLen + 1) * lPitch; p <= pEnd; p += lPitch)
            *(DWORD*)p = dwColor;
    }
}

// FUNCTION: 0x54c940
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

// FUNCTION: 0x54cdd0
void CDxSurface::CopyImage16(const void* pSrcBuf, RECT* prcSrc, int iSrcPitch, POINT* pptDest)
{
    int iIndex = m_uCurrent;
    SDxSurfaceBuffer* psInfo = &m_cSurfaceList.m_pacList[iIndex];
    if (m_bUnk94 == true && IsVideoMemory(iIndex))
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
        if (m_bUnk94 == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
}

// FUNCTION: 0x54d570
void CDxSurface::CopyImage32(const void* pSrcBuf, RECT* prcSrc, int iSrcPitch, POINT* pptDest)
{
    int iIndex = m_uCurrent;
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
        if (m_bUnk94 == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
}

// FUNCTION: 0x54d990
// Near miss: the original computes the source row skip as ((right + 1) * 0x3fffffff
// + left + iSrcPitch) * 4 and keeps the counters in other stack slots.
void CDxSurface::SetImage32To16(const void* pSrcBuf, RECT* prcSrc, int iSrcPitch, POINT* pptDest)
{
    int iIndex = m_uCurrent;
    SDxSurfaceBuffer* psInfo = &m_cSurfaceList[iIndex];
    if (!psInfo->m_sAlpha.m_dwMask)
    {
        SetImage32To4444(pSrcBuf, prcSrc, iSrcPitch, pptDest);
        return;
    }
    if (m_bUnk94 == true && IsVideoMemory(iIndex))
    {
#line 3466
        AOA_ASSERT(psInfo->piDxSurfaceBkp);
    }
    Lock(true, iIndex, NULL);
#line 3470
    AOA_ASSERT(psInfo->sDDSD.lpSurface);
    BYTE* pbSurface = (BYTE*)psInfo->sDDSD.lpSurface;
    DWORD dwPitch = GetSurface(iIndex).sDDSD.lPitch;
    int iWidth = prcSrc->right - prcSrc->left + 1;
    int iDestSkip = dwPitch - dwPitch / m_dwSurfWidth * iWidth;
    const DWORD* pdwSrc = (const DWORD*)pSrcBuf + prcSrc->top * iSrcPitch + prcSrc->left;
    WORD* pwDest = (WORD*)(pbSurface + (m_dwSurfWidth * pptDest->y + pptDest->x) * m_uBytesPerPixel);
    int iSrcSkip = iSrcPitch - (prcSrc->right + 1 - prcSrc->left);
    for (int y = 0; y < prcSrc->bottom - prcSrc->top + 1; y++)
    {
        for (int x = 0; x < prcSrc->right - prcSrc->left + 1; x++)
        {
            *pwDest++ = (WORD)PackColor(*pdwSrc);
            pdwSrc++;
        }
        pwDest = (WORD*)((BYTE*)pwDest + iDestSkip);
        pdwSrc += iSrcSkip;
    }
    Unlock(iIndex, NULL);
    if (IsVideoMemory(iIndex))
    {
        if (m_bUnk94 == true)
            Reset(true, NULL);
        else
            Backup(iIndex);
    }
    DxLog(g_pDx7Api, "Image loaded");
}

// FUNCTION: 0x54de40
void CDxSurface::CopyFromBuffer(const void* pSrcBuf, int iBits, int iArg2, int iArg3, int iArg4)
{
#line 3596
    AOA_ASSERT(pSrcBuf);
    switch (iBits)
    {
    case 16:
        (this->*m_pfnCopy16)(pSrcBuf, iArg2, iArg3, iArg4);
        break;
    case 24:
        (this->*m_pfnCopy24)(pSrcBuf, iArg2, iArg3, iArg4);
        break;
    case 32:
        (this->*m_pfnCopy32)(pSrcBuf, iArg2, iArg3, iArg4);
        break;
    }
}

// Describes a DirectDraw pixel format into rcOut and returns its text (not yet decompiled).
char* DescribePixelFormat(CStr* pcOut, DDPIXELFORMAT* pddpf);

// FUNCTION: 0x54b880 ?EnumZBufferCallback@@YGJPAU_DDPIXELFORMAT@@PAX@Z
// Z-buffer enumeration callback: keeps the deepest format up to 16 bits, stops at 16.
HRESULT WINAPI EnumZBufferCallback(DDPIXELFORMAT* pddpf, void* pContext)
{
    if (pddpf->dwFlags == DDPF_ZBUFFER)
    {
        CStr cDesc(0x1000);
        DxLog(g_pDx7Api, "EnumZBufferCallback: %s", DescribePixelFormat(&cDesc, pddpf));
        if (pddpf->dwZBufferBitDepth <= 16)
        {
            *(DDPIXELFORMAT*)pContext = *pddpf;
            if (pddpf->dwZBufferBitDepth >= 16)
                return D3DENUMRET_CANCEL;
        }
    }
    return D3DENUMRET_OK;
}
