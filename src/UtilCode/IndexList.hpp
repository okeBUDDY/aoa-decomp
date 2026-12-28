// A list of objects in numbered places; the places that were given up are
// used again (original: ..\..\Src\UtilCode\IndexList.hpp). The original's names
// here: m_cPtrList.
#ifndef INDEXLIST_HPP
#define INDEXLIST_HPP

#include "AoAAssert.hpp"
#include "VarArray.hpp"

#define INDEX_LIST_STEP 32  // how the lists grow

template <class T>
class CIndexList {
 public:
#if AOA_VERSION >= AOA_2_9_2
  // A place without an object. This build can keep the old object there, for
  // AddNew to use again; older ones delete it and keep only the place.
  struct SFree {
    SFree() : m_uSlot(0u), m_pcObject(NULL) {}
    SFree(DWORD uSlot, T* pcObject) : m_uSlot(uSlot), m_pcObject(pcObject) {}

    DWORD m_uSlot;
    T* m_pcObject;  // one to use again there, or NULL
  };

  // place 0 stays empty with bNoFirst
  CIndexList(bool bNoFirst) : m_cPtrList(true) {
    m_cPtrList.SetGrowBy(INDEX_LIST_STEP);
    m_cFree.SetGrowBy(INDEX_LIST_STEP);
    m_uCurrent = (unsigned int)-1;
    SkipFirst(bNoFirst);
  }
#endif
  CIndexList();
  ~CIndexList();

  T* GetSlot(unsigned int uSlot) const { return m_cPtrList.m_pacList[uSlot]; }
  // copies of the other list's objects (0x456930); the ones here are not
  // deleted
  void operator=(const CIndexList& rcOther) {
    unsigned int uCount = rcOther.m_cPtrList.GetCount();
    m_cPtrList.SetSize(uCount);
    for (unsigned int i = 0u; i < uCount; i++) {
      if (rcOther.GetSlot(i) != NULL) {
        m_cPtrList[i] = new T;
        *m_cPtrList[i] = *rcOther.GetSlot(i);
      } else
        m_cPtrList[i] = NULL;
    }
#if AOA_VERSION >= AOA_2_9_2
    DeleteFree();
    m_cFree.SetSize(rcOther.m_cFree.GetCount());
    for (i = 0u; i < rcOther.m_cFree.GetCount(); i++) {
      m_cFree[i].m_uSlot = rcOther.m_cFree.m_pacList[i].m_uSlot;
      m_cFree[i].m_pcObject = NULL;
    }
#else
    m_cFree = rcOther.m_cFree;
#endif
    m_uCurrent = rcOther.m_uCurrent;
    m_bNoFirst = rcOther.m_bNoFirst;
  }

#ifdef AOA_GFX_LIBRARY
  // whether place 0 stays empty, so that 0 is no object's number
  void SkipFirst(bool bNoFirst = true);
#elif AOA_VERSION >= AOA_2_8_2
  // whether place 0 stays empty, so that 0 is no object's number
  void SkipFirst(bool bNoFirst = true) {
#line LINE_IN(115, 116, 171)
    AOA_ASSERT(0 == m_cPtrList.GetCount());
    m_bNoFirst = bNoFirst;
    if (bNoFirst) {
      m_cPtrList.Add((T*)NULL);
    } else if (m_cPtrList.GetCount() > 0u) {
      bool bFree = false;
      for (unsigned int i = 0u; i < m_cFree.GetCount(); i++)
#if AOA_VERSION >= AOA_2_9_2
        if (m_cFree[i].m_uSlot == 0u) bFree = true;
      if (!bFree) m_cFree.Add(SFree(0u, NULL));
#else
        if (m_cFree[i] == 0u) bFree = true;
      if (!bFree) m_cFree.Add(0u);
#endif
    }
  }
#else
  // leaves place 0 empty, so that 0 is no object's number
  void SkipFirst() {
#line LINE_IN(115, 116, 171)
    AOA_ASSERT(0 == m_cPtrList.GetCount());
    m_bNoFirst = true;
    m_cPtrList.Add((T*)NULL);
  }
#endif

