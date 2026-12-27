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
    bool HasUniqueIDs() const { return m_bUnk; }

    T*           m_pcFirstNode;     // +0x00
    T*           m_pcLastNode;      // +0x04
    unsigned int m_uNodeCount;      // +0x08
    bool         m_bUnk;            // +0x0c (list of data nodes: one node per item)
};

// The type of a node's ID; the key manager's lists specialize it (one byte).
template <class D>
struct CPtrNodeID
{
    typedef unsigned long ID;
};

template <class D> class CPtrDataList;

// A node holding a pointer to an item (vtable 0x59efb4 for CGfxWin items). It
// links itself at the tail of its parent list when constructed and unlinks
// itself when destroyed, deleting the item if it owns it. Placeholder name.
template <class D>
class CPtrDNode
{
public:
    typedef CPtrDataList<D> CList;
    typedef typename CPtrNodeID<D>::ID ID;

    CPtrDNode(CList* pcParentList, D* pcItem, const ID* pdwNodeID = 0)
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
            m_dwNodeID = *pdwNodeID;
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

    virtual void SetNodeID(const ID& rdwNodeID) { m_dwNodeID = rdwNodeID; }   // slot 1 0x441aa0
    ID GetNodeID() const { return m_dwNodeID; }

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
    ID         m_dwNodeID;          // +0x14
    bool       m_bOwnsItem;         // +0x18
};

// A list of item nodes. Placeholder name.
template <class D>
class CPtrDataList
{
public:
    typedef CPtrDNode<D> CNode;

    CPtrDataList()
    {
        m_pcLastNode = NULL;
        m_pcFirstNode = NULL;
        m_uNodeCount = 0;
        m_bUnk = false;
    }
    ~CPtrDataList()
    {
        RemoveAll();
    }
    void SetUnique(bool b) { m_bUnk = b; }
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
    // node uIndex or its item, NULL past the end (placeholder names)
    CNode* GetNodeAt(unsigned int uIndex)       // 0x422490
    {
        if (uIndex >= m_uNodeCount)
            return NULL;
        CNode* pcNode = m_pcFirstNode;
        for (unsigned int i = 0; i < uIndex && pcNode; i++)
            pcNode = pcNode->m_pcNext;
#line 351
        AOA_ASSERT(pcNode != NULL);
        return pcNode;
    }
    // the same as GetItemAt, by a call of GetNodeAt (placeholder name)
    D* GetNodeItem(unsigned int uIndex)
    {
        CNode* pcNode = GetNodeAt(uIndex);
        return pcNode ? pcNode->m_pcItem : NULL;
    }
    D* GetItemAt(unsigned int uIndex)
    {
        if (uIndex < m_uNodeCount)
        {
            CNode* pcNode = m_pcFirstNode;
            for (unsigned int i = 0; i < uIndex && pcNode; i++)
                pcNode = pcNode->m_pcNext;
#line 351
            AOA_ASSERT(pcNode != NULL);
            return pcNode->m_pcItem;
        }
        return NULL;
    }
    // add an item under a node ID; with m_bUnk set an existing node for the same
    // ID is replaced
    CNode* Add(D* pcItem, const unsigned long& rcID, bool bOwnsItem)
    {
#line 382
        AOA_ASSERT(pcItem);
        if (m_bUnk)
        {
            CNode* pcNode = FindNode(pcItem);
            if (pcNode)
            {
#line 396
                AOA_ASSERT(pcNode->GetNodeID() == rcID);
                return pcNode;
            }
            CNode* pcOld = FindNodeByID(rcID);
            if (pcOld)
                delete pcOld;
        }
        CNode* pcNode = new CNode(this, pcItem, &rcID);
#line 415
        AOA_ASSERT(pcNode == m_pcLastNode);
        pcNode->m_bOwnsItem = bOwnsItem;
        return m_pcLastNode;
    }
    CNode* Add(D* pcItem, bool bOwnsItem)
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
    // Add, returning the item its node holds
    D* AddItem(D* pcItem, const unsigned long& rdwNodeID, bool bOwnsItem)
    {
        return Add(pcItem, rdwNodeID, bOwnsItem)->m_pcItem;
    }
    D* AddItem(D* pcItem, bool bOwnsItem)       // 0x4c97d0; the local keeps it a call there
    {
        CNode* pcNode = Add(pcItem, bOwnsItem);
        return pcNode->m_pcItem;
    }
    // a new item that the list owns
    CNode* AddNew() { return Add(new D, true); }
    // Add or AddNew, returning the item (ShipSysBar.cpp's order shows that such members stood between)
    D* AddItem() { return AddNew()->GetItem(); }
    D* AddItem(D* pcItem) { return Add(pcItem, true)->GetItem(); }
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
    CNode* GetFirstNode() const { return m_pcFirstNode; }
    unsigned int GetCount() const { return m_uNodeCount; }
    CNode* GetLastNode() const { return m_pcLastNode; }
    bool HasUniqueIDs() const { return m_bUnk; }

