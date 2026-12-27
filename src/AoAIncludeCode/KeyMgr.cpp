#line 2 "D:\\dv\\aoa\\src\\AoAIncludeCode\\KeyMgr.cpp"
// Original: AoAIncludeCode\KeyMgr.cpp (input key bindings and DirectInput state).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "KeyMgr.hpp"
#include "KeyActions.hpp"
#include "WinDropList.hpp"
#include "KeyInfo.hpp"
#include "AoAAssert.hpp"
#include "PtrDList.hpp"
#include "Timer.hpp"
#include "StrParser.hpp"
#include "WinMgr.hpp"
#include "GameWndMgr.hpp"
#include "GfxTxtWin.hpp"
#include "GfxWinTable.hpp"

extern CTimer* g_pcTime;

// whether a character is the virtual key code of its own key
inline bool IsKeyChar(unsigned char c)
{
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z');
}

// FUNCTION: AOA_2_8_0 0x4b9d30
// ??0CKeyMgr@@QAE@XZ
CKeyMgr::CKeyMgr() : m_cJoyKey(0)
{
    m_byModifiers = 0;
    m_byUnk10e2 = 0;
    m_pcHelpWin = NULL;
    m_pcHelpBox = NULL;
    m_bKeyDown = false;
    Restore();
    m_byLastChar = 0;
    m_cTypedChar = 0;
    SetActionCount(300);
    CKeyEvents& rcUp = m_cUp;
    CKeyEvents& rcDown = m_cDown;
    rcUp.m_bUnk = true;
    rcDown.m_bUnk = true;
    RestoreDefaults();
}

// The compiler makes the destructor: it does not set the vtables again.
// FUNCTION: AOA_2_8_0 0x4b9f90
// ??1CKeyMgr@@UAE@XZ

// FUNCTION: AOA_2_8_0 0x4ba240
// ?Restore@CKeyMgr@@QAEXXZ
void CKeyMgr::Restore()
{
    m_byCapsLock = (unsigned char)(GetKeyState(VK_CAPITAL) & 1);
    m_byScrollLock = (unsigned char)(GetKeyState(VK_SCROLL) & 1);
    m_byNumLock = (unsigned char)(GetKeyState(VK_NUMLOCK) & 1);
    m_byModifiers = 0;
    m_cJoyKey.SetMods(0);
}

