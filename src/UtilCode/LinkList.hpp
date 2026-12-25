// Linked list node with an owned payload (vtable 0x59fa20 holds only SetKey;
// the destructor is not virtual). Original name and file unknown. The head
// node owns the list: destroying it deletes every other node.
#ifndef LINKLIST_HPP
#define LINKLIST_HPP

#include "AoAAssert.hpp"

template <class T>
class CLinkList
{
public:
    CLinkList()
    {
        m_pcNext = NULL;
        m_pcPrev = NULL;
        m_pcData = NULL;
    }
    ~CLinkList();

    virtual void SetKey(const unsigned int& ruKey) { m_uKey = ruKey; }

    CLinkList* GetHead()
    {
        CLinkList* pcNode = this;
        while (pcNode->m_pcPrev != NULL)
            pcNode = pcNode->m_pcPrev;
        return pcNode;
    }
    CLinkList* GetTail()
    {
        CLinkList* pcNode = this;
        while (pcNode->m_pcNext != NULL)
            pcNode = pcNode->m_pcNext;
        return pcNode;
    }

    CLinkList* Find(const unsigned int& ruKey);
    // payload of the node with the given key, or NULL
    T* Get(unsigned int uKey)
    {
        CLinkList* pcNode = Find(uKey);
        return pcNode != NULL ? pcNode->m_pcData : NULL;
    }

    CLinkList* m_pcNext;    // +0x04
    CLinkList* m_pcPrev;    // +0x08
    T*         m_pcData;    // +0x0c
    unsigned int m_uKey;    // +0x10
};

template <class T>
CLinkList<T>::~CLinkList()
{
    if (m_pcPrev == NULL)
    {
        // head node: delete every other node, from the tail back
        CLinkList* pcHead = GetHead();
        CLinkList* pcNode = GetTail();
        while (pcNode->m_pcPrev != NULL)
        {
            pcNode = pcNode->m_pcPrev;
            if (pcNode->m_pcNext != pcHead && pcNode->m_pcNext != NULL)
            {
                delete pcNode->m_pcNext;
                pcNode->m_pcNext = NULL;
            }
        }
        pcNode->m_pcNext = NULL;
        pcNode->m_pcPrev = NULL;
        if (pcNode->m_pcData != NULL)
        {
            delete pcNode->m_pcData;
            pcNode->m_pcData = NULL;
        }
    }
    else
    {
        m_pcPrev->m_pcNext = m_pcNext;
        if (m_pcNext != NULL)
            m_pcNext->m_pcPrev = m_pcPrev;
    }
    if (m_pcData != NULL)
    {
        delete m_pcData;
        m_pcData = NULL;
    }
}

// node with the given key, searching from the head of the list
template <class T>
CLinkList<T>* CLinkList<T>::Find(const unsigned int& ruKey)
{
    CLinkList* pcNode = this;
    while (pcNode->m_pcPrev != NULL)
        pcNode = pcNode->m_pcPrev;
    while (pcNode != NULL)
    {
        if (pcNode->m_uKey == ruKey)
            return pcNode;
        pcNode = pcNode->m_pcNext;
    }
    return NULL;
}

// The list classes the asserts in LinkList.hpp come from: a doubly linked list
// of nodes that carry an item pointer and an ID (GetNodeID). The class names
// are not in the exe; these are placeholders. Every node has a virtual dtor that
// unlinks it from its parent list.
template <class T, class ID> class CLinkIDList;

