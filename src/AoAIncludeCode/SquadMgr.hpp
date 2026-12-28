// The squad manager and the squad records it keeps
// (D:\dv\aoa\src\AoAIncludeCode\SquadMgr.cpp). The log texts name
// both classes, CSquadMgr and CSquadInfo (2.0.0 logs AddMember, 2.7.1
// RemoveMember), and many of their functions; the other names are ours.
#ifndef SQUADMGR_HPP
#define SQUADMGR_HPP

#include "AoA_ShipSystem.hpp"
#include "GameView.hpp"
#include "LinkList.hpp"
#include "Str.hpp"
#include "VarArray.hpp"

// Lists of ids copy with memcpy from the start.
inline CVarArray<DWORD>::CVarArray() {
  m_uCount = 0u;
  m_uFree = 0u;
  m_uGrowBy = 2u;
  m_pacList = NULL;
  m_bSimpleCopy = true;
}

inline CVarArray<DWORD>::CVarArray(const CVarArray<DWORD>& rcOther)
    : m_bSimpleCopy(false) {
  m_uCount = 0u;
  m_uFree = 0u;
  m_uGrowBy = 2u;
  m_pacList = NULL;
  m_bSimpleCopy = true;
  m_bSimpleCopy = rcOther.m_bSimpleCopy;
  Assign(rcOther.m_uCount, rcOther.m_pacList);
}

// The commands to the squad server and its answers (SSquadReturn::m_cCommand).
#define SQUAD_GET_RECORD 0x01
#define SQUAD_INVITE 0x02
#define SQUAD_ACCEPT 0x03
#define SQUAD_ACCEPT_SOLICIT 0x04
#define SQUAD_SOLICIT 0x05
#define SQUAD_UNSOLICIT 0x06
#define SQUAD_DENY_SOLICIT 0x07
#define SQUAD_DENY_ALL_SOLICITS 0x08
#define SQUAD_UNDENY_ALL_SOLICITS 0x09
#define SQUAD_DENY_INVITE 0x0A
#define SQUAD_DENY_ALL_INVITES 0x0B
#define SQUAD_UNDENY_ALL_INVITES 0x0C
#define SQUAD_SET_LEADER 0x0D
#define SQUAD_CREATE 0x0E
#define SQUAD_PURGE 0x0F
#define SQUAD_LEAVE 0x10
#define SQUAD_REMOVE_PLAYER 0x11
#define SQUAD_UNINVITE 0x12
#define SQUAD_LIST 0x13
#define SQUAD_RETIRE 0x14
#define SQUAD_SEARCH_PLAYER 0x15
#define SQUAD_SEARCH_SQUAD 0x16
#define SQUAD_CHANGE_MINE 0x17
#define SQUAD_TREATY_ACCEPT 0x18
#define SQUAD_TREATY_CANCEL 0x19
#define SQUAD_TREATY_PROPOSE 0x1A
#define SQUAD_SET_RANK 0x1B
#define SQUAD_LIST_BY_PLAYER 0x1C
// Kinds of treaty (STreaty::m_iKind), as the server numbers them.
#define TREATY_NONE 0
#define TREATY_WAR 1
#define TREATY_NON_AGGRESSION 2
#define TREATY_NEUTRALITY 3
#define TREATY_STRATEGIC_PARTNER 4
#define TREATY_ALLIANCE 5
// SSquadReturn::m_cResult, as far as the listeners show what they mean
#define SQUADRESULT_OK 0
#define SQUADRESULT_NAME_TAKEN 2
#define SQUADRESULT_ALREADY_LEADER 3
// Answers for which nothing is shown: 5 to every command, the others to one
#define SQUADRESULT_DISBAND 4
#define SQUADRESULT_ANSWERED 5
#define SQUADRESULT_INVITE 6
#define SQUADRESULT_ACCEPT 8
#define SQUADRESULT_LEAVE 9
#define SQUADRESULT_LEADER 10
#define MAX_SEARCH_HITS 10u  // of one search
// from 2.8.2 on:
// What the station sends over TCP.
#pragma pack(push, 1)
// One of the player's squads.
struct SSquadListRecord {
  char m_acName[NAME_LEN];  // +0x00
  char m_cRank;             // +0x20
};

