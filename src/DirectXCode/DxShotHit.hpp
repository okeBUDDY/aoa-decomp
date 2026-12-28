// The flashes where shots hit ships (original: D:\dv\aoa\src\DirectXCode\
// DxShotHit.cpp, 0x53F210-0x540CD9). The original's names here: m_pcTarget,
// m_uActiveHitCount and the file's.
#ifndef DXSHOTHIT_HPP
#define DXSHOTHIT_HPP

#include "AoA_Gunshot.hpp"
#include "Dx3DSurface.hpp"
#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "GfxItemBase.hpp"
#include "LifeLinker.hpp"
#include "LinkList.hpp"

// The hits on one item, in its axes.
// VTABLE: AOA_2_8_0 0x59F51C
class CItemHits : public CLifeLinker  // 0x9C bytes
{
 public:
  CItemHits(CGfxItemBase* pcItem);  // 0x53F210
  virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                        bool bByPartner);  // 0x53F520

  unsigned int Add();  // 0x53F550 room for one more; its index
  void Remove(unsigned int uIndex) {
    m_cPos.Remove(uIndex, uIndex);
    m_cNormals.Remove(uIndex, uIndex);
    m_cRights.Remove(uIndex, uIndex);
    m_cUps.Remove(uIndex, uIndex);
    m_cStarts.Remove(uIndex, uIndex);
    m_cEnds.Remove(uIndex, uIndex);
  }
  bool IsEmpty() const { return m_cStarts.m_uCount == 0u; }
  void SetTimes(unsigned int uIndex, DWORD dwStart, DWORD dwEnd) {
    m_cStarts[uIndex] = dwStart;
    m_cEnds[uIndex] = dwEnd;
  }
  unsigned long GetItemType() const { return m_dwItemType; }
  CGfxItemBase* GetItem() { return (CGfxItemBase*)GetLinkByData(m_dwItemType); }

  CVarArray<CVector> m_cPos;      // +0x20
  CVarArray<CVector> m_cNormals;  // +0x34
  CVarArray<CVector> m_cRights;   // +0x48 the flash's axes
  CVarArray<CVector> m_cUps;      // +0x5C
  CVarArray<DWORD> m_cStarts;     // +0x70 when it was hit
  CVarArray<DWORD> m_cEnds;       // +0x84 when the flash is over
  unsigned long m_dwItemType;     // +0x98 the value of the link to the item
};

// VTABLE: AOA_2_8_0 0x59F52C CGunshotNotify
// VTABLE: AOA_2_8_0 0x59F530 CDxTexView
// (the class's name and UpdateHitEffects are the original's, from a log text of
// 2.7.1)
class CDxShotHitMgr : public CDxTexView,
                      public CGunshotNotify  // 0x88 bytes
{
 public:
  CDxShotHitMgr();                         // 0x53F800
  virtual ~CDxShotHitMgr();                // 0x53F920
  void SetTarget(CDx3DSurface* pcTarget);  // 0x53FA50
  // a shot hit pcItem; psHit says where, if that is known
  virtual void OnHit(DWORD dwTime, CGfxItemBase* pcItem, CGunshotItem* pcShot,
                     SGfxHit* psHit);  // 0x53FAA0
  // puts the flashes that can be seen in the lists
  void UpdateHitEffects(
      DWORD dwTime,
      void* pvUnused);  // 0x53FE50 (DrawArena passes its list of ships)
  void RemoveOld(DWORD dwTime);           // 0x5407A0
  void Draw(IDirect3DDevice7* piDevice);  // 0x5408A0

  CItemHits* FindHits(CGfxItemBase* pcItem) {
    CGfxItemBase* const& rpcID = pcItem;
    CLinkIDNode<CItemHits, CGfxItemBase*>* pcNode = m_cItems.Find(rpcID);
    return pcNode ? pcNode->m_pcItem : NULL;
  }
  CItemHits* AddHits(CGfxItemBase* pcItem) {
    CLinkIDNode<CItemHits, CGfxItemBase*>* pcNode = m_cItems.AddNode(pcItem);
    return pcNode->m_pcItem;
  }

  void AddHit() { m_uActiveHitCount++; }

  enum { ceListLines = 0, ceListUnused = 1, ceListQuads = 2, ceListCount = 3 };

  CDx3DSurface* m_pcTarget;                        // +0x5C
  CVarArray<CGfxList> m_cLists;                    // +0x60
  unsigned int m_uActiveHitCount;                  // +0x74
  CLinkIDList<CItemHits, CGfxItemBase*> m_cItems;  // +0x78
};

#if AOA_VERSION < AOA_2_9_2  // its sizes are checked in the .cpp
typedef char CDxShotHitMgrSizeCheck
    [sizeof(CDxShotHitMgr) == 0x88u && sizeof(CItemHits) == 0x9Cu ? 1 : -1];
#endif

#endif
