#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\Dx7Api.cpp"
// D:\dv\aoa\src\DirectXCode\Dx7Api.cpp (partial).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAAssert.hpp"
#include "Point.hpp"
#include "Dx7Api.hpp"
#include "DxCam.hpp"
#include "DxErrorString.hpp"
#include "DxGamma.hpp"
#include "DxLight.hpp"
#include "DxMat.hpp"
#include "DxMesh.hpp"
#include "DxObj.hpp"
#include "DxSmokeEmitter.hpp"
#include "StrParser.hpp"
#include <dmusicc.h>
#include <float.h>
#include <math.h>
#include <stdio.h>

extern CLogFile g_cReportLog;            // 0x5e41c8

// SYNTHETIC: AOA_2_8_0 0x519760
// $E
// GLOBAL: AOA_2_8_0 0x6077b0
CDx7Api* g_pcGfx;
// GLOBAL: AOA_2_8_0 0x6077b8
SDxSettings g_cDxSettings;

BOOL WINAPI EnumDriversCallback(GUID* pGuid, LPSTR pcDesc, LPSTR pcName, LPVOID pContext, HMONITOR hMonitor);

// FUNCTION: AOA_2_8_0 0x5197b0
// ?Load@CDxDll@@QAE_NXZ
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

// Finds out which DirectX is installed, after an example in the DirectX SDK.
// FUNCTION: AOA_2_8_0 0x519830
// ?DetectVersion@CDxDll@@QAE_NXZ
bool CDxDll::DetectVersion()
{
    IDirectDraw* piDD;
    IDirectDrawSurface* piSurface;
    IDirectDrawSurface4* piSurface4;
    IDirectMusic* piMusic;
    IDirectDrawSurface3* piSurface3;
    IDirectDraw7* piDD7;
    DDSURFACEDESC sDesc;

    m_iVersionMinor = 0;
    m_iVersionMajor = 0;
    if (!Load())
        return false;
    if (m_pfnCreateEx)
    {
        if (FAILED(m_pfnCreateEx(NULL, (LPVOID*)&piDD7, IID_IDirectDraw7, NULL)))
            return false;
        m_iVersionMajor = 7;
        m_iVersionMinor = 0;
        piDD7->Release();
        return true;
    }
    piDD = NULL;
    piSurface = NULL;
    piSurface3 = NULL;
    piSurface4 = NULL;
    if (FAILED(m_pfnCreate(NULL, &piDD, NULL)))
    {
        g_cLog.Printf("Error (DirectX) Unable to create DDraw for query version.");
        return false;
    }
    memset(&sDesc, 0, sizeof(sDesc));
    sDesc.dwSize = sizeof(sDesc);
    sDesc.dwFlags = DDSD_CAPS;
    sDesc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
    if (FAILED(piDD->SetCooperativeLevel(NULL, DDSCL_NORMAL)))
    {
        piDD->Release();
        return false;
    }
    if (FAILED(piDD->CreateSurface(&sDesc, &piSurface, NULL)))
    {
        piDD->Release();
        return false;
    }
    if (FAILED(piSurface->QueryInterface(IID_IDirectDrawSurface3, (LPVOID*)&piSurface3)))
    {
        piDD->Release();
        return false;
    }
    m_iVersionMajor = 5;
    piSurface3->Release();
    if (FAILED(piSurface->QueryInterface(IID_IDirectDrawSurface4, (LPVOID*)&piSurface4)))
    {
        piDD->Release();
        return false;
    }
    m_iVersionMajor = 6;
    piSurface4->Release();
    piSurface->Release();
    piDD->Release();
    piMusic = NULL;
    CoInitialize(NULL);
    if (FAILED(CoCreateInstance(CLSID_DirectMusic, NULL, CLSCTX_INPROC_SERVER, IID_IDirectMusic, (LPVOID*)&piMusic)))
        return false;
    m_iVersionMajor = 6;
    m_iVersionMinor = 1;
    piMusic->Release();
    CoUninitialize();
    return true;
}

// FUNCTION: AOA_2_8_0 0x519a40
// ?EnumDevicesCallback@@YGJPAD0PAU_D3DDeviceDesc7@@PAX@Z
HRESULT CALLBACK EnumDevicesCallback(LPSTR pcDesc, LPSTR pcName, LPD3DDEVICEDESC7 psDesc, LPVOID pContext)
{
    CStr cText(0x800u, true);
    CDx3DDeviceList* pList = (CDx3DDeviceList*)pContext;
    int iHardware = (psDesc->dwDevCaps & D3DDEVCAPS_HWRASTERIZATION) != 0;
    g_cLog.Printf("Device[%d] Hardware[%d] Desc[%s] Name[%s]", pList->m_uCount, iHardware, pcDesc, pcName);
    pList->m_asDevices[pList->m_uCount] = *psDesc;
    if (iHardware)
        pList->m_iCurrent = pList->m_uCount;
    pList->m_uCount++;
    return D3DENUMRET_OK;
}

