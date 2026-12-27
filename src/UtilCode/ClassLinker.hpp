// Objects that tell the views linked to them what changed
// (original: ..\..\Src\UtilCode\ClassLinker.hpp). Class names are placeholders.
#ifndef CLASSLINKER_HPP
#define CLASSLINKER_HPP

#include "PtrDList.hpp"
#include "VarArray.hpp"
#include "LinkList.hpp"

// What a scene object reports its state to (UpdateView). Placeholder: only
// the slots the ship systems call are named.
class IGenObjView
{
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void OnUpdate(int iArg);                           // slot 5
    virtual void OnData(const void* pvData);                   // slot 6
    virtual void OnItem(const void* pvData);                   // slot 7
    virtual void OnValue(int iValue);                          // slot 8
};

// A view the scene-object base keeps track of (ClassLinker.hpp). Placeholder:
// only the slot and field its removal touches.
class CClassView
{
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2(void* pvLinker, unsigned long dwFlags);  // slot 2
    virtual void Unknown3();
    virtual void Unknown4(unsigned long dwFlags);              // slot 4
    unsigned long GetViewId() const { return m_dwViewId; }
    unsigned long m_dwUnk04;    // +0x04
    unsigned long m_dwUnk08;    // +0x08
    unsigned long m_dwViewId;   // +0x0c node ID of its entry
};

// The views of one kind of linker have a list type of their own: the exe has
// a CPtrDataList Add for each. Placeholder name.
template <class SELF>
class CClassViewOf
{
public:
    virtual ~CClassViewOf();
};

// The object base a ship system shares with other scene objects (vtable
// 0x59e004, scalar deleting dtor 0x4dae20). Placeholder name and slots.
template <class SELF>
class CClassLinker
{
public:
    typedef CPtrDNode<CClassView> CNode;

    CClassLinker()
    {
        m_pcSelf = (SELF*)this;
        m_dwUnk3c = 0;
        m_cPending.SetUnique(true);
    }
    virtual ~CClassLinker() { RemoveView(NULL); }              // slot 0
    virtual void Unknown1(CClassView*) {}                       // slot 1 0x44e7f0
    virtual void Unknown2(CClassView*) {}                       // slot 2 0x44e7f0

    // slot 3 (0x4b4c60, original ..\..\Src\UtilCode\ClassLinker.hpp):
    // drop one view, or every view when pcView is NULL
    virtual void RemoveView(CClassView* pcView)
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
            Unknown2(pcView);
            pcView->Unknown4(0xffff);
            delete pcNode;
        }
        else
        {
            for (CNode* pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            {
                pcView = pcNode->m_pcItem;
                if (pcView)
                {
                    Unknown2(pcView);
                    pcView->Unknown4(0xffff);
                }
            }
            m_cViews.RemoveAll();
        }
        RebuildIndex();
    }

    // link a view that is not linked yet
    void AddView(CClassView* pcView)
    {
        unsigned long dwViewId = pcView->GetViewId();
        ((CPtrDataList< CClassViewOf<SELF> >&)m_cViews).AddItem((CClassViewOf<SELF>*)pcView, dwViewId, false);
        RebuildIndex();
        pcView->Unknown2(this, 0xffff);
        Unknown1(pcView);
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
            if (pcNode->m_dwUnk14 == dwId)
                return pcNode;
        }
        return NULL;
    }

    // whether changes go to the views at once (0x4b5240)
    bool CanNotify()
    {
        if (!m_dwUnk3c)
        {
            if (GetViewData(0) != 0)
                return true;
        }
        return false;
    }

    SELF* GetSelf() { return m_pcSelf; }

    // Tell every view that uWhat changed. While updates are held (m_dwUnk3c)
    // or there is no first view, remember uWhat instead (0 = everything) so
    // it can be sent later. Inlined into its callers (ClassLinker.hpp).
    void NotifyViews(unsigned int uWhat, int iArg)
    {
        if (CanNotify())
        {
            for (CNode* pcNode = m_cViews.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
                UpdateView((IGenObjView*)pcNode->GetItem(), uWhat, iArg);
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

    CClassView* GetView(int iIndex)
    {
        return m_cIndex.GetCount() ? m_cIndex[iIndex]->GetItem() : NULL;
    }

    // slot 4 0x4b4e10: field +8 of view iIndex's item, 0 without one
    virtual unsigned long GetViewData(int iIndex)
    {
        CClassView* pcView = GetView(iIndex);
        if (pcView)
            return pcView->m_dwUnk08;
        return 0;
    }
    virtual unsigned int GetViewCount() { return m_cViews.m_uNodeCount; }   // slot 5 0x4d1970
    // slot 6 0x4b5190: report what iWhat names to pcGenView
    virtual void UpdateView(IGenObjView* pcGenView, int iWhat, int iArg)
    {
#line 252
        AOA_ASSERT(pcGenView);
        pcGenView->OnUpdate(iWhat);
    }

    CPtrDList<CNode>                      m_cViews;             // +0x04
    CVarArray<CNode*>                     m_cIndex;             // +0x14
    CLinkIDList<unsigned int>             m_cPending;           // +0x28 changes held back (ids)
    SELF*                                 m_pcSelf;             // +0x38
    unsigned long                         m_dwUnk3c;            // +0x3c
};

#endif
