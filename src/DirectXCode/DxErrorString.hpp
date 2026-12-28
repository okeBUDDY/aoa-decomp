// DirectDraw structures and error codes as text for the log.
#ifndef DXERRORSTRING_HPP
#define DXERRORSTRING_HPP

#include <d3d.h>
#include <ddraw.h>

class CStr;

// Each of these writes into pcText and returns its characters.
const char* DxDriverString(CStr* pcText,
                           const DDDEVICEIDENTIFIER2* psId);  // 0x563530
const char* DxSurfaceString(CStr* pcText,
                            const DDSURFACEDESC2* psDesc);  // 0x563660
const char* DxFormatString(CStr* pcText,
                           const DDPIXELFORMAT* psFormat);       // 0x563910
const char* DxCapsString(CStr* pcText, const DDSCAPS2* psCaps);  // 0x563C10

// the name of an error code
const char* DxErrorString(HRESULT hr);  // 0x564800

// what the log says of the search for Direct3D: always success before 2.9.2
#if AOA_VERSION >= AOA_2_9_2
#define QUERY_RESULT(hr) (hr)
#else
#define QUERY_RESULT(hr) DD_OK
#endif

#endif