// FUNCTION: AOA_2_8_0 0x51a070
// ??1CDxDriverList@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x519b20
// ??0CDx7Api@@QAE@XZ
CDx7Api::CDx7Api()
{
    m_piDD = NULL;
    m_hWnd = NULL;
    memset(&m_cModes, 0, sizeof(m_cModes));
    memset(&m_cDrivers, 0, sizeof(m_cDrivers));
    memset(&m_c3DDevices, 0, sizeof(m_c3DDevices));
    m_cView.m_dwTime = 0;
    m_cView.m_dwElapsed = 0;
    m_pLog = new CLogFile;
    m_pLog->SetFlags(LOG_OVERWRITE | LOG_NOTIME);
    m_pLog->RotateLogs("DxGfx", "Logs", 3);
    m_b3DCaps = false;
    m_rcClip.Set(0, 0, 0, 0);
    m_bActive = false;
    m_bFpuSet = true;
    CDx3DSurface* pc3DSurface = &m_c3DSurface;
    SetPoint(m_ptCenter, 0, 0);
    m_bCenter = false;
    m_cModes.SetMax(1600, 1200);
    pc3DSurface->SetFov(1.5707964f);
    pc3DSurface->SetClip(10.0f, 70000.0f);
    m_iMode = 0;
    m_iDriver = 0xffffff;
    m_iModeSel = 0;
    m_pDll = new CDxDll;
    WORD wControl;
    __asm fstcw wControl
    m_wOldFpuControl = wControl;
#define m_pcImageMgr m_pImageMgr
    m_pcImageMgr = new CDxImageMgr;
#line 444
    AOA_ASSERT(m_pcImageMgr);
    m_pcMeshMgr = new CDxMeshMgr;
#line 447
    AOA_ASSERT(m_pcMeshMgr);
    m_pcLightMgr = new CDxLightMgr;
#line 450
    AOA_ASSERT(m_pcLightMgr);
    m_pcMatMgr = new CDxMatMgr;
#line 453
    AOA_ASSERT(m_pcMatMgr);
    m_pcCamMgr = new CDxCamMgr;
#line 456
    AOA_ASSERT(m_pcCamMgr);
    m_pcObjMgr = new CDxObjMgr;
#line 459
    AOA_ASSERT(m_pcObjMgr);
#undef m_pcImageMgr
    m_pTextMgr = new CDxTextMgr;
    m_pcSfxMgr = new CGfxSfxMgr;
    m_pcGamma = new CDxGamma;
    m_pcObjMgr->SetSurface(&m_c3DSurface);
    m_pcObjMgr->m_pcCamMgr = m_pcCamMgr;
    m_pcObjMgr->m_pcLightMgr = m_pcLightMgr;
    m_pcObjMgr->m_pcMatMgr = m_pcMatMgr;
    m_pcObjMgr->m_pcImageMgr = m_pImageMgr;
    m_pcObjMgr->m_pcMeshMgr = m_pcMeshMgr;
}

// SYNTHETIC: AOA_2_8_0 0x51a050
// ??_GCDx7Api@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x51a0e0
// ??1CDx7Api@@UAE@XZ
CDx7Api::~CDx7Api()
{
    CDx7Api::Shutdown();
    m_pLog->Close();
    m_pcObjMgr->RemoveAll();
    if (m_pcGamma)
    {
        delete m_pcGamma;
        m_pcGamma = NULL;
    }
    if (m_pcSfxMgr)
    {
        delete m_pcSfxMgr;
        m_pcSfxMgr = NULL;
    }
    if (m_pcObjMgr)
    {
        delete m_pcObjMgr;
        m_pcObjMgr = NULL;
    }
    if (m_pcMeshMgr)
    {
        delete m_pcMeshMgr;
        m_pcMeshMgr = NULL;
    }
    if (m_pImageMgr)
    {
        delete m_pImageMgr;
        m_pImageMgr = NULL;
    }
    if (m_pcCamMgr)
    {
        delete m_pcCamMgr;
        m_pcCamMgr = NULL;
    }
    if (m_pcMatMgr)
    {
        delete m_pcMatMgr;
        m_pcMatMgr = NULL;
    }
    if (m_pcLightMgr)
    {
        delete m_pcLightMgr;
        m_pcLightMgr = NULL;
    }
    if (m_pTextMgr)
    {
        delete m_pTextMgr;
        m_pTextMgr = NULL;
    }
    if (m_pLog)
    {
        delete m_pLog;
        m_pLog = NULL;
    }
    if (m_pDll)
    {
        delete m_pDll;
        m_pDll = NULL;
    }
    WORD wControl = m_wOldFpuControl;
    __asm fldcw wControl
}

// FUNCTION: AOA_2_8_0 0x51a370
// ?Shutdown@CDx7Api@@UAEXXZ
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

// FUNCTION: AOA_2_8_0 0x51a3e0
// ?DestroySurfaces@CDx7Api@@UAEXXZ
void CDx7Api::DestroySurfaces()
{
    m_c3DSurface.Destroy();
}

// FUNCTION: AOA_2_8_0 0x51a3f0
// ?ResetSurfaces@CDx7Api@@UAEXXZ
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

