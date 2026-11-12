// CParams lookups (original file name unknown; linked just before SceneEntityList.cpp).
#include <windows.h>
#include "Params.hpp"
#include "../UtilCode/Str.hpp"
#include "../UtilCode/AoAAssert.hpp"

#define PARAMS_END  '~'

// FUNCTION: 0x4c2100 ?GetValue@CParams@@QAE_NPBDPAH@Z
bool CParams::GetValue(const char* pcName, int* piValue)
{
    int iIndex;
    bool bFound = GetIndexedLookup(pcName, &iIndex);
    *piValue = (int)s_asParams[iIndex].m_fValue;
    return bFound;
}

// FUNCTION: 0x4c2140 ?GetValue@CParams@@QAE_NPBDPAI@Z
bool CParams::GetValue(const char* pcName, unsigned int* puValue)
{
    int iIndex;
    bool bFound = GetIndexedLookup(pcName, &iIndex);
    *puValue = (unsigned int)s_asParams[iIndex].m_fValue;
    return bFound;
}

// FUNCTION: 0x4c2180 ?GetValue@CParams@@QAE_NPBDPAJ@Z
bool CParams::GetValue(const char* pcName, long* plValue)
{
    int iIndex;
    bool bFound = GetIndexedLookup(pcName, &iIndex);
    *plValue = (long)s_asParams[iIndex].m_fValue;
    return bFound;
}

// FUNCTION: 0x4c21c0 ?GetValue@CParams@@QAE_NPBDPAG@Z
bool CParams::GetValue(const char* pcName, unsigned short* pusValue)
{
    int iIndex;
    bool bFound = GetIndexedLookup(pcName, &iIndex);
    *pusValue = (unsigned short)s_asParams[iIndex].m_fValue;
    return bFound;
}

// FUNCTION: 0x4c2200 ?GetValue@CParams@@QAE_NPBDPAM@Z
bool CParams::GetValue(const char* pcName, float* pfValue)
{
    int iIndex;
    if (GetIndexedLookup(pcName, &iIndex))
    {
        *pfValue = s_asParams[iIndex].m_fValue;
        return true;
    }
    return false;
}

// FUNCTION: 0x4c2240
bool CParams::GetIndexedLookup(const char* pcName, int* piIndex)
{
    if (pcName == NULL || piIndex == NULL)
        return false;

    CStr cName(pcName);
    *piIndex = 0;
    while (s_asParams[*piIndex].m_acName[0] != PARAMS_END)
    {
        if (cName.Compare(s_asParams[*piIndex].m_acName, false))
            return true;
        (*piIndex)++;
    }
    g_cLog.Printf("WARNING CParams::GetIndexedLookup Could not match [%s]", pcName);
    return false;
}
