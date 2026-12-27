// Common dialog base (WinUtilCode\MyDialog.cpp, 0x566cf0-~0x5688a0,
// vtable 0x59f938, sizeof 0xd4). Names of members are placeholders.
#ifndef MYDIALOG_HPP
#define MYDIALOG_HPP

#include "Str.hpp"
#include "VarArray.hpp"
#include "PtrDList.hpp"
#include "LinkList.hpp"

class CMyDialog;

// Identifies the control an event comes from.
struct SCtrlEvent
{
    UINT  m_uDialogId;      // +0x00
    WORD  m_wCtrlId;        // +0x04
    DWORD m_dwData;         // +0x08 list item data, when there is an item
};

// Listener registered with a dialog; receives its control events.
class CMyCtrl
{
public:
    virtual void OnEditDone(SCtrlEvent* psEvent, CStr* pcText);                 // 0
    virtual void OnComboSelect(SCtrlEvent* psEvent, int iSel, CStr* pcText);    // 1
    virtual void OnButton(SCtrlEvent* psEvent, bool bChecked);                  // 2
    virtual void OnListBoxSelect(SCtrlEvent* psEvent, int iSel);                // 3
    virtual void OnListRClick(SCtrlEvent* psEvent, int iItem, int iSubItem);    // 4
    virtual void OnListDblClk(SCtrlEvent* psEvent, int iItem, int iSubItem);    // 5
    virtual void OnListFocus(SCtrlEvent* psEvent, int iItem);                   // 6
    virtual void OnDialogShown(UINT uDialogId, bool bShown);                      // 7
    virtual void OnListLabelEdit(SCtrlEvent* psEvent, int iItem, char* pcText); // 8
    virtual void OnListStateImage(SCtrlEvent* psEvent, int iItem, UINT uImage); // 9
    virtual void OnListBeginDrag(UINT uDialogId, NMHDR* pHdr);                  // 10
    virtual void OnDrawItem(SCtrlEvent* psEvent, LPDRAWITEMSTRUCT psDraw);    // 11
    virtual void OnTrackBar(SCtrlEvent* psEvent, UINT uCode, int iPos, int iMin, int iMax);   // 12
    virtual bool OnDialogInit(CMyDialog* pcDialog);                             // 13
    virtual void DialogClosed(UINT uDialogId);                                  // 14
};

// Polymorphic node type kept in m_cNodes.
class CMyDlgNode
{
public:
    virtual ~CMyDlgNode();
    void DeleteNode() { delete this; }
};

// Payload of m_cStrings. Only the CString is known; its inline dtor is
// emitted out of line at 0x5671e0 where the inline budget runs out.
struct SDlgString
{
    CString m_strText;
};

// The control being edited (see 0x5672a0). Placeholder name.
struct SEditInfo
{
    SEditInfo() { m_uId = 0; }

    WORD GetId() const { return (WORD)m_uId; }

    CString m_strText;      // +0x00
    DWORD   m_dwData;       // +0x04
    UINT    m_uId;          // +0x08
};

// VTABLE: AOA_2_8_0 0x59f938
class CMyDialog : public CDialog
{
public:
    CMyDialog(UINT nIDTemplate, CWnd* pParentWnd);
    CMyDialog(UINT nIDTemplate);
    virtual ~CMyDialog();

    // vtable slots after CDialog::PreInitDialog (53)
    virtual void Create(UINT nIDTemplate, CWnd* pParentWnd);   // 54
    virtual void SetDialogId(UINT uId);                         // 55
    virtual BOOL IsDialogMessage(MSG* pMsg);                    // 56
    virtual void OnResized(UINT nType, int cx, int cy) {}       // 57

    UINT GetDialogId() const { return m_uDialogId; }
    void OnEditCommand(UINT uId, UINT uCode);
    void OnEditKillFocus(UINT uId) { EndEdit((WORD)uId); }
    void OnEditFocus(UINT uId) { BeginEdit(uId, 0); }
    void BeginEdit(UINT uId, DWORD dwData);
    void CancelEdit();                      // expanded in OnCommand (placeholder name)
    void EndEdit(WORD wId);
    bool OnCtrlCommand(HWND hWnd, UINT uId, UINT uCode);
    void OnComboCommand(WORD wId, WORD wCode, HWND hWnd);

    virtual void DoDataExchange(CDataExchange* pDX);            // empty, folded into 0x4010f0
    virtual BOOL OnInitDialog();                                // 0x5680a0
    virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);  // 0x568100
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);       // 0x567900
    virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
    int  OnListNotify(NMHDR* pHdr);

    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnClose();                                     // 0x568090 hides the dialog
    afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);   // 0x568370

    int                  m_iId;           // +0x60 unique per dialog
    UINT                 m_uDialogId;     // +0x64
    CRect                m_rcWindow;      // +0x68 screen coordinates
    CLinkList<SDlgString> m_cStrings;      // +0x78
    bool                 m_b8c;           // +0x8c
    bool                 m_b8d;           // +0x8d
    int                  m_i90;           // +0x90
    CRect                m_rcClient;      // +0x94 in parent coordinates
    SEditInfo            m_sEdit;         // +0xa4
    CPtrDList<CMyDlgNode> m_cNodes;       // +0xb0
    CVarArray<CMyCtrl*>  m_cCtrls;        // +0xc0

    static int s_iNextId;                 // 0x5e11a0

    DECLARE_MESSAGE_MAP()
};

#endif
