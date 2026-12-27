// The round heat gauges of the guns, on the left of the screen (original:
// D:\dv\aoa\src\DirectXCode\DxGunHeatDisplay.cpp). Placeholder names.
#ifndef DXGUNHEATDISPLAY_HPP
#define DXGUNHEATDISPLAY_HPP

#include "DxFVF.hpp"
#include "GfxWinBase.hpp"
#include "LinkList.hpp"
#include "LifeLinker.hpp"

class CGunSystemData;
class CShipSystemManager;

// The gauge of one gun: a disc for the heat with a ring around it for the
// charge, and the gun's grade beside it.
class CDxGunHeat                                    // 0x138 bytes
{
public:
    CDxGunHeat();                               // 0x530630
    ~CDxGunHeat();                              // 0x530770
    void Build();                               // 0x5308b0
    void SetPos(float fX, float fY);            // 0x530b60 of the center
    void Update(CGunSystemData* pcGun);         // 0x530fb0
    float GetRadius() const { return m_fInner + m_fGap + m_fWidth; }
    // where the grade is written, to the right of the ring
    POINT GetTextPos() const
    {
        POINT ptText;
        ptText.x = (int)(GetRadius() + m_vPos.x + 2.0f);
        ptText.y = (int)m_vPos.y - 4;
        return ptText;
    }
    void Draw(IDirect3DDevice7* piDevice)
    {
        m_cDisc.Draw(piDevice, 0);
        m_cRing.Draw(piDevice, 0);
    }

private:
    CGfxList  m_cDisc;                      // +0x00
    CGfxList  m_cRing;                      // +0x68
    CVector   m_vPos;                       // +0xd0
    float     m_fInner;                     // +0xdc radius of the disc
    float     m_fGap;                       // +0xe0 between the disc and the ring
    float     m_fWidth;                     // +0xe4 of the ring
    int       m_iSegments;                  // +0xe8
    SGfxColor m_sColor;                     // +0xec
    // a quarter of each circle, from the center
    CVarArray<CVector> m_cOuterEdge;        // +0xf0 of the ring
    CVarArray<CVector> m_cDiscEdge;         // +0x104
    CVarArray<CVector> m_cInnerEdge;        // +0x118 of the ring
    int       m_iHeat;                      // +0x12c that is shown
    int       m_iCharge;                    // +0x130 that is shown, -2 without a gun
    DWORD     m_dwText;                     // +0x134
};

// VTABLE: AOA_2_8_0 0x59f2bc CLifeLinker
// VTABLE: AOA_2_8_0 0x59f2cc CGfxWinBase
class CDxGunHeatDisplay : public CGfxWinBase, public CLifeLinker    // 0x160 bytes
{
public:
    CDxGunHeatDisplay();                                        // 0x52fd60
    // implicit dtor (0x52fe50)
    virtual bool DrawBackground();                                  // slot 4 0x4ed540
    virtual bool ClearDirty();                                        // slot 5 0x4ea110
    virtual bool MoveTo(int iX, int iY, bool bRedraw);          // 0x530110
    // the ship went away
    virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast);   // 0x530050
    // shows the guns of a ship
    void SetSystems(CShipSystemManager* pcSceneObj);                  // 0x530220
    void UpdateGauges();                                        // 0x530500
    void DrawGauges(IDirect3DDevice7* piDevice);                // 0x530560

private:
    void PlaceGauges();

    CShipSystemManager* m_pcSystems;              // +0x14c
    CLinkIDList<CDxGunHeat> m_cGauges;      // +0x150 one for each gun
};

#endif
