// Original: AoAIncludeCode\KeyMgr.cpp (ctor 0x4b9d30).
#ifndef KEYMGR_HPP
#define KEYMGR_HPP

class CWinTextBox;                   // GfxCode/WinDropList.hpp
#include "Str.hpp"
#include "VarArray.hpp"
#include "KeyInfo.hpp"
#include "PtrDList.hpp"
#include "LinkList.hpp"

// The key lists have one-byte node IDs.
template <>
struct CPtrNodeID<CKeyInfo>
{
    typedef unsigned char ID;
};

// The joystick's position, hat and button state (CInputDx::m_sState; the key
// manager keeps a copy).
struct SJoyState
{
    SJoyState()
    {
        memset(this, 0, sizeof(*this));
        m_abHats[0] = 0;
        m_abHats[1] = 0;
        m_abHats[2] = 0;
        m_abHats[3] = 0;
    }

    long  m_lX;                         // +0x00
    long  m_lY;                         // +0x04
    long  m_lZ;                         // +0x08 the twist axis
    long  m_lThrottle;                  // +0x0c
    DWORD m_dwUnk10;
    BYTE  m_abHats[4];                  // +0x14 one bit per eighth of a turn, 0 = centred
    DWORD m_dwButtons;                  // +0x18 one bit per button

    bool operator==(const SJoyState& r) const
    {
        return m_abHats[0] == r.m_abHats[0] && m_abHats[1] == r.m_abHats[1] &&
               m_abHats[2] == r.m_abHats[2] && m_abHats[3] == r.m_abHats[3] &&
               m_dwButtons == r.m_dwButtons;
    }
};

#include "KeyNotify.hpp"

// What a key action calls (8 bytes).
struct SKeyNotify
{
    SKeyNotify() { m_dwGroups = 0; pcNotify = NULL; }

    DWORD m_dwGroups;                   // +0x00 KEYGROUP_... bits
    IKeyNotify* pcNotify;               // +0x04 (member name from the assert)
};

// The name of an action, "Undef" until it is set (placeholder name).
class CActionName : public CStr
{
public:
    CActionName() { Set("Undef"); }                 // 0x4c0db0
};

typedef CLinkIDNode<CKeyInfo, BYTE> CKeyNode;

