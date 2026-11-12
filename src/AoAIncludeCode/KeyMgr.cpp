// Original: AoAIncludeCode\KeyMgr.cpp (input key bindings and DirectInput state).
#include "../AoAClientCode/StdAfx.h"
#include "KeyMgr.hpp"
#include "KeyInfo.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/PtrDList.hpp"

// FUNCTION: 0x4ba240
void CKeyMgr::Restore()
{
    m_byCapsLock = (unsigned char)(GetKeyState(VK_CAPITAL) & 1);
    m_byScrollLock = (unsigned char)(GetKeyState(VK_SCROLL) & 1);
    m_byNumLock = (unsigned char)(GetKeyState(VK_NUMLOCK) & 1);
    m_bUnk10e1 = false;
    m_bUnk1121 = false;
}

// FUNCTION: 0x4bde30
CKeyInfo* CKeyMgr::Find(const CKeyInfo& rcKey, int iFlags)
{
    for (CPtrDNode<CKeyInfo>* pcNode = m_pcKeys->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->Compare(rcKey, (unsigned char)iFlags))
            return pcNode->m_pcItem;
    }
    return 0;
}
