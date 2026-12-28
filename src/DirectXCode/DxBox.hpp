// A box drawn as lines (0x51DB00-0x51E224; the original's file name is
// unknown).
#ifndef DXBOX_HPP
#define DXBOX_HPP

#include <d3d.h>
#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "GfxBox.hpp"
#include "GfxItemBase.hpp"
#include "LifeLinker.hpp"
#include "LinkList.hpp"

// A vertex as D3DLVERTEX, with a destructor of its own (the exe calls Remove
// for a list of them).
struct SDxLitVertex  // 0x20 bytes
{
  CVector m_vPos;  // +0x00
  DWORD m_dwReserved;
  DWORD m_dwDiffuse;  // +0x10
  DWORD m_dwSpecular;
  SFVFUV m_sUV;  // +0x18
};

// VTABLE: AOA_2_8_0 0x59F104
class CDxBox : public CGfxNamed, public CLifeLinker {
 public:
  CDxBox(const CGfxBox* pcBox = NULL);       // 0x51DB00
  CDxBox& operator=(const CDxBox& rcOther);  // 0x51DD60

  void SetAxes(
      const CGfxBox* pcBox);  // 0x51DE40 three colored lines from the middle
  void SetBox(const CGfxBox* pcBox, DWORD dwColor);  // 0x51DF40
  void SetColor(DWORD dwColor);                      // 0x51E160
  // bPlace also sets the box's own place
  void Draw(IDirect3DDevice7* piDevice, bool bPlace);  // 0x51E190

  void SetName(const CStr& rcName) {
    if (!rcName.IsEmpty()) m_cName = rcName;
  }
  void SetGfxItem(CGfxItemBase* pcItem) {
    UnlinkAll();
    Link(pcItem, CGfxItemBase::ceLinkGfxItemBase, true);
    pcItem->SetLinkData(this, CGfxItemBase::ceLinkDxMesh);
  }

  int m_iHasBox;  // +0x2C 1 after SetBox; only build 2.7.1 reads it (0x5AF1B0)
  CVarArray<SDxLitVertex> m_cVertices;  // +0x30
  // no WORDs, which the lists of m_cAxes have, as the destructor of an owner
  // (0x443420) shows
  CVarArray<short> m_cLines;  // +0x44 a line strip
  CVarArray<short> m_cPairs;  // +0x58 single lines
  bool m_bShowAxes;           // +0x6C
  CGfxList m_cAxes;           // +0x70
  CMatrix m_cPlace;           // +0xD8
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char CDxBoxSizeCheck[sizeof(CDxBox) == 0x118u ? 1 : -1];
#endif

#endif