// The original always calls this one (SetKeyList 0x4bea70 does).
#pragma auto_inline(off)
// FUNCTION: AOA_2_8_0 0x4ba290
// ?ReleaseAllKeys@CKeyMgr@@QAEXXZ
void CKeyMgr::ReleaseAllKeys()
{
    m_cDown.RemoveAll();
    for (CPtrDNode<CKeyInfo>* pcNode = m_cHeld.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        m_cUp.Add(pcNode->m_pcItem, false);
    PressCharKeys();
}
#pragma auto_inline(on)

// Near miss, 1 byte: the last test jumps to the other copy of the closing
// SendKeys call.
// FUNCTION: AOA_2_8_0 0x4ba380
// ?SetJoyState@CKeyMgr@@QAEXPBUSJoyState@@@Z
void CKeyMgr::SetJoyState(const SJoyState* psState)
{
    if (!(m_sJoy == *psState))
    {
        m_sJoy = *psState;
        m_cJoyKey.m_uMask = m_sJoy.m_dwButtons;
        for (unsigned int i = 0; i < 4; i++)
            m_cJoyKey.SetHat(i, m_sJoy.m_abHats[i]);
        UpdateJoyKeys(false);
        if (m_sJoy.m_dwButtons != 0 || m_sJoy.m_abHats[0])
            ShowHeldKeys();
    }
    else
        UpdateJoyKeys(true);
    SendKeys();
}

// FUNCTION: AOA_2_8_0 0x4ba440
// ?UpdateJoyKeys@CKeyMgr@@QAEX_N@Z
void CKeyMgr::UpdateJoyKeys(bool bSame)
{
    CPtrDNode<CKeyInfo>* pcNode = m_cHeld.GetFirstNode();
    if (!bSame)
    {
        for (; pcNode; pcNode = pcNode->GetNext())
        {
            CKeyInfo* pcKey = pcNode->GetItem();
            bool bOff = !pcKey->Compare(m_cJoyKey, 6);
            if (pcKey->m_sData.cKey == 0 && pcKey->IsDown() && bOff)
                if (pcKey)
                    m_cUp.AddOnce(pcKey);
        }
    }
    if (m_cJoyKey.m_uMask || m_cJoyKey.IsHatMapped(-1))
    {
        for (pcNode = m_acCharKeys[0].GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
        {
            CKeyInfo* pcKey = pcNode->GetItem();
            if (pcKey->m_sData.cKey == 0 && pcKey->Compare(m_cJoyKey, 6))
            {
                if ((((pcKey->m_sData.byFlags >> 1) & bSame) & 1) || !(pcKey->m_sData.byFlags & 1))
                    if (pcKey)
                        m_cDown.AddOnce(pcKey);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4ba580
// ?OnMessage@CKeyMgr@@QAEXIIJ@Z
void CKeyMgr::OnMessage(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    m_byLastChar = 0;
    m_cTypedChar = 0;
    if (uMsg == WM_CHAR)
    {
        if (!(m_byModifiers & (KEYMOD_CTRL | KEYMOD_ALT)))
            m_cTypedChar = (char)wParam;
        return;
    }
    MapVirtualKey(wParam, 2);
    bool bExtended = ((DWORD)lParam >> 24) & 1;
    if (bExtended)
        m_byModifiers |= KEYMOD_EXTENDED;
    else
        m_byModifiers &= ~KEYMOD_EXTENDED;
    unsigned char byKey = (unsigned char)wParam;
    if (uMsg == WM_SYSKEYUP)
    {
        if (byKey != VK_SHIFT)
            m_bKeyDown = false;
        else
            m_byModifiers &= ~KEYMOD_SHIFT;
        if (!(lParam & 0x20000000))
            m_byModifiers &= ~KEYMOD_ALT;
    }
    else if (uMsg == WM_SYSKEYDOWN)
    {
        if (lParam & 0x20000000)
            m_byModifiers |= KEYMOD_ALT;
        if (byKey == VK_SHIFT)
            m_byModifiers |= KEYMOD_SHIFT;
        else
            m_bKeyDown = true;
    }
    else if (uMsg == WM_KEYUP)
    {
        switch (byKey)
        {
        case VK_CAPITAL:
            m_byCapsLock = 0;
            break;
        case VK_NUMLOCK:
            m_byNumLock = 0;
            break;
        case VK_MENU:
            m_byModifiers &= ~KEYMOD_ALT;
            break;
        case VK_CONTROL:
            if (bExtended)
                m_byModifiers &= ~KEYMOD_RCTRL;
            else
                m_byModifiers &= ~KEYMOD_LCTRL;
            break;
        case VK_SHIFT:
            m_byModifiers &= ~KEYMOD_SHIFT;
            break;
        case VK_SCROLL:
            m_byScrollLock = 0;
        default:
            m_bKeyDown = false;
            break;
        }
    }
    else if (uMsg == WM_KEYDOWN)
    {
        switch (byKey)
        {
        case VK_MENU:
            m_byModifiers |= KEYMOD_ALT;
            break;
        case VK_CONTROL:
            if (bExtended)
                m_byModifiers |= KEYMOD_RCTRL;
            else
                m_byModifiers |= KEYMOD_LCTRL;
            break;
        case VK_SHIFT:
            m_byModifiers |= KEYMOD_SHIFT;
            break;
        case VK_CAPITAL:
            m_byCapsLock = 1;
            break;
        case VK_NUMLOCK:
            m_byNumLock = 1;
            break;
        case VK_SCROLL:
            m_byScrollLock = 1;
        default:
            m_bKeyDown = true;
            break;
        }
    }
    m_cJoyKey.m_sData.byMods = m_byModifiers;
    unsigned int uRepeat = lParam & 0xff;
    switch (byKey)
    {
    case VK_SHIFT:
    case VK_CONTROL:
    case VK_MENU:
        if (uRepeat == 1)
            UpdateJoyKeys(false);
        break;
    case VK_CAPITAL:
    case VK_NUMLOCK:
        break;
    default:
        m_byLastChar = byKey;
        break;
    }
    m_cJoyKey.SetChar(m_byLastChar);
    if (m_bKeyDown && uRepeat == 1 && m_byLastChar != VK_RETURN)
        ShowHeldKeys();
}

// FUNCTION: AOA_2_8_0 0x4ba990
// ?PressCharKeys@CKeyMgr@@QAEPAVCKeyInfo@@XZ
CKeyInfo* CKeyMgr::PressCharKeys()
{
    if (m_byLastChar == 0)
        return NULL;
    CKeyInfo* pcFirst = NULL;
    if (m_cJoyKey.m_sData.cKey == 0)
        return NULL;
    if (m_bKeyDown)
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

// FUNCTION: AOA_2_8_0 0x4baa60
// ?SendKeys@CKeyMgr@@QAEXXZ
void CKeyMgr::SendKeys()
{
    unsigned int uNow = g_pcTime->Now();
    CPtrDNode<CKeyInfo>* pcNode;
    if (!m_bKeyDown)
    {
        for (pcNode = m_cHeld.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
        {
            CKeyInfo* pcKey = pcNode->GetItem();
            if (pcKey->m_sData.cKey != 0 && pcKey->m_sData.cKey == m_cJoyKey.m_sData.cKey && pcKey->IsDown())
                if (pcKey)
                    m_cUp.AddOnce(pcKey);
        }
    }
    for (pcNode = m_cUp.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
        OnKey(uNow, pcNode->GetItem(), false);
    for (pcNode = m_cDown.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
        OnKey(uNow, pcNode->GetItem(), true);
    m_byModifiers &= ~KEYMOD_EXTENDED;
    m_cJoyKey.m_sData.byMods = m_byModifiers;
    m_cUp.RemoveAll();
    m_cDown.RemoveAll();
}

// FUNCTION: AOA_2_8_0 0x4bacc0
// ?OnKey@CKeyMgr@@QAEXIPAVCKeyInfo@@_N@Z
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

// FUNCTION: AOA_2_8_0 0x4bad70
// ?AddKey@CKeyMgr@@QAEPAVCKeyInfo@@ABV2@@Z
CKeyInfo* CKeyMgr::AddKey(const CKeyInfo& rcKey)
{
    CKeyInfo* pcKey = m_pcKeys->AddKey(rcKey);
    if (pcKey)
    {
        AddToChar(pcKey);
        m_cAllKeys.Add(pcKey, false);
        NotifyViews(0, (int)pcKey);
    }
    return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4bafd0
// ?AddCharKey@CKeyMgr@@QAEPAVCKeyInfo@@FPBDEE@Z
CKeyInfo* CKeyMgr::AddCharKey(short sAction, const char* pcDesc, unsigned char cKey, unsigned char byMods)
{
    CKeyInfo* pcKey = m_pcKeys->AddCharKey(sAction, pcDesc, cKey, byMods);
    if (pcKey)
        LinkKey(pcKey);
    return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4bb1a0
// ?AddButtonKey@CKeyMgr@@QAEPAVCKeyInfo@@FPBDIEE@Z
CKeyInfo* CKeyMgr::AddButtonKey(short sAction, const char* pcDesc, unsigned int uMask,
                                unsigned char byMods, unsigned char byFlags)
{
    CKeyInfo* pcKey = m_pcKeys->AddButtonKey(sAction, pcDesc, uMask, byMods, byFlags);
    if (pcKey)
        LinkJoyKey(pcKey);
    return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4bb360
// ?AddHatKey@CKeyMgr@@QAEPAVCKeyInfo@@FPBDHEEE@Z
CKeyInfo* CKeyMgr::AddHatKey(short sAction, const char* pcDesc, int iHat, unsigned char byDirs,
                             unsigned char byMods, unsigned char byFlags)
{
    CKeyInfo* pcKey = m_pcKeys->AddHatKey(sAction, pcDesc, iHat, byDirs, byMods, byFlags);
    if (pcKey)
        LinkJoyKey(pcKey);
    return pcKey;
}

// FUNCTION: AOA_2_8_0 0x4bb530
// ?BindKey@CKeyMgr@@QAEPAVCKeyInfo@@HPAV2@@Z
CKeyInfo* CKeyMgr::BindKey(int iKeyId, CKeyInfo* pcDefault)
{
    CKeyInfo* pcMatchKey = FindById(iKeyId);
#line 620
    AOA_ASSERT(pcMatchKey);
    unsigned char cOld = pcMatchKey->m_sData.cKey;
    CKeyInfo* pcSame = m_pcKeys->BindKey(iKeyId, *pcDefault);
    if (cOld != (unsigned char)pcDefault->m_sData.cKey)
    {
        CPtrDNode<CKeyInfo>* pcNode = m_acCharKeys[cOld].FindNode(pcMatchKey);
        if (pcNode)
            pcNode->DeleteNode();
        AddChar(pcDefault->m_sData.cKey, pcMatchKey);
    }
    NotifyViews(1, (int)pcMatchKey);
    return pcSame;
}

// FUNCTION: AOA_2_8_0 0x4bb800
// ?FindSame@CKeyMgr@@QAEHPAVCKeyInfo@@HPAV?$CVarArray@PAVCKeyInfo@@@@@Z
int CKeyMgr::FindSame(CKeyInfo* pcKey, int iFlags, CVarArray<CKeyInfo*>* pcFound)
{
    if (pcFound)
        pcFound->Remove(-1, -1);
    int iCount = 0;
    for (CKeyNode* pcNode = m_pcKeys->GetFirstNode(); pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->GetItem()->Compare(*pcKey, (unsigned char)iFlags))
        {
            iCount++;
            if (pcFound)
                pcFound->Add(pcNode->GetItem());
        }
    }
    return iCount;
}

// FUNCTION: AOA_2_8_0 0x4bb960
// ?UnmapKey@CKeyMgr@@QAEXPAVCKeyInfo@@@Z
void CKeyMgr::UnmapKey(CKeyInfo* pcKey)
{
    if (pcKey)
    {
        CKeyInfo* pcFound = m_pcKeys->UnmapKey(pcKey);
        if (pcFound)
            NotifyViews(1, (int)pcFound);
    }
}

// FUNCTION: AOA_2_8_0 0x4bbb30
// ?RemoveKey@CKeyMgr@@QAEXPAVCKeyInfo@@@Z
void CKeyMgr::RemoveKey(CKeyInfo* pcKey)
{
    if (pcKey)
    {
        CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.FindNode(pcKey);
        if (pcNode)
        {
            NotifyViews(2, (int)pcNode->GetItem());
            pcNode->DeleteNode();
        }
        pcNode = m_acCharKeys[(unsigned char)pcKey->m_sData.cKey].FindNode(pcKey);
        if (pcNode)
            pcNode->DeleteNode();
        m_pcKeys->RemoveKey(pcKey);
    }
}

// FUNCTION: AOA_2_8_0 0x4bbca0
// ?ListJoyKeys@CKeyMgr@@QAEXPAVCGfxWinTable@@@Z
void CKeyMgr::ListJoyKeys(CGfxWinTable* pcTable)
{
    pcTable->RemoveRows();
    CStr cText(0x80, true);
    int iRow = 0;
    for (CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    {
        CKeyInfo* pcKey = pcNode->GetItem();
        int iAction = pcKey->GetAction();
        if (iAction >= ACTION_FIRE_GROUP_1 && iAction <= ACTION_FIRE_GROUP_6)
        {
            cText.Empty();
            pcTable->SetCell(0, iRow, pcKey->m_sData.acDesc, (unsigned long)pcKey);
            pcTable->SetRowData(iRow, (unsigned long)pcKey);
            iRow++;
        }
    }
}

// Describe pcKey, or the keys held now if it is 0.
// FUNCTION: AOA_2_8_0 0x4bbd70
// ?DescribeHeldKeys@CKeyMgr@@QAE_NPAVCStr@@PAVCKeyInfo@@@Z
bool CKeyMgr::DescribeHeldKeys(CStr* pcText, CKeyInfo* pcKey)
{
    unsigned char byKey = 0;
    unsigned char byMods;
    unsigned int dwButtons;
    bool bHats = false;
    if (pcKey)
    {
        dwButtons = pcKey->m_uMask;
        byMods = pcKey->m_sData.byMods;
        bHats = pcKey->IsHatMapped(-1) > 0;
        if (dwButtons == 0 && !bHats)
            byKey = pcKey->GetChar();
    }
    else
    {
        dwButtons = m_sJoy.m_dwButtons;
        byMods = m_byModifiers;
        for (unsigned int i = 0; i < 4; i++)
            bHats |= m_sJoy.m_abHats[i] != 0;
        if (dwButtons == 0 && !bHats)
        {
            if (m_bKeyDown)
                byKey = m_byLastChar;
            else
                byKey = 0;
        }
    }
    switch (byKey)
    {
    case 0:
        if (dwButtons != 0 || bHats)
            break;
    case VK_SHIFT:
    case VK_CONTROL:
    case VK_MENU:
    case VK_CAPITAL:
    case VK_NUMLOCK:
        return false;
    }
    if (byMods & KEYMOD_ALT)
        *pcText += "Alt + ";
    if (byMods & KEYMOD_SHIFT)
        *pcText += "Shift + ";
    if ((byMods & KEYMOD_LCTRL) && (byMods & KEYMOD_RCTRL))
        *pcText += "Ctrl + ";
    else if (byMods & KEYMOD_LCTRL)
        *pcText += "LCtrl + ";
    else if (byMods & KEYMOD_RCTRL)
        *pcText += "RCtrl + ";
    if (byKey)
    {
        if (IsKeyChar(byKey))
            pcText->Format("%s%c", pcText->Str(), byKey);
        else if (byKey >= VK_F1 && byKey <= VK_F24)
            pcText->Format("%sF%d", pcText->Str(), byKey - VK_F1 + 1);
        else if (byKey >= VK_NUMPAD0 && byKey <= VK_NUMPAD9)
            pcText->Format("%sNum_%d", pcText->Str(), byKey - VK_NUMPAD0);
        else if (byMods & KEYMOD_EXTENDED)
        {
            switch (byKey)
            {
            case VK_DIVIDE:
                *pcText += "Num_/";
                break;
            case VK_RWIN:
                *pcText += "RWin";
                break;
            case VK_LWIN:
                *pcText += "LWin";
                break;
            case VK_APPS:
                *pcText = "AppMenu";
                break;
            case VK_PRIOR:
                *pcText += "PageUp";
                break;
            case VK_NEXT:
                *pcText += "PageDown";
                break;
            case VK_END:
                *pcText += "End";
                break;
            case VK_HOME:
                *pcText += "Home";
                break;
            case VK_LEFT:
                *pcText += "Left_Arrow";
                break;
            case VK_UP:
                *pcText += "Up_Arrow";
                break;
            case VK_RIGHT:
                *pcText += "Right_Arrow";
                break;
            case VK_DOWN:
                *pcText += "Down_Arrow";
                break;
            case VK_RETURN:
                *pcText += "Num_Enter";
                break;
            case VK_INSERT:
                *pcText += "Insert";
                break;
            case VK_DELETE:
                *pcText += "Delete";
                break;
            default:
                *pcText += "*eUnk*";
                return false;
            }
        }
        else
        {
            switch (byKey)
            {
            case VK_ESCAPE:
                *pcText += "ESC";
                break;
            case VK_PAUSE:
                *pcText += "Pause";
                break;
            case VK_SCROLL:
                *pcText += "Scroll_Lock";
                break;
            case 0xc0:
                *pcText += "~";
                break;
            case 0xbd:
                *pcText += "-";
                break;
            case 0xbb:
                *pcText += "=";
                break;
            case 0xdc:
                *pcText += "\\";
                break;
            case VK_BACK:
                *pcText += "Backspace";
                break;
            case VK_TAB:
                *pcText += "Tab";
                break;
            case 0xdb:
                *pcText += "[";
                break;
            case 0xdd:
                *pcText += "]";
                break;
            case 0xba:
                *pcText += ";";
                break;
            case 0xde:
                *pcText += "'";
                break;
            case VK_RETURN:
                *pcText += "Enter";
                break;
            case 0xbc:
                *pcText += ",";
                break;
            case 0xbe:
                *pcText += ".";
                break;
            case 0xbf:
                *pcText += "/";
                break;
            case VK_SPACE:
                *pcText += "Spacebar";
                break;
            case VK_PRINT:
                *pcText += "PrintScrn";
                break;
            case VK_MULTIPLY:
                *pcText += "Num_*";
                break;
            case VK_SUBTRACT:
                *pcText += "Num_-";
                break;
            case VK_ADD:
                *pcText += "Num_+";
                break;
            case VK_HOME:
                *pcText += "Num_Home";
                break;
            case VK_UP:
                *pcText += "Num_Up_Arrow";
                break;
            case VK_PRIOR:
                *pcText += "Num_PageUp";
                break;
            case VK_LEFT:
                *pcText += "Num_Left_Arrow";
                break;
            case VK_CLEAR:
                *pcText += "Num_Empty";
                break;
            case VK_RIGHT:
                *pcText += "Num_Right_Arrow";
                break;
            case VK_END:
                *pcText += "Num_End";
                break;
            case VK_DOWN:
                *pcText += "Num_Down_Arrow";
                break;
            case VK_NEXT:
                *pcText += "Num_PageDown";
                break;
            case VK_INSERT:
                *pcText += "Num_Insert";
                break;
            case VK_DELETE:
                *pcText += "Num_Delete";
                break;
            case VK_DECIMAL:
                *pcText += "Num_.";
                break;
            default:
                *pcText += "*Unk*";
                return false;
            }
        }
    }
    if (dwButtons)
    {
        if (byKey && !IsStrEmpty(*pcText))
            *pcText += " + ";
        CStr cButton(0x10);
        bool bAny = false;
        for (int i = 0; i < 32; i++)
        {
            if (dwButtons & (1 << i))
            {
                if (bAny)
                    *pcText += " + ";
                cButton.Format("Btn%d", i + 1);
                *pcText += cButton;
                bAny = true;
            }
        }
    }
    if (bHats)
    {
        if ((byKey || dwButtons) && !IsStrEmpty(*pcText))
            *pcText += " + ";
        for (unsigned int i = 0; i < 4; i++)
        {
            int iDirs = pcKey ? pcKey->GetHat(i) : m_sJoy.m_abHats[i];
            CStr cHat;
            cHat.Format("Hat%d-", i);
            if (iDirs & 1)
            {
                *pcText += cHat;
                *pcText += "Up";
            }
            else if (iDirs & 4)
            {
                *pcText += cHat;
                *pcText += "Right";
            }
            else if (iDirs & 0x10)
            {
                *pcText += cHat;
                *pcText += "Down";
            }
            else if (iDirs & 0x40)
            {
                *pcText += cHat;
                *pcText += "Left";
            }
        }
    }
    return true;
}

static inline void MakeUpper(CStr& rcText)
{
    if (rcText.m_pcStr != 0)
        strupr(rcText.m_pcStr);
}

// NEAR MISS: 1 byte; the exe stores the first i = 0 from eax (uWord), ours from edi (a zero kept there).
// FUNCTION: AOA_2_8_0 0x4bd190
// ?TextToKey@CKeyMgr@@QAE_NPAVCStr@@PAVCKeyInfo@@@Z
bool CKeyMgr::TextToKey(CStr* pcText, CKeyInfo* pcKey)
{
    CStrParser cParser;
    cParser.SetSeparators("+ \n");
    cParser.SetText(pcText->Str());
    pcKey->m_sData.cKey = 0;
    pcKey->m_uMask = 0;
    pcKey->m_sData.byMods = 0;
    if (cParser.GetWordCount() == 0)
        return false;
    g_cLog.Printf("TextToKey: Input[%s]", pcText->Str());
    CStr cWord(0x20);
    unsigned int i = 0;
    unsigned int uWord = 0;
    for (; i < cParser.GetWordCount(); uWord = ++i)
    {
        unsigned char byKey;
        cParser.GetWord(cWord, uWord);
        MakeUpper(cWord);
        if (cWord.Compare("Alt", false))
            pcKey->m_sData.byMods |= 1;
        else if (cWord.Compare("Shift", false))
            pcKey->m_sData.byMods |= 0x10;
        else if (cWord.Compare("Ctrl", false))
            pcKey->m_sData.byMods |= 6;
        else if (cWord.Compare("LCtrl", false))
            pcKey->m_sData.byMods |= 2;
        else if (cWord.Compare("RCtrl", false))
            pcKey->m_sData.byMods |= 4;
        else if (cWord.GetLength() == 1 && IsKeyChar(byKey = cWord.Str()[0]))
            pcKey->SetChar(byKey);
        else if (cWord.GetLength() <= 3 && ((byKey = cWord.Str()[0]) == 'F' || byKey == 'f') &&
                 (byKey = (unsigned char)atoi(cWord.Str() + 1)) < 24 && byKey > 0)
            pcKey->SetChar(byKey + VK_F1 - 1);
        else
        {
            if (cWord.CompareWild("Num_*", false))
            {
                char cKey = cWord.Str()[4];
                byKey = (unsigned char)atoi(cWord.Str() + 4);
                if (byKey == 0)
                {
                    if (cKey == '0')
                    {
                        pcKey->SetChar(VK_NUMPAD0);
                        continue;
                    }
                }
                else if (byKey <= 9)
                {
                    pcKey->SetChar(byKey + VK_NUMPAD0);
                    continue;
                }
                if (cKey == '/')
                {
                    pcKey->SetChar(VK_DIVIDE);
                    pcKey->m_sData.byMods |= 0x40;
                    continue;
                }
                if (cWord.Compare("Num_Enter", false))
                {
                    pcKey->SetChar(VK_RETURN);
                    pcKey->m_sData.byMods |= 0x40;
                    continue;
                }
            }
            if (cWord.Compare("RWin", false))
            {
                pcKey->SetChar(VK_RWIN);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("LWin", false))
            {
                pcKey->SetChar(VK_LWIN);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("AppMenu", false))
            {
                pcKey->SetChar(VK_APPS);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("PageUp", false))
            {
                pcKey->SetChar(VK_PRIOR);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("PageDown", false))
            {
                pcKey->SetChar(VK_NEXT);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("End", false))
            {
                pcKey->SetChar(VK_END);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("Home", false))
            {
                pcKey->SetChar(VK_HOME);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("Left_Arrow", false))
            {
                pcKey->SetChar(VK_LEFT);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("Up_Arrow", false))
            {
                pcKey->SetChar(VK_UP);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("Right_Arrow", false))
            {
                pcKey->SetChar(VK_RIGHT);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("Down_Arrow", false))
            {
                pcKey->SetChar(VK_DOWN);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("Num_Enter", false))
            {
                pcKey->SetChar(VK_RETURN);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("Insert", false))
            {
                pcKey->SetChar(VK_INSERT);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("Delete", false))
            {
                pcKey->SetChar(VK_DELETE);
                pcKey->m_sData.byMods |= 0x40;
            }
            else if (cWord.Compare("ESC", false))
                pcKey->SetChar(VK_ESCAPE);
            else if (cWord.Compare("Pause", false))
                pcKey->SetChar(VK_PAUSE);
            else if (cWord.Compare("Scroll_Lock", false))
                pcKey->SetChar(VK_SCROLL);
            else if (cWord.Compare("~", false))
                pcKey->SetChar(0xc0);
            else if (cWord.Compare("-", false))
                pcKey->SetChar(0xbd);
            else if (cWord.Compare("=", false))
                pcKey->SetChar(0xbb);
            else if (cWord.Compare("\\", false))
                pcKey->SetChar(0xdc);
            else if (cWord.Compare("Backspace", false))
                pcKey->SetChar(VK_BACK);
            else if (cWord.Compare("Tab", false))
                pcKey->SetChar(VK_TAB);
            else if (cWord.Compare("[", false))
                pcKey->SetChar(0xdb);
            else if (cWord.Compare("]", false))
                pcKey->SetChar(0xdd);
            else if (cWord.Compare(";", false))
                pcKey->SetChar(0xba);
            else if (cWord.Compare("'", false))
                pcKey->SetChar(0xde);
            else if (cWord.Compare("Enter", false))
                pcKey->SetChar(VK_RETURN);
            else if (cWord.Compare(",", false))
                pcKey->SetChar(0xbc);
            else if (cWord.Compare(".", false))
                pcKey->SetChar(0xbe);
            else if (cWord.Compare("/", false))
                pcKey->SetChar(0xbf);
            else if (cWord.Compare("Spacebar", false))
                pcKey->SetChar(VK_SPACE);
            else if (cWord.Compare("PrintScrn", false))
                pcKey->SetChar(VK_PRINT);
            else if (cWord.Compare("Num_*", false))
                pcKey->SetChar(VK_MULTIPLY);
            else if (cWord.Compare("Num_-", false))
                pcKey->SetChar(VK_SUBTRACT);
            else if (cWord.Compare("Num_", false))
                pcKey->SetChar(VK_ADD);
            else if (cWord.Compare("Num_Home", false))
                pcKey->SetChar(VK_HOME);
            else if (cWord.Compare("Num_Up_Arrow", false))
                pcKey->SetChar(VK_UP);
            else if (cWord.Compare("Num_PageUp", false))
                pcKey->SetChar(VK_PRIOR);
            else if (cWord.Compare("Num_Left_Arrow", false))
                pcKey->SetChar(VK_LEFT);
            else if (cWord.Compare("Num_Empty", false))
                pcKey->SetChar(VK_CLEAR);
            else if (cWord.Compare("Num_Right_Arrow", false))
                pcKey->SetChar(VK_RIGHT);
            else if (cWord.Compare("Num_End", false))
                pcKey->SetChar(VK_END);
            else if (cWord.Compare("Num_Down_Arrow", false))
                pcKey->SetChar(VK_DOWN);
            else if (cWord.Compare("Num_PageDown", false))
                pcKey->SetChar(VK_NEXT);
            else if (cWord.Compare("Num_Insert", false))
                pcKey->SetChar(VK_INSERT);
            else if (cWord.Compare("Num_Delete", false))
                pcKey->SetChar(VK_DELETE);
            else if (cWord.Compare("Num_.", false))
                pcKey->SetChar(VK_DECIMAL);
            else
            {
                if (cWord.CompareWild("Btn*", false))
                {
                    byKey = (unsigned char)atoi(cWord.Str() + 3);
                    if (byKey > 0 && byKey <= 32)
                    {
                        pcKey->m_uMask = pcKey->m_uMask | (1 << (byKey - 1));
                        continue;
                    }
                }
                if (cWord.CompareWild("Hat*", false))
                {
                    int iHat = cWord.Str()[3] - '0';
                    if (cWord.Str()[5] == 'R')
                    {
                        pcKey->SetHat(iHat, 4);
                        continue;
                    }
                    if (cWord.Str()[5] == 'L')
                    {
                        pcKey->SetHat(iHat, 0x40);
                        continue;
                    }
                    if (cWord.Str()[5] == 'U')
                    {
                        pcKey->SetHat(iHat, 1);
                        continue;
                    }
                    if (cWord.Str()[5] == 'D')
                    {
                        pcKey->SetHat(iHat, 0x10);
                        continue;
                    }
                }
                g_cLog.Printf("WARNING: Unknown KeyText [%s]", pcText->Str());
                return false;
            }
        }
    }
    cWord.Empty();
    DescribeHeldKeys(&cWord, pcKey);
    g_cLog.Printf("TextToKey: Output[%s] [%x]", cWord.Str(), pcKey->GetChar());
    return true;
}

#line 1264
// FUNCTION: AOA_2_8_0 0x4bdc70
// ?SetNotify@CKeyMgr@@QAEXKGPAVIKeyNotify@@@Z
void CKeyMgr::SetNotify(DWORD dwGroups, unsigned short usAction, IKeyNotify* pcNotify)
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
    m_cNotifyArray[uiAction].m_dwGroups = dwGroups;
}

// FUNCTION: AOA_2_8_0 0x4bdd40
// ?SetActionName@CKeyMgr@@QAEXKPBD@Z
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

// FUNCTION: AOA_2_8_0 0x4bdda0
// ?IsTypingChar@CKeyMgr@@QAE_NXZ
bool CKeyMgr::IsTypingChar()
{
    if ((m_byLastChar >= 'A' && m_byLastChar <= 'Z') ||
        (m_byLastChar >= '0' && m_byLastChar <= '9') ||
        m_byLastChar == '\r' || m_byLastChar == ' ')
        return true;
    return false;
}

// FUNCTION: AOA_2_8_0 0x4bddd0
// ?FindById@CKeyMgr@@QAEPAVCKeyInfo@@H@Z
CKeyInfo* CKeyMgr::FindById(int iId)
{
    return m_pcKeys->FindKeyById(iId);
}

// FUNCTION: AOA_2_8_0 0x4bde30
// ?Find@CKeyMgr@@QAEPAVCKeyInfo@@ABV2@H@Z
CKeyInfo* CKeyMgr::Find(const CKeyInfo& rcKey, int iFlags)
{
    for (CKeyNode* pcNode = m_pcKeys->m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem->Compare(rcKey, (unsigned char)iFlags))
            return pcNode->m_pcItem;
    }
    return 0;
}

#define KEYMAP_MAGIC        0x58f1d001
#define KEYMAP_VERSION      0x58f20002
#define KEYMAP_VERSION1     0x58f20001
#define KEYLIST_MAGIC       0x58c1d001
#define KEYINFO_CHUNK       0x51c50001

// FUNCTION: AOA_2_8_0 0x4bde70
// ?Write@CKeyMgr@@QAEXAAVCDataStream@@@Z
void CKeyMgr::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)KEYMAP_MAGIC);
    rcStream.Write((uint32)KEYMAP_VERSION);
    WriteConfigs(rcStream);
}

// FUNCTION: AOA_2_8_0 0x4be0d0
// ?Read@CKeyMgr@@QAE_NAAVCDataStream@@@Z
bool CKeyMgr::Read(CDataStream& rcStream)
{
    uint32 uMagic;
    rcStream.Read(uMagic);
    if (uMagic != KEYMAP_MAGIC)
    {
        g_cLog.Printf("INVALID keymap: Bad Header [%x]", uMagic);
        return false;
    }
    uint32 uVersion;
    rcStream.Read(uVersion);
    if (uVersion != KEYMAP_VERSION)
    {
        g_cLog.Printf("Invalid keymap version [%x] current [%x]", uVersion, KEYMAP_VERSION);
        return false;
    }
    ReadConfigs(rcStream);
    return true;
}

// The start of a version 1 key map.
struct SKeyMapHeader
{
    uint32 m_uMagic;
    uint32 m_uVersion;
    int    m_iKeys;
};

// FUNCTION: AOA_2_8_0 0x4be3d0
// ?ReadOld@CKeyMgr@@QAE_NAAVCDataStream@@I@Z
bool CKeyMgr::ReadOld(CDataStream& rcStream, unsigned int uConfig)
{
    SKeyMapHeader sHeader;
    rcStream.ReadData(&sHeader, sizeof(sHeader));
    if (sHeader.m_uMagic != KEYMAP_MAGIC)
    {
        g_cLog.Printf("INVALID keymap: Bad Header [%x]", sHeader.m_uMagic);
        return false;
    }
    if (sHeader.m_uVersion != KEYMAP_VERSION1)
    {
        g_cLog.Printf("WRONG keymap version [%x] expecting [%x]", sHeader.m_uVersion, KEYMAP_VERSION1);
        return false;
    }
    CStr cName(0x80);
    cName.Read(rcStream);
    ReleaseAllKeys();
    ClearKeys();
    m_pcKeys = FindConfig(uConfig);
    if (!m_pcKeys)
        m_pcKeys = MakeConfig(uConfig);
    m_pcKeys->Clear();
    CKeyInfo cKey(0);
    for (int i = 0; i < sHeader.m_iKeys; i++)
    {
        uint32 uChunk;
        rcStream.Read(uChunk);
        if (uChunk != KEYINFO_CHUNK)
        {
            g_cLog.Printf("INVALID keyinfo chunk [%x]", uChunk);
            return false;
        }
        cKey.Read(rcStream);
        AddKey(cKey);
    }
    return true;
}

CKeyList::CKeyList()
{
    m_pcLastFound = NULL;
    m_pcKeyMgr = NULL;
}

// FUNCTION: AOA_2_8_0 0x4be750
// ?SaveConfig@CKeyMgr@@UAEXPAVCKeyList@@I@Z
void CKeyMgr::SaveConfig(CKeyList* pcKeys, unsigned int uConfig)
{
    if (m_pcKeys != pcKeys)
    {
        pcKeys->Clear();
        for (CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
            pcKeys->AddKey(*pcNode->GetItem());
    }
}

// FUNCTION: AOA_2_8_0 0x4be910
// ??4CKeyInfo@@QAEAAV0@ABV0@@Z
CKeyInfo& CKeyInfo::operator=(const CKeyInfo& rcOther)
{
    m_sData = rcOther.m_sData;
    m_sData.iHeldTime = 0;
    m_uDownTime = 0;
    SetMask(rcOther.GetMask());
    m_cHats = rcOther.m_cHats;
    return *this;
}

// FUNCTION: AOA_2_8_0 0x4bea70
// ?ApplyConfig@CKeyMgr@@UAEXPAVCKeyList@@I@Z
void CKeyMgr::ApplyConfig(CKeyList* pcKeys, unsigned int uConfig)
{
    m_pcKeys = pcKeys;
    LoadKeys();
    for (CKeyNode* pcNode = m_cDefaultKeys.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    {
        CKeyInfo* pcKey = pcNode->GetItem();
        short sDevice = pcKey->m_sData.sDevice;
        if (!m_pcKeys->FindByDevice(sDevice))
        {
            g_cLog.Printf("KeyMgr: inserting newer key entry(%d:%s)",
                          (unsigned short)sDevice, pcKey->m_sData.acDesc);
            CPtrDNode<CKeyInfo>* pcNew = m_cAllKeys.Add(pcKey, false);
            AddToChar(pcNew->GetItem());
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4beb60
// ?InitConfig@CKeyMgr@@UAEXPAVCKeyList@@I@Z
void CKeyMgr::InitConfig(CKeyList* pcKeys, unsigned int uConfig)
{
    pcKeys->m_pcKeyMgr = this;
}

// FUNCTION: AOA_2_8_0 0x4beb70
// ?RestoreDefaults@CKeyMgr@@QAEXXZ
void CKeyMgr::RestoreDefaults()
{
    m_pcKeys = GetCurConfig();
    if (!m_pcKeys)
        m_pcKeys = MakeConfig(0);
    m_pcKeys->Clear();
    m_pcKeys->CopyFrom(m_cDefaultKeys);
    ReloadKeys();
}

// FUNCTION: AOA_2_8_0 0x4bedb0
// ?UseDefaults@CKeyMgr@@QAEX_N@Z
void CKeyMgr::UseDefaults(bool bDefaults)
{
    if (bDefaults)
    {
        m_pcKeys = &m_cDefaultKeys;
        ReloadKeys();
    }
    else
        m_pcKeys = GetCurConfig();
}

// FUNCTION: AOA_2_8_0 0x4bef40
// ?BindKey@CKeyMgr@@QAE_NFH@Z
bool CKeyMgr::BindKey(short sDevice, int iKeyId)
{
    CKeyInfo* pcDefault = FindDefaultKey(sDevice);
    if (!pcDefault)
        return false;
    BindKey(iKeyId, pcDefault);
    return true;
}

// FUNCTION: AOA_2_8_0 0x4bef90
// ?SetHelpBox@CKeyMgr@@QAEXPAVCWinTextBox@@@Z
void CKeyMgr::SetHelpBox(CWinTextBox* pcBox)
{
    m_pcHelpBox = pcBox;
    ShowHeldKeys();
}

// FUNCTION: AOA_2_8_0 0x4befb0
// ?ShowHeldKeys@CKeyMgr@@QAEXXZ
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

// FUNCTION: AOA_2_8_0 0x4bf0a0
// ?ShowGroup@CKeyMgr@@QAEXH@Z
void CKeyMgr::ShowGroup(int iGroup)
{
    NotifyViews(3, iGroup);
    for (CPtrDNode<CKeyInfo>* pcNode = m_cAllKeys.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    {
        CKeyInfo* pcKey = pcNode->GetItem();
        if (m_cNotifyArray.m_pacList[pcKey->GetAction()].m_dwGroups & iGroup)
            NotifyViews(0, (int)pcKey);
    }
}

// FUNCTION: AOA_2_8_0 0x4bf300
// ?FindKeyById@CKeyList@@QAEPAVCKeyInfo@@H@Z
CKeyInfo* CKeyList::FindKeyById(int iId)
{
    CKeyNode* pcNode = FindNodeById(iId);
    return pcNode ? pcNode->GetItem() : NULL;
}

#line 1867
// FUNCTION: AOA_2_8_0 0x4bf360
// ?UpdateView@CKeyMgr@@UAEXPAV?$CLinkedView@VCKeyMgr@@@@HH@Z
void CKeyMgr::UpdateView(CLinkedView<CKeyMgr>* pcGenView, int iWhat, int iArg)
{
#line 2046
    AOA_ASSERT(pcGenView);
    CKeyView* pcView = (CKeyView*)pcGenView;
    if (iWhat == 3)
    {
        pcView->OnGroup(iArg);
        return;
    }
    CKeyInfo* pcKey = (CKeyInfo*)iArg;
    switch (pcKey->GetAction())
    {
    // the views do not show these
    case 0x0d: case 0x16: case 0x51: case 0x5a: case 0x62: case 0x99: case 0x9b:
    case 0xa0: case 0xa8: case 0xa9: case 0xaa: case 0xab: case 0xac: case 0xb1:
        return;
    }
    switch (iWhat)
    {
    case 0:
        pcView->OnKeyAdded(pcKey, m_cNotifyArray[pcKey->GetAction()].m_dwGroups);
        break;
    case 1:
        pcView->OnKeyChanged(pcKey, m_cNotifyArray[pcKey->GetAction()].m_dwGroups);
        break;
    case 2:
        pcView->OnKeyRemoved(pcKey);
        break;
    default:
        pcView->OnUpdate(iWhat);
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x4bf4e0
// ?IsDown@CKeyMgr@@QAE_NH@Z
bool CKeyMgr::IsDown(int iKey)
{
    for (CPtrDNode<CKeyInfo>* pcNode = m_cHeld.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
    {
        if (pcNode->GetItem()->GetAction() == iKey)
            return true;
    }
    return false;
}

#line 2089
// FUNCTION: AOA_2_8_0 0x4bf510
// ?AddKey@CKeyList@@QAEPAVCKeyInfo@@ABV2@@Z
CKeyInfo* CKeyList::AddKey(const CKeyInfo& rcKey)
{
    if (FindMatch(rcKey, 0xf))
        return NULL;
    CKeyNode* pcNode = AddNode();
#line 2131
    AOA_ASSERT(pcNode);
    CKeyInfo* pcKey = pcNode->GetItem();
    *pcKey = rcKey;
    return pcKey;
}

#line 2137
// FUNCTION: AOA_2_8_0 0x4bf600
// ?AddCharKey@CKeyList@@QAEPAVCKeyInfo@@FPBDDE@Z
CKeyInfo* CKeyList::AddCharKey(short sAction, const char* pcDesc, char cKey, unsigned char byMods)
{
    CKeyNode* pcNode = FindBinding(cKey, byMods, sAction);
    if (pcNode)
    {
        g_cLog.Printf("Key is already mapped [%s]", pcNode->GetItem()->m_sData.acDesc);
        return NULL;
    }
    pcNode = AddNode();
#line 2150
    AOA_ASSERT(pcNode);
    CKeyInfo* pcKey = pcNode->GetItem();
    pcKey->m_sData.sDevice = sAction;
    pcKey->m_sData.cKey = cKey;
    pcKey->SetDescription(CStr(pcDesc));
    pcKey->m_sData.byMods = byMods;
    return pcKey;
}

#line 2159
// FUNCTION: AOA_2_8_0 0x4bf790
// ?AddButtonKey@CKeyList@@QAEPAVCKeyInfo@@FPBDIEE@Z
CKeyInfo* CKeyList::AddButtonKey(short sAction, const char* pcDesc, unsigned int uMask,
                                 unsigned char byMods, unsigned char byFlags)
{
    CKeyNode* pcNode = FindBinding(0, byMods, sAction);
    if (pcNode)
    {
        g_cLog.Printf("Key is already mapped [%s]", pcNode->GetItem()->m_sData.acDesc);
        return NULL;
    }
    pcNode = AddNode();
#line 2174
    AOA_ASSERT(pcNode);
    CKeyInfo* pcKey = pcNode->GetItem();
    pcKey->m_sData.sDevice = sAction;
    pcKey->m_sData.cKey = 0;
    pcKey->SetDescription(CStr(pcDesc));
    pcKey->m_sData.byMods = byMods;
    pcKey->m_uMask = uMask;
    pcKey->SetRepeats((byFlags & 2) != 0);
    return pcKey;
}

#line 2185
// FUNCTION: AOA_2_8_0 0x4bf930
// ?AddHatKey@CKeyList@@QAEPAVCKeyInfo@@FPBDHEEE@Z
CKeyInfo* CKeyList::AddHatKey(short sAction, const char* pcDesc, int iHat, unsigned char byDirs,
                              unsigned char byMods, unsigned char byFlags)
{
    CKeyNode* pcNode = FindBinding(0, byMods, sAction);
    if (pcNode)
    {
        g_cLog.Printf("Key is already mapped [%s]", pcNode->GetItem()->m_sData.acDesc);
        return NULL;
    }
    pcNode = AddNode();
#line 2201
    AOA_ASSERT(pcNode);
    CKeyInfo* pcKey = pcNode->GetItem();
    pcKey->m_sData.sDevice = sAction;
    pcKey->m_sData.cKey = 0;
    pcKey->SetDescription(CStr(pcDesc));
    pcKey->m_sData.byMods = byMods;
    pcKey->SetHat(iHat, byDirs);
    pcKey->SetRepeats((byFlags & 2) != 0);
    return pcKey;
}

// node of the first key that Compare()s equal to rcKey under iFlags, trying
// the last one found first; remembers the match. Placeholder name.
// FUNCTION: AOA_2_8_0 0x4bfae0
// ?FindMatch@CKeyList@@QAEPAV?$CLinkIDNode@VCKeyInfo@@E@@ABVCKeyInfo@@H@Z
CKeyNode* CKeyList::FindMatch(const CKeyInfo& rcKey, int iFlags)
{
    if (m_pcLastFound && m_pcLastFound->GetItem()->Compare(rcKey, (unsigned char)iFlags))
        return m_pcLastFound;
    for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->GetItem()->Compare(rcKey, (unsigned char)iFlags))
        {
            m_pcLastFound = pcNode;
            return pcNode;
        }
    }
    return 0;
}

// FUNCTION: AOA_2_8_0 0x4bfb40
// ?FindNodeById@CKeyList@@QAEPAV?$CLinkIDNode@VCKeyInfo@@E@@H@Z
CKeyNode* CKeyList::FindNodeById(int iId)
{
    if (m_pcLastFound && m_pcLastFound->GetItem()->IsId(iId))
        return m_pcLastFound;
    for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->GetItem()->IsId(iId))
        {
            m_pcLastFound = pcNode;
            return pcNode;
        }
    }
    return 0;
}

// The original always calls this one.
#pragma auto_inline(off)
// FUNCTION: AOA_2_8_0 0x4bfba0
// ?CopyTo@CKeyList@@QAEXPAV?$CPtrDataList@VCKeyInfo@@@@@Z
void CKeyList::CopyTo(CPtrDataList<CKeyInfo>* pcList)
{
    pcList->RemoveAll();
    for (CKeyNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcList->Add(pcNode->m_pcItem, false);
}

#pragma auto_inline(on)
#line 2257
// FUNCTION: AOA_2_8_0 0x4bfc70
// ?Read@CKeyList@@QAEXAAVCDataStream@@@Z
void CKeyList::Read(CDataStream& rcStream)
{
#line 2421
    AOA_ASSERT(m_pcKeyMgr);
    uint32 uMagic;
    rcStream.Read(uMagic);
    if (uMagic != KEYLIST_MAGIC)
    {
        g_cLog.Printf("ERROR [KeyMap]: Invalid Data Chunk.");
        return;
    }
    Clear();
    uint32 uCount;
    rcStream.Read(uCount);
    CKeyMgr* pcKeyMgr = m_pcKeyMgr;
    unsigned int i;
    for (i = 0; i < uCount; i++)
    {
        CKeyNode* pcNode = AddNode();
        CKeyInfo* pcKey = pcNode->GetItem();
        pcKey->Read(rcStream);
        if (!pcKeyMgr->IsActionUsed(pcKey->GetAction()))
        {
            g_cLog.Printf("Removing Obsolete action [%d] [%s]", pcKey->GetAction(), pcKey->m_sData.acDesc);
            RemoveKey(pcNode);
        }
        else
        {
            CKeyInfo* pcDefault = pcKeyMgr->m_cDefaultKeys.FindKey(*pcKey, 0xf);
            if (pcDefault)
                pcKey->SetDescription(CStr(pcDefault->m_sData.acDesc));
        }
    }
    unsigned int uActions = pcKeyMgr->m_cNotifyArray.GetCount();
    for (i = 0; i < uActions; i++)
    {
        if (pcKeyMgr->IsActionUsed(i) && !FindByDevice((short)i))
        {
            CKeyInfo* pcDefault = pcKeyMgr->FindDefaultKey((short)i);
            if (pcDefault)
            {
                g_cLog.Printf("Adding previously unmapped action [%d] [%s]", pcDefault->GetAction(),
                              pcDefault->m_sData.acDesc);
                AddKey(*pcDefault);
            }
        }
    }
}

// Compiled from the headers (inlines, template members and deleting destructors).
// TEMPLATE: AOA_2_8_0 0x4929c0
// ?Add@?$CVarArray@USKeyNotify@@@@QAEIIPBUSKeyNotify@@@Z
// TEMPLATE: AOA_2_8_0 0x4c0bd0
// ?Add@?$CVarArray@VCActionName@@@@QAEIIPBVCActionName@@@Z
// FUNCTION: AOA_2_8_0 0x4c0db0
// ??0CActionName@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4c0010
// ?AddNode@?$CLinkIDList@VCKeyInfo@@E@@QAEPAV?$CLinkIDNode@VCKeyInfo@@E@@XZ
// TEMPLATE: AOA_2_8_0 0x4c0170
// ??1?$CMultiConfig@VCKeyList@@I@@UAE@XZ
// VTABLE: AOA_2_8_0 0x59de18
// class CMultiConfig<CKeyList, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x4c0720
// ??_G?$CMultiConfig@VCKeyList@@I@@UAEPAXI@Z
// TEMPLATE: AOA_2_8_0 0x4c0220
// ??1?$CClassLinker@VCKeyMgr@@@@UAE@XZ
// VTABLE: AOA_2_8_0 0x59ddfc
// class CClassLinker<CKeyMgr>
// SYNTHETIC: AOA_2_8_0 0x4c0740
// ??_G?$CClassLinker@VCKeyMgr@@@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4b9f70
// ??_GCKeyMgr@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4bd060
// ??YCStr@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x4bd100
// ??YCStr@@QAEAAV0@PBD@Z
// TEMPLATE: AOA_2_8_0 0x4c0400
// ?Set@?$CVarArray@USKeyNotify@@@@QAEXIPBUSKeyNotify@@@Z
// TEMPLATE: AOA_2_8_0 0x4c0b90
// ?Fill@?$CVarArray@USKeyNotify@@@@QAEXE@Z
// TEMPLATE: AOA_2_8_0 0x4c08a0
// ?Set@?$CVarArray@E@@QAEXIPBE@Z
// TEMPLATE: AOA_2_8_0 0x4c09c0
// ??0?$CLinkIDNode@VCKeyInfo@@E@@QAE@PAV?$CLinkIDList@VCKeyInfo@@E@@@Z
// SYNTHETIC: AOA_2_8_0 0x4c05f0
// ??_G?$CLinkIDNode@VCKeyInfo@@E@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59de28
// class CLinkIDNode<CKeyInfo, unsigned char>
// TEMPLATE: AOA_2_8_0 0x4c0440
// ?Add@?$CPtrDataList@VCKeyInfo@@@@QAEPAV?$CPtrDNode@VCKeyInfo@@@@PAVCKeyInfo@@_N@Z
// TEMPLATE: AOA_2_8_0 0x4c0ae0
// ?RemoveAll@?$CPtrDataList@V?$CLinkedView@VCKeyMgr@@@@@@QAEXXZ
// TEMPLATE: AOA_2_8_0 0x4c05e0
// ?SetNodeID@?$CPtrDNode@VCKeyInfo@@@@UAEXABE@Z
// SYNTHETIC: AOA_2_8_0 0x4c0760
// ??_G?$CPtrDNode@VCKeyInfo@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59de30
// class CPtrDNode<CKeyInfo>
// SYNTHETIC: AOA_2_8_0 0x4c0e00
// ??_ECKeyMgr@@WBI@AEPAXI@Z
