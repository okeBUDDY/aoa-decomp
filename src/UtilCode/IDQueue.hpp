// A list of T, each with a number of its own, that is walked with GetFirst and
// GetNext. The original has two copies of its code, for the station requests and
// for the squad queries. Placeholder names.
#ifndef IDQUEUE_HPP
#define IDQUEUE_HPP

template <class T>
struct SIDQueueNode
{
    SIDQueueNode() { m_pNext = NULL; }

    T             m_cItem;              // +0x00
    int           m_iId;
    SIDQueueNode* m_pNext;
};

template <class T>
class CIDQueue
{
public:
    CIDQueue()
    {
        m_pHead = NULL;
        m_pCur = NULL;
        m_pTail = NULL;
        m_iNextId = 1;
        m_iCount = 0;
    }
    ~CIDQueue() { Clear(); }
    void Clear()
    {
        while (m_pHead != NULL)
        {
            SIDQueueNode<T>* pNext = m_pHead->m_pNext;
            SIDQueueNode<T>* pNode = m_pHead;
            delete pNode;
            m_pHead = pNext;
        }
        m_iNextId = 1;
        m_pTail = NULL;
        m_pCur = NULL;
        m_iCount = 0;
    }
    int Add(T* pcItem);                 // returns the new entry's id

    T* GetFirst()
    {
        m_pCur = m_pHead;
        return (T*)m_pCur;
    }
    T* GetNext()
    {
        if (m_pCur != NULL)
            m_pCur = m_pCur->m_pNext;
        if (m_pCur == NULL)
            return NULL;
        return &m_pCur->m_cItem;
    }
    void Remove(T* pcItem)
    {
        if (m_pHead == NULL || pcItem == NULL)
            return;
        SIDQueueNode<T>* pPrev = NULL;
        for (SIDQueueNode<T>* pCur = m_pHead; pCur != NULL; pCur = pCur->m_pNext)
        {
            if (&pCur->m_cItem == pcItem)
            {
                SIDQueueNode<T>* pNext = pCur->m_pNext;
                if (pPrev != NULL)
                    pPrev->m_pNext = pNext;
                else
                    m_pHead = pNext;
                if (m_pTail == pCur)
                    m_pTail = pPrev;
                if (m_pCur == pCur)
                    m_pCur = pPrev;
                delete pCur;
                m_iCount--;
                return;
            }
            pPrev = pCur;
        }
    }

    SIDQueueNode<T>* m_pHead;           // +0x00
    SIDQueueNode<T>* m_pTail;           // +0x04
    SIDQueueNode<T>* m_pCur;            // +0x08 GetFirst/GetNext
    int              m_iNextId;         // +0x0c
    int              m_iCount;          // +0x10
};

template <class T>
int CIDQueue<T>::Add(T* pcItem)
{
    SIDQueueNode<T>* pNode = new SIDQueueNode<T>;
    pNode->m_cItem = *pcItem;
    pNode->m_iId = m_iNextId;
    m_iNextId++;
    if (m_pTail != NULL)
    {
        m_pTail->m_pNext = pNode;
        m_pTail = pNode;
        m_iCount++;
    }
    else
    {
        m_pHead = pNode;
        m_pTail = pNode;
        m_iCount++;
    }
    return pNode->m_iId;
}

#endif
