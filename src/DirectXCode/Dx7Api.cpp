// D:\dv\aoa\src\DirectXCode\Dx7Api.cpp (partial).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "Dx7Api.hpp"
#include <stdio.h>

// FUNCTION: 0x519760
SDxSettings g_cDxSettings;

BOOL WINAPI EnumDriversCallback(GUID* pGuid, LPSTR pcDesc, LPSTR pcName, LPVOID pContext, HMONITOR hMonitor);
// EnumDisplayModes callback, 0x51bb50 (static in the original; defined once matched).
HRESULT WINAPI EnumModesCallback(LPDDSURFACEDESC2 pDesc, LPVOID pContext);

// FUNCTION: 0x5197b0
bool CDxDll::Load()
{
    bool bLoaded = m_bLoaded;
    if (!bLoaded || !m_pfnCreate)
    {
        m_pfnEnumerateEx = (PFN_DDENUMERATEEX)GetProcAddress(m_hDDraw, "DirectDrawEnumerateExA");
        if (!m_pfnEnumerateEx)
            return false;
        m_pfnCreate = (PFN_DDCREATE)GetProcAddress(m_hDDraw, "DirectDrawCreate");
        if (!m_pfnCreate)
            return false;
        m_pfnInputCreate = GetProcAddress(m_hDInput, "DirectInputCreateA");
        if (!m_pfnInputCreate)
            return false;
        m_pfnCreateEx = (PFN_DDCREATEEX)GetProcAddress(m_hDDraw, "DirectDrawCreateEx");
        bLoaded = true;
        m_bLoaded = bLoaded;
    }
    return bLoaded;
}

// FUNCTION: 0x51a070 ??1CDxDriverList@@QAE@XZ
CDxDriverList::~CDxDriverList()
{
}

// FUNCTION: 0x51a370
void CDx7Api::Shutdown()
{
    if (m_piDD)
    {
        m_pTextMgr->SetTargets(NULL, NULL);
        DestroySurfaces();
        m_cPrimary.Free();
        if (m_bActive && m_iMode == 2)
            m_piDD->RestoreDisplayMode();
        m_bActive = false;
        if (m_piDD)
        {
            m_piDD->Release();
            m_piDD = NULL;
        }
    }
    m_cModes.m_uCount = 0;
}

// FUNCTION: 0x51a3e0
void CDx7Api::DestroySurfaces()
{
    m_c3DSurface.Destroy();
}

// FUNCTION: 0x51a3f0
void CDx7Api::ResetSurfaces()
{
    if (m_bActive)
    {
        m_cPrimary.Reset(false, NULL);
        m_c3DSurface.ResetTargets();
        if (m_pImageMgr)
            m_pImageMgr->Restore();
        if (m_pTextMgr)
            m_pTextMgr->Restore();
    }
}

// Force single precision, round to nearest, all exceptions masked
// (what Direct3D sets up anyway unless told DDSCL_FPUPRESERVE).
// NEAR-MISS: the original tests the control word in eax, stores it back as a
// dword, then reloads it and applies the three masks as separate 16-bit ops.
static inline void SetFpuControl()
{
    WORD wCW;
    __asm fstcw wCW
    if ((wCW & 0x300) || (wCW & 0x3f) != 0x3f || (wCW & 0xc00))
    {
        wCW &= ~0x300;
        wCW |= 0x3f;
        wCW &= ~0xc00;
        __asm fldcw wCW
    }
}

inline void CDx7Api::EnumDrivers()
{
    if (!CheckDll())
        return;
    m_cDrivers.m_uCount = 0;
    m_pDll->m_pfnEnumerateEx(EnumDriversCallback, &m_cDrivers, DDENUM_ATTACHEDSECONDARYDEVICES | DDENUM_NONDISPLAYDEVICES);
    for (unsigned int i = 0; i < m_cDrivers.m_uCount; i++)
        m_pLog->Printf("Direct Draw Enumeration [%d]: Driver = %s, Desciption = %s",
                       i, m_cDrivers.m_acNames[i].Str(), m_cDrivers.m_acDescs[i].Str());
}

