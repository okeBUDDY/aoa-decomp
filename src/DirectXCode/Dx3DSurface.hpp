// The 3D view surface: viewport size and projection
// (DirectXCode\Dx3DSurface.cpp, 0x518840-~0x519B20). CDx7Api holds one at
// +0x178. Class name from the file name.
#ifndef DX3DSURFACE_HPP
#define DX3DSURFACE_HPP

#ifndef D3D_OVERLOADS
#define D3D_OVERLOADS  // D3DMATRIX has ctors: the matrix return copies once
#endif
#include <d3d.h>
#include "DxSurface.hpp"
#include "VarArray.hpp"

struct SMeshState;

// Builds a projection matrix from near/far planes and the horizontal and
// vertical fields of view (radians).
D3DMATRIX ProjectionMatrix(float fNear, float fFar, float fFovH,
                           float fFovV);  // 0x5182B0
D3DMATRIX IdentityMatrix();               // 0x518260
D3DMATRIX TranslateMatrix(const float fX, const float fY,
                          const float fZ);  // 0x5185D0
D3DMATRIX ScaleMatrix(const float fScale);  // 0x518640
D3DMATRIX MultiplyMatrix(const D3DMATRIX& rsA,
                         const D3DMATRIX& rsB);  // 0x5186B0
// Builds a view matrix from the position, two of the axes and a roll (radians).
D3DMATRIX ViewMatrix(const D3DVECTOR& rvFrom, const D3DVECTOR& rvDir,
                     const D3DVECTOR& rvRight, const float fRoll);  // 0x518350

// CDxRenderStates::MakeList's fAlphaRef for a list without an alpha test
#define NO_ALPHA_TEST -1.0f

// Render state cache (0x2C bytes): the device's defaults and what differs
// from them now.
class CDxRenderStates {
 public:
  CDxRenderStates();                     // 0x53E9F0
  void Init(IDirect3DDevice7* pDevice);  // 0x53EA20
  // a new default, which is set at once
  void SetDefault(D3DRENDERSTATETYPE eState, DWORD dwValue);  // 0x53EAB0
  // everything back to the defaults
  void Reset();  // 0x53EAF0
  // the states for blending and the alpha test, as a list
  static void MakeList(CVarArray<struct SMeshState>* pcStates, bool bBlend,
                       bool bAdd, float fAlphaRef);  // 0x53EB60
  // every state of a list; with bReset, states set before that are not in it
  // go back to their defaults. Returns the number of changes.
  int SetAll(CVarArray<struct SMeshState>* pcStates, bool bReset);  // 0x53ED70
#if AOA_VERSION >= AOA_2_9_2
  BOOL Set(D3DRENDERSTATETYPE eState, DWORD dwValue);
#else
  void Set(D3DRENDERSTATETYPE eState, DWORD dwValue);  // 0x53EFF0
#endif
  void ReadDefaults();  // 0x53F110

  IDirect3DDevice7* m_piDevice;
  CVarArray<struct SMeshState> m_cDefaults;  // +0x04 by state
  CVarArray<struct SMeshState> m_cChanged;   // +0x18
};

// Texture stage state cache (0x2C bytes): the device's defaults and what
// differs from them now, by stage.
class CDxStageStates {
 public:
  CDxStageStates();                      // 0x55EC60
  void Init(IDirect3DDevice7* pDevice);  // 0x55EC90
  // a stage back to the defaults
  void Reset(DWORD dwStage);  // 0x55ECA0
  // every state of a list; with bReset, states set before that are not in it
  // go back to their defaults. Returns the number of changes.
  int SetAll(DWORD dwStage, CVarArray<struct SMeshState>* pcStates,
             bool bReset);  // 0x55ED30
  // true when that changed something
  BOOL Set(DWORD dwStage, D3DTEXTURESTAGESTATETYPE eType,
           DWORD dwValue);  // 0x55F020
  // the states for a texture as a list: colored by the vertices or not,
  // smoothed, not repeated beyond its edge, and with transparency
  static void MakeList(CVarArray<struct SMeshState>* pcStates, bool bModulate,
                       bool bLinear, bool bClamp, bool bAlpha);  // 0x55F180
  // the states for a stage that only shows the diffuse color
  static void MakePlainList(CVarArray<struct SMeshState>* pcStates,
                            bool bAlpha);  // 0x55F620
  // an ordinary texture, at once
  void SetModulate(DWORD dwStage);  // 0x55F7A0
#if AOA_VERSION >= AOA_2_9_2
  // no texture, only the diffuse color
  void SetPlain(DWORD dwStage);  // 2.9.2: 0x567C70
#endif
  void ReadDefaults();  // 0x55F900

