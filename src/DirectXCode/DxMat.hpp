// Direct3D materials and their list (original:
// D:\dv\aoa\Src\DirectXCode\DxMat.cpp, 0x535AE0-0x53644F). The original's names
// here: m_pcMgr.
#ifndef DXMAT_HPP
#define DXMAT_HPP

#include <d3d.h>
#include <string.h>
#include "GfxMat.hpp"
#include "LinkList.hpp"
#include "Str.hpp"

class CDxMatMgr;

// A Direct3D color from one with byte channels.
struct SDxColorValue : public D3DCOLORVALUE {
  SDxColorValue(const SGfxColor& rsColor) {
    r = rsColor.m_ucRed * COLOR_TO_SHARE;
    g = rsColor.m_ucGreen * COLOR_TO_SHARE;
    b = rsColor.m_ucBlue * COLOR_TO_SHARE;
    a = rsColor.m_ucAlpha * COLOR_TO_SHARE;
  }
};

// VTABLE: AOA_2_8_0 0x59F414
class CDxMat : public IGfxMatTarget {
 public:
#if AOA_VERSION >= AOA_2_9_2
  CDxMat();
#else
  CDxMat() {
    m_pcMgr = NULL;
    m_bUnused = true;
    memset(&m_sMat, 0, sizeof(m_sMat));
    m_bChanged = true;
  }
#endif
  ~CDxMat();  // 0x535D10

  virtual void SetColor(const SGfxColor* psColor, DWORD dwWhich) {
    switch (dwWhich) {
      case CGfxMat::ceDiffuse:
        SetDiffuse(*psColor);
        break;
      case CGfxMat::ceAmbient:
        SetAmbient(*psColor);
        break;
      case CGfxMat::ceSpecular:
        SetSpecular(*psColor);
        break;
    }
  }

  virtual void SetAmount(WORD wAmount, DWORD dwWhich) {
    switch (dwWhich) {
      case CGfxMat::ceShininess:
        m_bChanged = true;
        m_sMat.power = wAmount / PERCENT_PER_WHOLE;
        break;
      case CGfxMat::ceGlow: {
        D3DMATERIAL7* psMat = &m_sMat;
        float fAmount = wAmount / PERCENT_PER_WHOLE;
        psMat->emissive.r = fAmount * psMat->diffuse.r;
        psMat->emissive.g = fAmount * psMat->diffuse.g;
        psMat->emissive.b = fAmount * psMat->diffuse.b;
        psMat->emissive.a = fAmount * psMat->diffuse.a;
        m_bChanged = true;
      } break;
    }
  }

  void SetDiffuse(const SGfxColor& rsColor);  // 0x535D90
  void SetAmbient(const SGfxColor& rsColor);  // 0x535E20
#if AOA_VERSION >= AOA_2_9_2
  void SetSpecular(const SGfxColor& rsColor);
#else
  void SetSpecular(const SGfxColor& rsColor) {
    m_sMat.specular = SDxColorValue(rsColor);
    m_bChanged = true;
  }
#endif
  // the diffuse color, wPercent as bright
  void SetGlow(WORD wPercent) {
    float fScale = wPercent / PERCENT_PER_WHOLE;
    D3DMATERIAL7* psMat = &m_sMat;
    psMat->emissive.r = fScale * psMat->diffuse.r;
    psMat->emissive.g = fScale * psMat->diffuse.g;
    psMat->emissive.b = fScale * psMat->diffuse.b;
    psMat->emissive.a = fScale * psMat->diffuse.a;
    m_bChanged = true;
  }
  static void SetValue(D3DCOLORVALUE& rsColor, float r, float g, float b,
                       float a) {
    rsColor.r = r;
    rsColor.g = g;
    rsColor.b = b;
    rsColor.a = a;
  }
  void SetBlack() {
    SetValue(m_sMat.diffuse, 0.0f, 0.0f, 0.0f, 0.0f);
    SetValue(m_sMat.ambient, 0.0f, 0.0f, 0.0f, 0.0f);
    m_bChanged = true;
  }
  // an opaque gray
  void SetGray(BYTE ucGray) {
    D3DCOLORVALUE& sDiffuse = m_sMat.diffuse;
    sDiffuse.a = 1.0f;
    sDiffuse.r = ucGray * COLOR_TO_SHARE;
    sDiffuse.g = ucGray * COLOR_TO_SHARE;
    sDiffuse.b = ucGray * COLOR_TO_SHARE;
    m_bChanged = true;
  }
  // makes it the device's material, unless it is already and bForce is off
  void Use(bool bForce);  // 0x535EB0

  void SetMgr(CDxMatMgr* pcMgr);
  void ClearMgr(CDxMatMgr* pcMgr);

  CStr m_cName;        // +0x04
  CDxMatMgr* m_pcMgr;  // +0x10
  bool m_bUnused;
  bool m_bChanged;      // +0x15 since it was last used
  D3DMATERIAL7 m_sMat;  // +0x18
};

typedef CLinkIDNode<CDxMat, unsigned int> CDxMatNode;

class CDxMatMgr : public CLinkIDList<CDxMat> {
 public:
  CDxMatMgr();                      // 0x535F00
  ~CDxMatMgr();                     // 0x535F20
  CDxMat* Add(const CStr& rcName);  // 0x536050
  void Remove(CDxMat* pcMat);       // 0x536130

  CDxMatNode* m_pcCurrent;        // +0x10
  static unsigned int s_uNextID;  // 0x607844
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char
    CDxMatSizeCheck[sizeof(CDxMat) == 0x5Cu && sizeof(CDxMatMgr) == 0x14u ? 1
                                                                          : -1];
#endif

#endif
