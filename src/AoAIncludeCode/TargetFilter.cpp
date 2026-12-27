// CTargetFilter (0x4c2520-0x4c2f01; the original's file and names are unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "TargetFilter.hpp"

// FUNCTION: AOA_2_8_0 0x4c2520
// ??0CTargetFilter@@QAE@XZ
CTargetFilter::CTargetFilter()
{
    m_dwFlags = 0;
    m_cIds.SetSimpleCopy(true);
    m_cUnk38.SetSimpleCopy(true);
    m_cUnk4c.SetSimpleCopy(true);
    m_cUnk4c.SetGrowBy(10);
}

// FUNCTION: AOA_2_8_0 0x4c2590
// ?Clear@CTargetFilter@@QAEXXZ
void CTargetFilter::Clear()
{
    m_dwFlags = 0;
    m_cIds.Remove(-1, -1);
    m_cNames.Remove(-1, -1);
    m_cUnk38.RemoveAll();
    m_cUnk4c.RemoveAll();
    m_cUnk04.Free();
}

// FUNCTION: AOA_2_8_0 0x4c2600
// ??4CTargetFilter@@QAEXABV0@@Z
void CTargetFilter::operator=(const CTargetFilter& rcOther)
{
    m_dwFlags = rcOther.m_dwFlags;
    m_cIds = rcOther.m_cIds;
    m_cNames = rcOther.m_cNames;
    m_cUnk38 = rcOther.m_cUnk38;
    m_cUnk4c = rcOther.m_cUnk4c;
    m_cUnk04 = rcOther.m_cUnk04;
}

// FUNCTION: AOA_2_8_0 0x4c26e0
// ?HasConditions@CTargetFilter@@QAE_NH@Z
bool CTargetFilter::HasConditions(int iCount)
{
    int iFound = 0;
    DWORD dwFlags = m_dwFlags & ~(FILTER_FLAG10 | FILTER_FLAG20 | FILTER_FLAG40);
    for (unsigned int i = 0; i < 4; i++)
    {
        if (dwFlags & (1 << i))
            iFound++;
    }
    if (iFound >= iCount)
        return true;
    return false;
}

