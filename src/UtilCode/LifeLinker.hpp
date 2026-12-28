// Two-way links between objects that must hear when the other one dies
// (original: ..\..\Src\UtilCode\LifeLinker.hpp). Each side keeps a {partner,
// data} entry for the other; destroying either side unlinks both. GetLinkByData
// is the original's name.
#ifndef LIFELINKER_HPP
#define LIFELINKER_HPP

#include "AoAAssert.hpp"
#include "VarArray.hpp"

#define OWNER_ID_MASK 0xFFFFFFu  // an id is the lower part of the address
#define OWNER_ID_KIND 0x77000000u

class CLifeLinker;

// One link: the partner and the value this side stored with it.
struct SLifeLink {
  CLifeLinker* m_pcLink;   // +0x00
  unsigned long m_dwData;  // +0x04

  SLifeLink() {
    m_pcLink = NULL;
    m_dwData = 0u;
  }
};

// Slots 0-2 are empty in the base (0x403860).
// VTABLE: AOA_2_8_0 0x5953EC
class CLifeLinker {
 public:
  // a partner passes something on (Notify)
  virtual void OnNotify(unsigned long dwOwnerId, unsigned long dwWhat,
                        unsigned long dwSubject) {}
  // a partner went away; bByPartner is set when it ended the link, not this
  // side
  virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData,
                        bool bByPartner) {}
  // a partner and this side were linked; bByPartner is set when it asked for it
  virtual void OnLink(unsigned long dwOwnerId, unsigned long dwData,
                      bool bByPartner) {}

  CLifeLinker() {
    m_dwOwnerId = ((unsigned long)this & OWNER_ID_MASK) | OWNER_ID_KIND;
    m_cLinks.SetSimpleCopy(true);
    m_dwUnused = (unsigned long)-1;
  }
  virtual ~CLifeLinker();

  // link to pcLink, storing dwData with it (0 keeps the old value of an
  // existing link); bBoth also links pcLink back to us. Out-of-line copy at
  // 0x4C9250.
  void Link(CLifeLinker* pcLink, unsigned long dwData, bool bBoth) {
#line 132
    AOA_ASSERT(pcLink != this);
    if (bBoth) pcLink->Link(this, 0u, false);
    for (unsigned int i = 0u; i < m_cLinks.m_uCount; i++) {
      if (m_cLinks.m_pacList[i].m_pcLink == pcLink) {
        if (dwData) m_cLinks.m_pacList[i].m_dwData = dwData;
        return;
      }
    }
    SLifeLink sLink;
    sLink.m_pcLink = pcLink;
    if (dwData) sLink.m_dwData = dwData;
    m_cLinks.Add(sLink);
    OnLink(pcLink->m_dwOwnerId, dwData, !bBoth);
  }

  // drop every link, telling both sides
  void UnlinkAll() {
    for (int i = 0; i < (int)m_cLinks.GetCount(); i++) {
      SLifeLink* psLink = &m_cLinks[i];
      if (psLink->m_pcLink) {
        unsigned long dwId = psLink->m_pcLink->m_dwOwnerId;
        OnUnlink(dwId, psLink->m_dwData, false);
        psLink->m_pcLink->Unlink(this, false);
      }
    }
    m_cLinks.Remove(-1, -1);
  }

  // drop the link to pcLink; bBoth also drops pcLink's link back to us
  void Unlink(CLifeLinker* pcLink, bool bBoth);

  // pass (dwWhat, dwSubject) to every partner stored with dwData (0: all);
  // returns how many heard it
  int Notify(unsigned long dwData, unsigned long dwWhat,
             unsigned long dwSubject) {
    int iCount = 0;
    for (unsigned int i = 0u; i < m_cLinks.m_uCount; i++) {
      if (dwData == 0u || m_cLinks.m_pacList[i].m_dwData == dwData) {
        iCount++;
        m_cLinks.m_pacList[i].m_pcLink->OnNotify(m_dwOwnerId, dwWhat,
                                                 dwSubject);
      }
    }
    return iCount;
  }

  // the partner stored with dwData, or NULL (the original's name, from an
  // assert text); 0x540770
  CLifeLinker* GetLinkByData(unsigned long dwData) {
    for (unsigned int i = 0u; i < m_cLinks.m_uCount; i++)
      if (m_cLinks.m_pacList[i].m_dwData == dwData)
        return m_cLinks.m_pacList[i].m_pcLink;
    return NULL;
  }

  bool IsLinked(CLifeLinker* pcLink) {
    for (unsigned int i = 0u; i < m_cLinks.m_uCount; i++)
      if (m_cLinks.m_pacList[i].m_pcLink == pcLink) return true;
    return false;
  }

  // the value stored with the link to pcLink, or 0
  unsigned long GetLinkData(CLifeLinker* pcLink) {
    for (unsigned int i = 0u; i < m_cLinks.m_uCount; i++)
      if (m_cLinks.m_pacList[i].m_pcLink == pcLink)
        return m_cLinks.m_pacList[i].m_dwData;
    return 0u;
  }

  // change the value stored with the link to pcLink
  void SetLinkData(CLifeLinker* pcLink, unsigned long dwData) {
    bool bLinkFound = false;
#if AOA_VERSION >= AOA_2_9_2
    for (unsigned int i = 0u; i < m_cLinks.GetCount() && !bLinkFound; i++) {
#else
    for (unsigned int i = 0u; i < m_cLinks.m_uCount && !bLinkFound; i++) {
#endif
      if (m_cLinks.m_pacList[i].m_pcLink == pcLink) {
        bLinkFound = true;
        m_cLinks.m_pacList[i].m_dwData = dwData;
      }
    }
#line 209
    AOA_ASSERT(bLinkFound);
  }

  CVarArray<SLifeLink> m_cLinks;  // +0x04
  unsigned long m_dwOwnerId;      // +0x18 passed to partners
  unsigned long m_dwUnused;       // +0x1C
};

inline CLifeLinker::~CLifeLinker() { UnlinkAll(); }

inline void CLifeLinker::Unlink(CLifeLinker* pcLink, bool bBoth) {
  long lIndex = -1;
  for (long i = 0; i < (long)m_cLinks.m_uCount; i++) {
    if (m_cLinks.m_pacList[i].m_pcLink == pcLink) {
      lIndex = i;
      break;
    }
  }
#line 184
  AOA_ASSERT(lIndex >= 0);
  SLifeLink* psLink = &m_cLinks.m_pacList[lIndex];
  unsigned long dwId = psLink->m_pcLink->m_dwOwnerId;
  OnUnlink(dwId, psLink->m_dwData, !bBoth);
  if (bBoth) psLink->m_pcLink->Unlink(this, false);
  m_cLinks.Remove(lIndex, lIndex);
}

// The base of the Direct3D meshes and objects and of the ship systems. It adds
// nothing but a vtable of its own (0x59DFF0).
// VTABLE: AOA_2_8_0 0x59DFF0
class CLifeLinkItem : public CLifeLinker {
 public:
  virtual void OnUnusedEvent(unsigned long dwUnused) {
  }  // slot 4: empty everywhere, nothing calls it
};

#endif
