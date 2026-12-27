// The squad manager and the squad records it keeps
// (D:\dv\aoa\src\AoAIncludeCode\SquadMgr.cpp). Names other than the file's
// are placeholders; the log texts call the manager CSquadMgr and CSquadInfo.
#ifndef SQUADMGR_HPP
#define SQUADMGR_HPP

#include "Str.hpp"
#include "VarArray.hpp"
#include "LinkList.hpp"
#include "AoA_ShipSystem.hpp"
#include "AoAGame.h"
#include "GameView.hpp"

// Lists of ids copy with memcpy from the start.
inline CVarArray<DWORD>::CVarArray()
{
    m_uCount = 0;
    m_uFree = 0;
    m_uGrowBy = 2;
    m_pacList = NULL;
    m_bSimpleCopy = true;
}

inline CVarArray<DWORD>::CVarArray(const CVarArray<DWORD>& rcOther)
    : m_bSimpleCopy(false)
{
    m_uCount = 0;
    m_uFree = 0;
    m_uGrowBy = 2;
    m_pacList = NULL;
    m_bSimpleCopy = true;
    m_bSimpleCopy = rcOther.m_bSimpleCopy;
    Assign(rcOther.m_uCount, rcOther.m_pacList);
}

// (placeholder name) one inline level more than CStr's own assignment
inline void CopyText(CStr& rcTo, const CStr& rcFrom) { rcTo = rcFrom; }

// A squad the squad manager keeps, linked to the windows that show it.
struct SSquadData : public CClassLinker<SSquadData>
{
    SSquadData();                       // 0x4c4fd0
    void SetName(const char* pcName);   // 0x4c5190 (placeholder name)
    void SetText(const char* pcText)    // (placeholder name)
    {
        if (!(m_cStr4c == pcText))
        {
            m_cStr4c.Set(pcText);
            NotifyViews(1, 0x20);
        }
    }
    void SetLeader(DWORD dwId);         // 0x4c5360 move (or add) the member to the front (placeholder name)
    void AddMember(DWORD dwId);         // 0x4c5470 (placeholder name)
    // The squad as WriteSquad stores it; false when the data is something else.
    bool Read(CDataStream* pcStream);   // 0x4c4c90
    void Write(CDataStream* pcStream);

    CStr m_cName;                       // +0x40
    CStr m_cStr4c;                      // +0x4c
    DWORD m_dwUnk58;                    // +0x58
    DWORD m_dwId;                       // +0x5c
    CVarArray<DWORD> m_cMembers;        // +0x60 member player ids, the leader first

    const char* GetName() { return m_cName.Str(); }
    SSquadData& operator=(const SSquadData& rcOther)
    {
        *(CClassLinker<SSquadData>*)this = rcOther;
        CopyText(m_cName, rcOther.m_cName);
        CopyText(m_cStr4c, rcOther.m_cStr4c);
        m_dwUnk58 = rcOther.m_dwUnk58;
        m_dwId = rcOther.m_dwId;
        m_cMembers = rcOther.m_cMembers;
        return *this;
    }
    DWORD GetId() { return m_dwId; }
    void SetId(DWORD dwId) { m_dwId = dwId; }
    DWORD GetLeader() { return m_cMembers.m_pacList[0]; }
    CVarArray<DWORD> GetMembers() { return m_cMembers; }    // 0x4c5060
    bool HasMember(DWORD dwId);         // 0x4c5620
    // vtable 0x59de9c slot 6: report what iWhat names to pcGenView
    virtual void UpdateView(IGenObjView* pcGenView, int iWhat, int iArg);   // 0x4c5650
};

// A squad as the server sends it (0x4c bytes; placeholder names).
#pragma pack(push, 1)
struct SSquadRecord
{
    char  m_acName[0x20];               // +0x00
    char  m_acText[0x20];               // +0x20 goes to SSquadData::m_cStr4c
    DWORD m_dwId;                       // +0x40
    DWORD m_dwLeader;                   // +0x44
    DWORD m_dwUnk48;                    // +0x48
};

// A squad or player a search found.
struct SSquadFound
{
    char  m_acName[0x1f];               // +0x00
    char  m_cRank;                      // +0x1f
    DWORD m_dwId;                       // +0x20
};

// The server's answer to a squad request (placeholder names).
struct SSquadReturn
{
    char  m_cCommand;                   // +0x00
    char  m_cResult;                    // +0x01 0 when it worked
    WORD  m_usCount;                    // +0x02 entries of m_asFound
    BYTE  m_abUnk04[6];                 // +0x04
    unsigned int GetCount() const { return m_usCount; }
    char  m_acOwnSquad[0x20];           // +0x0a treaties
    char  m_acOtherSquad[0x20];         // +0x2a
    BYTE  m_abUnk4a[0x20];              // +0x4a
    union                               // +0x6a
    {
        SSquadRecord m_sSquad;
        SSquadFound  m_asFound[10];
        DWORD        m_dwKind;
    };
};
#pragma pack(pop)

