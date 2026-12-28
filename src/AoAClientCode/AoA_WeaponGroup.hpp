// The window that says which guns fire together (original:
// D:\dv\aoa\src\AoAClientCode\AoA_WeaponGroup.cpp, 0x420870-0x4224EF, vtable
// 0x5945B8). CWeaponGroupDisp, LinkToObject, m_pcImgFrame and m_pcImgGunA are
// the original's names.
#ifndef AOA_WEAPONGROUP_HPP
#define AOA_WEAPONGROUP_HPP

#include "AoA_DamageDisp.hpp"
#include "DxSurface.hpp"
#include "GfxColor.hpp"
#include "GfxWinBtn.hpp"
#include "GfxWinTable.hpp"
#include "GunSystemData.hpp"
#include "VarArray.hpp"
#include "WinMgr.hpp"

#define WEAPONGROUP_LIST_MIN_HEIGHT 20  // below the guns

class CKeyMgr;

// VTABLE: AOA_2_8_0 0x594558 CShipSystemsView
// VTABLE: AOA_2_8_0 0x59457C IGfxTableNotify
// VTABLE: AOA_2_8_0 0x594598 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x5945A8 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x5945B8 CGfxWinBase
class CWeaponGroupDisp : public CGfxWinBase,
                         public IGfxBtnListener,
                         public IGfxBtnDrawNotify,
                         public IGfxTableNotify,
                         public CShipSystemsView  // 0xA70 bytes
{
 public:
  CWeaponGroupDisp();             // 0x420870
  virtual bool DrawBackground();  // slot 4 0x421A50 draws the frame
  virtual bool DrawContent();     // slot 5 0x4221A0
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bForce);                 // slot 15 0x421880
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x421060
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x4215E0

  // IGfxBtnListener
  virtual void OnPress(unsigned long dwTag);    // 0x422260
  virtual void OnRelease(unsigned long dwTag);  // 0x422310
  // IGfxBtnDrawNotify
  virtual void OnDrawBtnDown(unsigned long dwTag, CGfxWinSurface* pcSurface,
                             SRect* prcClient);  // 0x4223C0
  virtual void OnDrawBtnUp(unsigned long dwTag, CGfxWinSurface* pcSurface,
                           SRect* prcClient);  // 0x4223C0
  // IGfxTableNotify
  virtual void OnSelect(unsigned long dwTag, int iRow,
                        unsigned long dwData);  // 0x4221B0
  // CShipSystemsView
  virtual void OnGunGroup(int iGroup);  // 0x422450

  void LinkToObject(CGameShip* pcObject);  // 0x420D60
  void SetKeys(CKeyMgr* pcKeyMgr);         // 0x4215B0
  void DrawGuns();                         // 0x421CF0 their wires and names
  void SelectGroup(int iGroup);            // 0x4223E0
  void SetGroup(int iGroup);               // 0x422400

  CDxSurface* GetImgFrame() const { return m_pcImgFrame; }
  CShipSystemManager* GetSystems() {
    return (CShipSystemManager*)m_pcShip->m_pcSceneObj;
  }
  CGunSystemData* GetGun(unsigned int uGun) {
    return (CGunSystemData*)GetSystems()->GetSystem(ceSystemGun, uGun);
  }
  void UpdateMinSize() {
    if (m_pcImgFrame) {
      int iWidth = 0;
      if (m_lWeapCount)
        iWidth = m_lWeapCount * m_iGunWidth - m_rcInner.GetWidth() +
                 m_rcWin.GetWidth();
      if (iWidth < (int)m_pcImgFrame->GetSurfWidth())
        iWidth = m_pcImgFrame->GetSurfWidth();
      int iHeight = m_iTopHeight + WEAPONGROUP_LIST_MIN_HEIGHT;
      if (iHeight < (int)m_pcImgFrame->GetSurfHeight())
        iHeight = m_pcImgFrame->GetSurfHeight();
      SetMinSize(iWidth, iHeight);
    }
  }
  static CGunSystemData* GetGun(CShipSystemManager* pcSystems,
                                unsigned int uGun) {
    return (CGunSystemData*)pcSystems->GetSystem(ceSystemGun, uGun);
  }
  void SetGunOn(int i, bool bOn) {
    if (bOn)
      m_cBtnArray[i].Press();
    else
      m_cBtnArray[i].Release();
  }
  void SetGunSize(int iWidth, int iHeight) {
    m_iGunWidth = iWidth;
    m_iGunHeight = iHeight;
  }
  // the buttons show which guns are in a group
  void UpdateBtns(int iGroup) {
    if (m_pcShip) {
      CShipSystemManager* pcSystems = GetSystems();
      for (int i = 0; i < m_lWeapCount; i++) {
        CGunSystemData* pcGun = GetGun(pcSystems, i);
        SetGunOn(i, pcGun && pcGun->IsInGroup(iGroup));
      }
    }
  }
  // the same for the group just picked (the exe expands less of this copy)
  void ShowGroupGuns(int iGroup) {
    if (m_pcShip) {
      CShipSystemManager* pcSystems = GetSystems();
      for (int i = 0; i < m_lWeapCount; i++) {
        CGunSystemData* pcGun = GetGun(pcSystems, i);
        if (pcGun && pcGun->IsInGroup(iGroup))
          m_cBtnArray[i].Press();
        else
          m_cBtnArray[i].Release();
      }
    }
  }

  int m_iGapTop;                      // +0x148 above the buttons
  int m_iGapBottom;                   // +0x14C below them, for the names
  int m_iTopHeight;                   // +0x150 of the part above the table
  int m_iTableHeight;                 // +0x154
  int m_iUnusedMargin;                // +0x158
  int m_lWeapCount;                   // +0x15C
  int m_iGunWidth;                    // +0x160 of a gun's picture
  int m_iGunHeight;                   // +0x164
  bool m_bReady;                      // +0x168
  CGfxWinTable m_cTable;              // +0x16C the groups
  CDxSurface* m_pcImgFrame;           // +0x984
  CDxSurface* m_pcImgGunA;            // +0x988
  CVarArray<CGfxWinBtn> m_cBtnArray;  // +0x98C one for each gun
  SGfxPackedColor m_sOnColor;         // +0x9A0 of guns in the group
  SGfxPackedColor m_sOffColor;        // +0x9A8
  SGfxPackedColor m_sWireColor;       // +0x9B0
  SGfxPackedColor m_sGroundColor;     // +0x9B8
  SRect m_rcGround;                   // +0x9C0 on the window
  SRect m_rcInner;                    // +0x9D0 on the window
  SRect m_rcTable;                    // +0x9E0 on the window
  SRect m_rcScroll;                   // +0x9F0 on the window
  SRect m_rcUnused;                   // +0xA00
  POINT m_sTitlePos;                  // +0xA10
  // parts of the picture
  SRect m_rcTitle;        // +0xA18
  SRect m_rcTopLeft;      // +0xA28
  SRect m_rcTopRight;     // +0xA38
  SRect m_rcBottomLeft;   // +0xA48
  SRect m_rcBottomRight;  // +0xA58
  CGameShip* m_pcShip;    // +0xA68
  CKeyMgr* m_pcKeyMgr;    // +0xA6C
};

typedef char
    CWeaponGroupDispSizeCheck[sizeof(CWeaponGroupDisp) == 0xA70u ? 1 : -1];

#endif