// The key bindings a player can change: a saved configuration of the key
// manager. Placeholder names.
class CKeyList : public CLinkIDList<CKeyInfo, BYTE>
{
public:
    CKeyList();                                     // folded with 0x53c350
    void Clear()
    {
        RemoveAll();
        m_pcLastFound = NULL;
    }
    CKeyNode* FindMatch(const CKeyInfo& rcKey, int iFlags);  // 0x4bfae0
    CKeyNode* FindNodeById(int iId);                // 0x4bfb40
    CKeyInfo* FindKeyById(int iId);                 // 0x4bf300
    // the key bound to cKey and byMods for an action, or NULL
    CKeyNode* FindBinding(char cKey, unsigned char byMods, short sAction)
    {
        if (m_pcLastFound && m_pcLastFound->GetItem()->Matches(cKey, byMods, sAction))
            return m_pcLastFound;
        for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->GetItem()->Matches(cKey, byMods, sAction))
            {
                m_pcLastFound = pcNode;
                return pcNode;
            }
        }
        return NULL;
    }
    // the node of pcKey itself, or NULL
    CKeyNode* FindNode(CKeyInfo* pcKey)
    {
        for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->m_pcItem == pcKey)
                return pcNode;
        }
        return NULL;
    }
    // the key whose sDevice is sDevice, or NULL
    CKeyInfo* FindByDevice(short sDevice)
    {
        for (CKeyNode* pcNode = GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
        {
            if (pcNode->GetItem()->m_sData.sDevice == sDevice)
                return pcNode->GetItem();
        }
        return NULL;
    }
    // the first key like rcKey, not remembering it
    CKeyInfo* FindKey(const CKeyInfo& rcKey, unsigned char byFlags)
    {
        for (CKeyNode* pcNode = GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
        {
            if (pcNode->GetItem()->Compare(rcKey, byFlags))
                return pcNode->GetItem();
        }
        return NULL;
    }
    // Add a key; NULL if there is one like it.
    // take a key off the list (placeholder name)
    void RemoveKey(CKeyNode* pcNode)
    {
        if (pcNode)
            delete pcNode;
    }
    CKeyInfo* AddKey(const CKeyInfo& rcKey);        // 0x4bf510
    CKeyInfo* AddCharKey(short sAction, const char* pcDesc, char cKey, unsigned char byMods);   // 0x4bf600
    CKeyInfo* AddButtonKey(short sAction, const char* pcDesc, unsigned int uMask,
                           unsigned char byMods, unsigned char byFlags);    // 0x4bf790
    CKeyInfo* AddHatKey(short sAction, const char* pcDesc, int iHat, unsigned char byDirs,
                        unsigned char byMods, unsigned char byFlags);       // 0x4bf930
    // Bind key iId like rcKey; the key that was bound so before, or NULL.
    CKeyInfo* BindKey(int iId, const CKeyInfo& rcKey)
    {
        CKeyNode* pcNode = FindMatch(rcKey, 7);
        CKeyInfo* pcKey = FindKeyById(iId);
#line 2221 "D:\\dv\\aoa\\src\\AoAIncludeCode\\KeyMgr.cpp"
        AOA_ASSERT(pcKey);
        pcKey->CopyBinding(rcKey);
        return pcNode ? pcNode->GetItem() : NULL;
    }
    CKeyInfo* UnmapKey(CKeyInfo* pcKey)
    {
        CKeyNode* pcNode = FindNode(pcKey);
        if (!pcNode)
            return NULL;
        if (m_pcLastFound == pcNode)
            m_pcLastFound = NULL;
        pcKey = pcNode->GetItem();
        pcKey->m_sData.cKey = 0;
        pcKey->m_sData.byMods = 0;
        pcKey->m_uMask = 0;
        for (unsigned int i = 0; i < 4; i++)
            pcKey->SetHat(i, 0);
        return pcKey;
    }
    void RemoveKey(CKeyInfo* pcKey)
    {
        CKeyNode* pcNode = FindNode(pcKey);
        if (pcNode)
        {
            if (m_pcLastFound == pcNode)
                m_pcLastFound = NULL;
            pcNode->DeleteNode();
        }
    }
    // refill pcList with the keys of this list
    void CopyTo(CPtrDataList<CKeyInfo>* pcList);    // 0x4bfba0
    // take the keys of rcOther
    void CopyFrom(CKeyList& rcOther)
    {
        Clear();
        for (CKeyNode* pcNode = rcOther.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
            AddKey(*pcNode->GetItem());
    }
    void Write(CDataStream& rcStream)
    {
        rcStream.Write((uint32)0x58c1d001);
        g_cLog.Printf("KeyMap: Saving %d keys", m_uNodeCount);
        rcStream.Write(m_uNodeCount);
        for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            pcNode->GetItem()->Write(rcStream);
    }
    void Read(CDataStream& rcStream);               // 0x4bfc70

    CKeyNode*      m_pcLastFound;       // +0x10
    class CKeyMgr* m_pcKeyMgr;          // +0x14
};

#include "MultiConfig.hpp"
#include "ClassLinker.hpp"

// A view on the key manager: told about the keys of the group on show.
// VTABLE: AOA_2_8_0 0x593ee4
// class CKeyView
class CKeyView : public CLinkedView<class CKeyMgr>
{
public:
    virtual void OnKeyAdded(CKeyInfo* pcKey, int iArg) {}       // slot 6
    virtual void OnKeyChanged(CKeyInfo* pcKey, int iArg) {}     // slot 7
    virtual void OnKeyRemoved(CKeyInfo* pcKey) {}               // slot 8
    virtual void OnGroup(int iGroup) {}                         // slot 9
};

// VTABLE: AOA_2_8_0 0x59ddd0 CClassLinker<CKeyMgr>
// VTABLE: AOA_2_8_0 0x59ddec CMultiConfig<CKeyList, unsigned int>
class CKeyMgr : public CMultiConfig<CKeyList>, public CClassLinker<CKeyMgr>
{
public:
    CKeyMgr();                                      // 0x4b9d30
    virtual void SaveConfig(CKeyList* pcKeys, unsigned int uConfig);    // 0x4be750
    // Takes pcKeys as the key list and rebuilds the per-character lookups,
    // adding any default key that pcKeys lacks.
    virtual void ApplyConfig(CKeyList* pcKeys, unsigned int uConfig);   // 0x4bea70
    virtual void InitConfig(CKeyList* pcKeys, unsigned int uConfig);    // 0x4beb60
    virtual void UpdateView(CView* pcGenView, int iWhat, int iArg);   // 0x4bf360
    void Write(CDataStream& rcStream);              // 0x4bde70
    bool Read(CDataStream& rcStream);               // 0x4be0d0
    bool ReadOld(CDataStream& rcStream, unsigned int uConfig);  // 0x4be3d0 one list, the first version
    void Restore();
    CKeyInfo* Find(const CKeyInfo& rcKey, int iFlags);
    bool IsDown(int iKey);                          // 0x4bf4e0
    bool IsTypingChar();                            // 0x4bdda0
    CKeyInfo* FindById(int iId);                    // 0x4bddd0
    void SetNotify(DWORD dwGroups, unsigned short usAction, IKeyNotify* pcNotify);  // 0x4bdc70
    // names the action whose bit is set in dwMask
    void SetActionName(DWORD dwMask, const char* pcName);   // 0x4bdd40
    void SetJoyState(const SJoyState* psState);     // 0x4ba380
    // Put the keys without a character (joystick buttons, hats, modifiers) that
    // changed in m_cDown and m_cUp; bSame: the state is the old one.
    void UpdateJoyKeys(bool bSame);                 // 0x4ba440
    // Put the keys of the last character in m_cDown; returns the first.
    CKeyInfo* PressCharKeys();                      // 0x4ba990
    // Press or release pcKey and tell its action's listener.
    void OnKey(unsigned int uTime, CKeyInfo* pcKey, bool bDown);    // 0x4bacc0
    // Empty m_cDown and put the held keys in m_cUp.
    void ReleaseAllKeys();                          // 0x4ba290
    // Tell the listeners of the keys in m_cUp and m_cDown and empty the two.
    void SendKeys();                                // 0x4baa60
    void OnMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x4ba580 a window key message
    // show the held keys in the help windows (placeholder name)
    void ShowHeldKeys();                            // 0x4befb0
    // the default key whose sDevice is sDevice, or NULL
    CKeyInfo* FindDefaultKey(short sDevice) { return m_cDefaultKeys.FindByDevice(sDevice); }
    // use the default keys, or those of the configuration in use again (placeholder name)
    void UseDefaults(bool bDefaults);               // 0x4bedb0
    // Rebuild the lookups from the key list.
    // the same as ReleaseAllKeys, expanded
    void ReleaseKeys()
    {
        m_cDown.RemoveAll();
        for (CPtrDNode<CKeyInfo>* pcNode = m_cHeld.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            m_cUp.Add(pcNode->m_pcItem, false);
        PressCharKeys();
    }
    // the same as LoadKeys: RestoreDefaults and UseDefaults have it expanded this way
    void ReloadKeys()
    {
        ReleaseKeys();
        for (int i = 0; i < 256; i++)
            m_acCharKeys[i].RemoveAll();
        m_cAllKeys.RemoveAll();
        m_pcKeys->CopyTo(&m_cAllKeys);
        for (CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
            AddToChar(pcNode->GetItem());
    }
    void LoadKeys()
    {
        ReleaseAllKeys();
        ClearKeys();
        m_pcKeys->CopyTo(&m_cAllKeys);
        for (CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
            AddToChar(pcNode->GetItem());
    }
    void ClearKeys()
    {
        for (int i = 0; i < 256; i++)
            m_acCharKeys[i].RemoveAll();
        m_cAllKeys.RemoveAll();
    }
    void AddToChar(CKeyInfo* pcKey) { AddChar(pcKey->m_sData.cKey, pcKey); }
    void AddChar(unsigned char cChar, CKeyInfo* pcKey) { m_acCharKeys[cChar].Add(pcKey, false); }
    void ClearNotify() { m_cNotifyArray.Fill(0); }
    // make room for uActions actions that tell nobody
    void SetActionCount(unsigned int uActions) 
    {
        m_cNotifyArray.Set(uActions, NULL);
        ClearNotify();
    }
    // file a new key and tell the views
    void LinkKey(CKeyInfo* pcKey)
    {
        AddToChar(pcKey);
        m_cAllKeys.Add(pcKey, false);
        NotifyViews(0, (int)pcKey);
    }
    // the same for a joystick key
    void LinkJoyKey(CKeyInfo* pcKey)
    {
        m_acCharKeys[0].Add(pcKey, false);
        m_cAllKeys.Add(pcKey, false);
        NotifyViews(0, (int)pcKey);
    }
    bool IsActionUsed(unsigned int uAction) { return m_cNotifyArray[uAction].pcNotify != NULL; }
    // Binds key iKeyId like the default key sDevice; false if there is none.
    bool BindKey(short sDevice, int iKeyId);        // 0x4bef40 (placeholder name)
    // Bind a key like pcDefault; the key that was bound so before, or NULL.
    CKeyInfo* BindKey(int iKeyId, CKeyInfo* pcDefault);     // 0x4bb530 (placeholder name)
    // describe the held keys into pcText (placeholder name)
    // or pcKey's combination if there is one
    bool DescribeHeldKeys(CStr* pcText, CKeyInfo* pcKey);   // 0x4bbd70
    // The parts the control settings window uses (placeholder names).
    CKeyInfo* AddKey(const CKeyInfo& rcKey);        // 0x4bad70 NULL if there is one like it
    CKeyInfo* AddCharKey(short sAction, const char* pcDesc, unsigned char cKey, unsigned char byMods);   // 0x4bafd0
    CKeyInfo* AddButtonKey(short sAction, const char* pcDesc, unsigned int uMask,
                           unsigned char byMods, unsigned char byFlags);    // 0x4bb1a0
    CKeyInfo* AddHatKey(short sAction, const char* pcDesc, int iHat, unsigned char byDirs,
                        unsigned char byMods, unsigned char byFlags);       // 0x4bb360
    void ListJoyKeys(class CGfxWinTable* pcTable);  // 0x4bbca0 the actions 0x8b to 0x90
    int  FindSame(CKeyInfo* pcKey, int iFlags, CVarArray<CKeyInfo*>* pcFound);  // 0x4bb800 how many
    void UnmapKey(CKeyInfo* pcKey);                 // 0x4bb960
    void RemoveKey(CKeyInfo* pcKey);                // 0x4bbb30
    bool TextToKey(CStr* pcText, CKeyInfo* pcKey);  // 0x4bd190
    void RestoreDefaults();                         // 0x4beb70
    void SetHelpBox(CWinTextBox* pcBox);            // 0x4bef90
    void ShowGroup(int iGroup);                     // 0x4bf0a0 tells the views the keys of a group

                                                         // +0x00 CMultiConfig, +0x18 CClassLinker
    CKeyList                  m_cDefaultKeys;            // +0x58 built-in bindings (merged in by 0x4bea70)
    CKeyList*                 m_pcKeys;                  // +0x70
    CVarArray<SKeyNotify>     m_cNotifyArray;            // +0x74
    CVarArray<CActionName>    m_cActionNames;            // +0x88
    CPtrDataList<CKeyInfo>    m_acCharKeys[256];         // +0x9c bindings by character
    CPtrDataList<CKeyInfo>    m_cAllKeys;                // +0x109c every key of m_pcKeys plus missing defaults
    // Keys to release or press at the next update. Placeholder name.
    class CKeyEvents : public CPtrDataList<CKeyInfo>
    {
    public:
        // the node of a key like pcKey, or NULL
        CNode* FindLike(CKeyInfo* pcKey)
        {
            for (CNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->GetNext())
            {
                if (pcNode->GetItem()->Compare(*pcKey, 8))
                    return pcNode;
            }
            return NULL;
        }
        void AddOnce(CKeyInfo* pcKey)
        {
            if (!FindLike(pcKey))
                Add(pcKey, false);
        }
    };
    CKeyEvents                m_cUp;                     // +0x10ac keys to release at the next update
    CKeyEvents                m_cDown;                   // +0x10bc keys to press at the next update
    CPtrDataList<CKeyInfo>    m_cHeld;                   // +0x10cc keys reported down
    unsigned char             m_byCapsLock;              // +0x10dc
    unsigned char             m_byScrollLock;            // +0x10dd
    unsigned char             m_byNumLock;               // +0x10de
    char                      m_cTypedChar;              // +0x10df printable character typed this frame (0 if none)
    unsigned char             m_byLastChar;              // +0x10e0 last character typed
    unsigned char             m_byModifiers;             // +0x10e1 modifier bits held; text input ignores 0x10 and 0x40, and bits 1-2 with Backspace copy the previous row
    unsigned char             m_byUnk10e2;               // +0x10e2
    CKeyInfo                  m_cJoyKey;                 // +0x10e4 the joystick as a key (hats, buttons in m_uMask)
    bool                      m_bKeyDown;                // +0x1150 a key other than Shift, Ctrl or Alt is down
    unsigned char             m_abUnrecovered4[3];       // +0x1151
    SJoyState               m_sJoy;                    // +0x1154 last state passed to SetJoyState
    class CGfxTxtWin*         m_pcHelpWin;               // +0x1170 placeholder name
    CWinTextBox*              m_pcHelpBox;               // +0x1174 placeholder name
};

#endif
