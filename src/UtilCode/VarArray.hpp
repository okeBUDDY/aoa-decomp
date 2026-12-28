// Growable array template (original: ..\..\Src\UtilCode\VarArray.hpp)
#ifndef VARARRAY_HPP
#define VARARRAY_HPP

#include <string.h>
#include "AoAAssert.hpp"

template <class T>
class CVarArray {
 public:
  CVarArray() {
    m_uCount = 0u;
    m_uFree = 0u;
    m_uGrowBy = 2u;
    m_pacList = NULL;
    m_bSimpleCopy = false;
  }
  CVarArray(bool bSimpleCopy) {
    m_uCount = 0u;
    m_uFree = 0u;
    m_uGrowBy = 2u;
    m_pacList = NULL;
    m_bSimpleCopy = bSimpleCopy;
  }
  CVarArray(const CVarArray& rcOther) {
    m_uCount = 0u;
    m_uFree = 0u;
    m_uGrowBy = 2u;
    m_pacList = NULL;
    m_bSimpleCopy = false;
    m_bSimpleCopy = rcOther.m_bSimpleCopy;
    Assign(rcOther.m_uCount, rcOther.m_pacList);
  }
#ifdef VARARRAY_DEFINE_COPY_AS
  // a copy with a flag of its own (only where it is used: one declaration more
  // flips functions elsewhere)
  CVarArray(const CVarArray& rcOther, bool bSimpleCopy) {
    m_uCount = 0;
    m_uFree = 0;
    m_uGrowBy = 2;
    m_pacList = NULL;
    m_bSimpleCopy = bSimpleCopy;
    *this = rcOther;
  }
#endif
#if AOA_VERSION >= AOA_2_9_2
  ~CVarArray() { Remove(-1, -1); }
#else
  ~CVarArray() { RemoveAll(); }
#endif

  void SetSimpleCopy(bool b) { m_bSimpleCopy = b; }
  void SetGrowBy(unsigned int uGrowBy) { m_uGrowBy = uGrowBy; }

  // Remove elements lStart..lEnd inclusive; (-1, -1) frees everything.
  void Remove(long lStart, long lEnd);
  // Move element uFrom to place uTo, shifting the ones between.
  void MoveItem(unsigned int uFrom, unsigned int uTo);
  void Fill(unsigned char ucValue);
  // Wrappers matter for matching: VC6 is less willing to expand a call that
  // sits another inline level down, so a big function reached through one stays
  // a call.
  void RemoveAll() { Remove(-1, -1); }

#if AOA_VERSION >= AOA_2_9_2
  void SetSize(unsigned int uNum);
#else
  void SetSize(unsigned int uNum) {
    Remove(-1, -1);
    Add(uNum, NULL);
  }
#endif
  // replace the elements with a copy of uNum others
#if AOA_VERSION >= AOA_2_9_2
  void Set(unsigned int uNum, const T* pcSrc);
#else
  void Set(unsigned int uNum, const T* pcSrc) {
    Remove(-1, -1);
    Add(uNum, pcSrc);
  }
#endif
  // The same for the copy constructor. Set and Assign are one function in the
  // exe, but what gets expanded shows that one of them went through RemoveAll.
  void Assign(unsigned int uNum, const T* pcSrc) {
#if AOA_VERSION >= AOA_2_9_2
    Empty();
#else
    RemoveAll();
#endif
    Add(uNum, pcSrc);
  }
  // forget the elements but keep the buffer
  void Empty() {
    m_uFree += m_uCount;
    m_uCount = 0u;
  }
  // set the bytes of elements lStart up to lEnd, by default of all of them
  void SetBytes(unsigned char ucValue = 0u, long lStart = -1, long lEnd = -1) {
    if (lStart < 0) lStart = 0;
    if (lEnd < 0 || (unsigned int)lEnd > m_uCount) lEnd = m_uCount;
    memset(m_pacList + lStart, ucValue, (lEnd - lStart) * sizeof(T));
  }

  CVarArray& operator=(const CVarArray& rcOther) {
    m_bSimpleCopy = rcOther.m_bSimpleCopy;
    Set(rcOther.m_uCount, rcOther.m_pacList);
    return *this;
  }
  T* GetList() { return m_pacList; }
  unsigned int GetCount() const { return m_uCount; }
#if AOA_VERSION >= AOA_2_9_2
  // Three members more than before, by the order of the reloads in the
  // functions behind this header. Which ones is not known, nothing calls them.
  bool IsEmpty() const { return m_uCount == 0u; }
  unsigned int GetFree() const { return m_uFree; }
  unsigned int GetGrowBy() const { return m_uGrowBy; }
#endif
  T& operator[](unsigned int uIndex) { return m_pacList[uIndex]; }

  unsigned int Add(unsigned int uNum, const T* pcSrc);
  // append uNum zeroed elements
  unsigned int AddNew(unsigned int uNum) { return Add(uNum, NULL); }
  // append one zeroed element; its index goes to *puIndex, if given
  T& AddNewItem(unsigned int* puIndex);
  // append one element
  unsigned int Add(const T& rcItem) { return Add(1, &rcItem); }

  // append the elements of another array
  unsigned int Append(const CVarArray& rcOther) {
    return Add(rcOther.m_uCount, rcOther.m_pacList);
  }

