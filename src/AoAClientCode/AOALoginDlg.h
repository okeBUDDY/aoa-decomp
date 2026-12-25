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
    CAOALoginDlg()
    {
        m_hWnd = NULL;
        m_hBitmap = NULL;
        m_hDC = NULL;
    }
    ~CAOALoginDlg()
    {
        if (m_hDC != NULL)
        {
            DeleteDC(m_hDC);
            m_hDC = NULL;
        }
        if (m_hBitmap != NULL)
        {
            DeleteObject(m_hBitmap);
            m_hBitmap = NULL;
        }
    }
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
extern int    g_iUpdateState;                   // 0x5e3394 step of the resource update dialog (UPDATE_*)
extern HWND   g_hUpdateWnd;                     // 0x5e3504 the resource update dialog while it is open
extern bool   g_bTranslating;                   // 0x5e3390 the update dialog is unpacking sounds
extern bool   g_bUpdateAborted;                 // 0x5e2eac set by the comm code when the download fails (placeholder name)

// Steps of the resource update dialog.
#define UPDATE_DOWNLOAD     0
#define UPDATE_SOUND_LIST   1
#define UPDATE_SOUNDS       2
#define UPDATE_THUMBNAILS   3
#define UPDATE_DONE         4
extern char   g_acServerHost[0x1c];             // 0x5e339c server address typed in the dialog

// Results of the scene's login-name checks (0x455500), mirrored into g_cLoginInfo.
extern bool   g_bLoginCheck0;                   // 0x5e34d0
extern bool   g_bLoginCheck1;                   // 0x5e34d1

// Filled in by the account dialogs that LoginToStation opens.
struct SDlgAccount
{
    CStr m_cFirstName;                          // +0x00
    CStr m_cLastName;                           // +0x0c
    CStr m_cLogin;                              // +0x18
    CStr m_cPassword;                           // +0x24
};
extern SDlgAccount g_sDlgAccount;               // 0x5e34a0

#define WM_HOSTLOOKUP   0x800b          // async host lookup finished

BOOL CALLBACK AccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x447c90
BOOL CALLBACK LoginErrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);  // 0x447900 (IDD_LOGIN_ERR)
BOOL CALLBACK ResourceUpdateDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x447130 (IDD_UPDATE)
BOOL CALLBACK HandleDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);    // 0x447b00
BOOL CALLBACK ReloginDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x447b90
BOOL CALLBACK NewAccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam); // 0x447d90

void BreakOutThumbnails();              // 0x447e30

#endif
