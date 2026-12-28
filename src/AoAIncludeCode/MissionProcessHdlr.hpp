// MissionProcessHdlr.hpp: the missions that run (new in 2.9.2; before,
// CAOAWorld held one).
#ifndef MISSIONPROCESSHDLR_HPP
#define MISSIONPROCESSHDLR_HPP

#include "AoA_MissionData.hpp"
#include "WinTypes.hpp"

#if AOA_VERSION >= AOA_2_9_2
#define MAX_MISSION_RUNS 100

class CAutoPilot;
class CGameShip;

// One mission that is loaded.
struct SMissionRun {
  SMissionRun() {
    m_bRunning = false;
    m_dwTime = 0u;
    m_pcMission = NULL;
  }
  ~SMissionRun() { delete m_pcMission; }

  bool m_bRunning;        // +0x0 its ships follow their waypoints
  DWORD m_dwTime;         // +0x4 ms that it has run
  CMission* m_pcMission;  // +0x8
};

// Puts the own ship in a group of a mission, as the server sends it.
struct SEnterMissionGroup {
  enum { ceNameLen = 0x20 };
  char m_szMission[ceNameLen];  // +0x00
  char m_szGroup[ceNameLen];    // +0x20
  DWORD m_dwUnused;             // +0x40
  float m_fX;                   // +0x44 where the ship starts
  float m_fY;
  float m_fZ;
};

class CMissionProcessHdlr {
 public:
  CMissionProcessHdlr();
  ~CMissionProcessHdlr();
  void Update();
  // A client asks the server for the mission, the server loads it from the
  // scenarios.
  bool LoadNamedMission(const char* pcName);
  // A mission that the server sent.
  bool ReceiveMission(const char* pcData, unsigned int uSize);
  // Takes the mission over.
  bool LoadMission(CMission* pcMission);
  void UnloadMission(const char* pcName);
  void EnterMissionGroup(const SEnterMissionGroup* psEnter);
  // The ship leaves the game.
  void RemoveShip(CGameShip* pcShip);

 private:
  void ShowArrivalMessages();
  void ProceedOnCourse(CAutoPilot* pcPilot, SMissionWaypoint* psWaypoint,
                       CMission* pcMission);
  void UpdateShip(CMission* pcMission, CGameShip* pcShip);
  void LoadMissionGroupObjectMembers(SMissionGroup* psGroup,
                                     CMission* pcMission);

  SMissionRun* m_apsRuns[MAX_MISSION_RUNS];  // +0x000
  DWORD m_dwNextUpdate;                      // +0x190

 public:
  int m_iBriefingTime;  // +0x194 -1 before the scene sets the time of the start

 private:
  char* m_pcUnused;  // +0x198
};

extern CMissionProcessHdlr* g_pcMissionHdlr;  // 0x5E6DF4 of 2.9.2
#endif

#endif
