// AoAIncludeCode\AoA_Notify.cpp: station notify records (the station list's
// iterator fills these). Names are placeholders.
#ifndef AOA_NOTIFY_HPP
#define AOA_NOTIFY_HPP

#include "../UtilCode/Str.hpp"
#include "../UtilCode/LinkList.hpp"

class CDataStream;

// One station notify entry (a player in the lobby list). Kept in a singly
// linked list by CSquadMgr.
struct SNotifyRecord                 // 0x2c bytes
{
    SNotifyRecord();                 // 0x4a0560
    void Read(CDataStream& rcStream);    // 0x4a05b0
    // Reset the fields a freshly filled record must not carry over.
    void ClearState()
    {
        m_bUnk20 = 0;
        m_pNext = NULL;
        m_iUnk18 = -1;
        m_usUnk22 = 0;
        m_iUnk1c = 0;
    }

    DWORD GetId() const { return m_dwId; }
    DWORD          m_dwType;         // +0x00
    DWORD          m_dwId;           // +0x04 matched by the lookup at 0x4a11b0
    CStr           m_cName;          // +0x08
    BYTE           m_bRank;          // +0x14 squad rank, from SNotifyKey::m_bRank
    int            m_iUnk18;         // +0x18 (-1 when empty)
    int            m_iUnk1c;         // +0x1c
    BYTE           m_bUnk20;         // +0x20
    unsigned short m_usUnk22;        // +0x22
    DWORD          m_dwUnk24;        // +0x24
    SNotifyRecord* m_pNext;          // +0x28
};

// The leading fields of a record, as the comm code fills them before handing
// them to CSquadMgr (0x4a14d0). Placeholder name; its ctor leaves m_bRank alone.
struct SNotifyKey
{
    SNotifyKey();                    // 0x4a0590
    DWORD GetId() const { return m_dwId; }

    DWORD          m_dwType;         // +0x00
    DWORD          m_dwId;           // +0x04
    CStr           m_cName;          // +0x08
    BYTE           m_bRank;          // +0x14 the player's squad rank (ESquadRank)
};

// An entry of a CDataHdlr's directory. Placeholder.
struct SDataEntry                    // 0x118 bytes
{
    char  m_acName[0x118];           // +0x00 (the rest is not known)
};

// UtilCode store the records are serialized in.
class CDataHdlr                      // 0x178 bytes
{
public:
    CDataHdlr(const char* pcFile, int iArg);            // 0x56a980
    ~CDataHdlr();                                       // 0x56aa60
    // Create the file when it could not be opened.
    void Create(const char* pcFile, int iArg);          // 0x56b320
    // The entry called pcName as a new heap buffer (NULL if there is none).
    char* GetEntry(const char* pcName, unsigned int* puSize);   // 0x56b590
    WORD  GetEntryCrc(const char* pcName);              // 0x56b880 (placeholder name)
    // Entry iIndex as a new heap buffer (NULL past the end); its size goes to *puSize.
    char* GetEntry(int iIndex, unsigned int* puSize);    // 0x56b470

    // The directory entry of entry iIndex; false past the end.
    bool  GetEntryInfo(WORD usIndex, struct SDataEntry* psEntry);   // 0x56aad0 (placeholder name)
    bool  WriteRecord(const char* pcName, const void* pvData, int iCount, unsigned int uSize,
                      int iArg5, int iArg6);        // 0x56ac00
    bool  Commit(const char* pcName, int iArg);     // 0x56b940 (placeholder name)

    BYTE  m_abUnk00[0xe];
    bool  m_bOpen;                   // +0x0e
    BYTE  m_abUnk0f[0x64 - 0xf];
    WORD  m_usEntries;               // +0x64
    struct SDataEntry* m_pasEntries; // +0x68
    BYTE  m_abUnk6c[4];
    char  m_acFile[0x178 - 0x70];    // +0x70 the data file's name
};

// An item CSquadMgr tells its listener about. Only the id is known.
struct SSquadItem
{
    DWORD m_dwId;                    // +0x00
    BYTE  m_abUnk04[0x3c];
    bool  m_bRemoved;                // +0x40 PurgeFlaggedItems drops these (placeholder name)
};

