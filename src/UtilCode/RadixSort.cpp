// Sorts numbers by their bytes (0x56D8A0-0x56DCC0; the original file name is
// unknown).

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "RadixSort.hpp"

#define KEY_BYTES 4u  // sorted by one after the other
#define BYTE_VALUES 256u
#define START_ENTRIES 512u

// FUNCTION: AOA_2_8_0 0x56D8A0
// ??0CRadixSort@@QAE@XZ
CRadixSort::CRadixSort() : CVarArray<SSortItem>(true) {
  m_pdwOrder = NULL;
  m_pdwTemp = NULL;
  m_dwSize = 0u;
  m_dwSorted = 0u;
  m_dwCalls = 0u;
  m_dwHits = 0u;
  m_pdwCounts = new DWORD[KEY_BYTES * BYTE_VALUES];
  m_pdwOffsets = new DWORD[BYTE_VALUES];
  AllocOrder(START_ENTRIES);
  ResetOrder();
}

// FUNCTION: AOA_2_8_0 0x56D990
// ??1CRadixSort@@QAE@XZ
CRadixSort::~CRadixSort() {
  SAFE_DELETE_ARRAY(m_pdwOffsets);
  SAFE_DELETE_ARRAY(m_pdwCounts);
  FreeOrder();
}

// Count how often each byte value comes up in each of the keys' four bytes.
// FUNCTION: AOA_2_8_0 0x56DA40
// ?Count@CRadixSort@@AAEXABV?$CVarArray@USSortItem@@@@@Z
void CRadixSort::Count(const CVarArray<SSortItem>& rcItems) {
  memset(m_pdwCounts, 0, KEY_BYTES * BYTE_VALUES * sizeof(DWORD));
  DWORD dwLast = rcItems.m_pacList[m_pdwOrder[0]].m_dwKey;
  const DWORD* pdwOrder = m_pdwOrder;
  const BYTE* pucKey = (const BYTE*)rcItems.m_pacList;
  const BYTE* pucEnd = (const BYTE*)&rcItems.m_pacList[rcItems.m_uCount];
  DWORD* pdwCounts = m_pdwCounts;
  while (pucKey != pucEnd) {
    // as long as the last order still holds
    DWORD dwKey = rcItems.m_pacList[*pdwOrder++].m_dwKey;
    if (dwKey < dwLast) break;
    dwLast = dwKey;
    pdwCounts[*pucKey++]++;
    pdwCounts[BYTE_VALUES + *pucKey++]++;
    pdwCounts[2u * BYTE_VALUES + *pucKey++]++;
    pdwCounts[3u * BYTE_VALUES + *pucKey++]++;
    pucKey += sizeof(DWORD);
  }
  while (pucKey != pucEnd) {
    pdwCounts[*pucKey++]++;
    pdwCounts[BYTE_VALUES + *pucKey++]++;
    pdwCounts[2u * BYTE_VALUES + *pucKey++]++;
    pdwCounts[3u * BYTE_VALUES + *pucKey++]++;
    pucKey += sizeof(DWORD);
  }
}

#if AOA_VERSION >= AOA_2_9_2
// The item with these data gets the key; a new one is added if there is none.
// Items without data are always added.
// FUNCTION: AOA_2_9_2 0x52B740
// ?SetKey@CRadixSort@@QAEXKK@Z
void CRadixSort::SetKey(DWORD dwKey, DWORD dwData) {
  if (dwData != 0u) {
    for (unsigned int i = 0u; i < m_uCount; i++) {
      if (m_pacList[i].m_dwData == dwData) {
        m_pacList[i].m_dwKey = dwKey;
        return;
      }
    }
  }
  SSortItem sItem(dwKey, dwData);
  Add(1u, &sItem);
}

// Removes the item with these data, or all that have none.
// FUNCTION: AOA_2_9_2 0x52B7A0
// ?RemoveItem@CRadixSort@@QAEXK@Z
void CRadixSort::RemoveItem(DWORD dwData) {
  unsigned int i = 0u;
  while (i < m_uCount) {
    if (m_pacList[i].m_dwData == dwData) {
      Remove(i, i);
      if (dwData != 0u) return;
    } else {
      i++;
    }
  }
}
#endif

// Sorts the order of the items, not the items: one pass for each byte of the
// key, the lowest first.
// FUNCTION: AOA_2_8_0 0x56DB50
// ?Sort@CRadixSort@@QAEXXZ
void CRadixSort::Sort() {
  DWORD dwCount = m_uCount;
  if (!dwCount) return;
  if (dwCount != m_dwSorted) {
    if (dwCount > m_dwSize)
      AllocOrder(dwCount);
    else
      ResetOrder();
    m_dwSorted = dwCount;
  }
  Count(*this);
  for (unsigned int uByte = 0u; uByte < KEY_BYTES; uByte++) {
    unsigned int uFirst = uByte * BYTE_VALUES;
    DWORD* pdwCounts = &m_pdwCounts[uFirst];
    // nothing to do when all the keys have the same byte here
    bool bNeeded = true;
    for (unsigned int i = 0u; i < BYTE_VALUES; i++) {
      if (pdwCounts[i] == dwCount) {
        bNeeded = false;
        break;
      }
      if (pdwCounts[i]) break;
    }
    if (!bNeeded) continue;
    m_pdwOffsets[0] = 0u;
    for (i = 1u; i < BYTE_VALUES; i++)
      m_pdwOffsets[i] = m_pdwOffsets[i - 1u] + pdwCounts[i - 1u];
    const BYTE* pucKeys = (const BYTE*)m_pacList + uByte;
    DWORD* pdwOrder = m_pdwOrder;
    DWORD* pdwEnd = &m_pdwOrder[dwCount];
    while (pdwOrder != pdwEnd) {
      DWORD dwItem = *pdwOrder++;
      m_pdwTemp[m_pdwOffsets[pucKeys[dwItem * sizeof(SSortItem)]]++] = dwItem;
    }
    DWORD* pdwTemp = m_pdwOrder;
    m_pdwOrder = m_pdwTemp;
    m_pdwTemp = pdwTemp;
  }
}
