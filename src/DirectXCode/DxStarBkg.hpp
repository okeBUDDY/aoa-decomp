// The stars behind everything (original:
// D:\dv\aoa\src\DirectXCode\DxStarBkg.cpp, 0x548380-0x54865D).
#ifndef DXSTARBKG_HPP
#define DXSTARBKG_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"

#include "StarMap.hpp"

class CDx3DSurface;

class CDxStarmap  // 0x1C bytes
{
 public:
  CDxStarmap();                                // 0x548380
  ~CDxStarmap();                               // 0x548450
  void SetTarget(CDx3DSurface* pcTarget);      // 0x548490
  void Draw(IDirect3DDevice7* piDevice);       // 0x5484D0
  void SetStars(CVarArray<SStar>& cStarList);  // 0x548580

  enum { ceListStars = 0, ceListUnused = 1, ceListQuads = 2, ceListCount = 3 };

  CDx3DSurface* m_pcTarget;      // +0x00
  int m_iStarCount;              // +0x04
  CVarArray<CGfxList> m_cLists;  // +0x08
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CDxStarmapSizeCheck
    [sizeof(CDxStarmap) == 0x1Cu && sizeof(SStar) == 0x10u ? 1 : -1];
#endif

#endif
