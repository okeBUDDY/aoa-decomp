// Whom a chat line goes to or comes from: teams, squads, dispositions and
// players, each optional, or a command, everybody, the system or a player on the
// station (0x4c2520-0x4c2f01). The original's names are unknown.
#ifndef TARGETFILTER_HPP
#define TARGETFILTER_HPP

#include "Str.hpp"
#include "VarArray.hpp"

// What CTargetFilter::IsSame compares.
enum
{
    FILTER_TEAMS   = 0x01,
    FILTER_SQUADS  = 0x02,
    FILTER_DISPS   = 0x04,
    FILTER_PLAYERS = 0x08,
    FILTER_COMMAND = 0x10,
    FILTER_ALL     = 0x20,
    FILTER_SYSTEM  = 0x40
};

class CTargetFilter
{
public:
    CTargetFilter();                                    // 0x4c2520
    void Clear();                                       // 0x4c2590
    void operator=(const CTargetFilter& rcOther);       // 0x4c2600
    bool HasConditions(int iCount);                     // 0x4c26e0
    bool IsSame(const CTargetFilter* pcOther, BYTE byWhat); // 0x4c2710
    void SetAll(bool bOn);                              // 0x4c28e0
    void SetCommand(bool bOn);                          // 0x4c2900
    void SetSystem(bool bOn);                           // 0x4c2920
    void SetStation(bool bOn);                          // 0x4c2940
    void AddTeamTag(DWORD dwTag);                       // 0x4c2960
    void AddSquad(const CStr& rcName);                  // 0x4c2a90
    void AddDisp(DWORD dwDisp);                         // 0x4c2b70
    void AddPlayerId(DWORD dwNetId);                    // 0x4c2cb0
    bool HasPlayerId(DWORD dwNetId);                    // 0x4c2de0
    bool HasTeamTag(DWORD dwTag);                       // 0x4c2e20
    bool HasSquad(const char* pcName);                  // 0x4c2e50
    bool HasDisp(DWORD dwDisp);                         // 0x4c2ed0

    bool IsTeamsOn() const { return m_bTeams; }
    bool IsSquadsOn() const { return m_bSquads; }
    bool IsDispsOn() const { return m_bDisps; }
    bool IsPlayersOn() const { return m_bPlayers; }
    bool IsCommandOn() const { return m_bCommand; }
    bool IsAllOn() const { return m_bAll; }
    bool IsSystemOn() const { return m_bSystem; }
    bool IsStationOn() const { return m_bStation; }

    union
    {
        DWORD m_dwFlags;                // +0x00
        struct
        {
            DWORD m_bTeams   : 1;        // the lists that are in use
            DWORD m_bSquads  : 1;
            DWORD m_bDisps   : 1;
            DWORD m_bPlayers : 1;
            DWORD m_bCommand : 1;
            DWORD m_bAll     : 1;
            DWORD m_bSystem  : 1;
            DWORD m_bStation : 1;
        };
    };
    CStr             m_cStationFrom;    // +0x04 the sender, for m_bStation
    CVarArray<DWORD> m_cTeamTags;       // +0x10
    CVarArray<CStr>  m_cSquads;         // +0x24
    CVarArray<DWORD> m_cDisps;          // +0x38
    CVarArray<DWORD> m_cPlayerIds;      // +0x4c
};

#endif
