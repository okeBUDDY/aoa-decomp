// An offline mission. 2.8.0 has only the names of players, 0x5C9DD4-0x5CA4C3,
// for ships that the computer flies as it seems, between the data of
// FighterSelectWin.cpp and JoyCfgWinDx.cpp: the linker dropped the functions of
// this file, because nothing called them. 2.8.2 has a prototype of the mission
// (0x469090-0x46AE10 there), whose asserts name the file. The variable name of
// the table is a guess.

// the headers below need these first
#if AOA_VERSION >= AOA_2_8_2
#include <new>
#include "AoAGame.h"
#endif
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AIScript.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "TerrainNames.hpp"
#if AOA_VERSION >= AOA_2_8_2
#include "AoAScene.h"
#include "AoA_DispMgr.hpp"
#include "AutoPilot.hpp"
#include "BlipTypes.h"
#include "FighterAI.hpp"
#include "GfxObj.hpp"
#include "HyBattle.hpp"
#include "TargetFilter.hpp"
#endif
#include "ObjectAI.hpp"
#include "Random.hpp"

char* g_apcHumanNames[] =  // 0x5C9DD4
    {"Ash",
     "Ahmed",
     "Doggnutz",
     "Fearless",
     "Seenar",
     "Jolly Roger",
     "Duace Maxell",
     "ranger55",
     "etherial",
     "Big Guns",
     "Gargas",
     "Knife",
     "EdgeCrusher",
     "Malachi",
     "Galraedia",
     "Gargas",
     "Andeny777",
     "xenoFaminE",
     "graffix",
     "Krytoss",
     "Wildstar",
     "GW_Reaper",
     "GW_Nova",
     "GW_Deathscythe",
     "NubNub",
     "Mykron",
     "Zinhue",
     "Shashmir",
     "Sylia",
     "Nene",
     "URG_thrash",
     "URG_Death",
     "URG_GenID",
     "URG_Repoman",
     "URG_VolatiLe",
     "URG_Omega",
     "URG_Graffix",
     "URG_Gunz",
     "URG_do9",
     "icysteve38",
     "Sargeant",
     "Gene Starwind",
     "Monkey_b",
     "Hojo",
     "ace_24",
     "hex4def6",
     "Hawkeye32",
     "Threc",
     "Hamster",
     "Gerbil",
     "Gerbil Boy",
     "Ferret",
     "Super Gerbil 2K",
     "Darth Gerbil",
     "Dancin Gopher",
     "Mouselord",
     "fireleaf73",
     "VITAMIN-M203",
     "Mepf_II",
     "Covertghost",
     "Nigmenog",
     "nyxx",
     "Warpig",
     "Kibbysaur",
     "ZeroSephiroth",
     "Devourer",
     "landju",
     "pxdqq",
     "Crazy Bard",
     "slapd",
     "Antrhaxx",
     "Bryan Stephens",
     "Tim",
     "Homer",
     "Cletus",
     "Bart",
     "Maggie",
     "Princess",
     "Scooby",
     "Pyscho Chicken",
     "Left-Foot Donkey",
     "ahmed Supreme",
     "Jackal",
     "Junker",
     "ahmed minor",
     "Maverick",
     "Goose",
     "Ice Man",
     "Slider",
     "Cougar",
     "Merlin",
     "Viper",
     "Jester",
     "Wolfman",
     "Hollywood",
     "Louie",
     "Astroboy",
     "Slimer",
     "Varible",
     "Void",
     "Wicked Slug",
     "Okra",
     "Cabbage Head",
     "Hairpin",
     "Claw",
     "RadioVCR",
     "ClimateControl",
     "Sausage Waffle",
     "Pork on Rice",
     "Mighty Mouse",
     "Danger Mouse",
     "Mickey Mouse",
     "Pinfold",
     "Cheetah",
     "Lion",
     "Tiger",
     "Ocelot",
     "Jaguar",
     "Panther",
     "Leopard",
     "Bobcat",
     "Omega"};

extern CRandom* g_pcRandom;  // 0x5E34EC

#if AOA_VERSION < AOA_2_8_2
#define ROBOT_START_AHEAD 3000.0f
#define HUMAN_NAMES (sizeof(g_apcHumanNames) / sizeof(g_apcHumanNames[0]))

