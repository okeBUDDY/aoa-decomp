// Sorts numbers by their bytes (0x56d8a0-0x56dcc0; the original file name is
// unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "RadixSort.hpp"

// FUNCTION: AOA_2_8_0 0x56d8a0
// ??0CRadixSort@@QAE@XZ
CRadixSort::CRadixSort() : CVarArray<SSortItem>(true)
{
    m_pdwOrder = NULL;
    m_pdwTemp = NULL;
    m_dwSize = 0;
    m_dwSorted = 0;
    m_dwUnk2c = 0;
    m_dwUnk30 = 0;
    m_pdwCounts = new DWORD[4 * 256];
    m_pdwOffsets = new DWORD[256];
    AllocOrder(512);
    ResetOrder();
}

// FUNCTION: AOA_2_8_0 0x56d990
// ??1CRadixSort@@QAE@XZ
CRadixSort::~CRadixSort()
{
    if (m_pdwOffsets)
    {
        delete [] m_pdwOffsets;
        m_pdwOffsets = NULL;
    }
    if (m_pdwCounts)
    {
        delete [] m_pdwCounts;
        m_pdwCounts = NULL;
    }
    FreeOrder();
}

// Count how often each byte value comes up in each of the keys' four bytes.
// FUNCTION: AOA_2_8_0 0x56da40
// ?Count@CRadixSort@@AAEXABV?$CVarArray@USSortItem@@@@@Z
void CRadixSort::Count(const CVarArray<SSortItem>& rcItems)
{
    memset(m_pdwCounts, 0, 4 * 256 * sizeof(DWORD));
    DWORD dwLast = rcItems.m_pacList[m_pdwOrder[0]].m_dwKey;
    const DWORD* pdwOrder = m_pdwOrder;
    const BYTE* pucKey = (const BYTE*)rcItems.m_pacList;
    const BYTE* pucEnd = (const BYTE*)&rcItems.m_pacList[rcItems.m_uCount];
    DWORD* pdwCounts = m_pdwCounts;
    while (pucKey != pucEnd)
    {
        // as long as the last order still holds
        DWORD dwKey = rcItems.m_pacList[*pdwOrder++].m_dwKey;
        if (dwKey < dwLast)
            break;
        dwLast = dwKey;
        pdwCounts[*pucKey++]++;
        pdwCounts[256 + *pucKey++]++;
        pdwCounts[512 + *pucKey++]++;
        pdwCounts[768 + *pucKey++]++;
        pucKey += sizeof(DWORD);
    }
    while (pucKey != pucEnd)
    {
        pdwCounts[*pucKey++]++;
        pdwCounts[256 + *pucKey++]++;
        pdwCounts[512 + *pucKey++]++;
        pdwCounts[768 + *pucKey++]++;
        pucKey += sizeof(DWORD);
    }
}

// FUNCTION: AOA_2_8_0 0x56db50
// ?Sort@CRadixSort@@QAEXXZ
void CRadixSort::Sort()
{
    DWORD dwCount = m_uCount;
    if (!dwCount)
        return;
    if (dwCount != m_dwSorted)
    {
        if (dwCount > m_dwSize)
            AllocOrder(dwCount);
        else
            ResetOrder();
        m_dwSorted = dwCount;
    }
    Count(*this);
    for (unsigned int uByte = 0; uByte < 4; uByte++)
    {
        unsigned int uFirst = uByte * 256;
        DWORD* pdwCounts = &m_pdwCounts[uFirst];
        // nothing to do when all the keys have the same byte here
        bool bNeeded = true;
        for (unsigned int i = 0; i < 256; i++)
        {
            if (pdwCounts[i] == dwCount)
            {
                bNeeded = false;
                break;
            }
            if (pdwCounts[i])
                break;
        }
        if (!bNeeded)
            continue;
        m_pdwOffsets[0] = 0;
        for (i = 1; i < 256; i++)
            m_pdwOffsets[i] = m_pdwOffsets[i - 1] + pdwCounts[i - 1];
        const BYTE* pucKeys = (const BYTE*)m_pacList + uByte;
        DWORD* pdwOrder = m_pdwOrder;
        DWORD* pdwEnd = &m_pdwOrder[dwCount];
        while (pdwOrder != pdwEnd)
        {
            DWORD dwItem = *pdwOrder++;
            m_pdwTemp[m_pdwOffsets[pucKeys[dwItem * sizeof(SSortItem)]]++] = dwItem;
        }
        DWORD* pdwTemp = m_pdwOrder;
        m_pdwOrder = m_pdwTemp;
        m_pdwTemp = pdwTemp;
    }
}
