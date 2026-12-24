// Growable array template (original: ..\..\Src\UtilCode\VarArray.hpp)
#ifndef VARARRAY_HPP
#define VARARRAY_HPP

#include <string.h>
#include "AoAAssert.hpp"

template <class T>
class CVarArray
{
public:
    CVarArray(bool bSimpleCopy = false)
    {
        m_uCount = 0;
        m_uFree = 0;
        m_uGrowBy = 2;
        m_pacList = NULL;
        m_bSimpleCopy = bSimpleCopy;
    }
    CVarArray(const CVarArray& rcOther)
    {
        m_uCount = 0;
        m_uFree = 0;
        m_uGrowBy = 2;
        m_pacList = NULL;
        m_bSimpleCopy = false;
        *this = rcOther;
    }
    ~CVarArray()
    {
        RemoveAll();
    }

    void SetSimpleCopy(bool b) { m_bSimpleCopy = b; }
    void SetGrowBy(unsigned int uGrowBy) { m_uGrowBy = uGrowBy; }

    // Remove elements lStart..lEnd inclusive; (-1, -1) frees everything.
    void Remove(long lStart, long lEnd);
    // Wrappers matter for matching: VC6 is less willing to expand a call that sits
    // another inline level down, so a big function reached through one stays a call.
    void RemoveAll() { Remove(-1, -1); }

    void SetSize(unsigned int uNum)
    {
        Remove(-1, -1);
        Add(uNum, NULL);
    }
    // forget the elements but keep the buffer
    void Empty()
    {
        m_uFree += m_uCount;
        m_uCount = 0;
    }
    void Zero() { memset(m_pacList, 0, m_uCount * sizeof(T)); }

    CVarArray& operator=(const CVarArray& rcOther)
    {
        m_bSimpleCopy = rcOther.m_bSimpleCopy;
        T* pacList = rcOther.m_pacList;
        unsigned int uNum = rcOther.m_uCount;
        RemoveAll();
        Add(uNum, pacList);
        return *this;
    }
    T* GetList() { return m_pacList; }
    unsigned int GetCount() const { return m_uCount; }
    T& operator[](unsigned int uIndex) { return m_pacList[uIndex]; }

    unsigned int Add(unsigned int uNum, const T* pcSrc);
    // append one element
    unsigned int Add(const T& rcItem) { return Add(1, &rcItem); }

    unsigned int m_uCount;      // +0x00
    unsigned int m_uFree;       // +0x04
    unsigned int m_uGrowBy;     // +0x08
    T*           m_pacList;     // +0x0c
    bool         m_bSimpleCopy; // +0x10 (copy with memcpy)
};

template <class T>
void CVarArray<T>::Remove(long lStart, long lEnd)
{
    if (lStart < 0)
    {
        if (lEnd < 0)
        {
            if (m_pacList != NULL)
            {
                delete [] m_pacList;
                m_pacList = NULL;
            }
            m_uCount = 0;
            m_uFree = 0;
            return;
        }
        lStart = 0;
    }
    if (lEnd < (long)m_uCount - 1 && lEnd >= 0)
    {
        long lMove = m_uCount - lEnd - 1;
        if (m_bSimpleCopy)
            memcpy(m_pacList + lStart, m_pacList + lEnd + 1, lMove * sizeof(T));
        else
            for (long i = 0; i < lMove; i++)
                m_pacList[lStart + i] = m_pacList[lEnd + 1 + i];
        long lRemoved = lEnd - lStart + 1;
        m_uCount -= lRemoved;
        m_uFree += lRemoved;
        return;
    }
    unsigned int uRemoved = m_uCount - lStart;
    m_uCount = lStart;
    m_uFree += uRemoved;
}

template <class T>
unsigned int CVarArray<T>::Add(unsigned int uNum, const T* pcSrc)
{
    T* pacOld = NULL;
    if (uNum < 1)
        return m_uCount;

    if (uNum >= m_uFree)
    {
        T* pacNewList = new T[m_uGrowBy + m_uCount + uNum];
#line 289
        AOA_ASSERT(pacNewList != NULL);
        m_uFree = m_uGrowBy + uNum;
        if (m_bSimpleCopy && m_uCount > 1)
            memcpy(pacNewList, m_pacList, m_uCount * sizeof(T));
        else
            for (unsigned int i = 0; i < m_uCount; i++)
                pacNewList[i] = m_pacList[i];
        pacOld = m_pacList;
        m_pacList = pacNewList;
    }

    if (pcSrc != NULL)
    {
        if (m_bSimpleCopy && uNum > 1)
            memcpy(m_pacList + m_uCount, pcSrc, uNum * sizeof(T));
        else
            for (unsigned int i = 0; i < uNum; i++)
                m_pacList[m_uCount + i] = pcSrc[i];
    }

    if (pacOld != NULL)
        delete [] pacOld;

    m_uFree -= uNum;
    m_uCount += uNum;
    return m_uCount - uNum;
}

#endif
