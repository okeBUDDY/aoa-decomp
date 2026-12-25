// The "Messages" window: the saved messages of the day, from
// <name>\<name>.motd (MotdDlg.cpp). The class names are placeholders.
#ifndef MOTDDLG_HPP
#define MOTDDLG_HPP

#include "OCHdlr.hpp"

#define IDD_MOTD_LIST       0xa3
#define IDD_MOTD_MESSAGE    0xa4
#define MAX_SAVED_MOTDS     100

// One message in the file (0x4c0 bytes).
struct SSavedMotd
{
    char m_acDate[0x40];                // +0x000
    char m_acSubject[0x80];             // +0x040
    char m_acText[0x400];               // +0x0c0
};

// The window with one message (4 bytes).
class CMotdTextDlg
{
public:
    CMotdTextDlg() { m_hWnd = NULL; }
    ~CMotdTextDlg() { m_hWnd = NULL; }
    void Create(HWND hParent);
    void Show()
    {
        if (m_hWnd)
            ShowWindow(m_hWnd, SW_SHOW);
    }

    HWND m_hWnd;
};

// vtable 0x595978, sizeof 0x18
class CMotdDlg : public IOCNotify
{
public:
    CMotdDlg();                                         // 0x4711c0
    ~CMotdDlg();                                        // 0x471200

    void ShowMessage(int iArg);                         // 0x471250 the selected one
    void DeleteMessage();                               // 0x4713d0 the selected one
    void ListMessages();                                // 0x4715c0
    void Request();                                     // 0x471770 ask the server for new ones
    void Open(const char* pcTitle, HWND hParent, int iArg);     // 0x471790
    void OnInitDialog(HWND hWnd);                       // 0x4717d0
    void Show()                                         // 0x47ab80 (shared by several dialogs)
    {
        if (m_hWnd)
            ShowWindow(m_hWnd, SW_SHOW);
    }

    HWND          m_hWnd;               // +0x04
    CMotdTextDlg* m_pcTextDlg;          // +0x08
    char*         m_pcUnk0c;            // +0x0c
    DWORD         m_dwUnk10;
    unsigned int  m_uMessages;          // +0x14
};

#endif