// A message for the squad manager, like SSquadMessage (ClientComm.h).
struct SSquadMessageRecord {
  char m_acText[SQUAD_MESSAGE_LEN];  // +0x000
  DWORD m_dwId;                      // +0x104
  BYTE m_abUnused[0x82];             // +0x108
};
#pragma pack(pop)
// A squad's roster: the squad, and behind it its members.
struct SSquadRosterHeader {
  char m_acName[NAME_LEN];  // +0x00
  DWORD m_dwId;             // +0x20
  DWORD m_dwLeader;         // +0x24
};
struct SSquadRosterRecord {
  char m_acName[NAME_LEN];  // +0x00
  char m_cRank;             // +0x20
  DWORD m_dwId;             // +0x24
};
// What a squad reports to its views (CSquadInfo::UpdateView)
#define SQUADVIEW_DATA 1
#define SQUADVIEW_CHANGED 2
#define SQUADVIEW_REMOVED 3
// and what has changed, with SQUADVIEW_DATA
#define SQUADDATA_NAME 0x01
#define SQUADDATA_MEMBERS 0x02
#define SQUADDATA_TEXT 0x20

// A squad the squad manager keeps, linked to the windows that show it.
// VTABLE: AOA_2_8_0 0x59DE9C
class CSquadInfo : public CClassLinker<CSquadInfo> {
 public:
  CSquadInfo();                      // 0x4C4FD0
  void SetName(const char* pcName);  // 0x4C5190
  void SetText(const char* pcText) {
    if (!(m_cText == pcText)) {
      m_cText.Set(pcText);
      NotifyViews(SQUADVIEW_DATA, SQUADDATA_TEXT);
    }
  }
  void SetLeader(DWORD dwId);  // 0x4C5360 move (or add) the member to the front
  void AddMember(DWORD dwId);  // 0x4C5470
  // The squad as SetFileRecord stores it; false when the data is something
  // else.
  bool Read(CDataStream* pcStream);  // 0x4C4C90
  void Write(CDataStream* pcStream);

  CStr m_cName;                 // +0x40
  CStr m_cText;                 // +0x4C
  DWORD m_dwUnused;             // +0x58
  DWORD m_dwId;                 // +0x5C
  CVarArray<DWORD> m_cMembers;  // +0x60 member player ids, the leader first

  const char* GetName() { return m_cName.Str(); }
  DWORD GetId() { return m_dwId; }
  void SetId(DWORD dwId) { m_dwId = dwId; }
  DWORD GetLeader() { return m_cMembers.m_pacList[0]; }
  CVarArray<DWORD> GetMembers();  // 0x4C5060
  bool HasMember(DWORD dwId);     // 0x4C5620
  // vtable 0x59DE9C slot 6: report what iWhat names to pcGenView
  virtual void UpdateView(CView* pcGenView, int iWhat,
                          int iSubject);  // 0x4C5650
};

// A squad as the server sends it (0x4C bytes).
#pragma pack(push, 1)
struct SSquadRecord {
  char m_acName[NAME_LEN];  // +0x00
  char m_acText[NAME_LEN];  // +0x20 goes to CSquadInfo::m_cText
  DWORD m_dwId;             // +0x40
  DWORD m_dwLeader;         // +0x44
  DWORD m_dwUnused;         // +0x48
};

#define FOUND_NAME_LEN 0x1F
// A squad or player a search found.
struct SSquadFound {
  char m_acName[FOUND_NAME_LEN];  // +0x00
  char m_cRank;                   // +0x1F
  DWORD m_dwId;                   // +0x20
};

// The server's answer to a squad request.
struct SSquadReturn {
  char m_cCommand;  // +0x00
  char m_cResult;   // +0x01 0 when it worked
  WORD m_wCount;    // +0x02 entries of m_asFound
  // +0x04 the command's number (4 bytes), then padding
  BYTE m_abRequest[6];
  unsigned int GetCount() const { return m_wCount; }
  char m_acOwnSquad[NAME_LEN];    // +0x0A treaties
  char m_acOtherSquad[NAME_LEN];  // +0x2A
  char m_acSquadText[NAME_LEN];   // +0x4A of a new squad
  union                           // +0x6A
  {
    SSquadRecord m_sSquad;
    SSquadFound m_asFound[MAX_SEARCH_HITS];
    DWORD m_dwKind;  // TREATY_*, or a rank
  };
};
#pragma pack(pop)

// A view on a squad: what the squad reports itself to (CSquadInfo::UpdateView).
// Nothing calls slot 9.
// VTABLE: AOA_2_8_0 0x5941C8
class CSquadDataView : public CLinkedView<CSquadInfo> {
 public:
  virtual void OnData(CSquadInfo* pcSquad, int iWhich) {}          // slot 6
  virtual void OnRemoved(CSquadInfo* pcSquad) {}                   // slot 7
  virtual void OnChanged(CSquadInfo* pcSquad) {}                   // slot 8
  virtual void OnUnusedEvent(CSquadInfo* pcSquad, int iUnused) {}  // slot 9
};