// GUESS: not in the exe, the linker dropped it. Known from: "scripts.aoa",
// "robot_ai.scr" and the warning stand behind the names, as at the end of
// CAOAWorld::AddAI, the number 3000 in this file's place, and the exe's copy of
// CRandomGen::Ran1 (0x46A2D0) between the functions of FighterSelectWin.cpp and
// JoyCfgWinDx.cpp. Made up: the rest.
void AttachRobot(CAIScriptHdlr* pcScripts, CGameShip* pcShip, int iRange) {
  CObjectAI* pcAI = new CRobotAI;
  const D3DVECTOR& rvPos = pcShip->m_sState.m_vPos;
  pcAI->m_vHome.x = rvPos.x + g_pcRandom->RandInt(-iRange, iRange);
  pcAI->m_vHome.y = rvPos.y + g_pcRandom->RandInt(-iRange, iRange);
  pcAI->m_vHome.z =
      rvPos.z + g_pcRandom->RandInt(-iRange, iRange) + ROBOT_START_AHEAD;
  pcShip->SetName(g_apcHumanNames[g_pcRandom->RandUpTo(HUMAN_NAMES - 1)],
                  SETNAME_TELL_VIEWS);
  if (!pcScripts->ObjectToAI(pcShip, NULL, pcAI, "robot_ai.scr",
                             "scripts.aoa")) {
    g_cLog.Printf("WARNING CAOAWorld::AddAI bad b");
    delete pcAI;
  }
}

#else

#define OBJECT_DATABASE "AoAObjects.odb"
#define SCRIPT_DATABASE "scripts.aoa"

#define GROUP_CARRIER "Carrier Group"
#define GROUP_PLAYER "Alpha"
#define GROUP_ESCORT "Beta"
#define GROUP_ENEMY "Charlie"

#define MISSION_TEXT_LEN 4096
#define CHAT_FROM_SYSTEM -1
#define CHAT_FROM_NOBODY 0

#define SHIP_SHIELD 10000.0f
#define CARRIER_SPEED 2100.0f
#define LEADER_SPEED 12000.0f
#define ATTACK_SPEED 30000.0f
#define CARRIER_WAY 2000000.0f  // it flies that far
#define PLAYER_START_SPEED 100.0f
#define ENEMY_BEHIND_CARRIER 15000.0f
#define PLAYER_START_POS 392.0f, 6988.0f, 203906.0f
#define ESCORT_START_POS 1005.0f, 4249.0f, -190614.0f
#define BESIDE_ESCORT_POS 3005.0f, 4249.0f, -188614.0f  // nothing starts there
#define MEETING_POS -145717.0f, -8026.0f, 27209.0f
#define CARRIER_POS -1042172.0f, -149789.0f, 1004.0f
// How many ships a group gets besides those that it has
#define PLAYER_WING_SHIPS 6u
#define ESCORT_SHIPS 4u
#define CARRIER_GUARD_SHIPS 5u

#define UPDATE_PERIOD 100u  // ms
#define MISSION_TEXT_TIME 3000u
#define ESCORT_TEXT_TIME 4500u
#define START_RANGE 1000.0f  // the player is on the way
#define START_SPEED 300.0f
#define MEETING_RANGE 10000.0f
#define ATTACK_RANGE 100000.0f
#define MISSILE_PAUSE 400u  // ms between the missiles of a group
#define MISSILES_AT_ONCE 5

#if AOA_VERSION < AOA_2_9_2
const CVector CHyBattle::CFormation::s_vNoOffset(0.0f, 0.0f,
                                                 0.0f);  // 0x5E4040
#endif

// Turns a ship at once; each row is a world axis: right, up, ahead.
static inline void SetAxes(SShipState& rsState, float fRightX, float fUpX,
                           float fAheadX, float fRightY, float fUpY,
                           float fAheadY, float fRightZ, float fUpZ,
                           float fAheadZ) {
  rsState.m_aafAxis[0][0] = fRightX;
  rsState.m_aafAxis[0][1] = fUpX;
  rsState.m_aafAxis[0][2] = fAheadX;
  rsState.m_aafAxis[1][0] = fRightY;
  rsState.m_aafAxis[1][1] = fUpY;
  rsState.m_aafAxis[1][2] = fAheadY;
  rsState.m_aafAxis[2][0] = fRightZ;
  rsState.m_aafAxis[2][1] = fUpZ;
  rsState.m_aafAxis[2][2] = fAheadZ;
  rsState.m_aafTargetAxis[0][0] = fRightX;
  rsState.m_aafTargetAxis[0][1] = fUpX;
  rsState.m_aafTargetAxis[0][2] = fAheadX;
  rsState.m_aafTargetAxis[1][0] = fRightY;
  rsState.m_aafTargetAxis[1][1] = fUpY;
  rsState.m_aafTargetAxis[1][2] = fAheadY;
  rsState.m_aafTargetAxis[2][0] = fRightZ;
  rsState.m_aafTargetAxis[2][1] = fUpZ;
  rsState.m_aafTargetAxis[2][2] = fAheadZ;
}

