// Intrusive doubly linked list of polymorphic nodes
// (original: ..\..\Src\UtilCode\PtrDList.hpp). Only the parts recovered so far.
#ifndef PTRDLIST_HPP
#define PTRDLIST_HPP

#include "AoAAssert.hpp"

template <class T>
class CPtrDList
{
public:
    CPtrDList()
    {
        m_pcLastNode = NULL;
        m_pcFirstNode = NULL;
        m_uNodeCount = 0;
        m_bUnk = false;
    }
    ~CPtrDList()
    {
        RemoveAll();
    }

    // delete every node (each node unlinks itself in its virtual dtor)
    void RemoveAll()
    {
        while (m_pcLastNode != NULL)
            m_pcLastNode->DeleteNode();
#line 591
        AOA_ASSERT(m_uNodeCount == 0);
        AOA_ASSERT(m_pcFirstNode == NULL);
        AOA_ASSERT(m_pcLastNode == NULL);
    }

    T* GetFirstNode() const { return m_pcFirstNode; }
    unsigned int GetCount() const { return m_uNodeCount; }
    T* GetLastNode() const { return m_pcLastNode; }

    T*           m_pcFirstNode;     // +0x00
    T*           m_pcLastNode;      // +0x04
    unsigned int m_uNodeCount;      // +0x08
    bool         m_bUnk;            // +0x0c (list of data nodes: one node per item)
};

// A node holding a pointer to an item (vtable 0x59efb4 for CGfxWin items). It
// links itself at the tail of its parent list when constructed and unlinks
// itself when destroyed, deleting the item if it owns it. Placeholder name.
template <class D>
class CPtrDNode
{
public:
    typedef CPtrDList< CPtrDNode<D> > CList;

    CPtrDNode(CList* pcParentList, D* pcItem, const unsigned long* pdwNodeID = 0)
    {
#line 45
        AOA_ASSERT(pcParentList);
        m_pcParent = pcParentList;
        m_pcNext = 0;
        m_pcPrev = 0;
        CPtrDNode* pcLastNode = m_pcParent->m_pcLastNode;
        if (pcLastNode)
        {
            pcLastNode->m_pcNext = this;
            m_pcPrev = pcLastNode;
        }
        else
        {
#line 58
            AOA_ASSERT(!m_pcParent->m_pcFirstNode);
            m_pcParent->m_pcFirstNode = this;
        }
        m_pcParent->m_pcLastNode = this;
        m_pcParent->m_uNodeCount++;
        m_pcItem = pcItem;
        if (pdwNodeID)
            m_dwUnk14 = *pdwNodeID;
        m_bOwnsItem = true;
    }
    D* GetItem() { return m_pcItem; }
    CPtrDNode* GetNext() const { return m_pcNext; }
    virtual ~CPtrDNode()
    {
#line 78
        AOA_ASSERT(m_pcParent);
        if (m_pcNext)
            m_pcNext->m_pcPrev = m_pcPrev;
        if (m_pcPrev)
            m_pcPrev->m_pcNext = m_pcNext;
        if (m_pcItem && m_bOwnsItem)
        {
            delete m_pcItem;
            m_pcItem = 0;
        }
        if (m_pcParent->m_pcLastNode == this)
        {
#line 91
            AOA_ASSERT(m_pcNext == 0);
            m_pcParent->m_pcLastNode = m_pcPrev;
        }
        if (m_pcParent->m_pcFirstNode == this)
        {
#line 98
            AOA_ASSERT(m_pcPrev == 0);
            m_pcParent->m_pcFirstNode = m_pcNext;
        }
#line 103
        AOA_ASSERT(m_pcParent->m_uNodeCount > 0);
        m_pcParent->m_uNodeCount--;
    }

    virtual void SetNodeID(const unsigned long& rdwNodeID) { m_dwUnk14 = rdwNodeID; }   // slot 1 0x441aa0
    unsigned long GetNodeID() const { return m_dwUnk14; }

    // relink this node right after pcRefNode
    void MoveAfter(CPtrDNode* pcRefNode)
    {
#line 130
        AOA_ASSERT(pcRefNode);
        AOA_ASSERT(m_pcParent);
        if (pcRefNode == this || pcRefNode == m_pcPrev)
            return;
        if (m_pcNext)
            m_pcNext->m_pcPrev = m_pcPrev;
        if (m_pcPrev)
            m_pcPrev->m_pcNext = m_pcNext;
        if (m_pcParent->m_pcLastNode == this)
        {
#line 146
            AOA_ASSERT(m_pcNext == 0);
            m_pcParent->m_pcLastNode = m_pcPrev;
        }
        if (m_pcParent->m_pcLastNode == pcRefNode)
        {
#line 153
            AOA_ASSERT(pcRefNode->m_pcNext == 0);
            m_pcParent->m_pcLastNode = this;
        }
        if (m_pcParent->m_pcFirstNode == this)
        {
#line 160
            AOA_ASSERT(m_pcPrev == 0);
            m_pcParent->m_pcFirstNode = m_pcNext;
        }
        CPtrDNode* pcNext = pcRefNode->m_pcNext;
        pcRefNode->m_pcNext = this;
        m_pcPrev = pcRefNode;
        m_pcNext = pcNext;
        if (pcNext)
            pcNext->m_pcPrev = this;
    }