// Single precision, round to nearest, all exceptions masked: what Direct3D sets
// up anyway unless told DDSCL_FPUPRESERVE. After an example in the DirectX 7
// documentation.
static inline void SetFpuControl()
{
    WORD wSave, wTemp;
    __asm fstcw wSave
    wTemp = wSave;
    if ((wSave & 0x0300) || (wSave & 0x3f) != 0x3f || (wSave & 0x0c00))
    {
        __asm
        {
            mov ax, wTemp
            and ax, not 0300h
            or  ax, 3fh
            and ax, not 0c00h
            mov wTemp, ax
            fldcw wTemp
        }
    }
}

bool CDx7Api::CheckDll()
{
    if (!m_pDll->m_bLoaded)
    {
        m_pDll->Load();
        if (!m_pDll->m_hDDraw)
        {
            ::MessageBox(NULL, "Unable to load DirectX DLL [ddraw.dll]", "Fatal Error", MB_OK);
            return false;
        }
        if (!m_pDll->m_bLoaded)
        {
            ::MessageBox(NULL, "Unable to locate valid Entry Points in [ddraw.dll]", "Fatal Error", MB_OK);
            return false;
        }
    }
    return true;
}

void CDx7Api::EnumDrivers()
{
    if (!CheckDll())
        return;
    m_cDrivers.m_uCount = 0;
    m_pDll->m_pfnEnumerateEx(EnumDriversCallback, &m_cDrivers, DDENUM_ATTACHEDSECONDARYDEVICES | DDENUM_NONDISPLAYDEVICES);
    for (unsigned int i = 0; i < m_cDrivers.m_uCount; i++)
        m_pLog->Printf("Direct Draw Enumeration [%d]: Driver = %s, Desciption = %s",
                       i, m_cDrivers.m_acNames[i].Str(), m_cDrivers.m_acDescs[i].Str());
}

// FUNCTION: AOA_2_8_0 0x51a440
// ?Setup@CDx7Api@@QAE_NPAH0@Z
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

// FUNCTION: AOA_2_8_0 0x51a640
// ?FillDeviceCombo@CDx7Api@@QAEXPAUHWND__@@H@Z
void CDx7Api::FillDeviceCombo(HWND hListHwnd, int iSel)
{
    if (m_cDrivers.m_uCount == 0)
    {
        EnumDrivers();
        if (m_cDrivers.m_uCount == 0)
            return;
    }
#line 664
    AOA_ASSERT(hListHwnd);
    ::SendMessage(hListHwnd, CB_RESETCONTENT, 0, 0);
    for (unsigned int i = 0; i < m_cDrivers.m_uCount; i++)
    {
        ::SendMessage(hListHwnd, CB_ADDSTRING, 0, (LPARAM)m_cDrivers.m_acDescs[i].Str());
        ::SendMessage(hListHwnd, CB_SETITEMDATA, i, i);
    }
    if ((unsigned int)iSel >= m_cDrivers.m_uCount)
        ::SendMessage(hListHwnd, CB_SETCURSEL, 0, 0);
    else
        ::SendMessage(hListHwnd, CB_SETCURSEL, iSel, 0);
}

// FUNCTION: AOA_2_8_0 0x51a7e0
// ?EnumModes@CDx7Api@@QAEXXZ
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

// FUNCTION: AOA_2_8_0 0x51a830
// ?FillModeCombo@CDx7Api@@QAEXPAUHWND__@@PAVCStr@@@Z
void CDx7Api::FillModeCombo(HWND hListHwnd, CStr* pcSel)
{
    if (m_cModes.m_uCount == 0)
    {
        EnumModes();
        if (m_cModes.m_uCount == 0)
            return;
    }
#line 710
    AOA_ASSERT(hListHwnd);
    CStr cText;
    ::SendMessage(hListHwnd, CB_RESETCONTENT, 0, 0);
    for (unsigned int i = 0; i < m_cModes.m_uCount; i++)
    {
        DDSURFACEDESC2& rsMode = m_cModes.m_aModes[i];
        if (rsMode.dwRefreshRate)
            cText.Format("%dx%dx%d [%dHz]", rsMode.dwWidth, rsMode.dwHeight,
                rsMode.ddpfPixelFormat.dwRGBBitCount, rsMode.dwRefreshRate);
        else
            cText.Format("%dx%dx%d", rsMode.dwWidth, rsMode.dwHeight, rsMode.ddpfPixelFormat.dwRGBBitCount);
        ::SendMessage(hListHwnd, CB_ADDSTRING, 0, (LPARAM)cText.Str());
        ::SendMessage(hListHwnd, CB_SETITEMDATA, i, i);
    }
    m_iModeSel = ::SendMessage(hListHwnd, CB_SELECTSTRING, 0, (LPARAM)pcSel->Str());
    if (m_iModeSel == CB_ERR)
        m_iModeSel = ::SendMessage(hListHwnd, CB_SELECTSTRING, 0, (LPARAM)"640x480");
}