// An invitation or a solicitation as the game keeps it (CAOAWorld::AddInvite,
// AddSolicitation): the squad or player name and its id. Two types, because
// the original has two copies of CVarArray::Add for them.
struct SInviteEntry {
  CStr m_cName;  // +0x00
  DWORD m_dwId;  // +0x0C
};
struct SSolicitEntry {
  CStr m_cName;  // +0x00
  DWORD m_dwId;  // +0x0C
};

// The squad manager: a view on the game that keeps the
// squads' records and passes the server's answers on to its listeners.
// VTABLE: AOA_2_8_0 0x59DEB8
class CSquadMgr : public CGameView {
 public:
  CSquadMgr();           // 0x4C56C0
  virtual ~CSquadMgr();  // 0x4C5810
  // CGameView, nothing to do yet (0x565840, folded)
  virtual void OnPlayerLoaded(CGameShip* pcShip, bool bSelf);
  virtual void OnSelfRemoved(CGameShip* pcShip, bool bSelf);
  void RemoveListener(ISquadListener* pListener);  // 0x4C6760
  // Opens the squad store pcFile (log name CSquadInfo::Init) and drops the
  // invitations.
  void Init(const char* szFileStore);             // 0x4C5A60
  void AddListener(ISquadListener* pListener);    // 0x4C6660
  void SetLeader(DWORD dwSquad, DWORD dwLeader);  // 0x4C7330
  // from 2.8.2 on:
  // Pass on what the station sent over TCP. The last one's name is in its log
  // text.
  void DoSquadListArrival(unsigned int uCount, SSquadListRecord* psSquads);
  void DoSquadMessagesArrival(unsigned int uCount,
                              struct SSquadMessageRecord* psMessages);
  void DoSquadRosterArrival(SSquadRosterHeader* psSquad,
                            SSquadRosterRecord* psMembers, unsigned int uCount);

  void NotifyLeaderChanged();                   // 0x4C81E0
  void AddMessage(struct SSquadMessage* pMsg);  // 0x4C7090
  // Roster actions on a member, by handle.
  void ExpelMember(char* pcHandle, const char* pcSquad);  // 0x4C62F0
  void SetMemberRank(char* pcHandle, const char* pcSquad,
                     int iRank);  // 0x4C7530
  void OnOwnSquadList();          // 0x4C8130
  // Ask the server for a treaty list of a squad: those in force, the proposals
  // to it and the ones it made.
  void RequestTreatiesWith(const char* pcSquad);  // 0x4C7510
  void RequestTreatiesTo(const char* pcSquad);    // 0x4C74D0
  void RequestTreatiesFrom(const char* pcSquad);  // 0x4C74F0
  // Squad membership.
  class CSquadInfo* FindSquad(const char* pcSquad);  // 0x4C5DD0
  class CSquadInfo* FindSquadById(DWORD dwId);       // 0x4C5B70
  // Keep a copy of a squad record and return it.
  class CSquadInfo* AddSquad(class CSquadInfo* psNew);  // 0x4C5E90
  bool GetFileRecord(class CSquadInfo* psSquad,
                     DWORD dwId);               // 0x4C6830 from the store
  void UpdateSquad(class CSquadInfo* psSquad);  // 0x4C6CF0 its members changed
  void SetFileRecord(class CSquadInfo* psSquad);               // 0x4C6A60
  void RetireSquad(const char* pcSquad);                       // 0x4C62B0
  void LeaveSquad(const char* pcHandle, const char* pcSquad);  // 0x4C62D0
  // The searches of the messages page, for a player or a squad.
  void SearchPlayerName(const char* pcName);  // 0x4C6330
  void SearchSquadName(const char* pcName);   // 0x4C6350
  void SolicitInvitation(const char* pcHandle,
                         const char* pcSquad);  // 0x4C60C0
  // One-line forwarders to the comm object's squad requests (SquadMgr.cpp).
  void InviteToSquad(const char* pcHandle, const char* pcSquad);     // 0x4C6040
  void UnInviteToSquad(const char* pcHandle, const char* pcSquad);   // 0x4C6060
  void AcceptInvitation(const char* pcHandle, const char* pcSquad);  // 0x4C6080
  void AcceptSolicitation(const char* pcHandle,
                          const char* pcSquad);  // 0x4C60A0
  void UnSolicitInvitation(const char* pcHandle,
                           const char* pcSquad);                     // 0x4C60E0
  void DenyInvite(const char* pcHandle, const char* pcSquad);        // 0x4C6100
  void DenyAllInvites(const char* pcName);                           // 0x4C6120
  void UndenyAllInvites(const char* pcName);                         // 0x4C6140
  void DenySolicitation(const char* pcHandle, const char* pcSquad);  // 0x4C6160
  void DenyAllSolicitations(const char* pcName);                     // 0x4C6180
  void UndenyAllSolicitations(const char* pcName);                   // 0x4C61A0
  void SetSquadLeader(const char* pcHandle, const char* pcSquad);    // 0x4C61C0
  void PurgeSquad(const char* pcSquad);                              // 0x4C6290
  void CreateSquad(const char* pcLeader, const char* pcSquad,
                   const char* pcText);                           // 0x4C61E0
  void ChangeMySquad(const char* pcHandle, const char* pcSquad);  // 0x4C6310
  void RequestSquadList(const char* pcName);                      // 0x4C6370
  // Treaty list actions.
  void ProposeTreaty(const char* pcSquad, char* pcOther,
                     int iKind);                                     // 0x4C7470
  void AcceptTreaty(const char* pcSquad, char* pcOther, int iKind);  // 0x4C7490
  void CancelTreaty(const char* pcSquad, char* pcOther, int iKind);  // 0x4C74B0
  void SetTreatiesTo(CVarArray<struct STreaty>* pcList);             // 0x4C8210
  void SetTreatiesFrom(CVarArray<struct STreaty>* pcList);           // 0x4C8240
  void SetTreatiesWith(CVarArray<struct STreaty>* pcList);           // 0x4C8270

