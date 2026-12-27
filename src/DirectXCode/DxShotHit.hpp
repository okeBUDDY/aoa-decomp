// The flashes where shots hit ships (original: D:\dv\aoa\src\DirectXCode\
// DxShotHit.cpp, 0x53f210-0x540cd9). Placeholder names, except m_pcTarget,
// m_uActiveHitCount and the file's.
#ifndef DXSHOTHIT_HPP
#define DXSHOTHIT_HPP

#include "LifeLinker.hpp"
#include "LinkList.hpp"
#include "GfxItemBase.hpp"
#include "AoA_Gunshot.hpp"
#include "Dx7Api.hpp"
#include "Dx3DSurface.hpp"
#include "DxFVF.hpp"

// The hits on one item, in its axes.
// VTABLE: AOA_2_8_0 0x59f51c
class CItemHits : public CLifeLinker                    // 0x9c bytes
{
public:
    CItemHits(CGfxItemBase* pcItem);                    // 0x53f210
    virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast);  // 0x53f520

    unsigned int Add();                                 // 0x53f550 room for one more; its index
    void Remove(unsigned int uIndex)
    {
        m_cPos.Remove(uIndex, uIndex);
        m_cNormals.Remove(uIndex, uIndex);
        m_cRights.Remove(uIndex, uIndex);
        m_cUps.Remove(uIndex, uIndex);
        m_cStarts.Remove(uIndex, uIndex);
        m_cEnds.Remove(uIndex, uIndex);
    }
    bool IsEmpty() const { return m_cStarts.m_uCount == 0; }
    void SetTimes(unsigned int uIndex, DWORD dwStart, DWORD dwEnd)
    {
        m_cStarts[uIndex] = dwStart;
        m_cEnds[uIndex] = dwEnd;
    }
    unsigned long GetItemType() const { return m_dwItemType; }

    CVarArray<CVector> m_cPos;          // +0x20
    CVarArray<CVector> m_cNormals;      // +0x34
    CVarArray<CVector> m_cRights;       // +0x48 the flash's axes
    CVarArray<CVector> m_cUps;          // +0x5c
    CVarArray<DWORD>   m_cStarts;       // +0x70 when it was hit
    CVarArray<DWORD>   m_cEnds;         // +0x84 when the flash is over
    unsigned long      m_dwItemType;    // +0x98 the value of the link to the item
};

// VTABLE: AOA_2_8_0 0x59f52c CGunshotNotify
// VTABLE: AOA_2_8_0 0x59f530 CDxTexView
class CDxShotHit : public CDxTexView, public CGunshotNotify // 0x88 bytes
{
public:
    CDxShotHit();                                       // 0x53f800
    virtual ~CDxShotHit();                              // 0x53f920
    void SetTarget(CDx3DSurface* pcTarget);             // 0x53fa50
    // a shot hit pcItem; psHit says where, if that is known
    virtual void OnHit(DWORD dwTime, CGfxItemBase* pcItem, CGunshot* pcShot, SGfxHit* psHit);  // 0x53faa0
    // puts the flashes that can be seen in the lists
    void Update(DWORD dwTime, void* pvUnused);          // 0x53fe50 (DrawArena passes its list of ships)
    void RemoveOld(DWORD dwTime);                       // 0x5407a0
    void Draw(IDirect3DDevice7* piDevice);              // 0x5408a0

    CItemHits* FindHits(CGfxItemBase* pcItem)
    {
        CGfxItemBase* const& rpcID = pcItem;
        CLinkIDNode<CItemHits, CGfxItemBase*>* pcNode = m_cItems.Find(rpcID);
        return pcNode ? pcNode->m_pcItem : NULL;
    }
    CItemHits* AddHits(CGfxItemBase* pcItem)
    {
        CLinkIDNode<CItemHits, CGfxItemBase*>* pcNode = m_cItems.AddNode(pcItem);
        return pcNode->m_pcItem;
    }

    void AddHit() { m_uActiveHitCount++; }

    enum
    {
        ceListLines = 0,
        ceListUnk1  = 1,
        ceListQuads = 2,
        ceListCount = 3
    };

    CDx3DSurface*       m_pcTarget;         // +0x5c
    CVarArray<CGfxList> m_cLists;           // +0x60
    unsigned int        m_uActiveHitCount;  // +0x74
    CLinkIDList<CItemHits, CGfxItemBase*> m_cItems;     // +0x78
};

typedef char CDxShotHitSizeCheck[sizeof(CDxShotHit) == 0x88 && sizeof(CItemHits) == 0x9c ? 1 : -1];

#endif
