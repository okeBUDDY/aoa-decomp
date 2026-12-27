// Application class. Names follow the AppWizard pattern for a project called
// AoAClient; the real ones are unknown.
#ifndef AOACLIENT_H
#define AOACLIENT_H

#ifdef __AFXWIN_H__
// VTABLE: AOA_2_8_0 0x5934A0
class CAoAClientApp : public CWinApp {
 public:
  CAoAClientApp();

  virtual BOOL InitInstance();
  virtual int Run();

  HICON m_hIcon;  // +0xC4 AOA_ICON

  DECLARE_MESSAGE_MAP()
};

extern CAoAClientApp theApp;
#endif

// Client version, shown in the log and the window title.
extern int g_iVersionMajor;  // 0x5D16DC (2)
extern int g_iVersionMinor;  // 0x5D16E0 (8)
extern int g_iVersionBuild;  // 0x5E3B40

extern HINSTANCE g_hInstance;  // 0x5E34D8
extern HWND g_hMain;           // 0x5E34D4
extern bool g_bQuit;           // 0x5E3515
extern bool g_bAutoLogin;      // 0x5E3516

#endif
