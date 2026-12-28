// The navigation map of 2.9.2 (0x523DC0-0x52629D there; the file's name is a
// guess from the class's texts).
#ifndef NAVDISPLAY_HPP
#define NAVDISPLAY_HPP

#ifndef D3D_OVERLOADS
#define D3D_OVERLOADS
#endif
#include <d3d.h>
#include <map>
#include <memory>
#include "DxDynamicMeshMgr.hpp"
#include "DxFVFGroupMgr.hpp"
#include "DxPoster.hpp"
#include "DxWin.hpp"
#include "FighterSelectWin.hpp"
#include "GfxDummy.hpp"
#include "GfxWin.hpp"
#include "RefPtr.hpp"
#include "SceneEntityList.hpp"
#include "VarArray.hpp"

#define NAVMAP_RADIUS 100.0f    // of the map, in its own units
#define NAVMAP_RANGE 500000.0f  // of the world that it shows

// How big the map is, shared by all that stands on it.
// VTABLE: AOA_2_9_2 0x59E7EC
class CNavScale : public CRefCounted  // 0x14 bytes
{
 public:
  CNavScale()
      : m_fRadius(NAVMAP_RADIUS), m_fRange(NAVMAP_RADIUS), m_fScale(1.0f) {}
  void SetRange(float fRange, float fRadius) {
    m_fRange = fRange;
    m_fRadius = fRadius;
    m_fScale = m_fRadius / m_fRange;
  }
  float GetRadius() const { return m_fRadius; }
  void ToMap(CVector& rvPos) const { rvPos *= m_fScale; }

  float m_fRadius;  // +0x08 of the map
  float m_fRange;   // +0x0C of the world
  float m_fScale;   // +0x10 from the world to the map
};

typedef CRefPtr<CNavScale> CNavScalePtr;

// An object on the map: a mesh, a line down to the map's plane and a spot
// where that ends.
// VTABLE: AOA_2_9_2 0x59E7B8
class CNavItem  // 0x28 bytes
{
 public:
  CNavItem();
  virtual ~CNavItem() {}
  void Update(CDx7Api::SView* psView, CFrame* pcFrame);  // 0x523E90

  void Show(bool bShown) {
    for (unsigned int i = 0u; i < m_cQuads.GetCount(); i++)
      if (m_cQuads[i]) m_cQuads[i]->m_bShown = bShown;
    m_pcMesh->m_bOn = bShown;
  }

  CNavScalePtr m_cScale;         // +0x04
  CGameShip* m_pcShip;           // +0x0C
  CVarArray<CDxQuad*> m_cQuads;  // +0x10 by NAVQUAD_..
  CDxDynamicMesh* m_pcMesh;      // +0x24
};

typedef std::map<DWORD, CNavItem> CNavItemMap;  // by the objects' numbers

// The window with a map of the zone. Nothing gets onto it in this build: the
// list of its objects takes none.
// VTABLE: AOA_2_9_2 0x59E7C0
class CNavDisplay : public CGfxWin  // 0x710 bytes
{
 public:
  CNavDisplay();                                     // 0x524260
  virtual ~CNavDisplay();                            // 0x524970
  virtual void OnRestore();                          // slot 3 0x524BF0
  virtual void Update();                             // slot 4 0x524C80
  virtual void Draw();                               // slot 5 0x524E20
  virtual void OnChanged(bool bMoved, bool bSized);  // slot 9 0x5250D0

  // for m_cEntities
  static bool OnValidate(CGameShip* pcShip, void* pvArg);  // 0x5241B0
  static void OnRemoved(CGameShip* pcShip, void* pvArg);   // 0x5241C0

  void CreateBlocks();  // 0x525010
  void LoadImages();    // 0x5251A0
  void CreateGrid();    // 0x5255F0

  // the window's frame and what is inside it, blocks in m_cBlock
  struct SBlocks {
    void Clear() { memset(this, 0, sizeof(*this)); }

    int m_iFrame;
    int m_iInside;
  };
  // where the pictures are in m_pcTex
  struct SImages {
    void Clear() { memset(this, 0, sizeof(*this)); }

    SDxFrameUse* m_psWhite;
    SDxFrameUse* m_psLine;  // "VBar"
    SDxFrameUse* m_psBase;
    SDxFrameUse* m_psFighter;
    SDxFrameUse* m_psAsteroid;
    SDxFrameUse* m_psRailhead;
  };

  CDxFVFBlock m_cBlock;                        // +0x10C
  CVarArray<SMeshState> m_cStates;             // +0x1C8 render states
  CSceneEntityList m_cEntities;                // +0x1DC
  CGfxDummy m_cDummy;                          // +0x21C
  CNavItemMap m_cItems;                        // +0x4E4
  CNavScalePtr m_cScale;                       // +0x4F4
  SBlocks m_sBlocks;                           // +0x4FC
  SImages m_sImages;                           // +0x504
  SWinColor m_sFrameColor;                     // +0x51C
  SWinColor m_sInsideColor;                    // +0x520
  CDxTex* m_pcTex;                             // +0x524
  std::auto_ptr<CDxPoster> m_cPosters;         // +0x528
  std::auto_ptr<CDxDynamicMeshMgr> m_cMeshes;  // +0x530
  CFighterView m_cCamera;                      // +0x538
  CDxFVFGroupMgrPtr m_cVertexLists;            // +0x630
  CDx7Api::SView m_sView;                      // +0x638
  float m_fFov;                                // +0x6FC radians
  SRect m_sArea;                               // +0x700 of the map's picture
};

#endif
