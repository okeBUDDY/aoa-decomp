// Original: AoAIncludeCode\KeyMgr.cpp (ctor 0x4B9D30).
#ifndef KEYMGR_HPP
#define KEYMGR_HPP

class CWinTextBox;  // GfxCode/WinDropList.hpp
#include "KeyInfo.hpp"
#include "LinkList.hpp"
#include "PtrDList.hpp"
#include "Str.hpp"
#include "VarArray.hpp"

#define CHAR_COUNT 256  // values of a character

// Keys that the headers of VC6 have no names for
#define VK_OEM_1 0xBAu     // ;
#define VK_OEM_PLUS 0xBBu  // =
#define VK_OEM_COMMA 0xBCu
#define VK_OEM_MINUS 0xBDu
#define VK_OEM_PERIOD 0xBEu
#define VK_OEM_2 0xBFu  // /
#define VK_OEM_3 0xC0u  // ~
#define VK_OEM_4 0xDBu  // [
#define VK_OEM_5 0xDCu  // the backslash
#define VK_OEM_6 0xDDu  // ]
#define VK_OEM_7 0xDEu  // '

// The key lists have one-byte node IDs.
template <>
struct CPtrNodeID<CKeyInfo> {
  typedef unsigned char ID;
};

// The joystick's position, hat and button state (CInputDx::m_sState; the key
// manager keeps a copy).
struct SJoyState {
  SJoyState() {
    memset(this, 0, sizeof(*this));
    m_abHats[0] = 0u;
    m_abHats[1] = 0u;
    m_abHats[2] = 0u;
    m_abHats[3] = 0u;
  }

  long m_lX;         // +0x00
  long m_lY;         // +0x04
  long m_lZ;         // +0x08 the twist axis
  long m_lThrottle;  // +0x0C
  DWORD m_dwUnused;
  BYTE m_abHats[JOYHAT_COUNT];  // +0x14 one bit per eighth of a turn, 0 =
                                // centred
  DWORD m_dwButtons;            // +0x18 one bit per button

  bool operator==(const SJoyState& r) const {
    return m_abHats[0] == r.m_abHats[0] && m_abHats[1] == r.m_abHats[1] &&
           m_abHats[2] == r.m_abHats[2] && m_abHats[3] == r.m_abHats[3] &&
           m_dwButtons == r.m_dwButtons;
  }
};

#include "KeyNotify.hpp"

// What a key action calls (8 bytes).
struct SKeyNotify {
  SKeyNotify() {
    m_dwGroups = 0u;
    pcNotify = NULL;
  }

  DWORD m_dwGroups;      // +0x00 KEYGROUP_... bits
  IKeyNotify* pcNotify;  // +0x04 (member name from the assert)
};

#define KEYLIST_ID 0x58C1D001u  // in front of saved keys

// The name of an action, "Undef" until it is set.
class CActionName : public CStr {
 public:
  CActionName() { Set("Undef"); }  // 0x4C0DB0
};

typedef CLinkIDNode<CKeyInfo, BYTE> CKeyNode;