static inline CTeamHdlr* GetTeamHdlr() { return g_pcWorld->m_pcteamHdlr; }

// Where the carrier flies from its start.
static inline CVector GetCarrierGoal(const CVector& rvStart) {
  return CVector(rvStart.x - CARRIER_WAY, rvStart.y, rvStart.z);
}

// A line of chat for everybody.
// FUNCTION: AOA_2_8_2 0x4690B0
// ?SendChat@@YAXHPBDZZ
// FUNCTION: AOA_2_9_2 0x4672E0
// ?SendChat@@YAXHPBDZZ
void SendChat(int iFrom, const char* pcFormat, ...) {
  if (pcFormat == NULL || *pcFormat == '\0') return;
  CStr cText(MISSION_TEXT_LEN, CStr::RAW_BUFFER);
  va_list pArgs;
  va_start(pArgs, pcFormat);
  vsprintf(cText.m_pcStr, pcFormat, pArgs);
  va_end(pArgs);
  cText.UpdateLength();
  CTargetFilter cFilter;
  cFilter.Clear();
  if (iFrom == CHAT_FROM_SYSTEM) cFilter.SetSystem(true);
  if (iFrom == CHAT_FROM_NOBODY)
    cFilter.SetAll(true);
  else {
    cFilter.SetAll(true);
    cFilter.AddPlayerId(g_pcWorld->GetSelfTag());
  }
  g_pcScene->MessageFrom(iFrom, &cFilter, cText.m_pcStr);
}

#if AOA_VERSION < AOA_2_9_2
// Not in the exe: expanded everywhere, so the linker dropped it. The assert of
// SkipFirst stands in front of the text of SetOffset.
CHyBattle::CFormation::CFormation() {
  m_iLayout = ceLayoutWedge;
  m_vSpacing.Set(500.0f, 350.0f, 800.0f);
  m_cPlaces.SkipFirst(true);
}

// Where the ship at place uIndex flies.
// FUNCTION: AOA_2_8_2 0x469240
// ?SetOffset@CFormation@CHyBattle@@QAEXPAVCVector@@I@Z
void CHyBattle::CFormation::SetOffset(CVector* pvOut, unsigned int uIndex) {
#line 261 "D:\\dv\\aoa\\src\\AoAClientCode\\HyBattle.cpp"
  AOA_ASSERT(uIndex > 0);
  if (m_iLayout == ceLayoutWideWedge || m_iLayout == ceLayoutWedge) {
    float fRow = (float)(uIndex / 2u);
    pvOut->z = -(fRow * m_vSpacing.z);
    pvOut->y = -(fRow * m_vSpacing.y);
    pvOut->x =
        0u == (uIndex & 1u) ? fRow * m_vSpacing.x : -(fRow * m_vSpacing.x);
  } else if (m_iLayout == ceLayoutFours) {
    unsigned int uRow = (uIndex + 2u) / 4u;
    float fSideX = !(uIndex & 1u) ? 1.0f : -1.0f;
    float fSideY = !(uIndex & 2u) ? -1.0f : 1.0f;
    float fRow = (float)uRow;
    pvOut->z = -(fRow * m_vSpacing.z);
    pvOut->y = fRow * m_vSpacing.y * fSideY;
    pvOut->x = fRow * m_vSpacing.x * fSideX;
  }
}
#endif

