// D:\dv\aoa\src\DirectXCode\Dx7Api.cpp: the Direct3D 7 wrapper.

// the headers below need these first
#include <windowsx.h>
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include <dmusicc.h>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "DxCam.hpp"
#include "DxErrorString.hpp"
#include "DxGamma.hpp"
#include "DxLight.hpp"
#include "DxMat.hpp"
#include "DxMesh.hpp"
#include "DxObj.hpp"
#include "DxSmokeEmitter.hpp"
#include "Point.hpp"
#include "StrParser.hpp"

// the largest and the smallest screen and the lowest refresh rate that the game
// takes
#define MAX_SCREEN_WIDTH 1024
#define MAX_SCREEN_HEIGHT 768
#define MIN_SCREEN_WIDTH 640u
#define MIN_SCREEN_HEIGHT 480u
#define MIN_REFRESH_RATE 70u
#define MAX_TEXTURE_SIZE 512
#define SAFE_TEXTURE_SIZE 256u  // where the driver names no largest size
#define DEVICE_TEXT_LEN 0x800u
#define LOG_TEXT_LEN 0x1000
#define KEPT_LOGS 3
#define MAX_MODE_SIZE 1600, 1200
#define SCENE_CLIP_RANGE 10.0f, 70000.0f
#define DRIVER_ANY 0xFFFFFF
#define FPU_ROUND_BITS 0x0C00u  // of the control word: 0 rounds to the nearest,
#define FPU_PRECISION_BITS 0x0300u  // 0 is single precision,
#define FPU_MASK_BITS 0x3Fu         // 1 for each exception that is masked
#define TEST_TEXTURE_SIZE 256, 256
#define TEST_TARGET_SIZE 128, 128
#define TEST_FILL_RECT 0, 0, 64, 64
#define BUMP_TEXTURE_STAGES 3u  // what bump mapping takes
#define DX_VERSION_5 5
#define DX_VERSION_6 6  // 6.1 with DirectMusic
#define DX_VERSION_7 7
#define PATH_TEXT_LEN 0x200u
#define SETTING_TEXT_LEN 0x20u

#include "GfxReportLog.hpp"
#line 59 "D:\\dv\\aoa\\src\\DirectXCode\\Dx7Api.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 59 "Z:\\src\\Dx7Api\\Dx7Api.cpp"
#endif

// SYNTHETIC: AOA_2_8_0 0x519760
// $E
// GLOBAL: AOA_2_8_0 0x6077B0
CDx7Api* g_pcGfx;
#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x551210
// ??0SDxSettings@@QAE@XZ
SDxSettings::SDxSettings() {
  memset(this, 0, sizeof(*this));
  SetDefaults();
}
// SYNTHETIC: AOA_2_9_2 0x551250
// $E
// SYNTHETIC: AOA_2_9_2 0x551260
// $E
#endif
// GLOBAL: AOA_2_8_0 0x6077B8
SDxSettings g_cDxSettings;
// GLOBAL: AOA_2_8_0 0x5DC8D0
int g_iUnusedWidestScreen = 1600;  // nothing reads these two; they look like
                                   // the widest and the narrowest screen
// GLOBAL: AOA_2_8_0 0x5DC8D4
int g_iUnusedNarrowestScreen = 640;

BOOL WINAPI EnumDriversCallback(GUID* pGuid, LPSTR pcDesc, LPSTR pcName,
                                LPVOID pContext, HMONITOR hMonitor);

// FUNCTION: AOA_2_8_0 0x5197B0
// ?Load@CDxDll@@QAE_NXZ
bool CDxDll::Load() {
  bool bLoaded = m_bLoaded;
  if (!bLoaded || !m_pfnCreate) {
    m_pfnEnumerateEx =
        (PFN_DDENUMERATEEX)GetProcAddress(m_hDDraw, "DirectDrawEnumerateExA");
    if (!m_pfnEnumerateEx) return false;
    m_pfnCreate = (PFN_DDCREATE)GetProcAddress(m_hDDraw, "DirectDrawCreate");
    if (!m_pfnCreate) return false;
    m_pfnInputCreate = GetProcAddress(m_hDInput, "DirectInputCreateA");
    if (!m_pfnInputCreate) return false;
    pfDirectDrawCreateEx =
        (PFN_DDCREATEEX)GetProcAddress(m_hDDraw, "DirectDrawCreateEx");
    bLoaded = true;
    m_bLoaded = bLoaded;
  }
  return bLoaded;
}

// Finds out which DirectX is installed, after an example in the DirectX SDK.
// FUNCTION: AOA_2_8_0 0x519830
// ?DetectVersion@CDxDll@@QAE_NXZ
bool CDxDll::DetectVersion() {
  IDirectDraw* piDD;
  IDirectDrawSurface* piSurface;
  IDirectDrawSurface4* piSurface4;
  IDirectMusic* piMusic;
  IDirectDrawSurface3* piSurface3;
  IDirectDraw7* piDD7;
  DDSURFACEDESC sDesc;

  m_iVersionMinor = 0;
  m_iVersionMajor = 0;
  if (!Load()) return false;
  // this function came with DirectX 7
  if (pfDirectDrawCreateEx) {
    if (FAILED(pfDirectDrawCreateEx(NULL, (LPVOID*)&piDD7, IID_IDirectDraw7,
                                    NULL)))
      return false;
    m_iVersionMajor = DX_VERSION_7;
    m_iVersionMinor = 0;
    piDD7->Release();
    return true;
  }
  // older ones show it by what a surface can do
  piDD = NULL;
  piSurface = NULL;
  piSurface3 = NULL;
  piSurface4 = NULL;
  if (FAILED(m_pfnCreate(NULL, &piDD, NULL))) {
    g_cLog.Printf("Error (DirectX) Unable to create DDraw for query version.");
    return false;
  }
  memset(&sDesc, 0, sizeof(sDesc));
  sDesc.dwSize = sizeof(sDesc);
  sDesc.dwFlags = DDSD_CAPS;
  sDesc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
  if (FAILED(piDD->SetCooperativeLevel(NULL, DDSCL_NORMAL))) {
    piDD->Release();
    return false;
  }
  if (FAILED(piDD->CreateSurface(&sDesc, &piSurface, NULL))) {
    piDD->Release();
    return false;
  }
  if (FAILED(piSurface->QueryInterface(IID_IDirectDrawSurface3,
                                       (LPVOID*)&piSurface3))) {
    piDD->Release();
    return false;
  }
  m_iVersionMajor = DX_VERSION_5;
  piSurface3->Release();
  if (FAILED(piSurface->QueryInterface(IID_IDirectDrawSurface4,
                                       (LPVOID*)&piSurface4))) {
    piDD->Release();
    return false;
  }
  m_iVersionMajor = DX_VERSION_6;
  piSurface4->Release();
  piSurface->Release();
  piDD->Release();
  // DirectMusic came with 6.1
  piMusic = NULL;
  CoInitialize(NULL);
  if (FAILED(CoCreateInstance(CLSID_DirectMusic, NULL, CLSCTX_INPROC_SERVER,
                              IID_IDirectMusic, (LPVOID*)&piMusic)))
    return false;
  m_iVersionMajor = DX_VERSION_6;
  m_iVersionMinor = 1;
  piMusic->Release();
  CoUninitialize();
  return true;
}

