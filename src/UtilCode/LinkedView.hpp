// The other half of ClassLinker.hpp, whose code is in the same file in the
// original; apart here because several matches depend on how much a file declares.
#ifndef LINKEDVIEW_HPP
#define LINKEDVIEW_HPP

#include "ClassLinker.hpp"

// A view linked to a CClassLinker: the other half of
// CClassView, which only names what the linker itself touches.
template <class LINKER>
class CLinkedView
{
public:
    CLinkedView()
    {
        m_pcSelf = this;
        m_pcLinker = NULL;
        m_dwViewId = ((DWORD)this & 0xffffff) | 0x14000000;
    }
    virtual ~CLinkedView()                                      // slot 0 0x455e00
    {
        if (m_pcLinker)
        {
            NotifyUnlinked();
            m_pcLinker->RemoveView((CClassView*)this);
        }
    }
    void NotifyUnlinked() { LINKER* pcSelf = m_pcLinker->m_pcSelf; OnUnlinked(pcSelf); }
    virtual void OnLinked(LINKER* pcSelf) {}      // slot 1 0x44e7f0
    virtual void SetLinker(CClassLinker<LINKER>* pcLinkBase, DWORD dwFlags)   // slot 2 0x455d10
    {
#line 346 "..\\..\\Src\\UtilCode\\ClassLinker.hpp"
        AOA_ASSERT(pcLinkBase);
        if (m_pcLinker)
            m_pcLinker->RemoveView((CClassView*)this);
        if (dwFlags == 0xffff)
            m_pcLinker = pcLinkBase;
        else
        {
            pcLinkBase->AddView((CClassView*)this);
            m_pcLinker = pcLinkBase;
        }
        OnLinked(m_pcLinker->m_pcSelf);
    }
    virtual void OnUnlinked(LINKER* pcSelf) {}    // slot 3 0x44e7f0
    virtual void Unlink(DWORD dwFlags)                          // slot 4 0x40e380
    {
        if (m_pcLinker)
        {
            OnUnlinked(m_pcLinker->m_pcSelf);
            if (dwFlags == 0xffff)
                m_pcLinker = NULL;
            else
                m_pcLinker->RemoveView((CClassView*)this);
        }
    }
    virtual void OnUpdate(int iWhat) {}                         // slot 5 0x44e7f0

    CClassLinker<LINKER>* m_pcLinker;   // +0x04
    CLinkedView* m_pcSelf;              // +0x08
    DWORD        m_dwViewId;            // +0x0c
};

#endif
