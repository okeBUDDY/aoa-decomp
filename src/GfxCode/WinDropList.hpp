// 2D drop-down list and edit box (original: D:\dv\aoa\src\GfxCode\WinDropList.cpp,
// 0x513010-0x5141e0; vtables 0x59ef04 and 0x59ef38). Placeholder names except
// where noted.
#ifndef WINDROPLIST_HPP
#define WINDROPLIST_HPP

#include "WinTable.hpp"

class CKeyMgr;

// Edit box listener.
// VTABLE: AOA_2_8_0 0x595784
class IWinTextNotify
{
public:
    virtual void OnEnter(int iId, CStr* pcText) {}
    virtual void OnMouse(SWinRef* pcRef, CGameWndMgr* pcMouse) {}
};

// One-line edit box.
// VTABLE: AOA_2_8_0 0x59ef38
class CWinTextBox : public CGfxWin
{
public:
    CWinTextBox();                                   // 0x513c20
    // implicit dtor (0x44a6e0)
    virtual bool OnKey(CKeyMgr* pcKeyMgr);           // slot 6 0x513e30
    virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse);  // slot 7 0x5140e0
    virtual void OnCursor(int iPos) {}               // slot 10
    virtual void OnText(CStr* pcText) {}             // slot 11
    virtual void OnEnter() {}                        // slot 12

    void AddListener(IWinTextNotify* pcTextNotify, IWinNotify* pcNotify);        // 0x513ce0
    bool OnChar(unsigned char ucChar);               // 0x513ed0 false if it was not used
    void SetText(const char* pcText);                // 0x514160
    void Clear();                                    // 0x5141a0
    void SetReadOnly(bool bOn) { m_bReadOnly = bOn; }

    CStr          m_cText;           // +0x10c
    unsigned int  m_uCursor;         // +0x118
    bool          m_bReadOnly;       // +0x11c
    CVarArray<IWinTextNotify*> m_cTextNotify;    // +0x120
};

// One entry of the drop-down list (0x24 bytes).
struct SWinDropItem
{
    SWinDropItem(unsigned int uRow) { m_uRow = uRow; }

    void Init(unsigned long dwData)
    {
        m_dwData = dwData;
        m_sUnk04.left = 0;
        m_sUnk04.top = 0;
        m_sUnk04.right = 0;
        m_sUnk04.bottom = 0;
        m_iUnk1c = 4;
        m_iUnk20 = 1;
    }

    unsigned long m_dwData;          // +0x00 owner's value
    SRect         m_sUnk04;          // +0x04
    unsigned long m_dwUnk14;         // +0x14
    unsigned int  m_uRow;            // +0x18 in the table (also the node ID)
    int           m_iUnk1c;          // +0x1c
    int           m_iUnk20;          // +0x20
};

// Drop-down list listener.
// VTABLE: AOA_2_8_0 0x59f200
class IWinDropNotify
{
public:
    virtual void OnSelect(int iId, SWinDropItem* pcItem) {}
};

// An edit box with a table below it that opens on a click.
// VTABLE: AOA_2_8_0 0x59eea4 IWinTextNotify
// VTABLE: AOA_2_8_0 0x59eeac IWinNotify
// VTABLE: AOA_2_8_0 0x59eef0 ITableNotify
// VTABLE: AOA_2_8_0 0x59ef04 CGfxWin
class CWinDropList : public CGfxWin, public ITableNotify, public IWinNotify, public IWinTextNotify
{
public:
    CWinDropList();                                  // 0x513010
    // implicit dtor (0x449fb0)
    virtual void Update();                           // slot 4 0x513430
    virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse);  // slot 7 0x513170
    virtual void SetColor(SWinColor* psColor);       // slot 10 0x513410

    // ITableNotify
    virtual void OnClick(int iId, int iRow, SWinTableCell* pcCell, CGameWndMgr* pcMouse);   // 0x513800
    // IWinNotify
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);   // 0x5137c0
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x5137e0
    // IWinTextNotify
    virtual void OnMouse(SWinRef* pcRef, CGameWndMgr* pcMouse);                         // 0x513840

    void SetParts(CWinTable* pcDropTable, CWinTextBox* pcEditBox);               // 0x5131c0
    void SetShowPicture(bool bOn);                        // 0x5132e0
    void SetTextMargins(int iLeft, int iTop, int iRight, int iBottom);           // 0x513300
    void Select(int iRow, SWinTableCell* pcCell);    // 0x513350
    void SetRowHeight(int iHeight);                  // 0x513440
    SWinDropItem* AddItem(unsigned long dwData, int iHeight, const char* pcText);         // 0x513480
    void SetItem(unsigned int uRow, unsigned long dwData, const char* pcText, SWinColor* psColor);    // 0x513520
    void SetText(const char* pcText);                // 0x5135e0
    void ShowDrop(bool bShow);                       // 0x513620
    void SetDropHeight(int iHeight);                 // 0x513670
    void AddListener(IWinDropNotify* pcDropNotify);  // 0x513690
    void Layout();                                   // 0x5138a0

    bool IsOpen() const { return m_pcDropTable ? m_pcDropTable->m_bVisible : false; }

    bool          m_bUnk118;         // +0x118
    bool          m_bShowPicture;         // +0x119 open below the edit box
    bool          m_bShowEdit;         // +0x11a
    bool          m_bShowBack;         // +0x11b
    SRect         m_sUnk11c;         // +0x11c
    int           m_iDropHeight;     // +0x12c
    CLinkIDList<SWinDropItem, unsigned int> m_cItems;     // +0x130
    CVarArray<IWinDropNotify*> m_cDropNotify;    // +0x140
    CWinTable*    m_pcDropTable;     // +0x154 (name from the assert)
    CWinTextBox*  m_pcEditBox;       // +0x158 (name from the assert)
    SRect         m_sTextMargins;    // +0x15c
};

#endif