// FUNCTION: AOA_2_8_0 0x51a9f0
// ?InitDevice@CDx7Api@@QAE_NPAUHWND__@@HH@Z
bool CDx7Api::InitDevice(HWND hWnd, int iDevice, int iCoopLevel)
{
    g_cLog.Printf("(LoginTrace) Init DirectX device..Begin.");
    if (m_bActive && m_iMode == iCoopLevel && m_iDriver == iDevice)
        return false;
    m_hWnd = hWnd;
    if (m_cDrivers.m_uCount < 1)
        EnumDrivers();
    if ((unsigned int)iDevice >= m_cDrivers.m_uCount)
        iDevice = 0;
    if (!::IsWindow(m_hWnd))
    {
        g_cReportLog.Printf("(Error) Direct Draw Initializtion failed [Invalid window handle].");
        return false;
    }
    g_cLog.Printf("STATUS: Initializing Direct Draw [Driver = %d, %s, %s] GUID %.8x-%.4x-%.4x-%.2x%.2x%.2x%.2x%.2x%.2x%.2x%.2x",
        iDevice + 1, m_cDrivers.m_acNames[iDevice].Str(), m_cDrivers.m_acDescs[iDevice].Str(), m_cDrivers.m_aGuids[iDevice].Data1, m_cDrivers.m_aGuids[iDevice].Data2, m_cDrivers.m_aGuids[iDevice].Data3,
        m_cDrivers.m_aGuids[iDevice].Data4[0], m_cDrivers.m_aGuids[iDevice].Data4[1], m_cDrivers.m_aGuids[iDevice].Data4[2], m_cDrivers.m_aGuids[iDevice].Data4[3],
        m_cDrivers.m_aGuids[iDevice].Data4[4], m_cDrivers.m_aGuids[iDevice].Data4[5], m_cDrivers.m_aGuids[iDevice].Data4[6], m_cDrivers.m_aGuids[iDevice].Data4[7]);
    if (!m_cDrivers.m_acNames[iDevice].CompareWild("display", false))
    {
        CStr cPath(0x200u, CStr::CLEAR_BUFFER);
        ::GetSystemDirectory(cPath.GetBuffer(), cPath.GetSize());
        cPath.UpdateLength();
        cPath += '\\';
        cPath += m_cDrivers.m_acNames[iDevice];
        g_cLog.Printf("Status (InitDevice) searching for driver dll: (%s)", cPath.Str());
        WIN32_FIND_DATA sFind;
        memset(&sFind, 0, sizeof(sFind));
        HANDLE hFind = ::FindFirstFile(cPath.Str(), &sFind);
        if (hFind != INVALID_HANDLE_VALUE)
        {
            SYSTEMTIME sTime;
            ::FileTimeToSystemTime(&sFind.ftCreationTime, &sTime);
            g_cLog.Printf("Status (InitDevice) found driver dll: date(%2d.%2d.%2d)",
                sTime.wMonth, sTime.wDay, sTime.wYear);
            ::FindClose(hFind);
        }
    }
    if (m_piDD == NULL || m_iDriver != iDevice)
    {
        g_cLog.Printf("(LoginTrace) DirectDrawCreate device(%d)..Begin.", iDevice);
        if (m_piDD)
        {
            m_piDD->Release();
            m_piDD = NULL;
        }
        m_iMode = 0;
#define m_pcDLL m_pDll
#define pfDirectDrawCreateEx m_pfnCreateEx
#line 819
        AOA_ASSERT(m_pcDLL->pfDirectDrawCreateEx);
#undef m_pcDLL
#undef pfDirectDrawCreateEx
        if (iDevice == 0)
            memset(&m_cDrivers.m_aGuids[0], 0, sizeof(GUID));
        HRESULT hr;
        if (iCoopLevel == 1 && iDevice == 0)
            hr = m_pDll->m_pfnCreateEx(NULL, (LPVOID*)&m_piDD, IID_IDirectDraw7, NULL);
        else
            hr = m_pDll->m_pfnCreateEx(&m_cDrivers.m_aGuids[iDevice], (LPVOID*)&m_piDD, IID_IDirectDraw7, NULL);
        if (FAILED(hr))
        {
            g_cLog.Printf("Fatal Error (DirectX) Unable to create IDirectDraw7 HRESULT(%s).", DxErrorString(hr));
            return false;
        }
        g_cLog.Printf("(LoginTrace) DirectDraw interface retrieved... HRESULT(%s)", DxErrorString(hr));
        m_iDriver = iDevice;
    }
    if (m_iMode != iCoopLevel)
    {
        DWORD dwFlags = iCoopLevel == 2 ? DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT : DDSCL_NORMAL;
        if (m_bFpuSet)
        {
            SetFpuControl();
            dwFlags |= DDSCL_FPUSETUP;
            m_pLog->Printf("Using FPU Single Precision for Optimal Performance.");
        }
        HRESULT hr = m_piDD->SetCooperativeLevel(m_hWnd, dwFlags);
        g_cLog.Printf("(LoginTrace) SetCooperativeLevel(%d : %d)..Result(%s)", dwFlags, iCoopLevel, DxErrorString(hr));
        if (hr != DD_OK)
        {
            ::MessageBox(m_hWnd, "Unable to set Exclusive gfx device mode.\nPlease contact support@aceofangels.com.",
                "Gfx Device Fatal Error", MB_OK);
#line 864
            DxReportError(hr, "(Error) SetCooperativeLevel", __FILE__, __LINE__); AOA_ASSERT(false);
        }
        if (m_bFpuSet)
            SetFpuControl();
        m_iMode = iCoopLevel;
    }
    m_c3DSurface.Destroy();

    DDDEVICEIDENTIFIER2 sId;
    memset(&sId, 0, sizeof(sId));
    m_piDD->GetDeviceIdentifier(&sId, 0);
    m_cDrivers.m_acNames[iDevice].Set(sId.szDriver);
    m_cDrivers.m_acDescs[iDevice].Set(sId.szDescription);
    CStr cText;
    g_cLog.Printf(DxDriverString(&cText, &sId));
    CStr cWord(0x20u, true);
    CStrParser cParser;
    cParser.SetSeparators(" ");
    cParser.SetText(m_cDrivers.m_acDescs[iDevice].Str());
    g_cDxSettings.m_dwUnk08 = 0;
    m_cModes.m_sMax.cx = 1024;
    m_cModes.m_sMax.cy = 768;
    g_cDxSettings.m_bOption4 = 1;

    IDirect3D7* piD3D = NULL;
    HRESULT hr = m_piDD->QueryInterface(IID_IDirect3D7, (LPVOID*)&piD3D);
    if (hr != DD_OK)
    {
#line 901
        DxReportError(hr, "(Error) D3D QueryInterface", __FILE__, __LINE__); AOA_ASSERT(false);
    }
    g_cLog.Printf("(LoginTrace) QueryInterface D3D..Result(%s)", DxErrorString(DD_OK));
    m_c3DDevices.m_iCurrent = 0;
    m_c3DDevices.m_uCount = 0;
    if (FAILED(piD3D->EnumDevices(EnumDevicesCallback, &m_c3DDevices)))
        g_cLog.Printf("Failed to enum devices.");
    piD3D->Release();
    piD3D = NULL;
#define m_sDeviceEnum m_c3DDevices
#define uCount m_uCount
#line 913
    AOA_ASSERT(m_sDeviceEnum.uCount > 0);
#undef m_sDeviceEnum
#undef uCount
    D3DDEVICEDESC7* psDevice = &m_c3DDevices.m_asDevices[m_c3DDevices.m_iCurrent];
    m_cModes.m_dwFlags = psDevice->dwDeviceRenderBitDepth;
    m_cModes.m_dwZDepths = psDevice->dwDeviceZBufferBitDepth;
    memset(&m_sHalCaps, 0, sizeof(m_sHalCaps));
    m_sHalCaps.dwSize = sizeof(m_sHalCaps);
    memset(&m_sHelCaps, 0, sizeof(m_sHelCaps));
    m_sHelCaps.dwSize = sizeof(m_sHelCaps);
    hr = m_piDD->GetCaps(&m_sHalCaps, &m_sHelCaps);
    DxReportError(hr, "DxERROR", NULL, -1);
    if (m_sHalCaps.dwCaps && (m_sHelCaps.dwCaps & DDCAPS_3D))
        m_b3DCaps = true;
    ReadMemory();
    m_cModes.m_uCount = 0;
    EnumModes();
    m_cPrimary.Free();
    g_cLog.Printf("CDx7Api::Initialize() Comepleted.");
    g_cLog.Printf("(LoginTrace) Init DirectX device..End.");
    return true;
}

