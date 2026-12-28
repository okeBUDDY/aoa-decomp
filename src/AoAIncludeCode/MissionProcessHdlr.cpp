// MissionProcessHdlr.cpp: loads missions, puts their ships in the game and lets
// them follow their waypoints (new in 2.9.2).
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // its operator delete throws nothing
#endif
// clang-format off: the headers need each other in this order
#include "WinTypes.hpp"
#include "Str.hpp"
#include "AoAScene.h"
#include "AoAGame.h"
#include "TerrainNames.hpp"
#include "AoAClient.h"
#include "ChatListener.h"
#include "ClientComm.h"
#include "AutoPilot.hpp"
#include "AoA_GameInfoDisp.hpp"
#include "DataStream.hpp"
#include "GfxObj.hpp"
#include "TargetFilter.hpp"
#include "Timer.hpp"
#include "MissionProcessHdlr.hpp"
// clang-format on

#if AOA_VERSION >= AOA_2_9_2
#define MISSION_UPDATE_TIME 500u  // ms
#define NO_ARRIVAL -1
#define BRIEFING_LEN 64000
#define START_TEXT_LEN 0x400
#define JOIN_TEXT_LEN 128
#define WAYPOINT_FULL_SPEED 64000  // for a waypoint without a speed
#define WAYPOINT_RANGE 5000.0f     // near enough to go on to the next one
#define FOLLOW_DIST_LENGTHS 5.0f   // behind another group, in ship's lengths
#define WINGMAN_SPEED_FACTOR 1.1f  // of the leader's, to catch up
#define BOT_MAX_SPEED 800u
// ms after the arrival, until when each message may come
#define ARRIVAL_QUIET_TIME 2000
#define ARRIVAL_ARMED_TIME 6000
#define ARRIVAL_WATCH_TIME 7000
#define ARRIVAL_ENGAGE_TIME 10000
#define MAX_ARRIVAL_MESSAGES 100

#define MISSION_ARRIVAL_TEXT                                                \
  " You have arrived at a deep-space outpost, part of a small but capable " \
  "escort to a resupply convoy.\n\n"                                        \
  "Upon arriving you have discovered the local mining fascility under "     \
  "XXX-Cartel control and have been ordered to immediately warp out and "   \
  "leave the supplies tugs behind\n\n"                                      \
  "Objectives: secure area, eliminating the ZCVS and her compliment. "

// FUNCTION: AOA_2_9_2 0x4BEC80
// ??0CMissionProcessHdlr@@QAE@XZ
CMissionProcessHdlr::CMissionProcessHdlr() {
  m_iBriefingTime = NO_ARRIVAL;
  memset(m_apsRuns, 0, sizeof(m_apsRuns));
  m_dwNextUpdate = 0u;
  m_pcUnused = NULL;
}

// FUNCTION: AOA_2_9_2 0x4BECB0
// ??1CMissionProcessHdlr@@QAE@XZ
CMissionProcessHdlr::~CMissionProcessHdlr() {
  for (int i = 0; i < MAX_MISSION_RUNS; i++) delete m_apsRuns[i];
  delete m_pcUnused;
}

// FUNCTION: AOA_2_9_2 0x4BED00
// ?ShowArrivalMessages@CMissionProcessHdlr@@AAEXXZ
void CMissionProcessHdlr::ShowArrivalMessages() {
  static bool s_bFirst = true;
  static bool s_abShown[MAX_ARRIVAL_MESSAGES];
  CGameInfoDisp* pcWin = g_pcScene->m_pcTextPages;
  CStr cText;
  if (s_bFirst) {
    memset(s_abShown, 0, sizeof(s_abShown));
    s_bFirst = false;
    char* pcText = new char[BRIEFING_LEN];
    strcpy(pcText, "PRESS F1 TO TOGGLE THIS SCREEN \n\n");
    strcat(pcText, MISSION_ARRIVAL_TEXT);
    pcWin->SetPageText(pcText, CGameInfoDisp::cePageBriefing);
    delete[] pcText;
    pcWin->SetVisible(true);
    pcWin->ShowPage(CGameInfoDisp::cePageBriefing);
  }
  if (m_iBriefingTime < 0) return;
  int iTime = CTimer::m_dwNow - m_iBriefingTime;
  if (iTime < ARRIVAL_QUIET_TIME) return;
  if (iTime < ARRIVAL_ARMED_TIME && !s_abShown[0]) {
    s_abShown[0] = true;
    cText.Format("All weapon systems armed");
    g_pcScene->MessageFrom(g_pcWorld->m_acSelf[1].m_dwNetId, NULL,
                           cText.m_pcStr);
  } else if (iTime < ARRIVAL_WATCH_TIME && !s_abShown[1]) {
    s_abShown[1] = true;
    cText.Format("Watch for re-enforcements!!");
    g_pcScene->MessageFrom(g_pcWorld->m_acSelf[1].m_dwNetId, NULL,
                           cText.m_pcStr);
  } else if (iTime < ARRIVAL_ENGAGE_TIME && !s_abShown[2]) {
    s_abShown[2] = true;
    cText.Format("You are cleared to engage, repeat: CLEARED TO ENGAGE!!");
    g_pcScene->MessageFrom(g_pcWorld->m_acSelf[1].m_dwNetId, NULL,
                           cText.m_pcStr);
  }
}