// The key bindings a player can change: a saved configuration of the key
// manager.
class CKeyList : public CLinkIDList<CKeyInfo, BYTE> {
 public:
  CKeyList();  // folded with 0x53C350
  void Clear() {
    RemoveAll();
    m_pcLastFound = NULL;
  }
  CKeyNode* FindMatch(const CKeyInfo& rcKey, int iFlags);  // 0x4BFAE0
  CKeyNode* FindNodeById(int iId);                         // 0x4BFB40
  CKeyInfo* FindKeyById(int iId);                          // 0x4BF300
  // the key bound to cKey and byMods for an action, or NULL
  CKeyNode* FindBinding(char cKey, unsigned char byMods, short sAction) {
    if (m_pcLastFound &&
        m_pcLastFound->GetItem()->Matches(cKey, byMods, sAction))
      return m_pcLastFound;
    for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
      if (pcNode->GetItem()->Matches(cKey, byMods, sAction)) {
        m_pcLastFound = pcNode;
        return pcNode;
      }
    }
    return NULL;
  }
  // the node of pcKey itself, or NULL
  CKeyNode* FindNode(CKeyInfo* pcKey) {
    for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
      if (pcNode->m_pcItem == pcKey) return pcNode;
    }
    return NULL;
  }
  // the key of an action, or NULL
  CKeyInfo* FindByAction(short sAction) {
    for (CKeyNode* pcNode = GetFirstNode(); pcNode;
         pcNode = pcNode->GetNext()) {
      if (pcNode->GetItem()->m_sData.sAction == sAction)
        return pcNode->GetItem();
    }
    return NULL;
  }
  // the first key like rcKey, not remembering it
  CKeyInfo* FindKey(const CKeyInfo& rcKey, unsigned char byFlags) {
    for (CKeyNode* pcNode = GetFirstNode(); pcNode;
         pcNode = pcNode->GetNext()) {
      if (pcNode->GetItem()->Compare(rcKey, byFlags)) return pcNode->GetItem();
    }
    return NULL;
  }
  // take a key off the list
  void RemoveKey(CKeyNode* pcNode) {
    if (pcNode) delete pcNode;
  }
  // adds a key; NULL if there is one like it
  CKeyInfo* AddKey(const CKeyInfo& rcKey);  // 0x4BF510
  CKeyInfo* AddCharKey(short sAction, const char* pcDesc, char cKey,
                       unsigned char byMods);  // 0x4BF600
  CKeyInfo* AddButtonKey(short sAction, const char* pcDesc, unsigned int uMask,
                         unsigned char byMods,
                         unsigned char byFlags);  // 0x4BF790
  CKeyInfo* AddHatKey(short sAction, const char* pcDesc, int iHat,
                      unsigned char byDirs, unsigned char byMods,
                      unsigned char byFlags);  // 0x4BF930
  // Bind key iId like rcKey; the key that was bound so before, or NULL.
  CKeyInfo* BindKey(int iId, const CKeyInfo& rcKey) {
    CKeyNode* pcNode = FindMatch(rcKey, KEYCMP_BINDING);
    CKeyInfo* pcKey = FindKeyById(iId);
#line 2221 "D:\\dv\\aoa\\src\\AoAIncludeCode\\KeyMgr.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2244 "C:\\dv\\aoa\\src\\AoAIncludeCode\\KeyMgr.cpp"
#endif
#line LINE_IN(2221, 2221, 2244)
    AOA_ASSERT(pcKey);
    pcKey->CopyBinding(rcKey);
    return pcNode ? pcNode->GetItem() : NULL;
  }
  CKeyInfo* UnmapKey(CKeyInfo* pcKey) {
    CKeyNode* pcNode = FindNode(pcKey);
    if (!pcNode) return NULL;
    if (m_pcLastFound == pcNode) m_pcLastFound = NULL;
    pcKey = pcNode->GetItem();
    pcKey->m_sData.cKey = 0;
    pcKey->m_sData.byMods = 0u;
    pcKey->m_uMask = 0u;
    for (unsigned int i = 0u; i < JOYHAT_COUNT; i++) pcKey->SetHat(i, 0u);
    return pcKey;
  }
  void RemoveKey(CKeyInfo* pcKey) {
    CKeyNode* pcNode = FindNode(pcKey);
    if (pcNode) {
      if (m_pcLastFound == pcNode) m_pcLastFound = NULL;
      pcNode->DeleteNode();
    }
  }
  // refill pcList with the keys of this list
  void CopyTo(CPtrDataList<CKeyInfo>* pcList);  // 0x4BFBA0
  // take the keys of rcOther
  void CopyFrom(CKeyList& rcOther) {
    Clear();
    for (CKeyNode* pcNode = rcOther.GetFirstNode(); pcNode;
         pcNode = pcNode->GetNext())
      AddKey(*pcNode->GetItem());
  }
  void Write(CDataStream& rcStream) {
    rcStream.Write((uint32)KEYLIST_ID);
    g_cLog.Printf("KeyMap: Saving %d keys", m_uNodeCount);
    rcStream.Write(m_uNodeCount);
    for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
      pcNode->GetItem()->Write(rcStream);
  }
  void Read(CDataStream& rcStream);  // 0x4BFC70

