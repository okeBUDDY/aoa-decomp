// The login window's state. This is not an MFC class: the MFC dialog
// (CLoginDlg, LoginDlg.h) forwards its messages to LoginDlgProc, which works on
// the global g_cAOALoginDlg. The class name comes from the log string
// "CAOALoginDlg::SetLoginWnd get name failed".
#ifndef AOALOGINDLG_H
#define AOALOGINDLG_H

class CAOALoginDlg
{
public:
    void    SetLoginWnd(HWND hWnd);     // 0x445ad0 (WM_INITDIALOG)
    void    FillFields();               // 0x445d50
    LRESULT Login(int bNewAccount);     // 0x445e00

    HWND    m_hWnd;                     // +0x00
    HBITMAP m_hBitmap;                  // +0x04
    HDC     m_hDC;                      // +0x08
    DWORD   m_dwUnk0c;                  // +0x0c
};

extern CAOALoginDlg g_cAOALoginDlg;     // 0x5e2f80

// WSAAsyncGetHostByName result buffer for the server host name.
extern char   g_acHostEnt[MAXGETHOSTSTRUCT];    // 0x5e2f90
extern HANDLE g_hHostLookup;                    // 0x5e3398

#define WM_HOSTLOOKUP   0x800b          // async host lookup finished

BOOL CALLBACK AccountDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);   // 0x447c90

#endif
