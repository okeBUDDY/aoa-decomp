// The part of CLifeLinker that is not inline (0x540770; the original file is
// unknown, its neighbours are DirectXCode).
#include <windows.h>
#include <process.h>
#include "LogFile.hpp"
#include "LifeLinker.hpp"

// FUNCTION: 0x540770
CLifeLinker* CLifeLinker::LookUpLink(unsigned long dwData)
{
    for (unsigned int i = 0; i < m_cLinks.m_uCount; i++)
        if (m_cLinks.m_pacList[i].m_dwData == dwData)
            return m_cLinks.m_pacList[i].m_pcLink;
    return NULL;
}
