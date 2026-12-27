// The shots in flight, as glowing tips with a trail (original:
// D:\dv\aoa\src\DirectXCode\DxGunshot.cpp, 0x531700-0x53307A). The original's
// names here: m_pcTarget, SInfo's fDistFromSelf and the file's.
#ifndef DXGUNSHOT_HPP
#define DXGUNSHOT_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"

class CGunshotItem;
class CGameShip;
class CDx3DSurface;
template <class T, class ID>
class CLinkIDNode;  // LinkList.hpp

// VTABLE: AOA_2_8_0 0x59F360
class CDxGunshot : public CDxTexView  // 0x78 bytes
{
 public:
  // how one shot looks from the own ship
  struct SInfo {
    CVector vDir;         // +0x00 to the shot, one long
    CVector vAxis;        // +0x0C where the own ship points
    float fDistFromSelf;  // +0x18
    float fCos;           // +0x1C of the angle between the two
    float fAhead;         // +0x20 how far ahead of the own ship
    float fWidth;         // +0x24
    float fLength;        // +0x28
    float fTrailTime;     // +0x2C in seconds
    DWORD dwColor;        // +0x30
    DWORD dwEndColor;     // +0x34
    // +0x38 for a shot that is too small for more than a line
    DWORD dwLineColor;
    DWORD dwLineEndColor;  // +0x3C
    SGfxColor sColor;      // +0x40
  };

  CDxGunshot();                            // 0x531700
  virtual ~CDxGunshot();                   // 0x531800
  void SetTarget(CDx3DSurface* pcTarget);  // 0x531880
  // puts the shots that can be seen in the lists
  void Update(CGameShip* pcSelf,
              CLinkIDNode<CGunshotItem, unsigned int>* pcNode,
              CDx7Api::SView* psView);  // 0x5318C0
  // a trail of shrinking squares
  void AddBlobs(CGameShip* pcSelf, CGunshotItem* pcShot, SInfo* psInfo,
                CDx7Api::SView* psView);  // 0x531C60
  // a tip and a beam
  void AddBeam(CGameShip* pcSelf, CGunshotItem* pcShot, SInfo* psInfo,
               CDx7Api::SView* psView);   // 0x5322F0
  void Draw(IDirect3DDevice7* piDevice);  // 0x532F60

  enum { ceListLines = 0, ceListUnused = 1, ceListQuads = 2, ceListCount = 3 };

  CDx3DSurface* m_pcTarget;      // +0x58
  CVarArray<CGfxList> m_cLists;  // +0x5C
  DWORD m_dwUnusedA;             // +0x70
  DWORD m_dwUnusedB;             // +0x74
};

#endif
