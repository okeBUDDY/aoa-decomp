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

// Texture stage state cache (Set 0x55f020).
class CDxStageStates
{
public:
    void Set(DWORD dwStage, D3DTEXTURESTAGESTATETYPE eType, DWORD dwValue);   // 0x55f020
    // every state of a list; with bReset, states set before that are not in it
    // go back to their defaults
    void SetAll(DWORD dwStage, CVarArray<struct SMeshState>* pcStates, bool bReset);   // 0x55ed30
};

class CDx3DSurface
{
public:
    void Destroy();                                         // 0x518a50
    void ResetTargets();                                    // 0x518ab0
    int  Present(CDxSurface* pDest, int iArg1, int iArg2);  // 0x519570
    void SetPosition(int iX, int iY);                       // 0x5193a0
    void SetFov(float fFov);                                // 0x5193c0
    void SetClip(float fNear, float fFar);                  // 0x5193e0
    void SetSize(int iWidth, int iHeight, bool bUpdate);    // 0x519400
    void SetProjection(float fFov, float fNear, float fFar, bool bForce);   // 0x519460
    float GetViewDist() { return m_fViewDist; }

    CDxSurface*          m_pBackBuffer;   // +0x000 always owned
    CDxSurface*          m_pTarget;       // +0x004 nothing is projected until this is set
    bool                 m_bOwnTarget;    // +0x008
    IDirectDrawSurface7* m_pZBuffer;      // +0x00c
    IDirect3DDevice7*  m_pDevice;           // +0x010
    BYTE               m_abUnrecovered[0x110];  // +0x014
    int                m_iX;                // +0x124 client-area origin on screen
    int                m_iY;                // +0x128
    int                m_iWidth;            // +0x12c
    int                m_iHeight;           // +0x130
    float              m_fFov;              // +0x134 horizontal field of view (radians)
    float              m_fViewDist;         // +0x138 distance to the projection plane, in pixels
    float              m_fNear;             // +0x13c
    float              m_fFar;              // +0x140
    D3DMATRIX          m_mProjection;       // +0x144
    DWORD              m_dwUnk184;          // +0x184
    CDxStageStates     m_cStageStates;      // +0x188 (size not yet known)
};

#endif
