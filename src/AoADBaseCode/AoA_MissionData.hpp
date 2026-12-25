// A mission: its groups of ships, their members and what they are after. Read from
// and written to a CDataStream. The log texts call it mission data
// (D:\\dv\\aoa\\src\\AoADBaseCode\\AoA_MissionData.cpp); most names here are placeholders.
#ifndef AOA_MISSIONDATA_HPP
#define AOA_MISSIONDATA_HPP

#include "../UtilCode/Str.hpp"
#include "../UtilCode/VarArray.hpp"

class CGameShip;
class CDataStream;

#define MISSION_DATAID 0x8155108d
#define MISSION_VERSION 0x10001

struct SMissionString
{
    CStr m_cName;                               // +0x00
};

// A named record with five lists of strings (0x84 bytes).
struct SMissionLists
{
    CStr            m_cName;                    // +0x00
    CVarArray<SMissionString> m_acLists[5];               // +0x0c
    CVarArray<CGameShip*> m_cUnk70;             // +0x70 not in the file
};

// A member of a group (0x30 bytes).
struct SMissionMember
{
    CStr m_cName;                               // +0x00
    CStr m_cUnk0c;                              // +0x0c
    CStr m_cUnk18;                              // +0x18
    CStr m_cUnk24;                              // +0x24
};

struct SMissionGroup;

// Another group that a group watches, by name (0x78 bytes).
struct SMissionGoal
{
    CStr           m_cName;                     // +0x00
    CStr           m_cUnk0c;                    // +0x0c
    SMissionGroup* m_psTarget;                  // +0x18 the group with that name
    bool           m_bLookedUp;                 // +0x1c
    bool           m_bUnk1d;                    // +0x1d
    float          m_fDamage;                   // +0x20 sum of the target's damage levels
    char           m_acUnk24[0x40];             // +0x24
    DWORD          m_dwUnk64;                   // +0x64
    DWORD          m_dwUnk68;                   // +0x68
    DWORD          m_dwUnk6c;                   // +0x6c
    DWORD          m_dwUnk70;                   // +0x70
    DWORD          m_dwUnk74;                   // +0x74
};

// A point that a group flies to (0x3c bytes).
struct SMissionUnk94
{
    CStr  m_cName;                              // +0x00
    CStr  m_cUnk0c;                             // +0x0c
    DWORD m_dwX;                                // +0x18 signed
    DWORD m_dwY;                                // +0x1c
    DWORD m_dwZ;                                // +0x20
    DWORD m_dwUnk24;                            // +0x24
    DWORD m_dwSpeed;                            // +0x28 0: as fast as it can
    DWORD m_dwUnk2c;                            // +0x2c
    DWORD m_dwUnk30;                            // +0x30 these three are not in the file
    float m_fSwitchDist;                        // +0x34 how near the ship has to come (placeholder name)
    float m_fLastDist;                          // +0x38
};

enum { MISSIONGROUP_PLAYERS = 0, MISSIONGROUP_SQUAD = 1, MISSIONGROUP_BOTS = 2 };

// A group of ships (0xc0 bytes).
struct SMissionGroup
{
    SMissionGroup() { m_pcLeader = NULL; }
    // (placeholder name) one inline level more than CStr's own assignment
    static void CopyText(CStr& rcTo, const CStr& rcFrom) { rcTo = rcFrom; }
    int GetType() const { return m_iType; }
    SMissionGroup& operator=(const SMissionGroup& rcOther)
    {
        CopyText(m_cName, rcOther.m_cName);
        CopyText(m_cTeam, rcOther.m_cTeam);
        CopyText(m_cUnk18, rcOther.m_cUnk18);
        CopyText(m_cUnk24, rcOther.m_cUnk24);
        m_dwUnk30 = rcOther.m_dwUnk30;
        m_iType = rcOther.GetType();
        m_dwUnk38 = rcOther.m_dwUnk38;
        CopyText(m_cUnk3c, rcOther.m_cUnk3c);
        CopyText(m_cUnk48, rcOther.m_cUnk48);
        CopyText(m_cUnk54, rcOther.m_cUnk54);
        CopyText(m_cUnk60, rcOther.m_cUnk60);
        m_cMembers = rcOther.m_cMembers;
        m_cGoals = rcOther.m_cGoals;
        m_cUnk94 = rcOther.m_cUnk94;
        m_cShips = rcOther.m_cShips;
        m_pcLeader = rcOther.m_pcLeader;
        return *this;
    }

    CStr                     m_cName;           // +0x00
    CStr                     m_cTeam;           // +0x0c
    CStr                     m_cUnk18;          // +0x18
    CStr                     m_cUnk24;          // +0x24
    DWORD                    m_dwUnk30;         // +0x30
    int                      m_iType;           // +0x34 MISSIONGROUP_*
    DWORD                    m_dwUnk38;         // +0x38 not in the file
    CStr                     m_cUnk3c;          // +0x3c
    CStr                     m_cUnk48;          // +0x48
    CStr                     m_cUnk54;          // +0x54
    CStr                     m_cUnk60;          // +0x60
    CVarArray<SMissionMember> m_cMembers;       // +0x6c who flies in it
    CVarArray<SMissionGoal>  m_cGoals;          // +0x80
    CVarArray<SMissionUnk94> m_cUnk94;          // +0x94
    CVarArray<CGameShip*>    m_cShips;          // +0xa8
    CGameShip*               m_pcLeader;        // +0xbc (placeholder name)
};

// 0x18 bytes; not in the file.
struct SMissionUnk84
{
    DWORD m_dwUnk00;                            // +0x00
    DWORD m_dwUnk04;                            // +0x04
    DWORD m_dwUnk08;                            // +0x08
    CStr  m_cUnk0c;                             // +0x0c
};

class CMission
{
public:
    CMission(const char* pcName);               // 0x4c9da0
    virtual ~CMission();                        // 0x4c9f10
    void Read(CDataStream& rcStream);           // 0x4cae20
    void Write(CDataStream& rcStream);          // 0x4ca090
    // Puts pcShip in the mission and in its group pcGroup (placeholder name).
    void AddShip(CGameShip* pcShip, const char* pcGroup);   // 0x4cbc50
    void Clear()
    {
        m_dwUnk24 = 0;
        m_cName.Set("");
        m_dwUnk24 = 0;
        m_sUnk28 = 1;
        m_sUnk2a = 1;
        m_cUnk2c = "";
        m_cUnk38 = "";
        m_cUnk44 = "";
        m_cLists.Empty();
        m_cGroups.Empty();
        m_cShips.Empty();
    }

    CVarArray<CGameShip*>    m_cShips;          // +0x04
    CStr                     m_cName;           // +0x18
    DWORD                    m_dwUnk24;         // +0x24
    short                    m_sUnk28;          // +0x28
    short                    m_sUnk2a;          // +0x2a
    CStr                     m_cUnk2c;          // +0x2c
    CStr                     m_cUnk38;          // +0x38
    CStr                     m_cUnk44;          // +0x44
    CStr                     m_cUnk50;          // +0x50
    CVarArray<SMissionLists> m_cLists;          // +0x5c
    CVarArray<SMissionGroup> m_cGroups;         // +0x70
    CVarArray<SMissionUnk84> m_cUnk84;          // +0x84
};

#endif
