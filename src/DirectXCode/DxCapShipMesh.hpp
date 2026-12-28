// The Direct3D object of a capital ship: its model, the shields and other
// things at its placeholder items, and the warning before a collision
// (original: D:\dv\aoa\src\DirectXCode\DxCapShipMesh.cpp,
// 0x5210F0-0x522B70). The original's names here: the file's, pcShieldG,
// pcShieldM and pcDyMesh.
#ifndef DXCAPSHIPMESH_HPP
#define DXCAPSHIPMESH_HPP

#include "DxDynamicMeshMgr.hpp"
#include "DxObj.hpp"
#include "DxPoster.hpp"
#include "DxWin.hpp"
#include "GfxDummy.hpp"

class CSceneObj;

// VTABLE: AOA_2_8_0 0x59F114
class CDxCapShipMesh : public CDxObj {
 public:
  // the kinds of placeholder item that get something here
  enum { ceDummyShield = 4, ceDummyObj = 10 };
  enum { ceShieldTime = 1000, ceWarningTime = 2500 };  // in milliseconds

  // a shield, seen for a second after it was hit
  struct SShield  // 0x20 bytes
  {
    SShield() {
      m_pcMesh = NULL;
      m_dwTime = 0u;
    }
    DWORD GetAge(DWORD dwNow) const { return dwNow - m_dwTime; }
    void SetTime(DWORD dwTime) { m_dwTime = dwTime; }

    CDxDynamicMesh* m_pcMesh;  // +0x00
    CVector m_vHit;            // +0x04
    DWORD m_dwTime;            // +0x10 of the hit
    float m_fRadius;           // +0x14
    float m_fRange;            // +0x18 of the light
    float m_fLight;            // +0x1C the warning's
  };

  // something with vertices of its own that is drawn with the ship
  struct SPart {
    SPart();

    CVector m_vUnused;
    CGfxList m_cList;  // +0x0C
    CGfxList m_cUnusedList;
  };

  CDxCapShipMesh();                                 // 0x5210F0
  virtual ~CDxCapShipMesh();                        // 0x521240
  virtual int GetKind() { return DXOBJ_CAP_SHIP; }  // 0x521210
  virtual void Draw(IDirect3DDevice7* piDevice, CGfxObj* pcObj,
                    DWORD dwFlags);    // 0x522920
  virtual void OnFrame(DWORD dwView);  // 0x5214C0 a new frame

  // fNear goes from 0, at the shield, to 1
  void WarnCollision(CGfxItemBase* pcItem, const CVector* pvPos,
                     float fNear);                           // 0x5218B0
  void SetShip(CSceneObj* pcSystems, CGfxObj* pcObj);        // 0x521CA0
  void OnHit(DWORD dwTime, DWORD dwUnused, SGfxHit* psHit);  // 0x521EF0
  void BuildDummies();                                       // 0x522180

  int GetWarningItem() { return m_iWarningItem; }
  CDxMatMgr* GetMatMgr() { return m_pcMatMgr; }
  void ClearShip() {
    m_cParts.RemoveAll();
    m_cUnusedParts.RemoveAll();
    m_pcSystems = NULL;
    m_pcObj = NULL;
  }

  CSceneObj* m_pcSystems;  // +0xC0
  CGfxObj* m_pcObj;        // +0xC4
  CDxFVFBlock m_cBlock;    // +0xC8
#if AOA_VERSION >= AOA_2_9_2
  CDxPoster* GetPoster() { return m_cPoster.get(); }
  CDxDynamicMeshMgr* GetDynamicMeshes() { return m_cMeshMgr.get(); }
  std::auto_ptr<CDxPoster> m_cPoster;
  std::auto_ptr<CDxDynamicMeshMgr> m_cMeshMgr;
#else
  CDxPoster* GetPoster() { return &m_cPoster; }
  CDxDynamicMeshMgr* GetDynamicMeshes() { return &m_cMeshMgr; }
  CDxPoster m_cPoster;           // +0x170
  CDxDynamicMeshMgr m_cMeshMgr;  // +0x20C
#endif
  CSimpleVarArray<SShield> m_cShields;  // +0x260
  unsigned int m_uWarningId;            // +0x274 the number of its mesh
  int m_iWarningItem;                   // +0x278 the shield it is for
  SShield m_sWarning;                   // +0x27C the light on it
  CLinkIDList<SPart> m_cParts;          // +0x29C
  CLinkIDList<SPart> m_cUnusedParts;
  DWORD m_dwUnused;
  CStr m_cUnused;
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char
    CDxCapShipMeshSizeCheck[sizeof(CDxCapShipMesh) == 0x2CCu &&
                                    sizeof(CDxCapShipMesh::SShield) == 0x20u
                                ? 1
                                : -1];
#endif

#endif