// FUNCTION: AOA_2_8_0 0x51b400
// ?SetDisplayMode@CDx7Api@@QAEXPAU_DDSURFACEDESC2@@@Z
void CDx7Api::SetDisplayMode(DDSURFACEDESC2* psDDSD)
{
    g_cLog.Printf("(LoginTrace) SetDisplayMode()..Begin");
    m_pLog->Printf("SetDisplayMode() Entering.");
#line 963
    AOA_ASSERT(m_piDD);
    if (psDDSD)
        g_cReportLog.Printf("Setting Mode (%dx%dx%d) on (%s)", psDDSD->dwWidth, psDDSD->dwHeight,
            psDDSD->ddpfPixelFormat.dwRGBBitCount, m_cDrivers.m_acDescs[m_iDriver].Str());
    if (m_bActive)
    {
        m_cPrimary.Free();
        m_piDD->RestoreDisplayMode();
    }
    int iSurfaces = 1;
    switch (m_iMode)
    {
    case 2:
        iSurfaces = 2;
#line 980
        AOA_ASSERT(psDDSD);
        m_piDD->SetDisplayMode(psDDSD->dwWidth, psDDSD->dwHeight, psDDSD->ddpfPixelFormat.dwRGBBitCount,
            psDDSD->dwRefreshRate, 0);
        break;
    }
    g_cLog.Printf("(LoginTrace) Creating primary surface count(%d)", iSurfaces);
    CDxSurface* pcPrimary = &m_cPrimary;
    m_cPrimary.Free();
    pcPrimary->SetPrimary();
    pcPrimary->Allocate(iSurfaces, false, false);
    pcPrimary->SetCurrent(iSurfaces - 1);
    m_uWidth = m_cPrimary.GetSurfWidth();
    m_uHeight = m_cPrimary.GetSurfHeight();
    m_dwPitch = pcPrimary->m_cSurfaceList[0].sDDSD.lPitch;
    m_uBitCount = m_cPrimary.GetPixelBits();
    m_uBytesPerPixel = m_cPrimary.GetPixelBytes();
    m_rcClip.SetPos(0, 0);
    m_rcClip.SetSize(GetWidth(), GetHeight());
    SetPoint(m_ptCenter, m_rcClip.right >> 1, m_rcClip.bottom >> 1);
    m_bCenter = true;
    m_bActive = true;
    DxLog(this, "Gfx Mode Setup completed");
    if (m_iMode == 2)
    {
        g_cLog.Printf("(LoginTrace) IntiD3D for exclusive mode");
        m_c3DSurface.Create(m_rcClip, pcPrimary);
    }
    else if (m_iMode == 1)
    {
        g_cLog.Printf("(LoginTrace) IntiD3D for normal mode");
        SRect rc = m_rcClip;
        if (rc.GetWidth() > 1024)
            rc.SetWidth(1024);
        if (rc.GetHeight() > 768)
            rc.SetHeight(768);
        m_uWidth = rc.GetWidth();
        m_uHeight = rc.GetHeight();
        m_dwPitch = m_uWidth * m_uBytesPerPixel;
        m_rcClip = rc;
        pcPrimary->SetArea((RECT*)&rc);
        m_c3DSurface.Create(rc, NULL);
        IDirectDrawClipper* piClipper;
        m_piDD->CreateClipper(0, &piClipper, NULL);
        piClipper->SetHWnd(0, m_hWnd);
        m_cPrimary.m_cSurfaceList[0].piDxSurface->SetClipper(piClipper);
        piClipper->Release();
    }
    else
    {
        g_cLog.Printf("(LoginTrace) SetDisplayMode()..End");
        return;
    }
    Init();
    g_cLog.Printf("(LoginTrace) SetDisplayMode()..End");
}

