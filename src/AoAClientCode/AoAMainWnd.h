// Hidden top-level frame window created by InitInstance (vtable 0x593B28).
#ifndef AOAMAINWND_H
#define AOAMAINWND_H

// VTABLE: AOA_2_8_0 0x593B28
class CMainFrame : public CWnd {
  DECLARE_DYNAMIC(CMainFrame)
 public:
  CMainFrame();  // adds no data members (sizeof == sizeof(CWnd) == 0x40)
  virtual ~CMainFrame();

  virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

 protected:
  virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);

  afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
  afx_msg void OnSetFocus(CWnd* pOldWnd);
  afx_msg void OnSize(UINT nType, int cx, int cy);
  afx_msg void OnMove(int x, int y);
  DECLARE_MESSAGE_MAP()
};

// Game window procedure shared with the dialogs (0x448030); -1 = not handled.
// what AoAWndProc returns for a message that Windows is to handle
#define WNDPROC_NOT_HANDLED -1
LRESULT CALLBACK AoAWndProc(HWND hWnd, UINT message, WPARAM wParam,
                            LPARAM lParam);

#endif
