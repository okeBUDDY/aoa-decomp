#line 2 "D:\\dv\\aoa\\src\\AoADBaseCode\\AoA_MissionData.cpp"
// The mission file (0x4C9DA0-0x4CDE31).
// clang-format off: the headers need each other in this order
#include <setjmp.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include <memory.h>
#include "Str.hpp"
#include "LogFile.hpp"
#include "DataStream.hpp"
// clang-format on
#include "AoA_MissionData.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x4C9DA0
// ??0CMission@@QAE@PBD@Z
CMission::CMission(const char* pcName) {
  Clear();
  if (pcName) m_cName.Set(pcName);
}

// FUNCTION: AOA_2_8_0 0x4C9F10
// ??1CMission@@UAE@XZ
CMission::~CMission() {}

// FUNCTION: AOA_2_8_0 0x4CA010
// ??1SMissionTeam@@QAE@XZ
SMissionTeam::~SMissionTeam() {}

// FUNCTION: AOA_2_8_0 0x4CA090
// ?Write@CMission@@QAEXAAVCDataStream@@@Z
void CMission::Write(CDataStream& rcStream) {
  unsigned int i;
  unsigned int k;

  rcStream.Write((uint32)MISSION_DATAID);
  rcStream.Write((uint32)MISSION_VERSION);
  rcStream.Write(m_cName);
  rcStream.Write((uint32)m_dwMissionId);
  rcStream.WriteShort(m_sUnusedA);
  rcStream.WriteShort(m_sUnusedB);
  rcStream.Write(m_cUnusedText);
  rcStream.Write(m_cTeams.GetCount());
  for (i = 0u; i < m_cTeams.GetCount(); i++) {
    rcStream.Write(m_cTeams[i].m_cName);
    for (int j = 0; j < TEAM_LISTS; j++) {
      rcStream.Write(m_cTeams[i].m_acLists[j].GetCount());
      for (k = 0u; k < m_cTeams[i].m_acLists[j].GetCount(); k++)
        rcStream.Write(m_cTeams[i].m_acLists[j][k].m_cName);
    }
  }
  rcStream.Write(m_cGroups.GetCount());
  for (i = 0u; i < m_cGroups.GetCount(); i++) {
    rcStream.Write(m_cGroups.GetList()[i].m_cName);
    rcStream.Write(m_cGroups.GetList()[i].m_cTeam);
    rcStream.Write((uint32)m_cGroups.GetList()[i].m_dwUnused);
    rcStream.Write(m_cGroups.GetList()[i].m_cUnusedA);
    rcStream.Write(m_cGroups.GetList()[i].m_cRole);
    rcStream.Write((uint32)m_cGroups.GetList()[i].m_iType);
    rcStream.Write(m_cGroups.GetList()[i].m_cMembers.GetCount());
    for (k = 0u; k < m_cGroups.GetList()[i].m_cMembers.GetCount(); k++) {
      rcStream.Write(m_cGroups.GetList()[i].m_cMembers[k].m_cName);
      rcStream.Write(m_cGroups.GetList()[i].m_cMembers[k].m_cSquad);
      rcStream.Write(m_cGroups.GetList()[i].m_cMembers[k].m_cVessel);
      rcStream.Write(m_cGroups.GetList()[i].m_cMembers[k].m_cShipName);
    }
    rcStream.Write(m_cGroups.GetList()[i].m_cTitle);
    rcStream.Write(m_cGroups.GetList()[i].m_cBriefing);
    rcStream.Write(m_cGroups.GetList()[i].m_cUnusedB);
    rcStream.Write(m_cGroups.GetList()[i].m_cUnusedC);
    rcStream.Write(m_cGroups.GetList()[i].m_cGoals.GetCount());
    for (k = 0u; k < m_cGroups.GetList()[i].m_cGoals.GetCount(); k++) {
      rcStream.Write(m_cGroups.GetList()[i].m_cGoals[k].m_cName);
      rcStream.Write(m_cGroups.GetList()[i].m_cGoals[k].m_cOrder);
      rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwPriority);
      rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwGoalLimitA);
      rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwGoalLimitB);
      rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwUnusedA);
      rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwUnusedB);
    }
    rcStream.Write(m_cGroups.GetList()[i].m_cWaypoints.GetCount());
    for (k = 0u; k < m_cGroups.GetList()[i].m_cWaypoints.GetCount(); k++) {
      rcStream.Write(m_cGroups.GetList()[i].m_cWaypoints[k].m_cOrder);
      rcStream.Write(m_cGroups.GetList()[i].m_cWaypoints[k].m_cUnusedText);
      rcStream.WriteULong(m_cGroups.GetList()[i].m_cWaypoints[k].m_dwX);
      rcStream.WriteULong(m_cGroups.GetList()[i].m_cWaypoints[k].m_dwY);
      rcStream.WriteULong(m_cGroups.GetList()[i].m_cWaypoints[k].m_dwZ);
      rcStream.WriteULong(
          m_cGroups.GetList()[i].m_cWaypoints[k].m_dwUnusedSaved);
      rcStream.WriteULong(m_cGroups.GetList()[i].m_cWaypoints[k].m_dwSpeed);
      rcStream.WriteULong(m_cGroups.GetList()[i].m_cWaypoints[k].m_dwStop);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4CAE20
// ?Read@CMission@@QAEXAAVCDataStream@@@Z
void CMission::Read(CDataStream& rcStream) {
  Clear();
  uint32 uID;
  rcStream.Read(uID);
#line 399
  AOA_ASSERT(uID == MISSION_DATAID);
  uint32 uVersion;
  rcStream.Read(uVersion);
  if (VERSION_MAJOR(uVersion) == VERSION_MAJOR(MISSION_VERSION)) {
    rcStream.Read(m_cName);
    rcStream.Read((uint32&)m_dwMissionId);
    rcStream.ReadShort(m_sUnusedA);
    rcStream.ReadShort(m_sUnusedB);
    rcStream.Read(m_cUnusedText);
    uint32 uNum;
    uint32 uItems;
    rcStream.Read(uNum);
    // the teams, each with its lists of names
    m_cTeams.Empty();
    for (; uNum > 0u; uNum--) {
      SMissionTeam sTeam;
      rcStream.Read(sTeam.m_cName);
      for (int j = 0; j < TEAM_LISTS; j++) {
        rcStream.Read(uItems);
        for (; uItems > 0u; uItems--) {
          SMissionString sString;
          rcStream.Read(sString.m_cName);
          sTeam.m_acLists[j].Add(1u, &sString);
        }
      }
      m_cTeams.Add(1u, &sTeam);
    }
    // the groups: members, then goals, then waypoints
    uint32 uGroups;
    rcStream.Read(uGroups);
    for (; uGroups > 0u; uGroups--) {
      SMissionGroup sGroup;
      rcStream.Read(sGroup.m_cName);
      rcStream.Read(sGroup.m_cTeam);
      rcStream.Read((uint32&)sGroup.m_dwUnused);
      rcStream.Read(sGroup.m_cUnusedA);
      rcStream.Read(sGroup.m_cRole);
      rcStream.Read((uint32&)sGroup.m_iType);
      rcStream.Read(uItems);
      SMissionMember sMember;
      for (; uItems > 0u; uItems--) {
        rcStream.Read(sMember.m_cName);
        rcStream.Read(sMember.m_cSquad);
        rcStream.Read(sMember.m_cVessel);
        rcStream.Read(sMember.m_cShipName);
        sGroup.m_cMembers.Add(1u, &sMember);
      }
      rcStream.Read(sGroup.m_cTitle);
      rcStream.Read(sGroup.m_cBriefing);
      rcStream.Read(sGroup.m_cUnusedB);
      rcStream.Read(sGroup.m_cUnusedC);
      rcStream.Read(uItems);
      SMissionGoal sGoal;
      for (; uItems > 0u; uItems--) {
        memset(&sGoal, 0, sizeof(sGoal));
        rcStream.Read(sGoal.m_cName);
        rcStream.Read(sGoal.m_cOrder);
        rcStream.Read((uint32&)sGoal.m_dwPriority);
        rcStream.Read((uint32&)sGoal.m_dwGoalLimitA);
        rcStream.Read((uint32&)sGoal.m_dwGoalLimitB);
        rcStream.Read((uint32&)sGoal.m_dwUnusedA);
        rcStream.Read((uint32&)sGoal.m_dwUnusedB);
        sGroup.m_cGoals.Add(1u, &sGoal);
      }
      rcStream.Read(uItems);
      SMissionWaypoint sWaypoint;
      for (; uItems > 0u; uItems--) {
        rcStream.Read(sWaypoint.m_cOrder);
        rcStream.Read(sWaypoint.m_cUnusedText);
        rcStream.ReadULong(sWaypoint.m_dwX);
        rcStream.ReadULong(sWaypoint.m_dwY);
        rcStream.ReadULong(sWaypoint.m_dwZ);
        rcStream.ReadULong(sWaypoint.m_dwUnusedSaved);
        rcStream.ReadULong(sWaypoint.m_dwSpeed);
        rcStream.ReadULong(sWaypoint.m_dwStop);
        sGroup.m_cWaypoints.Add(1u, &sWaypoint);
      }
      m_cGroups.Add(1u, &sGroup);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4CBC50
// ?AddShip@CMission@@QAEXPAVCGameShip@@PBD@Z
void CMission::AddShip(CGameShip* pcShip, const char* pcGroup) {
  m_cShips.Add(pcShip);
  for (unsigned int i = 0u; i < m_cGroups.GetCount(); i++) {
    if (m_cGroups[i].m_cName.Compare(pcGroup, true)) {
      m_cGroups[i].m_cShips.Add(pcShip);
      return;
    }
  }
}

// Compiled from the headers (inlines, template members and deleting
// destructors).
// SYNTHETIC: AOA_2_8_0 0x4C9EF0
// ??_GCMission@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4CADA0
// ?WriteULong@CDataStream@@QAEXK@Z
// FUNCTION: AOA_2_8_0 0x4CB870
// ?ReadULong@CDataStream@@QAEXAAK@Z
// FUNCTION: AOA_2_8_0 0x4CB8F0
// ??0SMissionGroup@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4CB9B0
// ??1SMissionGroup@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4CBAE0
// ??1SMissionMember@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4CBB70
// ??1SMissionGoal@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x4CBBF0
// ??1SMissionWaypoint@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4CBD80
// ??1?$CVarArray@USMissionMember@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4CBDC0
// ??1?$CVarArray@USMissionGoal@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4CBE00
// ??1?$CVarArray@USMissionWaypoint@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4CBE80
// ??1?$CVarArray@USMissionTeam@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4CBED0
// ??1?$CVarArray@USMissionGroup@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4CBF20
// ??1?$CVarArray@USMissionUnusedEntry@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4CBF60
// ?Remove@?$CVarArray@USMissionMember@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4CC0E0
// ?Add@?$CVarArray@USMissionMember@@@@QAEIIPBUSMissionMember@@@Z
// TEMPLATE: AOA_2_8_0 0x4CC350
// ?Remove@?$CVarArray@USMissionGoal@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4CC510
// ?Add@?$CVarArray@USMissionGoal@@@@QAEIIPBUSMissionGoal@@@Z
// TEMPLATE: AOA_2_8_0 0x4CC840
// ?Remove@?$CVarArray@USMissionWaypoint@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4CC9E0
// ?Add@?$CVarArray@USMissionWaypoint@@@@QAEIIPBUSMissionWaypoint@@@Z
// TEMPLATE: AOA_2_8_0 0x4CCC80
// ?Add@?$CVarArray@USMissionString@@@@QAEIIPBUSMissionString@@@Z
// TEMPLATE: AOA_2_8_0 0x4CCE60
// ?Remove@?$CVarArray@USMissionTeam@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4CD050
// ?Add@?$CVarArray@USMissionTeam@@@@QAEIIPBUSMissionTeam@@@Z
// FUNCTION: AOA_2_8_0 0x4CD3B0
// ??0SMissionTeam@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4CD420
// ?Remove@?$CVarArray@USMissionGroup@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4CD6B0
// ?Add@?$CVarArray@USMissionGroup@@@@QAEIIPBUSMissionGroup@@@Z
// TEMPLATE: AOA_2_8_0 0x4CDA70
// ?Remove@?$CVarArray@USMissionUnusedEntry@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4CDB90
// ??4?$CVarArray@USMissionWaypoint@@@@QAEAAV0@ABV0@@Z
// TEMPLATE: AOA_2_8_0 0x4CDBF0
// ??4?$CVarArray@PAVCGameShip@@@@QAEAAV0@ABV0@@Z
// TEMPLATE: AOA_2_8_0 0x4CDD20
// ?Set@?$CVarArray@USMissionMember@@@@QAEXIPBUSMissionMember@@@Z
// TEMPLATE: AOA_2_8_0 0x4CDD80
// ?Set@?$CVarArray@USMissionGoal@@@@QAEXIPBUSMissionGoal@@@Z
// TEMPLATE: AOA_2_8_0 0x4CDDE0
// ?Set@?$CVarArray@USMissionWaypoint@@@@QAEXIPBUSMissionWaypoint@@@Z
