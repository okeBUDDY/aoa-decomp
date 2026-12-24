// Original: AoAIncludeCode\KeyMgr.cpp (ctor 0x4b9d30). Partial layout: only the
// members the matched functions touch are named so far.
#ifndef KEYMGR_HPP
#define KEYMGR_HPP

template<class D> class CPtrDataList;

class CKeyList;   // KeyMgr.cpp

// The 2D edit box; GfxCode/WinDropList.hpp has the full class.
#ifndef WINDROPLIST_HPP
class CWinTextBox
{
public:
    void SetText(const char* pcText);   // 0x514160
};
#endif
#include "../UtilCode/Str.hpp"
#include "../UtilCode/VarArray.hpp"
#include "KeyInfo.hpp"
#include "../UtilCode/PtrDList.hpp"

// The joystick's hat and button state, the part of SJoyState the key
// manager keeps (0x1c bytes).
struct SJoyButtons
{
    DWORD m_adwUnk00[5];                // +0x00
    bool  m_abHats[4];                  // +0x14
    DWORD m_dwButtons;                  // +0x18 one bit per button

    bool operator==(const SJoyButtons& r) const
    {
        return m_abHats[0] == r.m_abHats[0] && m_abHats[1] == r.m_abHats[1] &&
               m_abHats[2] == r.m_abHats[2] && m_abHats[3] == r.m_abHats[3] &&
               m_dwButtons == r.m_dwButtons;
    }
};

// The joystick device's polled state (CJoystick::m_sState). Placeholder layout.
struct SJoyState
{
    SJoyButtons m_sButtons;             // +0x00
    BYTE m_abUnrecovered[0x98 - sizeof(SJoyButtons)];
    long m_lX;                          // +0x98
    long m_lY;                          // +0x9c
    long m_lThrottle;                   // +0xa0
    long m_lZ;                          // +0xa4
};

// What a key action calls when one of its keys goes down or up.
class IKeyNotify
{
public:
    virtual void OnKeyDown(CKeyInfo* pcKey);        // slot 0
    virtual void OnKeyUp(CKeyInfo* pcKey);          // slot 1
};

// What a key action calls (8 bytes).
struct SKeyNotify
{
    SKeyNotify() { m_dwArg = 0; pcNotify = NULL; }

    DWORD m_dwArg;                      // +0x00
    IKeyNotify* pcNotify;               // +0x04 (member name from the assert)
};

// The name of an action, "Undef" until it is set (placeholder name).
class CActionName : public CStr
{
public:
    CActionName() { Set("Undef"); }                 // 0x4c0db0
};

#ifdef AOA_SHIPSYSTEM_HPP
// What the views on the keys link to (CLinkedView in GameView.hpp).
class CKeyLinker : public CClassLinker<CKeyLinker>
{
};
#endif

