// Sorts numbers by their bytes (0x56d8a0-0x56dcc0; the original file name is
// unknown). The items stay where they are: Sort puts their order in m_pdwOrder.
// Placeholder names.
#ifndef RADIXSORT_HPP
#define RADIXSORT_HPP

#include "VarArray.hpp"

struct SSortItem
{
    SSortItem() {}
    SSortItem(DWORD dwKey, DWORD dwData)
    {
        m_dwKey = dwKey;
        m_dwData = dwData;
    }

    DWORD m_dwKey;                      // +0x00
    DWORD m_dwData;                     // +0x04 the user's
};

class CRadixSort : public CVarArray<SSortItem>
{
public:
    CRadixSort();                       // 0x56d8a0
    ~CRadixSort();                      // 0x56d990
    void Sort();                        // 0x56db50

    DWORD* m_pdwCounts;                 // +0x14 four tables of 256
    DWORD* m_pdwOffsets;                // +0x18
    DWORD  m_dwSize;                    // +0x1c items there is room for in the next two
    DWORD  m_dwSorted;                  // +0x20 items at the last Sort
    DWORD* m_pdwOrder;                  // +0x24 the items' places, lowest key first
    DWORD* m_pdwTemp;                   // +0x28
    DWORD  m_dwUnk2c;                   // +0x2c
    DWORD  m_dwUnk30;                   // +0x30

private:
    void Count(const CVarArray<SSortItem>& rcItems);    // 0x56da40
    void FreeOrder()
    {
        if (m_pdwTemp)
        {
            delete [] m_pdwTemp;
            m_pdwTemp = NULL;
        }
        if (m_pdwOrder)
        {
            delete [] m_pdwOrder;
            m_pdwOrder = NULL;
        }
    }
    void ResetOrder()
    {
        for (unsigned int i = 0; i < m_dwSize; i++)
            m_pdwOrder[i] = i;
    }
    void AllocOrder(DWORD dwSize)
    {
        FreeOrder();
        m_pdwOrder = new DWORD[dwSize];
        m_pdwTemp = new DWORD[dwSize];
        m_dwSize = dwSize;
        ResetOrder();
    }
};

#endif
