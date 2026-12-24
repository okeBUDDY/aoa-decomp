// CParams lookups (original file name unknown; linked just before SceneEntityList.cpp).
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "Params.hpp"
#include "../UtilCode/Str.hpp"
#include "../UtilCode/AoAAssert.hpp"

#define PARAMS_END  '~'

// Copies word iWord of pcLine, at most uMax characters (placeholder name).
char* GetWord(int iWord, const char* pcLine, char* pcWord, unsigned int uMax);   // 0x56d690

static char s_acLine[0x400];        // 0x5e3dc4 the line being read

// FUNCTION: 0x4c1f60 ??0CParams@@QAE@XZ
CParams::CParams()
{
    m_bLoaded = false;
}

// FUNCTION: 0x4c1f70 ?Init@CParams@@QAEXPBD@Z
void CParams::Init(const char* pcFile)
{
    if (!pcFile)
        return;
    m_bLoaded = false;
    FILE* pFile = fopen(pcFile, "r");
    if (!pFile)
        return;

    bool bEnd = false;
    while (true)
    {
        int i = 0;
        do
        {
            if (fread(&s_acLine[0], 1, 1, pFile) != 1)
                bEnd = true;
        } while (isspace(s_acLine[0]) && !bEnd);
        i = 0;
        do
        {
            i++;
            if (fread(&s_acLine[i], 1, 1, pFile) != 1)
                bEnd = true;
        } while (s_acLine[i] != '\n' && s_acLine[i] != '\r' && !bEnd);
        if (bEnd)
            break;
        if (s_acLine[0] == '#')
            continue;
        s_acLine[i] = '\0';

        char acName[0x100];
        char acValue[0x100];
        GetWord(0, s_acLine, acName, 0xff);
        GetWord(1, s_acLine, acValue, 0xff);
        float fValue = (float)atof(acValue);
        if (GetIndexedLookup(acName, &i))
            s_asParams[i].m_fValue = fValue;
        else
            g_cLog.Printf("WARNING CParams::Init could not match [%s]:[%s]", acName, acValue);
    }
    m_bLoaded = true;
    fclose(pFile);
}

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
