// Application class. Names follow the AppWizard pattern for a project called
// AoAClient; the real ones are unknown.
#ifndef AOACLIENT_H
#define AOACLIENT_H

#ifdef __AFXWIN_H__
// VTABLE: AOA_2_8_0 0x5934a0
class CAoAClientApp : public CWinApp
{
public:
    CAoAClientApp();

    virtual BOOL InitInstance();
    virtual int Run();

    HICON m_hIcon;      // +0xc4 AOA_ICON

    DECLARE_MESSAGE_MAP()
};

extern CAoAClientApp theApp;
#endif

// Client version, shown in the log and the window title.
extern int g_iVersionMajor;     // 0x5d16dc (2)
extern int g_iVersionMinor;     // 0x5d16e0 (8)
extern int g_iVersionBuild;     // 0x5e3b40

extern HINSTANCE g_hInstance;   // 0x5e34d8
extern HWND      g_hMain;    // 0x5e34d4
extern bool      g_bQuit;       // 0x5e3515
extern bool      g_bAutoLogin;  // 0x5e3516

#endif
