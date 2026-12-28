// The points of space around the own ship that are in view, on a grid
// (AoA_Grid.cpp).
#ifndef AOA_GRID_HPP
#define AOA_GRID_HPP

#include "GfxVector.hpp"
#include "VarArray.hpp"

struct SShipState;

// 0x68 bytes
class CGridView {
 public:
  CGridView();   // 0x443B20
  ~CGridView();  // 0x443B60
  void SetGranularity(
      unsigned int uGranularity);    // 0x443BD0 points along each side
  void SetInterval(long lInterval);  // 0x443C70 the distance between two
  void SetWidth(int iWidth);         // 0x443C80
  void SetHeight(int iHeight);       // 0x443CA0
  CVector* FindPoints();             // 0x443CC0 screen place and depth of each
  void SetView(SShipState* psView) {
    m_psView = psView;
    m_bChanged = true;
  }
  void SetViewDist(float fDist) {
    m_fViewDist = fDist;
    m_bChanged = true;
  }
  unsigned int GetMaxPoints() const { return m_uMaxPoints; }
  void AllocPoints() {
    m_cSpacePoints.SetSize(m_uMaxPoints);
    m_cPoints.SetSize(m_uMaxPoints + 1u);
  }

  bool m_bChanged;              // +0x00
  float m_fViewDist;            // +0x04 copy of the 3D surface's
  unsigned int m_uMaxPoints;    // +0x08
  unsigned int m_uGranularity;  // +0x0C
  int m_iWidth;                 // +0x10
  int m_iHeight;                // +0x14
  int m_iHalfWidth;             // +0x18
  int m_iHalfHeight;            // +0x1C
  long m_lSize;                 // +0x20 of one side
  long m_lHalfSize;             // +0x24
  long m_lInterval;             // +0x28
  // +0x2C the middle of the grid when m_cSpacePoints were set (2.7.1 0x4707A0)
  long m_alMiddle[3];
  SShipState* m_psView;    // +0x38 the ship to look from
  unsigned int m_uPoints;  // +0x3C in view
  // +0x40 the points in space; from 2.8.0 on FindPoints works without them
  CSimpleVarArray<CVector> m_cSpacePoints;
  CSimpleVarArray<CVector> m_cPoints;  // +0x54
};

#endif