// FUNCTION: AOA_2_8_0 0x519A40
// ?EnumDevicesCallback@@YGJPAD0PAU_D3DDeviceDesc7@@PAX@Z
HRESULT CALLBACK EnumDevicesCallback(LPSTR pcDesc, LPSTR pcName,
                                     LPD3DDEVICEDESC7 psDesc, LPVOID pContext) {
  CStr cText(DEVICE_TEXT_LEN, true);
  CDx3DDeviceList* pList = (CDx3DDeviceList*)pContext;
  int iHardware = (psDesc->dwDevCaps & D3DDEVCAPS_HWRASTERIZATION) != 0u;
  g_cLog.Printf("Device[%d] Hardware[%d] Desc[%s] Name[%s]", pList->uCount,
                iHardware, pcDesc, pcName);
  pList->m_asDevices[pList->uCount] = *psDesc;
  if (iHardware) pList->m_iCurrent = pList->uCount;
  pList->uCount++;
  return D3DENUMRET_OK;
}

// FUNCTION: AOA_2_8_0 0x51A070
// ??1CDxDriverList@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x519B20
// ??0CDx7Api@@QAE@XZ
CDx7Api::CDx7Api() {
  m_piDD = NULL;
  m_hWnd = NULL;
#if AOA_VERSION >= AOA_2_9_2
  m_cQuadBlocks = new CDxFVFGroupMgr;
#endif
  memset(&m_cModes, 0, sizeof(m_cModes));
  memset(&m_cDrivers, 0, sizeof(m_cDrivers));
  memset(&m_sDeviceEnum, 0, sizeof(m_sDeviceEnum));
  m_cView.m_dwTime = 0u;
  m_cView.m_dwElapsed = 0u;
  m_pcLog = new CLogFile;
  m_pcLog->SetFlags(LOG_OVERWRITE | LOG_NOTIME);
  m_pcLog->RotateLogs("DxGfx", "Logs", KEPT_LOGS);
  m_b3DCaps = false;
  m_rcClip.Set(0, 0, 0, 0);
  m_bActive = false;
  m_bFpuSet = true;
  CDx3DSurface* pc3DSurface = &m_c3DSurface;
  SetPoint(m_ptCenter, 0, 0);
  m_bCenter = false;
  m_cModes.SetMax(MAX_MODE_SIZE);
  pc3DSurface->SetFov(HALF_PI);
  pc3DSurface->SetClip(SCENE_CLIP_RANGE);
  m_iCoopLevel = GFXMODE_NONE;
  m_iDriver = DRIVER_ANY;
  m_iModeSel = 0;
  m_pcDLL = new CDxDll;
  WORD wControl;
  // clang-format off: it would join the row with the next
    __asm fstcw wControl
      // clang-format on
      m_wOldFpuControl = wControl;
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
  m_pcTextMgr = new CDxTextMgr;
  m_pcSfxMgr = new CGfxSfxMgr;
  m_pcGamma = new CDxGamma;
  m_pcObjMgr->SetSurface(&m_c3DSurface);
  m_pcObjMgr->m_pcCamMgr = m_pcCamMgr;
  m_pcObjMgr->m_pcLightMgr = m_pcLightMgr;
  m_pcObjMgr->m_pcMatMgr = m_pcMatMgr;
  m_pcObjMgr->m_pcImageMgr = m_pcImageMgr;
  m_pcObjMgr->m_pcMeshMgr = m_pcMeshMgr;
}

// SYNTHETIC: AOA_2_8_0 0x51A050
// ??_GCDx7Api@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x51A0E0
// ??1CDx7Api@@UAE@XZ
CDx7Api::~CDx7Api() {
  CDx7Api::Shutdown();
  m_pcLog->Close();
  m_pcObjMgr->RemoveAll();
  SAFE_DELETE(m_pcGamma);
  SAFE_DELETE(m_pcSfxMgr);
  SAFE_DELETE(m_pcObjMgr);
  SAFE_DELETE(m_pcMeshMgr);
  SAFE_DELETE(m_pcImageMgr);
  SAFE_DELETE(m_pcCamMgr);
  SAFE_DELETE(m_pcMatMgr);
  SAFE_DELETE(m_pcLightMgr);
  SAFE_DELETE(m_pcTextMgr);
  SAFE_DELETE(m_pcLog);
  SAFE_DELETE(m_pcDLL);
  WORD wControl = m_wOldFpuControl;
  // clang-format off: it would join the row with the next
    __asm fldcw wControl
  // clang-format on
}

#if AOA_VERSION >= AOA_2_9_2
// Single precision, round to nearest, all exceptions masked: what Direct3D sets
// up anyway unless told DDSCL_FPUPRESERVE. After an example in the DirectX 7
// documentation.
// FUNCTION: AOA_2_9_2 0x551DB0
// ?SetFpuControl@CDx7Api@@QAE_NXZ
bool CDx7Api::SetFpuControl() {
  WORD wSave, wTemp;
  // clang-format off: it would join the row with the next
    __asm fstcw wSave
      // clang-format on
      wTemp = wSave;
  if ((wSave & FPU_PRECISION_BITS) ||
      (wSave & FPU_MASK_BITS) != FPU_MASK_BITS || (wSave & FPU_ROUND_BITS)) {
    __asm
    {
            mov ax, wTemp
            and ax, not FPU_PRECISION_BITS
            or  ax, FPU_MASK_BITS
            and ax, not FPU_ROUND_BITS
            mov wTemp, ax
            fldcw wTemp
    }
    return true;
  }
  return false;
}
#endif

