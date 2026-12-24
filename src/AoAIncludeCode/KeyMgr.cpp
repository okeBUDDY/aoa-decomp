// Original: AoAIncludeCode\KeyMgr.cpp (input key bindings and DirectInput state).
#include "../AoAClientCode/StdAfx.h"
#include "KeyMgr.hpp"
#include "KeyInfo.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "../UtilCode/PtrDList.hpp"
#include "../GfxCode/GfxTxtWin.hpp"

// The key manager's key list: a data list that remembers the last node found
// by id.
class CKeyList : public CPtrDataList<CKeyInfo>
{
public:
    CPtrDNode<CKeyInfo>* m_pcLastFound;  // +0x10

    CPtrDNode<CKeyInfo>* FindMatch(const CKeyInfo& rcKey, unsigned char byFlags);  // 0x4bfae0
    CPtrDNode<CKeyInfo>* FindNodeById(int iId);    // 0x4bfb40 (placeholder name)
    CKeyInfo* FindKeyById(int iId);                // 0x4bf300 (placeholder name)
    // the key whose sDevice is sDevice, or NULL
    CKeyInfo* FindByDevice(short sDevice)
    {
        for (CPtrDNode<CKeyInfo>* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->m_pcItem->m_sData.sDevice == sDevice)
                return pcNode->m_pcItem;
        }
        return NULL;
    }
    // refill pcList with the keys of this list (placeholder name)
    void CopyTo(CPtrDataList<CKeyInfo>* pcList);   // 0x4bfba0
};

// FUNCTION: 0x4ba240
void CKeyMgr::Restore()
{
    m_byCapsLock = (unsigned char)(GetKeyState(VK_CAPITAL) & 1);
    m_byScrollLock = (unsigned char)(GetKeyState(VK_SCROLL) & 1);
    m_byNumLock = (unsigned char)(GetKeyState(VK_NUMLOCK) & 1);
    m_byModifiers = 0;
    m_cJoyKey.m_sData.byMods = 0;
}

