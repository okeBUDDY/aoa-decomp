// The login window's state. This is not an MFC class: the MFC dialog
// (CLoginDlg, LoginDlg.h) forwards its messages to LoginDlgProc, which works on
// the global g_cAOALoginDlg. The class name comes from the log string
// "CAOALoginDlg::SetLoginWnd get name failed".
#ifndef AOALOGINDLG_H
#define AOALOGINDLG_H

#include "../UtilCode/Str.hpp"

class CAOALoginDlg
{
public:
    void    SetLoginWnd(HWND hWnd);     // 0x445ad0 (WM_INITDIALOG)
    void    FillFields();               // 0x445d50
    LRESULT LoginToStation(bool bOffline);  // 0x445e00 ("CAOALoginDlg::LoginToStation")

    HWND    m_hWnd;                     // +0x00
    HBITMAP m_hBitmap;                  // +0x04
    HDC     m_hDC;                      // +0x08
    DWORD   m_dwUnk0c;                  // +0x0c
};

extern CAOALoginDlg g_cAOALoginDlg;     // 0x5e2f80

// WSAAsyncGetHostByName result buffer for the server host name.
extern char   g_acHostEnt[MAXGETHOSTSTRUCT];    // 0x5e2f90
extern HANDLE g_hHostLookup;                    // 0x5e3398
extern int    g_iOfflineLogin;                  // 0x5e3394 1 while the offline login runs
extern char   g_acServerHost[0x1c];             // 0x5e339c server address typed in the dialog

// Results of the scene's login-name checks (0x455500), mirrored into g_cLoginInfo.
extern bool   g_bLoginCheck0;                   // 0x5e34d0
extern bool   g_bLoginCheck1;                   // 0x5e34d1

// Filled in by the account dialogs that LoginToStation opens.
extern CStr   g_cDlgFirstName;                  // 0x5e34a0
extern CStr   g_cDlgLastName;                   // 0x5e34ac
extern CStr   g_cDlgLogin;                      // 0x5e34b8
extern CStr   g_cDlgPassword;                   // 0x5e34c4

#define WM_HOSTLOOKUP   0x800b          // async host lookup finished

BOOL CALLBACK AccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x447c90
BOOL CALLBACK LoginErrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);  // 0x447900 (IDD_LOGIN_ERR)
BOOL CALLBACK OfflineDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x447130
BOOL CALLBACK HandleDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);    // 0x447b00
BOOL CALLBACK ReloginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x447b90
BOOL CALLBACK NewAccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam); // 0x447d90

#endif
