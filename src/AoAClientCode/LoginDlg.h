// Login dialog (IDD 0x7F, ctor 0x403900, vtable 0x592BA8, sizeof 0xDC).
#ifndef LOGINDLG_H
#define LOGINDLG_H

#include "MyDialog.hpp"

#define IDD_LOGIN 0x7F
#define IDC_LOGIN_SKIN 0x504  // ActiveSkin form control
// Buttons of the login window; the skin's objects for them have other names.
#define IDC_LOGIN 0x3F4           // "PlayOnlineButton"
#define IDC_PLAY_OFFLINE 0x3F6    // "PlayOfflineButton"
#define IDC_TUTORIAL_MODE 0x3F7   // "TutorialModeButton": offline too
#define IDC_SEND_PASSWORD 0x3F8   // "SendPasswordButton"
#define IDC_CREATE_ACCOUNT 0x43E  // "CreateAccountButton"

// Gives a dialog's controls the Arial font and scales them to match (ctor
// 0x4C99B0, dtor 0x407750).
class CLoginUI {
 public:
  CLoginUI();
  ~CLoginUI();
  void Create(int iWidth, CWnd* pcParent);  // 0x407760
  void CreateFont(CWnd* pcParent);          // expanded in Create

  HGDIOBJ m_hFont;  // +0x0 (deleted by the owner's OnClose)
  float m_fScaleX;  // +0x4
};

// Message handler shared with the account dialogs (AoA_Input_Proc.cpp?).
// Returns -1 for messages it does not handle, 2 to close the dialog.
// What LoginDlgProc returns to the dialog
#define LOGINPROC_GO_ON -1     // the dialog goes on, and MFC gets the message
#define LOGINPROC_CONNECTED 2  // closes it

LRESULT CALLBACK LoginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                              LPARAM lParam);

// CLoginUI is a second (non-polymorphic) base at +0xD4.
// VTABLE: AOA_2_8_0 0x592BA8
class CLoginDlg : public CMyDialog, public CLoginUI {
 public:
  CLoginDlg(UINT nIDTemplate, CWnd* pParentWnd);
  // Destructor is compiler-generated (no vtable store at its start).

  virtual BOOL OnInitDialog();
  virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
  virtual void DoDataExchange(CDataExchange* pDX);

  afx_msg void OnClose();  // 0x403D00
  afx_msg void OnClickSkin(LPDISPATCH SkinObject);

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

extern CLoginDlg* g_pLoginDlg;  // 0x5E2E14

#endif
