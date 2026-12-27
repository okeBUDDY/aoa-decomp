// The shots in flight, as glowing tips with a trail (original:
// D:\dv\aoa\src\DirectXCode\DxGunshot.cpp, 0x531700-0x53307a). Placeholder
// names, except m_pcTarget, SInfo's m_fDistFromSelf and the file's.
#ifndef DXGUNSHOT_HPP
#define DXGUNSHOT_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"

class CGunshot;
class CGameShip;
class CDx3DSurface;
template <class T, class ID> class CLinkIDNode;     // LinkList.hpp

// VTABLE: AOA_2_8_0 0x59f360
class CDxGunshot : public CDxTexView                    // 0x78 bytes
{
public:
    // how one shot looks from the own ship
    struct SInfo
    {
        CVector   vDir;                 // +0x00 to the shot, one long
        CVector   vAxis;                // +0x0c where the own ship points
        float     fDistFromSelf;        // +0x18
        float     fCos;                 // +0x1c of the angle between the two
        float     fAhead;               // +0x20 how far ahead of the own ship
        float     fWidth;               // +0x24
        float     fLength;              // +0x28
        float     fTrailTime;           // +0x2c in seconds
        DWORD     dwColor;              // +0x30
        DWORD     dwEndColor;           // +0x34
        DWORD     dwLineColor;          // +0x38 for a shot that is too small for more than a line
        DWORD     dwLineEndColor;       // +0x3c
        SGfxColor sColor;               // +0x40
    };

    CDxGunshot();                                       // 0x531700
    virtual ~CDxGunshot();                              // 0x531800
    void SetTarget(CDx3DSurface* pcTarget);             // 0x531880
    // puts the shots that can be seen in the lists
    void Update(CGameShip* pcSelf, CLinkIDNode<CGunshot, unsigned int>* pcNode, CDx7Api::SView* psView);   // 0x5318c0
    // a trail of shrinking squares
    void AddBlobs(CGameShip* pcSelf, CGunshot* pcShot, SInfo* psInfo, CDx7Api::SView* psView);     // 0x531c60
    // a tip and a beam
    void AddBeam(CGameShip* pcSelf, CGunshot* pcShot, SInfo* psInfo, CDx7Api::SView* psView);      // 0x5322f0
    void Draw(IDirect3DDevice7* piDevice);              // 0x532f60

    enum
    {
        ceListLines = 0,
        ceListUnk1  = 1,
        ceListQuads = 2,
        ceListCount = 3
    };

    CDx3DSurface*       m_pcTarget;     // +0x58
    CVarArray<CGfxList> m_cLists;       // +0x5c
    DWORD               m_dwUnk70;      // +0x70
    DWORD               m_dwUnk74;      // +0x74
};

#endif