template <class T, class ID>
class CLinkIDNode
{
public:
    // link a new node at the tail of pcParentList, with a new item
    CLinkIDNode(CLinkIDList<T, ID>* pcParentList)
    {
#line 43
        AOA_ASSERT(pcParentList);
        m_pcParent = pcParentList;
        m_pcNext = 0;
        m_pcPrev = 0;
        CLinkIDNode* pcLastNode = m_pcParent->m_pcLastNode;
        if (pcLastNode)
        {
            pcLastNode->m_pcNext = this;
            m_pcPrev = pcLastNode;
        }
        else
        {
#line 56
            AOA_ASSERT(!m_pcParent->m_pcFirstNode);
            m_pcParent->m_pcFirstNode = this;
        }
        m_pcParent->m_pcLastNode = this;
        m_pcItem = new T;
#line 63
        AOA_ASSERT(m_pcItem);
        m_pcParent->m_uNodeCount++;
    }
    // the same with an ID, which the new item gets too
    CLinkIDNode(CLinkIDList<T, ID>* pcParentList, const ID& rcID)
    {
#line 72
        AOA_ASSERT(pcParentList);
        m_pcParent = pcParentList;
        m_pcNext = 0;
        m_pcPrev = 0;
        CLinkIDNode* pcLastNode = m_pcParent->m_pcLastNode;
        if (pcLastNode)
        {
            pcLastNode->m_pcNext = this;
            m_pcPrev = pcLastNode;
        }
        else
        {
#line 85
            AOA_ASSERT(!m_pcParent->m_pcFirstNode);
            m_pcParent->m_pcFirstNode = this;
        }
        m_pcParent->m_pcLastNode = this;
        m_pcParent->m_uNodeCount++;
        m_pcItem = new T(rcID);
#line 95
        AOA_ASSERT(m_pcItem);
        m_cID = rcID;
    }
    virtual ~CLinkIDNode()
    {
#line 102
        AOA_ASSERT(m_pcParent);
        if (m_pcNext)
            m_pcNext->m_pcPrev = m_pcPrev;
        if (m_pcPrev)
            m_pcPrev->m_pcNext = m_pcNext;
        if (m_pcItem)
        {
            delete m_pcItem;
            m_pcItem = 0;
        }
        if (m_pcParent->m_pcLastNode == this)
        {
#line 114
            AOA_ASSERT(m_pcNext == 0);
            m_pcParent->m_pcLastNode = m_pcPrev;
        }
        if (m_pcParent->m_pcFirstNode == this)
        {
#line 121
            AOA_ASSERT(m_pcPrev == 0);
            m_pcParent->m_pcFirstNode = m_pcNext;
        }
#line 126
        AOA_ASSERT(m_pcParent->m_uNodeCount > 0);
        m_pcParent->m_uNodeCount--;
    }
    // move this node to just after pcRefNode (out-of-line copy at 0x4e0060)
    void MoveAfter(CLinkIDNode* pcRefNode)
    {
#line 147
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
#line 163
            AOA_ASSERT(m_pcNext == 0);
            m_pcParent->m_pcLastNode = m_pcPrev;
        }
        if (m_pcParent->m_pcLastNode == pcRefNode)
        {
#line 170
            AOA_ASSERT(pcRefNode->m_pcNext == 0);
            m_pcParent->m_pcLastNode = this;
        }
        if (m_pcParent->m_pcFirstNode == this)
        {
#line 177
            AOA_ASSERT(m_pcPrev == 0);
            m_pcParent->m_pcFirstNode = m_pcNext;
        }
        CLinkIDNode* pcNext = pcRefNode->m_pcNext;
        pcRefNode->m_pcNext = this;
        m_pcPrev = pcRefNode;
        m_pcNext = pcNext;
        if (pcNext)
            pcNext->m_pcPrev = this;
    }
    // move this node to just before pcRefNode
    void MoveBefore(CLinkIDNode* pcRefNode)
    {
#line 196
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
#line 212
            AOA_ASSERT(m_pcNext == 0);
            m_pcParent->m_pcLastNode = m_pcPrev;
        }
        if (m_pcParent->m_pcFirstNode == this)
        {
#line 219
            AOA_ASSERT(m_pcPrev == 0);
            m_pcParent->m_pcFirstNode = m_pcNext;
        }
        if (m_pcParent->m_pcFirstNode == pcRefNode)
        {
#line 226
            AOA_ASSERT(pcRefNode->m_pcPrev == 0);
            m_pcParent->m_pcFirstNode = this;
        }
        CLinkIDNode* pcPrev = pcRefNode->m_pcPrev;
        pcRefNode->m_pcPrev = this;
        m_pcPrev = pcPrev;
        m_pcNext = pcRefNode;
        if (pcPrev)
            pcPrev->m_pcNext = this;
    }
    virtual void SetNodeID(const ID& rcID) { m_cID = rcID; }

    const ID& GetNodeID() const { return m_cID; }
    // unlink and delete this node; safe on NULL (a copy is at 0x455e40)
    void DeleteNode()
    {
        if (this)
            delete this;
    }

    CLinkIDNode*        m_pcPrev;       // +0x04
    CLinkIDNode*        m_pcNext;       // +0x08
    CLinkIDList<T, ID>* m_pcParent;     // +0x0c
    T*                  m_pcItem;       // +0x10
    ID                  m_cID;          // +0x14
    T* GetItem() { return m_pcItem; }
    CLinkIDNode* GetNext() const { return m_pcNext; }
};

template <class T, class ID = unsigned int>
class CLinkIDList
{
public:
    CLinkIDList()
    {
        m_pcLastNode = NULL;
        m_pcFirstNode = NULL;
        m_uNodeCount = 0;
        m_bUniqueIDs = false;
    }
    void SetUnique(bool b) { m_bUniqueIDs = b; }
    ~CLinkIDList()
    {
        RemoveAll();
    }

