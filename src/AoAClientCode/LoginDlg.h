// Login dialog (IDD 0x7f, ctor 0x403900, vtable 0x592ba8, sizeof 0xdc).
// Class and file names are placeholders.
#ifndef LOGINDLG_H
#define LOGINDLG_H

#include "MyDialog.hpp"

#define IDD_LOGIN 0x7f
#define IDC_LOGIN_SKIN 0x504      // ActiveSkin form control

// Gives a dialog's controls the Arial font and scales them to match (ctor 0x4c99b0, dtor 0x407750).
class CLoginUI
{
public:
    CLoginUI();
    ~CLoginUI();
    void Create(int iWidth, CWnd* pcParent);    // 0x407760
    void CreateFont(CWnd* pcParent);        // expanded in Create (placeholder name)

    HGDIOBJ m_hFont;                // +0x0 (deleted by the owner's OnClose)
    float   m_fScaleX;              // +0x4
};

// Message handler shared with the account dialogs (AoA_Input_Proc.cpp?).
// Returns -1 for messages it does not handle, 2 to close the dialog.
LRESULT CALLBACK LoginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// CLoginUI is a second (non-polymorphic) base at +0xd4.
// VTABLE: AOA_2_8_0 0x592ba8
class CLoginDlg : public CMyDialog, public CLoginUI
{
public:
    CLoginDlg(UINT nIDTemplate, CWnd* pParentWnd);
    // Destructor is compiler-generated (no vtable store at its start).

    virtual BOOL OnInitDialog();
    virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual void DoDataExchange(CDataExchange* pDX);

    afx_msg void OnClose();         // 0x403d00
    afx_msg void OnClickSkin(LPDISPATCH SkinObject);

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

extern CLoginDlg* g_pLoginDlg;  // 0x5e2e14

#endif
