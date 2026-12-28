// AoAIncludeCode\AoA_Notify.cpp: station notify records (the station list's
// iterator fills these).
#ifndef AOA_NOTIFY_HPP
#define AOA_NOTIFY_HPP

#include "LinkList.hpp"
#include "Str.hpp"

class CDataStream;

// What the record store keeps of a player, as the comm code fills it before
// handing it to CAOANotify (0x4A14D0). Its ctor leaves m_byRank alone.
struct SNotifyKey {
  SNotifyKey();                       // 0x4A0590
  bool Read(CDataStream& rcStream);   // 0x4A05B0
  void Write(CDataStream& rcStream);  // expanded in AoA_Notify.cpp
  DWORD GetId() const { return m_dwId; }
  bool IsName(const char* pcName) { return m_cName.Compare(pcName, false); }
  void SetId(DWORD dwId) { m_dwId = dwId; }
  void SetRank(BYTE byRank) { m_byRank = byRank; }

  DWORD m_dwType;  // +0x00 only stored and copied
  DWORD m_dwId;    // +0x04 matched by the lookup at 0x4A11B0
  CStr m_cName;    // +0x08
  BYTE m_byRank;   // +0x14 the player's squad rank (ESquadRank)
};

// SNotifyRecord::m_iArena, where the player is: the number of an arena, or
#define ARENA_OFFLINE -1
#define ARENA_STATION 0

// One station notify entry (a player in the lobby list). Kept in a singly
// linked list by CAOANotify.
struct SNotifyRecord : public SNotifyKey  // 0x2C bytes (2.8.2: 0x48)
{
  SNotifyRecord();  // 0x4A0560
  // Reset the fields a freshly filled record must not carry over.
  void ClearState() {
    m_bFlagged = 0u;
    m_psNext = NULL;
    m_iArena = ARENA_OFFLINE;
    m_usMinutesOnline = 0u;
#if AOA_VERSION < AOA_2_8_2
    m_iSquad = 0;
#endif
  }

  int m_iArena;  // +0x18 ARENA_OFFLINE, ARENA_STATION or an arena
#if AOA_VERSION < AOA_2_8_2
  int m_iSquad;  // +0x1C
#endif
  // From here on 2.8.2 has the members 4 bytes further up.
  BYTE m_bFlagged;  // +0x20 the server's new list doesn't name it (so far)
  unsigned short m_usMinutesOnline;  // +0x22
  DWORD m_dwRank;                    // +0x24 as m_byRank; nothing reads it
#if AOA_VERSION >= AOA_2_8_2
  char m_acSquad[NAME_LEN];  // +0x24
#endif
  SNotifyRecord* m_psNext;  // +0x28 (2.8.2: +0x44)
};

#include "DataHandler.hpp"

// A game-server/arena entry from the squad manager.
struct SArenaInfo {
  SArenaInfo() {}

  DWORD m_dwId;             // +0x00 (0: the totals record)
  unsigned short m_usPort;  // +0x04
  int m_iPlayers;           // +0x08 players in the arena
  CStr m_cName;             // +0x0C
  CStr m_cHost;             // +0x18
  CStr m_cBackground;       // +0x24
  CStr m_cTerrain;          // +0x30
  int m_iMinLevel;          // +0x3C lowest player level allowed in
  bool m_bRemoved;          // +0x40 PurgeFlaggedArenas drops these
};

// What changed about a player, for INotifyListener::AddPlayer.
#define PLAYERCHANGE_ALL -1
#define PLAYERCHANGE_NONE 0  // the player is new
#define PLAYERCHANGE_SQUAD 0x2
#define PLAYERCHANGE_ARENA 0x4
#define PLAYERCHANGE_MINUTES 0x8

// What CAOANotify tells its listener (the station dialog's first base).
class __declspec(novtable) INotifyListener {
 public:
  virtual void AddPlayer(SNotifyRecord* pPlayer,
                         int iWhat);      // slot 0; iWhat: PLAYERCHANGE_*
  virtual void RemovePlayer(DWORD dwId);  // slot 1
  virtual void ClearPlayers();            // slot 2
  // An arena's entry changed (id 0: only the total player count).
  virtual void OnArenaUpdate(struct SArenaInfo* pcArena, bool bNew);  // slot 3
  virtual void RemoveArena(struct SArenaInfo* pcArena);               // slot 4
  virtual void RefreshSquadCombos();                                  // slot 5
  virtual void OnSquadListChanged();                                  // slot 6
  // A block of data from the station; type JOB_MOTD: the messages of the day.
  virtual void OnDataReceived(int iUnused, const void* pvData,
                              unsigned int uSize,
                              int iType);  // slot 7
};