// FUNCTION: 0x51a440
bool CDx7Api::Setup(int* piMajor, int* piMinor)
{
    if (!CheckDll())
    {
        if (piMajor)
            *piMajor = 0;
        if (piMinor)
            *piMinor = 0;
        return false;
    }
    bool bResult = m_pDll->DetectVersion();
    if (piMajor)
        *piMajor = m_pDll->m_iVersionMajor;
    if (piMinor)
        *piMinor = m_pDll->m_iVersionMinor;
    if (bResult)
    {
        if (m_bFpuSet != true)
        {
            m_bFpuSet = true;
            SetFpuControl();
        }
        SetFpuControl();
    }
    EnumDrivers();
    return bResult;
}

// FUNCTION: 0x51a7e0
void CDx7Api::EnumModes()
{
    if (m_piDD && m_cModes.m_uCount == 0)
    {
        m_cModes.m_uCount = 0;
        HRESULT hr = m_piDD->EnumDisplayModes(DDEDM_REFRESHRATES, NULL, &m_cModes, EnumModesCallback);
        if (hr != DD_OK)
#line 689
            DxReportError(hr, "WARNING [EnumDisplayModes]:", __FILE__, __LINE__);
    }
}

// FUNCTION: 0x51b790
void CDx7Api::SetMode(int iMode)
{
#line 1049
    AOA_ASSERT(m_piDD);
    DDSURFACEDESC2* pMode = &m_cModes.m_aModes[iMode];
    m_pLog->Printf("Setting Display Mode[%d]: Width[%d] Height[%d] bpp[%d]",
                   iMode, pMode->dwWidth, pMode->dwHeight,
                   pMode->ddpfPixelFormat.dwRGBBitCount);
    SetDisplayMode(pMode);
}

// FUNCTION: 0x51ba30
int CDx7Api::PageFlip(bool bWait)
{
    if (m_iMode == 2)
        return m_cPrimary.Flip(bWait);
    m_c3DSurface.Present(&m_cPrimary, 0, 0);
    return 0;
}

// FUNCTION: 0x51ba70
void DxLog(CDx7Api* pApi, const char* pcFormat, ...)
{
    char* pcBuf = new char[0x1000];
    va_list args;
    va_start(args, pcFormat);
    vsprintf(pcBuf, pcFormat, args);
    pApi->m_pLog->Printf("Log: %s", pcBuf);
    if (pcBuf)
        delete [] pcBuf;
}

// FUNCTION: 0x51bac0
BOOL WINAPI EnumDriversCallback(GUID* pGuid, LPSTR pcDesc, LPSTR pcName, LPVOID pContext, HMONITOR hMonitor)
{
    CDxDriverList* pList = (CDxDriverList*)pContext;
    pList->m_acNames[pList->m_uCount].Set(pcName);
    pList->m_acDescs[pList->m_uCount].Set(pcDesc);
    if (pGuid)
        pList->m_aGuids[pList->m_uCount] = *pGuid;
    else
        memset(&pList->m_aGuids[pList->m_uCount], 0, sizeof(GUID));
    pList->m_uCount++;
    return TRUE;
}

// FUNCTION: 0x51bb50
HRESULT WINAPI EnumModesCallback(LPDDSURFACEDESC2 pDesc, LPVOID pContext)
{
    CDxModeList* pList = (CDxModeList*)pContext;
    if ((pList->m_dwFlags & 0x400) &&
        pDesc->ddpfPixelFormat.dwRGBBitCount == 16 &&
        pDesc->dwWidth <= pList->m_dwMaxWidth &&
        pDesc->dwHeight <= pList->m_dwMaxHeight &&
        pDesc->dwWidth >= 640 && pDesc->dwHeight >= 480 &&
        (pDesc->dwRefreshRate == 0 || pDesc->dwRefreshRate >= 70))
    {
        pList->m_aModes[pList->m_uCount] = *pDesc;
        pList->m_uCount++;
    }
    return DDENUMRET_OK;
}

// FUNCTION: 0x51c180
void CDx7Api::Clear()
{
    if (FAILED(m_c3DSurface.m_pDevice->Clear(1, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0)))
        m_cPrimary.FillArea(1);
}

// FUNCTION: 0x51c1c0
int CDx7Api::SelectImage(const char* pcFile)
{
    return m_pImageMgr->Select(pcFile);
}
