// AoAIncludeCode\AoA_Notify.cpp: station notify records (the station list's
// iterator fills these). Names are placeholders.
#ifndef AOA_NOTIFY_HPP
#define AOA_NOTIFY_HPP

#include "../UtilCode/Str.hpp"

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

    DWORD          m_dwType;         // +0x00
    DWORD          m_dwId;           // +0x04 matched by the lookup at 0x4a11b0
    CStr           m_cName;          // +0x08
    bool           m_bUnk14;         // +0x14
    int            m_iUnk18;         // +0x18 (-1 when empty)
    int            m_iUnk1c;         // +0x1c
    BYTE           m_bUnk20;         // +0x20
    unsigned short m_usUnk22;        // +0x22
    DWORD          m_dwUnk24;        // +0x24
    SNotifyRecord* m_pNext;          // +0x28
};

// UtilCode store the records are serialized in.
class CDataHdlr
{
public:
    // Entry iIndex as a new heap buffer (NULL past the end); its size goes to *puSize.
    char* GetEntry(int iIndex, unsigned int* puSize);    // 0x56b470
};

// The comm object's notify list (CClientComm::m_pSquadMgr). Name from the
// station dialog's log strings; the file is AoA_Notify.cpp.
class CSquadMgr
{
public:
    void RemoveListener(class CAOAStationDlg* pDlg);    // 0x4a0b60
    // Look a record up in the data handler by id.
    bool Fetch(SNotifyRecord* pcFillInfo, int iId);     // 0x4a0d20
    // Copy record iId into *pcFillInfo, from the list or else the data handler.
    bool GetRecord(SNotifyRecord* pcFillInfo, int iId); // 0x4a11b0
    // Read the next stored record (the first one when bRestart).
    bool FillNext(SNotifyRecord* pcFillRecord, bool bRestart);  // 0x4a1280
    struct SArenaInfo* FindArena(int iId);              // 0x4a1470

    SNotifyRecord* Find(int iId)
    {
        for (SNotifyRecord* p = m_pFirst; p; p = p->m_pNext)
            if (p->m_dwId == (DWORD)iId)
                return p;
        return NULL;
    }

    SNotifyRecord* m_pFirst;         // +0x00
    DWORD          m_adwUnk04[5];    // +0x04
    CDataHdlr*     m_pcDataHdlr;     // +0x18
    int            m_iFillIndex;     // +0x1c
};

#endif