// FUNCTION: AOA_2_9_2 0x4BEF10
// ?Update@CMissionProcessHdlr@@QAEXXZ
void CMissionProcessHdlr::Update() {
  ShowArrivalMessages();
  if (CTimer::m_dwNow < m_dwNextUpdate) return;
  m_dwNextUpdate = CTimer::m_dwNow + MISSION_UPDATE_TIME;
  for (int i = 0; i < MAX_MISSION_RUNS; i++) {
    if (!m_apsRuns[i] || !m_apsRuns[i]->m_bRunning) continue;
    CMission* pcMission = m_apsRuns[i]->m_pcMission;
    if (!pcMission) {
      g_cLog.Printf("PANIC - mission exists without data");
      delete[] m_apsRuns[i];
      m_apsRuns[i] = NULL;
      continue;
    }
    m_apsRuns[i]->m_dwTime += MISSION_UPDATE_TIME;
    for (int j = 0; j < (int)pcMission->m_cShips.GetCount(); j++)
      UpdateShip(pcMission, pcMission->m_cShips.m_pacList[j]);
  }
}

// FUNCTION: AOA_2_9_2 0x4BEFE0
// ?LoadNamedMission@CMissionProcessHdlr@@QAE_NPBD@Z
bool CMissionProcessHdlr::LoadNamedMission(const char* pcName) {
  CScenarioHdlr* pcMissions = g_pcWorld->m_pcMissions;
  if (!pcMissions)
    g_cLog.Printf(
        "PANIC- CMissionProcessHdlr::LoadNamedMission no scenario Handler");
  if (!g_pcWorld->IsServer()) {
    // the original names no number
    g_cLog.Printf("CLIENT- Loading mission [%s] as [%d]", pcName);
    g_pcComm->SendRequestTCPData(pcName, 0, JOB_MISSION, 0);
    return true;
  }
  CMission* pcMission = new CMission(0);
  if (!pcMissions->GetScenario(pcName, pcMission)) {
    g_cLog.Printf("CMissionProcessHdlr::LoadNamedMission [%s] not found",
                  pcName);
    delete pcMission;
    return false;
  }
  return LoadMission(pcMission);
}

// FUNCTION: AOA_2_9_2 0x4BF0F0
// ?ReceiveMission@CMissionProcessHdlr@@QAE_NPBDI@Z
bool CMissionProcessHdlr::ReceiveMission(const char* pcData,
                                         unsigned int uSize) {
  if (pcData && uSize) {
    CMission* pcMission = new CMission(0);
    char* pcBuffer = new char[uSize];
    memcpy(pcBuffer, pcData, uSize);
    CDataStream cStream(0u);
    cStream.SetBuffer(pcBuffer, uSize);
    pcMission->Read(cStream);
    g_cLog.Printf("CMissionProcessHdlr::ReceiveMission [%s]",
                  pcMission->m_cName.Str());
    return LoadMission(pcMission);
  }
  return false;
}

