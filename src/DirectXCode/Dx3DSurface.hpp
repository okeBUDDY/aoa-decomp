// The 3D view surface: viewport size and projection (DirectXCode\Dx3DSurface.cpp,
// 0x518840-~0x519b20). CDx7Api holds one at +0x178. Class name from the file name.
#ifndef DX3DSURFACE_HPP
#define DX3DSURFACE_HPP

#ifndef D3D_OVERLOADS
#define D3D_OVERLOADS   // D3DMATRIX has ctors: the matrix return copies once
#endif
#include <d3d.h>
#include "DxSurface.hpp"
#include "../UtilCode/VarArray.hpp"

struct SMeshState;

// Builds a projection matrix from near/far planes and the horizontal and
// vertical fields of view (radians).
D3DMATRIX ProjectionMatrix(float fNear, float fFar, float fFovH, float fFovV);   // 0x5182b0
D3DMATRIX IdentityMatrix();                                             // 0x518260
D3DMATRIX TranslateMatrix(const float fX, const float fY, const float fZ);      // 0x5185d0
D3DMATRIX ScaleMatrix(const float fScale);                              // 0x518640
D3DMATRIX MultiplyMatrix(const D3DMATRIX& rsA, const D3DMATRIX& rsB);   // 0x5186b0
// Builds a view matrix from the position, two of the axes and a roll (radians).
D3DMATRIX ViewMatrix(const D3DVECTOR& rvFrom, const D3DVECTOR& rvDir, const D3DVECTOR& rvRight, const float fRoll);   // 0x518350

// Texture stage state cache (0x2c bytes): the device's defaults and what
// differs from them now, by stage.
class CDxStageStates
{
public:
    CDxStageStates();                                     // 0x55ec60
    void Init(IDirect3DDevice7* pDevice);                 // 0x55ec90
    // a stage back to the defaults
    void Reset(DWORD dwStage);                            // 0x55eca0
    // every state of a list; with bReset, states set before that are not in it
    // go back to their defaults. Returns the number of changes.
    int  SetAll(DWORD dwStage, CVarArray<struct SMeshState>* pcStates, bool bReset);   // 0x55ed30
    // true when that changed something
    BOOL Set(DWORD dwStage, D3DTEXTURESTAGESTATETYPE eType, DWORD dwValue);   // 0x55f020
    // the states for an ordinary texture, as a list
    static void MakeList(CVarArray<struct SMeshState>* pcStates, bool bModulate, bool bLinear, bool bMip, bool bWrap);   // 0x55f180
    // the states for a stage that only shows the diffuse color
    static void MakePlainList(CVarArray<struct SMeshState>* pcStates, bool bAlpha);    // 0x55f620
    // an ordinary texture, at once
    void SetModulate(DWORD dwStage);                      // 0x55f7a0
    void ReadDefaults();                                  // 0x55f900

    int FindChanged(DWORD dwStage, DWORD dwType);
    // the state as it is now, or its default (needs GfxMesh.hpp; placeholder name)
    bool Get(DWORD dwStage, DWORD dwType, DWORD* pdwValue);

    IDirect3DDevice7* m_pDevice;
    CVarArray<CVarArray<struct SMeshState> > m_cDefaults; // +0x04 by stage
    CVarArray<CVarArray<struct SMeshState> > m_cChanged;  // +0x18 by stage
};

// Render state cache (0x2c bytes): the device's defaults and what differs
// from them now.
class CDxRenderStates
{
public:
    CDxRenderStates();                                    // 0x53e9f0
    void Init(IDirect3DDevice7* pDevice);                 // 0x53ea20
    // a new default, which is set at once
    void SetDefault(D3DRENDERSTATETYPE eState, DWORD dwValue);    // 0x53eab0
    // everything back to the defaults
    void Reset();                                         // 0x53eaf0
    // the states for blending and the alpha test, as a list
    static void MakeList(CVarArray<struct SMeshState>* pcStates, bool bBlend, bool bAdd, float fAlphaRef);   // 0x53eb60
    // every state of a list; with bReset, states set before that are not in it
    // go back to their defaults. Returns the number of changes.
    int  SetAll(CVarArray<struct SMeshState>* pcStates, bool bReset);   // 0x53ed70
    void Set(D3DRENDERSTATETYPE eState, DWORD dwValue);   // 0x53eff0
    void ReadDefaults();                                  // 0x53f110