  int FindChanged(DWORD dwStage, DWORD dwType);
  // the state as it is now, or its default (needs GfxMesh.hpp)
  bool Get(DWORD dwStage, DWORD dwType, DWORD* pdwValue);

  IDirect3DDevice7* m_piDevice;
  CVarArray<class CMeshStageStates> m_cDefaults;  // +0x04 by stage
  CVarArray<class CMeshStageStates> m_cChanged;   // +0x18 by stage
};

// The Direct3D devices found by EnumDevices.
struct SDx3DDeviceEnum {
  SDx3DDeviceEnum() {
    cDescArray.SetSimpleCopy(true);
    m_iHal = -1;
  }
  void Reset() {
    cDescArray.Remove(-1, -1);
    m_iHal = -1;
  }

  int m_iHal;                            // +0x00 the hardware one, or -1
  CVarArray<D3DDEVICEDESC7> cDescArray;  // +0x04 (original name)
};

class CDx3DSurface {
 public:
  CDx3DSurface();   // 0x518750
  ~CDx3DSurface();  // 0x5188E0
  // makes the device and its Z-buffer, to draw on pcTarget or else on a
  // surface of its own as large as the rectangle
  void Create(SRect rc, CDxSurface* pcTarget);  // 0x518AE0
  void Destroy();                               // 0x518A50
  void FreeZBuffer() {
    if (m_pcZBuffer) {
      m_pcZBuffer->Free();
      delete m_pcZBuffer;
      m_pcZBuffer = NULL;
    }
  }
  void FreeTarget() {
    if (m_bManageRenderTarget && m_pcTarget) {
      m_pcTarget->Free();
      delete m_pcTarget;
      m_pcTarget = NULL;
    }
  }
#if AOA_VERSION >= AOA_2_9_2
  void FreeSurfaces();  // 0x553BE0
  void FreeAll() { Destroy(); }
#else
  void FreeAll() {
    FreeZBuffer();
    FreeTarget();
    SAFE_RELEASE(m_piD3D);
  }
#endif
  static HRESULT CALLBACK EnumDevice(LPSTR pcDesc, LPSTR pcName,
                                     LPD3DDEVICEDESC7 psDesc,
                                     LPVOID pArg);      // 0x5191E0
  void ResetTargets();                                  // 0x518AB0
  int Present(CDxSurface* pDest, int iX, int iY);       // 0x519570
  void SetPosition(int iX, int iY);                     // 0x5193A0
  void SetFov(float fFov);                              // 0x5193C0
  void SetClip(float fNear, float fFar);                // 0x5193E0
  void SetSize(int iWidth, int iHeight, bool bUpdate);  // 0x519400
  void SetProjection(float fFov, float fNear, float fFar,
                     bool bForce);  // 0x519460
  IDirect3D7* GetD3D() { return m_piD3D; }
  IDirect3DDevice7* GetDevice() { return m_piDevice; }
  float GetViewDist() { return m_fViewDist; }

  CDxSurface* m_pcZBuffer;     // +0x000 always owned
  CDxSurface* m_pcTarget;      // +0x004 nothing is projected until this is set
  bool m_bManageRenderTarget;  // +0x008 m_pcTarget is its own (2.7.1's name)
  IDirect3D7* m_piD3D;         // +0x00C
  IDirect3DDevice7* m_piDevice;   // +0x010
  SDx3DDeviceEnum m_sDeviceEnum;  // +0x014 (original name)
  D3DDEVICEDESC7 m_sCaps;         // +0x02C of the device in use
  D3DDEVICEDESC7* m_psHal;        // +0x118 the hardware's, NULL without
  DWORD m_dwRenderDepths;         // +0x11C DDBD_ flags
  DWORD m_dwZDepths;              // +0x120
  int m_iX;                       // +0x124 client-area origin on screen
  int m_iY;                       // +0x128
  int m_iWidth;                   // +0x12C
  int m_iHeight;                  // +0x130
  float m_fFov;                   // +0x134 horizontal field of view (radians)
  float m_fViewDist;  // +0x138 distance to the projection plane, in pixels
  float m_fNear;      // +0x13C
  float m_fFar;       // +0x140
  D3DMATRIX m_mProjection;          // +0x144
  bool m_bUnused;                   // +0x184
  CDxStageStates m_cStageStates;    // +0x188
  CDxRenderStates m_cRenderStates;  // +0x1B4
};

#endif