// FUNCTION: AOA_2_9_2 0x4BF2F0
// ?ProceedOnCourse@CMissionProcessHdlr@@AAEXPAVCAutoPilot@@PAUSMissionWaypoint@@PAVCMission@@@Z
void CMissionProcessHdlr::ProceedOnCourse(CAutoPilot* pcPilot,
                                          SMissionWaypoint* psWaypoint,
                                          CMission* pcMission) {
  if (!pcPilot || !psWaypoint || !pcMission) {
    g_cLog.Printf("PANIC - CMissionProcessHdlr::ProceedOnCourse null args");
    return;
  }
  if (psWaypoint->m_cTargetGroup.IsEmpty())
    pcPilot->SetPos((float)(int)psWaypoint->m_dwX,
                    (float)(int)psWaypoint->m_dwY,
                    (float)(int)psWaypoint->m_dwZ);
  else {
    SMissionGroup* psGroup =
        pcMission->FindGroup(psWaypoint->m_cTargetGroup.Str());
    if (!psGroup)
      g_cLog.Printf("PANIC- group '%s' not found for intercept",
                    psWaypoint->m_cTargetGroup.Str());
    else if (psGroup->m_pcLeader)
      pcPilot->SetTarget(psGroup->m_pcLeader);
    else if (psGroup->m_cShips.GetCount())
      pcPilot->SetTarget(psGroup->m_cShips[0]);
    if (pcPilot->m_pcTarget && pcPilot->m_pcTarget->GetGfxObj())
      pcPilot->SetOffset(
          0.0f, 0.0f,
          (pcPilot->m_pcTarget->GetGfxObj()->m_cBox.m_vMax.z -
           pcPilot->m_pcTarget->GetGfxObj()->m_cBox.m_vMin.z + 1.0f) *
              FOLLOW_DIST_LENGTHS);
  }
  int iSpeed = psWaypoint->m_dwSpeed;
  if (iSpeed == 0) iSpeed = WAYPOINT_FULL_SPEED;
  pcPilot->SetSpeed((float)iSpeed);
  pcPilot->SetActive(true, NULL);
  psWaypoint->m_fLastDist = 0.0f;
}

// FUNCTION: AOA_2_9_2 0x4BF430
// ?LoadMission@CMissionProcessHdlr@@QAE_NPAVCMission@@@Z
bool CMissionProcessHdlr::LoadMission(CMission* pcMission) {
  if (!pcMission) return false;
  int i;
  for (i = 0; i < MAX_MISSION_RUNS; i++) {
    SMissionRun*& rpsRun = m_apsRuns[i];
    if (rpsRun && rpsRun->m_pcMission &&
        rpsRun->m_pcMission->m_cName == pcMission->m_cName) {
      g_cLog.Printf("mission [%s] already loaded", pcMission->GetName());
      return false;
    }
  }
  for (i = 0; i < MAX_MISSION_RUNS; i++)
    if (!m_apsRuns[i]) break;
  if (i >= MAX_MISSION_RUNS) {
    g_cLog.Printf("PANIC could not find a free mission slot");
    delete pcMission;
    return false;
  }
  m_apsRuns[i] = new SMissionRun;
  m_apsRuns[i]->m_pcMission = pcMission;
  m_apsRuns[i]->m_bRunning = false;
  if (g_pcWorld->IsServer()) {
    g_cLog.Printf("CMissionProcessHdlr::LoadMission commanding load [%s:%d]",
                  pcMission->GetName(), i);
    for (int j = 1; j < g_pcWorld->GetSelfCount(); j++)
      if (g_pcWorld->m_acSelf[j].IsOnline())
        g_pcComm->SendLoadMission(j, pcMission->GetName());
  }
  g_cLog.Printf("CMissionProcessHdlr::LoadMission Loading [%s]",
                pcMission->GetName());
  unsigned int uGroup;
  for (uGroup = 0u; uGroup < pcMission->GetGroupCount(); uGroup++) {
    SMissionGroup* psGroup = &pcMission->m_cGroups[uGroup];
    switch (pcMission->m_cGroups[uGroup].m_iType) {
      case MISSIONGROUP_PLAYERS:
        g_cLog.Printf("CAOAWorld::LoadMissionGroupPlayerMembers [%s]",
                      psGroup->GetName());
        break;
      case MISSIONGROUP_SQUAD:
        g_cLog.Printf("CAOAWorld::LoadMissionGroupPlayerObjectMembers [%s]",
                      psGroup->GetName());
        if (g_pcWorld->IsServer()) g_cLog.Printf("Server-side, nothing to do");
        break;
      case MISSIONGROUP_BOTS:
        LoadMissionGroupObjectMembers(psGroup, pcMission);
        break;
      default:
        g_cLog.Printf("CMissionProcessHdlr::LoadMission unhandled default [%d]",
                      psGroup->m_iType);
        break;
    }
  }
  // tell the players how to take part
  bool bCanJoin = false;
  char* pcText = new char[START_TEXT_LEN];
  sprintf(pcText, "Mission \"%s\" is starting, you may:\n",
          pcMission->GetName());
  for (uGroup = 0u; uGroup < pcMission->GetGroupCount(); uGroup++) {
    SMissionGroup* psGroup = &pcMission->m_cGroups[uGroup];
    if (pcMission->m_cGroups[uGroup].m_iType == MISSIONGROUP_SQUAD &&
        psGroup->GetWaypointCount() >= 1u) {
      if (psGroup->m_cWaypoints[0].m_cOrder == "Join At") {
        char acJoin[JOIN_TEXT_LEN];
        sprintf(acJoin, "\n\"/joinmission %s\"", psGroup->GetName());
        strcat(pcText, acJoin);
        bCanJoin = true;
      } else if (psGroup->m_cWaypoints[0].m_cOrder == "Assign At") {
        char acAssign[JOIN_TEXT_LEN];
        sprintf(acAssign, "\nbe assigned to \"%s\"", psGroup->GetName());
        strcat(pcText, acAssign);
        bCanJoin = true;
      }
    }
  }
  if (bCanJoin) {
    CTargetFilter cFilter;
    cFilter.SetSystem(true);
    g_pcScene->MessageFrom(0, &cFilter, pcText);
  }
  delete[] pcText;
  return true;
}

