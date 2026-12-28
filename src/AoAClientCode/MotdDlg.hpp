// The "Messages" window: the saved messages of the day, from
// <name>\<name>.motd (MotdDlg.cpp).
#ifndef MOTDDLG_HPP
#define MOTDDLG_HPP

#include "OCHdlr.hpp"

#define MOTD_TEXT_LEN 0x400
#define MOTD_PATH "%s\\%s.motd"  // the player's name twice

#define IDD_MOTD_LIST 0xA3
#define IDD_MOTD_MESSAGE 0xA4
#define MAX_SAVED_MOTDS 100u

// One message in the file (0x4C0 bytes).
struct SSavedMotd {
  char m_acDate[OBJECT_NAME_LEN];  // +0x000
  char m_acSubject[LINE_LEN];      // +0x040
  char m_acText[MOTD_TEXT_LEN];    // +0x0C0
};

// The window with one message (4 bytes).
class CMotdTextDlg {
 public:
  CMotdTextDlg() { m_hWnd = NULL; }
  ~CMotdTextDlg() { m_hWnd = NULL; }
  void Create(HWND hParent);
  void Show() {
    if (m_hWnd) ShowWindow(m_hWnd, SW_SHOW);
  }

  HWND m_hWnd;
};

// sizeof 0x18
// VTABLE: AOA_2_8_0 0x595978
class CMotdDlg : public IOCNotify {
 public:
  CMotdDlg();   // 0x4711C0
  ~CMotdDlg();  // 0x471200

  void ShowMessage(int iUnused);  // 0x471250 the selected one
  void DeleteMessage();           // 0x4713D0 the selected one
  void ListMessages();            // 0x4715C0
  void Request();                 // 0x471770 ask the server for new ones
  void Open(const char* pcTitle, HWND hParent, int iUnused);  // 0x471790
  void OnInitDialog(HWND hWnd);                               // 0x4717D0
  void Show();  // 0x47AB80 (shared by several dialogs)

  HWND m_hWnd;                // +0x04
  CMotdTextDlg* m_pcTextDlg;  // +0x08
  char* m_pcUnusedText;       // +0x0C
  DWORD m_dwUnused;
  unsigned int m_uMessages;  // +0x14
};

#endif