// FUNCTION: AOA_2_8_2 0x469340
// ??0CHyBattle@@QAE@XZ
// FUNCTION: AOA_2_9_2 0x467470
// ??0CHyBattle@@QAE@XZ
// SYNTHETIC: AOA_2_8_2 0x4693E0
// ??_GCHyBattle@@UAEPAXI@Z
// SYNTHETIC: AOA_2_9_2 0x467510
// ??_GCHyBattle@@UAEPAXI@Z
CHyBattle::CHyBattle() {
  m_dwStartTime = 0u;
  m_dwUpdateTime = 0u;
  m_vStart.Set(PLAYER_START_POS);
  m_vEscort.Set(ESCORT_START_POS);
  m_vUnused.Set(BESIDE_ESCORT_POS);
  m_vMeeting.Set(MEETING_POS);
  m_vCarrier.Set(CARRIER_POS);
}

// FUNCTION: AOA_2_8_2 0x469400
// ??1CHyBattle@@UAE@XZ
// FUNCTION: AOA_2_9_2 0x467530
// ??1CHyBattle@@UAE@XZ
CHyBattle::~CHyBattle() {}

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_2 0x469510
// ?AddShips@CHyBattle@@QAEXPAUSGroup@1@PBDPBVCVector@@2HI1@Z
void CHyBattle::AddShips(SGroup* psGroup, const char* pcName,
                         const CVector* pvPos, const CVector* pvDir,
                         int iFormation, unsigned int uCount,
                         const char* pcVessel) {
  if (psGroup == NULL) return;
  CGameShip* pcLeader = NULL;
  CTeam* pcTeam;
  if (psGroup->m_cMembers.GetCount() == 0u) {
    psGroup->m_bOnWay = true;
    psGroup->m_cName.Set(pcName);
    psGroup->m_iDisposition = DISP_FRIENDLY;
    psGroup->SetLayout(iFormation);
    pcTeam = GetTeamHdlr()->Create(pcName, 0u);
  } else {
    pcLeader = psGroup->m_cMembers[0].m_pcShip;
    pcTeam = GetTeamHdlr()->Find(pcName);
  }
  CStr cName;
  for (unsigned int i = 0u; i < uCount; i++) {
    SMember& rsMember = psGroup->m_cMembers.AddNewItem(NULL);
    rsMember.m_psGroup = psGroup;
    rsMember.m_uPlace = psGroup->AddShip();
    CGameShip* pcShip = g_pcWorld->AllocNewPlayer(ANY_FREE_PLACE, 0u);
    rsMember.m_pcShip = pcShip;
    if (pcLeader == NULL) {
      pcLeader = pcShip;
      pcShip->m_sState.SetPos(pvPos->x, pvPos->y, pvPos->z);
      cName.Format("*%s*", pcName);
    } else
      cName.Format("%s_%d", pcName, i);
    pcShip->SetName(cName.GetBuffer(), SETNAME_TELL_VIEWS);
    pcShip->SetDisposition(psGroup->m_iDisposition);
    pcShip->m_fMaxShield = SHIP_SHIELD;
    pcShip->SetShieldPercent(SHIP_SHIELD);
    pcShip->SetSimpleDamage(true);
    g_pcWorld->ChangeObjectVessel(pcShip, pcVessel, OBJECT_DATABASE);
    CAutoPilot* pcPilot = pcShip->GetAutoPilot();
    pcPilot->SetRange(0.0f);
    CVector vOffset = psGroup->GetOffset(rsMember.m_uPlace);
    pcShip->m_sState.SetPos(pcLeader->m_sState.m_vPos.x + vOffset.x,
                            pcLeader->m_sState.m_vPos.y + vOffset.y,
                            pcLeader->m_sState.m_vPos.z + vOffset.z);
    pcShip->SyncModel(g_cFrameStats.m_dwTime);
    if (pcShip != pcLeader) {
      pcPilot->SetOffset(vOffset.x, vOffset.y, vOffset.z);
      pcPilot->SetTarget(pcLeader);
      pcPilot->SetActive(rsMember.m_uPlace != 0u, NULL);
      pcPilot->SetRollLikeTarget(true);
    } else {
      pcPilot->SetOffset(vOffset.x + psGroup->m_vGoal.x,
                         vOffset.y + psGroup->m_vGoal.y,
                         vOffset.z + psGroup->m_vGoal.z);
      pcPilot->SetSpeed(LEADER_SPEED);
    }
    if (pcTeam) GetTeamHdlr()->ObjectToTeam(pcShip, pcTeam);
  }
}