    CNode*           m_pcFirstNode;     // +0x00
    CNode*           m_pcLastNode;      // +0x04
    unsigned int m_uNodeCount;      // +0x08
    bool         m_bUnk;            // +0x0c (list of data nodes: one node per item)
};

// The same node with an ID of any type; the original has one template for both.
template <class D, class ID>
class CPtrIDNode
{
public:
    typedef CPtrDList< CPtrIDNode<D, ID> > CList;

    CPtrIDNode(CList* pcParentList, D* pcItem, const ID* pcID = 0)
    {
#line 45
        AOA_ASSERT(pcParentList);
        m_pcParent = pcParentList;
        m_pcNext = 0;
        m_pcPrev = 0;
        CPtrIDNode* pcLastNode = m_pcParent->m_pcLastNode;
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
        if (pcID)
            m_cID = *pcID;
        m_bOwnsItem = true;
    }
    D* GetItem() { return m_pcItem; }
    CPtrIDNode* GetNext() const { return m_pcNext; }
    virtual ~CPtrIDNode()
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

    virtual void SetNodeID(const ID& rcID) { m_cID = rcID; }
    const ID& GetNodeID() const { return m_cID; }
    void DeleteNode()
    {
        if (this)
            delete this;
    }

    CPtrIDNode* m_pcPrev;           // +0x04
    CPtrIDNode* m_pcNext;           // +0x08
    CList*      m_pcParent;         // +0x0c
    D*          m_pcItem;           // +0x10
    ID          m_cID;              // +0x14
    bool        m_bOwnsItem;
};

template <class D, class ID>
class CPtrIDList : public CPtrDList< CPtrIDNode<D, ID> >
{
public:
    typedef CPtrIDNode<D, ID> CNode;

    CNode* FindNode(D* pcItem)
    {
        for (CNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem == pcItem)
                return pcNode;
        return 0;
    }
    CNode* FindNodeByID(const ID& rcID)
    {
        for (CNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->GetNodeID() == rcID)
                return pcNode;
        return 0;
    }
    D* FindItemByID(const ID& rcID)
    {
        CNode* pcNode = FindNodeByID(rcID);
        return pcNode ? pcNode->m_pcItem : NULL;
    }
    CNode* Add(D* pcItem, const ID& rcID, bool bOwnsItem)
    {
        CNode* pcNode;
#line 382
        AOA_ASSERT(pcItem);
        if (HasUniqueIDs())
        {
            pcNode = FindNode(pcItem);
            if (pcNode)
            {
#line 396
                AOA_ASSERT(pcNode->GetNodeID() == rcID);
                return pcNode;
            }
            pcNode = FindNodeByID(rcID);
            if (pcNode)
                delete pcNode;
        }
        pcNode = new CNode(this, pcItem, &rcID);
#line 415
        AOA_ASSERT(pcNode == m_pcLastNode);
        pcNode->m_bOwnsItem = bOwnsItem;
        return m_pcLastNode;
    }
    CNode* Add(D* pcItem, bool bOwnsItem)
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
};

#endif
