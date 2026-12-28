// The model of the target's ship in the flight view, with a mark at each of its
// systems that can be targeted; the one nearest to the middle of the view is
// selected (original: D:\dv\aoa\src\DirectXCode\DxTgtShipWin.cpp,
// 0x557DB0-0x559236). CDxTgtShipWin is the original's name (the window's name).
#ifndef DXTGTSHIPWIN_HPP
#define DXTGTSHIPWIN_HPP

#include "Dx7Api.hpp"
#include "DxDynamicMeshMgr.hpp"
#include "DxPoster.hpp"
#include "GfxWin.hpp"

class CShipSystem;
class CShipSystemManager;
class CGfxObj;

// VTABLE: AOA_2_8_0 0x59F664 IWinNotify
// VTABLE: AOA_2_8_0 0x59F6A8 CGfxWin
class CDxTgtShipWin : public CGfxWin,
                      public IWinNotify  // 0x2B4 bytes
{
 public:
  // a system that can be targeted, and its mark
  struct SPick {
    SPick() { Clear(); }
    void Clear() {
      m_pcSystem = NULL;
      m_pcItem = NULL;
      m_pcQuad = NULL;
    }

    CShipSystem* m_pcSystem;  // +0x00
    CGfxItemBase* m_pcItem;   // +0x04
    CDxQuad* m_pcQuad;        // +0x08
  };

  CDxTgtShipWin();           // 0x557DB0
  virtual ~CDxTgtShipWin();  // 0x557F30
  virtual void OnRestore();  // slot 3 0x558030 loads the ship again
  virtual void Update();     // slot 4 0x558050
#if AOA_VERSION >= AOA_2_9_2
  virtual void Draw();  // slot 5, does nothing
#endif
  virtual void WinChangedVisibile(SWinRef* pcRef, bool bOn);  // 0x559020

  // shows that ship; with bAgain also when it is the one shown already
  void SetShip(CShipSystemManager* pcSystems, CGfxObj* pcGfxObj,
               bool bAgain);  // 0x558480

  CShipSystemManager* m_pcSystems;  // +0x110
  CGfxObj* m_pcLabel;               // +0x114
#if AOA_VERSION >= AOA_2_9_2
  CDxDynamicMeshMgr* GetDynamicMeshes() { return m_pcMeshes; }
  CDxPoster* GetMarks() { return m_pcMarks; }
  CDxDynamicMeshMgr* m_pcMeshes;  // +0x118
  CDxPoster* m_pcMarks;           // +0x11C
#else
  CDxDynamicMeshMgr* GetDynamicMeshes() { return &m_cMeshes; }
  CDxPoster* GetMarks() { return &m_cMarks; }
  CDxDynamicMeshMgr m_cMeshes;  // +0x118
  CDxPoster m_cMarks;           // +0x16C
#endif
  float m_fScale;                              // +0x208 of the model
  CSimpleVarArray<CDxDynamicMesh*> m_cModels;  // +0x20C
  CSimpleVarArray<CDxQuad*> m_cQuads;          // +0x220
  int m_iPick;                // +0x234 the selected one of m_cPicks, or -1
  CVarArray<SPick> m_cPicks;  // +0x238
  CSimpleVarArray<CVector>
      m_cPoints;     // +0x24C where the marks are in the model
  bool m_bInPlace;   // +0x260 the marks are at the ship itself
  float m_fDist;     // +0x264 of the model from the viewer
  CVector m_vDir;    // +0x268 to the model
  CMatrix m_cPlace;  // +0x274
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char CDxTgtShipWinSizeCheck[sizeof(CDxTgtShipWin) == 0x2B4u ? 1 : -1];
#endif

#endif