// FUNCTION: AOA_2_8_0 0x51b790
// ?SetMode@CDx7Api@@QAEXH@Z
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

// FUNCTION: AOA_2_8_0 0x51b810
// ?ReadMemory@CDx7Api@@QAEXXZ
void CDx7Api::ReadMemory()
{
    DDSCAPS2 sCaps;
    HRESULT hr;
#line 1132
    AOA_ASSERT(m_piDD);
    memset(&m_sTexMemory, 0, sizeof(m_sTexMemory));
    memset(&m_sVideoMemory, 0, sizeof(m_sVideoMemory));
    memset(&m_sZMemory, 0, sizeof(m_sZMemory));
    memset(&m_sAlphaMemory, 0, sizeof(m_sAlphaMemory));

    memset(&sCaps, 0, sizeof(sCaps));
    sCaps.dwCaps = DDSCAPS_TEXTURE;
    hr = m_piDD->GetAvailableVidMem(&sCaps, &m_sTexMemory.m_dwTotal, &m_sTexMemory.m_dwFree);
    if (hr != DD_OK)
#line 1145
        DxReportError(hr, "(Warning) GetAvailableVidMem", __FILE__, __LINE__);
    memset(&sCaps, 0, sizeof(sCaps));
    sCaps.dwCaps = DDSCAPS_ZBUFFER;
    hr = m_piDD->GetAvailableVidMem(&sCaps, &m_sZMemory.m_dwTotal, &m_sZMemory.m_dwFree);
    if (hr != DD_OK)
#line 1150
        DxReportError(hr, "(Warning) GetAvailableVidMem", __FILE__, __LINE__);
    memset(&sCaps, 0, sizeof(sCaps));
    sCaps.dwCaps = DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;
    hr = m_piDD->GetAvailableVidMem(&sCaps, &m_sVideoMemory.m_dwTotal, &m_sVideoMemory.m_dwFree);
    if (hr != DD_OK)
#line 1155
        DxReportError(hr, "(Warning) GetAvailableVidMem", __FILE__, __LINE__);
    memset(&sCaps, 0, sizeof(sCaps));
    sCaps.dwCaps = DDSCAPS_ALPHA;
    hr = m_piDD->GetAvailableVidMem(&sCaps, &m_sAlphaMemory.m_dwTotal, &m_sAlphaMemory.m_dwFree);
    if (hr != DD_OK)
#line 1160
        DxReportError(hr, "(Warning) GetAvailableVidMem", __FILE__, __LINE__);

    m_pLog->Printf("Video Memory = %d Total, %d Free", m_sVideoMemory.m_dwTotal, m_sVideoMemory.m_dwFree);
    m_pLog->Printf("ALpha Memory = %d Total, %d Free", m_sAlphaMemory.m_dwTotal, m_sAlphaMemory.m_dwFree);
    m_pLog->Printf("Texture Memory = %d Total, %d Free", m_sTexMemory.m_dwTotal, m_sTexMemory.m_dwFree);
    m_pLog->Printf("ZBuffer Memory = %d Total, %d Free", m_sZMemory.m_dwTotal, m_sZMemory.m_dwFree);
}

// FUNCTION: AOA_2_8_0 0x51ba30
// ?PageFlip@CDx7Api@@QAEH_N@Z
int CDx7Api::PageFlip(bool bWait)
{
    if (m_iMode == 2)
        return m_cPrimary.Flip(bWait);
    m_c3DSurface.Present(&m_cPrimary, 0, 0);
    return 0;
}

