// Login dialog (IDD 0x7f, ctor 0x403900, vtable 0x592ba8, sizeof 0xdc).
// Class and file names are placeholders.
#ifndef LOGINDLG_H
#define LOGINDLG_H

#include "../WinUtilCode/MyDialog.hpp"

#define IDD_LOGIN 0x7f

// Skinned UI the login dialog builds on itself (ctor 0x4c99b0, dtor 0x407750).
class CLoginUI
{
public:
    CLoginUI();
    ~CLoginUI();
    void Create(int iWidth, CWnd* pcParent);    // 0x407760

    DWORD m_adwUnrecovered[2];
};

// Message handler shared with the account dialogs (AoA_Input_Proc.cpp?).
// Returns -1 for messages it does not handle, 2 to close the dialog.
LRESULT CALLBACK LoginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

class CLoginDlg : public CMyDialog
{
public:
    CLoginDlg(UINT nIDTemplate, CWnd* pParentWnd);
    virtual ~CLoginDlg();

    virtual BOOL OnInitDialog();
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    CLoginUI m_cUI;                 // +0xd4

    afx_msg void OnClose();         // 0x403d00

    DECLARE_MESSAGE_MAP()
};

extern CLoginDlg* g_pLoginDlg;  // 0x5e2e14

#endif