// What changed for the views of the keyboard settings (CKeyMgr::UpdateView)
#define KEYVIEW_ADDED 0u
#define KEYVIEW_CHANGED 1u
#define KEYVIEW_REMOVED 2u
#define KEYVIEW_GROUP 3u

  CKeyNode* m_pcLastFound;    // +0x10
  class CKeyMgr* m_pcKeyMgr;  // +0x14
};

#include "ClassLinker.hpp"
#include "MultiConfig.hpp"

// A view on the key manager: told about the keys of the group on show.
// VTABLE: AOA_2_8_0 0x593EE4
// class CKeyView
class CKeyView : public CLinkedView<class CKeyMgr> {
 public:
  virtual void OnKeyAdded(CKeyInfo* pcKey, int iGroups) {}    // slot 6
  virtual void OnKeyChanged(CKeyInfo* pcKey, int iGroups) {}  // slot 7
  virtual void OnKeyRemoved(CKeyInfo* pcKey) {}               // slot 8
  virtual void OnGroup(int iGroup) {}                         // slot 9
};

// VTABLE: AOA_2_8_0 0x59DDD0 CClassLinker<CKeyMgr>
// VTABLE: AOA_2_8_0 0x59DDEC CMultiConfig<CKeyList, unsigned int>
class CKeyMgr : public CMultiConfig<CKeyList>, public CClassLinker<CKeyMgr> {
 public:
  CKeyMgr();                                                        // 0x4B9D30
  virtual void SaveConfig(CKeyList* pcKeys, unsigned int uConfig);  // 0x4BE750
  // Takes pcKeys as the key list and rebuilds the per-character lookups,
  // adding any default key that pcKeys lacks.
  virtual void ApplyConfig(CKeyList* pcKeys, unsigned int uConfig);  // 0x4BEA70
  virtual void InitConfig(CKeyList* pcKeys, unsigned int uConfig);   // 0x4BEB60
  virtual void UpdateView(CView* pcGenView, int iWhat,
                          int iSubject);  // 0x4BF360
  void Write(CDataStream& rcStream);      // 0x4BDE70
  bool Read(CDataStream& rcStream);       // 0x4BE0D0
  bool ReadOld(CDataStream& rcStream,
               unsigned int uConfig);  // 0x4BE3D0 one list, the first version
  // reads the state of the lock keys and forgets the held Shift, Ctrl and Alt
  void ReadLockKeys();
  CKeyInfo* Find(const CKeyInfo& rcKey, int iFlags);
  bool IsDown(int iAction);     // 0x4BF4E0 a key of the action is held
  bool IsTypingChar();          // 0x4BDDA0
  CKeyInfo* FindById(int iId);  // 0x4BDDD0
  void SetNotify(DWORD dwGroups, unsigned short usAction,
                 IKeyNotify* pcNotify);  // 0x4BDC70
#if AOA_VERSION >= AOA_2_9_2
  // tell pcListener about every key too
  void AddListener(IKeyNotify* pcListener);  // 2.9.2: 0x4B7D90
#endif
  // names the action whose bit is set in dwMask
  void SetActionName(DWORD dwMask, const char* pcName);  // 0x4BDD40
  void SetJoyState(const SJoyState* psState);            // 0x4BA380
  // Put the keys without a character (joystick buttons, hats, modifiers) that
  // changed in m_cDown and m_cUp; bSame: the state is the old one.
  void UpdateJoyKeys(bool bSame);  // 0x4BA440
  // Put the keys of the last character in m_cDown; returns the first.
  CKeyInfo* PressCharKeys();  // 0x4BA990
  // Press or release pcKey and tell its action's listener.
  void OnKey(unsigned int uTime, CKeyInfo* pcKey, bool bDown);  // 0x4BACC0
  // Empty m_cDown and put the held keys in m_cUp.
  void ReleaseAllKeys();  // 0x4BA290
  // Tell the listeners of the keys in m_cUp and m_cDown and empty the two.
  void SendKeys();  // 0x4BAA60
  void OnMessage(UINT uMsg, WPARAM wParam,
                 LPARAM lParam);  // 0x4BA580 a window key message
  // show the held keys in the help windows
  void ShowHeldKeys();  // 0x4BEFB0
  // the default key of an action, or NULL
  CKeyInfo* FindDefaultKey(short sAction) {
    return m_cDefaultKeys.FindByAction(sAction);
  }
  // use the default keys, or those of the configuration in use again
  void UseDefaults(bool bDefaults);  // 0x4BEDB0
  // Rebuild the lookups from the key list.
  void LoadKeys() {
    ReleaseAllKeys();
    for (int i = 0; i < CHAR_COUNT; i++) m_acCharKeys[i].RemoveAll();
    m_cAllKeys.RemoveAll();
    m_pcKeys->CopyTo(&m_cAllKeys);
    for (CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.GetFirstNode(); pcNode;
         pcNode = pcNode->GetNext()) {
      CKeyInfo* pcKey = pcNode->GetItem();
      AddToChar(pcKey);
    }
  }
  // let go of all keys and empty the lookups
  void ClearKeys() {
    ReleaseAllKeys();
    for (int i = 0; i < CHAR_COUNT; i++) m_acCharKeys[i].RemoveAll();
    m_cAllKeys.RemoveAll();
  }
  void AddToChar(CKeyInfo* pcKey) { AddChar(pcKey->m_sData.cKey, pcKey); }
  void AddChar(unsigned char cChar, CKeyInfo* pcKey) {
    m_acCharKeys[cChar].Add(pcKey, false);
  }
  void ClearNotify() { m_cNotifyArray.Fill(0u); }
  // make room for uActions actions that tell nobody
  void SetActionCount(unsigned int uActions) {
    m_cNotifyArray.Set(uActions, NULL);
    ClearNotify();
  }
  // file a new key and tell the views
  void LinkKey(CKeyInfo* pcKey) {
    AddToChar(pcKey);
    m_cAllKeys.Add(pcKey, false);
    NotifyViews(KEYVIEW_ADDED, (int)pcKey);
  }
  // the same for a joystick key
  void LinkJoyKey(CKeyInfo* pcKey) {
    m_acCharKeys[0].Add(pcKey, false);
    m_cAllKeys.Add(pcKey, false);
    NotifyViews(KEYVIEW_ADDED, (int)pcKey);
  }
  bool IsActionUsed(unsigned int uAction) {
    return m_cNotifyArray[uAction].pcNotify != NULL;
  }
  // Binds key iKeyId like the default key of the action; false if there is
  // none.
  bool BindKey(short sAction, int iKeyId);  // 0x4BEF40
  // Bind a key like pcDefault; the key that was bound so before, or NULL.
  CKeyInfo* BindKey(int iKeyId,
                    CKeyInfo* pcDefault);  // 0x4BB530
  // Appends the name of pcKey's combination, or without pcKey that of the keys
  // held now, to pcText; false if there is none.
  bool KeyToText(CStr* pcText,
                 CKeyInfo* pcKey);  // 0x4BBD70
  // The parts the control settings window uses.
  CKeyInfo* AddKey(
      const CKeyInfo& rcKey);  // 0x4BAD70 NULL if there is one like it
  CKeyInfo* AddCharKey(short sAction, const char* pcDesc, unsigned char cKey,
                       unsigned char byMods);  // 0x4BAFD0
  CKeyInfo* AddButtonKey(short sAction, const char* pcDesc, unsigned int uMask,
                         unsigned char byMods,
                         unsigned char byFlags);  // 0x4BB1A0
  CKeyInfo* AddHatKey(short sAction, const char* pcDesc, int iHat,
                      unsigned char byDirs, unsigned char byMods,
                      unsigned char byFlags);           // 0x4BB360
  void ListFireGroupKeys(class CGfxWinTable* pcTable);  // 0x4BBCA0
  int FindSame(CKeyInfo* pcKey, int iFlags,
               CVarArray<CKeyInfo*>* pcFound);    // 0x4BB800 how many
  void UnmapKey(CKeyInfo* pcKey);                 // 0x4BB960
  void RemoveKey(CKeyInfo* pcKey);                // 0x4BBB30
  bool TextToKey(CStr* pcText, CKeyInfo* pcKey);  // 0x4BD190
  void RestoreDefaults();                         // 0x4BEB70
  void SetHelpBox(CWinTextBox* pcBox);            // 0x4BEF90
  void ShowGroup(int iGroup);  // 0x4BF0A0 tells the views the keys of a group