// A ship joins the team of its group
static inline void JoinTeam(CGameShip* pcShip, const char* pcName) {
  g_pcWorld->m_pcteamHdlr->ObjectToTeam(
      pcShip, g_pcWorld->m_pcteamHdlr->Create(pcName, 0u));
}

static inline void JoinTeam(CHyBattle::SMember& rsMember, const CStr& rcName) {
  g_pcWorld->m_pcteamHdlr->ObjectToTeam(
      rsMember.m_pcShip, g_pcWorld->m_pcteamHdlr->Create(rcName.m_pcStr, 0u));
}

// Puts everything in place; pcMission is not looked at.
// FUNCTION: AOA_2_8_2 0x469880
// ?Load@CHyBattle@@QAEXPBD@Z
void CHyBattle::Load(const char* pcMission) {
  unsigned int uCount = g_pcWorld->m_usMaxObjects;
  for (unsigned int i = 0u; i < uCount; i++) {
    CGameShip* pcShip = g_pcWorld->GetShip(i);
    if (pcShip->m_iTerrainType == TERRAIN_TURRET)
      g_pcWorld->RemoveObject(pcShip);
  }

  CGameShip* pcMarker =
      g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
  pcMarker->m_sState.SetPos(m_vMeeting.x, m_vMeeting.y, m_vMeeting.z);
  pcMarker->SetName("Nav Gamma_1", SETNAME_TELL_VIEWS);
  pcMarker->SetDisposition(DISP_NEUTRAL);
  g_pcWorld->ChangeObjectVessel(pcMarker, "NavMarkerBlue", OBJECT_DATABASE);

  CGameShip* pcCarrier;
  SMember* psMember;
  SGroup* psGroup;
  {
    // the carrier
    psGroup = m_cGroups.AddItem();
    psGroup->m_bOnWay = false;
    psGroup->m_cName.Set(GROUP_CARRIER);
    psGroup->m_iDisposition = DISP_HOSTILE;
    psMember = &psGroup->m_cMembers.AddNewItem(NULL);
    pcCarrier =
        g_pcWorld->AllocNewObject(CAOAWorld::OBJECT_SHIP, ANY_FREE_PLACE, 0u);
    psMember->m_pcShip = pcCarrier;
    g_pcWorld->ChangeObjectVessel(pcCarrier, "ZCVS", OBJECT_DATABASE);
    psMember->m_psGroup = psGroup;
    psMember->m_uPlace = psGroup->AddShip();
    pcCarrier->SetDisposition(psGroup->m_iDisposition);
    pcCarrier->SetBlipType(BLIP_X);
    pcCarrier->m_sState.SetPos(m_vCarrier.x, m_vCarrier.y, m_vCarrier.z);
    SetAxes(pcCarrier->m_sState, 0, 0, -1.0f, 0, 1.0f, 0, 1.0f, 0, 0);
    pcCarrier->SyncModel(1u);
    pcCarrier->GetAutoPilot()->SetSpeed(CARRIER_SPEED);
    CVector vWay = GetCarrierGoal(m_vCarrier);
    CVector vGoal = vWay;
    CAutoPilot* pcPilot = pcCarrier->GetAutoPilot();
    pcPilot->SetPos(vGoal.x, vGoal.y, vGoal.z);
    JoinTeam(pcCarrier, psGroup->m_cName.m_pcStr);
  }
  {
    // the player's group
    psGroup = m_cGroups.AddItem();
    psGroup->m_cName.Set(GROUP_PLAYER);
    psGroup->m_iDisposition = DISP_ALLIED;
    psMember = &psGroup->m_cMembers.AddNewItem(NULL);
    psMember->m_psGroup = psGroup;
    CPlayer* pcSelf = g_pcWorld->GetSelf();
    psMember->m_pcShip = pcSelf;
    pcSelf->SetBlipType(BLIP_DRONE);
    psMember->m_pcShip->m_sState.SetPos(m_vStart.x, m_vStart.y, m_vStart.z);
    SetAxes(psMember->m_pcShip->m_sState, -1.0f, 0, 0, 0, 1.0f, 0, 0, 0, -1.0f);
    psMember->m_pcShip->SyncModel(1u);
    psMember->m_pcShip->m_sState.SetVelocity(0.0f, 0.0f, -PLAYER_START_SPEED);
    psMember->m_uPlace = psGroup->AddShip();
    JoinTeam(*psMember, psGroup->GetName());
    AddShips(psGroup, GROUP_PLAYER, &m_vStart, &CVector(0.0f, 0.0f, -1.0f),
             CFormation::ceLayoutWideWedge, PLAYER_WING_SHIPS, "Foushar");
  }
  {
    // the wing that meets it
    psGroup = m_cGroups.AddItem();
    AddShips(psGroup, GROUP_ESCORT, &m_vEscort, &CVector(0.0f, 0.0f, 1.0f),
             CFormation::ceLayoutWideWedge, ESCORT_SHIPS, "Yagari");
    CAutoPilot* pcPilot = psGroup->m_cMembers[0].m_pcShip->GetAutoPilot();
    pcPilot->SetPos(m_vMeeting.x, m_vMeeting.y, m_vMeeting.z);
    pcPilot->SetSpeed(LEADER_SPEED);
  }
  {
    // the fighters around the carrier
    psGroup = m_cGroups.AddItem();
    psGroup->m_vGoal.x = 0.0f;
    psGroup->m_vGoal.y = 0.0f;
    psGroup->m_vGoal.z = -ENEMY_BEHIND_CARRIER;
    CVector vPos(m_vCarrier.x, m_vCarrier.y,
                 m_vCarrier.z - ENEMY_BEHIND_CARRIER);
    AddShips(psGroup, GROUP_ENEMY, &vPos, &CVector(-1.0f, 0.0f, 0.0f),
             CFormation::ceLayoutFours, CARRIER_GUARD_SHIPS, "Zkole");
    psGroup->m_iDisposition = DISP_HOSTILE;
    for (unsigned int i = 0u; i < psGroup->m_cMembers.GetCount(); i++) {
      psMember = &psGroup->m_cMembers[i];
      CAutoPilot* pcPilot = psMember->m_pcShip->GetAutoPilot();
      psMember->m_pcShip->SetDisposition(DISP_HOSTILE);
      if (i == 0u) pcPilot->SetTarget(pcCarrier);
      GetTeamHdlr()->ObjectToTeam(psMember->m_pcShip, GROUP_CARRIER, 0u);
    }
  }
  g_pcWorld->AddView(this);
}
#endif

