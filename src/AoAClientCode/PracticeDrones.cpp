// Three practice ships (0x4857D0-0x485E07); see PracticeDrones.hpp.

// the headers below need these first
#if AOA_VERSION == AOA_2_8_2
#include <assert.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#include "AoAGame.h"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#include "AIScript.hpp"
#include "AoAScene.h"
#include "GfxObj.hpp"
#include "ObjectAI.hpp"
#include "PracticeDrones.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "Localization.hpp"
#define TO_SAFE_ZONE_TEXT g_pcLocale->GetText(LTEXT_TEAM_TO_SAFE_ZONE)
#else
#define TO_SAFE_ZONE_TEXT "Reseting your team to safe zone"
#endif

#define DRONE_VESSEL "eagle"
#define DRONE_SHIELD 92u  // percent
// The three start in a row and keep beside and behind the player.
#define DRONE_START_AHEAD 1500.0f
#define DRONE_DISTANCE 1200.0f

// FUNCTION: AOA_2_8_0 0x4857D0
// ??0CWingman@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x485820
// ??_GCWingman@@UAEPAXI@Z
CWingman::CWingman() {
  m_dwTickTime = 0u;
  m_dwNextEnemy = 0u;
}

// FUNCTION: AOA_2_8_0 0x485840
// ??1CWingman@@UAE@XZ
CWingman::~CWingman() {}

// FUNCTION: AOA_2_8_0 0x4858E0
// ?AddShip@CWingman@@QAEPAVCGameShip@@PBD0MMMK@Z
CGameShip* CWingman::AddShip(const char* pcName, const char* pcVessel, float fX,
                             float fY, float fZ, DWORD dwShield) {
  CGameShip* pcShip =
      g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
  pcShip->m_dwDeathType = DEATH_DESTROYED;
  pcShip->m_iBlipType = BLIP_DRONE;
  pcShip->m_fMaxShield = (float)dwShield;
  pcShip->SetShieldPercent((float)dwShield);
  g_pcWorld->SetObjectTeam(pcShip, g_pcWorld->GetSelf()->m_pcTeam);
  pcShip->m_iOwnTeamSlot = DISPSLOT_FRIENDLY;
  pcShip->m_iOtherTeamSlot = DISPSLOT_HOSTILE;
  pcShip->m_sState.SetPos(fX, fY, fZ);
  pcShip->m_bUnusedB = false;
  pcShip->SetAttitudeByTeam(g_pcWorld->GetSelf()->m_pcTeam);
  pcShip->SetName(pcName, SETNAME_TELL_VIEWS);
  g_pcWorld->ChangeObjectVessel(pcShip, pcVessel, "AOAObjects.odb");
  g_pcWorld->UpdateWarnings(1);
  return pcShip;
}

// Not in the exe, the linker dropped them: the text of the next two is that of
// build 2.7.1 (0x4CC020, 0x4CC180), only the names are ours (docs/guesses.md).
#define ENEMY_VESSEL "kafic"
#define ENEMY_X 1500.0f
#define ENEMY_Z 85000.0f

// An enemy far ahead, whatever ship is asked for.
void AddEnemy(CWingman* pcWingmen, const char* pcVessel, DWORD dwShield) {
  CGameShip* pcShip = pcWingmen->AddShip("Zethi", ENEMY_VESSEL, ENEMY_X, 0,
                                         ENEMY_Z, DRONE_SHIELD);
  pcWingmen->m_cShips.Add(pcShip);
}