  // Copies of the lists. VC6 never expands a function that returns an object
  // with a destructor, so these are out-of-line COMDATs.
  CVarArray<SSquadListEntry> GetFoundSquads() {
    return m_cFoundSquads;
  }  // 0x4038B0
  CVarArray<SSquadListEntry> GetFoundPlayers() {
    return m_cFoundPlayers;
  }  // 0x407420
  CVarArray<SSquadRequestEntry> GetRequestList() {
    return m_cRequests;
  }  // 0x407470
  // Take in an answer of the server; the rest handle one kind each.
  void ProcessReturnCommand(SSquadReturn* psSquadCommand);  // 0x4C6390
  void DoGetSquadReturn(SSquadReturn* psReturn);            // 0x4C7550
  void DoAcceptInvitationReturn(SSquadReturn* psReturn);
  void DoSetSquadLeaderReturn(SSquadReturn* psReturn);
  void DoDisbandSquadReturn(SSquadReturn* psReturn);
  void DoSquadDisbandedReturn(SSquadReturn* psReturn);
  void DoLeaveSquadReturn(SSquadReturn* psReturn);
  void DoUninviteReturn(SSquadReturn* psReturn);
  void DoCreateSquadReturn(SSquadReturn* psReturn);     // 0x4C7A60
  void DoInviteReturn(SSquadReturn* psReturn);          // 0x4C7B00
  void DoSearchPlayerReturn(SSquadReturn* psReturn);    // 0x4C7B60
  void DoSearchSquadReturn(SSquadReturn* psReturn);     // 0x4C7C90
  void DoTreatyAcceptedReturn(SSquadReturn* psReturn);  // 0x4C7DA0
  void DoTreatyCanceledReturn(SSquadReturn* psReturn);  // 0x4C7ED0
  void DoTreatyProposedReturn(SSquadReturn* psReturn);  // 0x4C8000
  // Drop a pending request by id, telling the server.
  void RemoveRequest(DWORD dwId);  // 0x4C6EF0

  CDataHandler* m_pcData;                  // +0x10 the squad store (Init)
  CLinkIDList<CSquadInfo> m_cSquadData;    // +0x14 the squads known so far
  CLinkIDList<unsigned int> m_cUnusedIds;  // +0x24
  CVarArray<ISquadListener*>
      m_cListeners;          // +0x34 (AddListener/RemoveListener)
  BYTE m_abPadding[4];       // +0x48
  char m_acError[LINE_LEN];  // +0x4C text of the last failure
  CVarArray<struct SInviteEntry>
      m_cInvites;  // +0xCC invitations to the own player
  CVarArray<struct SSolicitEntry>
      m_cSolicits;  // +0xE0 solicitations to the own squad
  // +0xF4 what the searches found
  CVarArray<SSquadListEntry> m_cFoundPlayers;
  CVarArray<struct SSquadListEntry> m_cFoundSquads;  // +0x108
  CVarArray<SSquadRequestEntry>
      m_cRequests;  // +0x11C the list of the messages page
};

#include "AoAGame.h"

#endif
