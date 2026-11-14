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
    virtual void SetNodeID(const ID& rcID) { m_cID = rcID; }

    const ID& GetNodeID() const { return m_cID; }

    CLinkIDNode*        m_pcPrev;       // +0x04
    CLinkIDNode*        m_pcNext;       // +0x08
    CLinkIDList<T, ID>* m_pcParent;     // +0x0c
    T*                  m_pcItem;       // +0x10
    ID                  m_cID;          // +0x14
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
    ~CLinkIDList()
    {
        RemoveAll();
    }

    // delete every node (each node unlinks itself)
    void RemoveAll();
    // node with the given ID, or NULL
    CLinkIDNode<T, ID>* Find(const ID& rcID);
    // a new node (and item) at the tail
    CLinkIDNode<T, ID>* AddNode();
    // a new node with ID rcID (body not recovered; 0x551260 for SDxFrameUse)
    CLinkIDNode<T, ID>* AddNode(const ID& rcID);

    CLinkIDNode<T, ID>* m_pcFirstNode;  // +0x00
    CLinkIDNode<T, ID>* m_pcLastNode;   // +0x04
    unsigned int        m_uNodeCount;   // +0x08
    bool                m_bUniqueIDs;   // +0x0c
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
        delete m_pcLastNode;
#line 478
    AOA_ASSERT(m_uNodeCount == 0);
    AOA_ASSERT(m_pcFirstNode == NULL);
    AOA_ASSERT(m_pcLastNode == NULL);
}

#endif