// The three wingmen and an enemy to try them on.
void StartWingmen(CWingman* pcWingmen) {
  CWingman::SDrone sDrone;
  sDrone.m_pcShip = pcWingmen->AddShip("Ghost", "shrike", 0, 0,
                                       -DRONE_START_AHEAD, DRONE_SHIELD);
  sDrone.m_pcEscorted = NULL;
  sDrone.m_pcTarget = NULL;
  sDrone.m_iMode = WINGMODE_CLOSEST;
  sDrone.m_bTakesOrders = false;
  sDrone.m_bActive = true;
  sDrone.m_cPilot.SetRange(0);
  sDrone.m_cPilot.SetTarget(g_pcWorld->GetSelf());
  sDrone.m_cPilot.SetOffset(-DRONE_DISTANCE, 0, -DRONE_DISTANCE);
  sDrone.m_cPilot.SetActive(false, NULL);
  pcWingmen->m_cDrones.Add(sDrone);
  sDrone.m_pcShip = pcWingmen->AddShip("Phantom", DRONE_VESSEL, 0, 0,
                                       -2 * DRONE_START_AHEAD, DRONE_SHIELD);
  sDrone.m_pcEscorted = NULL;
  sDrone.m_pcTarget = NULL;
  sDrone.m_iMode = WINGMODE_IN_LINE;
  sDrone.m_bTakesOrders = false;
  sDrone.m_bActive = true;
  sDrone.m_cPilot.SetRange(0);
  sDrone.m_cPilot.SetTarget(g_pcWorld->GetSelf());
  sDrone.m_cPilot.SetOffset(DRONE_DISTANCE, 0, -DRONE_DISTANCE);
  sDrone.m_cPilot.SetActive(false, NULL);
  pcWingmen->m_cDrones.Add(sDrone);
  sDrone.m_pcShip = pcWingmen->AddShip("Wraith", DRONE_VESSEL, 0, 0,
                                       -3 * DRONE_START_AHEAD, DRONE_SHIELD);
  sDrone.m_pcEscorted = NULL;
  sDrone.m_pcTarget = NULL;
  sDrone.m_iMode = WINGMODE_IN_LINE;
  sDrone.m_bTakesOrders = false;
  sDrone.m_bActive = true;
  sDrone.m_cPilot.SetRange(0);
  sDrone.m_cPilot.SetTarget(g_pcWorld->GetSelf());
  sDrone.m_cPilot.SetOffset(0, 0, -2 * DRONE_DISTANCE);
  sDrone.m_cPilot.SetActive(false, NULL);
  pcWingmen->m_cDrones.Add(sDrone);
  AddEnemy(pcWingmen, ENEMY_VESSEL, DRONE_SHIELD);
  g_pcWorld->AddView(pcWingmen);
}

// FUNCTION: AOA_2_8_0 0x4859C0
// ??1SDrone@CWingman@@QAE@XZ
CWingman::SDrone::~SDrone() {}

// Takes the drones away and puts three new ones ahead of the player.
// FUNCTION: AOA_2_8_0 0x4859F0
// ?Reset@CWingman@@QAEXXZ
void CWingman::Reset() {
  for (unsigned int i = 0u; i < m_cDrones.GetCount(); i++) {
    if (g_pcWorld && m_cDrones[i].m_pcShip)
      g_pcWorld->RemoveObject(m_cDrones[i].m_pcShip);
  }
  m_cDrones.Empty();
  SDrone sDrone;
  sDrone.m_pcShip =
      AddShip("Ghost", DRONE_VESSEL, 0, 0, -DRONE_START_AHEAD, DRONE_SHIELD);
  sDrone.m_pcEscorted = NULL;
  sDrone.m_pcTarget = NULL;
  sDrone.m_iMode = WINGMODE_IN_LINE;
  sDrone.m_bTakesOrders = false;
  sDrone.m_bActive = true;
  sDrone.m_cPilot.SetRange(0);
  sDrone.m_cPilot.SetTarget(g_pcWorld->GetSelf());
  sDrone.m_cPilot.SetOffset(-DRONE_DISTANCE, 0, -DRONE_DISTANCE);
  sDrone.m_cPilot.SetActive(false, NULL);
  m_cDrones.Add(sDrone);
  sDrone.m_pcShip = AddShip("Phantom", DRONE_VESSEL, 0, 0,
                            -2 * DRONE_START_AHEAD, DRONE_SHIELD);
  sDrone.m_pcEscorted = NULL;
  sDrone.m_pcTarget = NULL;
  sDrone.m_iMode = WINGMODE_IN_LINE;
  sDrone.m_bTakesOrders = false;
  sDrone.m_bActive = true;
  sDrone.m_cPilot.SetRange(0);
  sDrone.m_cPilot.SetTarget(g_pcWorld->GetSelf());
  sDrone.m_cPilot.SetOffset(DRONE_DISTANCE, 0, -DRONE_DISTANCE);
  sDrone.m_cPilot.SetActive(false, NULL);
  m_cDrones.Add(sDrone);
  sDrone.m_pcShip = AddShip("Wraith", DRONE_VESSEL, 0, 0,
                            -3 * DRONE_START_AHEAD, DRONE_SHIELD);
  sDrone.m_pcEscorted = NULL;
  sDrone.m_pcTarget = NULL;
  sDrone.m_iMode = WINGMODE_IN_LINE;
  sDrone.m_bTakesOrders = false;
  sDrone.m_bActive = true;
  sDrone.m_cPilot.SetRange(0);
  sDrone.m_cPilot.SetTarget(g_pcWorld->GetSelf());
  sDrone.m_cPilot.SetOffset(0, 0, -2 * DRONE_DISTANCE);
  sDrone.m_cPilot.SetActive(false, NULL);
  m_cDrones.Add(sDrone);
}

