// Bodies of CDxImageMgr's inline functions (class in Dx7Api.hpp), for the files
// where they are expanded.
#ifndef DXIMAGEMGR_HPP
#define DXIMAGEMGR_HPP

#include "DxSurface.hpp"

inline CLinkIDNode<CDxSurface, unsigned int>* CDxImageMgr::FindSurface(DWORD dwId, const char* pcName)
{
    if (m_pcCurSurface)
    {
        if (dwId && m_pcCurSurface->m_pcItem->m_dwId == dwId)
            return m_pcCurSurface;
        if (pcName && m_pcCurSurface->m_pcItem->m_cName.Compare(pcName, false))
            return m_pcCurSurface;
    }
    for (CLinkIDNode<CDxSurface, unsigned int>* pcNode = m_cSurfaces.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if ((dwId && pcNode->m_pcItem->m_dwId == dwId) || (pcName && pcNode->m_pcItem->m_cName.Compare(pcName, false)))
        {
            m_pcCurSurface = pcNode;
            return pcNode;
        }
    }
    return NULL;
}

#endif
