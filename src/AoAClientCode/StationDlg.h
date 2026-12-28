// Station (lobby) dialog (IDD 0x80, ctor 0x408780).
#ifndef STATIONDLG_H
#define STATIONDLG_H

#include <memory>
#include "ChatListener.h"
#include "LoginDlg.h"
#include "MyDialog.hpp"

#define IDD_STATION 0x80

// Child windows the station dialog owns. Both are deleted through vtable
// slot 1 (their virtual destructor).

// Lobby chat window (IDD 0xAB, StationChatDlg.cpp).
#define IDD_STATION_CHAT 0xAB
// VTABLE: AOA_2_8_0 0x5935F8 IChatListener
// VTABLE: AOA_2_8_0 0x593618 CDialog
class CStationChatDlg : public CDialog,
                        public IChatListener,
                        public CLoginUI  // sizeof 0x6C
{
 public:
  CStationChatDlg(CWnd* pcParent);  // 0x4081E0
#if AOA_VERSION >= AOA_2_9_2
  virtual ~CStationChatDlg();
#endif
  // Destructor is compiler-generated (0x408270).

  virtual void DoDataExchange(CDataExchange* pDX);  // 0x4010F0 (folded)
  virtual BOOL OnInitDialog();                      // 0x4082D0
  virtual void OnChatText();                        // 0x408350 (IChatListener)

  afx_msg void OnChangeChatEdit();                                  // 0x408460
  afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);  // 0x408620
  afx_msg void OnClickSkin(LPDISPATCH SkinObject);                  // 0x408660

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

// A modeless dialog (template 0x84) the Squads skin button opens (SquadsDlg.h).
class CAoA_Squad_mfc;

#define IDD_STATION_SQUADS 0x84

// sizeof 0xEC. CLoginUI is a second (non-polymorphic) base,
// which is what makes the dtor null-check the address of the +0xD4 subobject.
// VTABLE: AOA_2_8_0 0x593970
class CStationDlg : public CMyDialog, public CLoginUI {
 public:
  CStationDlg();
  // Destructor is compiler-generated (no vtable store at its start).

  virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam);
  virtual void DoDataExchange(
      CDataExchange* pDX);               // 0x4039E0 (folded with CLoginDlg's)
  virtual BOOL OnInitDialog();           // 0x408C80
  virtual void OnSetFont(CFont* pFont);  // 0x40AFE0

  afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);  // 0x40A840
  afx_msg void OnClose();                                           // 0x40AF90
  afx_msg void OnTimer(UINT nIDEvent);                              // 0x40B000
  afx_msg void OnClickSkin(LPDISPATCH SkinObject);

  // Click handlers for the skin buttons that sit over the classic controls.
  afx_msg void OnShowAll();               // 0x40A370
  afx_msg void OnShowOnlineSelected();    // 0x40A540
  afx_msg void OnShowOnlineStation();     // 0x40A6C0
  afx_msg void OnClickAddHandle();        // 0x40AD90
  afx_msg void OnClickBugReport();        // 0x40ADC0
  afx_msg void OnClickCommit();           // 0x40ADE0
  afx_msg void OnClickOuterchange();      // 0x40AE00
  afx_msg void OnClickPlay();             // 0x40AE20
  afx_msg void OnClickQuit();             // 0x40AE50
  afx_msg void OnClickResetHud();         // 0x40AE70
  afx_msg void OnClickProfilePassword();  // 0x40AE90

  // Show or hide the controls of one lobby page.
  void ShowServersPage(int nCmdShow);  // 0x40A860
  void ShowOptionsPage(int nCmdShow);  // 0x40A9C0
  void ShowProfilePage(int nCmdShow);  // 0x40AC50
#if AOA_VERSION >= AOA_2_9_2
  afx_msg void OnClickCharacter();
#endif

  std::auto_ptr<CStationChatDlg> m_pcChatDlg;   // +0xDC
  std::auto_ptr<CAoA_Squad_mfc> m_pcSquadsDlg;  // +0xE4
#if AOA_VERSION >= AOA_2_9_2
  std::auto_ptr<class CAoA_Character_mfc> m_pcCharacterDlg;  // +0xEC
#endif

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

// Station dialog message handler (AoA_StationDlg.cpp).
LRESULT CALLBACK StationDlgProc(HWND hWnd, UINT uMsg, WPARAM wParam,
                                LPARAM lParam);

extern CStationDlg* g_pStationDlg;  // 0x5E2E10

#include "AOAStationDlg.h"

#endif
