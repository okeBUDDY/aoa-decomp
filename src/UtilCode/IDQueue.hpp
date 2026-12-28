// A list of T, each with a number of its own, that is walked with GetFirst and
// GetNext. The original has two copies of its code, for the station requests
// and for the squad queries.
#ifndef IDQUEUE_HPP
#define IDQUEUE_HPP

template <class T>
struct SIDQueueNode {
  SIDQueueNode() { m_psNext = NULL; }

  T m_cItem;  // +0x00
  int m_iId;
  SIDQueueNode* m_psNext;
};

template <class T>
class CIDQueue {
 public:
  CIDQueue() {
    m_psHead = NULL;
    m_psCur = NULL;
    m_psTail = NULL;
    m_iNextId = 1;
    m_iCount = 0;
  }
  ~CIDQueue() { Clear(); }
  void Clear() {
    while (m_psHead != NULL) {
      SIDQueueNode<T>* pNext = m_psHead->m_psNext;
      SIDQueueNode<T>* pNode = m_psHead;
      delete pNode;
      m_psHead = pNext;
    }
    m_iNextId = 1;
    m_psTail = NULL;
    m_psCur = NULL;
    m_iCount = 0;
  }
  int Add(T* pcItem);  // returns the new entry's id

#if AOA_VERSION >= AOA_2_9_2
  T* GetFirst(int* piId = NULL) {
    m_psCur = m_psHead;
    if (piId != NULL) *piId = m_psCur->m_iId;
    return (T*)m_psCur;
  }
  T* GetNext(int* piId = NULL) {
    if (m_psCur != NULL) m_psCur = m_psCur->m_psNext;
    if (piId != NULL) *piId = m_psCur->m_iId;
    if (m_psCur == NULL) return NULL;
    return &m_psCur->m_cItem;
  }
#else
  T* GetFirst() {
    m_psCur = m_psHead;
    return (T*)m_psCur;
  }
  T* GetNext() {
    if (m_psCur != NULL) m_psCur = m_psCur->m_psNext;
    if (m_psCur == NULL) return NULL;
    return &m_psCur->m_cItem;
  }
#endif
  void Remove(T* pcItem) {
    if (m_psHead == NULL || pcItem == NULL) return;
    SIDQueueNode<T>* pPrev = NULL;
    for (SIDQueueNode<T>* pCur = m_psHead; pCur != NULL;
         pCur = pCur->m_psNext) {
      if (&pCur->m_cItem == pcItem) {
        SIDQueueNode<T>* pNext = pCur->m_psNext;
        if (pPrev != NULL)
          pPrev->m_psNext = pNext;
        else
          m_psHead = pNext;
        if (m_psTail == pCur) m_psTail = pPrev;
        if (m_psCur == pCur) m_psCur = pPrev;
        delete pCur;
        m_iCount--;
        return;
      }
      pPrev = pCur;
    }
  }

  SIDQueueNode<T>* m_psHead;  // +0x00
  SIDQueueNode<T>* m_psTail;  // +0x04
  SIDQueueNode<T>* m_psCur;   // +0x08 GetFirst/GetNext
  int m_iNextId;              // +0x0C
  int m_iCount;               // +0x10
};

template <class T>
int CIDQueue<T>::Add(T* pcItem) {
  SIDQueueNode<T>* pNode = new SIDQueueNode<T>;
  pNode->m_cItem = *pcItem;
  pNode->m_iId = m_iNextId;
  m_iNextId++;
  if (m_psTail != NULL) {
    m_psTail->m_psNext = pNode;
    m_psTail = pNode;
    m_iCount++;
  } else {
    m_psHead = pNode;
    m_psTail = pNode;
    m_iCount++;
  }
  return pNode->m_iId;
}

#endif