// FUNCTION: AOA_2_9_2 0x4BF970
// ?UnloadMission@CMissionProcessHdlr@@QAEXPBD@Z
void CMissionProcessHdlr::UnloadMission(const char* pcName) {
  // the original takes the first mission, whatever its name
  for (unsigned int i = 0u; i < MAX_MISSION_RUNS; i++) {
    if (!m_apsRuns[i]) continue;
    if (!m_apsRuns[i]->m_pcMission) {
      g_cLog.Printf("PANIC Mission %d had no data", i);
      if (m_apsRuns[i]) {
        delete m_apsRuns[i];
        m_apsRuns[i] = NULL;
      }
      return;
    }
    if (g_pcWorld->IsServer()) {
      g_cLog.Printf("SERVER- unloading mission [%s:%d]@[%d]", pcName, i,
                    m_apsRuns[i]->m_dwTime);
      for (int j = 1; j < g_pcWorld->GetSelfCount(); j++)
        if (g_pcWorld->m_acSelf[j].IsOnline()) {
          g_cLog.Printf("SERVER- telling [%s] to unload it",
                        g_pcWorld->m_acSelf[j].m_szName);
          g_pcComm->SendUnloadMission(j, pcName);
        }
    }
    g_pcWorld->RemoveMissionShips(m_apsRuns[i]->m_pcMission);
    if (m_apsRuns[i]->m_pcMission) {
      delete m_apsRuns[i]->m_pcMission;
      m_apsRuns[i]->m_pcMission = NULL;
    }
    if (m_apsRuns[i]) {
      delete m_apsRuns[i];
      m_apsRuns[i] = NULL;
    }
    return;
  }
}

// FUNCTION: AOA_2_9_2 0x4BFAD0
// ?EnterMissionGroup@CMissionProcessHdlr@@QAEXPBUSEnterMissionGroup@@@Z
void CMissionProcessHdlr::EnterMissionGroup(const SEnterMissionGroup* psEnter) {
  if (!psEnter) return;
  for (int i = 0; i < MAX_MISSION_RUNS; i++) {
    if (!m_apsRuns[i]) continue;
    CMission* pcMission = m_apsRuns[i]->m_pcMission;
    if (!(m_apsRuns[i]->m_pcMission->m_cName == psEnter->m_szMission)) continue;
    for (unsigned int j = 0u; j < pcMission->m_cGroups.GetCount(); j++) {
      if (pcMission->m_cGroups[j].m_cName == psEnter->m_szGroup) {
        g_pcWorld->m_acSelf[0].m_sState.SetPos(psEnter->m_fX, psEnter->m_fY,
                                               psEnter->m_fZ);
        g_pcWorld->m_acSelf[0].m_sState.SetVelocity(0.0f, 0.0f, 0.0f);
        CGameInfoDisp* pcWin = g_pcScene->m_pcTextPages;
        char* pcText = new char[BRIEFING_LEN];
        strcpy(pcText, "-- PRESS F1 TO TOGGLE THIS SCREEN --\n\n");
        strcat(pcText, pcMission->m_cGroups[j].m_cBriefing.Str());
        pcWin->SetPageText(pcText, CGameInfoDisp::cePageBriefing);
        delete[] pcText;
        if (!pcWin->IsVisible()) pcWin->ToggleVisible();
        pcWin->ShowPage(CGameInfoDisp::cePageBriefing);
      }
    }
  }
}

