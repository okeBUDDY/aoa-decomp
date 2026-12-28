// The login window's state. This is not an MFC class: the MFC dialog
// (CLoginDlg, LoginDlg.h) forwards its messages to LoginDlgProc, which works on
// the global g_cAOALoginDlg. The class name comes from the log string
// "CAOALoginDlg::SetLoginWnd get name failed".
#ifndef AOALOGINDLG_H
#define AOALOGINDLG_H

#include "Str.hpp"

class CAOALoginDlg {
 public:
  CAOALoginDlg() {
    m_hWnd = NULL;
    m_hBitmap = NULL;
    m_hDC = NULL;
  }
  ~CAOALoginDlg() {
    if (m_hDC != NULL) {
      DeleteDC(m_hDC);
      m_hDC = NULL;
    }
    if (m_hBitmap != NULL) {
      DeleteObject(m_hBitmap);
      m_hBitmap = NULL;
    }
  }
  void SetLoginWnd(HWND hWnd);  // 0x445AD0 (WM_INITDIALOG)
  void FillFields();            // 0x445D50
  LRESULT LoginToStation(
      bool bOffline);  // 0x445E00 ("CAOALoginDlg::LoginToStation")

  HWND m_hWnd;        // +0x00
  HBITMAP m_hBitmap;  // +0x04
  HDC m_hDC;          // +0x08
  DWORD m_dwUnused;   // +0x0C
};

extern CAOALoginDlg g_cAOALoginDlg;  // 0x5E2F80

// WSAAsyncGetHostByName result buffer for the server host name.
extern char g_acGetHost[MAXGETHOSTSTRUCT];  // 0x5E2F90
extern HANDLE g_hHostLookup;                // 0x5E3398
// 0x5E3394 step of the resource update dialog (UPDATE_*)
extern int g_iUpdateState;
extern HWND g_hResDlg;  // 0x5E3504 the resource update dialog while it is open
// 0x5E3390 the update dialog is unpacking sounds
extern bool g_bUpdateTranslating;
extern bool g_bUpdateAborted;  // 0x5E2EAC set by the comm code when the
                               // download fails

// The dialog for a new account
#define IDD_ACCOUNT_INFO 0x67
#define IDC_ACCOUNT_CANCEL 0x443  // the relogin dialog has it too
#define IDC_NEW_ACCOUNT_EMAIL 0x475

#define EDIT_TEXT_MAX 250  // read from an edit field

// Steps of the resource update dialog.
#define UPDATE_DOWNLOAD 0
#define UPDATE_SOUND_LIST 1
#define UPDATE_SOUNDS 2
#define UPDATE_THUMBNAILS 3
#define UPDATE_DONE 4
extern char g_szHost[MAX_PATH];  // 0x5E339C server address typed in the dialog

// Results of the scene's login-name checks (0x455500), mirrored into
// g_cLoginInfo.
extern bool g_bNewLogin;    // 0x5E34D0
extern bool g_bNewVersion;  // 0x5E34D1

// Filled in by the account dialogs that LoginToStation opens.
struct SDlgAccount {
  CStr m_cFirstName;  // +0x00 NewHandleDlgProc keeps the new handle here
  CStr m_cLastName;   // +0x0C
  CStr m_cEmail;      // +0x18
  CStr m_cPassword;   // +0x24
};
extern SDlgAccount g_sDlgAccount;  // 0x5E34A0

#define WM_HOSTLOOKUP (WM_APP + 0xB)  // async host lookup finished

BOOL CALLBACK AccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                             LPARAM lParam);  // 0x447C90
BOOL CALLBACK LoginErrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam);  // 0x447900 (IDD_LOGIN_ERR)
BOOL CALLBACK ResourceUpdateDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                    LPARAM lParam);  // 0x447130 (IDD_UPDATE)
BOOL CALLBACK HandleDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                            LPARAM lParam);  // 0x447B00
BOOL CALLBACK ReloginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                             LPARAM lParam);  // 0x447B90
BOOL CALLBACK NewAccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam);  // 0x447D90

void BreakOutThumbnails();  // 0x447E30

#endif
