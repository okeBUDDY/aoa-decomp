// Three practice ships (0x4857D0-0x485E07); see PracticeDrones.hpp.

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
#include "AoAGame.h"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#include "AIScript.hpp"
#include "AoAScene.h"
#if AOA_VERSION >= AOA_2_8_2
#include "ObjectAI.hpp"
#endif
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
// ??0CPracticeDrones@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x485820
// ??_GCPracticeDrones@@UAEPAXI@Z
CPracticeDrones::CPracticeDrones() {
  m_dwUnusedB = 0u;
  m_dwUnusedA = 0u;
}

// FUNCTION: AOA_2_8_0 0x485840
// ??1CPracticeDrones@@UAE@XZ
CPracticeDrones::~CPracticeDrones() {}

// FUNCTION: AOA_2_8_0 0x4858E0
// ?AddShip@CPracticeDrones@@QAEPAVCGameShip@@PBD0MMMK@Z
CGameShip* CPracticeDrones::AddShip(const char* pcName, const char* pcVessel,
                                    float fX, float fY, float fZ,
                                    DWORD dwShield) {
  CGameShip* pcShip = g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, -1, 0u);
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

// GUESS: not in the exe, the linker dropped it. Known from: "eagle", "Phantom"
// and "Wraith" stand in front of the texts of Reset. Made up: the rest.
void AddWingmen(CPracticeDrones* pcDrones) {
  pcDrones->AddShip("Phantom", DRONE_VESSEL, DRONE_DISTANCE, 0, 0,
                    DRONE_SHIELD);
  pcDrones->AddShip("Wraith", DRONE_VESSEL, -DRONE_DISTANCE, 0, 0,
                    DRONE_SHIELD);
}

// FUNCTION: AOA_2_8_0 0x4859C0
// ??1SDrone@CPracticeDrones@@QAE@XZ
CPracticeDrones::SDrone::~SDrone() {}

// FUNCTION: AOA_2_8_0 0x4859F0
// ?Reset@CPracticeDrones@@QAEXXZ
void CPracticeDrones::Reset() {
  for (unsigned int i = 0u; i < m_cDrones.GetCount(); i++) {
    if (g_pcWorld && m_cDrones[i].m_pcShip)
      g_pcWorld->RemoveObject(m_cDrones[i].m_pcShip);
  }
  m_cDrones.Empty();
  SDrone sDrone;
  sDrone.m_pcShip =
      AddShip("Ghost", DRONE_VESSEL, 0, 0, -DRONE_START_AHEAD, DRONE_SHIELD);
  sDrone.m_dwUnusedA = 0u;
  sDrone.m_dwUnusedB = 0u;
  sDrone.m_iMode = 0;
  sDrone.m_bUnused = false;
  sDrone.m_bActive = true;
  sDrone.m_cPilot.SetRange(0);
  sDrone.m_cPilot.SetTarget(g_pcWorld->GetSelf());
  sDrone.m_cPilot.SetOffset(-DRONE_DISTANCE, 0, -DRONE_DISTANCE);
  sDrone.m_cPilot.SetActive(false, NULL);
  m_cDrones.Add(sDrone);
  sDrone.m_pcShip = AddShip("Phantom", DRONE_VESSEL, 0, 0,
                            -2 * DRONE_START_AHEAD, DRONE_SHIELD);
  sDrone.m_dwUnusedA = 0u;
  sDrone.m_dwUnusedB = 0u;
  sDrone.m_iMode = 0;
  sDrone.m_bUnused = false;
  sDrone.m_bActive = true;
  sDrone.m_cPilot.SetRange(0);
  sDrone.m_cPilot.SetTarget(g_pcWorld->GetSelf());
  sDrone.m_cPilot.SetOffset(DRONE_DISTANCE, 0, -DRONE_DISTANCE);
  sDrone.m_cPilot.SetActive(false, NULL);
  m_cDrones.Add(sDrone);
  sDrone.m_pcShip = AddShip("Wraith", DRONE_VESSEL, 0, 0,
                            -3 * DRONE_START_AHEAD, DRONE_SHIELD);
  sDrone.m_dwUnusedA = 0u;
  sDrone.m_dwUnusedB = 0u;
  sDrone.m_iMode = 0;
  sDrone.m_bUnused = false;
  sDrone.m_bActive = true;
  sDrone.m_cPilot.SetRange(0);
  sDrone.m_cPilot.SetTarget(g_pcWorld->GetSelf());
  sDrone.m_cPilot.SetOffset(0, 0, -2 * DRONE_DISTANCE);
  sDrone.m_cPilot.SetActive(false, NULL);
  m_cDrones.Add(sDrone);
}

#if AOA_VERSION >= AOA_2_8_2
// GUESS: not in the exe, the linker dropped it. Known from: "robot_ai.scr"
// between the texts of Reset and OnObjectRemoved, and from build 2.7.1
// (0x4CCCB0), whose log text calls it CWingman::EnableAI. A robot takes over
// from the pilot that keeps the ship beside the player.
void EnableAI(CPracticeDrones* pcDrones, unsigned int uIndex) {
  CPracticeDrones::SDrone& rsDrone = pcDrones->m_cDrones[uIndex];
  rsDrone.m_cPilot.SetActive(false, rsDrone.m_pcShip);
  if (g_pcWorld->GetAIScripts()->FindParams(rsDrone.m_pcShip))
    g_pcWorld->GetAIScripts()->RemoveObject(rsDrone.m_pcShip);
  CRobotAI* pcAI = new CRobotAI;
  if (g_pcWorld->GetAIScripts()->ObjectToAI(rsDrone.m_pcShip, NULL, pcAI,
                                            "robot_ai.scr", "scripts.aoa")) {
    pcAI->m_vHome = rsDrone.m_pcShip->m_sState.m_vPos;
  } else {
    g_cLog.Printf("WARNING CWingman::EnableAI AddAI");
    delete pcAI;
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x485C60
// ?OnObjectRemoved@CPracticeDrones@@UAEXPAVCGameShip@@@Z
void CPracticeDrones::OnObjectRemoved(CGameShip* pcShip) {
  unsigned int i;
  for (i = 0u; i < m_cDrones.m_uCount; i++) {
    if (pcShip == m_cDrones[i].m_pcShip) {
      m_cDrones[i].m_pcShip = NULL;
      m_cDrones[i].m_dwUnusedB = 0u;
      m_cDrones[i].m_dwUnusedA = 0u;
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
// ??1?$CVarArray@USDrone@CPracticeDrones@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x485E60
// ?Remove@?$CVarArray@USDrone@CPracticeDrones@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4861A0
// ?Add@?$CVarArray@USDrone@CPracticeDrones@@@@QAEIIPBUSDrone@CPracticeDrones@@@Z
// FUNCTION: AOA_2_8_0 0x486580
// ??0SDrone@CPracticeDrones@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x486590
// ??4CAutoPilot@@QAEAAV0@ABV0@@Z
