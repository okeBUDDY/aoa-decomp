// Hidden top-level frame window created by InitInstance (vtable 0x593b28).
// The class and file names are placeholders.
#ifndef AOAMAINWND_H
#define AOAMAINWND_H

class CAoAMainWnd : public CWnd
{
    DECLARE_DYNAMIC(CAoAMainWnd)
public:
    CAoAMainWnd();     // adds no data members (sizeof == sizeof(CWnd) == 0x40)
    virtual ~CAoAMainWnd();

    virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

protected:
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);

    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnSetFocus(CWnd* pOldWnd);
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg void OnMove(int x, int y);
    DECLARE_MESSAGE_MAP()
};

// Game window procedure shared with the dialogs (0x448030); -1 = not handled.
LRESULT CALLBACK AoAWndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

#endif
