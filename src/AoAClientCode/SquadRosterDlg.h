// Squad roster dialog (IDD 0xbc, ctor 0x403d30, vtable 0x592e80): a list
// view (0x45c) of squad members by handle and rank, with skin buttons that
// act on the selected member. Class and file names are placeholders.
#ifndef SQUADROSTERDLG_H
#define SQUADROSTERDLG_H

#include "AOAStationDlg.h"
#include "ChatListener.h"
#include "Str.hpp"

#define IDD_SQUAD_ROSTER    0xbc
#define IDC_ROSTER_LIST     0x45c

// What the pages of the Squads window share.
#define IDC_SQUADS_SKIN     0x504               // ActiveSkin form control
#define SQUADS_BACK_COLOR   RGB(0, 0, 81)       // of their lists
#define SQUADS_TEXT_COLOR   RGB(0, 255, 64)

// Member ranks (the strings come from 0x404b10).
enum ESquadRank
{
    RANK_MEMBER = 0,
    RANK_SUSPENDED,
    RANK_FLIGHT_LEADER,
    RANK_DEPUTY,
    RANK_EXECUTIVE_OFFICER,
    RANK_SQUAD_LEADER,
};

// VTABLE: AOA_2_8_0 0x592e00 IChatListener
// VTABLE: AOA_2_8_0 0x592e20 IStationBase2
// VTABLE: AOA_2_8_0 0x592e80 CDialog
class CSquadRosterDlg : public CDialog, public IStationBase2, public IChatListener
{
public:
    CSquadRosterDlg(CWnd* pcParent);
    // Destructor is compiler-generated (0x403dd0).

    virtual void DoDataExchange(CDataExchange* pDX);    // 0x4010f0 (folded)
    virtual BOOL OnInitDialog();            // 0x4041a0

    // Click events of the skin buttons 0x552-0x558. Each acts on the member
    // selected in the list, if our own rank allows it.
    void OnExpel();                         // 0x404780 (0x552, placeholder name)
    void OnSuspend();                       // 0x404a50 (0x553)
    void OnMakeMember();                    // 0x4049c0 (0x554)
    void OnMakeFlightLeader();              // 0x404930 (0x555)
    void OnMakeDeputy();                    // 0x404810 (0x556)
    void OnMakeExecutive();                 // 0x4048a0 (0x557)
    void OnClick558();                      // 0x404af0

    void ShowSquad(CString strSquad);       // 0x403e30 fill the list with its members
    void SetRank(int iRank);                // 0x404b00
    CStr GetRankName(BYTE bRank);           // 0x404b10

    CGameListenerList* m_pcSquadMgr;        // +0x68
    CString m_strSquad;                     // +0x6c
    int     m_iRank;                        // +0x70 our rank in the squad (ESquadRank)

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

#endif
