// Original: AoAIncludeCode\KeyMgr.cpp (input key bindings and DirectInput state).
#include "../AoAClientCode/StdAfx.h"
#include "KeyMgr.hpp"
#include "KeyInfo.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/PtrDList.hpp"

// The key manager's key list: a data list that remembers the last node found
// by id.
class CKeyList : public CPtrDataList<CKeyInfo>
{
public:
    CPtrDNode<CKeyInfo>* m_pcLastFound;  // +0x10
};

// FUNCTION: 0x4ba240
void CKeyMgr::Restore()
{
    m_byCapsLock = (unsigned char)(GetKeyState(VK_CAPITAL) & 1);
    m_byScrollLock = (unsigned char)(GetKeyState(VK_SCROLL) & 1);
    m_byNumLock = (unsigned char)(GetKeyState(VK_NUMLOCK) & 1);
    m_bUnk10e1 = false;
    m_cJoyKey.m_sData.byMods = 0;
}

// FUNCTION: 0x4ba290 ?Unknown4ba290@CKeyMgr@@QAEXXZ
void CKeyMgr::Unknown4ba290()
{
    m_cDown.RemoveAll();
    for (CPtrDNode<CKeyInfo>* pcNode = m_cHeld.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        m_cDown.Add(pcNode->m_pcItem, false);
    Unknown4ba990();
}

// FUNCTION: 0x4ba380 ?SetJoyState@CKeyMgr@@QAEXPBUSJoyState@@@Z
void CKeyMgr::SetJoyState(const SJoyState* psState)
{
    if (!(m_sJoy == psState->m_sButtons))
    {
        m_sJoy = psState->m_sButtons;
        m_cJoyKey.m_uMask = m_sJoy.m_dwButtons;
        for (unsigned int i = 0; i < 4; i++)
            m_cJoyKey.SetHat(i, m_sJoy.m_abHats[i]);
        Unknown4ba440(false);
        if (m_sJoy.m_dwButtons != 0 || m_sJoy.m_abHats[0])
            Unknown4befb0();
    }
    else
        Unknown4ba440(true);
    Unknown4baa60();
}

// FUNCTION: 0x4ba990
CKeyInfo* CKeyMgr::Unknown4ba990()
{
    if (m_byLastChar == 0)
        return NULL;
    CKeyInfo* pcFirst = NULL;
    if (m_cJoyKey.m_sData.cKey == 0)
        return NULL;
    if (m_bUnk1150)
    {
        for (CPtrDNode<CKeyInfo>* pcNode = m_acCharKeys[m_byLastChar].m_pcFirstNode;
             pcNode; pcNode = pcNode->m_pcNext)
        {
            CKeyInfo* pcKey = pcNode->m_pcItem;
            if (pcKey->Compare(m_cJoyKey, 3))
            {
                if (pcFirst == NULL)
                    pcFirst = pcKey;
                if (pcKey)
                {
                    CPtrDNode<CKeyInfo>* pcDown;
                    for (pcDown = m_cDown.m_pcFirstNode; pcDown; pcDown = pcDown->m_pcNext)
                        if (pcDown->m_pcItem->Compare(*pcKey, 8))
                            break;
                    if (pcDown == NULL)
                        m_cDown.Add(pcKey, false);
                }
            }
        }
    }
    return pcFirst;
}

// FUNCTION: 0x4bacc0
void CKeyMgr::OnKey(unsigned int uTime, CKeyInfo* pcKey, bool bDown)
{
    IKeyNotify* pcNotify = m_cNotifyArray.m_pacList[(unsigned short)pcKey->m_sData.sDevice].pcNotify;
    if (bDown)
    {
        pcKey->Press(uTime);
        if (!m_cHeld.FindNode(pcKey))
            m_cHeld.Add(pcKey, false);
        if (pcNotify)
            pcNotify->OnKeyDown(pcKey);
    }
    else if (pcKey->m_sData.byFlags & 1)
    {
        pcKey->Release(uTime);
        CPtrDNode<CKeyInfo>* pcNode = m_cHeld.FindNode(pcKey);
        if (pcNode)
            delete pcNode;
        if (pcNotify)
            pcNotify->OnKeyUp(pcKey);
    }
}

// FUNCTION: 0x4bdda0
bool CKeyMgr::IsTypingChar()
{
    if ((m_byLastChar >= 'A' && m_byLastChar <= 'Z') ||
        (m_byLastChar >= '0' && m_byLastChar <= '9') ||
        m_byLastChar == '\r' || m_byLastChar == ' ')
        return true;
    return false;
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

// FUNCTION: 0x4bddd0
// The comma keeps the cached item in eax before the call, as the original does.
CKeyInfo* CKeyMgr::FindById(int iId)
{
    CKeyList* pcKeys = m_pcKeys;
    CPtrDNode<CKeyInfo>* pcNode;
    CKeyInfo* pcLast;
    if (pcKeys->m_pcLastFound && (pcLast = pcKeys->m_pcLastFound->m_pcItem, pcLast->IsId(iId)))
        pcNode = pcKeys->m_pcLastFound;
    else
    {
        for (pcNode = pcKeys->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->m_pcItem->IsId(iId))
            {
                pcKeys->m_pcLastFound = pcNode;
                break;
            }
        }
    }
    if (pcNode)
        return pcNode->m_pcItem;
    return 0;
}

// FUNCTION: 0x4bdc70 ?SetNotify@CKeyMgr@@QAEXKGPAVIKeyNotify@@@Z
void CKeyMgr::SetNotify(DWORD dwArg, unsigned short usAction, IKeyNotify* pcNotify)
{
    unsigned int uCount = m_cNotifyArray.GetCount();
    unsigned int uiAction = usAction;
    if (uiAction >= uCount)
    {
        g_cLog.Printf("WARNING [KeyMgr]: Action[%d] exceed expected count.", uiAction);
        m_cNotifyArray.Add((unsigned short)(usAction - uCount + 1), NULL);
    }
    if (m_cNotifyArray[uiAction].pcNotify && pcNotify)
    {
        g_cLog.Printf("WARNING [KeyMgr]: Action[%d] notify already exisits [0x%x]", uiAction,
                      m_cNotifyArray[uiAction].pcNotify);
#line 1643
        AOA_ASSERT(m_cNotifyArray[ uiAction ].pcNotify == NULL);
    }
    m_cNotifyArray[uiAction].pcNotify = pcNotify;
    m_cNotifyArray[uiAction].m_dwArg = dwArg;
}

// FUNCTION: 0x4bdd40
void CKeyMgr::SetActionName(DWORD dwMask, const char* pcName)
{
    unsigned int uIndex = 0;
    if (dwMask)
    {
        uIndex = 1;
        while (!(dwMask & 1))
        {
            dwMask >>= 1;
            uIndex++;
        }
    }
    if (uIndex >= m_cActionNames.GetCount())
        m_cActionNames.Add(uIndex - m_cActionNames.GetCount() + 1, NULL);
    m_cActionNames[uIndex].Set(pcName);
}
