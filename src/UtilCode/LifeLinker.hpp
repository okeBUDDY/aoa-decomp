// Two-way links between objects that must hear when the other one dies
// (original: ..\..\Src\UtilCode\LifeLinker.hpp). Each side keeps a {partner,
// data} entry for the other; destroying either side unlinks both. Only the
// parts recovered so far; the method names are placeholders.
#ifndef LIFELINKER_HPP
#define LIFELINKER_HPP

#include "VarArray.hpp"
#include "AoAAssert.hpp"

class CLifeLinker;

// One link: the partner and the value this side stored with it.
struct SLifeLink
{
    CLifeLinker*  m_pcLink;     // +0x00
    unsigned long m_dwData;     // +0x04

    SLifeLink()
    {
        m_pcLink = NULL;
        m_dwData = 0;
    }
};

// Slots 0-2 are empty in the base (0x403860).
// VTABLE: AOA_2_8_0 0x5953ec
class CLifeLinker
{
public:
    // a partner passes something on (Notify)
    virtual void OnNotify(unsigned long dwOwnerId, unsigned long dwArg1, unsigned long dwArg2) {}
    // a partner went away; bLast is set when this side did not start the unlink
    virtual void OnUnlink(unsigned long dwOwnerId, unsigned long dwData, bool bLast) {}
    // a partner linked to us (bLast: we did not start the link)
    virtual void OnLink(unsigned long dwOwnerId, unsigned long dwData, bool bLast) {}

    CLifeLinker()
    {
        m_dwOwnerId = ((unsigned long)this & 0xffffff) | 0x77000000;
        m_cLinks.SetSimpleCopy(true);
        m_dwUnk1c = (unsigned long)-1;
    }
    virtual ~CLifeLinker();

    // link to pcLink, storing dwData with it (0 keeps the old value of an
    // existing link); bBoth also links pcLink back to us. Out-of-line copy at
    // 0x4c9250.
    void Link(CLifeLinker* pcLink, unsigned long dwData, bool bBoth)
    {
#line 132
        AOA_ASSERT(pcLink != this);
        if (bBoth)
            pcLink->Link(this, 0, false);
        for (unsigned int i = 0; i < m_cLinks.m_uCount; i++)
        {
            if (m_cLinks.m_pacList[i].m_pcLink == pcLink)
            {
                if (dwData)
                    m_cLinks.m_pacList[i].m_dwData = dwData;
                return;
            }
        }
        SLifeLink sLink;
        sLink.m_pcLink = pcLink;
        if (dwData)
            sLink.m_dwData = dwData;
        m_cLinks.Add(sLink);
        OnLink(pcLink->m_dwOwnerId, dwData, !bBoth);
    }

    // drop every link, telling both sides
    void UnlinkAll()
    {
        for (int i = 0; i < (int)m_cLinks.GetCount(); i++)
        {
            SLifeLink* psLink = &m_cLinks[i];
            if (psLink->m_pcLink)
            {
                unsigned long dwId = psLink->m_pcLink->m_dwOwnerId;
                OnUnlink(dwId, psLink->m_dwData, false);
                psLink->m_pcLink->Unlink(this, false);
            }
        }
        m_cLinks.Remove(-1, -1);
    }

    // drop the link to pcLink; bBoth also drops pcLink's link back to us
    void Unlink(CLifeLinker* pcLink, bool bBoth);

    // pass (dwArg1, dwArg2) to every partner stored with dwData (0: all);
    // returns how many heard it
    int Notify(unsigned long dwData, unsigned long dwArg1, unsigned long dwArg2)
    {
        int iCount = 0;
        for (unsigned int i = 0; i < m_cLinks.m_uCount; i++)
        {
            if (dwData == 0 || m_cLinks.m_pacList[i].m_dwData == dwData)
            {
                iCount++;
                m_cLinks.m_pacList[i].m_pcLink->OnNotify(m_dwOwnerId, dwArg1, dwArg2);
            }
        }
        return iCount;
    }

    // the partner stored with dwData, or NULL
    CLifeLinker* FindLink(unsigned long dwData)
    {
        for (unsigned int i = 0; i < m_cLinks.m_uCount; i++)
            if (m_cLinks.m_pacList[i].m_dwData == dwData)
                return m_cLinks.m_pacList[i].m_pcLink;
        return NULL;
    }

    // the same by the original's name (assert text), written out again: calling
    // FindLink here would be an inline level too many
    CLifeLinker* GetLinkByData(unsigned long dwData)
    {
        for (unsigned int i = 0; i < m_cLinks.m_uCount; i++)
            if (m_cLinks.m_pacList[i].m_dwData == dwData)
                return m_cLinks.m_pacList[i].m_pcLink;
        return NULL;
    }

    // the same, never expanded inline (0x540770, in DxShotHit.cpp)
    CLifeLinker* LookUpLink(unsigned long dwData);

    bool IsLinked(CLifeLinker* pcLink)
    {
        for (unsigned int i = 0; i < m_cLinks.m_uCount; i++)
            if (m_cLinks.m_pacList[i].m_pcLink == pcLink)
                return true;
        return false;
    }

    // the value stored with the link to pcLink, or 0
    unsigned long GetLinkData(CLifeLinker* pcLink)
    {
        for (unsigned int i = 0; i < m_cLinks.m_uCount; i++)
            if (m_cLinks.m_pacList[i].m_pcLink == pcLink)
                return m_cLinks.m_pacList[i].m_dwData;
        return 0;
    }

    // change the value stored with the link to pcLink
    void SetLinkData(CLifeLinker* pcLink, unsigned long dwData)
    {
        bool bLinkFound = false;
        for (unsigned int i = 0; i < m_cLinks.m_uCount && !bLinkFound; i++)
        {
            if (m_cLinks.m_pacList[i].m_pcLink == pcLink)
            {
                bLinkFound = true;
                m_cLinks.m_pacList[i].m_dwData = dwData;
            }
        }
#line 209
        AOA_ASSERT(bLinkFound);
    }

    CVarArray<SLifeLink> m_cLinks;      // +0x04
    unsigned long        m_dwOwnerId;   // +0x18 passed to partners
    unsigned long        m_dwUnk1c;     // +0x1c
};

inline CLifeLinker::~CLifeLinker()
{
    UnlinkAll();
}

inline void CLifeLinker::Unlink(CLifeLinker* pcLink, bool bBoth)
{
    long lIndex = -1;
    for (long i = 0; i < (long)m_cLinks.m_uCount; i++)
    {
        if (m_cLinks.m_pacList[i].m_pcLink == pcLink)
        {
            lIndex = i;
            break;
        }
    }
#line 184
    AOA_ASSERT(lIndex >= 0);
    SLifeLink* psLink = &m_cLinks.m_pacList[lIndex];
    unsigned long dwId = psLink->m_pcLink->m_dwOwnerId;
    OnUnlink(dwId, psLink->m_dwData, !bBoth);
    if (bBoth)
        psLink->m_pcLink->Unlink(this, false);
    m_cLinks.Remove(lIndex, lIndex);
}

// The base of the Direct3D meshes and objects and of the ship systems. It adds
// nothing but a vtable of its own (0x59dff0). Placeholder name.
// VTABLE: AOA_2_8_0 0x59dff0
class CLifeLinkItem : public CLifeLinker
{
public:
    virtual void Unknown4(unsigned long dwArg) {}       // slot 4: empty everywhere, nothing calls it
};

#endif
