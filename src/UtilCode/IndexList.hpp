// A list of objects in numbered places; the places that were given up are
// used again (original: ..\..\Src\UtilCode\IndexList.hpp). Placeholder names,
// except m_cPtrList.
#ifndef INDEXLIST_HPP
#define INDEXLIST_HPP

#include "VarArray.hpp"
#include "AoAAssert.hpp"

template <class T>
class CIndexList
{
public:
    CIndexList() : m_cPtrList(true), m_cFree(true)
    {
        m_cPtrList.SetGrowBy(32);
        m_cFree.SetGrowBy(32);
        m_uCurrent = (unsigned int)-1;
    }
    ~CIndexList()
    {
        for (unsigned int i = 0; i < m_cPtrList.GetCount(); i++)
            if (m_cPtrList[i] != NULL)
                delete m_cPtrList[i];
    }

    T* GetSlot(unsigned int uSlot) const { return m_cPtrList.m_pacList[uSlot]; }
    // copies of the other list's objects (0x456930); the ones here are not deleted
    void operator=(const CIndexList& rcOther)
    {
        unsigned int uCount = rcOther.m_cPtrList.GetCount();
        m_cPtrList.SetSize(uCount);
        for (unsigned int i = 0; i < uCount; i++)
        {
            if (rcOther.GetSlot(i) != NULL)
            {
                m_cPtrList[i] = new T;
                *m_cPtrList[i] = *rcOther.GetSlot(i);
            }
            else
                m_cPtrList[i] = NULL;
        }
        m_cFree = rcOther.m_cFree;
        m_uCurrent = rcOther.m_uCurrent;
        m_bNoFirst = rcOther.m_bNoFirst;
    }

    // leaves place 0 empty, so that 0 is no object's number
    void SkipFirst()
    {
#line 115
        AOA_ASSERT(0 == m_cPtrList.GetCount());
        m_bNoFirst = true;
        m_cPtrList.Add((T*)NULL);
    }

    // makes an object, with bAtEnd in a new place; its place goes to puSlot
    T* AddNew(unsigned int* puSlot, bool bAtEnd = false)
    {
        unsigned int uSlot;
        if (!bAtEnd && m_cFree.m_uCount != 0)
        {
            unsigned int uLast = m_cFree.m_uCount - 1;
            uSlot = m_cFree[uLast];
            m_cFree.Remove(uLast, uLast);
        }
        else
        {
            uSlot = m_cPtrList.Add((T*)NULL);
        }
        m_cPtrList[uSlot] = new T;
        if (puSlot != NULL)
            *puSlot = uSlot;
        return m_cPtrList[uSlot];
    }
    T* Get(unsigned int uId)
    {
        if (uId - 1 < m_cPtrList.m_uCount)
            return m_cPtrList[uId - 1];
        return NULL;
    }
    // the object in a place, or NULL (cleared with memset, as the code shows)
    T* GetAt(unsigned int uSlot)
    {
        T* pc;
        if (uSlot < m_cPtrList.GetCount())
            pc = m_cPtrList[uSlot];
        else
            memset(&pc, 0, sizeof(pc));
        return pc;
    }
    // the object in a place that is in use
    T*& operator[](unsigned int uSlot) { return m_cPtrList[uSlot]; }
    // the object in place uSlot, made if there is none; the places skipped are free
    T* MakeAt(unsigned int uSlot)
    {
        if (m_cPtrList.m_uCount <= uSlot)
        {
            unsigned int uOld = m_cPtrList.m_uCount;
            m_cPtrList.Add(uSlot - uOld + 1, NULL);
            for (unsigned int i = uOld; i < uSlot; i++)
            {
                m_cPtrList[i] = NULL;
                m_cFree.Add(i);
            }
        }
        else if (m_cPtrList[uSlot])
            return m_cPtrList[uSlot];
        m_cPtrList[uSlot] = new T;
        return m_cPtrList[uSlot];
    }
    // whether there is an object in the place
    bool IsUsed(unsigned int uSlot) { return uSlot < m_cPtrList.GetCount() && m_cPtrList.m_pacList[uSlot]; }
    void PutFree(const unsigned int& uSlot) { m_cFree.Add(uSlot); }
    void Delete(unsigned int uSlot)
    {
        if (IsUsed(uSlot))
        {
            delete m_cPtrList[uSlot];
            m_cPtrList[uSlot] = NULL;
            PutFree(uSlot);
        }
    }
    // walks the objects, one walk at a time
    T* GetFirst()
    {
        m_uCurrent = (unsigned int)-1;
        return GetNext();
    }
    T* GetNext()
    {
        for (unsigned int i = m_uCurrent + 1; i < m_cPtrList.m_uCount; i++)
        {
            if (m_cPtrList[i] != NULL)
            {
                m_uCurrent = i;
                return m_cPtrList[i];
            }
        }
        return NULL;
    }
    void DeleteItems()
    {
        for (unsigned int i = 0; i < m_cPtrList.m_uCount; i++)
            if (m_cPtrList[i] != NULL)
                delete m_cPtrList[i];
    }
    void DeleteAll()
    {
        DeleteItems();
        m_cPtrList.Remove(-1, -1);
        m_cFree.RemoveAll();
        m_uCurrent = (unsigned int)-1;
        if (m_bNoFirst)
        {
            T* pcNone = NULL;
            m_cPtrList.Add(1, &pcNone);
        }
    }

    CVarArray<T*>           m_cPtrList;       // +0x00
    CVarArray<unsigned int> m_cFree;        // +0x14 places without an object
    unsigned int            m_uCurrent;     // +0x28 where the walk is
    bool                    m_bNoFirst;     // +0x2c place 0 is never used
};

#endif
