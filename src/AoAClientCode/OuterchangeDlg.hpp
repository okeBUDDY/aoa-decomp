// The Outerchange window ("El Outerchango"): a tab for the account, the store
// and the hangar, and the progress box shown while the server answers
// (OuterchangeDlg.cpp). The class names are placeholders.
#ifndef OUTERCHANGEDLG_HPP
#define OUTERCHANGEDLG_HPP

#include "OCHdlr.hpp"

class COCBankDlg;
class COCHangerDlg;
class COCStoreDlg;

#define IDD_OC_MAIN         0x8c
#define IDD_OC_PROGRESS     0xa1

// Counts the replies and closes itself after the last one.
// sizeof 0x10
// VTABLE: AOA_2_8_0 0x595c50
class COCProgressDlg : public IOCNotify
{
public:
    COCProgressDlg()
    {
        m_hWnd = NULL;
        m_iReplies = 0;
    }
    ~COCProgressDlg()
    {
        Detach();
        m_hWnd = NULL;
    }

    virtual void OnReply();                             // 0x47ad30
    virtual void OnStep(BYTE byStep);                   // 0x47ad80 slot 20 (placeholder name)

    void Create(HWND hParent, int iReplies);
    void OnInitDialog(HWND hWnd);
    void Detach();                                      // 0x47ad10
    void Show()
    {
        if (m_hWnd)
            ShowWindow(m_hWnd, SW_SHOW);
    }

    HWND m_hWnd;                        // +0x04
    int  m_iReplies;                    // +0x08
    int  m_iExpected;                   // +0x0c
};

// sizeof 0x28
// VTABLE: AOA_2_8_0 0x595ca4
class COuterchangeDlg : public IOCNotify
{
public:
    COuterchangeDlg();                                  // 0x47a3e0
    ~COuterchangeDlg();                                 // 0x47a4d0

    virtual void OnChanged();                           // 0x47a590

    void Open(const char* pcTitle, HWND hParent, int iArg);     // 0x47a7d0
    void OnInitDialog(HWND hWnd);                       // 0x47a810
    void Show();                                        // 0x47ab80
    void OnTab();
    // the arrow cursor back, and the font gone
    void OnClose();

    HWND            m_hWnd;             // +0x04
    HWND            m_hTab;             // +0x08
    HFONT           m_hFont;            // +0x0c
    HCURSOR         m_hArrow;           // +0x10
    HCURSOR         m_hWait;            // +0x14
    COCBankDlg*     m_pcBank;           // +0x18
    COCHangerDlg*   m_pcHanger;         // +0x1c
    COCStoreDlg*    m_pcStore;          // +0x20
    COCProgressDlg* m_pcProgress;       // +0x24
};

#endif