  // +0x00 CMultiConfig, +0x18 CClassLinker
#if AOA_VERSION >= AOA_2_9_2
  CVarArray<IKeyNotify*> m_cListeners;  // +0x58 told about every key
#endif
  CKeyList m_cDefaultKeys;  // +0x58 built-in bindings (merged in by 0x4BEA70)
  CKeyList* m_pcKeys;       // +0x70
  CVarArray<SKeyNotify> m_cNotifyArray;   // +0x74
  CVarArray<CActionName> m_cActionNames;  // +0x88
  CPtrDataList<CKeyInfo>
      m_acCharKeys[CHAR_COUNT];  // +0x9C bindings by character
  CPtrDataList<CKeyInfo>
      m_cAllKeys;  // +0x109C every key of m_pcKeys plus missing defaults
  // Keys to release or press at the next update.
  class CKeyEvents : public CPtrDataList<CKeyInfo> {
   public:
    // the node of a key like pcKey, or NULL
    CNode* FindLike(CKeyInfo* pcKey) {
      for (CNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->GetNext()) {
        if (pcNode->GetItem()->Compare(*pcKey, KEYCMP_ACTION)) return pcNode;
      }
      return NULL;
    }
    void AddOnce(CKeyInfo* pcKey) {
      if (!FindLike(pcKey)) Add(pcKey, false);
    }
  };
  CKeyEvents m_cUp;                // +0x10AC keys to release at the next update
  CKeyEvents m_cDown;              // +0x10BC keys to press at the next update
  CPtrDataList<CKeyInfo> m_cHeld;  // +0x10CC keys reported down
  unsigned char m_byCapsLock;      // +0x10DC
  unsigned char m_byScrollLock;    // +0x10DD
  unsigned char m_byNumLock;       // +0x10DE
  // +0x10DF printable character typed this frame (0 if none)
  char m_cTypedChar;
  unsigned char m_byLastChar;   // +0x10E0 last character typed
  unsigned char m_byModifiers;  // +0x10E1 KEYMOD_* that are held
  unsigned char m_byUnused;     // +0x10E2
  // +0x10E4 the joystick as a key (hats, buttons in m_uMask)
  CKeyInfo m_cJoyKey;
  bool m_bKeyDown;   // +0x1150 a key other than Shift, Ctrl or Alt is down
  SJoyState m_sJoy;  // +0x1154 last state passed to SetJoyState
  class CGfxTxtWin* m_pcHelpWin;  // +0x1170
  CWinTextBox* m_pcHelpBox;       // +0x1174
};

#endif
