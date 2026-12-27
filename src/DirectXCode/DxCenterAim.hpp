// The sight in the middle of the screen, with the warnings of missiles and
// ships around it (original: D:\dv\aoa\src\DirectXCode\DxCenterAim.cpp,
// 0x522b70-0x523ecf). Placeholder names, except CDxCenterAim and
// m_cLockTexView.
#ifndef DXCENTERAIM_HPP
#define DXCENTERAIM_HPP

#include "Point.hpp"
#include "PtrDList.hpp"
#include "Rect.hpp"
#include "Dx7Api.hpp"

class CGameShip;
class CPlayer;

// The game tells it what threatens the own ship.
// VTABLE: AOA_2_8_0 0x59f15c
class CWarningNotify
{
public:
    CWarningNotify() { m_pcSelf = NULL; }
    // a missile was fired at the own ship
    virtual void OnMissile(CGameShip* pcMissile, DWORD dwTime) {}       // slot 0
    virtual void OnShipGone(CGameShip* pcShip) {}                       // slot 1
    // a ship came within warning range of the own ship
    virtual void OnShipInRange(CGameShip* pcShip) {}                    // slot 2

    CPlayer* m_pcSelf;                    // +0x04
};

// VTABLE: AOA_2_8_0 0x59f13c CWarningNotify
// VTABLE: AOA_2_8_0 0x59f148 CDxTexView
class CDxCenterAim : public CDxTexView, public CWarningNotify               // 0x2fc bytes
{
public:
    enum { MAX_WARNINGS = 4 };

    // one of the lights around the sight
    struct SWarning
    {
        SWarning()
        {
            m_pcShip = NULL;
            m_bLit = false;
            SetPoint(m_ptDest, 0, 0);
            m_dwTime = 0;
            m_uBlink = 0;
        }
        // the light when it is off is beside it in the picture
        void GetOffRect(SRect* prc)
        {
            prc->SetArea(m_ptDest.x, m_ptDest.y, m_rcLit.GetWidth(), m_rcLit.GetHeight());
        }

        SRect        m_rcLit;               // +0x00 in the picture
        POINT        m_ptDest;              // +0x10 in the texture
        CGameShip*   m_pcShip;              // +0x18 what it warns of
        DWORD        m_dwTime;              // +0x1c
        unsigned int m_uBlink;              // +0x20 it goes off once in 2 to the power of this
        bool         m_bLit;                // +0x24
    };

    CDxCenterAim();                                                     // 0x522b70
    // implicit dtor (0x522c70)
    virtual void OnRestore();                                           // 0x523570 draws the sight again

    void Setup(CDx3DSurface* pc3D);                                     // 0x522e00
    void Update();                                                      // 0x523660
    void Draw(IDirect3DDevice7* piDevice);                              // 0x5238e0

    virtual void OnMissile(CGameShip* pcMissile, DWORD dwTime);         // 0x5239a0
    virtual void OnShipGone(CGameShip* pcShip);                         // 0x523a30
    virtual void OnShipInRange(CGameShip* pcShip);                      // 0x523b70

    CGfxList        m_cAimMesh;             // +0x060
    CGfxList        m_cLockMesh;            // +0x0c8
    CDxTexView          m_cLockTexView;         // +0x130
    POINT           m_ptLock;               // +0x188 in the texture
    SRect           m_rcLock;               // +0x190 in the picture
    SWarning        m_asMissiles[MAX_WARNINGS]; // +0x1a0
    SWarning        m_asShips[MAX_WARNINGS];    // +0x240 two in front, two behind
    DWORD           m_dwImage;              // +0x2e0
    DWORD           m_dwUnk2e4;
    CDx3DSurface*   m_pc3D;                 // +0x2e8
    CPtrDataList<CGameShip> m_cWaiting;     // +0x2ec missiles without a light

private:
    int AddMissile(CGameShip* pcMissile, DWORD dwTime);
};

#endif