// A view on a squad: what the squad reports itself to (SSquadData::UpdateView).
// The meaning of slot 9 is unknown.
class CSquadDataView : public CLinkedView<SSquadData>           // vtable 0x5941c8
{
public:
    virtual void OnData(SSquadData* pcSquad, int iArg) {}       // slot 6
    virtual void OnRemoved(SSquadData* pcSquad) {}              // slot 7
    virtual void OnChanged(SSquadData* pcSquad) {}              // slot 8
    virtual void Unknown9(SSquadData* pcSquad, int iArg) {}     // slot 9
};

// An invitation or a solicitation as the game keeps it (CAoAGame::AddInvite,
// AddSolicitation): the squad or player name and its id. Two types, because
// the original has two copies of CVarArray::Add for them.
struct SInviteEntry
{
    CStr  m_cName;                      // +0x00
    DWORD m_dwId;                       // +0x0c
};
struct SSolicitEntry
{
    CStr  m_cName;                      // +0x00
    DWORD m_dwId;                       // +0x0c
};

// The squad manager: a view on the game (vtable 0x59deb8) that keeps the
// squads' records and passes the server's answers on to its listeners.
class CGameListenerList : public CGameView
{
public:
    CGameListenerList();                            // 0x4c56c0
    virtual ~CGameListenerList();                   // 0x4c5810
    // CGameView, nothing to do yet (0x565840, folded)
    virtual void OnEvent4(CGameShip* pcShip, bool bSelf);
    virtual void OnEvent8(CGameShip* pcShip, bool bSelf);
    void RemoveListener(IStationBase2* pListener);  // 0x4c6760
    // Opens the squad store pcFile (log name CSquadInfo::Init) and drops the invitations.
    void InitStore(const char* pcFile);             // 0x4c5a60
    void AddListener(IStationBase2* pListener);     // 0x4c6660
    void SetLeader(DWORD dwSquad, DWORD dwLeader);  // 0x4c7330 (placeholder name)
    void Refresh();                                 // 0x4c81e0 (placeholder name)
    void AddMessage(struct SSquadMessage* pMsg);    // 0x4c7090
    // Roster actions on a member, by handle (placeholder names).
    void ExpelMember(char* pcHandle, const char* pcSquad);              // 0x4c62f0
    void SetMemberRank(char* pcHandle, const char* pcSquad, int iRank); // 0x4c7530
    void OnOwnSquadList();                          // 0x4c8130 (placeholder name)
    // The three treaty lists (proposals we made, proposals to us, in force).
    // Ask the server for the treaty lists of a squad (placeholder names).
    void RequestTreatiesWith(const char* pcSquad);     // 0x4c7510
    void RequestTreatiesTo(const char* pcSquad);     // 0x4c74d0
    void RequestTreatiesFrom(const char* pcSquad);     // 0x4c74f0
    // Squad membership (placeholder names).
    struct SSquadData* FindSquad(const char* pcSquad);              // 0x4c5dd0
    struct SSquadData* FindSquadById(DWORD dwId);                   // 0x4c5b70
    // Keep a copy of a squad record and return it (placeholder names).
    struct SSquadData* AddSquad(struct SSquadData* psNew);          // 0x4c5e90
    bool ReadSquad(struct SSquadData* psSquad, DWORD dwId);         // 0x4c6830 from the store
    void UpdateSquad(struct SSquadData* psSquad);                   // 0x4c6cf0 its members changed (placeholder name)
    void WriteSquad(struct SSquadData* psSquad);                    // 0x4c6a60 (log name SetFileRecord)
    void RetireSquad(const char* pcSquad);                          // 0x4c62b0
    void LeaveSquad(const char* pcHandle, const char* pcSquad);     // 0x4c62d0
    // Page C name requests, by check box state (placeholder names).
    void SearchPlayerName(const char* pcName);                    // 0x4c6330
    void SearchSquadName(const char* pcName);                  // 0x4c6350
    void SolicitInvitation(const char* pcHandle, const char* pcSquad);   // 0x4c60c0 (placeholder name)
    // One-line forwarders to the comm object's squad requests (SquadMgr.cpp).
    void InviteToSquad(const char* pcHandle, const char* pcSquad);       // 0x4c6040
    void UnInviteToSquad(const char* pcHandle, const char* pcSquad);     // 0x4c6060
    void AcceptInvitation(const char* pcHandle, const char* pcSquad);    // 0x4c6080
    void AcceptInvitationB(const char* pcHandle, const char* pcSquad);   // 0x4c60a0
    void UnSolicitInvitation(const char* pcHandle, const char* pcSquad); // 0x4c60e0
    void DenyAllInvites(const char* pcHandle, const char* pcSquad);      // 0x4c6100
    void DenyAllInvitesB(const char* pcName);                            // 0x4c6120
    void DenyAllInvitesC(const char* pcName);                            // 0x4c6140
    void DenySolicitation(const char* pcHandle, const char* pcSquad);    // 0x4c6160
    void RemovePlayerB(const char* pcName);                              // 0x4c6180
    void RemovePlayerC(const char* pcName);                              // 0x4c61a0
    void SetSquadLeader(const char* pcHandle, const char* pcSquad);      // 0x4c61c0
    void PurgeSquad(const char* pcSquad);                                // 0x4c6290
    void SendSquadNote(const char* pcTo, const char* pcFrom, const char* pcText); // 0x4c61e0
    void ChangeMySquad(const char* pcHandle, const char* pcSquad);       // 0x4c6310
    void RequestSquadList(const char* pcName);                           // 0x4c6370
    // Treaty list actions (placeholder names).
    void TreatyAction(const char* pcSquad, char* pcOther, int iAction);  // 0x4c7470
    void TreatyReply(const char* pcSquad, char* pcOther, int iType);     // 0x4c7490
    void ProposeTreaty(const char* pcSquad, char* pcOther, int iType);   // 0x4c74b0
    void SetTreatiesTo(CVarArray<struct STreaty>* pcList);      // 0x4c8210
    void SetTreatiesFrom(CVarArray<struct STreaty>* pcList);    // 0x4c8240
    void SetTreatiesWith(CVarArray<struct STreaty>* pcList);    // 0x4c8270