#if AOA_VERSION >= AOA_2_8_2
// Nothing calls it and the linker dropped it, but "robot_ai.scr" still stands
// between the texts of Reset and OnObjectRemoved. Build 2.7.1 has it
// (0x4CCCB0), a member of CWingman by its log text. A robot takes over from the
// pilot that keeps the ship beside the player.
void EnableAI(CWingman* pcDrones, unsigned int uIndex) {
  pcDrones->m_cDrones[uIndex].m_cPilot.SetActive(
      false, pcDrones->m_cDrones[uIndex].m_pcShip);
  if (g_pcWorld->GetAIScripts()->FindParams(
          pcDrones->m_cDrones[uIndex].m_pcShip))
    g_pcWorld->GetAIScripts()->RemoveObject(
        pcDrones->m_cDrones[uIndex].m_pcShip);
  CRobotAI* pcAI = new CRobotAI;
  CObjectAI* pcAttached = g_pcWorld->GetAIScripts()->ObjectToAI(
      pcDrones->m_cDrones[uIndex].m_pcShip, NULL, pcAI, "robot_ai.scr",
      "scripts.aoa");
  CGameShip* pcShip = pcDrones->m_cDrones[uIndex].m_pcShip;
  const CVector& rvPos = pcShip->m_pcGfxObj->GetPos();
  float fX = rvPos.x;
  float fY = rvPos.y;
  float fZ = rvPos.z;
  if (pcAttached) {
    pcAI->m_vHome.x = fX;
    pcAI->m_vHome.y = fY;
    pcAI->m_vHome.z = fZ;
    pcAI->m_pcAssigned = pcShip->m_pcTargetShip;
  } else {
    g_cLog.Printf("WARNING CWingman::EnableAI AddAI bad b");
    if (pcAI) delete pcAI;
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x485C60
// ?OnObjectRemoved@CWingman@@UAEXPAVCGameShip@@@Z
void CWingman::OnObjectRemoved(CGameShip* pcShip) {
  unsigned int i;
  for (i = 0u; i < m_cDrones.m_uCount; i++) {
    if (pcShip == m_cDrones[i].m_pcShip) {
      m_cDrones[i].m_pcShip = NULL;
      m_cDrones[i].m_pcTarget = NULL;
      m_cDrones[i].m_pcEscorted = NULL;
      m_cDrones[i].m_bActive = false;
      m_cDrones[i].m_cPilot.SetActive(false, m_cDrones[i].m_pcShip);
      if (g_pcWorld->GetAIScripts()->FindParams(m_cDrones[i].m_pcShip))
        g_pcWorld->GetAIScripts()->RemoveObject(m_cDrones[i].m_pcShip);
    }
  }
  for (i = 0u; i < m_cShips.m_uCount; i++) {
    if (pcShip == m_cShips[i]) {
      if (g_pcWorld->GetAIScripts()->FindParams(m_cShips[i]))
        g_pcWorld->GetAIScripts()->RemoveObject(m_cShips[i]);
      m_cShips.Remove(i, i);
    }
  }
  if (pcShip == g_pcWorld->GetSelf()) {
    ShowSceneMessage(TO_SAFE_ZONE_TEXT);
    Reset();
  }
}

// Compiled from the headers.
// TEMPLATE: AOA_2_8_0 0x485E10
// ??1?$CVarArray@USDrone@CWingman@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x485E60
// ?Remove@?$CVarArray@USDrone@CWingman@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4861A0
// ?Add@?$CVarArray@USDrone@CWingman@@@@QAEIIPBUSDrone@CWingman@@@Z
// FUNCTION: AOA_2_8_0 0x486580
// ??0SDrone@CWingman@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x486590
// ??4CAutoPilot@@QAEAAV0@ABV0@@Z
