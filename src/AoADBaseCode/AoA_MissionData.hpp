// A mission: its groups of ships, their members and what they are after. Read
// from and written to a CDataStream. The log texts call it mission data
// (D:\\dv\\aoa\\src\\AoADBaseCode\\AoA_MissionData.cpp); most names are after
// what the mission Curt3 in scenarios.aoa holds.
#ifndef AOA_MISSIONDATA_HPP
#define AOA_MISSIONDATA_HPP

#include "Str.hpp"
#include "VarArray.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "Formation.hpp"
#endif

#define TEAM_LISTS 5

class CGameShip;
class CDataStream;

#define MISSION_DATAID 0x8155108Du
#define MISSION_VERSION 0x10001u

// A member of a group (0x30 bytes).
struct SMissionMember {
  CStr m_cName;      // +0x00
  CStr m_cSquad;     // +0x0C
  CStr m_cVessel;    // +0x18
  CStr m_cShipName;  // +0x24
};

struct SMissionGroup;

// Another group that a group watches, by name (0x78 bytes).
// The members called unused that Write saves are 0 or empty in the mission that
// comes with the game, and nothing reads them.
struct SMissionGoal {
  CStr m_cName;               // +0x00
  CStr m_cOrder;              // +0x0C "Attack" or "Defend"
  SMissionGroup* m_psTarget;  // +0x18 the group with that name
  bool m_bLookedUp;           // +0x1C
  bool m_bUnused;             // +0x1D
  float m_fDamage;            // +0x20 sum of the target's damage levels
  char m_acUnused[0x40];      // +0x24
  DWORD m_dwPriority;         // +0x64 100 for "Attack", 50 for "Defend"
  DWORD m_dwGoalLimitA;       // +0x68
  DWORD m_dwGoalLimitB;       // +0x6C
  DWORD m_dwUnusedA;          // +0x70
  DWORD m_dwUnusedB;          // +0x74
};

// A point that a group flies to (0x3C bytes).
struct SMissionWaypoint {
  CStr m_cOrder;          // +0x00 "Idle At", "Patrol To" or "Escort To"
  CStr m_cTargetGroup;    // +0x0C the group to fly to instead of a point
  DWORD m_dwX;            // +0x18 signed
  DWORD m_dwY;            // +0x1C
  DWORD m_dwZ;            // +0x20
  DWORD m_dwUnusedSaved;  // +0x24
  DWORD m_dwSpeed;        // +0x28 0: as fast as it can
  DWORD m_dwStop;         // +0x2C 0: it flies on without slowing down
  DWORD m_dwUnused;       // +0x30 these three are not in the file
  // +0x34 how near the ship has to come
  float m_fSwitchDist;
  float m_fLastDist;  // +0x38
};

enum {
  MISSIONGROUP_PLAYERS = 0,
  MISSIONGROUP_SQUAD = 1,
  MISSIONGROUP_BOTS = 2
};

// A group of ships (0xC0 bytes).
struct SMissionGroup {
  SMissionGroup() { m_pcLeader = NULL; }
#if AOA_VERSION >= AOA_2_9_2
  const char* GetName() const { return m_cName.Str(); }
  unsigned int GetWaypointCount() const { return m_cWaypoints.GetCount(); }
#endif
  CStr m_cName;                              // +0x00
  CStr m_cTeam;                              // +0x0C
  CStr m_cUnusedA;                           // +0x18 "none"
  CStr m_cRole;                              // +0x24 "Air Superiority"
  DWORD m_dwUnused;                          // +0x30
  int m_iType;                               // +0x34 MISSIONGROUP_*
  DWORD m_dwId;                              // +0x38 not in the file
  CStr m_cTitle;                             // +0x3C of the briefing
  CStr m_cBriefing;                          // +0x48
  CStr m_cUnusedB;                           // +0x54
  CStr m_cUnusedC;                           // +0x60
  CVarArray<SMissionMember> m_cMembers;      // +0x6C who flies in it
  CVarArray<SMissionGoal> m_cGoals;          // +0x80
  CVarArray<SMissionWaypoint> m_cWaypoints;  // +0x94
#if AOA_VERSION >= AOA_2_9_2
  CFormation m_cFormation;  // +0xA8 how its ships fly
#endif
  CVarArray<CGameShip*> m_cShips;  // +0xA8
  CGameShip* m_pcLeader;           // +0xBC
};

struct SMissionString {
  CStr m_cName;  // +0x00
};

// A team of the mission and five lists of other teams, probably one per
// disposition; only the first is filled in the mission that comes with the
// game, with the enemy (0x84 bytes).
struct SMissionTeam {
  ~SMissionTeam();                                  // 0x4CA010
  CStr m_cName;                                     // +0x00
  CVarArray<SMissionString> m_acLists[TEAM_LISTS];  // +0x0C
  CVarArray<CGameShip*> m_cUnused;                  // +0x70 not in the file
};

// 0x18 bytes; not in the file.
struct SMissionUnusedEntry {
  DWORD m_dwUnusedA;  // +0x00
  DWORD m_dwUnusedB;  // +0x04
  DWORD m_dwUnusedC;  // +0x08
  CStr m_cUnused;     // +0x0C
};

// VTABLE: AOA_2_8_0 0x59DF28
class CMission {
 public:
  CMission(const char* pcName);       // 0x4C9DA0
  virtual ~CMission();                // 0x4C9F10
  void Read(CDataStream& rcStream);   // 0x4CAE20
  void Write(CDataStream& rcStream);  // 0x4CA090
  // Puts pcShip in the mission and in its group pcGroup.
  void AddShip(CGameShip* pcShip, const char* pcGroup);  // 0x4CBC50
#if AOA_VERSION >= AOA_2_9_2
  const char* GetName() const { return m_cName.Str(); }
  unsigned int GetGroupCount() const { return m_cGroups.GetCount(); }
  SMissionGroup* FindGroup(const char* pcName);  // AOA_2_9_2 0x4C91E0
  // takes the ship out of the mission and its group; the group's leader is
  // then the next ship
  void RemoveShip(CGameShip* pcShip);  // AOA_2_9_2 0x4CA300
#endif
  void Clear() {
    m_dwMissionId = 0u;
    m_cName.Set("");
    m_dwMissionId = 0u;
    m_sUnusedA = 1;
    m_sUnusedB = 1;
    m_cUnusedA = "";
    m_cUnusedB = "";
    m_cUnusedText = "";
#if AOA_VERSION >= AOA_2_9_2
    m_cUnusedD = "";
    m_cUnusedE = "";
#endif
    m_cTeams.Empty();
    m_cGroups.Empty();
    m_cShips.Empty();
  }

  CVarArray<CGameShip*> m_cShips;  // +0x04
  CStr m_cName;                    // +0x18
  DWORD m_dwMissionId;             // +0x24
  short m_sUnusedA;                // +0x28
  short m_sUnusedB;                // +0x2A
  CStr m_cUnusedA;                 // +0x2C
  CStr m_cUnusedB;                 // +0x38
  CStr m_cUnusedText;              // +0x44
  CStr m_cUnusedC;                 // +0x50
#if AOA_VERSION >= AOA_2_9_2
  CStr m_cUnusedD;  // +0x5C
  CStr m_cUnusedE;  // +0x68
#endif
  CVarArray<SMissionTeam> m_cTeams;              // +0x5C
  CVarArray<SMissionGroup> m_cGroups;            // +0x70
  CVarArray<SMissionUnusedEntry> m_cUnusedList;  // +0x84
};

#endif
