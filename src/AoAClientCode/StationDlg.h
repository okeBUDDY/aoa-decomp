// Station (lobby) dialog (IDD 0x80, ctor 0x408780). Name is a placeholder.
#ifndef STATIONDLG_H
#define STATIONDLG_H

#include "../WinUtilCode/MyDialog.hpp"
#include "LoginDlg.h"
#include "../UtilCode/AutoPtr.hpp"

#define IDD_STATION 0x80

// Child windows the station dialog owns. Names are placeholders; both are
// deleted through vtable slot 1 (their virtual destructor).
class CStationChildA : public CWnd     // sizeof 0x6c, ctor 0x4081e0
{
public:
    CStationChildA(CWnd* pcParent);
    virtual ~CStationChildA();
    DWORD m_adwUnrecovered[11];         // +0x40
};

class CStationChildB        // sizeof 0x8c, ctor 0x404c10
{
public:
    CStationChildB(CWnd* pcParent);
    virtual void Unknown0();
    virtual ~CStationChildB();
    DWORD m_adwUnrecovered[34];
};

// vtable 0x593970, sizeof 0xec. CLoginUI is a second (non-polymorphic) base,
// which is what makes the dtor null-check the address of the +0xd4 subobject.
class CStationDlg : public CMyDialog, public CLoginUI
{
public:
    CStationDlg();
    // Destructor is compiler-generated (no vtable store at its start).

    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();                    // 0x408c80
    virtual void OnSetFont(CFont* pFont);           // 0x40afe0

    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x40a840
    afx_msg void OnClose();                         // 0x40af90
    afx_msg void OnTimer(UINT nIDEvent);            // 0x40b000

    CAutoPtr<CStationChildA> m_pcChildA;     // +0xdc
    CAutoPtr<CStationChildB> m_pcChildB;     // +0xe4

    DECLARE_MESSAGE_MAP()
};

// Station dialog message handler (AoA_StationDlg.cpp).
LRESULT CALLBACK StationDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

extern CStationDlg* g_pStationDlg;  // 0x5e2e10

#include "AOAStationDlg.h"

#endif