  // makes an object, with bAtEnd in a new place; its place goes to puSlot
  T* AddNew(unsigned int* puSlot, bool bAtEnd = false);
#if AOA_VERSION >= AOA_2_9_2
  // takes over an object; its place goes to puSlot
  T* Add(T* pcItem, unsigned int* puSlot = NULL) {
#line LINE_IN(260, 260, 260)
    AOA_ASSERT(pcItem);
    unsigned int uSlot;
    if (m_cFree.GetCount() != 0u) {
      unsigned int uLast = m_cFree.GetCount() - 1u;
      uSlot = m_cFree[uLast].m_uSlot;
      if (m_cFree[uLast].m_pcObject != NULL) {
        T* pcOld = m_cFree[uLast].m_pcObject;
        delete pcOld;
      }
      m_cFree.Remove(uLast, uLast);
    } else {
      uSlot = m_cPtrList.Add((T*)NULL);
    }
    m_cPtrList[uSlot] = pcItem;
    if (puSlot != NULL) {
      *puSlot = uSlot;
    }
    return m_cPtrList[uSlot];
  }
#endif
  T* Get(unsigned int uId) {
    if (uId - 1u < m_cPtrList.m_uCount) return m_cPtrList[uId - 1u];
    return NULL;
  }
  // the object in a place, or NULL (cleared with memset, as the code shows)
  T* GetAt(unsigned int uSlot) {
    T* pc;
    if (uSlot < m_cPtrList.GetCount())
      pc = m_cPtrList[uSlot];
    else
      memset(&pc, 0, sizeof(pc));
    return pc;
  }
  // the object in a place that is in use
  T*& operator[](unsigned int uSlot) { return m_cPtrList[uSlot]; }
  // the object in place uSlot, made if there is none; the places skipped are
  // free
  T* MakeAt(unsigned int uSlot);
  // whether there is an object in the place
  bool IsUsed(unsigned int uSlot) {
    return uSlot < m_cPtrList.GetCount() && m_cPtrList.m_pacList[uSlot];
  }
#if AOA_VERSION >= AOA_2_9_2
  void PutFree(const DWORD& uSlot) {
    m_cFree.Add(SFree(uSlot, m_cPtrList[uSlot]));
  }
  // gives up a place, but keeps its object for the next one there
  void Release(DWORD uSlot) {
    if (IsUsed(uSlot)) {
      PutFree(uSlot);
      m_cPtrList[uSlot] = NULL;
    }
  }
  void DeleteFree();
  // gives the place up; with bKeep the next object there is the old one
  void Delete(DWORD uSlot, bool bKeep = false) {
    if (uSlot < m_cPtrList.GetCount() && m_cPtrList[uSlot]) {
      if (!bKeep) {
        delete m_cPtrList[uSlot];
        m_cPtrList[uSlot] = NULL;
        m_cFree.Add(SFree(uSlot, m_cPtrList[uSlot]));
      } else {
        m_cFree.Add(SFree(uSlot, m_cPtrList[uSlot]));
        m_cPtrList[uSlot] = NULL;
      }
    }
  }
#else
  void PutFree(const DWORD& uSlot) { m_cFree.Add(uSlot); }
  void Delete(DWORD uSlot) {
    if (IsUsed(uSlot)) {
      delete m_cPtrList[uSlot];
      m_cPtrList[uSlot] = NULL;
      PutFree(uSlot);
    }
  }
#endif
  // walks the objects, one walk at a time
  T* GetFirst() {
    m_uCurrent = (unsigned int)-1;
    return GetNext();
  }
  T* GetNext();
#if AOA_VERSION >= AOA_2_9_2
  void DeleteAll();
#else
  void DeleteAll() {
    for (unsigned int i = 0u; i < m_cPtrList.m_uCount; i++)
      if (m_cPtrList[i] != NULL) delete m_cPtrList[i];
    m_cPtrList.Remove(-1, -1);
    m_cFree.Remove(-1, -1);
    m_uCurrent = (unsigned int)-1;
    if (m_bNoFirst) {
      T* pcNone = NULL;
      m_cPtrList.Add(1, &pcNone);
    }
  }
#endif

  CVarArray<T*> m_cPtrList;  // +0x00
#if AOA_VERSION >= AOA_2_9_2
  CVarArray<SFree> m_cFree;  // +0x14
#else
  CVarArray<DWORD> m_cFree;  // +0x14 places without an object
#endif
  unsigned int m_uCurrent;  // +0x28 where the walk is
  bool m_bNoFirst;          // +0x2C place 0 is never used
};

template <class T>
CIndexList<T>::CIndexList() : m_cPtrList(true), m_cFree(true) {
  m_cPtrList.SetGrowBy(INDEX_LIST_STEP);
  m_cFree.SetGrowBy(INDEX_LIST_STEP);
  m_uCurrent = (unsigned int)-1;
#if AOA_VERSION >= AOA_2_8_2
  SkipFirst(false);
#endif
}

#ifdef AOA_GFX_LIBRARY
// Behind the class, as the order of the copies in the library of 2.9.2 shows.
// The game's files keep it in the class, one name less.
template <class T>
void CIndexList<T>::SkipFirst(bool bNoFirst) {
#line LINE_IN(115, 116, 171)
  AOA_ASSERT(0 == m_cPtrList.GetCount());
  m_bNoFirst = bNoFirst;
  if (bNoFirst) {
    m_cPtrList.Add((T*)NULL);
  } else if (m_cPtrList.GetCount() > 0u) {
    bool bFree = false;
    for (unsigned int i = 0u; i < m_cFree.GetCount(); i++)
      if (m_cFree[i].m_uSlot == 0u) bFree = true;
    if (!bFree) m_cFree.Add(SFree(0u, NULL));
  }
}
#endif

