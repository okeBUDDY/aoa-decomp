// Third page of the Squads window (IDD 0xc0, ctor 0x405fe0, vtable 0x5933a0).
// Class and file names are placeholders.
#ifndef SQUADPAGEC_H
#define SQUADPAGEC_H

#include "SquadRosterDlg.h"

#define IDD_SQUAD_PAGE_C    0xc0
// VTABLE: AOA_2_8_0 0x593320 IChatListener
// VTABLE: AOA_2_8_0 0x593340 IStationBase2
// VTABLE: AOA_2_8_0 0x5933a0 CDialog
class CSquadPageC : public CDialog, public IStationBase2, public IChatListener
{
public:
    CSquadPageC(CWnd* pcParent);        // 0x405fe0
    // Destructor is compiler-generated (0x406080).

    virtual BOOL OnInitDialog();        // 0x4060f0
    virtual void DoDataExchange(CDataExchange* pDX);    // 0x4010f0 (folded)
    virtual void SquadEvent6();         // 0x406f50
    virtual void SquadEvent7();         // 0x407010
    virtual void SquadEvent13();        // 0x407260

    void SetRank(int iRank);            // 0x403270 (folded with the treaty page's)
    void SetSquad(CString strSquad);    // 0x407210
    void FillList(CVarArray<SSquadListEntry> cList);        // 0x4070d0 search results

    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);    // 0x4073b0
    afx_msg void OnCommand469();        // 0x4063c0
    afx_msg void OnCommand46a();        // 0x406570
    afx_msg void OnCommand553();        // empty (folded at 0x448020)
    afx_msg void OnCommand46d();        // 0x406690
    afx_msg void OnCommand44f();        // 0x406760
    afx_msg void OnCommand451();        // 0x4069c0
    afx_msg void OnCommand450();        // 0x406a80
    afx_msg void OnCommand453();        // 0x406cc0

    CGameListenerList* m_pcSquadMgr;    // +0x68
    CString m_strSquad;                 // +0x6c
    int     m_iRank;                    // +0x70 our rank in the squad (ESquadRank)

    DECLARE_MESSAGE_MAP()
};

#endif
