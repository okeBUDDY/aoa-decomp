// Treaties page of the Squads window (IDD 0xba, ctor 0x401000, vtable
// 0x5929b8); same shape as the roster. Class and file names are placeholders.
#ifndef SQUADTREATYDLG_H
#define SQUADTREATYDLG_H

#include "SquadRosterDlg.h"

#define IDD_SQUAD_TREATY    0xba
// VTABLE: AOA_2_8_0 0x592938 IChatListener
// VTABLE: AOA_2_8_0 0x592958 ISquadListener
// VTABLE: AOA_2_8_0 0x5929b8 CDialog
class CSquadTreatyDlg : public CDialog, public ISquadListener, public IChatListener
{
public:
    CSquadTreatyDlg(CWnd* pcParent);    // 0x401000
    // Destructor is compiler-generated (0x4010a0).

    virtual void OnTreatyProposed(CVarArray<struct STreaty>* pcList, bool bNotify);  // 0x401ad0
    virtual void OnTreatyAccepted(CVarArray<struct STreaty>* pcList, bool bNotify);  // 0x401b20
    virtual void OnTreatyCanceled(CVarArray<struct STreaty>* pcList, bool bNotify);  // 0x401b40
    virtual void OnSquadsFound();                             // 0x402070 the squad list changed
    void FillSquadList(CVarArray<SSquadListEntry> cList);   // 0x402130
    virtual void OnTreatiesTo(CVarArray<STreaty>* pcList);      // 0x401b60
    virtual void OnTreatiesFrom(CVarArray<STreaty>* pcList);    // 0x401cd0
    virtual void OnTreatiesWith(CVarArray<STreaty>* pcList);    // 0x401e40
    virtual BOOL OnInitDialog();                            // 0x401110
    virtual void DoDataExchange(CDataExchange* pDX);        // 0x4010f0
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);   // 0x402830
    void ShowSquad(CString strSquad);                       // 0x4031a0
    void SetRank(int iRank);                                // 0x403270

    afx_msg void OnContextMenu(CWnd* pWnd, CPoint pos);     // 0x402270
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);    // 0x402320
    // Context menu commands.
    afx_msg void OnMenuCancelTreaty();                             // 0x402350
    afx_msg void OnMenuDeclareWar();                             // 0x402540
    afx_msg void OnMenuNeutrality();                             // 0x4025d0
    afx_msg void OnMenuNonAggression();                             // 0x402660
    afx_msg void OnMenuPartnership();                             // 0x4026f0
    afx_msg void OnMenuAlliance();                             // 0x402780
    afx_msg void OnSquadDetails();                          // 0x402810
    // Skin control events.
    void OnFind();                                      // 0x401fc0
    void OnSkinEvent(LPDISPATCH pItem, long lArg, short sArg1, short sArg2);  // 0x402060
    void OnAcceptTreaty();                                      // 0x402850
    void OnBreakTreaty();                                      // 0x402a60
    void OnAlliance();                                      // 0x402c70
    void OnNeutrality();                                      // 0x402d10
    void OnNonAggression();                                      // 0x402db0
    void OnPartnership();                                      // 0x402e50
    void OnRefuseTreaty();                                      // 0x402ef0
    void OnDeclareWar();                                      // 0x403100

    CSquadMgr* m_pcSquadMgr;    // +0x68
    CString m_strSquad;                 // +0x6c
    int     m_iRank;                    // +0x70 our rank in the squad (ESquadRank)

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

#endif
