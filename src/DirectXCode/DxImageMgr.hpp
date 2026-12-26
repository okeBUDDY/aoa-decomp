// Bodies of CDxImageMgr's inline functions (class in Dx7Api.hpp), for the files
// where they are expanded.
#ifndef DXIMAGEMGR_HPP
#define DXIMAGEMGR_HPP

#include "DxSurface.hpp"

inline DWORD GetSurfaceId(CDxSurface* pcSurface) { return pcSurface->m_dwId; }

inline CLinkIDNode<CDxSurface, unsigned int>* CDxImageMgr::FindSurface(DWORD dwId, const char* pcName)
{
    if (m_pcCurSurface)
    {
        if (dwId && GetSurfaceId(m_pcCurSurface->GetItem()) == dwId)
            return m_pcCurSurface;
        if (pcName && m_pcCurSurface->GetItem()->m_cName.Compare(pcName, false))
            return m_pcCurSurface;
    }
    for (CLinkIDNode<CDxSurface, unsigned int>* pcNode = m_cSurfaces.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (dwId && pcNode->GetItem()->m_dwId == dwId)
        {
            m_pcCurSurface = pcNode;
            return pcNode;
        }
        if (pcName && pcNode->GetItem()->m_cName.Compare(pcName, false))
        {
            m_pcCurSurface = pcNode;
            return pcNode;
        }
    }
    return NULL;
}

#endif