// FUNCTION: AOA_2_8_0 0x4c2710
// ?IsSame@CTargetFilter@@QAE_NPBV1@E@Z
bool CTargetFilter::IsSame(const CTargetFilter* pcOther, BYTE byWhat)
{
    if (byWhat & FILTER_IDS)
    {
        if (m_cIds.m_uCount != pcOther->m_cIds.m_uCount)
            return false;
        if (m_cIds.m_uCount && memcmp(m_cIds.m_pacList, pcOther->m_cIds.m_pacList, m_cIds.m_uCount * sizeof(DWORD)) != 0)
            return false;
    }
    if (byWhat & FILTER_NAMES)
    {
        if (m_cNames.m_uCount != pcOther->m_cNames.m_uCount)
            return false;
        if (m_cNames.m_uCount)
        {
            for (unsigned int i = 0; i < m_cNames.m_uCount; i++)
            {
                if (!(m_cNames.m_pacList[i] == pcOther->m_cNames.m_pacList[i]))
                    return false;
            }
        }
    }
    if (byWhat & FILTER_UNK38)
    {
        if (m_cUnk38.m_uCount != pcOther->m_cUnk38.m_uCount)
            return false;
        if (m_cUnk38.m_uCount && memcmp(m_cUnk38.m_pacList, pcOther->m_cUnk38.m_pacList, m_cUnk38.m_uCount * sizeof(DWORD)) != 0)
            return false;
    }
    if (byWhat & FILTER_UNK4C)
    {
        if (m_cUnk4c.m_uCount != pcOther->m_cUnk4c.m_uCount)
            return false;
        if (m_cUnk4c.m_uCount && memcmp(m_cUnk4c.m_pacList, pcOther->m_cUnk4c.m_pacList, m_cUnk4c.m_uCount * sizeof(DWORD)) != 0)
            return false;
    }
    if ((byWhat & FILTER_FLAG10) && IsFlag10On() != pcOther->IsFlag10On())
        return false;
    if ((byWhat & FILTER_FLAG20) && IsFlag20On() != pcOther->IsFlag20On())
        return false;
    if ((byWhat & FILTER_FLAG40) && IsFlag40On() != pcOther->IsFlag40On())
        return false;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4c28e0
// ?SetFlag20@CTargetFilter@@QAEX_N@Z
void CTargetFilter::SetFlag20(bool bOn)
{
    if (bOn)
        m_bFlag20 = 1;
    else
        m_bFlag20 = 0;
}

// FUNCTION: AOA_2_8_0 0x4c2900
// ?SetFlag10@CTargetFilter@@QAEX_N@Z
void CTargetFilter::SetFlag10(bool bOn)
{
    if (bOn)
        m_bFlag10 = 1;
    else
        m_bFlag10 = 0;
}

// FUNCTION: AOA_2_8_0 0x4c2920
// ?SetFlag40@CTargetFilter@@QAEX_N@Z
void CTargetFilter::SetFlag40(bool bOn)
{
    if (bOn)
        m_bFlag40 = 1;
    else
        m_bFlag40 = 0;
}

// FUNCTION: AOA_2_8_0 0x4c2940
// ?SetFlag80@CTargetFilter@@QAEX_N@Z
void CTargetFilter::SetFlag80(bool bOn)
{
    if (bOn)
        m_bFlag80 = 1;
    else
        m_bFlag80 = 0;
}

// FUNCTION: AOA_2_8_0 0x4c2960
// ?AddId@CTargetFilter@@QAEXK@Z
void CTargetFilter::AddId(DWORD dwId)
{
    if (!IsIdsOn())
        m_cIds.RemoveAll();
    else
    {
        unsigned int uNum = m_cIds.m_uCount;
        for (unsigned int i = 0; i < uNum; i++)
        {
            DWORD dwItem = m_cIds.m_pacList[i];
            if (dwItem == dwId)
                return;
        }
    }
    m_bIds = 1;
    unsigned int uIndex = m_cIds.Add(dwId);
}

// FUNCTION: AOA_2_8_0 0x4c2a90
// ?AddName@CTargetFilter@@QAEXABVCStr@@@Z
void CTargetFilter::AddName(const CStr& rcName)
{
    if (!IsNamesOn())
        m_cNames.Remove(-1, -1);
    else
    {
        const char* pcName = rcName.Str();
        for (unsigned int i = 0; i < m_cNames.m_uCount; i++)
        {
            if (m_cNames.m_pacList[i] == pcName)
                return;
        }
    }
    m_bNames = 1;
    m_cNames.Add(rcName);
}

// FUNCTION: AOA_2_8_0 0x4c2b70
// ?AddUnk38@CTargetFilter@@QAEXK@Z
void CTargetFilter::AddUnk38(DWORD dwValue)
{
    // the wrong bit is tested here first
    if (!IsUnk4cOn())
        m_cUnk38.RemoveAll();
    else if (IsUnk38On())
    {
        unsigned int uNum = m_cUnk38.m_uCount;
        for (unsigned int i = 0; i < uNum; i++)
        {
            DWORD dwItem = m_cUnk38.m_pacList[i];
            if (dwItem == dwValue)
                return;
        }
    }
    m_bUnk38 = 1;
    m_cUnk38.Add(dwValue);
}

// FUNCTION: AOA_2_8_0 0x4c2cb0
// ?AddUnk4c@CTargetFilter@@QAEXK@Z
void CTargetFilter::AddUnk4c(DWORD dwValue)
{
    if (!IsUnk4cOn())
        m_cUnk4c.RemoveAll();
    else
    {
        unsigned int uNum = m_cUnk4c.m_uCount;
        for (unsigned int i = 0; i < uNum; i++)
        {
            DWORD dwItem = m_cUnk4c.m_pacList[i];
            if (dwItem == dwValue)
                return;
        }
    }
    m_bUnk4c = 1;
    unsigned int uIndex = m_cUnk4c.Add(dwValue);
}

// FUNCTION: AOA_2_8_0 0x4c2de0
// ?HasUnk4c@CTargetFilter@@QAE_NK@Z
bool CTargetFilter::HasUnk4c(DWORD dwValue)
{
    if (IsUnk4cOn())
    {
        for (unsigned int i = 0; i < m_cUnk4c.m_uCount; i++)
        {
            if (m_cUnk4c.m_pacList[i] == dwValue)
                return true;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4c2e20
// ?HasId@CTargetFilter@@QAE_NK@Z
bool CTargetFilter::HasId(DWORD dwId)
{
    if (IsIdsOn())
    {
        for (unsigned int i = 0; i < m_cIds.m_uCount; i++)
        {
            if (m_cIds.m_pacList[i] == dwId)
                return true;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4c2e50
// ?HasName@CTargetFilter@@QAE_NPBD@Z
bool CTargetFilter::HasName(const char* pcName)
{
    if (IsNamesOn())
    {
        for (unsigned int i = 0; i < m_cNames.m_uCount; i++)
        {
            if (m_cNames.m_pacList[i] == pcName)
                return true;
        }
    }
    return false;
}

// FUNCTION: AOA_2_8_0 0x4c2ed0
// ?HasUnk38@CTargetFilter@@QAE_NK@Z
bool CTargetFilter::HasUnk38(DWORD dwValue)
{
    if (IsUnk38On())
    {
        for (unsigned int i = 0; i < m_cUnk38.m_uCount; i++)
        {
            if (m_cUnk38.m_pacList[i] == dwValue)
                return true;
        }
    }
    return false;
}

// Copies of inline code that the linker kept from earlier objs:
// FUNCTION: AOA_2_8_0 0x403620
// ??0CStr@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x45ff00
// ??_ECStr@@QAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x426270
// ?Remove@?$CVarArray@VCStr@@@@QAEXJJ@Z