// FUNCTION: AOA_2_9_2 0x4BFCF0
// ?RemoveShip@CMissionProcessHdlr@@QAEXPAVCGameShip@@@Z
void CMissionProcessHdlr::RemoveShip(CGameShip* pcShip) {
  int i;
  if (g_pcWorld->IsServer()) {
    for (i = 1; i < g_pcWorld->GetSelfCount(); i++)
      if (g_pcWorld->m_acSelf[i].IsOnline() && g_pcWorld->m_acSelf[i].m_bActive)
        g_pcComm->SendRemoveObject(i, pcShip->m_dwNetId, 0u);
  }
  for (i = 0; i < MAX_MISSION_RUNS; i++)
    if (m_apsRuns && m_apsRuns[i] && m_apsRuns[i]->m_pcMission)
      m_apsRuns[i]->m_pcMission->RemoveShip(pcShip);
}

// FUNCTION: AOA_2_9_2 0x4BFDA0
// ?UpdateShip@CMissionProcessHdlr@@AAEXPAVCMission@@PAVCGameShip@@@Z
void CMissionProcessHdlr::UpdateShip(CMission* pcMission, CGameShip* pcShip) {
  if (!pcMission || !pcShip) return;
  SShipMission* psData = pcShip->m_psMission;
  if (!psData || !psData->m_psGroup || pcShip == g_pcWorld->GetSelf()) return;
  if (psData->m_iWaypoint >= (int)psData->m_psGroup->GetWaypointCount()) return;
  CAutoPilot* pcPilot = pcShip->GetAutoPilot();
  if (pcShip->m_iFormationSlot <= (int)FORMATION_LEADER_PLACE) {
    if (psData->m_iWaypoint >= (int)psData->m_psGroup->GetWaypointCount())
      return;
    if (!pcPilot->HasArrived(WAYPOINT_RANGE)) return;
    if (psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_cOrder ==
        "Escort To")
      return;
    g_cLog.Printf("[%s] reached waypoint [%d]", pcShip->m_szName,
                  psData->m_iWaypoint);
    psData->m_iWaypoint++;
    if (psData->m_iWaypoint >= (int)psData->m_psGroup->GetWaypointCount())
      return;
    SMissionWaypoint* psWaypoint =
        &psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint];
    g_cLog.Printf("waypoint [%s][%s] @ [%d, %d, %d] i[%d] m[%d]",
                  psWaypoint->m_cOrder.Str(), psWaypoint->m_cTargetGroup.Str(),
                  psWaypoint->m_dwX, psWaypoint->m_dwY, psWaypoint->m_dwZ,
                  psWaypoint->m_dwUnusedSaved, psWaypoint->m_dwSpeed);
    ProceedOnCourse(pcPilot,
                    &psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint],
                    pcMission);
    return;
  }
  // a wingman keeps its place beside the leader
  if (!psData->m_psGroup->m_pcLeader) {
    g_cLog.Printf(
        "WARNING I [%s] am in formation [%d] with nobody. recovering.",
        pcShip->m_szName, pcShip->m_iFormationSlot);
    psData->m_psGroup->m_pcLeader = pcShip;
    pcShip->m_iFormationSlot = FORMATION_LEADER_PLACE;
    return;
  }
  if (psData->m_psGroup->m_pcLeader == pcShip) {
    g_cLog.Printf(
        "WARNING: Wingleader does not have formation position '1' [%d]",
        pcShip->m_iFormationSlot);
    pcShip->m_iFormationSlot = FORMATION_LEADER_PLACE;
    return;
  }
  pcPilot->SetTarget(psData->m_psGroup->m_pcLeader);
  CVector vOffset =
      psData->m_psGroup->m_cFormation.GetOffset(pcShip->GetFormationSlot());
  pcPilot->SetOffset(vOffset.x, vOffset.y, vOffset.z);
  if (psData->m_psGroup->m_pcLeader->m_psMission)
    psData->m_iWaypoint =
        psData->m_psGroup->m_pcLeader->m_psMission->m_iWaypoint;
}

