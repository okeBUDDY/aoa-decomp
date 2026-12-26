// Three thousand stars at random places on a sphere (0x47cbe0-0x47d0d0; the
// file's own name is unknown). Placeholder names.
#ifndef STARMAP_HPP
#define STARMAP_HPP

#ifndef D3D_OVERLOADS
#define D3D_OVERLOADS
#endif
#include <d3d.h>
#include "../UtilCode/VarArray.hpp"
#include "../GfxCode/GfxMatrix.hpp"

struct SShipState;                                  // AoAGame.h

// A star; two types, because the places are kept as floats and as whole numbers.
struct SStar
{
    CVector m_vPos;                                 // +0x00
    DWORD m_dwColor;                                // +0x0c
};
struct SStarPoint
{
    SStarPoint() {}
    int   m_iX, m_iY, m_iZ;                         // +0x00
    DWORD m_dwColor;                                // +0x0c
};

class CStarMap                                      // 0x40 bytes
{
public:
    CStarMap() : m_cStars(true), m_cPoints(true)
    {
        m_psState = NULL;
        m_iWidth = 0;
        m_iHeight = 0;
        m_iCenterX = 0;
        m_iCenterY = 0;
        m_fViewDist = 0;
    }
    void SetSize(int iWidth, int iHeight);          // 0x47cbe0
    void MakeStars();                               // 0x47cc10
    void SetViewDist(float fDist) { m_fViewDist = fDist; }
    void SetViewer(SShipState* psState) { m_psState = psState; }

    float                       m_fViewDist;        // +0x00
    CVarArray<SStar>            m_cStars;           // +0x04
    CVarArray<SStarPoint>       m_cPoints;          // +0x18
    int                         m_iWidth;           // +0x2c
    int                         m_iHeight;          // +0x30
    int                         m_iCenterX;         // +0x34
    int                         m_iCenterY;         // +0x38
    SShipState*                 m_psState;          // +0x3c the viewer's
};

#endif