class CKeyMgr
{
public:
    CKeyMgr();
    void Restore();
    CKeyInfo* Find(const CKeyInfo& rcKey, int iFlags);
    bool IsDown(int iKey);                          // 0x4bf4e0
    bool IsTypingChar();                            // 0x4bdda0
    CKeyInfo* FindById(int iId);                    // 0x4bddd0
    void SetNotify(DWORD dwArg, unsigned short usAction, IKeyNotify* pcNotify);   // 0x4bdc70
    // names the action whose bit is set in dwMask
    void SetActionName(DWORD dwMask, const char* pcName);   // 0x4bdd40
    void SetJoyState(const SJoyState* psState);     // 0x4ba380
    void Unknown4ba440(bool bSame);                 // 0x4ba440
    // Mark the joystick-bound keys for the last character as held; returns the first.
    CKeyInfo* Unknown4ba990();                      // 0x4ba990
    // Press or release pcKey and tell its action's listener.
    void OnKey(unsigned int uTime, CKeyInfo* pcKey, bool bDown);    // 0x4bacc0
    // Rebuild m_cDown from the held keys.
    void Unknown4ba290();                           // 0x4ba290
    void Unknown4baa60();                           // 0x4baa60
    void OnMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x4ba580 a window key message
    // show the held keys in the help windows (placeholder name)
    void ShowHeldKeys();                            // 0x4befb0
    // the default key whose sDevice is sDevice, or NULL
    CKeyInfo* FindDefaultKey(short sDevice)
    {
        for (CPtrDNode<CKeyInfo>* pcNode = m_cDefaultKeys.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            if (pcNode->m_pcItem->m_sData.sDevice == sDevice)
                return pcNode->m_pcItem;
        }
        return NULL;
    }
    // Takes pcKeys as the key list and rebuilds the per-character lookups,
    // adding any default key that pcKeys lacks.
    void SetKeyList(CKeyList* pcKeys, int iUnused); // 0x4bea70 (placeholder name)
    // Binds key iKeyId like the default key sDevice; false if there is none.
    bool BindKey(short sDevice, int iKeyId);        // 0x4bef40 (placeholder name)
    void BindKey(int iKeyId, CKeyInfo* pcDefault);  // 0x4bb530 (placeholder name)
    // describe the held keys into pcText (placeholder name)
    // or pcKey's combination if there is one
    void DescribeHeldKeys(CStr* pcText, CKeyInfo* pcKey);   // 0x4bbd70
    // The parts the control settings window uses (placeholder names).
    CKeyInfo* AddKey(const CKeyInfo& rcKey);        // 0x4bad70 NULL if there is one like it
    int  FindSame(CKeyInfo* pcKey, int iFlags, CVarArray<CKeyInfo*>* pcFound);  // 0x4bb800 how many
    void UnmapKey(CKeyInfo* pcKey);                 // 0x4bb960
    void RemoveKey(CKeyInfo* pcKey);                // 0x4bbb30
    bool ParseKey(CStr* pcText, CKeyInfo* pcKey);   // 0x4bd190
    void RestoreDefaults();                         // 0x4beb70
#ifdef AOA_SHIPSYSTEM_HPP
    void AddView(CClassView* pcView) { m_cLinker.AddView(pcView); }
#endif
    void SetHelpBox(CWinTextBox* pcBox);            // 0x4bef90
    void ShowGroup(int iGroup);                     // 0x4bf0a0 tells the views the keys of a group

    unsigned char             m_abUnrecovered[0x18];     // +0x00
#ifdef AOA_SHIPSYSTEM_HPP
    CKeyLinker                m_cLinker;                 // +0x18 tells its views about the keys
#else
    unsigned char             m_abLinker[0x40];          // +0x18
#endif
    CPtrDataList<CKeyInfo>    m_cDefaultKeys;            // +0x58 built-in bindings (merged in by 0x4bea70)
    unsigned char             m_abUnrecovered0[8];       // +0x68
    CKeyList*                 m_pcKeys;                  // +0x70
    CVarArray<SKeyNotify>     m_cNotifyArray;            // +0x74
    CVarArray<CActionName>    m_cActionNames;            // +0x88
    CPtrDataList<CKeyInfo>    m_acCharKeys[256];         // +0x9c bindings by character
    CPtrDataList<CKeyInfo>    m_cAllKeys;                // +0x109c every key of m_pcKeys plus missing defaults
    unsigned char             m_abUnrecovered1[0x10];    // +0x10ac
    CPtrDataList<CKeyInfo>    m_cDown;                   // +0x10bc
    CPtrDataList<CKeyInfo>    m_cHeld;                   // +0x10cc keys reported down
    unsigned char             m_byCapsLock;              // +0x10dc
    unsigned char             m_byScrollLock;            // +0x10dd
    unsigned char             m_byNumLock;               // +0x10de
    char                      m_cTypedChar;              // +0x10df printable character typed this frame (0 if none)
    unsigned char             m_byLastChar;              // +0x10e0 last character typed
    unsigned char             m_byModifiers;             // +0x10e1 modifier bits held; text input ignores 0x10 and 0x40, and bits 1-2 with Backspace copy the previous row
    unsigned char             m_abUnrecovered3[2];       // +0x10e2
    CKeyInfo                  m_cJoyKey;                 // +0x10e4 the joystick as a key (hats, buttons in m_uMask)
    bool                      m_bUnk1150;                // +0x1150 set: the stick does not turn the chase view
    unsigned char             m_abUnrecovered4[3];       // +0x1151
    SJoyButtons               m_sJoy;                    // +0x1154 last state passed to SetJoyState
    class CGfxTxtWin*         m_pcHelpWin;               // +0x1170 placeholder name
    class CWinTextBox*        m_pcHelpBox;               // +0x1174 placeholder name
};

#endif