// The original always calls this one (SetKeyList 0x4bea70 does).
#pragma auto_inline(off)
// FUNCTION: 0x4ba290 ?Unknown4ba290@CKeyMgr@@QAEXXZ
void CKeyMgr::Unknown4ba290()
{
    m_cDown.RemoveAll();
    for (CPtrDNode<CKeyInfo>* pcNode = m_cHeld.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        m_cDown.Add(pcNode->m_pcItem, false);
    Unknown4ba990();
}
#pragma auto_inline(on)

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
            ShowHeldKeys();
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

// near miss: register choice (this in ebp, byFlags in edi in the original)
// node of the first key that Compare()s equal to rcKey under byFlags, trying
// the last one found first; remembers the match. Placeholder name.
// FUNCTION: 0x4bea70 ?SetKeyList@CKeyMgr@@QAEXPAVCKeyList@@H@Z
// Near miss: the original calls CPtrDataList::RemoveAll (0x4c0ae0) and Add
// (0x4c0440) out of line; ours inlines RemoveAll in the 256-list loop.
void CKeyMgr::SetKeyList(CKeyList* pcKeys, int iUnused)
{
    m_pcKeys = pcKeys;
    Unknown4ba290();
    for (int i = 0; i < 256; i++)
        m_acCharKeys[i].RemoveAll();
    m_cAllKeys.RemoveAll();
    m_pcKeys->CopyTo(&m_cAllKeys);
    CPtrDNode<CKeyInfo>* pcNode;
    for (pcNode = m_cAllKeys.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        m_acCharKeys[(unsigned char)pcNode->m_pcItem->m_sData.cKey].Add(pcNode->m_pcItem, false);
    for (pcNode = m_cDefaultKeys.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CKeyInfo* pcKey = pcNode->m_pcItem;
        if (!m_pcKeys->FindByDevice(pcKey->m_sData.sDevice))
        {
            g_cLog.Printf("KeyMgr: inserting newer key entry(%d:%s)",
                          (unsigned short)pcKey->m_sData.sDevice, pcKey->m_sData.acDesc);
            CPtrDNode<CKeyInfo>* pcNew = m_cAllKeys.Add(pcKey, false);
            m_acCharKeys[(unsigned char)pcNew->m_pcItem->m_sData.cKey].Add(pcNew->m_pcItem, false);
        }
    }
}

// FUNCTION: 0x4bef40 ?BindKey@CKeyMgr@@QAE_NFH@Z
bool CKeyMgr::BindKey(short sDevice, int iKeyId)
{
    CKeyInfo* pcDefault = FindDefaultKey(sDevice);
    if (!pcDefault)
        return false;
    BindKey(iKeyId, pcDefault);
    return true;
}

// FUNCTION: 0x4befb0
void CKeyMgr::ShowHeldKeys()
{
    if (m_pcHelpWin || m_pcHelpBox)
    {
        CStr cText(0x80);
        DescribeHeldKeys(&cText, 0);
        if (m_pcHelpWin)
        {
            m_pcHelpWin->ClearLastRow();
            m_pcHelpWin->Printf(cText.Str());
        }
        if (m_pcHelpBox)
            m_pcHelpBox->SetText(cText);
    }
}

// FUNCTION: 0x4bf300 ?FindKeyById@CKeyList@@QAEPAVCKeyInfo@@H@Z
CKeyInfo* CKeyList::FindKeyById(int iId)
{
    CPtrDNode<CKeyInfo>* pcNode = FindNodeById(iId);
    if (pcNode)
        return pcNode->m_pcItem;
    return NULL;
}

// FUNCTION: 0x4bfae0 ?FindMatch@CKeyList@@QAEPAV?$CPtrDNode@VCKeyInfo@@@@ABVCKeyInfo@@E@Z
CPtrDNode<CKeyInfo>* CKeyList::FindMatch(const CKeyInfo& rcKey, unsigned char byFlags)
{
    CKeyInfo* pcLast;
    if (m_pcLastFound && (pcLast = m_pcLastFound->m_pcItem, pcLast->Compare(rcKey, byFlags)))
        return m_pcLastFound;
    CPtrDNode<CKeyInfo>* pcNode = m_pcFirstNode;
    while (pcNode)
    {
        if (pcNode->m_pcItem->Compare(rcKey, byFlags))
        {
            m_pcLastFound = pcNode;
            return pcNode;
        }
        pcNode = pcNode->m_pcNext;
    }
    return 0;
}

// FUNCTION: 0x4bfb40 ?FindNodeById@CKeyList@@QAEPAV?$CPtrDNode@VCKeyInfo@@@@H@Z
CPtrDNode<CKeyInfo>* CKeyList::FindNodeById(int iId)
{
    CKeyInfo* pcLast;
    if (m_pcLastFound && (pcLast = m_pcLastFound->m_pcItem, pcLast->IsId(iId)))
        return m_pcLastFound;
    CPtrDNode<CKeyInfo>* pcNode = m_pcFirstNode;
    while (pcNode)
    {
        if (pcNode->m_pcItem->IsId(iId))
        {
            m_pcLastFound = pcNode;
            return pcNode;
        }
        pcNode = pcNode->m_pcNext;
    }
    return 0;
}

// FUNCTION: 0x4bfba0
void CKeyList::CopyTo(CPtrDataList<CKeyInfo>* pcList)
{
    pcList->RemoveAll();
    for (CPtrDNode<CKeyInfo>* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcList->Add(pcNode->m_pcItem, false);
}

// Compiled from the headers (inlines, template members and deleting destructors).
// FUNCTION: 0x4929c0 ?Add@?$CVarArray@USKeyNotify@@@@QAEIIPBUSKeyNotify@@@Z
// FUNCTION: 0x4c0bd0 ?Add@?$CVarArray@VCActionName@@@@QAEIIPBVCActionName@@@Z
// FUNCTION: 0x4c0db0 ??0CActionName@@QAE@XZ
