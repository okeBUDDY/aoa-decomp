// The camera-facing pictures of an object (original:
// D:\dv\aoa\src\DirectXCode\DxPoster.cpp, 0x53DCC0-0x53E9E7). The original's
// names here: psGroup.
#ifndef DXPOSTER_HPP
#define DXPOSTER_HPP

#include "DxFVFGroupMgr.hpp"
#include "DxQuad.hpp"
#include "IndexList.hpp"
#include "RadixSort.hpp"

class CGfxDummy;

// Pictures with the same texture.
struct SDxPosterGroup {
  CStr m_cName;        // +0x00 of the texture
  unsigned int m_uId;  // +0x0C
  DWORD m_dwTexture;   // +0x10
};

class CDxPoster {
 public:
#if AOA_VERSION >= AOA_2_9_2
  CDxPoster(const CDxFVFGroupMgrPtr& rcBlocks);  // 0x579E40
#else
  CDxPoster();  // 0x53DCC0
#endif
  ~CDxPoster();  // 0x53DD50

  // the group with that number, or else with that name; with bAdd a new one
  // if there is none
  SDxPosterGroup* FindGroup(unsigned int uId, const char* pcName,
                            bool bAdd);  // 0x53DE30
  // nothing uses dwShape any more; in build 2.7.1 it went to SetShape
  CDxQuad* Add(const char* pcName, const char* pcTexture,
               DWORD dwShape);            // 0x53DF20
  CDxQuad* AddDummy(CGfxDummy* pcDummy);  // 0x53E190
  CDxQuad* GetQuad(unsigned int uId) { return uId ? m_cQuads.Get(uId) : NULL; }
  void Clear();                                          // 0x53E5A0
  void Show(unsigned int uQuad, bool bShown);            // 0x53E630
  void Update(CDx7Api::SView* psView, CFrame* pcFrame);  // 0x53E670

  void Draw(IDirect3DDevice7* piDevice,
            DWORD dwFlags);  // 0x565840 empty, the shared lists draw them

#if AOA_VERSION >= AOA_2_9_2
  CDxFVFGroupMgrPtr m_cBlocks;  // +0x00 the shared lists
#endif
  CVarArray<SDxPosterGroup> m_cGroups;  // +0x00
  DWORD m_dwFrame;                      // +0x14 of the last Update
  // the camera at the last Update; only build 2.7.1 sets them
  CVector m_vLastDir;
  CVector m_vLastPos;
  DWORD m_dwUnused;
  bool m_bChanged;               // +0x34
  CIndexList<CDxQuad> m_cQuads;  // +0x38 by their number less one
  CRadixSort m_cOrder;           // +0x68

  static unsigned int s_uNextGroup;  // 0x5DE354
  static bool s_bFrozen;             // 0x607850
};

#endif
