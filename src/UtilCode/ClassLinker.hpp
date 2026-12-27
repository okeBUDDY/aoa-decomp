// Objects that tell the views linked to them what changed
// (original: ..\..\Src\UtilCode\ClassLinker.hpp). Class names are placeholders.
#ifndef CLASSLINKER_HPP
#define CLASSLINKER_HPP

#include "PtrDList.hpp"
#include "VarArray.hpp"
#include "LinkList.hpp"

template <class LINKER> class CLinkedView;

// The object base a ship system shares with other scene objects (vtable
// 0x59e004, scalar deleting dtor 0x4dae20). Placeholder name and slots.
template <class SELF>
class CClassLinker
{
public:
    typedef CLinkedView<SELF> CView;
    typedef CPtrDNode<CView> CNode;

    CClassLinker()
    {
        m_pcSelf = (SELF*)this;
        m_dwHeld = 0;
        m_cPending.SetUnique(true);
    }
    virtual ~CClassLinker() { RemoveView(NULL); }              // slot 0
    virtual void OnAddView(CView*) {}                       // slot 1 0x44e7f0
    virtual void OnRemoveView(CView*) {}                       // slot 2 0x44e7f0

    // slot 3 (0x4b4c60, original ..\..\Src\UtilCode\ClassLinker.hpp):
    // drop one view, or every view when pcView is NULL
    virtual void RemoveView(CView* pcView)
    {
        if (pcView)
        {
            unsigned long dwViewId = pcView->m_dwViewId;
            CNode* pcNode = FindView(dwViewId);
#line 115
            AOA_ASSERT(pcNode);
            pcView = pcNode->m_pcItem;
#line 118
            AOA_ASSERT(pcView);
            OnRemoveView(pcView);
            pcView->Unlink(0xffff);
            delete pcNode;
        }
        else
        {
            for (CNode* pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                pcView = pcNode->m_pcItem;
                if (pcView)
                {
                    OnRemoveView(pcView);
                    pcView->Unlink(0xffff);
                }
            }
            m_cViews.RemoveAll();
        }
        RebuildIndex();
    }

    // link a view that is not linked yet
    void AddView(CView* pcView)
    {
        unsigned long dwViewId = pcView->GetViewId();
        m_cViews.AddItem(pcView, dwViewId, false);
        RebuildIndex();
        pcView->SetLinker(this, 0xffff);
        OnAddView(pcView);
    }

    // refill m_cIndex with the view nodes in list order (0x4dae80)
    void RebuildIndex()
    {
        unsigned int uCount = m_cViews.GetCount();
        m_cIndex.RemoveAll();
        m_cIndex.AddNew(uCount);
        int i = 0;
        for (CNode* pcNode = m_cViews.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
            m_cIndex[i++] = pcNode;
    }

    CNode* FindView(unsigned long dwId)
    {
        for (CNode* pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->m_dwNodeID == dwId)
                return pcNode;
        }
        return NULL;
    }

    // whether changes go to the views at once (0x4b5240)
    bool CanNotify()
    {
        if (!m_dwHeld)
        {
            if (GetViewData(0) != 0)
                return true;
        }
        return false;
    }

    SELF* GetSelf() { return m_pcSelf; }

    // Tell every view that uWhat changed. While updates are held (m_dwHeld)
    // or there is no first view, remember uWhat instead (0 = everything) so
    // it can be sent later. Inlined into its callers (ClassLinker.hpp).
    void NotifyViews(unsigned int uWhat, int iArg)
    {
        if (CanNotify())
        {
            for (CNode* pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
                UpdateView(pcNode->GetItem(), uWhat, iArg);
            CLinkIDNode<unsigned int, unsigned int>* pcHeld = m_cPending.Find(uWhat);
            if (pcHeld)
                pcHeld->DeleteNode();
        }
        else if (GetViewCount())
        {
            if (uWhat == 0)
                m_cPending.RemoveAll();
            if (!m_cPending.GetItem(0))
                m_cPending.AddItem(uWhat, uWhat);
        }
    }

    CView* GetView(int iIndex)
    {
        return m_cIndex.GetCount() ? m_cIndex[iIndex]->GetItem() : NULL;
    }

    // slot 4 0x4b4e10: field +8 of view iIndex's item, 0 without one
    virtual unsigned long GetViewData(int iIndex)
    {
        CView* pcView = GetView(iIndex);
        if (pcView)
            return (unsigned long)pcView->m_pcSelf;
        return 0;
    }
    virtual unsigned int GetViewCount() { return m_cViews.m_uNodeCount; }   // slot 5 0x4d1970
    // slot 6 0x4b5190: report what iWhat names to pcGenView
    virtual void UpdateView(CView* pcGenView, int iWhat, int iArg)
    {
#line 252
        AOA_ASSERT(pcGenView);
        pcGenView->OnUpdate(iWhat);
    }

    CPtrDataList<CView>                   m_cViews;             // +0x04
    CVarArray<CNode*>                     m_cIndex;             // +0x14
    CLinkIDList<unsigned int>             m_cPending;           // +0x28 changes held back (ids)
    SELF*                                 m_pcSelf;             // +0x38
    unsigned long                         m_dwHeld;             // +0x3c
};

// A view linked to a CClassLinker: what a class derives from to be told of the
// changes of a LINKER.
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
            m_pcLinker->RemoveView(this);
        }
    }
    void NotifyUnlinked() { LINKER* pcSelf = m_pcLinker->m_pcSelf; OnUnlinked(pcSelf); }
    virtual void OnLinked(LINKER* pcSelf) {}      // slot 1 0x44e7f0
    virtual void SetLinker(CClassLinker<LINKER>* pcLinkBase, DWORD dwFlags)   // slot 2 0x455d10
    {
#line 346
        AOA_ASSERT(pcLinkBase);
        if (m_pcLinker)
            m_pcLinker->RemoveView(this);
        if (dwFlags == 0xffff)
            m_pcLinker = pcLinkBase;
        else
        {
            pcLinkBase->AddView(this);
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
                m_pcLinker->RemoveView(this);
        }
    }
    virtual void OnUpdate(int iWhat) {}                         // slot 5 0x44e7f0

    unsigned long GetViewId() const { return m_dwViewId; }

    CClassLinker<LINKER>* m_pcLinker;   // +0x04
    CLinkedView* m_pcSelf;              // +0x08
    DWORD        m_dwViewId;            // +0x0c
};

#endif