// The position of a ship is that of its graphics object
static inline CModelFrame& GetFrame(CGfxObj* pcGfx) {
  return pcGfx->m_cNode.m_cFrame;
}

static inline CVector& GetPlace(CGfxObj* pcGfx) {
  return (CVector&)GetFrame(pcGfx).m_vPos;
}

static inline CVector& GetPosition(CGameShip* pcShip) {
  return GetPlace(pcShip->m_pcGfxObj);
}

static inline float GetSpeed(CGameShip* pcShip) {
  return pcShip->m_sState.m_fSpeed;
}

int CHyBattle::s_iIntroduced = 0;  // 0x5E4050

// FUNCTION: AOA_2_8_2 0x469EE0
// ?Update@CHyBattle@@QAEXK@Z
// FUNCTION: AOA_2_9_2 0x467640
// ?Update@CHyBattle@@QAEXK@Z
void CHyBattle::Update(DWORD dwNow) {
  if (dwNow - m_dwUpdateTime < UPDATE_PERIOD) return;
  if (m_cGroups.GetCount() == 0u) return;
  if (m_dwStartTime == 0u) m_dwStartTime = dwNow;

  static bool s_bEscortMet = false;  // 0x5E4054
  static bool s_bReady = false;      // 0x5E4055
  static bool s_bAttacked = false;   // 0x5E4056
  if (GetTime(dwNow) > MISSION_TEXT_TIME && s_iIntroduced == 0) {
    SendChat(CHAT_FROM_SYSTEM,
             "Loading offline prototype mission (work in progress)...");
    SendChat(CHAT_FROM_SYSTEM,
             "The ZCVS carrier group is leaving the system with a seized "
             "prototype fighter design. Your mission objective is to first "
             "rendezvous with your escort wing at 'NavMarkerBlue'. and then "
             "proceed to intercept the ZCVS carrier group and elliminate it's "
             "escort fighters.");
    s_iIntroduced = 1;
  }

  SGroup* psEscort = FindGroup(GROUP_ESCORT);
  if (GetTime(dwNow) > ESCORT_TEXT_TIME && !s_bEscortMet && psEscort &&
      psEscort->GetShipCount()) {
    SendChat(psEscort->GetLeaderId(),
             "This is Beta group leader. We are on our way to the rendezvous "
             "place. See you there!");
    s_bEscortMet = true;
  }

  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (GetPosition(pcSelf).GetDistance(m_vStart) > START_RANGE &&
      GetSpeed(pcSelf) > START_SPEED)
    m_cGroups.GetFirstNode()->GetItem()->SetLayout(
        CFormation::ceLayoutWideWedge);

  SGroup* psCarrier = FindGroup(GROUP_CARRIER);
  if (psCarrier && psCarrier->GetShipCount() && !s_bReady && psEscort &&
      psEscort->GetShipCount()) {
    if (GetPosition(pcSelf).GetDistance(m_vMeeting) < MEETING_RANGE) {
      SendChat(psEscort->GetLeaderId(), "Ready to proceed, Sir. Good Hunting!");
      psEscort->m_cMembers[0].m_pcShip->GetAutoPilot()->SetTarget(
          psCarrier->m_cMembers[0].m_pcShip);
      s_bReady = true;
    }
  }

  SGroup* psEnemy = FindGroup(GROUP_ENEMY);
  if (psEnemy && psEnemy->GetShipCount()) {
    SGroup* psPlayer = FindGroup(GROUP_PLAYER);
    if (!s_bAttacked) {
      CGfxObj* pcEnemyGfx = psEnemy->GetLeader()->m_pcGfxObj;
      CGfxObj* pcPlayerGfx = psPlayer->GetLeader()->m_pcGfxObj;
      if (GetPosition(psPlayer->GetLeader())
                  .GetDistance(GetPosition(psEnemy->GetLeader())) -
              pcEnemyGfx->m_fRadius <
          ATTACK_RANGE) {
        if (psEscort && psEscort->GetShipCount())
          SendChat(psEscort->GetLeaderId(),
                   "Sir! Detecting incoming attack fighters.");
        Attack(GROUP_ENEMY);
        s_bAttacked = true;
      }
    }
  }

  // missiles, a few of each group at a time
  for (CLinkIDNode<SGroup, unsigned int>* pcNode = m_cGroups.GetFirstNode();
       pcNode; pcNode = pcNode->GetNext()) {
    unsigned int uMost = g_pcRandom->RandFrom(MISSILES_AT_ONCE, 0);
    unsigned int uLaunched = 0u;
    SGroup* psGroup = pcNode->GetItem();
    for (unsigned int i = 0u; i < psGroup->GetShipCount(); i++) {
      SMember& rsMember = psGroup->GetMember(i);
      CAIScriptHdlr* pcScripts = g_pcWorld->GetAIScripts();
      if (!pcScripts->FindParams(rsMember.m_pcShip)) {
        // the original does nothing with it
        const CVector& rvOffset = psGroup->GetOffset(rsMember.m_uPlace);
      }
      if (dwNow - psGroup->m_dwMissileTime > MISSILE_PAUSE &&
          rsMember.m_iMissiles > 0 && uLaunched < uMost) {
        g_pcWorld->LaunchActiveMissiles(rsMember.m_pcShip);
        if (--rsMember.m_iMissiles < 0) rsMember.m_iMissiles = 0;
        uLaunched++;
      }
    }
    if (uLaunched) psGroup->m_dwMissileTime = dwNow;
  }
  m_dwUpdateTime = dwNow;
}