    // delete every node (each node unlinks itself)
    void RemoveAll();
    // node with the given ID, or NULL
    CLinkIDNode<T, ID>* Find(const ID& rcID);
    // a new node with ID rcID and a copy of rcItem (placeholder name)
    void AddItem(const ID& rcID, const T& rcItem) { *AddNode(rcID)->m_pcItem = rcItem; }
    // the same as Find, expanded where Find stays a call (placeholder name)
    CLinkIDNode<T, ID>* FindNode(const ID& rcID)
    {
        for (CLinkIDNode<T, ID>* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_cID == rcID)
                return pcNode;
        return NULL;
    }
    // the item of the node with the given ID, or NULL (0x4b5210 for unsigned int)
    T* GetItem(const ID& rcID);
    // the same as GetItem, expanded where that stays a call (placeholder name)
    T* FindItem(const ID& rcID)
    {
        CLinkIDNode<T, ID>* pcNode = Find(rcID);
        return pcNode ? pcNode->m_pcItem : NULL;
    }
    // the node at uIndex, or NULL past the end (a copy is at 0x47a040)
    CLinkIDNode<T, ID>* GetNode(unsigned int uIndex)
    {
        if (uIndex >= m_uNodeCount)
            return NULL;
        CLinkIDNode<T, ID>* pcNode = m_pcFirstNode;
        for (unsigned int i = 0; i < uIndex; i++)
        {
            if (!pcNode)
                break;
            pcNode = pcNode->m_pcNext;
        }
#line 371
        AOA_ASSERT(pcNode != NULL);
        return pcNode;
    }
    // the same for a uIndex that the caller has checked
    CLinkIDNode<T, ID>* GetNodeAt(unsigned int uIndex)
    {
        CLinkIDNode<T, ID>* pcNode = m_pcFirstNode;
        for (unsigned int i = 0; i < uIndex; i++)
        {
            if (!pcNode)
                break;
            pcNode = pcNode->m_pcNext;
        }
#line 371
        AOA_ASSERT(pcNode != NULL);
        return pcNode;
    }
    // the item of the node at uIndex, or NULL
    T* GetItemAt(unsigned int uIndex)
    {
        CLinkIDNode<T, ID>* pcNode = GetNode(uIndex);
        if (pcNode)
            return pcNode->m_pcItem;
        return NULL;
    }
    // move pcNode to position uIndex
    void MoveNode(CLinkIDNode<T, ID>* pcNode, unsigned int uIndex)
    {
        if (uIndex >= m_uNodeCount)
            return;
        CLinkIDNode<T, ID>* pcRefNode = GetNode(uIndex);
        if (pcRefNode->m_pcNext)
            pcNode->MoveBefore(pcRefNode);
        else
            pcNode->MoveAfter(pcRefNode);
    }
    // the item of a new node with ID rcID
    T* AddItem(const ID& rcID) { return AddNode(rcID)->GetItem(); }
    // the item of a new node
    T* AddItem() { return AddNode()->GetItem(); }
    // a new node (and item) at the tail
    CLinkIDNode<T, ID>* AddNode();
    // a new node with ID rcID (0x513960; the body needs LINKLIST_DEFINE_ADDID)
    CLinkIDNode<T, ID>* AddNode(const ID& rcID);

    CLinkIDNode<T, ID>* m_pcFirstNode;  // +0x00
    CLinkIDNode<T, ID>* m_pcLastNode;   // +0x04
    unsigned int        m_uNodeCount;   // +0x08
    bool                m_bUniqueIDs;   // +0x0c

    unsigned int GetCount() const { return m_uNodeCount; }
    CLinkIDNode<T, ID>* GetFirstNode() const { return m_pcFirstNode; }
    bool HasUniqueIDs() const { return m_bUniqueIDs; }
};

#ifdef LINKLIST_DEFINE_FIND
template <class T, class ID>
CLinkIDNode<T, ID>* CLinkIDList<T, ID>::Find(const ID& rcID)
{
    for (CLinkIDNode<T, ID>* pcNode = m_pcFirstNode; pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_cID == rcID)
            return pcNode;
    }
    return NULL;
}

template <class T, class ID>
T* CLinkIDList<T, ID>::GetItem(const ID& rcID)
{
    CLinkIDNode<T, ID>* pcNode = Find(rcID);
    if (pcNode)
        return pcNode->m_pcItem;
    return NULL;
}

#endif

#ifdef LINKLIST_DEFINE_ADDID
template <class T, class ID>
CLinkIDNode<T, ID>* CLinkIDList<T, ID>::AddNode(const ID& rcID)
{
    if (HasUniqueIDs())
    {
        CLinkIDNode<T, ID>* pcOld = Find(rcID);
        if (pcOld)
            pcOld->DeleteNode();
    }
    CLinkIDNode<T, ID>* pcNode = new CLinkIDNode<T, ID>(this, rcID);
#line 414
    AOA_ASSERT(pcNode == m_pcLastNode);
    return m_pcLastNode;
}
#endif

template <class T, class ID>
CLinkIDNode<T, ID>* CLinkIDList<T, ID>::AddNode()
{
    CLinkIDNode<T, ID>* pcNode = new CLinkIDNode<T, ID>(this);
#line 424
    AOA_ASSERT(pcNode == m_pcLastNode);
    return m_pcLastNode;
}

template <class T, class ID>
void CLinkIDList<T, ID>::RemoveAll()
{
    while (m_pcLastNode != NULL)
        m_pcLastNode->DeleteNode();
#line 478
    AOA_ASSERT(m_uNodeCount == 0);
    AOA_ASSERT(m_pcFirstNode == NULL);
    AOA_ASSERT(m_pcLastNode == NULL);
}

#endif
