// Growable array template (original: ..\..\Src\UtilCode\VarArray.hpp)
#ifndef VARARRAY_HPP
#define VARARRAY_HPP

#include <string.h>
#include "AoAAssert.hpp"

template <class T>
class CVarArray
{
public:
    CVarArray()
    {
        m_uCount = 0;
        m_uFree = 0;
        m_uGrowBy = 2;
        m_pacList = NULL;
        m_bSimpleCopy = false;
    }
    ~CVarArray()
    {
        if (m_pacList != NULL)
            delete [] m_pacList;
    }

    void SetSimpleCopy(bool b) { m_bSimpleCopy = b; }

    void Clear()
    {
        if (m_pacList != NULL)
        {
            delete [] m_pacList;
            m_pacList = NULL;
        }
        m_uCount = 0;
        m_uFree = 0;
    }

    void SetSize(unsigned int uNum)
    {
        Clear();
        Add(uNum, NULL);
    }
    void Zero() { memset(m_pacList, 0, m_uCount * sizeof(T)); }

    CVarArray& operator=(const CVarArray& rcOther)
    {
        m_bSimpleCopy = rcOther.m_bSimpleCopy;
        T* pacList = rcOther.m_pacList;
        unsigned int uNum = rcOther.m_uCount;
        Clear();
        Add(uNum, pacList);
        return *this;
    }
    T* GetList() { return m_pacList; }
    unsigned int GetCount() const { return m_uCount; }

    unsigned int Add(unsigned int uNum, const T* pcSrc);

    unsigned int m_uCount;      // +0x00
    unsigned int m_uFree;       // +0x04
    unsigned int m_uGrowBy;     // +0x08
    T*           m_pacList;     // +0x0c
    bool         m_bSimpleCopy; // +0x10 (copy with memcpy)
};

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
