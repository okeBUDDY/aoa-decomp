// The list of the game's data files that the client comm keeps (0x4959e0-0x495bf8).
// The original file and class names are not known.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "ClientComm.h"

// GLOBAL: AOA_2_8_0 0x5cf6e8
static char* s_apcDataFiles[] =
{
    "cursors.aoa", "data.aoa", "hud.aoa", "sounds.aoa", "terrain.aoa", "scripts.aoa", "~"
};

// FUNCTION: AOA_2_8_0 0x4959e0
// ??0CDataFileNames@@QAE@XZ
CDataFileNames::CDataFileNames()
{
    for (m_iCount = 0; s_apcDataFiles[m_iCount][0] != '~'; m_iCount++)
        ;
    m_ppcNames = NULL;
    m_psFirst = NULL;
    SetNames(s_apcDataFiles, m_iCount);
}

// FUNCTION: AOA_2_8_0 0x495a20
// ??1CDataFileNames@@QAE@XZ
CDataFileNames::~CDataFileNames()
{
    FreeNames();
    while (m_psFirst)
    {
        SNameEntry* psNext = m_psFirst->m_psNext;
        if (m_psFirst)
        {
            delete m_psFirst;
            m_psFirst = NULL;
        }
        m_psFirst = psNext;
    }
}

// FUNCTION: AOA_2_8_0 0x495aa0
// ?SetNames@CDataFileNames@@QAEXPAPADH@Z
void CDataFileNames::SetNames(char** ppcNames, int iCount)
{
    FreeNames();
    m_iCount = iCount;
    if (!m_iCount)
        return;
    m_ppcNames = new char*[m_iCount];
    for (int i = 0; i < m_iCount; i++)
    {
        m_ppcNames[i] = new char[strlen(ppcNames[i]) + 1];
        strcpy(m_ppcNames[i], ppcNames[i]);
        g_cLog.Printf("premap: %s", ppcNames[i]);
    }
}

// FUNCTION: AOA_2_8_0 0x495b80
// ?AddName@CDataFileNames@@QAEXPBD0@Z
void CDataFileNames::AddName(const char* pcEntry, const char* pcFile)
{
    SNameEntry* psNew = new SNameEntry;
    strcpy(psNew->m_szFile, pcFile);
    strcpy(psNew->m_szEntry, pcEntry);
    psNew->m_psNext = m_psFirst;
    m_psFirst = psNew;
}