// FUNCTION: AOA_2_8_0 0x51A370
// ?Shutdown@CDx7Api@@UAEXXZ
void CDx7Api::Shutdown() {
  if (m_piDD) {
    m_pcTextMgr->SetTargets(NULL, NULL);
    DestroySurfaces();
    m_cPrimary.Free();
    if (m_bActive && m_iCoopLevel == GFXMODE_EXCLUSIVE)
      m_piDD->RestoreDisplayMode();
    m_bActive = false;
    SAFE_RELEASE(m_piDD);
  }
  m_cModes.m_uCount = 0u;
}

// FUNCTION: AOA_2_8_0 0x51A3E0
// ?DestroySurfaces@CDx7Api@@UAEXXZ
void CDx7Api::DestroySurfaces() { m_c3DSurface.Destroy(); }

// FUNCTION: AOA_2_8_0 0x51A3F0
// ?ResetSurfaces@CDx7Api@@UAEXXZ
void CDx7Api::ResetSurfaces() {
  if (m_bActive) {
    m_cPrimary.Reset(false, NULL);
    m_c3DSurface.ResetTargets();
    if (m_pcImageMgr) m_pcImageMgr->Restore();
    if (m_pcTextMgr) m_pcTextMgr->RestoreSurfaces();
  }
}

#if AOA_VERSION < AOA_2_9_2
// Single precision, round to nearest, all exceptions masked: what Direct3D sets
// up anyway unless told DDSCL_FPUPRESERVE. After an example in the DirectX 7
// documentation.
static inline void SetFpuControl() {
  WORD wSave, wTemp;
  // clang-format off: it would join the row with the next
    __asm fstcw wSave
      // clang-format on
      wTemp = wSave;
  if ((wSave & FPU_PRECISION_BITS) ||
      (wSave & FPU_MASK_BITS) != FPU_MASK_BITS || (wSave & FPU_ROUND_BITS)) {
    __asm
    {
            mov ax, wTemp
            and ax, not FPU_PRECISION_BITS
            or  ax, FPU_MASK_BITS
            and ax, not FPU_ROUND_BITS
            mov wTemp, ax
            fldcw wTemp
    }
  }
}
#endif

// FUNCTION: AOA_2_9_2 0x551ED0
// ?CheckDll@CDx7Api@@QAE_NXZ
bool CDx7Api::CheckDll() {
  if (!m_pcDLL->m_bLoaded) {
    m_pcDLL->Load();
    if (!m_pcDLL->m_hDDraw) {
      ::MessageBox(NULL, "Unable to load DirectX DLL [ddraw.dll]",
                   "Fatal Error", MB_OK);
      return false;
    }
    if (!m_pcDLL->m_bLoaded) {
      ::MessageBox(NULL, "Unable to locate valid Entry Points in [ddraw.dll]",
                   "Fatal Error", MB_OK);
      return false;
    }
  }
  return true;
}

#if AOA_VERSION < AOA_2_9_2
void CDx7Api::EnumDrivers() {
  if (!CheckDll()) return;
  m_cDrivers.m_uCount = 0u;
  m_pcDLL->m_pfnEnumerateEx(
      EnumDriversCallback, &m_cDrivers,
      DDENUM_ATTACHEDSECONDARYDEVICES | DDENUM_NONDISPLAYDEVICES);
  for (unsigned int i = 0u; i < m_cDrivers.m_uCount; i++)
    m_pcLog->Printf(
        "Direct Draw Enumeration [%d]: Driver = %s, Desciption = %s", i,
        m_cDrivers.m_acNames[i].Str(), m_cDrivers.m_acDescs[i].Str());
}
#endif

