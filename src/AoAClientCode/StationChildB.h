// The Squads window (template 0x84, ctor 0x404c10, vtable 0x593150, sizeof
// 0x8c): a modeless dialog the station's Squads skin button opens. It owns
// three child pages of 0x74 bytes each. Class and file names are placeholders.
#ifndef STATIONCHILDB_H
#define STATIONCHILDB_H

#include "../UtilCode/AutoPtr.hpp"
#include "SquadRosterDlg.h"

#define IDC_SQUAD_COMBO 0x465

// The other two pages (ctors 0x401000 and 0x405fe0); same shape as the roster.
// Treaties page (vtable 0x5929b8, SquadTreatyDlg.cpp).
#define IDD_SQUAD_TREATY    0xba
class CSquadTreatyDlg : public CDialog, public IStationBase2, public IChatListener
{
public:
    CSquadTreatyDlg(CWnd* pcParent);    // 0x401000
    // Destructor is compiler-generated (0x4010a0).

    virtual void OnTreatyProposed(int iArg, bool bNotify);  // 0x401ad0
    virtual void OnTreatyAccepted(int iArg, bool bNotify);  // 0x401b20
    virtual void OnTreatyCanceled(int iArg, bool bNotify);  // 0x401b40
    virtual void SquadEvent7();                             // 0x402070 the squad list changed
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
    // Context menu commands (placeholder names).
    afx_msg void OnMenu40020();                             // 0x402350
    afx_msg void OnMenu40014();                             // 0x402540
    afx_msg void OnMenu40016();                             // 0x4025d0
    afx_msg void OnMenu40015();                             // 0x402660
    afx_msg void OnMenu40017();                             // 0x4026f0
    afx_msg void OnMenu40018();                             // 0x402780
    afx_msg void OnSquadDetails();                          // 0x402810
    // Skin control events (placeholder names).
    void OnClick53d();                                      // 0x401fc0
    void OnEvent504(LPDISPATCH pItem, long lArg, short sArg1, short sArg2);  // 0x402060
    void OnClick547();                                      // 0x402850
    void OnClick545();                                      // 0x402a60
    void OnClick544();                                      // 0x402c70
    void OnClick542();                                      // 0x402d10
    void OnClick541();                                      // 0x402db0
    void OnClick543();                                      // 0x402e50
    void OnClick546();                                      // 0x402ef0
    void OnClick540();                                      // 0x403100

    CGameListenerList* m_pcSquadMgr;    // +0x68
    CString m_strSquad;                 // +0x6c
    int     m_iRank;                    // +0x70 our rank in the squad (ESquadRank)

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

// Third page (IDD 0xc0, vtable 0x5933a0, SquadPageC.cpp). Placeholder names.
#define IDD_SQUAD_PAGE_C    0xc0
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

class CStationChildB : public CDialog, public IStationBase2, public IChatListener
{
public:
    CStationChildB(CWnd* pcParent);     // 0x404c10
    // Destructor is compiler-generated (0x404d50).

    virtual BOOL OnInitDialog();        // 0x404df0
    virtual void DoDataExchange(CDataExchange* pDX);    // 0x4010f0 (folded)
    virtual void SquadEvent14(int iSquadId);    // 0x4054a0 select squad iSquadId
    virtual void SquadEvent16(int iArg);    // 0x4010f0 (empty, folded)

    afx_msg void OnSelChangeSquad();    // 0x4056f0 (combo box 0x465)
    // Click events of the skin buttons (placeholder names).
    void OnClick54a();                  // 0x4058c0
    void OnClick54b();                  // 0x405a90
    void OnClick54c();                  // 0x405c60
    void OnClick546();                  // 0x405e30
    void OnCreateSquad();               // 0x405ef0 (0x548)
    void OnClick547();                  // 0x405f00
    afx_msg void OnClose();             // 0x405880

    CAutoPtr<CSquadTreatyDlg> m_pcTreaty;     // +0x68
    CAutoPtr<CSquadRosterDlg> m_pcRoster;   // +0x70
    CAutoPtr<CSquadPageC>     m_pcPageC;    // +0x78
    CGameListenerList* m_pcSquadMgr;    // +0x80
    DWORD* m_pdwSquads;                 // +0x84 the own squads (GetEligibleSquadList)
    DWORD m_dwPlayerId;                 // +0x88 the own player id

    DECLARE_MESSAGE_MAP()
    DECLARE_EVENTSINK_MAP()
};

#endif