// FUNCTION: AOA_2_9_2 0x4C0030
// ?LoadMissionGroupObjectMembers@CMissionProcessHdlr@@AAEXPAUSMissionGroup@@PAVCMission@@@Z
void CMissionProcessHdlr::LoadMissionGroupObjectMembers(SMissionGroup* psGroup,
                                                        CMission* pcMission) {
  g_cLog.Printf("CAOAWorld::LoadMissionGroupObjectMembers [%s]",
                psGroup->m_cName.Str());
  if (!g_pcWorld->IsServer()) {
    g_cLog.Printf("non-Server-side, nothing to do");
    return;
  }
  SLoadObject sObject;
  memset(&sObject, 0, sizeof(sObject));
  strcpy(sObject.m_szDataBaseName, OBJECT_DATABASE_FILE);
  psGroup->m_cFormation.SetLayout(CFormation::ceLayoutWedge);
  psGroup->m_pcLeader = NULL;
  for (unsigned int i = 0u; i < psGroup->m_cMembers.GetCount(); i++) {
    g_cLog.Printf("CAOAWorld::LoadMissionGroupObjectMembers %d/%d [%s]", i,
                  psGroup->m_cMembers.GetCount(),
                  psGroup->m_cMembers[i].m_cVessel.Str());
    strcpy(sObject.m_szName, psGroup->m_cMembers[i].m_cShipName.Str());
    if (strlen(sObject.m_szName) == 0u)
      sprintf(sObject.m_szName, "%s-%d", psGroup->m_cMembers[i].m_cVessel.Str(),
              i + 1u);
    strcpy(sObject.m_szVesselName, psGroup->m_cMembers[i].m_cVessel.Str());
    if (psGroup->GetWaypointCount() == 0u) {
      g_cLog.Printf(
          "WTF? CAOAWorld::LoadMissionGroupObjectMembers no waypoints");
      return;
    }
    sObject.m_fX = (float)(int)psGroup->m_cWaypoints[0].m_dwX;
    sObject.m_fY = (float)(int)psGroup->m_cWaypoints[0].m_dwY;
    sObject.m_fZ = (float)(int)psGroup->m_cWaypoints[0].m_dwZ;
    sObject.m_ucOwnTeamSlot = DISPSLOT_FRIENDLY;
    sObject.m_ucOtherTeamSlot = DISPSLOT_HOSTILE;
    sObject.m_iTerrainType = TERRAIN_NONE;
    g_cLog.Printf("Joining team [%s]", psGroup->m_cTeam.Str());
    CTeam* pcTeam = g_pcWorld->m_pcteamHdlr->Find(psGroup->m_cTeam.Str());
    if (!pcTeam)
      pcTeam = g_pcWorld->m_pcteamHdlr->Create(psGroup->m_cTeam.Str(), 0u);
    sObject.m_dwTeamTag = pcTeam->m_dwTag;
    strcpy(sObject.m_szTeam, pcTeam->m_szName);
    CGameShip* pcShip = g_pcWorld->LoadObject(&sObject);
    pcShip->m_dwDeathType = DEATH_DESTROYED;
    pcShip->m_bAITarget = true;
    pcShip->m_sState.m_sLimits.m_usMaxSpeed = BOT_MAX_SPEED;
    // tell the players who are already here
    for (int j = 1; j < g_pcWorld->GetSelfCount(); j++)
      if (g_pcWorld->m_acSelf[j].IsOnline() && g_pcWorld->m_acSelf[j].m_bActive)
        g_pcComm->SendLoadObject(j, pcShip, 0u);
    SShipMission sData;
    sData.m_pcMission = pcMission;
    sData.m_psGroup = psGroup;
    pcShip->SetMission(&sData);
    CAutoPilot* pcPilot = pcShip->GetAutoPilot();
    pcPilot->SetRange(0.0f);
    pcPilot->m_bRollLikeTarget = true;
    pcShip->m_iFormationSlot = psGroup->m_cFormation.AddShip();
    if (i == 0u) {
      pcPilot->SetActive(false, NULL);
      psGroup->m_pcLeader = pcShip;
      ProceedOnCourse(pcPilot, &psGroup->m_cWaypoints[0], pcMission);
    } else {
      CVector vOffset =
          psGroup->m_cFormation.GetOffset(pcShip->m_iFormationSlot);
      pcPilot->SetOffset(vOffset.x, vOffset.y, vOffset.z);
      pcPilot->SetTarget(psGroup->m_pcLeader);
      CAutoPilot* pcLeader = psGroup->m_pcLeader->GetAutoPilot();
      if (pcLeader)
        pcPilot->SetSpeed(pcLeader->m_fSpeed * WINGMAN_SPEED_FACTOR);
      pcPilot->SetActive(true, NULL);
    }
    pcMission->AddShip(pcShip, psGroup->m_cName.Str());
  }
}
#endif

// only in 2.9.2 at a place of their own
// FUNCTION: AOA_2_9_2 0x4BEC70
// ??1SMissionRun@@QAE@XZ
