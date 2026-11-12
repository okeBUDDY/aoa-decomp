// Linked list node with an owned payload (vtable 0x59fa20 for CStr... see
// MyDialog). Original name and file unknown; only the parts recovered so far.
#ifndef LINKLIST_HPP
#define LINKLIST_HPP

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
    virtual ~CLinkList();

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

#endif
