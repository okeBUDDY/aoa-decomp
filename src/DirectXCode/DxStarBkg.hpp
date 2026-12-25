// The stars behind everything (original: D:\dv\aoa\src\DirectXCode\DxStarBkg.cpp,
// 0x548380-0x54865d).
#ifndef DXSTARBKG_HPP
#define DXSTARBKG_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"

class CDx3DSurface;

class CDxStarmap                                    // 0x1c bytes
{
public:
    // one star (16 bytes)
    struct SStar
    {
        CVector m_vPos;                 // +0x00
        DWORD   m_dwColor;              // +0x0c
    };

    CDxStarmap();                                   // 0x548380
    ~CDxStarmap();                                  // 0x548450
    void SetTarget(CDx3DSurface* pcTarget);         // 0x548490
    void Draw(IDirect3DDevice7* piDevice);          // 0x5484d0
    void SetStars(CVarArray<SStar>& cStarList);     // 0x548580

    enum
    {
        ceListStars = 0,
        ceListUnk1  = 1,
        ceListQuads = 2,
        ceListCount = 3
    };

    CDx3DSurface*       m_pcTarget;     // +0x00
    int                 m_iStarCount;   // +0x04
    CVarArray<CGfxList> m_cLists;       // +0x08
};

typedef char CDxStarmapSizeCheck[sizeof(CDxStarmap) == 0x1c && sizeof(CDxStarmap::SStar) == 0x10 ? 1 : -1];

#endif