    // relink this node right before pcRefNode
    void MoveBefore(CPtrDNode* pcRefNode)
    {
#line 179
        AOA_ASSERT(pcRefNode);
        AOA_ASSERT(m_pcParent);
        if (pcRefNode == this || pcRefNode == m_pcNext)
            return;
        if (m_pcNext)
            m_pcNext->m_pcPrev = m_pcPrev;
        if (m_pcPrev)
            m_pcPrev->m_pcNext = m_pcNext;
        if (m_pcParent->m_pcLastNode == this)
        {
#line 195
            AOA_ASSERT(m_pcNext == 0);
            m_pcParent->m_pcLastNode = m_pcPrev;
        }
        if (m_pcParent->m_pcFirstNode == this)
        {
#line 202
            AOA_ASSERT(m_pcPrev == 0);
            m_pcParent->m_pcFirstNode = m_pcNext;
        }
        if (m_pcParent->m_pcFirstNode == pcRefNode)
        {
#line 209
            AOA_ASSERT(pcRefNode->m_pcPrev == 0);
            m_pcParent->m_pcFirstNode = this;
        }
        CPtrDNode* pcPrev = pcRefNode->m_pcPrev;
        pcRefNode->m_pcPrev = this;
        m_pcPrev = pcPrev;
        m_pcNext = pcRefNode;
        if (pcPrev)
            pcPrev->m_pcNext = this;
    }

    // unlink and delete this node; safe on NULL (a copy is at 0x455e40)
    void DeleteNode()
    {
        if (this)
            delete this;
    }

    CPtrDNode* m_pcPrev;            // +0x04
    CPtrDNode* m_pcNext;            // +0x08
    CList*     m_pcParent;          // +0x0c
    D*         m_pcItem;            // +0x10
    unsigned long m_dwUnk14;        // +0x14
    bool       m_bOwnsItem;         // +0x18
};

// A list of item nodes. Placeholder name.
template <class D>
class CPtrDataList : public CPtrDList< CPtrDNode<D> >
{
public:
    typedef CPtrDNode<D> CNode;

    CNode* FindNode(D* pcItem)
    {
        for (CNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem == pcItem)
                return pcNode;
        return 0;
    }

    CNode* FindNodeByID(const unsigned long& rdwNodeID)
    {
        for (CNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetNodeID() == rdwNodeID)
                return pcNode;
        return 0;
    }

    CNode* Add(D* pcItem, const unsigned long& rdwNodeID, bool bOwnsItem);
    CNode* Add(D* pcItem, bool bOwnsItem);
    // Add, returning the item its node holds
    D* AddItem(D* pcItem, const unsigned long& rdwNodeID, bool bOwnsItem)
    {
        return Add(pcItem, rdwNodeID, bOwnsItem)->m_pcItem;
    }
    D* AddItem(D* pcItem, bool bOwnsItem) { return Add(pcItem, bOwnsItem)->m_pcItem; }
};

// add an item under a node ID; with m_bUnk set an existing node for the same
// ID is replaced
template <class D>
CPtrDNode<D>* CPtrDataList<D>::Add(D* pcItem, const unsigned long& rdwNodeID, bool bOwnsItem)
{
#line 382
    AOA_ASSERT(pcItem);
    if (m_bUnk)
    {
        CNode* pcFound = FindNode(pcItem);
        if (pcFound)
        {
#line 396
            AOA_ASSERT(pcFound->GetNodeID() == rdwNodeID);
            return pcFound;
        }
        CNode* pcOld = FindNodeByID(rdwNodeID);
        if (pcOld)
            delete pcOld;
    }
    CNode* pcNode = new CNode(this, pcItem, &rdwNodeID);
#line 415
    AOA_ASSERT(pcNode == m_pcLastNode);
    pcNode->m_bOwnsItem = bOwnsItem;
    return m_pcLastNode;
}

template <class D>
CPtrDNode<D>* CPtrDataList<D>::Add(D* pcItem, bool bOwnsItem)
{
#line 430
    AOA_ASSERT(pcItem);
    if (m_bUnk)
    {
        CNode* pcFound = FindNode(pcItem);
        if (pcFound)
        {
            pcFound->m_bOwnsItem |= bOwnsItem;
            return pcFound;
        }
    }
    CNode* pcNode = new CNode(this, pcItem);
#line 448
    AOA_ASSERT(pcNode == m_pcLastNode);
    pcNode->m_bOwnsItem = bOwnsItem;
    return m_pcLastNode;
}

#endif