  unsigned int m_uCount;   // +0x00
  unsigned int m_uFree;    // +0x04
  unsigned int m_uGrowBy;  // +0x08
  T* m_pacList;            // +0x0C
  bool m_bSimpleCopy;      // +0x10 (copy with memcpy)
};

#if AOA_VERSION >= AOA_2_9_2
// Behind the class, as the order of the copies in 2.9.2 shows: Add comes later
// than in a file that calls it itself (docs/pch.md).
template <class T>
inline void CVarArray<T>::SetSize(unsigned int uNum) {
  Empty();
  Add(uNum, NULL);
}
#endif

template <class T>
void CVarArray<T>::Fill(unsigned char ucValue) {
  memset(m_pacList, ucValue, m_uCount * sizeof(T));
}

template <class T>
void CVarArray<T>::MoveItem(unsigned int uFrom, unsigned int uTo) {
  if (uFrom == uTo || m_uCount == 0u) return;
  if (uFrom >= m_uCount) uFrom = m_uCount - 1u;
  if (uTo >= m_uCount) uTo = m_uCount - 1u;
  if (uFrom > uTo) {
    T tItem = m_pacList[uFrom];
    while (uFrom > uTo) m_pacList[uFrom--] = m_pacList[uFrom - 1u];
    m_pacList[uTo] = tItem;
  } else {
    unsigned int uMove = uTo - uFrom;
    T tItem = m_pacList[uFrom];
    if (m_bSimpleCopy && uMove > 1u)
      memcpy(&m_pacList[uFrom], &m_pacList[uFrom + 1u], uMove * sizeof(T));
    else
      while (uFrom < uTo) m_pacList[uFrom++] = m_pacList[uFrom + 1u];
    m_pacList[uTo] = tItem;
  }
}

template <class T>
void CVarArray<T>::Remove(long lStart, long lEnd) {
  if (lStart < 0) {
    if (lEnd < 0) {
      SAFE_DELETE_ARRAY(m_pacList);
#if AOA_VERSION >= AOA_2_9_2
      m_uFree = m_uCount = 0u;
#else
      m_uCount = 0u;
      m_uFree = 0u;
#endif
      return;
    } else {
      lStart = 0;
    }
  }
  if (lEnd < (long)m_uCount - 1 && lEnd >= 0) {
    long lItems = m_uCount - lEnd - 1u;  // to move
#if AOA_VERSION >= AOA_2_9_2
    // Every function that expands this one depends on its length for VC6's
    // inliner, so braces count here.
    long i;
    if (m_bSimpleCopy) {
      i = lStart;
      memcpy(m_pacList + i, m_pacList + lEnd + 1, lItems * sizeof(T));
    } else
      for (i = 0; i < lItems; i++)
        m_pacList[lStart + i] = m_pacList[lEnd + 1 + i];
#else
    if (m_bSimpleCopy)
      memcpy(m_pacList + lStart, m_pacList + lEnd + 1, lItems * sizeof(T));
    else
      for (long i = 0; i < lItems; i++) {
        m_pacList[lStart + i] = m_pacList[lEnd + 1 + i];
      }
#endif
    lItems = lEnd + 1 - lStart;  // removed
    m_uCount = m_uCount - lItems;
    m_uFree = m_uFree + lItems;
    return;
  }
  long lRemoved = (long)m_uCount - lStart;
  m_uCount = lStart;
  m_uFree = m_uFree + lRemoved;
}

#if AOA_VERSION >= AOA_2_9_2
template <class T>
void CVarArray<T>::Set(unsigned int uNum, const T* pcSrc) {
  m_uFree += m_uCount;
  m_uCount = 0u;
  Add(uNum, pcSrc);
}
#endif

template <class T>
unsigned int CVarArray<T>::Add(unsigned int uNum, const T* pcSrc) {
  T* pacOld = NULL;
  if (uNum < 1u) return m_uCount;

  if (uNum >= m_uFree) {
    T* pacNewList = new T[m_uGrowBy + m_uCount + uNum];
#line LINE_IN(289, 289, 302)
    AOA_ASSERT(pacNewList != NULL);
    m_uFree = m_uGrowBy + uNum;
    if (m_bSimpleCopy && m_uCount > 1u)
      memcpy(pacNewList, m_pacList, m_uCount * sizeof(T));
    else
      for (unsigned int i = 0u; i < m_uCount; i++) {
        pacNewList[i] = m_pacList[i];
      }
    pacOld = m_pacList;
    m_pacList = pacNewList;
  }

  if (pcSrc && uNum >= 1u) {
    if (m_bSimpleCopy && uNum > 1u)
      memcpy(m_pacList + m_uCount, pcSrc, uNum * sizeof(T));
    else if (uNum >= 1u)
      for (unsigned int i = 0u; uNum > i; i++) {
        m_pacList[m_uCount + i] = pcSrc[i];
      }
  }

  if (pacOld != NULL) delete[] pacOld;

  m_uFree = m_uFree - uNum;
  m_uCount = m_uCount + uNum;
  return m_uCount - uNum;
}

template <class T>
inline T& CVarArray<T>::AddNewItem(unsigned int* puIndex) {
  unsigned int uIndex = Add(1, NULL);
  if (puIndex) *puIndex = uIndex;
  return m_pacList[uIndex];
}

// A CVarArray that copies with memcpy from the start.
template <class T>
class CSimpleVarArray : public CVarArray<T> {
 public:
  CSimpleVarArray() { m_bSimpleCopy = true; }
};

#endif