    // Copies of the lists. VC6 never expands a function that returns an object
    // with a destructor, so these are out-of-line COMDATs.
    CVarArray<SSquadListEntry> GetSquadList() { return m_cSquads; }     // 0x4038b0
    CVarArray<SSquadListEntry> GetPlayerList() { return m_cMembers; }   // 0x407420 (placeholder name)
    CVarArray<SStationEntry> GetRequestList() { return m_cRequests; }   // 0x407470
    // Take in an answer of the server; the rest handle one kind each.
    void ProcessReturnCommand(SSquadReturn* psReturn);      // 0x4c6390
    void DoGetSquadReturn(SSquadReturn* psReturn);          // 0x4c7550 (placeholder name)
    void DoAcceptInvitationReturn(SSquadReturn* psReturn);
    void DoSetSquadLeaderReturn(SSquadReturn* psReturn);
    void DoDisbandSquadReturn(SSquadReturn* psReturn);
    void DoSquadDisbandedReturn(SSquadReturn* psReturn);    // (placeholder name)
    void DoLeaveSquadReturn(SSquadReturn* psReturn);
    void DoUninviteReturn(SSquadReturn* psReturn);          // (placeholder name)
    void DoCreateSquadReturn(SSquadReturn* psReturn);       // 0x4c7a60
    void DoInviteReturn(SSquadReturn* psReturn);            // 0x4c7b00
    void DoSearchPlayerReturn(SSquadReturn* psReturn);      // 0x4c7b60
    void DoSearchSquadReturn(SSquadReturn* psReturn);       // 0x4c7c90 (placeholder name)
    void DoTreatyAcceptedReturn(SSquadReturn* psReturn);    // 0x4c7da0 (placeholder name)
    void DoTreatyCanceledReturn(SSquadReturn* psReturn);    // 0x4c7ed0 (placeholder name)
    void DoTreatyProposedReturn(SSquadReturn* psReturn);    // 0x4c8000 (placeholder name)
    // Drop a pending request by id, telling the server (placeholder name).
    void RemoveRequest(DWORD dwId);                 // 0x4c6ef0

    CDataHdlr* m_pcData;                            // +0x10 the squad store (InitStore)
    CLinkIDList<SSquadData> m_cSquadData;           // +0x14 the squads known so far
    CLinkIDList<unsigned int> m_cUnk24;             // +0x24
    CVarArray<IStationBase2*> m_cListeners;         // +0x34 (AddListener/RemoveListener)
    BYTE m_abUnk48[4];                              // +0x48
    char m_acError[0x80];                           // +0x4c text of the last failure
    CVarArray<struct SInviteEntry> m_cInvites;      // +0xcc invitations to the own player
    CVarArray<struct SSolicitEntry> m_cSolicits;    // +0xe0 solicitations to the own squad
    CVarArray<SSquadListEntry> m_cMembers;          // +0xf4 players the search found
    CVarArray<struct SSquadListEntry> m_cSquads;    // +0x108
    CVarArray<SStationEntry> m_cRequests;           // +0x11c (page C's list)
};

#endif