// FUNCTION: AOA_2_8_0 0x51ba70
// ?DxLog@@YAXPAVCDx7Api@@PBDZZ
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

// FUNCTION: AOA_2_8_0 0x51bac0
// ?EnumDriversCallback@@YGHPAU_GUID@@PAD1PAXPAUHMONITOR__@@@Z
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

// FUNCTION: AOA_2_8_0 0x51bb50
// ?EnumModesCallback@@YGJPAU_DDSURFACEDESC2@@PAX@Z
HRESULT WINAPI EnumModesCallback(LPDDSURFACEDESC2 pDesc, LPVOID pContext)
{
    CDxModeList* pList = (CDxModeList*)pContext;
    if ((pList->m_dwFlags & 0x400) &&
        pDesc->ddpfPixelFormat.dwRGBBitCount == 16 &&
        pDesc->dwWidth <= (DWORD)pList->m_sMax.cx &&
        pDesc->dwHeight <= (DWORD)pList->m_sMax.cy &&
        pDesc->dwWidth >= 640 && pDesc->dwHeight >= 480 &&
        (pDesc->dwRefreshRate == 0 || pDesc->dwRefreshRate >= 70))
    {
        pList->m_aModes[pList->m_uCount] = *pDesc;
        pList->m_uCount++;
    }
    return DDENUMRET_OK;
}

static inline unsigned int CountBits(DWORD dwMask)
{
    unsigned int uBits = 0;
    for (unsigned int i = 0; i < 32; i++)
        if (dwMask & (1 << i))
            uBits++;
    return uBits;
}

// Tries out what the drivers do not tell about their textures.
// the display's bits per pixel (placeholder name)
static inline unsigned int GetDisplayBits(const CDx7Api* pcApi)
{
    return pcApi->m_uBitCount;
}

// FUNCTION: AOA_2_8_0 0x51bbd0
// ?TestCaps@CDx7Api@@QAEXPAUIDirect3DDevice7@@@Z
void CDx7Api::TestCaps(IDirect3DDevice7* piDevice)
{
    HRESULT hr;
    CDxSurface cSurface;
    cSurface.SetName("GfxCapsTestSurface");
    cSurface.SetFormat(256, 256, m_uBitCount, false);
    bool bVideo = cSurface.Allocate(1, false, true);
    if (bVideo)
    {
        g_cLog.Printf("(Status) Texture Caps test surface created.");
        if (cSurface.IsVideoMemory(-1))
        {
            hr = DD_OK;
            if (!cSurface.Reset(true, &hr))
            {
                g_cLog.Printf("(Status) Texture Caps test surface restore failed.");
                if (hr == E_NOTIMPL)
                {
                    g_cLog.Printf("(Status) Forcing video memory textures to use 3DDevice caps.");
                    g_cDxSettings.m_bFlag2 = 1;
                    cSurface.Free();
                    cSurface.SetFormat(256, 256, GetDisplayBits(this), false);
                    cSurface.Allocate(1, false, true);
                }
            }
            g_cLog.Printf("(Status) Testing for video memory texture FillRect caps.");
            hr = cSurface.Fill((RECT*)&cSurface.m_rcArea, 0);
            if (hr != DD_OK)
            {
                g_cLog.Printf("(Caps) Video memory texture FillRect NOT supported.");
                g_cDxSettings.m_bFlag3 = 0;
            }
            cSurface.SetAlphaFormat(128, 128, 8, true);
            bool bCreated = cSurface.Allocate(1, false, false);
            if (bCreated)
            {
                DDBLTFX sFx;
                memset(&sFx, 0, sizeof(sFx));
                sFx.dwSize = sizeof(sFx);
                sFx.dwFillColor = 0;
                SRect rc;
                rc.SetAll(0, 0, 64, 64);
                hr = cSurface.GetSurface(-1).piDxSurface->Blt((RECT*)&rc, NULL, NULL, DDBLT_COLORFILL, &sFx);
                g_cDxSettings.m_bFlag8 = hr == DD_OK;
                if (g_cDxSettings.m_bFlag8)
                    g_cLog.Printf("(Caps) FillColor on render texture is supported.");
                else
                    g_cLog.Printf("(Caps) FillColor on render texture is NOT supported will attemp Clear() mechanism.");
            }
            else
                g_cLog.Printf("(Caps) Unable to create test texture render target.");
        }
    }
    else
        g_cLog.Printf("(Status) Failed to create texture Caps test surface.");

    g_cDxSettings.m_uMaxAlphaBits = CountBits(cSurface.SetAlphaFormat(256, 256, 8, false)->dwRGBAlphaBitMask);
    g_cLog.Printf("(Caps) Best texture alpha bit depth(%d)", g_cDxSettings.m_uMaxAlphaBits);

    D3DDEVICEDESC7* psDevice = m_c3DDevices.GetCurrent();
    g_cDxSettings.m_sMaxTexSize.lx = psDevice->dwMaxTextureWidth ? psDevice->dwMaxTextureWidth : 256;
    g_cDxSettings.m_sMaxTexSize.ly = psDevice->dwMaxTextureHeight ? psDevice->dwMaxTextureHeight : 256;
    if ((DWORD)g_cDxSettings.m_sMaxTexSize.lx > 512)
        g_cDxSettings.m_sMaxTexSize.lx = 512;
    if ((DWORD)g_cDxSettings.m_sMaxTexSize.ly > 512)
        g_cDxSettings.m_sMaxTexSize.ly = 512;
    if (psDevice->dwTextureOpCaps & D3DTEXOPCAPS_BUMPENVMAP)
    {
        g_cReportLog.Printf("(Caps) BUMPENVMAP is supported.");
        if (psDevice->wMaxTextureBlendStages >= 3 && psDevice->wMaxSimultaneousTextures >= 3)
        {
            g_cReportLog.Printf("(Caps) EMBM is supported.");
            DDDEVICEIDENTIFIER2 sId;
            m_piDD->GetDeviceIdentifier(&sId, 0);
            g_cDxSettings.m_bFlag0 = 0;
        }
    }
    if (psDevice->dwDevCaps & D3DDEVCAPS_TEXTURENONLOCALVIDMEM)
        g_cDxSettings.m_bFlag4 = 1;
    if (psDevice->dwDevCaps & D3DDEVCAPS_TEXTURESYSTEMMEMORY)
        g_cDxSettings.m_bFlag5 = 1;
    if (psDevice->dwDevCaps & D3DDEVCAPS_TEXTUREVIDEOMEMORY)
        g_cDxSettings.m_bFlag6 = 1;
    g_cLog.Printf("(Caps) Texture modes supported AGP(%d) VidMem(%d) SysMem(%d)",
        g_cDxSettings.m_bFlag4, g_cDxSettings.m_bFlag6, g_cDxSettings.m_bFlag5);
    if (psDevice->dwDevCaps & D3DDEVCAPS_SEPARATETEXTUREMEMORIES)
        g_cReportLog.Printf("(Caps:WARNING) Must assign texture stage at surface creation!");
    if (psDevice->dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_SQUAREONLY)
        g_cReportLog.Printf("(Caps:WARNING) Only square textures allowed!");
    if (psDevice->dpcTriCaps.dwRasterCaps & D3DPRASTERCAPS_TRANSLUCENTSORTINDEPENDENT)
        g_cReportLog.Printf("(Caps) Translucent sort independent polygon rendering is supported.");
}

