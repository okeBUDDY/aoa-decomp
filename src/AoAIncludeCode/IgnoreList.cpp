// CIgnoreList: the players whose messages are not shown (0x4956f0-0x4959d2). Its
// log texts call it CIgnore; the original file name is not known.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAGame.h"
#include <stdio.h>

// FUNCTION: AOA_2_8_0 0x4956f0
// ??1CIgnoreList@@QAE@XZ
CIgnoreList::~CIgnoreList()
{
    Clear();
}

// FUNCTION: AOA_2_8_0 0x495730
// ?Add@CIgnoreList@@QAEXPBD@Z
void CIgnoreList::Add(const char* pcName)
{
    if (!pcName)
        return;
    for (SIgnoredName* psName = m_psFirst; psName; psName = psName->m_psNext)
        if (psName->m_cName.Compare(pcName, true))
            return;
    SIgnoredName* psNew = new SIgnoredName;
    psNew->m_cName.Format("%s", pcName);
    g_cLog.Printf("CIgnore::AddToIgnoreList adding [%s]", psNew->m_cName.Str());
    psNew->m_psNext = m_psFirst;
    m_psFirst = psNew;
}

// FUNCTION: AOA_2_8_0 0x4957d0
// ?Remove@CIgnoreList@@QAEXPBD@Z
void CIgnoreList::Remove(const char* pcName)
{
    if (!m_psFirst || !pcName)
        return;
    SIgnoredName* psPrev = NULL;
    for (SIgnoredName* psName = m_psFirst; psName; psName = psName->m_psNext)
    {
        if (psName->m_cName.Compare(pcName, true))
        {
            g_cLog.Printf("[%s] removed from ignore list", psName->m_cName.Str());
            if (psPrev)
                psPrev->m_psNext = psName->m_psNext;
            else
                m_psFirst = psName->m_psNext;
            delete psName;
            return;
        }
        psPrev = psName;
    }
}

// FUNCTION: AOA_2_8_0 0x495860
// ?Load@CIgnoreList@@QAEXPBD@Z
void CIgnoreList::Load(const char* pcFile)
{
    char acName[0x40];
    FILE* pFile = fopen(pcFile, "r");
    if (!pFile)
    {
        g_cLog.Printf("WARNING ::ReadInIgnoreList could not open [%s]", pcFile);
        return;
    }
    Clear();
    while (fscanf(pFile, "%64s", acName) > 0)
        Add(acName);
    fclose(pFile);
}

// FUNCTION: AOA_2_8_0 0x495920
// ?Save@CIgnoreList@@QAEXPBD@Z
void CIgnoreList::Save(const char* pcFile)
{
    FILE* pFile = fopen(pcFile, "wb");
    if (!pFile)
    {
        g_cLog.Printf("WARNING ::WriteOutIgnoreList could not open [%s]", pcFile);
        return;
    }
    for (SIgnoredName* psName = m_psFirst; psName; psName = psName->m_psNext)
        fprintf(pFile, "%s\n", psName->m_cName.Str());
    fclose(pFile);
}

// FUNCTION: AOA_2_8_0 0x4959a0
// ?IsIgnored@CIgnoreList@@QAE_NPBD@Z
bool CIgnoreList::IsIgnored(const char* pcName)
{
    if (pcName)
        for (SIgnoredName* psName = m_psFirst; psName; psName = psName->m_psNext)
            if (psName->m_cName.Compare(pcName, true))
                return true;
    return false;
}

// Folded with 0x4c49d0 in the exe.
CIgnoreList::CIgnoreList()
{
    m_psFirst = NULL;
}
