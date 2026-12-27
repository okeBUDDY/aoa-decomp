// The window that says which guns fire together (original:
// D:\dv\aoa\src\AoAClientCode\AoA_WeaponGroup.cpp, 0x420870-0x4224ef, vtable
// 0x5945b8). CWeaponGroupDisp, LinkToObject, m_pcImgFrame and m_pcImgGunA are
// the original's names, the others are placeholders.
#ifndef AOA_WEAPONGROUP_HPP
#define AOA_WEAPONGROUP_HPP

#include "VarArray.hpp"
#include "GfxColor.hpp"
#include "WinMgr.hpp"
#include "GfxWinBtn.hpp"
#include "GfxWinTable.hpp"
#include "DxSurface.hpp"
#include "AoA_DamageDisp.hpp"
#include "GunSystemData.hpp"

class CKeyMgr;

// VTABLE: AOA_2_8_0 0x594558 CShipSystemsView
// VTABLE: AOA_2_8_0 0x59457c IGfxTableNotify
// VTABLE: AOA_2_8_0 0x594598 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x5945a8 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x5945b8 CGfxWinBase
class CWeaponGroupDisp : public CGfxWinBase, public IGfxBtnListener, public IGfxBtnDrawNotify,
    public IGfxTableNotify, public CShipSystemsView             // 0xa70 bytes
{
public:
    CWeaponGroupDisp();                                         // 0x420870
    virtual bool DrawBackground();                              // slot 4 0x421a50 draws the frame
    virtual bool ClearDirty();                                  // slot 5 0x4221a0
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x421880
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x421060
    virtual void SetSurface(unsigned long dwArg);               // slot 33 0x4215e0

    // IGfxBtnListener
    virtual void OnPress(unsigned long dwTag);                  // 0x422260
    virtual void OnRelease(unsigned long dwTag);                // 0x422310
    // IGfxBtnDrawNotify
    virtual void OnDrawState0(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x4223c0
    virtual void OnDrawState1(unsigned long dwTag, CGfxWinSurface* pcSurface, SRect* prcClient);   // 0x4223c0
    // IGfxTableNotify
    virtual void OnSelect(unsigned long dwTag, int iRow, unsigned long dwData);     // 0x4221b0
    // CShipSystemsView
    virtual void OnValue(int iValue);                           // 0x422450

    void LinkToObject(CGameShip* pcObject);                     // 0x420d60
    void SetKeys(CKeyMgr* pcKeyMgr);                            // 0x4215b0
    void DrawGuns();                                            // 0x421cf0 their wires and names
    void SelectGroup(int iGroup);                               // 0x4223e0
    void SetGroup(int iGroup);                                  // 0x422400

    CDxSurface* GetImgFrame() const { return m_pcImgFrame; }
    CShipSystemManager* GetSystems() { return (CShipSystemManager*)m_pcObject->m_pcSceneObj; }
    CGunSystemData* GetGun(unsigned int uGun)
    {
        return (CGunSystemData*)GetSystems()->GetSystem(ceSystemGun, uGun);
    }
    void UpdateMinSize()
    {
        if (m_pcImgFrame)
        {
            int iWidth = 0;
            if (m_iGuns)
                iWidth = m_iGuns * m_iGunWidth - m_rcInner.GetWidth() + m_rcWin.GetWidth();
            if (iWidth < (int)m_pcImgFrame->GetSurfWidth())
                iWidth = m_pcImgFrame->GetSurfWidth();
            int iHeight = m_iTopHeight + 20;
            if (iHeight < (int)m_pcImgFrame->GetSurfHeight())
                iHeight = m_pcImgFrame->GetSurfHeight();
            SetMinSize(iWidth, iHeight);
        }
    }
    static CGunSystemData* GetGun(CShipSystemManager* pcSystems, unsigned int uGun)
    {
        return (CGunSystemData*)pcSystems->GetSystem(ceSystemGun, uGun);
    }
    void SetGunOn(int i, bool bOn)
    {
        if (bOn)
            m_cBtns[i].Press();
        else
            m_cBtns[i].Release();
    }
    void SetGunSize(int iWidth, int iHeight)
    {
        m_iGunWidth = iWidth;
        m_iGunHeight = iHeight;
    }
    // the buttons show which guns are in a group
    void UpdateBtns(int iGroup)
    {
        if (m_pcObject)
        {
            CShipSystemManager* pcSystems = GetSystems();
            for (int i = 0; i < m_iGuns; i++)
            {
                CGunSystemData* pcGun = GetGun(pcSystems, i);
                SetGunOn(i, pcGun && pcGun->HasGun(iGroup));
            }
        }
    }
    // the same for the group just picked (the exe expands less of this copy)
    void ShowGroupGuns(int iGroup)
    {
        if (m_pcObject)
        {
            CShipSystemManager* pcSystems = GetSystems();
            for (int i = 0; i < m_iGuns; i++)
            {
                CGunSystemData* pcGun = GetGun(pcSystems, i);
                if (pcGun && pcGun->HasGun(iGroup))
                    m_cBtns[i].Press();
                else
                    m_cBtns[i].Release();
            }
        }
    }
    // a part of the picture at a place on pcSurface
    void DrawPart(CDxSurface* pcSurface, int iX, int iY, SRect& rrcPart)
    {
        POINT pt;
        pt.x = iX;
        pt.y = iY;
        m_pcImgFrame->Blit(pcSurface, &pt, &rrcPart);
    }

    int                     m_iGapTop;          // +0x148 above the buttons
    int                     m_iGapBottom;       // +0x14c below them, for the names
    int                     m_iTopHeight;       // +0x150 of the part above the table
    int                     m_iTableHeight;     // +0x154
    int                     m_iUnk158;          // +0x158
    int                     m_iGuns;            // +0x15c
    int                     m_iGunWidth;        // +0x160 of a gun's picture
    int                     m_iGunHeight;       // +0x164
    bool                    m_bReady;           // +0x168
    CGfxWinTable            m_cTable;           // +0x16c the groups
    CDxSurface*             m_pcImgFrame;       // +0x984
    CDxSurface*             m_pcImgGunA;        // +0x988
    CVarArray<CGfxWinBtn>   m_cBtns;            // +0x98c one for each gun
    SGfxPackedColor         m_sOnColor;         // +0x9a0 of guns in the group
    SGfxPackedColor         m_sOffColor;        // +0x9a8
    SGfxPackedColor         m_sWireColor;       // +0x9b0
    SGfxPackedColor         m_sGroundColor;     // +0x9b8
    SRect                   m_rcGround;         // +0x9c0 on the window
    SRect                   m_rcInner;          // +0x9d0 on the window
    SRect                   m_rcTable;          // +0x9e0 on the window
    SRect                   m_rcScroll;         // +0x9f0 on the window
    SRect                   m_rcUnka00;         // +0xa00
    POINT                   m_sTitlePos;        // +0xa10
    // parts of the picture
    SRect                   m_rcTitle;          // +0xa18
    SRect                   m_rcTopLeft;        // +0xa28
    SRect                   m_rcTopRight;       // +0xa38
    SRect                   m_rcBottomLeft;     // +0xa48
    SRect                   m_rcBottomRight;    // +0xa58
    CGameShip*              m_pcObject;         // +0xa68
    CKeyMgr*                m_pcKeyMgr;         // +0xa6c
};

typedef char CWeaponGroupDispSizeCheck[sizeof(CWeaponGroupDisp) == 0xa70 ? 1 : -1];

#endif