// The comm object's notify list (CClientComm::m_pcNotify). Name from the
// station dialog's log strings; the file is AoA_Notify.cpp.
class CAOANotify {
 public:
  CAOANotify();   // 0x4A08E0
  ~CAOANotify();  // 0x4A0910
  // Open the record store (log name CAOANotify::Init).
  void Init(const char* pcFile);                   // 0x4A0BC0
  void SetNotify(INotifyListener* pcNotify);       // 0x4A0B20
  void RemoveListener(INotifyListener* pcNotify);  // 0x4A0B60
  // Look a record up in the data handler by id.
  bool GetFileRecord(SNotifyKey* pcFillInfo, int iId);  // 0x4A0D20
  // Copy record iId into *pcFillInfo, from the list or else the data handler.
  bool GetRecord(SNotifyRecord* pcFillInfo, int iId);  // 0x4A11B0
  // Read the next stored record (the first one when bRestart).
  bool FillNext(SNotifyRecord* pcFillRecord, bool bRestart);  // 0x4A1280
  // The next arena entry (the first one when bRestart).
  struct SArenaInfo* NextArena(bool bRestart);  // 0x4A1450
  struct SArenaInfo* FindArena(int iId);        // 0x4A1470
  int GetTotalPlayers();                        // 0x4A14A0
  // Look a player up by name in the data handler.
  bool GetFileRecord(SNotifyKey* pcKey, const char* pcName);  // 0x4A0F50
  // Add a record for pcRecord at the head of the list (log name
  // CAOANotify::AddNotificationEntry); an existing one for its id is returned.
  SNotifyRecord* AddNotificationEntry(SNotifyKey* pcRecord);  // 0x4A14D0
  void UpdatePlayer(const char* pcName, DWORD dwId, int iRank,
                    int iUnused);  // 0x4A1990
  // Store pcRecord in the data handler.
  void AddFileRecord(SNotifyKey* pcRecord,
                     int iUnused);  // 0x4A16C0 (name from its log text)
  // Set a listed player's state, telling the listener what changed.
#if AOA_VERSION >= AOA_2_8_2
  void SetPlayerState(DWORD dwId, const char* pcSquad, unsigned short usMinutes,
                      int iArena, DWORD dwRank);
#else
  void SetPlayerState(DWORD dwId, int iSquad, unsigned short usMinutes,
                      int iArena, DWORD dwRank);  // 0x4A1A30
#endif
  // Add an arena or change its entry.
  void SetGameServerInfo(
      struct SArenaInfo* psGameServer);  // 0x4A1AB0 (name from its log text)
  // Mark every record, or take one's mark off; PurgeFlagged drops the marked.
  void FlagRecords();             // 0x4A1B90
  bool UnflagRecord(DWORD dwId);  // 0x4A1BB0
  // Mark every arena; only while a listener is set.
  void FlagArenas();  // 0x4A15B0
  // Drop every arena marked m_bRemoved, telling the listener; only while one
  // listens.
  void PurgeFlaggedArenas();  // 0x4A15D0
  // Unlink and delete every record with m_bFlagged set, telling the listener.
  void PurgeFlagged();  // 0x4A1650

  // The listed record with that id, or NULL.
  SNotifyRecord* Find(int iId);  // 0x4A0BA0

  // The node of an arena, or NULL (always inlined).
  CLinkIDNode<struct SArenaInfo, unsigned int>* FindArenaNode(DWORD dwId) {
    for (CLinkIDNode<struct SArenaInfo, unsigned int>* pcNode =
             m_cArenas.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext)
      if (pcNode->m_pcItem->m_dwId == dwId) return pcNode;
    return NULL;
  }

  // Delete every record in the list.
  void ClearRecords() {
    while (m_psFirst) {
      SNotifyRecord* pNext = m_psFirst->m_psNext;
      delete m_psFirst;
      m_psFirst = pNext;
    }
  }

  SNotifyRecord* m_psFirst;                  // +0x00
  CLinkIDList<struct SArenaInfo> m_cArenas;  // +0x04
  CLinkIDNode<struct SArenaInfo, unsigned int>*
      m_pcNextArena;            // +0x14 where NextArena is
  CDataHandler* m_pcDataHdlr;   // +0x18
  int m_iFillIndex;             // +0x1C
  INotifyListener* m_pcNotify;  // +0x20 the station dialog, while it listens
};

#endif
