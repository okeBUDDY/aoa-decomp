// The Squads window (template 0x84, ctor 0x404C10, vtable 0x593150, sizeof
// 0x8C): a modeless dialog the station's Squads skin button opens. It owns
// three child pages of 0x74 bytes each. Named after the captions.
#ifndef SQUADSDLG_H
#define SQUADSDLG_H

#include <memory>
#include "SquadMessagesDlg.h"
#include "SquadRosterDlg.h"
#include "SquadTreatyDlg.h"

#define IDC_SQUAD_COMBO 0x465

// VTABLE: AOA_2_8_0 0x5930D0 IChatListener
// VTABLE: AOA_2_8_0 0x5930F0 ISquadListener
// VTABLE: AOA_2_8_0 0x593150 CDialog
class CAoA_Squad_mfc : public CDialog,
                       public ISquadListener,
                       public IChatListener {
 public:
  CAoA_Squad_mfc(CWnd* pcParent);  // 0x404C10
#if AOA_VERSION >= AOA_2_9_2
  virtual ~CAoA_Squad_mfc();
#endif
  // Destructor is compiler-generated (0x404D50).

  virtual BOOL OnInitDialog();                      // 0x404DF0
  virtual void DoDataExchange(CDataExchange* pDX);  // 0x4010F0 (folded)
#if AOA_VERSION >= AOA_2_8_2
  virtual void OnSelfSquadListArrival(unsigned int uCount,
                                      SSquadListRecord* psSquads);
  virtual void DoSquadRosterReturned(SSquadRosterHeader* psSquad,
                                     SSquadRosterRecord* psMembers,
                                     unsigned int uCount);
  virtual void OnSquadDlgDone();
  virtual void OnSquadLeft();
  virtual void OnSquadDisbanded();
  virtual void OnInviteAccepted();
  virtual void OnSolicitationAccepted();
#else
  virtual void OnActiveSquad(int iSquadId);  // 0x4054A0 select squad iSquadId
#endif
  virtual void OnSquadChanged(
      class CSquadInfo* psSquad);  // 0x4010F0 (empty, folded)

  afx_msg void OnSelChangeSquad();  // 0x4056F0 (combo box 0x465)
  // Click events of the skin buttons.
  void OnRosters();        // 0x4058C0
  void OnDiplomacy();      // 0x405A90
  void OnMessages();       // 0x405C60
  void OnLeaveSquad();     // 0x405E30
  void OnCreateSquad();    // 0x405EF0 (0x548)
  void OnRetireSquad();    // 0x405F00
  afx_msg void OnClose();  // 0x405880

#if AOA_VERSION >= AOA_2_8_2
  bool m_bShowRoster;  // +0x68 with the next roster; nothing sets it
  bool m_bSquadGone;   // +0x69 the own squad is gone: tell the station which
                       // one takes its place
#endif
  // From here on 2.8.2 has the members 4 bytes further up.
  std::auto_ptr<CSquadTreatyDlg> m_pcTreaty;         // +0x68
  std::auto_ptr<CAoA_Roster_mfc> m_pcRoster;         // +0x70
  std::auto_ptr<CAoA_SquadSearch_mfc> m_pcMessages;  // +0x78
  CSquadMgr* m_pcSquadMgr;                           // +0x80
  DWORD* m_pdwSquads;  // +0x84 the own squads (GetEligibleSquadList)
  DWORD m_dwPlayerId;  // +0x88 the own player id

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

#endif