// FUNCTION: AOA_2_8_0 0x51c010
// ?Init@CDx7Api@@UAEXXZ
void CDx7Api::Init()
{
    IDirect3DDevice7* piDevice = m_c3DSurface.m_pDevice;
    TestCaps(piDevice);
    piDevice->SetRenderState(D3DRENDERSTATE_EXTENTS, FALSE);
    piDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE);
    piDevice->SetRenderState(D3DRENDERSTATE_CLIPPING, TRUE);
    CDx3DSurface* pc3DSurface = &m_c3DSurface;
    m_pImageMgr->Select("hud.aoa");
    m_pImageMgr->Select("textures.aoa");
    m_pTextMgr->SetTargets((SDxTextTarget*)pc3DSurface, m_pImageMgr);
    m_pImageMgr->SetTextSurface(m_pTextMgr->GetFontSurface(2));
    m_pcLightMgr->ApplyAll();
    m_pcSfxMgr->LoadArchive("fx.aoa");
    CDxMat* pcMat = m_pcMatMgr->Add(CStr("ViewportBkgdMat"));
    pcMat->SetBlack();
#line 1478
    AOA_ASSERT(pcMat);
    m_bCenter = false;
}

// FUNCTION: AOA_2_8_0 0x51c180
// ?Clear@CDx7Api@@QAEXXZ
void CDx7Api::Clear()
{
    if (FAILED(m_c3DSurface.m_pDevice->Clear(1, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0)))
        m_cPrimary.FillArea(1);
}

// FUNCTION: AOA_2_8_0 0x51c1c0
// ?SelectImage@CDx7Api@@QAEXPBD@Z
void CDx7Api::SelectImage(const char* pcFile)
{
    m_pImageMgr->Select(pcFile);
}


// FUNCTION: AOA_2_8_0 0x51c1e0
// ?SetCamera@CDx7Api@@QAEXPAVCFrame@@K@Z
void CDx7Api::SetCamera(CFrame* pcFrame, DWORD dwTime)
{
    *m_cView.GetMatrix() = *(CMatrix*)pcFrame;
    m_cView.m_vPos = pcFrame->m_vPos;
    float fNear = m_c3DSurface.m_fNear;
    m_cView.m_fUnk98 = m_c3DSurface.GetViewDist();
    m_cView.m_fNearZ = fNear;
    float fMinCos = cosf(m_c3DSurface.m_fFov);
    m_cView.m_fMinCos = fMinCos;
    m_cView.SetCenter(m_uWidth / 2, m_uHeight / 2);
    m_cView.m_dwElapsed = m_cView.m_dwTime ? dwTime - m_cView.m_dwTime : 0;
    m_cView.m_dwTime = dwTime;
}
