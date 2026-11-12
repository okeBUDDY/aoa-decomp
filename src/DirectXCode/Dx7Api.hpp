// Direct3D 7 wrapper (DirectXCode\Dx7Api.cpp, 0x519000-0x51c000). Only what
// callers need so far; names are placeholders.
#ifndef DX7API_HPP
#define DX7API_HPP

#include "Dx3DSurface.hpp"
#include "DxSurface.hpp"
#include "../UtilCode/Str.hpp"

class CDxImageMgr;                       // DxImageMgr.cpp
class CDxTextMgr;                        // DxTextMgr.cpp

class CDxImageMgr
{
public:
    void Restore();                      // 0x534520
    int  Select(const char* pcFile);       // 0x533f00 opens an image archive
};

class CDxTextMgr
{
public:
    void SetTargets(void* pTarget, CDxImageMgr* pImageMgr);   // 0x5535f0
    void Restore();                      // 0x553c10
    void Unknown5534a0(int iArg);        // 0x5534a0
    void Draw(IDirect3DDevice7* piDevice);   // 0x554b50
};

// DirectX error reporter, cdecl (between DxTrails.cpp and MyDialog.cpp).
void DxReportError(HRESULT hr, const char* pcMsg, const char* pcFile, int iLine);   // 0x565330

class CLogFile;

typedef HRESULT (WINAPI* PFN_DDENUMERATEEX)(LPDDENUMCALLBACKEXA, LPVOID, DWORD);
typedef HRESULT (WINAPI* PFN_DDCREATE)(GUID*, LPDIRECTDRAW*, IUnknown*);
typedef HRESULT (WINAPI* PFN_DDCREATEEX)(GUID*, LPVOID*, REFIID, IUnknown*);

// Late-bound ddraw.dll / dinput.dll entry points (0x5197b0-0x519a40 area).
class CDxDll
{
public:
    bool Load();                             // 0x5197b0
    bool DetectVersion();                    // 0x519830

    PFN_DDENUMERATEEX m_pfnEnumerateEx;      // +0x00 DirectDrawEnumerateExA
    PFN_DDCREATE      m_pfnCreate;           // +0x04 DirectDrawCreate
    PFN_DDCREATEEX    m_pfnCreateEx;         // +0x08 DirectDrawCreateEx
    FARPROC           m_pfnInputCreate;      // +0x0c DirectInputCreateA
    bool              m_bLoaded;             // +0x10
    HMODULE           m_hDDraw;              // +0x14
    HMODULE           m_hDInput;             // +0x18
    int               m_iVersionMinor;       // +0x1c
    int               m_iVersionMajor;       // +0x20
};

// DirectDraw drivers found by DirectDrawEnumerateEx (callback 0x51bac0).
// Its compiler-generated destructor is 0x51a070.
struct CDxDriverList
{
    unsigned int m_uCount;                   // +0x000
    GUID         m_aGuids[8];                // +0x004 (zero GUID = primary driver)
    CStr         m_acNames[8];               // +0x084
    CStr         m_acDescs[8];               // +0x0e4
};

// Display modes found by EnumDisplayModes (callback 0x51bb50).
struct CDxModeList
{
    unsigned int   m_uCount;                 // +0x0000
    DDSURFACEDESC2 m_aModes[50];             // +0x0004
    DWORD          m_dwMaxWidth;             // +0x183c
    DWORD          m_dwMaxHeight;            // +0x1840
    DWORD          m_dwFlags;                // +0x1844 (0x400: accept 16 bpp modes)
};

class CDx7Api
{
public:
    CDx7Api();                           // 0x519b20
    virtual ~CDx7Api();                  // 0x51a0e0 (deleting dtor 0x51a050)
    virtual void Shutdown();             // 0x51a370
    virtual void DestroySurfaces();      // 0x51a3e0
    virtual void ResetSurfaces();        // 0x51a3f0
    virtual void Init();                 // 0x51c010

    bool Setup(int* piMajor, int* piMinor);   // 0x51a440

    // load the DirectX DLLs on first use; a missing DLL or entry point is fatal
    bool CheckDll()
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
    void EnumDrivers();
    void EnumModes();                    // 0x51a7e0
    void SetMode(int iMode);             // 0x51b790
    void SetDisplayMode(DDSURFACEDESC2* pMode);   // 0x51b400
    int  PageFlip(int iArg);             // 0x51ba30
    void Clear();                        // 0x51c180
    int  SelectImage(const char* pcFile);  // 0x51c1c0

    HWND           m_hWnd;                   // +0x004
    CLogFile*      m_pLog;                   // +0x008
    IDirectDraw7*  m_piDD;                   // +0x00c
    CDxSurface     m_cPrimary;               // +0x010
    CDx3DSurface   m_c3DSurface;             // +0x178 (0x184 bytes)
    BYTE           m_abUnrecovered2[0x5c];   // +0x2fc
    CDxDriverList  m_cDrivers;               // +0x358
    CDxModeList    m_cModes;                 // +0x49c filled by EnumModes
    BYTE           m_abUnrecovered3[0x7dc];  // +0x1ce4
    bool           m_bUnk24c0;               // +0x24c0
    BYTE           m_abUnrecovered3a[3];     // +0x24c1
    bool           m_bFpuSet;                // +0x24c4
    bool           m_bActive;                // +0x24c5
    BYTE           m_abUnrecovered4a[2];     // +0x24c6
    int            m_iWidth;                 // +0x24c8 display width
    int            m_iHeight;                // +0x24cc display height
    BYTE           m_abUnrecovered4[0x18];   // +0x24d0
    // +0x24e8: the part the game hands out as its view (the scene's
    // GetViewTarget returns its address). Placeholder.
    struct SView { BYTE m_ab[0xb4]; } m_cView;   // +0x24e8
    int            m_iMode;                  // +0x259c (2 = fullscreen?)
    CDxDll*        m_pDll;                   // +0x25a0
    BYTE           m_abUnrecovered5[0x14];   // +0x25a4
    CDxImageMgr*   m_pImageMgr;              // +0x25b8
    CDxTextMgr*    m_pTextMgr;               // +0x25bc
    BYTE           m_abUnrecovered6[0x98];   // +0x25c0
    DWORD          m_dwExplosionArg;         // +0x2658 handed to the explosion handler
    void*          m_pUnk265c;               // +0x265c
};

// Logs a formatted line through pApi's logger as "Log: %s" (0x51ba70).
void DxLog(CDx7Api* pApi, const char* pcFormat, ...);

extern CDx7Api* g_pDx7Api;               // 0x6077b0

#endif
