// Pictures of far-away items, drawn in place of the items themselves
// (original: D:\dv\aoa\src\DirectXCode\DxBillboard.cpp, 0x51C2A0-0x51DAF7).
// m_pcGfxRef is the original's name.
#ifndef DXBILLBOARD_HPP
#define DXBILLBOARD_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "GfxItemBase.hpp"
#include "LifeLinker.hpp"
#include "LinkList.hpp"

class CDxBillboardMgr;

// VTABLE: AOA_2_8_0 0x59F0D0 CDxTexView
// VTABLE: AOA_2_8_0 0x59F0E4 CLifeLinker
class CDxBillboard : public CLifeLinker, public CDxTexView {
 public:
  enum {
    ceLinkItem = 1,               // from the billboard to its item
    ceLinkBillboard = 0x51870003  // and back
  };

  CDxBillboard(unsigned int uId);  // 0x51C2A0
  virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                        bool bByPartner);                          // 0x51C5B0
  virtual void OnFrameAlloc(CDxTex* pcFrame, SDxFrameUse* psUse);  // 0x51C6D0

  // prcItem is the item on the screen, for a view fViewDist from it, and
  // prcTex the part of the texture with its picture
  void SetArea(const SRect* prcItem, float fViewDist,
               const SRect* prcTex);  // 0x51C5D0
  void PlaceCorners();                // 0x51C770
  void PlaceTexture();                // 0x51C960

  void SetDist(float fDist) { m_fDist = fDist; }
  void SetEdgeDist(float fEdgeDist) { m_fEdgeDist = fEdgeDist; }
  void SetVisible(bool bVisible) { m_bVisible = bVisible; }
  void Set3DDevice(bool b3DDevice) { m_b3DDevice = b3DDevice; }
  CGfxItemBase* GetGfxItem() {
    return (CGfxItemBase*)GetLinkByData(ceLinkItem);
  }

  CVector m_vDir;                     // +0x78 to the viewer
  CVector m_vRight;                   // +0x84
  CVector m_vUp;                      // +0x90
  SRect m_rcItem;                     // +0x9C from 0, 0
  SRect m_rcTex;                      // +0xAC
  CVector m_vPos;                     // +0xBC
  float m_fDist;                      // +0xC8 from the viewer
  float m_fEdgeDist;                  // +0xCC
  CVector m_avCorners[RECT_CORNERS];  // +0xD0
  CMatrix m_cMatrix;                  // +0x100
  CGfxList m_cList;                   // +0x140
  unsigned int m_uId;                 // +0x1A8
  CDxBillboardMgr* m_pcMgr;           // +0x1AC
  bool m_bRemove;                     // +0x1B0 its item is gone
  float m_fLeft;                      // +0x1B4
  float m_fTop;                       // +0x1B8
  float m_fRight;                     // +0x1BC
  float m_fBottom;                    // +0x1C0
  bool m_bRedraw;                     // +0x1C4
  float m_fUnusedWait;
  float m_fSize;    // +0x1CC on the screen, when last drawn
  bool m_bVisible;  // +0x1D0
  // Nothing uses these three any more. In build 2.7.1 a function that nothing
  // calls (0x5AC940) works them out.
  CSimpleVarArray<CVector> m_cBoxCorners;  // of the box around its item
  CVarArray<CVector> m_cScreenCorners;     // the same as the camera sees them
  float m_fMaxCorner;  // the largest x or y of them and a share of the size
  float m_fTurnRight;  // +0x200 how far it was turned when last drawn
  float m_fTurnDir;    // +0x204
};

typedef CLinkIDNode<CDxBillboard, unsigned int> CDxBillboardNode;

class CDxBillboardMgr {
 public:
  enum { ceFindRedraw = 1 };  // those that need a new picture

  CDxBillboardMgr();   // 0x51CA50
  ~CDxBillboardMgr();  // 0x51CA80
  void Restore();      // 0x51CB30
  // the first and the next one that dwFlags asks for
  CDxBillboard* GetFirst(DWORD dwFlags, DWORD dwUnused);  // 0x51CBA0
  CDxBillboard* GetNext();                                // 0x51CC10
  CDxBillboard* Add(CGfxItemBase* pcItem);                // 0x51CC70
  void Remove(unsigned int uId);          // not in this exe, only in 2.7.1
  void Sort();                            // 0x51CDB0 the nearest first
  void Update(CGfxItemBase* pcCamera);    // 0x51D0C0
  void Init(CDx7Api* pcGfx);              // 0x51D630
  void Draw(IDirect3DDevice7* piDevice);  // 0x51D670

  CDxBillboard* FindNext() {
    CDxBillboardNode* pcFound = NULL;
    while (m_pcFindNode && !pcFound) {
      DWORD dwFlags = 0u;
      if ((m_dwFindFlags & ceFindRedraw) && m_pcFindNode->m_pcItem->m_bRedraw)
        dwFlags = ceFindRedraw;
      if (dwFlags == m_dwFindFlags) pcFound = m_pcFindNode;
      m_pcFindNode = m_pcFindNode->m_pcNext;
    }
    if (pcFound) return pcFound->m_pcItem;
    return NULL;
  }

  CDx7Api* m_pcGfxRef;                // +0x00
  CLinkIDList<CDxBillboard> m_cList;  // +0x04
  DWORD m_dwFindFlags;                // +0x14
  DWORD m_dwFindUnused;               // +0x18
  CDxBillboardNode* m_pcFindNode;     // +0x1C
  float m_fUnusedMax;
  float m_fUnusedMin;
  int m_iVisible;  // +0x28

  static unsigned int s_uNextId;  // 0x5DD488
};

#endif
