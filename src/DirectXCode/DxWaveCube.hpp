// The cube around a part of space, plain or with waves on its sides
// (original: CDxWaveCube).
#ifndef DXWAVECUBE_HPP
#define DXWAVECUBE_HPP

#include "Dx7Api.hpp"
#include "DxRoundBox.hpp"
#include "GfxBox.hpp"

// The sides of the cube.
#define SIDE_X_LOW 0
#define SIDE_X_HIGH 1
#define SIDE_Z_HIGH 2
#define SIDE_Z_LOW 3
#define SIDE_Y_HIGH 4
#define SIDE_Y_LOW 5

// 0x360 bytes
class CDxWaveCube {
 public:
  enum EType { ceTypeSimple = 0, ceTypeWavy = 1 };
  enum { ceFaceCount = 6 };  // SIDE_*
  enum {
    ceUpdateTime = 33,
    ceMaxDist = 40000,
    ceMaxAlpha = 200,
    ceWaveTime = 9000
  };

  CDxWaveCube();  // 0x55FF40
  CGfxList& GetFace(int iFace) { return m_acFaces[iFace]; }
  void LoadTexture();                         // 0x560050
  void Update(CDx7Api::SView* psView);        // 0x560080
  void InitSimple(const CGfxBox* pcBox);      // 0x5600B0
  void UpdateSimple(CDx7Api::SView* psView);  // 0x560600
  void InitWavy(const CGfxBox* pcBox);        // 0x5608F0
  void UpdateWavy(CDx7Api::SView* psView);    // 0x560E10
  void Draw(IDirect3DDevice7* piDevice);      // 0x561A30

  DWORD m_dwTexture;                // +0x00
  int m_eType;                      // +0x04
  CGfxList m_acFaces[ceFaceCount];  // +0x08
  DWORD m_dwTime;                   // +0x278 of the last update
  SDxTexSize m_sSegments;           // +0x27C of a side
  SFVFUV m_sSize;                   // +0x284 of a side
  unsigned int m_uAlpha;            // +0x28C
  CDxRoundBox m_cEdges;             // +0x290 the rounded edges of the wavy one
  CVarArray<int> m_cOrder;          // +0x314 the sides, farthest first
  CGfxBox m_cBox;                   // +0x328
  CVector m_vCenter;                // +0x354
};

#endif