// What CSquadMgr tells its listener (the station dialog's first base).
// Placeholder names apart from AddPlayer.
class __declspec(novtable) ISquadNotify
{
public:
    virtual void AddPlayer(SNotifyRecord* pPlayer, int iIndex);     // slot 0
    virtual void RemovePlayer(DWORD dwId);                          // slot 1
    virtual void ClearPlayers();                                    // slot 2
    // An arena's entry changed (id 0: only the total player count).
    virtual void OnArenaUpdate(struct SArenaInfo* pcArena, int iArg);  // slot 3
    virtual void RemoveItem(struct SSquadItem* pcItem);                        // slot 4
    virtual void RefreshSquadCombos();                              // slot 5
    virtual void OnSquadListChanged();                              // slot 6
    // A block of data from the station; type 6 is the squad messages of the day.
    virtual void OnDataReceived(int iArg, const void* pvData, unsigned int uSize, int iType);   // slot 7
};

// The comm object's notify list (CClientComm::m_pSquadMgr). Name from the
// station dialog's log strings; the file is AoA_Notify.cpp.
class CSquadMgr
{
public:
    CSquadMgr();                                        // 0x4a08e0
    ~CSquadMgr();                                       // 0x4a0910
    // Open the record store (log name CAOANotify::Init).
    void Init(const char* pcFile);                      // 0x4a0bc0
    void SetNotify(ISquadNotify* pcNotify);     // 0x4a0b20
    void RemoveListener(ISquadNotify* pcNotify);    // 0x4a0b60
    // Look a record up in the data handler by id.
    bool Fetch(SNotifyRecord* pcFillInfo, int iId);     // 0x4a0d20
    // Copy record iId into *pcFillInfo, from the list or else the data handler.
    bool GetRecord(SNotifyRecord* pcFillInfo, int iId); // 0x4a11b0
    // Read the next stored record (the first one when bRestart).
    bool FillNext(SNotifyRecord* pcFillRecord, bool bRestart);  // 0x4a1280
    // The next arena entry (the first one when bRestart; placeholder name).
    struct SArenaInfo* NextArena(bool bRestart);        // 0x4a1450
    struct SArenaInfo* FindArena(int iId);              // 0x4a1470
    int GetTotalPlayers();                              // 0x4a14a0 (placeholder name)
    // Look a player up by id (placeholder name).
    bool FindPlayer(SNotifyKey* pcKey, DWORD dwId);     // 0x4a0f50
    // Add a record for pcRecord at the head of the list (log name
    // CAOANotify::AddNotificationEntry); an existing one for its id is returned.
    SNotifyRecord* AddNotificationEntry(SNotifyKey* pcRecord);     // 0x4a14d0
    void UpdatePlayer(const char* pcName, DWORD dwId, int iRank, int iArg);    // 0x4a1990 (placeholder name)
    // Drop every item marked m_bRemoved, telling the listener; only while one listens.
    void PurgeFlaggedItems();                           // 0x4a15d0 (placeholder name)
    // Unlink and delete every record with m_bUnk20 set, telling the listener.
    void PurgeFlagged();                                // 0x4a1650 (placeholder name)

    // Inline; the out-of-line copy is 0x4a0ba0.
    SNotifyRecord* Find(int iId)
    {
        for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
            if (p->m_dwId == (DWORD)iId)
                return p;
        return NULL;
    }

    // Delete every record in the list.
    void ClearRecords()
    {
        while (m_pFirst)
        {
            SNotifyRecord* pNext = m_pFirst->m_pNext;
            delete m_pFirst;
            m_pFirst = pNext;
        }
    }

    SNotifyRecord* m_pFirst;         // +0x00
    CLinkIDList<struct SSquadItem> m_cItems;  // +0x04 items the listener is told about (type unknown)
    DWORD          m_dwUnk14;        // +0x14
    CDataHdlr*     m_pcDataHdlr;     // +0x18
    int            m_iFillIndex;     // +0x1c
    ISquadNotify*  m_pcNotify;       // +0x20 the station dialog, while it listens
};

#endif