template <class T>
CIndexList<T>::~CIndexList() {
#if AOA_VERSION >= AOA_2_9_2
  DeleteFree();
  for (unsigned int i = 0u; i < m_cPtrList.GetCount(); i++) {
    if (m_cPtrList[i] != NULL) {
      delete m_cPtrList[i];
    }
  }
#else
  for (unsigned int i = 0u; i < m_cPtrList.GetCount(); i++)
    if (m_cPtrList[i] != NULL) delete m_cPtrList[i];
#endif
}

template <class T>
T* CIndexList<T>::AddNew(unsigned int* puSlot, bool bAtEnd) {
  DWORD uSlot;
  if (!bAtEnd && m_cFree.m_uCount != 0u) {
    unsigned int uLast = m_cFree.m_uCount - 1u;
#if AOA_VERSION >= AOA_2_9_2
    uSlot = m_cFree[uLast].m_uSlot;
    m_cPtrList[uSlot] = m_cFree[uLast].m_pcObject;
#else
    uSlot = m_cFree[uLast];
#endif
    m_cFree.Remove(uLast, uLast);
  } else {
    uSlot = m_cPtrList.Add((T*)NULL);
  }
#if AOA_VERSION >= AOA_2_9_2
  if (m_cPtrList[uSlot] == NULL)
#endif
    m_cPtrList[uSlot] = new T;
  if (puSlot != NULL) *puSlot = uSlot;
  return m_cPtrList[uSlot];
}

#if AOA_VERSION >= AOA_2_9_2
template <class T>
T* CIndexList<T>::MakeAt(unsigned int uIndex) {
  if (m_cPtrList.GetCount() <= uIndex) {
    unsigned int uOld = m_cPtrList.GetCount();
    m_cPtrList.Add(uIndex - uOld + 1u, NULL);
    for (unsigned int i = uOld; i <= uIndex; i++) {
      m_cPtrList[i] = NULL;
      m_cFree.Add(SFree(i, NULL));
    }
  } else {
    for (unsigned int i = 0u; i < m_cFree.GetCount(); i++) {
      if (m_cFree[i].m_uSlot == uIndex && m_cFree[i].m_pcObject != NULL) {
        m_cPtrList[uIndex] = m_cFree[i].m_pcObject;
        m_cFree.Remove(i, i);
        return m_cPtrList[uIndex];
      }
    }
  }
#line LINE_IN(322, 322, 322)
  AOA_ASSERT(NULL == m_cPtrList[uIndex]);
  m_cPtrList[uIndex] = new T;
  return m_cPtrList[uIndex];
}

// Behind MakeAt, as the exe's order of the copies shows; ~CIndexList is
// compiled before Remove that way.
template <class T>
void CIndexList<T>::DeleteAll() {
  for (unsigned int i = 0u; i < m_cPtrList.m_uCount; i++)
    if (m_cPtrList[i] != NULL) delete m_cPtrList[i];
  m_cPtrList.Remove(-1, -1);
  DeleteFree();
  m_cFree.Remove(-1, -1);
  m_uCurrent = (unsigned int)-1;
  if (m_bNoFirst) {
    T* pcNone = NULL;
    m_cPtrList.Add(1, &pcNone);
  }
}

template <class T>
void CIndexList<T>::DeleteFree() {
  for (unsigned int i = 0u; i < m_cFree.GetCount(); i++) {
    if (m_cFree[i].m_pcObject != NULL) {
      delete m_cFree[i].m_pcObject;
      m_cFree[i].m_pcObject = NULL;
    }
  }
}
#else
template <class T>
T* CIndexList<T>::MakeAt(unsigned int uSlot) {
  if (m_cPtrList.m_uCount <= uSlot) {
    unsigned int uOld = m_cPtrList.m_uCount;
    m_cPtrList.Add(uSlot - uOld + 1u, NULL);
    for (DWORD i = uOld; i < uSlot; i++) {
      m_cPtrList[i] = NULL;
      PutFree(i);
    }
  } else if (m_cPtrList[uSlot])
    return m_cPtrList[uSlot];
  m_cPtrList[uSlot] = new T;
  return m_cPtrList[uSlot];
}
#endif

template <class T>
T* CIndexList<T>::GetNext() {
  for (unsigned int i = m_uCurrent + 1u; i < m_cPtrList.m_uCount; i++) {
    if (m_cPtrList[i] != NULL) {
      m_uCurrent = i;
      return m_cPtrList[i];
    }
  }
  return NULL;
}

#endif
