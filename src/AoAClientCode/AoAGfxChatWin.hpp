// The in-game chat window (original:
// D:\dv\aoa\src\AoAClientCode\AoAGfxChatWin.cpp, 0x422490-0x42642f, vtable
// 0x594678). The table's and the edit window's names and psRet, pcWin and
// psItem are the original's, the other names are placeholders.
#ifndef AOAGFXCHATWIN_HPP
#define AOAGFXCHATWIN_HPP

#include "../GfxCode/GfxWinBase.hpp"
#include "../AoAIncludeCode/TargetFilter.hpp"
#include "../UtilCode/LogFile.hpp"
#include "GroupCommWin.hpp"

struct SChatMsg;

// Told about every line of chat, sent or received.
class IChatLineNotify
{
public:
    virtual void OnChatLine(SChatLine* psLine, const char* pcText) = 0;
};

class CGfxChatWin : public CGfxWinBase, public IGfxBtnDrawNotify, public IGfxTxtNotify,
                    public IGroupCommNotify, public IGfxTableNotify     // 0xb08 bytes
{
public:
    CGfxChatWin();                                              // 0x422570
    virtual ~CGfxChatWin();                                     // 0x422c20
    virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);                  // slot 3 0x425540
    virtual bool Unknown4();                                    // slot 4 0x4244e0 draws the frame
    virtual bool ClearDirty() { m_bDirty = false; return true; }  // slot 5 0x4221a0 (folded)
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x425260
    virtual void Focus();                                       // slot 24 0x425910
    virtual void Unfocus(bool bChildOnly);                      // slot 25 0x425930
    virtual void ToggleFocus();                                 // slot 27 0x422ed0
    virtual void Unknown28();                                   // slot 28 0x425bd0
    virtual void Unknown29();                                   // slot 29 0x425c00
    virtual void Unknown30();                                   // slot 30 0x425c30
    virtual void Unknown31();                                   // slot 31 0x425c60
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x424890
    virtual void Unknown33(unsigned long dwArg);                // slot 33 0x424f20
    virtual void AddChar(char c);                               // slot 34 0x425520 types into the edit window
    virtual void Printf(const char* pcFormat, ...);             // slot 35 0x425830

    // IGfxBtnDrawNotify: the parts of the scroll bar
    virtual void OnDrawState0(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient);    // 0x425dc0
    virtual void OnDrawState2(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient);    // 0x425ed0
    virtual void OnDrawState1(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient);    // 0x426080
    // IGfxTxtNotify
    virtual void OnLine(unsigned long dwTag, CStr* pcText);     // 0x424040
    // IGroupCommNotify
    virtual void OnSend(CTargetFilter* pcTarget, CStr* pcText); // 0x423cc0
    virtual void OnFocus(CPrivateChatWin* pcWin, bool bFocused);        // 0x423ef0
    // IGfxTableNotify
    virtual void OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse);     // 0x424220

    void AddListener(IChatLineNotify* pcListener);              // 0x422da0
    // the private chat window for pcTarget or called pcName, or a new one
    CPrivateChatWin* OpenPrivate(const char* pcName, bool bShowList, CTargetFilter* pcTarget);  // 0x422f10
    // the shown (or hidden) chat window that fits pcTarget best
    CPrivateChatWin* FindBest(CTargetFilter* pcTarget, bool bVisible);  // 0x423240
    void SendText(SChatMsg* psMsg, const char* pcText);         // 0x423390
    void Receive(DWORD dwFrom, SChatMsg* psMsg, const char* pcText);    // 0x423620
    // fills in the names and the colour of a line
    void FillLine(SChatLine* psRet, SChatMsg* psMsg, const char* pcText, bool bSent);   // 0x423820
    void AddLine(SChatLine* psLine, const char* pcText);        // 0x423f30
    void ToggleLast();                                          // 0x425950
    void ReplyToLast();                                         // 0x4259d0
    void SetScrollLock(bool bOn);                               // 0x425c90 keeps the window focused after a line
    void ToggleScrollLock();                                    // 0x425d20
    void SetUnkad8(bool b);                                     // 0x426420

    CPrivateChatWin* FindSame(CTargetFilter* pcTarget)
    {
        for (unsigned int i = 0; i < m_cPrivates.GetCount(); i++)
            if (m_cPrivates[i]->m_cTarget.IsSame(pcTarget, 0xff))
                return m_cPrivates[i];
        return NULL;
    }
    void KeepFocus(bool bKeep)
    {
        m_bKeepFocus = bKeep;
        if (m_bFocused && !bKeep)
            Unfocus(true);
        if (!m_bFocused && bKeep)
            Focus();
    }

    CVarArray<CGfxTxtWin*>  m_cEdits;       // +0x13c one, "Commands"
    CVarArray<CDxSurface*>  m_cImages;      // +0x150 the two pictures
    CGfxWinTable            m_cTable;       // +0x164 "Incoming Message Table"
    CVarArray<CPrivateChatWin*> m_cPrivates;    // +0x97c
    CStr                    m_cLastWin;     // +0x990 the private window that had the focus last
    CStr                    m_cLastSender;  // +0x99c who wrote last
    CVarArray<IChatLineNotify*> m_cListeners;   // +0x9a8
    CLogFile                m_cLog;         // +0x9bc
    int                     m_iLines;       // +0x9e0
    DWORD                   m_dwUnk9e4;     // +0x9e4
    int                     m_iUnk9e8;      // +0x9e8
    int                     m_iFixedWidth;  // +0x9ec of the columns before the message
    bool                    m_bUnk9f0;      // +0x9f0
    bool                    m_bUnk9f1;      // +0x9f1
    bool                    m_bUnk9f2;      // +0x9f2
    bool                    m_bScrollLock;  // +0x9f3
    // parts of the picture
    SRect                   m_rcTopLeft;    // +0x9f4
    SRect                   m_rcTopRight;   // +0xa04
    SRect                   m_rcBottomLeft; // +0xa14
    SRect                   m_rcBottomRight;    // +0xa24
    SGfxPackedColor         m_sGroundColor; // +0xa34
    // and of the window
    SRect                   m_rcGround;     // +0xa3c
    SRect                   m_rcTop;        // +0xa4c
    SRect                   m_rcBottom;     // +0xa5c
    SRect                   m_rcUnka6c;     // +0xa6c
    SRect                   m_rcSlider;     // +0xa7c
    SRect                   m_rcTable;      // +0xa8c
    SRect                   m_rcEdit;       // +0xa9c
    BYTE                    m_abUnkaac[0x2c];
    bool                    m_bUnkad8;      // +0xad8
    bool                    m_bKeepFocus;   // +0xad9
    // the window opens and closes in steps
    int                     m_iFirstStep;   // +0xadc
    int                     m_iLastStep;    // +0xae0
    DWORD                   m_dwStepTime;   // +0xae4 ms
    // the scroll bar's colours
    SGfxPackedColor         m_sBarColor;    // +0xae8
    SGfxPackedColor         m_sBarDark;     // +0xaf0
    SGfxPackedColor         m_sBarLight;    // +0xaf8
    SGfxPackedColor         m_sBarEdge;     // +0xb00
};

#endif