    IDirect3DDevice7* m_pDevice;
    CVarArray<struct SMeshState> m_cDefaults;       // +0x04 by state
    CVarArray<struct SMeshState> m_cChanged;        // +0x18
};

// The Direct3D devices found by EnumDevices.
struct SDx3DDeviceEnum
{
    SDx3DDeviceEnum()
    {
        cDescArray.SetSimpleCopy(true);
        m_iHal = -1;
    }
    void Reset()
    {
        cDescArray.Remove(-1, -1);
        m_iHal = -1;
    }

    int m_iHal;                                 // +0x00 the hardware one, or -1
    CVarArray<D3DDEVICEDESC7> cDescArray; // +0x04 (original name)
};

class CDx3DSurface
{
public:
    CDx3DSurface();                                         // 0x518750
    ~CDx3DSurface();                                        // 0x5188e0
    // makes the device and its Z-buffer, to draw on pcTarget or else on a
    // surface of its own as large as the rectangle
    void Create(SRect rc, CDxSurface* pcTarget);             // 0x518ae0
    void Destroy();                                         // 0x518a50
    void FreeBackBuffer()
    {
        if (m_pBackBuffer)
        {
            m_pBackBuffer->Free();
            delete m_pBackBuffer;
            m_pBackBuffer = NULL;
        }
    }
    void FreeTarget()
    {
        if (m_bOwnTarget && m_pTarget)
        {
            m_pTarget->Free();
            delete m_pTarget;
            m_pTarget = NULL;
        }
    }
    void FreeAll()
    {
        FreeBackBuffer();
        FreeTarget();
        if (m_piD3D)
        {
            m_piD3D->Release();
            m_piD3D = NULL;
        }
    }
    static HRESULT CALLBACK EnumDevice(LPSTR pcDesc, LPSTR pcName, LPD3DDEVICEDESC7 psDesc, LPVOID pArg);   // 0x5191e0
    void ResetTargets();                                    // 0x518ab0
    int  Present(CDxSurface* pDest, int iX, int iY);  // 0x519570
    void SetPosition(int iX, int iY);                       // 0x5193a0
    void SetFov(float fFov);                                // 0x5193c0
    void SetClip(float fNear, float fFar);                  // 0x5193e0
    void SetSize(int iWidth, int iHeight, bool bUpdate);    // 0x519400
    void SetProjection(float fFov, float fNear, float fFar, bool bForce);   // 0x519460
    IDirect3D7* GetD3D() { return m_piD3D; }
    IDirect3DDevice7* GetDevice() { return m_pDevice; }
    float GetViewDist() { return m_fViewDist; }

    CDxSurface*          m_pBackBuffer;   // +0x000 always owned
    CDxSurface*          m_pTarget;       // +0x004 nothing is projected until this is set
    bool                 m_bOwnTarget;    // +0x008
    IDirect3D7*          m_piD3D;         // +0x00c
    IDirect3DDevice7*  m_pDevice;           // +0x010
    SDx3DDeviceEnum    m_sDeviceEnum;       // +0x014 (original name)
    D3DDEVICEDESC7     m_sCaps;             // +0x02c of the device in use
    D3DDEVICEDESC7*    m_psHal;             // +0x118 the hardware's, NULL without
    DWORD              m_dwRenderDepths;    // +0x11c DDBD_ flags
    DWORD              m_dwZDepths;         // +0x120
    int                m_iX;                // +0x124 client-area origin on screen
    int                m_iY;                // +0x128
    int                m_iWidth;            // +0x12c
    int                m_iHeight;           // +0x130
    float              m_fFov;              // +0x134 horizontal field of view (radians)
    float              m_fViewDist;         // +0x138 distance to the projection plane, in pixels
    float              m_fNear;             // +0x13c
    float              m_fFar;              // +0x140
    D3DMATRIX          m_mProjection;       // +0x144
    bool               m_bUnk184;           // +0x184
    CDxStageStates     m_cStageStates;      // +0x188 
    CDxRenderStates    m_cRenderStates;     // +0x1b4
};

#endif