// The ships of a group leave the formation and go after the player.
// FUNCTION: AOA_2_8_2 0x46A3E0
// ?Attack@CHyBattle@@QAEXPBD@Z
// FUNCTION: AOA_2_9_2 0x467AE0
// ?Attack@CHyBattle@@QAEXPBD@Z
void CHyBattle::Attack(const char* pcGroup) {
  SGroup* psGroup = FindGroup(pcGroup);
  if (psGroup == NULL) return;
  psGroup->m_bOnWay = false;
#if AOA_VERSION >= AOA_2_9_2
  for (unsigned int i = 0u; i < psGroup->m_cMembers.GetCount(); i++) {
#else
  for (unsigned int i = 0u; i < psGroup->m_cMembers.m_uCount; i++) {
#endif
    SMember& rsMember = psGroup->m_cMembers[i];
    CGameShip* pcShip = rsMember.m_pcShip;
    pcShip->GetAutoPilot()->SetActive(false, pcShip);
    pcShip->GetAutoPilot()->SetSpeed(ATTACK_SPEED);
#if AOA_VERSION >= AOA_2_9_2
    if (!g_pcWorld->GetAIScripts()->FindParams(pcShip) &&
        pcShip != g_pcWorld->GetSelf()) {
#else
    if (!g_pcWorld->GetAIScripts()->FindParams(pcShip)) {
#endif
      CFighterAI* pcAI = new CFighterAI;
      if (g_pcWorld->GetAIScripts()->ObjectToAI(
              pcShip, NULL, pcAI, "gen_idle.scr", SCRIPT_DATABASE))
        pcAI->SetPrey(g_pcWorld->GetSelf());
      else {
        g_cLog.Printf("WARNING CAOAWorld::AddAI bad b");
        if (pcAI) delete pcAI;
      }
    }
  }
}

// Empty in the original, folded with 0x401110 of 2.8.2. The place in the vtable
// shows that it was written in a .cpp file.
void CHyBattle::OnObjectRemoved(CGameShip* pcShip) {}

// A ship is gone: the ones behind it move up.
// FUNCTION: AOA_2_8_2 0x46A540
// ?OnSelfRemoved@CHyBattle@@UAEXPAVCGameShip@@_N@Z
// FUNCTION: AOA_2_9_2 0x467C50
// ?OnSelfRemoved@CHyBattle@@UAEXPAVCGameShip@@_N@Z
void CHyBattle::OnSelfRemoved(CGameShip* pcShip, bool bSelf) {
  for (CLinkIDNode<SGroup, unsigned int>* pcNode = m_cGroups.GetFirstNode();
       pcNode; pcNode = pcNode->GetNext()) {
    SGroup* psGroup = pcNode->GetItem();
    for (unsigned int i = 0u; i < psGroup->m_cMembers.GetCount(); i++) {
      if (psGroup->m_cMembers[i].m_pcShip != pcShip) continue;
      for (unsigned int j = i + 1u; j < psGroup->m_cMembers.GetCount(); j++) {
        psGroup->m_cMembers[j].m_uPlace--;
        if (i == 0u) {
          CGameShip* pcTarget =
              psGroup->m_cMembers[0].m_pcShip->GetAutoPilot()->m_pcTarget;
          if (j == i + 1u) {
            // the new leader
            CAutoPilot* pcPilot =
                psGroup->m_cMembers[j].m_pcShip->GetAutoPilot();
            if (pcTarget)
              pcPilot->SetTarget(pcTarget);
            else
              pcPilot->CopyGoals(
                  psGroup->m_cMembers[0].m_pcShip->GetAutoPilot());
            pcPilot->SetActive(
                psGroup->m_cMembers[0].m_pcShip->GetAutoPilot()->IsActive(),
                NULL);
          } else
            psGroup->m_cMembers[j].m_pcShip->GetAutoPilot()->SetTarget(
                psGroup->m_cMembers[1].m_pcShip);
        }
      }
      psGroup->m_cMembers.Remove(i, i);
      return;
    }
  }
}

// SYNTHETIC: AOA_2_8_2 0x469090
// $E
// TEMPLATE: AOA_2_8_2 0x46A710
// ?AddNode@?$CLinkIDList@USGroup@CHyBattle@@I@@QAEPAV?$CLinkIDNode@USGroup@CHyBattle@@I@@XZ
// TEMPLATE: AOA_2_8_2 0x46A8E0
// ??_G?$CLinkIDNode@USGroup@CHyBattle@@I@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_2 0x46AA10
// ??1SGroup@CHyBattle@@QAE@XZ
// TEMPLATE: AOA_2_8_2 0x46AAC0
// ??0?$CIndexList@USPlace@CFormation@CHyBattle@@@@QAE@XZ
// TEMPLATE: AOA_2_8_2 0x46AB60
// ?AddNew@?$CIndexList@USPlace@CFormation@CHyBattle@@@@QAEPAUSPlace@CFormation@CHyBattle@@PAI_N@Z
// TEMPLATE: AOA_2_8_2 0x46AC70
// ?Add@?$CVarArray@USMember@CHyBattle@@@@QAEIIPBUSMember@CHyBattle@@@Z
#endif
