// The sight in the middle of the screen, with the warnings of missiles and
// ships around it (original: D:\dv\aoa\src\DirectXCode\DxCenterAim.cpp,
// 0x522B70-0x523ECF). The original's names here: CDxCenterAim and
// m_cLockTexView.
#ifndef DXCENTERAIM_HPP
#define DXCENTERAIM_HPP

#include "Dx7Api.hpp"
#include "Point.hpp"
#include "PtrDList.hpp"
#include "Rect.hpp"

class CGameShip;
class CPlayer;

// The game tells it what threatens the own ship.
// VTABLE: AOA_2_8_0 0x59F15C
class CWarningNotify {
 public:
  CWarningNotify() { m_pcSelf = NULL; }
  // a missile was fired at the own ship
  virtual void OnMissile(CGameShip* pcMissile, DWORD dwTime) {}  // slot 0
  virtual void OnShipGone(CGameShip* pcShip) {}                  // slot 1
  // a ship came within warning range of the own ship
  virtual void OnShipInRange(CGameShip* pcShip) {}  // slot 2

  CPlayer* m_pcSelf;  // +0x04
};

// VTABLE: AOA_2_8_0 0x59F13C CWarningNotify
// VTABLE: AOA_2_8_0 0x59F148 CDxTexView
class CDxCenterAim : public CDxTexView,
                     public CWarningNotify  // 0x2FC bytes
{
 public:
  enum { MAX_WARNINGS = 4 };

  // one of the lights around the sight
  struct SWarning {
    SWarning() {
      m_pcShip = NULL;
      m_bLit = false;
      SetPoint(m_ptDest, 0, 0);
      m_dwTime = 0u;
      m_uBlink = 0u;
    }
    // the light when it is off is beside it in the picture
    void GetOffRect(SRect* prc) {
      prc->SetPosSize(m_ptDest.x, m_ptDest.y, m_rcLit.GetWidth(),
                      m_rcLit.GetHeight());
    }

    SRect m_rcLit;          // +0x00 in the picture
    POINT m_ptDest;         // +0x10 in the texture
    CGameShip* m_pcShip;    // +0x18 what it warns of
    DWORD m_dwTime;         // +0x1C
    unsigned int m_uBlink;  // +0x20 it goes off once in 2 to the power of this
    bool m_bLit;            // +0x24
  };

  CDxCenterAim();  // 0x522B70
  // implicit dtor (0x522C70)
  virtual void OnRestore();  // 0x523570 draws the sight again

  void Setup(CDx3DSurface* pc3D);         // 0x522E00
  void Update();                          // 0x523660
  void Draw(IDirect3DDevice7* piDevice);  // 0x5238E0

  virtual void OnMissile(CGameShip* pcMissile, DWORD dwTime);  // 0x5239A0
  virtual void OnShipGone(CGameShip* pcShip);                  // 0x523A30
  virtual void OnShipInRange(CGameShip* pcShip);               // 0x523B70

  CGfxList m_cAimMesh;                  // +0x060
  CGfxList m_cLockMesh;                 // +0x0C8
  CDxTexView m_cLockTexView;            // +0x130
  POINT m_ptLock;                       // +0x188 in the texture
  SRect m_rcLock;                       // +0x190 in the picture
  SWarning m_asMissiles[MAX_WARNINGS];  // +0x1A0
  SWarning m_asShips[MAX_WARNINGS];     // +0x240 two in front, two behind
  DWORD m_dwImage;                      // +0x2E0
  DWORD m_dwUnused;
  CDx3DSurface* m_pc3D;                // +0x2E8
  CPtrDataList<CGameShip> m_cWaiting;  // +0x2EC missiles without a light

 private:
  int AddMissile(CGameShip* pcMissile, DWORD dwTime);
};

#endif