// Finds out which DirectX is installed (0.0 for none) and lists the display
// drivers.
// FUNCTION: AOA_2_8_0 0x51A440
// ?Setup@CDx7Api@@QAE_NPAH0@Z
bool CDx7Api::Setup(int* piMajor, int* piMinor) {
  if (!CheckDll()) {
    if (piMajor) *piMajor = 0;
    if (piMinor) *piMinor = 0;
    return false;
  }
  bool bResult = m_pcDLL->DetectVersion();
  if (piMajor) *piMajor = m_pcDLL->m_iVersionMajor;
  if (piMinor) *piMinor = m_pcDLL->m_iVersionMinor;
  if (bResult) {
#if AOA_VERSION >= AOA_2_9_2
    SetFastFpu(true);
#else
    if (m_bFpuSet != true) {
      m_bFpuSet = true;
      SetFpuControl();
    }
#endif
    SetFpuControl();
  }
  EnumDrivers();
  return bResult;
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x551FC0
// ?EnumDrivers@CDx7Api@@QAEXXZ
void CDx7Api::EnumDrivers() {
  if (!CheckDll()) return;
  m_cDrivers.m_uCount = 0u;
  m_pcDLL->m_pfnEnumerateEx(
      EnumDriversCallback, &m_cDrivers,
      DDENUM_ATTACHEDSECONDARYDEVICES | DDENUM_NONDISPLAYDEVICES);
  for (unsigned int i = 0u; i < m_cDrivers.m_uCount; i++)
    m_pcLog->Printf(
        "Direct Draw Enumeration [%d]: Driver = %s, Desciption = %s", i,
        m_cDrivers.m_acNames[i].Str(), m_cDrivers.m_acDescs[i].Str());
}
#endif

// FUNCTION: AOA_2_8_0 0x51A640
// ?FillDeviceCombo@CDx7Api@@QAEXPAUHWND__@@H@Z
void CDx7Api::FillDeviceCombo(HWND hListHwnd, int iSel) {
  if (m_cDrivers.m_uCount == 0u) {
    EnumDrivers();
    if (m_cDrivers.m_uCount == 0u) return;
  }
#line 664
  AOA_ASSERT(hListHwnd);
  ComboBox_ResetContent(hListHwnd);
  for (unsigned int i = 0u; i < m_cDrivers.m_uCount; i++) {
    ComboBox_AddString(hListHwnd, m_cDrivers.m_acDescs[i].Str());
    ComboBox_SetItemData(hListHwnd, i, i);
  }
  if ((unsigned int)iSel >= m_cDrivers.m_uCount)
    ComboBox_SetCurSel(hListHwnd, 0);
  else
    ComboBox_SetCurSel(hListHwnd, iSel);
}

// FUNCTION: AOA_2_8_0 0x51A7E0
// ?EnumModes@CDx7Api@@QAEXXZ
void CDx7Api::EnumModes() {
  if (m_piDD && m_cModes.m_uCount == 0u) {
    m_cModes.m_uCount = 0u;
    HRESULT hr = m_piDD->EnumDisplayModes(DDEDM_REFRESHRATES, NULL, &m_cModes,
                                          EnumModesCallback);
    if (hr != DD_OK)
#line LINE_IN(689, 689, 691)
      DxReportError(hr, "WARNING [EnumDisplayModes]:", __FILE__, __LINE__);
  }
}

// Lists the screen modes and selects the one called pcSel, or 640x480.
// FUNCTION: AOA_2_8_0 0x51A830
// ?FillModeCombo@CDx7Api@@QAEXPAUHWND__@@PAVCStr@@@Z
void CDx7Api::FillModeCombo(HWND hListHwnd, CStr* pcSel) {
  if (m_cModes.m_uCount == 0u) {
    EnumModes();
    if (m_cModes.m_uCount == 0u) return;
  }
#line 710
  AOA_ASSERT(hListHwnd);
  CStr cText;
  ComboBox_ResetContent(hListHwnd);
  for (unsigned int i = 0u; i < m_cModes.m_uCount; i++) {
    DDSURFACEDESC2& rsMode = m_cModes.m_aModes[i];
    if (rsMode.dwRefreshRate)
      cText.Format("%dx%dx%d [%dHz]", rsMode.dwWidth, rsMode.dwHeight,
                   rsMode.ddpfPixelFormat.dwRGBBitCount, rsMode.dwRefreshRate);
    else
      cText.Format("%dx%dx%d", rsMode.dwWidth, rsMode.dwHeight,
                   rsMode.ddpfPixelFormat.dwRGBBitCount);
    ComboBox_AddString(hListHwnd, cText.Str());
    ComboBox_SetItemData(hListHwnd, i, i);
  }
  m_iModeSel = ComboBox_SelectString(hListHwnd, 0, pcSel->Str());
  if (m_iModeSel == CB_ERR)
    m_iModeSel = ComboBox_SelectString(hListHwnd, 0, "640x480");
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x5522B0
// ?SetFastFpu@CDx7Api@@QAEX_N@Z
void CDx7Api::SetFastFpu(bool bOn) {
  if (m_bFpuSet == bOn) return;
  m_bFpuSet = bOn;
  if (bOn)
    SetFpuControl();
  else {
    WORD wControl = m_wOldFpuControl;
    // clang-format off: it would join the row with the next
    __asm fldcw wControl
    // clang-format on
  }
}
#endif

// Starts DirectDraw on one of the display drivers, for the whole screen or a
// window, and asks what the graphics card can do. False if there is nothing to
// change or it fails.
// FUNCTION: AOA_2_8_0 0x51A9F0
// ?InitDevice@CDx7Api@@QAE_NPAUHWND__@@HH@Z
bool CDx7Api::InitDevice(HWND hWnd, int iDevice, int iCoopLevel) {
  g_cLog.Printf("(LoginTrace) Init DirectX device..Begin.");
  // nothing to do if all is as it was
  if (m_bActive && m_iCoopLevel == iCoopLevel && m_iDriver == iDevice)
    return false;
  m_hWnd = hWnd;
  if (m_cDrivers.m_uCount < 1u) EnumDrivers();
  if ((unsigned int)iDevice >= m_cDrivers.m_uCount) iDevice = 0;
  if (!::IsWindow(m_hWnd)) {
    GFX_REPORT_LOG.Printf(
        "(Error) Direct Draw Initializtion failed [Invalid window handle].");
    return false;
  }
  g_cLog.Printf(
      "STATUS: Initializing Direct Draw [Driver = %d, %s, %s] GUID "
      "%.8x-%.4x-%.4x-%.2x%.2x%.2x%.2x%.2x%.2x%.2x%.2x",
      iDevice + 1, m_cDrivers.m_acNames[iDevice].Str(),
      m_cDrivers.m_acDescs[iDevice].Str(), m_cDrivers.m_aGuids[iDevice].Data1,
      m_cDrivers.m_aGuids[iDevice].Data2, m_cDrivers.m_aGuids[iDevice].Data3,
      m_cDrivers.m_aGuids[iDevice].Data4[0],
      m_cDrivers.m_aGuids[iDevice].Data4[1],
      m_cDrivers.m_aGuids[iDevice].Data4[2],
      m_cDrivers.m_aGuids[iDevice].Data4[3],
      m_cDrivers.m_aGuids[iDevice].Data4[4],
      m_cDrivers.m_aGuids[iDevice].Data4[5],
      m_cDrivers.m_aGuids[iDevice].Data4[6],
      m_cDrivers.m_aGuids[iDevice].Data4[7]);
  // the date of the driver's dll, for the log
  if (!m_cDrivers.m_acNames[iDevice].CompareWild("display", false)) {
    CStr cPath(PATH_TEXT_LEN, CStr::CLEAR_BUFFER);
    ::GetSystemDirectory(cPath.GetBuffer(), cPath.GetSize());
    cPath.UpdateLength();
    cPath += '\\';
    cPath += m_cDrivers.m_acNames[iDevice];
    g_cLog.Printf("Status (InitDevice) searching for driver dll: (%s)",
                  cPath.Str());
    WIN32_FIND_DATA sFind;
    memset(&sFind, 0, sizeof(sFind));
    HANDLE hFind = ::FindFirstFile(cPath.Str(), &sFind);
    if (hFind != INVALID_HANDLE_VALUE) {
      SYSTEMTIME sTime;
      ::FileTimeToSystemTime(&sFind.ftCreationTime, &sTime);
      g_cLog.Printf("Status (InitDevice) found driver dll: date(%2d.%2d.%2d)",
                    sTime.wMonth, sTime.wDay, sTime.wYear);
      ::FindClose(hFind);
    }
  }
  // DirectDraw itself, anew for another driver
  if (m_piDD == NULL || m_iDriver != iDevice) {
    g_cLog.Printf("(LoginTrace) DirectDrawCreate device(%d)..Begin.", iDevice);
    SAFE_RELEASE(m_piDD);
    m_iCoopLevel = GFXMODE_NONE;
#line 819
    AOA_ASSERT(m_pcDLL->pfDirectDrawCreateEx);
    if (iDevice == 0) memset(&m_cDrivers.m_aGuids[0], 0, sizeof(GUID));
    HRESULT hr;
    if (iCoopLevel == GFXMODE_NORMAL && iDevice == 0)
      hr = m_pcDLL->pfDirectDrawCreateEx(NULL, (LPVOID*)&m_piDD,
                                         IID_IDirectDraw7, NULL);
    else
      hr = m_pcDLL->pfDirectDrawCreateEx(&m_cDrivers.m_aGuids[iDevice],
                                         (LPVOID*)&m_piDD, IID_IDirectDraw7,
                                         NULL);
    if (FAILED(hr)) {
      g_cLog.Printf(
          "Fatal Error (DirectX) Unable to create IDirectDraw7 HRESULT(%s).",
          DxErrorString(hr));
      return false;
    }
    g_cLog.Printf("(LoginTrace) DirectDraw interface retrieved... HRESULT(%s)",
                  DxErrorString(hr));
    m_iDriver = iDevice;
  }
  // the whole screen or a window
  if (m_iCoopLevel != iCoopLevel) {
    DWORD dwFlags = iCoopLevel == GFXMODE_EXCLUSIVE
                        ? DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT
                        : DDSCL_NORMAL;
    if (m_bFpuSet) {
      SetFpuControl();
      dwFlags |= DDSCL_FPUSETUP;
      m_pcLog->Printf("Using FPU Single Precision for Optimal Performance.");
    }
    HRESULT hr = m_piDD->SetCooperativeLevel(m_hWnd, dwFlags);
    g_cLog.Printf("(LoginTrace) SetCooperativeLevel(%d : %d)..Result(%s)",
                  dwFlags, iCoopLevel, DxErrorString(hr));
    if (hr != DD_OK) {
      ::MessageBox(m_hWnd,
                   "Unable to set Exclusive gfx device mode.\nPlease contact "
                   "support@aceofangels.com.",
                   "Gfx Device Fatal Error", MB_OK);
#line LINE_IN(864, 864, 866)
      DxReportError(hr, "(Error) SetCooperativeLevel", __FILE__, __LINE__);
#line LINE_IN(864, 864, 866)
      AOA_ASSERT(false);
    }
    if (m_bFpuSet) SetFpuControl();
    m_iCoopLevel = iCoopLevel;
  }
  m_c3DSurface.Destroy();

  // the name of the graphics card
  DDDEVICEIDENTIFIER2 sId;
  memset(&sId, 0, sizeof(sId));
  m_piDD->GetDeviceIdentifier(&sId, 0u);
  m_cDrivers.m_acNames[iDevice].Set(sId.szDriver);
  m_cDrivers.m_acDescs[iDevice].Set(sId.szDescription);
  CStr cText;
  g_cLog.Printf(DxDriverString(&cText, &sId));
  CStr cWord(SETTING_TEXT_LEN, true);
  CStrParser cParser;
  cParser.SetSeparators(" ");
  cParser.SetText(m_cDrivers.m_acDescs[iDevice].Str());
  g_cDxSettings.m_dwCardType = 0u;
  m_cModes.m_sMax.cx = MAX_SCREEN_WIDTH;
  m_cModes.m_sMax.cy = MAX_SCREEN_HEIGHT;
  g_cDxSettings.m_bBillboarding = true;

  // which Direct3D devices there are, and the depths they draw in
  IDirect3D7* piD3D = NULL;
  HRESULT hr = m_piDD->QueryInterface(IID_IDirect3D7, (LPVOID*)&piD3D);
  if (hr != DD_OK) {
#line LINE_IN(901, 901, 903)
    DxReportError(hr, "(Error) D3D QueryInterface", __FILE__, __LINE__);
#line LINE_IN(901, 901, 903)
    AOA_ASSERT(false);
  }
  g_cLog.Printf("(LoginTrace) QueryInterface D3D..Result(%s)",
                DxErrorString(QUERY_RESULT(hr)));
  m_sDeviceEnum.m_iCurrent = 0;
  m_sDeviceEnum.uCount = 0u;
  if (FAILED(piD3D->EnumDevices(EnumDevicesCallback, &m_sDeviceEnum)))
    g_cLog.Printf("Failed to enum devices.");
  piD3D->Release();
  piD3D = NULL;
#line 913
  AOA_ASSERT(m_sDeviceEnum.uCount > 0);
  D3DDEVICEDESC7* psDevice =
      &m_sDeviceEnum.m_asDevices[m_sDeviceEnum.m_iCurrent];
  m_cModes.m_dwDepths = psDevice->dwDeviceRenderBitDepth;
  m_cModes.m_dwZDepths = psDevice->dwDeviceZBufferBitDepth;
  // what the card can do, how much memory it has, and its screen modes
  memset(&m_sHalCaps, 0, sizeof(m_sHalCaps));
  m_sHalCaps.dwSize = sizeof(m_sHalCaps);
  memset(&m_sHelCaps, 0, sizeof(m_sHelCaps));
  m_sHelCaps.dwSize = sizeof(m_sHelCaps);
  hr = m_piDD->GetCaps(&m_sHalCaps, &m_sHelCaps);
  DxReportError(hr, "DxERROR", NULL, -1);
  if (m_sHalCaps.dwCaps && (m_sHelCaps.dwCaps & DDCAPS_3D)) m_b3DCaps = true;
  ReadMemory();
  m_cModes.m_uCount = 0u;
  EnumModes();
  m_cPrimary.Free();
  g_cLog.Printf("CDx7Api::Initialize() Comepleted.");
  g_cLog.Printf("(LoginTrace) Init DirectX device..End.");
  return true;
}

#if AOA_VERSION >= AOA_2_9_2
// the length of the display's rows for uWidth pixels (our name)
inline void SetRowWidth(CDx7Api::SRowFormat& rsRows, unsigned int uWidth) {
  rsRows.m_dwPitch = uWidth * rsRows.m_uBytesPerPixel;
}
#endif

// Makes the surface of the screen, in full-screen mode after switching to the
// mode psDDSD, and the 3D device that draws on it.
// FUNCTION: AOA_2_8_0 0x51B400
// ?SetDisplayMode@CDx7Api@@QAEXPAU_DDSURFACEDESC2@@@Z
void CDx7Api::SetDisplayMode(DDSURFACEDESC2* psDDSD) {
  g_cLog.Printf("(LoginTrace) SetDisplayMode()..Begin");
  m_pcLog->Printf("SetDisplayMode() Entering.");
#line 963
  AOA_ASSERT(m_piDD);
  if (psDDSD)
    GFX_REPORT_LOG.Printf("Setting Mode (%dx%dx%d) on (%s)", psDDSD->dwWidth,
                          psDDSD->dwHeight,
                          psDDSD->ddpfPixelFormat.dwRGBBitCount,
                          m_cDrivers.m_acDescs[m_iDriver].Str());
  if (m_bActive) {
    m_cPrimary.Free();
    m_piDD->RestoreDisplayMode();
  }
  int iSurfaces = 1;
  switch (m_iCoopLevel) {
    case GFXMODE_EXCLUSIVE:
      iSurfaces = 2;  // with a back buffer to flip
#line 980
      AOA_ASSERT(psDDSD);
      m_piDD->SetDisplayMode(psDDSD->dwWidth, psDDSD->dwHeight,
                             psDDSD->ddpfPixelFormat.dwRGBBitCount,
                             psDDSD->dwRefreshRate, 0u);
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
  m_sRows.m_dwPitch = pcPrimary->m_cSurfaceList[0u].sDDSD.lPitch;
  m_sRows.m_uBitCount = m_cPrimary.GetPixelBits();
  m_sRows.m_uBytesPerPixel = m_cPrimary.GetPixelBytes();
  m_rcClip.SetPos(0, 0);
  m_rcClip.SetSize(GetWidth(), GetHeight());
  SetPoint(m_ptCenter, m_rcClip.right >> 1, m_rcClip.bottom >> 1);
  m_bCenter = true;
  m_bActive = true;
  DxLog(this, "Gfx Mode Setup completed");
  if (m_iCoopLevel == GFXMODE_EXCLUSIVE) {
    g_cLog.Printf("(LoginTrace) IntiD3D for exclusive mode");
    m_c3DSurface.Create(m_rcClip, pcPrimary);
    On3dGfxInitialized();
  } else if (m_iCoopLevel == GFXMODE_NORMAL) {
    g_cLog.Printf("(LoginTrace) IntiD3D for normal mode");
    SRect rc = m_rcClip;
#if AOA_VERSION < AOA_2_9_2
    if (rc.GetWidth() > MAX_SCREEN_WIDTH) rc.SetWidth(MAX_SCREEN_WIDTH);
    if (rc.GetHeight() > MAX_SCREEN_HEIGHT) rc.SetHeight(MAX_SCREEN_HEIGHT);
#endif
    m_uWidth = rc.GetWidth();
    m_uHeight = rc.GetHeight();
#if AOA_VERSION >= AOA_2_9_2
    SetRowWidth(m_sRows, m_uWidth);
#else
    m_sRows.m_dwPitch = m_uWidth * m_sRows.m_uBytesPerPixel;
#endif
    m_rcClip = rc;
    pcPrimary->SetArea(&rc);
    m_c3DSurface.Create(rc, NULL);
    IDirectDrawClipper* piClipper;
    m_piDD->CreateClipper(0u, &piClipper, NULL);
    piClipper->SetHWnd(0u, m_hWnd);
    m_cPrimary.m_cSurfaceList[0u].piDxSurface->SetClipper(piClipper);
    piClipper->Release();
    On3dGfxInitialized();
  }
  g_cLog.Printf("(LoginTrace) SetDisplayMode()..End");
}

// FUNCTION: AOA_2_8_0 0x51B790
// ?SetMode@CDx7Api@@QAEXH@Z
void CDx7Api::SetMode(int iMode) {
#line 1049
  AOA_ASSERT(m_piDD);
  DDSURFACEDESC2* pMode = &m_cModes.m_aModes[iMode];
  m_pcLog->Printf("Setting Display Mode[%d]: Width[%d] Height[%d] bpp[%d]",
                  iMode, pMode->dwWidth, pMode->dwHeight,
                  pMode->ddpfPixelFormat.dwRGBBitCount);
  SetDisplayMode(pMode);
}

// Asks how much memory the graphics card has for textures, depth buffers and
// alpha surfaces, and in total.
// FUNCTION: AOA_2_8_0 0x51B810
// ?ReadMemory@CDx7Api@@QAEXXZ
void CDx7Api::ReadMemory() {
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
  hr = m_piDD->GetAvailableVidMem(&sCaps, &m_sTexMemory.m_dwTotal,
                                  &m_sTexMemory.m_dwFree);
  if (hr != DD_OK)
#line LINE_IN(1145, 1145, 1147)
    DxReportError(hr, "(Warning) GetAvailableVidMem", __FILE__, __LINE__);
  memset(&sCaps, 0, sizeof(sCaps));
  sCaps.dwCaps = DDSCAPS_ZBUFFER;
  hr = m_piDD->GetAvailableVidMem(&sCaps, &m_sZMemory.m_dwTotal,
                                  &m_sZMemory.m_dwFree);
  if (hr != DD_OK)
#line LINE_IN(1150, 1150, 1152)
    DxReportError(hr, "(Warning) GetAvailableVidMem", __FILE__, __LINE__);
  memset(&sCaps, 0, sizeof(sCaps));
  sCaps.dwCaps = DDSCAPS_VIDEOMEMORY | DDSCAPS_LOCALVIDMEM;
  hr = m_piDD->GetAvailableVidMem(&sCaps, &m_sVideoMemory.m_dwTotal,
                                  &m_sVideoMemory.m_dwFree);
  if (hr != DD_OK)
#line LINE_IN(1155, 1155, 1157)
    DxReportError(hr, "(Warning) GetAvailableVidMem", __FILE__, __LINE__);
  memset(&sCaps, 0, sizeof(sCaps));
  sCaps.dwCaps = DDSCAPS_ALPHA;
  hr = m_piDD->GetAvailableVidMem(&sCaps, &m_sAlphaMemory.m_dwTotal,
                                  &m_sAlphaMemory.m_dwFree);
  if (hr != DD_OK)
#line LINE_IN(1160, 1160, 1162)
    DxReportError(hr, "(Warning) GetAvailableVidMem", __FILE__, __LINE__);

  m_pcLog->Printf("Video Memory = %d Total, %d Free", m_sVideoMemory.m_dwTotal,
                  m_sVideoMemory.m_dwFree);
  m_pcLog->Printf("ALpha Memory = %d Total, %d Free", m_sAlphaMemory.m_dwTotal,
                  m_sAlphaMemory.m_dwFree);
  m_pcLog->Printf("Texture Memory = %d Total, %d Free", m_sTexMemory.m_dwTotal,
                  m_sTexMemory.m_dwFree);
  m_pcLog->Printf("ZBuffer Memory = %d Total, %d Free", m_sZMemory.m_dwTotal,
                  m_sZMemory.m_dwFree);
}

// FUNCTION: AOA_2_8_0 0x51BA30
// ?PageFlip@CDx7Api@@QAEH_N@Z
int CDx7Api::PageFlip(bool bWait) {
  if (m_iCoopLevel == GFXMODE_EXCLUSIVE) return m_cPrimary.Flip(bWait);
  m_c3DSurface.Present(&m_cPrimary, 0, 0);
  return 0;
}

// FUNCTION: AOA_2_8_0 0x51BA70
// ?DxLog@@YAXPAVCDx7Api@@PBDZZ
void DxLog(CDx7Api* pApi, const char* pcFormat, ...) {
  char* pcBuf = new char[LOG_TEXT_LEN];
  va_list args;
  va_start(args, pcFormat);
  vsprintf(pcBuf, pcFormat, args);
  pApi->m_pcLog->Printf("Log: %s", pcBuf);
  if (pcBuf) delete[] pcBuf;
}

// FUNCTION: AOA_2_8_0 0x51BAC0
// ?EnumDriversCallback@@YGHPAU_GUID@@PAD1PAXPAUHMONITOR__@@@Z
BOOL WINAPI EnumDriversCallback(GUID* pGuid, LPSTR pcDesc, LPSTR pcName,
                                LPVOID pContext, HMONITOR hMonitor) {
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

// FUNCTION: AOA_2_8_0 0x51BB50
// ?EnumModesCallback@@YGJPAU_DDSURFACEDESC2@@PAX@Z
HRESULT WINAPI EnumModesCallback(LPDDSURFACEDESC2 pDesc, LPVOID pContext) {
  CDxModeList* pList = (CDxModeList*)pContext;
  if ((pList->m_dwDepths & DDBD_16) &&
      pDesc->ddpfPixelFormat.dwRGBBitCount == HIGH_COLOR_BITS &&
      pDesc->dwWidth <= (DWORD)pList->m_sMax.cx &&
      pDesc->dwHeight <= (DWORD)pList->m_sMax.cy &&
      pDesc->dwWidth >= MIN_SCREEN_WIDTH &&
      pDesc->dwHeight >= MIN_SCREEN_HEIGHT &&
      (pDesc->dwRefreshRate == 0u ||
       pDesc->dwRefreshRate >= MIN_REFRESH_RATE)) {
    pList->m_aModes[pList->m_uCount] = *pDesc;
    pList->m_uCount++;
  }
  return DDENUMRET_OK;
}

// how many bits of a color mask are set
static inline unsigned int CountBits(DWORD dwMask) {
  unsigned int uBits = 0u;
  for (unsigned int i = 0u; i < PIXEL_MASK_BITS; i++)
    if (dwMask & (1u << i)) uBits++;
  return uBits;
}

// the display's bits per pixel
static inline unsigned int GetDisplayBits(const CDx7Api* pcApi) {
  return pcApi->m_sRows.m_uBitCount;
}

// Tries out what the drivers do not tell about their textures.
// FUNCTION: AOA_2_8_0 0x51BBD0
// ?TestCaps@CDx7Api@@QAEXPAUIDirect3DDevice7@@@Z
void CDx7Api::TestCaps(IDirect3DDevice7* piDevice) {
  HRESULT hr;
  CDxSurface cSurface;
  cSurface.SetName("GfxCapsTestSurface");
  cSurface.SetFormat(TEST_TEXTURE_SIZE, m_sRows.m_uBitCount, false);
  bool bVideo = cSurface.Allocate(1u, false, true);
  if (bVideo) {
    g_cLog.Printf("(Status) Texture Caps test surface created.");
    if (cSurface.IsVideoMemory(ACTIVE_SURFACE)) {
      hr = DD_OK;
      if (!cSurface.Reset(true, &hr)) {
        g_cLog.Printf("(Status) Texture Caps test surface restore failed.");
        if (hr == E_NOTIMPL) {
          g_cLog.Printf(
              "(Status) Forcing video memory textures to use 3DDevice caps.");
          g_cDxSettings.m_bNeed3DDeviceCaps = true;
          cSurface.Free();
          cSurface.SetFormat(TEST_TEXTURE_SIZE, GetDisplayBits(this), false);
          cSurface.Allocate(1u, false, true);
        }
      }
      g_cLog.Printf("(Status) Testing for video memory texture FillRect caps.");
      // can it fill a texture with a color?
      hr = cSurface.Fill(&cSurface.m_rcArea, 0);
      if (hr != DD_OK) {
        g_cLog.Printf("(Caps) Video memory texture FillRect NOT supported.");
        g_cDxSettings.m_bVideoMemFill = false;
      }
      // and one that can be drawn on?
      cSurface.SetAlphaFormat(TEST_TARGET_SIZE, FULL_ALPHA_BITS, true);
      bool bCreated = cSurface.Allocate(1u, false, false);
      if (bCreated) {
        DDBLTFX sFx;
        memset(&sFx, 0, sizeof(sFx));
        sFx.dwSize = sizeof(sFx);
        sFx.dwFillColor = 0u;
        SRect rc;
        rc.SetAll(TEST_FILL_RECT);
        hr = cSurface.GetSurface(ACTIVE_SURFACE)
                 .piDxSurface->Blt((RECT*)&rc, NULL, NULL, DDBLT_COLORFILL,
                                   &sFx);
        g_cDxSettings.m_bRenderTextureFill = hr == DD_OK;
        if (g_cDxSettings.m_bRenderTextureFill)
          g_cLog.Printf("(Caps) FillColor on render texture is supported.");
        else
          g_cLog.Printf(
              "(Caps) FillColor on render texture is NOT supported will attemp "
              "Clear() mechanism.");
      } else
        g_cLog.Printf("(Caps) Unable to create test texture render target.");
    }
  } else
    g_cLog.Printf("(Status) Failed to create texture Caps test surface.");

  // the finest transparency of a texture
  g_cDxSettings.m_uMaxAlphaBits = CountBits(
      cSurface.SetAlphaFormat(TEST_TEXTURE_SIZE, FULL_ALPHA_BITS, false)
          ->dwRGBAlphaBitMask);
  g_cLog.Printf("(Caps) Best texture alpha bit depth(%d)",
                g_cDxSettings.m_uMaxAlphaBits);

  // what the device says of itself
  D3DDEVICEDESC7* psDevice = m_sDeviceEnum.GetCurrent();
  g_cDxSettings.m_sMaxTexSize.lx = psDevice->dwMaxTextureWidth
                                       ? psDevice->dwMaxTextureWidth
                                       : SAFE_TEXTURE_SIZE;
  g_cDxSettings.m_sMaxTexSize.ly = psDevice->dwMaxTextureHeight
                                       ? psDevice->dwMaxTextureHeight
                                       : SAFE_TEXTURE_SIZE;
  if ((DWORD)g_cDxSettings.m_sMaxTexSize.lx > MAX_TEXTURE_SIZE)
    g_cDxSettings.m_sMaxTexSize.lx = MAX_TEXTURE_SIZE;
  if ((DWORD)g_cDxSettings.m_sMaxTexSize.ly > MAX_TEXTURE_SIZE)
    g_cDxSettings.m_sMaxTexSize.ly = MAX_TEXTURE_SIZE;
  if (psDevice->dwTextureOpCaps & D3DTEXOPCAPS_BUMPENVMAP) {
    GFX_REPORT_LOG.Printf("(Caps) BUMPENVMAP is supported.");
    if (psDevice->wMaxTextureBlendStages >= BUMP_TEXTURE_STAGES &&
        psDevice->wMaxSimultaneousTextures >= BUMP_TEXTURE_STAGES) {
      GFX_REPORT_LOG.Printf("(Caps) EMBM is supported.");
      DDDEVICEIDENTIFIER2 sId;
      m_piDD->GetDeviceIdentifier(&sId, 0u);
      // the original asks for the card here and then leaves it off for all
      g_cDxSettings.m_bBumpMapping = false;
    }
  }
  if (psDevice->dwDevCaps & D3DDEVCAPS_TEXTURENONLOCALVIDMEM)
    g_cDxSettings.m_bAgpTextures = true;
  if (psDevice->dwDevCaps & D3DDEVCAPS_TEXTURESYSTEMMEMORY)
    g_cDxSettings.m_bSysMemTextures = true;
  if (psDevice->dwDevCaps & D3DDEVCAPS_TEXTUREVIDEOMEMORY)
    g_cDxSettings.m_bVidMemTextures = true;
  g_cLog.Printf("(Caps) Texture modes supported AGP(%d) VidMem(%d) SysMem(%d)",
                g_cDxSettings.m_bAgpTextures, g_cDxSettings.m_bVidMemTextures,
                g_cDxSettings.m_bSysMemTextures);
  if (psDevice->dwDevCaps & D3DDEVCAPS_SEPARATETEXTUREMEMORIES)
    GFX_REPORT_LOG.Printf(
        "(Caps:WARNING) Must assign texture stage at surface creation!");
  if (psDevice->dpcTriCaps.dwTextureCaps & D3DPTEXTURECAPS_SQUAREONLY)
    GFX_REPORT_LOG.Printf("(Caps:WARNING) Only square textures allowed!");
  if (psDevice->dpcTriCaps.dwRasterCaps &
      D3DPRASTERCAPS_TRANSLUCENTSORTINDEPENDENT)
    GFX_REPORT_LOG.Printf(
        "(Caps) Translucent sort independent polygon rendering is supported.");
}

// Prepares what needs the 3D device: its basic states, the picture archives,
// the fonts and the lights.
// FUNCTION: AOA_2_8_0 0x51C010
// ?On3dGfxInitialized@CDx7Api@@UAEXXZ
void CDx7Api::On3dGfxInitialized() {
  IDirect3DDevice7* piDevice = m_c3DSurface.m_piDevice;
  TestCaps(piDevice);
  piDevice->SetRenderState(D3DRENDERSTATE_EXTENTS, FALSE);
  piDevice->SetRenderState(D3DRENDERSTATE_LIGHTING, TRUE);
  piDevice->SetRenderState(D3DRENDERSTATE_CLIPPING, TRUE);
  CDx3DSurface* pc3DSurface = &m_c3DSurface;
  m_pcImageMgr->Select("hud.aoa");
  m_pcImageMgr->Select("textures.aoa");
  m_pcTextMgr->SetTargets(pc3DSurface, m_pcImageMgr);
  m_pcImageMgr->SetTextSurface(m_pcTextMgr->GetFontSurface(DXFONT_SMALL));
  m_pcLightMgr->ApplyAll();
#if AOA_VERSION < AOA_2_9_2
  m_pcSfxMgr->LoadArchive("fx.aoa");
#endif
  CDxMat* pcMat = m_pcMatMgr->Add(CStr("ViewportBkgdMat"));
  pcMat->SetBlack();
#line 1478
  AOA_ASSERT(pcMat);
  m_bCenter = false;
}

// FUNCTION: AOA_2_8_0 0x51C180
// ?Clear@CDx7Api@@QAEXXZ
void CDx7Api::Clear() {
  if (FAILED(m_c3DSurface.m_piDevice->Clear(
          1u, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0u, 1.0f, 0u)))
    m_cPrimary.FillArea(1);
}

// FUNCTION: AOA_2_8_0 0x51C1C0
// ?SelectImage@CDx7Api@@QAEXPBD@Z
void CDx7Api::SelectImage(const char* pcFile) { m_pcImageMgr->Select(pcFile); }

// FUNCTION: AOA_2_8_0 0x51C1E0
// ?SetCamera@CDx7Api@@QAEXPAVCFrame@@K@Z
void CDx7Api::SetCamera(CFrame* pcFrame, DWORD dwTime) {
  *m_cView.GetMatrix() = *(CMatrix*)pcFrame;
#if AOA_VERSION < AOA_2_9_2
  m_cView.m_vPos = pcFrame->m_vPos;
#endif
  float fNear = m_c3DSurface.m_fNear;
  m_cView.m_fViewDist = m_c3DSurface.GetViewDist();
  m_cView.m_fNearZ = fNear;
  float fMinCos = cosf(m_c3DSurface.m_fFov);
  m_cView.m_fMinCos = fMinCos;
  m_cView.SetCenter(m_uWidth / 2u, m_uHeight / 2u);
  m_cView.m_dwElapsed = m_cView.m_dwTime ? dwTime - m_cView.m_dwTime : 0u;
  m_cView.m_dwTime = dwTime;
}

// only in 2.9.2 at a place of their own
// SYNTHETIC: AOA_2_9_2 0x551AC0
// ??_GCDx7Api@@UAEPAXI@Z
