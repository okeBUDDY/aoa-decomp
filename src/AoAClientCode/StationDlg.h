// Station (lobby) dialog (IDD 0x80, ctor 0x408780). Name is a placeholder.
#ifndef STATIONDLG_H
#define STATIONDLG_H

#include "MyDialog.hpp"
#include "LoginDlg.h"
#include <memory>
#include "ChatListener.h"

#define IDD_STATION 0x80

// Child windows the station dialog owns. Both are deleted through vtable
// slot 1 (their virtual destructor).

// Lobby chat window (IDD 0xab, StationChatDlg.cpp).
#define IDD_STATION_CHAT    0xab
// VTABLE: AOA_2_8_0 0x5935f8 IChatListener
// VTABLE: AOA_2_8_0 0x593618 CDialog
class CStationChatDlg : public CDialog, public IChatListener, public CLoginUI   // sizeof 0x6c
{
public:
    CStationChatDlg(CWnd* pcParent);                // 0x4081e0
    // Destructor is compiler-generated (0x408270).

    virtual void DoDataExchange(CDataExchange* pDX);    // 0x4010f0 (folded)
    virtual BOOL OnInitDialog();                    // 0x4082d0
    virtual void OnChatText();                      // 0x408350 (IChatListener)

    afx_msg void OnChangeChatEdit();                // 0x408460
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x408620
    afx_msg void OnClickSkin(LPDISPATCH SkinObject);                    // 0x408660

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

// A modeless dialog (template 0x84) the Squads skin button opens (StationChildB.h).
class CStationChildB;

#define IDD_STATION_SQUADS  0x84

// sizeof 0xec. CLoginUI is a second (non-polymorphic) base,
// which is what makes the dtor null-check the address of the +0xd4 subobject.
// VTABLE: AOA_2_8_0 0x593970
class CStationDlg : public CMyDialog, public CLoginUI
{
public:
    CStationDlg();
    // Destructor is compiler-generated (no vtable store at its start).

    virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
    virtual void DoDataExchange(CDataExchange* pDX);    // 0x4039e0 (folded with CLoginDlg's)
    virtual BOOL OnInitDialog();                    // 0x408c80
    virtual void OnSetFont(CFont* pFont);           // 0x40afe0

    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);   // 0x40a840
    afx_msg void OnClose();                         // 0x40af90
    afx_msg void OnTimer(UINT nIDEvent);            // 0x40b000
    afx_msg void OnClickSkin(LPDISPATCH SkinObject);

    // Click handlers for the skin buttons that sit over the classic controls.
    afx_msg void OnClickListMode0();                // 0x40a370
    afx_msg void OnClickListMode1();                // 0x40a540
    afx_msg void OnClickListMode3();                // 0x40a6c0
    afx_msg void OnClickAddHandle();                // 0x40ad90
    afx_msg void OnClickBugReport();                // 0x40adc0
    afx_msg void OnClickCommit();                   // 0x40ade0
    afx_msg void OnClickOuterchange();              // 0x40ae00
    afx_msg void OnClickPlay();                     // 0x40ae20
    afx_msg void OnClickQuit();                     // 0x40ae50
    afx_msg void OnClickChangePassword();           // 0x40ae70
    afx_msg void OnClickProfilePassword();          // 0x40ae90

    // Show or hide the controls of one lobby page.
    void ShowServersPage(int nCmdShow);             // 0x40a860
    void ShowOptionsPage(int nCmdShow);             // 0x40a9c0
    void ShowProfilePage(int nCmdShow);             // 0x40ac50

    std::auto_ptr<CStationChatDlg> m_pcChatDlg;     // +0xdc
    std::auto_ptr<CStationChildB> m_pcChildB;     // +0xe4

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

// Station dialog message handler (AoA_StationDlg.cpp).
LRESULT CALLBACK StationDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

extern CStationDlg* g_pStationDlg;  // 0x5e2e10

#include "AOAStationDlg.h"

#endif
