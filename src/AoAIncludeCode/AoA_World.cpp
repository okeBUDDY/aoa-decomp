// CAOAWorld (AoA_World.cpp): the ships, teams and flags of the arena, and what
// the server says about them.
// clang-format off: functions change places otherwise (docs/pch.md)
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include "WinTypes.hpp"
#include "Str.hpp"
#include "AoA_DispMgr.hpp"
#include "AoAScene.h"
#include "AoAGame.h"
#include "TerrainNames.hpp"
#include "GameView.hpp"
#include "GfxObj.hpp"
#include "Random.hpp"
#include "AoAClient.h"
#include "AOAStationDlg.h"
#include "ClientComm.h"
#include "ResMgr.hpp"
#include "PlayerLoginInfo.hpp"
#include "GunSystemData.hpp"
#include "AIScript.hpp"
#include "AoA_GameInfoDisp.hpp"
#include "AoA_Gunshot.hpp"
#include "ChatMsg.h"
#include "Collisions.hpp"
#include "MissileSystemData.hpp"
#include "ObjectAI.hpp"
#include "SquadTest.hpp"
#include "TargetFilter.hpp"
#include "TargetBase.hpp"
#include "Timer.hpp"
#include "ZoneHandler.hpp"
#include "Localization.hpp"
#include "MissionProcessHdlr.hpp"
#include "PlayerCharacter.hpp"
#include "WingmanHdlr.hpp"

#define DEFAULT_SERVER_ADDR 0x423963D8u  // 216.99.57.66
// clang-format on

#define GUN_POD_SHOTS 100
#define START_CARRY_TIME 2000     // ms, m_iCarryTime of a ship that starts
#define MISSION_CHECK_TIME 1500u  // ms between two looks at the mission's goals
#define MAX_SYSTEM_ID 0x1000u
#pragma hdrstop
#include "StrUtil.hpp"
#line 115 "D:\\dv\\aoa\\Src\\AoAIncludeCode\\AoA_World.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 115 "C:\\dv\\aoa\\Src\\AoAIncludeCode\\AoA_World.cpp"
#endif

// the last one that LoadPlayer took
// GLOBAL: AOA_2_8_0 0x5E3B60
static SLoadPlayer s_sLastLoadPlayer;

// TEMPLATE: AOA_2_8_0 0x412920
// ?Find@?$CLinkIDList@II@@QAEPAV?$CLinkIDNode@II@@ABI@Z
// TEMPLATE: AOA_2_8_0 0x455E40
// ?DeleteNode@?$CLinkIDNode@II@@QAEXXZ
// TEMPLATE: AOA_2_8_0 0x4B52B0
// ?AddNode@?$CLinkIDList@II@@QAEPAV?$CLinkIDNode@II@@ABI@Z
// TEMPLATE: AOA_2_8_0 0x4B5570
// ??0?$CLinkIDNode@II@@QAE@PAV?$CLinkIDList@II@@ABI@Z
// TEMPLATE: AOA_2_8_0 0x4B5210
// ?GetItem@?$CLinkIDList@II@@QAEPAIABI@Z
// TEMPLATE: AOA_2_8_0 0x4B5240
// ?CanNotify@?$CClassLinker@VCAOAWorld@@@@QAE_NXZ
// TEMPLATE: AOA_2_8_0 0x4B5760
// ?Add@?$CVarArray@USInviteEntry@@@@QAEIIPBUSInviteEntry@@@Z
// TEMPLATE: AOA_2_8_0 0x4B5960
// ?Add@?$CVarArray@USSolicitEntry@@@@QAEIIPBUSSolicitEntry@@@Z
// TEMPLATE: AOA_2_8_0 0x4B4A80
// ??1?$CClassLinker@VCAOAWorld@@@@UAE@XZ
// VTABLE: AOA_2_8_0 0x59DCA4
// class CClassLinker<CAOAWorld>
// SYNTHETIC: AOA_2_8_0 0x4B51D0
// ??_G?$CClassLinker@VCAOAWorld@@@@UAEPAXI@Z

#define GAME_PORT 5033u  // of the server, before the preferences name one
// so long after a hit a death counts for who hit, in ms
#define KILLER_TIME 15000u
#define MAX_ACTIVE_MISSILES 16u  // of one launch
#define MAX_WORD_LEN 0x400u      // GetWord
// IsNearSelf, in the units that the player sees
#define NEAR_SELF_RANGE 5000.0f
#define EXPLOSION_HEARD_RANGE 5000.0f
#define EXPLOSION_FELT_RANGE 3000.0f
// a firing ship closer than this can set off the warning
#define WARNING_RANGE 20000u
#define DOCK_RANGE 1500.0f
#define DOCK_MAX_SPEED 1000.0f
// a new vessel starts so far from the middle at most
#define NEW_SHIP_SPREAD 500
#if AOA_VERSION >= AOA_2_9_2
#define AI_TARGET_RANGE 35000u
#define TURRET_SPEED_FACTOR 1.5f  // of the shots of a ship's turrets
#define TURRET_LIFE_FACTOR 0.72f
#else
#define AI_TARGET_RANGE 25000u
#endif
#define MAX_REMOVED_OBJECTS 100  // in one packet
#define MISSILE_ALARM_WAIT 500   // ms until missiles are looked for again
// of the shots that the gun warning reckons with
#define WARNING_SHOT_SPEED 4500.0f
#define TORPEDO_LAUNCH_SPEED 100.0f  // added to the ship's speed
#define MISSILE_LAUNCH_SPEED 500.0f
// ms, the missile alarm sounds faster as the missile comes nearer
#define ALARM_DELAY_PER_DIST 0.04f
#define ALARM_LEAST_DELAY 100.0f
#define ALARM_MOST_DELAY 1000.0f
// CPlayer::m_fCareDistance while watching another ship
#define WATCH_CARE_DISTANCE 3000.0f
#define GROUP_SPACING 1000.0f  // between the ships of a mission's group

#define DEFAULT_SELF_RANGE 150000.0f
#define UNUSED_WAIT 2000u
#define MASKED_PLAYERS_GROW_BY 20u
// the preferences when settings.aoa has none
#define DEFAULT_EC_FALLOFF 10u
#define DEFAULT_MAX_PINGS 5u
#define DEFAULT_SYNC_TIME 50000u
#define DEFAULT_CARE_DISTANCE 10000u
#define LAST_NAME_MARK 0xFFu      // first byte of the name that ends m_ppcNames
#define PING_WAYS 2u              // a ping goes there and back
#define MISSILE_HIT_RADIUS 45.0f  // of any missile, with its margin
#define KILLED_TEXT_LEN 200
// how a near explosion shakes the own ship
#define EXPLOSION_SHAKE_STRENGTH 0.15f
#define EXPLOSION_SHAKE_RATE 0.9f
#define EXPLOSION_SHAKE_DECAY 0.3f
#define NETID_KIND_SHIFT 16
// teams with a number as their name, for ships that have none
#define FIRST_LONER_TEAM 8000
#define NUMBER_TEAM_LIMIT 9999
#define NUMBER_TEAM_LEN 32
#define TURRET_SHIELD 10.0f
#define CHAT_LINE_MOST 0xFF
#define COMMAND_LEAST_LEN 2u
#define UPPER_ARG_LEN 100
// CFlightEngine::m_fSkewDivisor, how gently a ship is set right
#define SKEW_DIVISOR_FLIGHT 4.0f
#define SKEW_DIVISOR_EDIT 1.0f
#define LOCAL_AI_DIST 1000.0f  // ahead, where the command puts the ship
#define TEST_TURRET_DIST 2000.0f
#define DOCK_PILOT_RANGE 10.0f
#define FARTHER_THAN_ALL 2e9f
#define START_GAP_RADII 1.5f  // to another ship where one starts
#define SCRIPT_TIME 30        // ms that the scripts may take per frame
#define BRIEFING_LEN 64000
#define PASS_WAYPOINT_RANGE -10000  // it flies through instead of stopping
#define FULL_LOCK 100.0f
#define ZETHI_DEFECT_SHIFT_Y 40000.0f  // beside its first waypoint
#define FORMATION_COUNT 3
#define FORMATION_SLOTS 30
#define FORMATION_SPACING 500.0f
#define WAYPOINT_FULL_SPEED 64000  // for a waypoint without a speed

// FUNCTION: AOA_2_8_0 0x4A43A0
// ??0CAOAWorld@@QAE@XZ
CAOAWorld::CAOAWorld() {
  m_fSelfNearRange = DEFAULT_SELF_RANGE;
  m_pcWatchShip = NULL;
  m_lSelfShots = 0;
  m_lWatchShots = 0;
  m_iArenaMinLevel = 0;
  m_fBountyPerSecond = 0.0f;
  m_pcParams = NULL;
  m_pcScores = NULL;
  m_vBeforeSpec.x = 0.0f;
  m_vBeforeSpec.y = 0.0f;
  m_vBeforeSpec.z = 0.0f;
  m_dwLockedThrottle = MAX_THROTTLE;
  m_dwSavedThrottle = 0u;
  m_pcWarningIndicatorNotify = NULL;
  m_ppcNames = NULL;
  m_dwNextWarpGate = 0u;
  m_bSelfOnAI = false;
  m_bSoundOn = true;
  m_dwUnusedC = 0u;
  m_bOffline = false;
  m_bTrackTerrain = false;
  m_szRemotePassword[0] = '\0';
  m_bThrottleLocked = false;
  m_pcSettings = NULL;
  m_pcTerrainObjects = NULL;
  m_pcHitLog = NULL;
  m_pcHitTakenLog = NULL;
  m_pcSquadMgr = NULL;
  m_pcPrefs = NULL;
  m_ucMaxPlayers = MAX_PLAYERS;
  m_usMaxObjects = MAX_OBJECTS;
  m_dwUnusedA = UNUSED_WAIT;
  m_dwUnusedB = UNUSED_WAIT;
  m_pcCollisions = NULL;
  // a player for playing alone, who may do everything
  if (!m_acSelf[0].m_pcNet) {
    CPlayer* pcSelf = &m_acSelf[0];
    pcSelf->Reset();
    m_acSelf[0].m_pcNet = new CGameNet;
    CGamePlayer sPlayer;
    memset(&sPlayer, 0, sizeof(sPlayer));
#if AOA_VERSION >= AOA_2_9_2
    strcpy(sPlayer.m_szName, "Offline");
#else
    sprintf(sPlayer.m_szName, "Offline");
#endif
    sPlayer.m_dwAccess = ACCESS_SUPERMOD;
    pcSelf->SetPlayerInfo(&sPlayer);
  }
  m_cMaskedPlayers.m_uGrowBy = MASKED_PLAYERS_GROW_BY;
  strcpy(m_szObjectFile, OBJECT_DATABASE_FILE);
  strcpy(m_szUnusedNation, "ym");
  m_psQueuedState = NULL;
  m_pcIgnoreList = NULL;
  m_pcZones = NULL;
  m_psFlight = NULL;
  m_pcScripts = NULL;
  m_bServer = false;
  m_pcTargets = NULL;
  m_pcteamHdlr = NULL;
  m_pcSpawnHdlr = NULL;
  m_dwNextSecond = g_pcTime->Now();
  m_bMissionRunning = false;
  m_dwMissionSeconds = 0u;
  m_pcGameRules = NULL;
  m_bAnnounceLeader = true;
  m_fAIFastFactor = 0.0f;
  m_bCaptureFlagGame = false;
  m_bTeamFlagGame = false;
  m_pcMissions = NULL;
  m_fNearDockRange = 0.0f;
  m_lMaxPerTeam = 0;
  m_dwTargetingAIsLeft = 0u;
  m_iTargetingAIs = 0;
  m_bArenaListSet = false;
  m_apcFlags[0] = NULL;
  m_apcFlags[1] = NULL;
#if AOA_VERSION < AOA_2_9_2
  m_dwNextUpdate = 0u;
#endif
  m_iLaunchCount = 1;
  m_fTurretOcv = 1.0f;
  m_szPlayerName[0] = '\0';
  m_szSquadName[0] = '\0';
  m_bUnusedHelpAllowed = false;
#if AOA_VERSION >= AOA_2_9_2
  m_pcUnusedBuffer = NULL;
  m_pcWingmen = new CWingmanHdlr;
#endif
}

// FUNCTION: AOA_2_8_0 0x4A4810
// ?RegisterWarningNotify@CAOAWorld@@QAEXPAVCWarningNotify@@@Z
void CAOAWorld::RegisterWarningNotify(CWarningNotify* pcNotify) {
#line LINE_IN(306, 306, 316)
  AOA_ASSERT(m_pcWarningIndicatorNotify == NULL);
  m_pcWarningIndicatorNotify = pcNotify;
}

// FUNCTION: AOA_2_8_0 0x4A4850
// ?UnregisterWarningNotify@CAOAWorld@@QAEXPAVCWarningNotify@@@Z
void CAOAWorld::UnregisterWarningNotify(CWarningNotify* pcNotify) {
  if (pcNotify && m_pcWarningIndicatorNotify) {
#line LINE_IN(318, 318, 328)
    AOA_ASSERT(m_pcWarningIndicatorNotify == pcNotify);
    m_pcWarningIndicatorNotify = NULL;
  }
}

// FUNCTION: AOA_2_8_0 0x4A48A0
// ?IsInWarningRange@CAOAWorld@@QAE_NPAUSShipState@@0@Z
bool CAOAWorld::IsInWarningRange(SShipState* psShip, SShipState* psSelf) {
#define AXIS(row, col) \
  psShip->m_aafAxis[row][col]  // col 0: right, 1: up, 2: forward
  if (psShip->m_dwControls & CONTROL_FIRE) {
    float fZ = psSelf->m_vPos.z - psShip->m_vPos.z;
    float fY = psSelf->m_vPos.y - psShip->m_vPos.y;
    float fX = psSelf->m_vPos.x - psShip->m_vPos.x;
    float fAhead = fX * AXIS(0, 2) + (fY * AXIS(1, 2) + fZ * AXIS(2, 2));
    if (fAhead > 0.0f) {
      float fMoveZ = psSelf->m_vTargetVelocity.z - psShip->m_vVelocity.z;
      float fMoveY = psSelf->m_vTargetVelocity.y - psShip->m_vVelocity.y;
      float fMoveX = psSelf->m_vTargetVelocity.x - psShip->m_vVelocity.x;
      // when a shot of WARNING_SHOT_SPEED gets there
      float fTime =
          fAhead /
          (WARNING_SHOT_SPEED -
           (fMoveX * AXIS(0, 2) + (fMoveY * AXIS(1, 2) + fMoveZ * AXIS(2, 2))));
      if ((float)fabs(
              ((fMoveX * AXIS(0, 0) +
                (fMoveY * AXIS(1, 0) + fMoveZ * AXIS(2, 0))) *
                   fTime +
               (fX * AXIS(0, 0) + (fY * AXIS(1, 0) + fZ * AXIS(2, 0)))) /
              fAhead) < m_fWarningSlope &&
          (float)fabs(
              ((0 - (fMoveX * AXIS(0, 1) + fMoveY * AXIS(1, 1) +
                     fMoveZ * AXIS(2, 1))) *
                   fTime +
               (0 - (fX * AXIS(0, 1) + fY * AXIS(1, 1) + fZ * AXIS(2, 1)))) /
              fAhead) < m_fWarningSlope)
        return true;
    }
  }
  return false;
#undef AXIS
}

// FUNCTION: AOA_2_8_0 0x4A4A20
// ?IsNearSelf@CAOAWorld@@QAE_NPBU_D3DVECTOR@@@Z
bool CAOAWorld::IsNearSelf(const D3DVECTOR* pvPos) {
  float fX = (pvPos->x - GetSelf()->m_sState.m_vPos.x) / UNITS_PER_METER_F;
  if (fX > NEAR_SELF_RANGE) return false;
  float fY = (pvPos->y - GetSelf()->m_sState.m_vPos.y) / UNITS_PER_METER_F;
  if (fY > NEAR_SELF_RANGE) return false;
  float fZ = (pvPos->z - GetSelf()->m_sState.m_vPos.z) / UNITS_PER_METER_F;
  if (fZ > NEAR_SELF_RANGE) return false;
  if (fZ * fZ + fY * fY + fX * fX > NEAR_SELF_RANGE * NEAR_SELF_RANGE)
    return false;
  return true;
}

// 2.9.2 makes the handlers without a look whether they are there already.
#if AOA_VERSION >= AOA_2_9_2
#define IF_MISSING(pcHandler)
#else
#define IF_MISSING(pcHandler) if (!pcHandler)
#endif

// Reads the parameters of the game and the player's settings and makes the
// handlers.
// FUNCTION: AOA_2_8_0 0x4A4AD0
// ?Init@CAOAWorld@@QAEXXZ
void CAOAWorld::Init() {
  float fRating1;
  float fRating3;
  float fRating2;
  unsigned int uSize;

  // the parameters of the game, which the server may change later
  g_cResMgr.GetDataHdlr(OBJECT_DATABASE_FILE);
  IF_MISSING(m_pcteamHdlr) m_pcteamHdlr = new CTeamHdlr;
  IF_MISSING(m_pcParams) m_pcParams = new CParams;
  m_pcParams->Init("params.aoa");
  m_pcParams->GetValue("WarningDistToDock", &m_fNearDockRange);
  m_pcParams->GetValue("MINDISTFORBOUNTYCOUNTENABLED", &m_fSelfNearRange);
  m_pcParams->GetValue("RATINGCONSTANT_1", &fRating1);
  m_pcParams->GetValue("RATINGCONSTANT_2", &fRating2);
  m_pcParams->GetValue("RATINGCONSTANT_3", &fRating3);
  m_pcScores = new CScoreHdlr(fRating1, fRating2, fRating3);
  m_pcParams->GetValue("BOUNTYACCUMPERSECOND", &m_fBountyPerSecond);
  m_pcParams->GetValue("PREDICTORSITEDISTTOFIRINGAT", &m_fWarningSlope);
  // fRating1 is used again here, for the number of target windows
  m_pcParams->GetValue("NUMBEROFTARGETINGWINDOWS", &fRating1);
  m_pcParams->GetValue("EWBreakEvenDistance", &m_fEWBreakEvenDist);
  m_pcParams->GetValue("EWEFFECTIVENESS", &m_fEWEffectiveness);
  m_pcParams->GetValue("MISSILEPREDICTFACTOR", &m_fMissilePredict);
  m_pcParams->GetValue("ECMACCELFACTOR", &m_fECMAccel);
  m_pcParams->GetValue("ECMEFFECTIVENESS", &m_fECMEffectiveness);
  m_pcParams->GetValue("MISSILESELFDESTRUCTLOCKFACTOR",
                       &m_fMissileSelfDestruct);
  m_pcParams->GetValue("ObjectAIECMBreakEvenDist", &m_fAIBreakEvenDist);
  m_pcParams->GetValue("ObjectAISpeedECMIncreases", &m_fAIFastSpeed);
  m_pcParams->GetValue("ObjectAISpeedLockDEgredationFactor", &m_fAIFastFactor);
  m_pcParams->GetValue("ScaleECMGuessWith", &m_fGuessRange);
  m_pcParams->GetValue("AIBaseAccelFactor", &m_fAIBaseAccelFactor);
  m_fMinLaunchDist = 0.0f;
  m_pcParams->GetValue("FlagGameRadius", &m_fStartRange);
  m_pcParams->GetValue("FlagsCanCarryAtOnce", &m_iMaxFlags);
  m_pcParams->GetValue("CarryFlagTimer", &m_lCarryFlagTime);
  m_pcParams->GetValue("TargettingAIProcessCountPerFrame", &m_iTargetingAIs);
  m_pcParams->GetValue("MaxPerTeam", &m_lMaxPerTeam);
#if AOA_VERSION >= AOA_2_9_2
  m_pcParams->GetValue("TorpedoRunSpeed", &m_fTorpedoRunSpeed);
  m_pcParams->GetValue("TorpedoRangeTime", &m_fTorpedoRangeTime);
#endif
  // the handlers that need these parameters
  IF_MISSING(m_pcTargets) m_pcTargets = new CAOATarget((BYTE)fRating1);
  IF_MISSING(m_pcSettings)
  m_pcSettings = new CDataHandler("settings.aoa", false);
  IF_MISSING(m_pcTerrainObjects) m_pcTerrainObjects = new CTerrainObjectHandler;
  IF_MISSING(m_pcHitLog) m_pcHitLog = new CPerceivedDamage;
  IF_MISSING(m_pcHitTakenLog) m_pcHitTakenLog = new CPerceivedDamage;
  g_cLog.Printf("%s", m_pcSettings->m_acError);
  // the player's settings; a file that is missing or of another size is
  // replaced by one with the defaults
  bool bBad = false;
  if (!m_pcSettings->IsValid()) {
    g_cLog.Printf("::CAOAWorld settings file datafile not valid");
    bBad = true;
  }
  if (!m_pcSettings->GetEntrySize("aoa_settings", &uSize)) {
    g_cLog.Printf("::CAOAWorld aoa_settings not in file");
    bBad = true;
  }
  if (uSize != sizeof(CPrefs)) {
    g_cLog.Printf("::CAOAWorld bad size [%d] expecting [%d]", uSize,
                  sizeof(CPrefs));
    bBad = true;
  }
  if (bBad) {
    g_cLog.Printf("::CAOAWorld Settings not valid, writing defaults");
    m_pcSettings->ReadIn("settings.aoa", true);
    SAFE_DELETE(m_pcPrefs);
    m_pcPrefs = new CPrefs;
    memset(m_pcPrefs, 0, sizeof(CPrefs));
    m_pcPrefs->m_ucBaseECFalloff = DEFAULT_EC_FALLOFF;
    m_pcPrefs->m_fBaseECDFactor = 1.0f;
    m_pcPrefs->m_ucMaxConsecutivePings = DEFAULT_MAX_PINGS;
    m_pcPrefs->m_usSyncEvery = DEFAULT_SYNC_TIME;
    m_pcPrefs->m_dwMinCareDistance = DEFAULT_CARE_DISTANCE;
    m_pcPrefs->m_bMaxPeerToPeer = false;
    m_pcPrefs->m_usLocalPort = GAME_PORT;
    m_pcPrefs->m_usPort = GAME_PORT;
    m_pcPrefs->m_cServerAddr.S_un.S_addr = DEFAULT_SERVER_ADDR;
    m_pcPrefs->m_bUnusedA = true;
    m_pcPrefs->m_bUnusedC = true;
    m_pcPrefs->m_bSaveLogin = true;
    m_pcPrefs->m_dwUnused = 0u;
    sprintf(m_pcPrefs->m_acMode, "1024x768x16");
    m_pcPrefs->m_bUnusedB = true;
    m_pcPrefs->m_bUnusedD = false;
    memset(m_pcPrefs->m_asOptions, 0, sizeof(m_pcPrefs->m_asOptions));
    m_pcPrefs->m_asOptions[HUD_CHAT].m_bOn = true;
    m_pcPrefs->m_asOptions[HUD_USERS].m_bOn = true;
    m_pcPrefs->m_asOptions[HUD_TARGET_1].m_bOn = true;
    m_pcPrefs->m_asOptions[HUD_TARGET_2].m_bOn = true;
    SPrefOption* psOption = &m_pcPrefs->m_asOptions[HUD_TARGET_3];
    psOption->m_bOn = true;
    // The original writes past the end of the options here, into m_acMode.
    m_pcPrefs->m_asOptions[HUD_COUNT + 3].m_bOn = false;
    m_pcPrefs->m_asOptions[HUD_COUNT + 4].m_bOn = false;
    ResetHud();
    m_pcSettings->PutData("aoa_settings", m_pcPrefs, 1, sizeof(CPrefs),
                          DATA_CIPHER_FILE_KEY, DATA_COMPRESS);
  } else
    m_pcPrefs = (CPrefs*)m_pcSettings->GetEntry("aoa_settings", NULL);
  // the other handlers
  IF_MISSING(m_pcCollisions) m_pcCollisions = new CCollisions;
  IF_MISSING(m_acSelf[0].m_pcNet) m_acSelf[0].m_pcNet = new CGameNet;
  IF_MISSING(m_pcIgnoreList) {
    m_pcIgnoreList = new CIgnore;
    m_pcIgnoreList->ReadInIgnoreList("ignore.txt");
  }
  IF_MISSING(m_pcZones) m_pcZones = new CAOAZoneHandler;
  m_psFlight = NULL;
  if (!m_pcScripts) {
    m_pcScripts = new CAIScriptHdlr;
    m_pcScripts->m_pcGame = this;
  }
  IF_MISSING(m_pcSpawnHdlr) m_pcSpawnHdlr = new CSpawnObjectHdlr;
  m_ucSelfSerial = 0u;
  IF_MISSING(m_pcGameRules) m_pcGameRules = new CGameRuleHdlr;
  IF_MISSING(m_pcMissions) {
    m_pcMissions = new CScenarioHdlr;
    m_pcMissions->Init("scenarios.aoa", 0u);
  }
  if (g_pcComm) g_pcComm->AddChatListener(this);
  // the arena that is used until the server names one
  m_cArenaList.Empty();
  m_cFoundArenas.Empty();
#if AOA_VERSION >= AOA_2_8_2
  m_cTerrain.Set("CTF_arena");
#else
  m_cTerrain.Set("arena1a");
#endif
  m_cBackground.Set("spacebkgd3");
  m_bAllArenas = false;
  m_dwUnusedG = 0u;
}

#undef IF_MISSING

// Deletes what a member points to.
template <class T>
inline void DeletePtr(T*& rpc) {
  SAFE_DELETE(rpc);
}

// Frees the list of names, whose last entry begins with a mark.
inline void CAOAWorld::FreeNames() {
  if (m_ppcNames) {
    int i = 0;
    while (*(BYTE*)m_ppcNames[i] != LAST_NAME_MARK) {
      delete m_ppcNames[i];
      m_ppcNames[i] = NULL;
      i++;
    }
    delete m_ppcNames[i];
    m_ppcNames[i] = NULL;
    delete m_ppcNames;
    m_ppcNames = NULL;
  }
}

// FUNCTION: AOA_2_8_0 0x4A5450
// ??1CAOAWorld@@UAE@XZ
CAOAWorld::~CAOAWorld() {
  NotifyViews(GAMEVIEW_WORLD_GONE, 0);
  if (g_pcComm) g_pcComm->RemoveChatListener(this);
  FreeNames();
  for (unsigned int i = 0u; i < m_cTableShips.m_uCount; i++) {
    RemoveObject(m_cTableShips[i]);
    delete m_cTableShips[i];
  }
  m_cTableShips.RemoveAll();
#if AOA_VERSION < AOA_2_9_2
  for (i = 0u; i < m_cMissions.m_uCount; i++) delete[] m_cMissions.m_pacList[i];
  m_cMissions.RemoveAll();
#endif
#if AOA_VERSION >= AOA_2_9_2
  SAFE_DELETE(m_pcUnusedBuffer);
#endif
  SAFE_DELETE(m_pcSquadMgr);
  DeletePtr(m_pcZones);
  DeletePtr(m_pcIgnoreList);
  DeletePtr(m_pcPrefs);
  SAFE_DELETE(m_pcSettings);
  SAFE_DELETE(m_pcCollisions);
  SAFE_DELETE(m_pcHitLog);
  SAFE_DELETE(m_pcHitTakenLog);
  SAFE_DELETE(m_pcTerrainObjects);
  SAFE_DELETE(m_pcScripts);
  SAFE_DELETE(m_pcTargets);
  SAFE_DELETE(m_pcSpawnHdlr);
  SAFE_DELETE(m_pcScores);
  SAFE_DELETE(m_pcParams);
  SAFE_DELETE(m_pcteamHdlr);
  SAFE_DELETE(m_pcGameRules);
  SAFE_DELETE(m_pcMissions);
#if AOA_VERSION >= AOA_2_9_2
  SAFE_DELETE(m_pcWingmen);
#endif
}

// FUNCTION: AOA_2_8_0 0x4A59C0
// ?UpdateView@CAOAWorld@@UAEXPAV?$CLinkedView@VCAOAWorld@@@@HH@Z
void CAOAWorld::UpdateView(CLinkedView<CAOAWorld>* pcGenView, int iWhat,
                           int iSubject) {
#line LINE_IN(661, 661, 649)
  AOA_ASSERT(pcGenView);
  CGameView* pcView = (CGameView*)pcGenView;
  CGameShip* pShip = (CGameShip*)iSubject;
  switch (iWhat) {
    case GAMEVIEW_OBJECT_ALLOCATED:
      pcView->OnObjectAllocated(pShip);
      break;
    case GAMEVIEW_SELF_ADDED:
      pcView->OnSelfAdded(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
      break;
    case GAMEVIEW_OBJECT_CREATED:
      pcView->OnObjectCreated(pShip);
      break;
    case GAMEVIEW_OBJECT_NAME:
      pcView->OnObjectNameChanged(pShip,
                                  pShip->m_dwNetId == GetSelf()->m_dwNetId);
      break;
    case GAMEVIEW_PLAYER_LOADED:
      pcView->OnPlayerLoaded(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
      break;
    case GAMEVIEW_OBJECT_LOADED:
      pcView->OnObjectLoaded(pShip);
      break;
    case GAMEVIEW_OBJECT_REMOVED:
      pcView->OnObjectRemoved(pShip);
      break;
    case GAMEVIEW_SELF_REMOVED:
      pcView->OnSelfRemoved(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
      break;
    case GAMEVIEW_OBJECT_VESSEL:
      pcView->OnVesselChanged(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
      break;
    case GAMEVIEW_OBJECT_GFX:
      pcView->OnObjectGfxChanged(pShip,
                                 pShip->m_dwNetId == GetSelf()->m_dwNetId);
      break;
    case GAMEVIEW_OBJECT_DIED:
      pcView->OnObjectDied(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
      break;
    case GAMEVIEW_KTX_PARAM:
      pcView->OnKtxParamChange(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
      break;
    case GAMEVIEW_SELF_SPECTATES:
      pcView->OnSelfSpectates(pShip, pShip->m_dwNetId == GetSelf()->m_dwNetId);
      break;
    case GAMEVIEW_WORLD_GONE:
      pcView->OnWorldGone();
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x4A5BC0
// ?ProcessZones@CAOAWorld@@QAEXPAVCPlayer@@@Z
void CAOAWorld::ProcessZones(CPlayer* pcSelf) {
  m_pcZones->ProcessZones(pcSelf);
}

// FUNCTION: AOA_2_8_0 0x4A5BE0
// ?ApplyDamageToSystem@CAOAWorld@@QAEXPAUSSystemDamage@@H@Z
void CAOAWorld::ApplyDamageToSystem(SSystemDamage* psDamage, int iCount) {
  for (int i = 0; i < iCount; i++, psDamage++) {
    CGameShip* pcObject = psDamage->m_pcObj;
    if (pcObject == NULL) {
      g_cLog.Printf(
          "WARNING (ApplyDamageToSystem) receiving damage info for NULL "
          "object.");
      continue;
    }
    CSceneObj* pcSystems = pcObject->m_pcSceneObj;
    if (pcSystems == NULL) {
      g_cLog.Printf(
          "WARNING (ApplyDamageToSystem) NULL SceneObj associated with target "
          "object(%d).",
          pcObject->m_szName);
      continue;
    }
    CShipSystem* pcSystem = pcSystems->FindById(psDamage->m_usSystemId);
    if (pcSystem == NULL) {
      g_cLog.Printf(
          "WARNING (ApplyDamageToSystem) unable to associate system (%d) on "
          "SceneObj.",
          psDamage->m_usSystemId,
          pcSystems->m_cTypeName.m_pcStr ? pcSystems->m_cTypeName.m_pcStr : "");
      continue;
    }
    if (pcSystem->m_fLevel > 0.0f) {
      float fCracking = psDamage->m_fCracking;
      float fDeharm = psDamage->m_fDeharm;
      float fPercent;
      if (pcSystem->TakeDamage(&fPercent, &fCracking, &fDeharm) &&
          pcSystem->m_fLevel <= 0.0f)
        g_cBeams.OnSystemDestroyed(
            pcSystem, (CGfxItemBase*)pcSystem->GetLinkByData(ceLinkSystemItem));
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4A5D10
// ?AddSystemDamage@CAOAWorld@@QAEXABUSSystemDamage@@@Z
void CAOAWorld::AddSystemDamage(const SSystemDamage& rsEntry) {
  GetSelf()->m_cSystemHits.Add(rsEntry);
}

// FUNCTION: AOA_2_8_0 0x4A5E20
// ?AddInvite@CAOAWorld@@QAEXPAUSPacketPendingInvite@@@Z
void CAOAWorld::AddInvite(SPacketPendingInvite* psInvite) {
  if (psInvite == NULL) {
    g_cLog.Printf("WARNING CAOAWorld::AddInvite null psInvite");
    return;
  }
  psInvite->m_bSeen = false;
  DWORD dwOld = GetSquadMgr()->m_cInvites.GetCount();
  SInviteEntry sEntry;
  sEntry.m_cName.Format("%s", psInvite->m_szName);
  sEntry.m_dwId = psInvite->m_dwId;
  GetSquadMgr()->m_cInvites.Add(sEntry);
  g_cLog.Printf(
      "CAOAWorld::AddInvite %ld of %ld adding %s %ld oldcount[%ld] new[%ld]",
      psInvite->m_dwIndex, psInvite->m_dwTotal, psInvite->m_szName,
      psInvite->m_dwId, dwOld, GetSquadMgr()->m_cInvites.GetCount());
}

// FUNCTION: AOA_2_8_0 0x4A6070
// ?AddSolicitation@CAOAWorld@@QAEXPAUSPacketPendingInvite@@@Z
void CAOAWorld::AddSolicitation(SPacketPendingInvite* psInvite) {
  if (psInvite == NULL) {
    g_cLog.Printf("WARNING CAOAWorld::AddSolicitation null psInvite");
    return;
  }
  psInvite->m_bSeen = false;
  DWORD dwOld = GetSquadMgr()->m_cSolicits.GetCount();
  SSolicitEntry sEntry;
  sEntry.m_cName.Format("%s", psInvite->m_szName);
  sEntry.m_dwId = psInvite->m_dwId;
  GetSquadMgr()->m_cSolicits.Add(sEntry);
  g_cLog.Printf(
      "CAOAWorld::AddSolicitation %ld of %ld adding %s %ld oldcount[%ld] "
      "new[%ld]",
      psInvite->m_dwIndex, psInvite->m_dwTotal, psInvite->m_szName,
      psInvite->m_dwId, dwOld, GetSquadMgr()->m_cSolicits.GetCount());
}

// FUNCTION: AOA_2_8_0 0x4A62C0
// ?SetOffline@CAOAWorld@@QAEX_N@Z
void CAOAWorld::SetOffline(bool bOffline) {
  m_bOffline = bOffline;
  m_pcTerrainObjects->m_bOffline = bOffline;
  m_bUnusedHelpAllowed = !bOffline;
}

// FUNCTION: AOA_2_8_0 0x4A62F0
// ?ResetHud@CAOAWorld@@QAEXXZ
void CAOAWorld::ResetHud() {
  if (!m_pcPrefs) return;
  memset(m_pcPrefs->m_asOptions, 0, sizeof(m_pcPrefs->m_asOptions));
  m_pcPrefs->m_asOptions[HUD_CHAT].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_DAMAGE].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_USERS].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_TARGET_1].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_TARGET_2].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_TARGET_3].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_UNUSED_A].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_UNUSED_B].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_RADAR].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_RANGE].m_bOn = true;
  m_pcPrefs->m_asOptions[HUD_GAME_INFO].m_bOn = true;
}

// FUNCTION: AOA_2_8_0 0x4A6380
// ?SetSelfThrust@CAOAWorld@@QAEXGG@Z
void CAOAWorld::SetSelfThrust(WORD wAccel, WORD wMaxSpeed) {
  GetSelf()->m_sState.m_sLimits.m_usMaxAccel = wAccel;
  GetSelf()->m_sState.m_sLimits.m_usMaxSpeed = wMaxSpeed;
  NotifyViews(GAMEVIEW_KTX_PARAM, (int)GetSelf());
}

// FUNCTION: AOA_2_8_0 0x4A6510
// ?SetSelfTurnRates@CAOAWorld@@QAEXPBUSPacketManueverChange@@@Z
void CAOAWorld::SetSelfTurnRates(const SPacketManueverChange* psRates) {
  if (psRates->m_usYawAccel) {
    m_acSelf[0].m_sState.m_sLimits.m_usMaxYawAccel = psRates->m_usYawAccel;
    m_acSelf[0].m_sState.m_sLimits.m_usMaxYawRate = psRates->m_usYawRate;
  }
  if (psRates->m_usRollAccel) {
    m_acSelf[0].m_sState.m_sLimits.m_usMaxRollAccel = psRates->m_usRollAccel;
    m_acSelf[0].m_sState.m_sLimits.m_usMaxRollRate = psRates->m_usRollRate;
  }
  if (psRates->m_usPitchAccel) {
    m_acSelf[0].m_sState.m_sLimits.m_usMaxPitchAccel = psRates->m_usPitchAccel;
    m_acSelf[0].m_sState.m_sLimits.m_usMaxPitchRate = psRates->m_usPitchRate;
  }
  NotifyViews(GAMEVIEW_KTX_PARAM, (int)&m_acSelf[0]);
}

// FUNCTION: AOA_2_8_0 0x4A66E0
// ?RefillSelf@CAOAWorld@@QAEXH@Z
void CAOAWorld::RefillSelf(int iSelf) { m_acSelf[iSelf].Refill(); }

// TEMPLATE: AOA_2_8_0 0x4B5660
// ?Remove@?$CVarArray@USArenaListEntry@@@@QAEXJJ@Z

#if AOA_VERSION >= AOA_2_8_2
// The own ship gets another vessel: keeps the shield's share, and in flight
// puts the ship somewhere else.
// FUNCTION: AOA_2_8_2 0x4A71E0
// FUNCTION: AOA_2_9_2 0x4A4310
// ?PrepareVesselSwap@CAOAWorld@@QAEXXZ
void CAOAWorld::PrepareVesselSwap() {
  CPlayer* pcSelf = GetSelf();
  m_fShieldShare = 0.0f;
  if (pcSelf->m_pcSceneObj) {
    CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
    if (pcShield) m_fShieldShare = pcShield->m_fLevel / pcShield->m_fMax;
  }
  if (!g_pcScene->m_bFlightModeActive) return;
  if (pcSelf->m_bInSafeZone)
    g_cLog.Printf("In safezone. changing vessel");
  else {
    g_cLog.Printf("NOT in safezone. changing vessel");
    pcSelf->m_sState.SetPos(
        (float)g_pcRandom->RandInt(-NEW_SHIP_SPREAD, NEW_SHIP_SPREAD),
        (float)g_pcRandom->RandInt(-NEW_SHIP_SPREAD, NEW_SHIP_SPREAD),
        (float)g_pcRandom->RandInt(-NEW_SHIP_SPREAD, NEW_SHIP_SPREAD));
    pcSelf->m_sState.SetVelocity(0.0f, 0.0f, 0.0f);
    if (pcSelf->m_dwKillerTime + KILLER_TIME < g_pcTime->m_dwNow)
      pcSelf->GetPlayer()->m_iDeaths++;
    else
      DoHaveDiedTrivia(pcSelf, FindSelfByNetId(pcSelf->m_dwKiller));
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x4A6700
// ?SwapVessel@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::SwapVessel(const char* pcVessel) {
  if (!pcVessel) return;
  CPlayer* pcSelf = GetSelf();
#if AOA_VERSION >= AOA_2_8_2
  PrepareVesselSwap();
#else
  m_fShieldShare = 0.0f;
  if (pcSelf->m_pcSceneObj) {
    CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
    if (pcShield) m_fShieldShare = pcShield->m_fLevel / pcShield->m_fMax;
  }
#endif
  pcSelf->m_fBounty = 0.0f;
#if AOA_VERSION < AOA_2_8_2
  if (pcSelf->m_bInSafeZone)
    g_cLog.Printf("In safezone. changing vessel [%s]", pcVessel);
  else {
    g_cLog.Printf("NOT in safezone. changing vessel [%s]", pcVessel);
    pcSelf->m_sState.SetPos(
        (float)g_pcRandom->RandRange(-NEW_SHIP_SPREAD, NEW_SHIP_SPREAD),
        (float)g_pcRandom->RandRange(-NEW_SHIP_SPREAD, NEW_SHIP_SPREAD),
        (float)g_pcRandom->RandRange(-NEW_SHIP_SPREAD, NEW_SHIP_SPREAD));
    pcSelf->m_sState.SetVelocity(0.0f, 0.0f, 0.0f);
    if (pcSelf->m_dwKillerTime + KILLER_TIME < g_pcTime->m_dwNow)
      pcSelf->GetPlayer()->m_iDeaths++;
    else
      DoHaveDiedTrivia(pcSelf, FindSelfByNetId(pcSelf->m_dwKiller));
  }
#endif
  GetAIScripts()->RemoveObject(pcSelf);
  ChangeObjectVessel(pcSelf, pcVessel, OBJECT_DATABASE_FILE);
  if (m_fShieldShare != 0.0f && pcSelf->m_pcSceneObj) {
    CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
    if (pcShield) pcShield->SetLevel(pcShield->m_fMax * m_fShieldShare);
  }
}

// FUNCTION: AOA_2_8_0 0x4A6930
// ?SetSelfShip@CAOAWorld@@QAEXPAUSSelfShipData@@@Z
void CAOAWorld::SetSelfShip(SSelfShipData* psData) {
  CPlayer* pcSelf;
  if (psData->m_bySelf == 0u) {
    pcSelf = GetSelf();
#if AOA_VERSION >= AOA_2_8_2
    PrepareVesselSwap();
#else
    m_fShieldShare = 0.0f;
    if (pcSelf->m_pcSceneObj) {
      CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
      if (pcShield) m_fShieldShare = pcShield->m_fLevel / pcShield->m_fMax;
    }
#endif
  } else {
    pcSelf = &m_acSelf[psData->m_bySelf];
    m_fShieldShare = 0.0f;
  }
  m_pcScripts->RemoveObject(pcSelf);
  ChangeObjectVesselCustom(pcSelf, psData);
  if (m_fShieldShare != 0.0f && GetSelf()->m_pcSceneObj) {
    CShipSystem* pcShield = GetSelf()->m_pcSceneObj->FindByName("Shield");
    if (pcShield) pcShield->m_fLevel = pcShield->m_fMax * m_fShieldShare;
  }
}

// FUNCTION: AOA_2_8_0 0x4A6A00
// ?DoesObjectHaveTurrets@CAOAWorld@@QAE_NPAVCGameShip@@@Z
// True when one of pcObject's gun systems is a turret.
bool CAOAWorld::DoesObjectHaveTurrets(CGameShip* pcObject) {
  if (!pcObject) return false;
  CSceneObj* pcSceneObj = pcObject->m_pcSceneObj;
  if (!pcSceneObj) {
    g_cLog.Printf("WARNING ::DoesObjectHaveTurrets pcSceneObj NULL");
    return false;
  }
  for (CShipSystem* pcSys = pcSceneObj->Get(ceSystemGun); pcSys;
       pcSys = pcSceneObj->GetNext()) {
    if (((CGunSystemData*)pcSys)->m_dwGunType == ceSystemTurret) return true;
  }
  return false;
}

// Makes sure that pcObject has an AI, and each of its turrets too.
// FUNCTION: AOA_2_8_0 0x4A6A60
// ?EnumerateTurrets@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::EnumerateTurrets(CGameShip* pcObject) {
  CSceneObj* pcSceneObj = pcObject->m_pcSceneObj;
#if AOA_VERSION >= AOA_2_9_2
  if (!pcSceneObj) return;
  int iClass = pcSceneObj->m_iObjClass;
  if (iClass == OBJCLASS_CAPSHIP && !pcObject->m_pcAI) {
#else
  if (!pcSceneObj) {
    g_cLog.Printf("WARNING ::EnumerateTurrets pcSceneObj NULL");
    return;
  }
  int iClass = pcSceneObj->m_iObjClass;
  if (iClass == OBJCLASS_CAPSHIP) {
#endif
    CObjectAI* pcAI = new CObjectAI;
    if (!m_pcScripts->ObjectToAI(pcObject, NULL, pcAI, "gen_idle.scr",
                                 SCRIPT_FILE)) {
      g_cLog.Printf("WARNING: EnumerateTurrets(%s) unable to attach main AI",
                    pcObject->m_szName);
      delete pcAI;
      return;
    }
    pcAI->Start();
    if (pcAI->m_pcTargeting) pcAI->m_pcTargeting->SetRange(AI_TARGET_RANGE);
  }
  for (CShipSystem* pcSystem = pcSceneObj->Get(ceSystemGun); pcSystem;
       pcSystem = pcSceneObj->GetNext()) {
    if (((CGunSystemData*)pcSystem)->m_dwGunType == ceSystemTurret) {
#if AOA_VERSION >= AOA_2_9_2
      CGunSystemData* pcGun = (CGunSystemData*)pcSystem;
      pcGun->m_usMuzzleSpeed = pcGun->GetMuzzleSpeed() * TURRET_SPEED_FACTOR;
      pcGun->m_usShotLife = pcGun->GetShotLife() * TURRET_LIFE_FACTOR;
      m_pcScripts->ObjectToAI(pcObject, pcSystem, new CTurretAI, TURRET_SCRIPT,
                              SCRIPT_FILE);
#else
      CTurretAI* pcAI = new CTurretAI;
      if (!m_pcScripts->ObjectToAI(pcObject, pcSystem, pcAI, TURRET_SCRIPT,
                                   SCRIPT_FILE))
        delete pcAI;
#endif
    }
  }
}

// A vector times a number, part by part.
static inline void ScaleVector(CVector& rvVec, float fScale) {
  rvVec.x *= fScale;
  rvVec.y *= fScale;
  rvVec.z *= fScale;
}

// Puts a ship's state at a point.
static inline void PlaceState(SShipState* psState, const D3DVECTOR* pvPos) {
  psState->SetPos(pvPos->x, pvPos->y, pvPos->z);
}

// Puts its model there.
static inline void PlaceGfx(CGfxObj* pcGfxObj, const D3DVECTOR* pvPos) {
  pcGfxObj->SetPos(pvPos->x, pvPos->y, pvPos->z);
}

// How much its shield holds.
static inline void SetMaxShield(CGameShip* pcShip, float fMax) {
  pcShip->m_fMaxShield = fMax;
}

// How well its pilot aims at best.
static inline void SetMaxAccuracy(CObjectAI* pcAI, float f) {
  pcAI->m_fMaxAccuracy = f;
}

// The node that holds a model's place and turn.
static inline CGfxKtx* GetModel(CGfxObj* pcGfxObj) {
  return &pcGfxObj->m_cNode;
}

// Dates a state back by the way from the server, half the round trip.
static inline void SubtractPing(SShipState* psState, DWORD dwPing) {
  psState->m_dwTime -= dwPing / PING_WAYS;
}

// The length as this function works it out: x first, rounded to float.
static inline void MakeUnit(CVector& rvDir) {
  float fLen = (float)sqrt((float)(rvDir.x * rvDir.x) + rvDir.y * rvDir.y +
                           rvDir.z * rvDir.z);
  rvDir.x /= fLen;
  rvDir.y /= fLen;
  rvDir.z /= fLen;
}

// Makes a new object the missile or torpedo that a ship has fired, starting at
// its mount, and gives it the AI that flies it.
// FUNCTION: AOA_2_8_0 0x4A6BE0
// ?ObjectToMissile@CAOAWorld@@QAEXPAVCGameShip@@PAUSFireMissile@@@Z
void CAOAWorld::ObjectToMissile(CGameShip* pcObj, SFireMissile* psMissile) {
  if (!pcObj) {
    g_cLog.Printf("WARNING ::ObjectToMissile null pcObj");
    return;
  }
  CGameShip* pcObjFiredFrom = FindShipByNetId(psMissile->m_dwOwner);
  CGameShip* pcObjFiredAt = FindShipByNetId(psMissile->m_dwTarget);
  if (!pcObjFiredFrom) {
    g_cLog.Printf("WARNING ::ObjectToMissile null pcObjFiredFrom");
    return;
  }
  if (!pcObjFiredAt) {
    g_cLog.Printf("WARNING ::ObjectToMissile null pcObjFiredAt");
    return;
  }
  // the object gets the shape and the systems of its type of missile
  pcObj->m_pcTargetShip = (CPlayer*)pcObjFiredAt;
  pcObj->m_pcOwner = (CPlayer*)pcObjFiredFrom;
#if AOA_VERSION >= AOA_2_9_2
  pcObj->m_dwArena = pcObjFiredFrom->GetArena();
#endif
  pcObj->m_bUnusedA = false;
  pcObj->m_bReportKill = true;
  pcObj->m_bKeepInSafeZone = true;
  const char* pcType = psMissile->m_szVesselName;
  if (!g_cResMgr.FindObjType(pcType)) {
    g_cLog.Printf(
        "WARNING: CAOAWorld::ObjectToMissile Invalid missile(%s) type", pcType);
    return;
  }
  ChangeObjectVessel(pcObj, pcType, OBJECT_DATABASE_FILE);
  CSceneObj* pcSceneObj = pcObj->m_pcSceneObj;
#line LINE_IN(1237, 1242, 1234)
  AOA_ASSERT(pcSceneObj);
  CMissileSystemData* pcMissile =
      (CMissileSystemData*)pcSceneObj->Get(ceSystemMissile);
  if (!pcMissile) {
    g_cLog.Printf("WARNING: Missile system not found for (%s)", pcType);
    return;
  }
  if (pcObj->m_pcGfxObj)
    pcObj->m_pcGfxObj->SetMargin(MISSILE_HIT_RADIUS -
                                 pcObj->m_pcGfxObj->GetRadius());
  // for the displays: a name, a friend or an enemy, a mark on the radar
  pcObj->m_bMissile = true;
  pcObj->SetLifeTime(pcMissile->GetLifeTime());
  CStr cName;
  cName.Format("M%04d (%s)", (WORD)pcObj->m_dwNetId, pcObjFiredAt->m_szName);
  SetObjectName(pcObj, cName);
  if (pcObjFiredAt == &m_acSelf[0])
    pcObj->SetDisposition(DISP_HOSTILE);
  else
    pcObj->SetDisposition(pcObjFiredFrom->GetDisposition());
  pcObj->m_bFollowsTeam = false;
  pcObj->m_iBlipType = BLIP_MISSILE;
  // it starts out with the place, attitude and speed of the ship that fired it
  SShipState* psState = &pcObj->m_sState;
  pcObj->m_fECCM = pcMissile->m_fECCM;
  pcObj->m_bHasECCM = true;
  *psState = pcObjFiredFrom->m_sState;
  pcObj->m_sState.m_sLimits = pcSceneObj->m_sLimits;
#if AOA_VERSION >= AOA_2_8_2
  psState->m_fEngineOutput = 1.0f;
#endif
  psState->m_vTurnRate.x = 0;
  psState->m_vTurnRate.y = 0;
  psState->m_vTurnRate.z = 0;
  psState->m_fTargetYaw = psState->m_fTargetPitch = psState->m_fTargetRoll = 0;
  psState->m_bAffectedX = false;
  psState->m_bAffectedY = false;
#if AOA_VERSION < AOA_2_8_2
  psState->m_fEngineOutput = 1.0f;
#endif
  if (m_bServer) {
    psState->m_dwTime = g_pcTime->GetNow();
    if (pcObjFiredFrom->IsPlayer())
      SubtractPing(psState, pcObjFiredFrom->m_dwPing);
  } else
    psState->m_dwTime = pcObjFiredFrom->m_sState.m_dwTime;
  // but at the mount where it hung
  CShipSystem* pcMount =
      pcObjFiredFrom->GetSceneObj()->FindByName(psMissile->m_szSystemName);
  CGfxObj* pcGfx;
  CGfxObj* pcGfxObj;
#if AOA_VERSION >= AOA_2_9_2
  pcGfx = pcMount ? GetGfxLink(pcMount) : NULL;
  if (g_pcViewShip) {
    // the ship that stands in for the own one in its cockpit's view
    PlaceState(psState, &g_pcViewShip->m_sState.m_vPos);
    pcGfxObj = g_pcViewShip->GetGfxObj();
    if (pcGfxObj) PlaceGfx(pcGfxObj, &psState->m_vPos);
  } else if (pcGfx) {
#else
  if (pcMount && (pcGfx = GetGfxLink(pcMount)) != NULL) {
#endif
    D3DVECTOR* pvPos = pcGfx->GetWorldPos();
    psState->SetPos(pvPos->x, pvPos->y, pvPos->z);
    pcGfxObj = pcObj->m_pcGfxObj;
    if (pcGfxObj) PlaceGfx(pcGfxObj, pvPos);
  } else {
    PlaceState(psState, &pcObjFiredFrom->m_sState.m_vPos);
    pcGfxObj = pcObj->m_pcGfxObj;
    if (pcGfxObj) PlaceGfx(pcGfxObj, &psState->m_vPos);
  }
  CDx7Api::SView* pView = g_pcScene->GetViewTarget();
  if (pView && pcGfxObj && !m_bServer) {
    CGfxKtx* pcModel = GetModel(GetSelf()->m_pcGfxObj);
    pcGfxObj->UpdateView(pcModel, pView, false);
  }
  pcObj->SetShieldPercent(1.0f);
  SetMaxShield(pcObj, 1.0f);
  pcObj->SetSimpleDamage(true);
  psState->m_vAccel.x = psState->m_vAccel.y = psState->m_vAccel.z = 0;
  psState->m_vTurnAccel.x = psState->m_vTurnAccel.y = psState->m_vTurnAccel.z =
      0;
  // a torpedo gets one push and then has no engine; a missile accelerates and
  // follows its target
  if (pcMissile->m_iKind == MISSILEKIND_TORPEDO) {
    CVector vDir(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
    vDir.Normalize();
    ScaleVector(vDir, TORPEDO_LAUNCH_SPEED);
    psState->SetVelocity(vDir.x + psState->m_vVelocity.x,
                         vDir.y + psState->m_vVelocity.y,
                         vDir.z + psState->m_vVelocity.z);
    psState->m_sLimits.m_usMaxAccel = 0u;
    psState->m_dwControls = 0u;
    pcObj->SyncModel(g_pcTime->GetNow());
    CTorpedoAI* pcAI = new CTorpedoAI;
    if (!GetAIScripts()->ObjectToAI(pcObj, NULL, pcAI, "gen_missile.scr",
                                    SCRIPT_FILE)) {
      g_cLog.Printf("PANIC ::ObjectToMissile Ai script handler returned NULL");
      delete pcAI;
      return;
    }
    pcAI->SetTarget(pcObjFiredAt);
    SetMaxAccuracy(pcAI, psMissile->m_fLock / PERCENT_PER_WHOLE);
    pcAI->Launch(pcObj, pcObjFiredAt);
  } else {
    CVector vDir(pcObj->m_sState.m_vDir.x, pcObj->m_sState.m_vDir.y,
                 pcObj->m_sState.m_vDir.z);
    vDir.Normalize();
    ScaleVector(vDir, (float)pcObj->GetSceneObj()->m_sLimits.m_usMaxAccel);
    psState->m_dwControls = CONTROL_LOCKED_ON | CONTROL_FORWARD;
    psState->m_vAccel.x = vDir.x;
    psState->m_vAccel.y = vDir.y;
    psState->m_vAccel.z = vDir.z;
    vDir.Set(psState->m_vDir.x, psState->m_vDir.y, psState->m_vDir.z);
    MakeUnit(vDir);
    ScaleVector(vDir, MISSILE_LAUNCH_SPEED);
    psState->SetVelocity(vDir.x + psState->m_vVelocity.x,
                         vDir.y + psState->m_vVelocity.y,
                         vDir.z + psState->m_vVelocity.z);
    pcObj->SyncModel(g_pcTime->GetNow());
    CMissileAI* pcMissileAI = new CMissileAI;
    CObjectAI* pcAI = GetAIScripts()->ObjectToAI(
        pcObj, NULL, pcMissileAI, "gen_missile.scr", SCRIPT_FILE);
    if (!pcAI) {
      g_cLog.Printf("PANIC ::ObjectToMissile Ai script handler returned NULL");
      delete pcMissileAI;
      return;
    }
    pcAI->SetTarget(pcObjFiredAt);
    pcMissileAI->Launch(psMissile->m_wSystemId);
    SetMaxAccuracy(pcAI, psMissile->m_fLock / PERCENT_PER_WHOLE);
    if (GetWarningNotify() && pcObjFiredAt == &m_acSelf[0])
      GetWarningNotify()->OnMissile(pcObj, g_pcTime->GetNow());
  }
}

// Not in the exe, the linker dropped it: the text is that of build 2.7.1
// (0x4FD4A0), whose log texts give the names (docs/guesses.md). From 2.8.0 on
// CCollisions does this.
void CollideMissile(CAOAWorld* pcWorld, CGameShip* pcFrom, CGameShip* pcTo) {
  if (!pcFrom) {
    g_cLog.Printf("WARNING ::CollideMissile pcFrom was NULL");
    return;
  }
  if (!pcFrom->GetOwner()) {
    g_cLog.Printf("WARNING ::CollideMissile GetOwner was NULL");
    return;
  }
  if (pcTo) {
    if (pcTo->m_bZone) {
      g_cLog.Printf("WARNING ::CollideMissile pcTo was a zone");
      return;
    }
    if (pcTo == pcFrom->m_pcTargetShip) {
      pcTo->SetAttacker(pcFrom->GetNetId());
      CMissileSystemData* pcSys =
          (CMissileSystemData*)pcFrom->m_pcSceneObj->Get(ceSystemMissile);
      if (!pcSys) {
        g_cLog.Printf("CAOAWorld::CollideMissile null pcSys [%s]->[%s]",
                      pcFrom->GetName(), pcTo->GetName());
        return;
      }
      if (pcTo->m_bSimpleDamage) pcTo->DoSimpleDamage(pcSys->GetCracking());
      if (pcWorld->m_bOffline) {
        g_cLog.Printf("::CollideMissile Offline collision");
        pcFrom->DoMissileImpact(pcTo);
        return;
      }
    }
  }
  g_pcComm->SendImpactMissile(SELF_ALL, pcFrom, pcTo, 0u);
  pcFrom->m_bDead = true;
}

// FUNCTION: AOA_2_8_0 0x4A75A0
// ?DoHaveDiedTrivia@CAOAWorld@@QAEXKK@Z
void CAOAWorld::DoHaveDiedTrivia(DWORD dwKilled, DWORD dwKiller) {
  CGameShip* pcKilled = FindShipByNetId(dwKilled);
  CGameShip* pcKiller = FindShipByNetId(dwKiller);
  if (pcKilled) {
    g_cLog.Printf("::DoHaveDiedTrivia valid killed");
    DoHaveDiedTrivia(pcKilled, pcKiller);
  } else
    g_cLog.Printf("::DoHaveDiedTrivia invalid killed");
}

// FUNCTION: AOA_2_8_0 0x4A7820
// ?DoHaveDiedTrivia@CAOAWorld@@QAEXPAVCGameShip@@0@Z
void CAOAWorld::DoHaveDiedTrivia(CGameShip* pcKilled, CGameShip* pcKiller) {
  if (!pcKilled) return;
  pcKilled->Refill();
  pcKilled->m_fBounty = 0.0f;
#if AOA_VERSION >= AOA_2_9_2
  g_cLog.Printf("have died called on [%s]", pcKilled->m_szName);
  g_pcScene->OnObjectDestroyed(pcKilled, pcKilled == GetSelf(),
                               !pcKilled->m_bShowDeath);
#endif
  NotifyViews(GAMEVIEW_OBJECT_DIED, (int)pcKilled);
  if (pcKilled == GetSelf()) {
    if (pcKiller)
      g_pcComm->SendIHaveDied(pcKiller->m_dwNetId);
    else
      g_pcComm->SendIHaveDied(0u);
    m_pcScores->ProcessDeathStats(GetSelf(), GetSelf()->GetPlayer());
    g_cLog.Printf("::DoHaveDiedTrivia before Update View");
    if (FindSelfByNetId(GetSelf()->m_dwKiller)) {
      char szText[KILLED_TEXT_LEN];
#if AOA_VERSION >= AOA_2_9_2
      sprintf(szText, "%s %s", g_pcLocale->GetText(LTEXT_KILLED_BY),
              FindSelfByNetId(GetSelf()->m_dwKiller)->m_szName);
#else
      sprintf(szText, "you have been killed by %s",
              FindSelfByNetId(GetSelf()->m_dwKiller)->m_szName);
#endif
      ShowSceneMessage(szText);
    } else {
#if AOA_VERSION >= AOA_2_9_2
      const char* pcText = g_pcLocale->GetText(LTEXT_KILLED);
      ShowSceneMessage(pcText);
#else
      ShowSceneMessage("you have been killed");
#endif
    }
  } else {
    float fDist = GetSelf()->m_sState.DistanceTo(pcKilled->GetState());
    if (fDist < EXPLOSION_HEARD_RANGE) {
      if (g_pcSound->SetSoundByKinetics(
              ceSoundSHIPEXPLODE, GetSelf()->GetState(), pcKilled->GetState()))
        g_pcSound->Play(ceSoundSHIPEXPLODE, SOUND_ONCE);
      if (fDist < EXPLOSION_FELT_RANGE)
        g_pcFlightEngine->StartShake(
            &GetSelf()->m_sState.m_sShake,
            (1.0f - fDist / EXPLOSION_HEARD_RANGE) * EXPLOSION_SHAKE_STRENGTH,
            EXPLOSION_SHAKE_RATE, EXPLOSION_SHAKE_DECAY);
    }
  }
  if (pcKilled->m_iDormant != SHIP_AWAKE) {
    g_cLog.Printf("TRACE: DoHaveDied (%s) (Dormant)", pcKilled->m_szName);
    if (pcKilled->GetGfxObj()) pcKilled->GetGfxObj()->SetEnabled(false);
    CAOATarget* pcTargets = m_pcTargets;
    for (BYTE i = 0u; i < pcTargets->GetEntryCount(); i++) {
      if (pcTargets->GetEntry(i) == pcKilled)
        pcTargets->StepTarget(true, pcKilled->m_iDisposition, i);
    }
  } else if (pcKilled == GetSelf() || pcKilled->IsPlayer()) {
    pcKilled->m_sState.SetPos(0.0f, 0.0f, 0.0f);
    pcKilled->m_sState.SetVelocity(0, 0, 0);
  }
}

// FUNCTION: AOA_2_8_0 0x4A7B40
// ?UpdateWarnings@CAOAWorld@@QAEXH@Z
void CAOAWorld::UpdateWarnings(int iUnused) {
  if (m_pcWarningIndicatorNotify == NULL) return;
  DWORD i;
  for (i = 0u; i < m_ucMaxPlayers; i++) {
    CGfxObj* pcGfxObj = m_acSelf[i].m_pcGfxObj;
    m_acSelf[i].m_bInWarningRange = false;
    if (pcGfxObj && (DWORD)pcGfxObj->m_fDist < WARNING_RANGE &&
        (m_acSelf[i].m_sState.m_dwControls & CONTROL_FIRE)) {
      m_acSelf[i].m_bInWarningRange =
          IsInWarningRange(&m_acSelf[i].m_sState, &GetSelf()->m_sState);
      if (m_acSelf[i].m_bInWarningRange)
        m_pcWarningIndicatorNotify->OnShipInRange(&m_acSelf[i]);
    }
  }
  for (i = 0u; i < m_usMaxObjects; i++) {
    CGfxObj* pcGfxObj = m_acShips[i].m_pcGfxObj;
    m_acShips[i].m_bInWarningRange = false;
    if (pcGfxObj && (DWORD)pcGfxObj->m_fDist < WARNING_RANGE &&
        (m_acShips[i].m_sState.m_dwControls & CONTROL_FIRE)) {
      m_acShips[i].m_bInWarningRange =
          IsInWarningRange(&m_acShips[i].m_sState, &GetSelf()->m_sState);
      if (m_acShips[i].m_bInWarningRange)
        m_pcWarningIndicatorNotify->OnShipInRange(&m_acShips[i]);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4A7C60
// ?FreeResources@CAOAWorld@@QAEXXZ
void CAOAWorld::FreeResources() {
  m_pcSettings->PutData("aoa_settings", m_pcPrefs, 1, sizeof(CPrefs),
                        DATA_CIPHER_FILE_KEY, DATA_COMPRESS);
}

// FUNCTION: AOA_2_8_0 0x4A7C90
// ?GetObjectA@CAOAWorld@@QAEPAVCGameShip@@K_N@Z
CGameShip* CAOAWorld::GetObject(DWORD dwId, bool bOnline) {
  CPlayer* pcSelf = AllocNewPlayer(0, dwId);
  pcSelf->m_bOnline = bOnline;
  bool bOffline = !bOnline;
  m_bOffline = bOffline;
  m_pcTerrainObjects->m_bOffline = bOffline;
  m_bUnusedHelpAllowed = !bOffline;
  return pcSelf;
}

// Takes a place for a new object, by its net id, at an index or a free one, and
// announces it. An object that is still in the place is removed.
// FUNCTION: AOA_2_8_0 0x4A7CD0
// ?AllocNewObject@CAOAWorld@@QAEPAVCGameShip@@HJK@Z
CGameShip* CAOAWorld::AllocNewObject(int iType, long lIndex, DWORD dwId) {
  CGameShip* pcShip;
  // get a ship: a new one for the target table, one of the terrain, or a free
  // place in the table of ships
  if (iType == OBJECT_TARGET) {
    pcShip = new CGameShip;
    if (!pcShip) {
      g_cLog.Printf(
          "PANIC CAOAWorld::AllocNewObject(target only) new returned NULL");
      return NULL;
    }
    m_cTableShips.Add(pcShip);
    pcShip->m_bLogHits = false;
#if AOA_VERSION < AOA_2_9_2
  } else if (iType == OBJECT_TERRAIN) {
    pcShip = m_pcTerrainObjects->Add(NULL);
    if (!pcShip) {
      g_cLog.Printf(
          "PANIC CAOAWorld::AllocNewObject(terrain) new returned NULL");
      return NULL;
    }
    return pcShip;
#endif
  } else {
    if (!dwId) {
      if (lIndex < 0) lIndex = FindFreeObject(lIndex);
    } else if (lIndex < 0)
      lIndex = (unsigned short)dwId;
    lIndex = (unsigned short)lIndex;
    if (lIndex >= MAX_OBJECTS)
      g_cLog.Printf("WARNING ::AllocNewObject Object %08X out of range",
                    lIndex);
#line LINE_IN(1897, 1902, 1934)
    AOA_ASSERT(lIndex < MAX_OBJECTS);
    pcShip = &m_acShips[lIndex];
    if (pcShip->m_bActive) {
      g_cLog.Printf(
          "[WARNING: AllocNewObject] Object is already Active. current "
          "tag[%x], Index[%x]",
          pcShip->GetNetId(), lIndex);
      RemoveObject(&m_acShips[(unsigned short)lIndex]);
    }
  }
  pcShip->Reset();
  m_ucSelfSerial++;
  // its net id: a given one, or the place with a serial number
  DWORD dwNetId;
  switch (iType) {
    case OBJECT_SHIP:
    case OBJECT_POWERUP:
    case OBJECT_TERRAIN:
    case OBJECT_MISSILE:
      if (dwId)
        dwNetId = dwId;
      else
        dwNetId = ((m_ucSelfSerial | (NETID_SHIP >> NETID_KIND_SHIFT))
                   << NETID_KIND_SHIFT) |
                  lIndex;
      break;
    case OBJECT_TARGET:
      dwNetId = lIndex | (NETID_TABLE | SHIPID_TABLE);
      break;
    default:
      g_cLog.Printf("PANIC CAOAWorld::AllocNewObject unrecognized [%d]", iType);
      dwNetId = 0u;
      break;
  }
  pcShip->m_dwNetId = dwNetId;
  pcShip->Activate();
  CountObject(pcShip);
  switch (iType) {
    case OBJECT_TARGET:
#if AOA_VERSION >= AOA_2_9_2
      pcShip->SetTerrainType(TERRAIN_FLY_THROUGH);
#else
      pcShip->SetTerrainType(TERRAIN_TARGET);
      pcShip->m_bSolid = false;
#endif
      pcShip->SetTerrain(true);
      break;
    case OBJECT_TERRAIN:
      pcShip->SetTerrain(true);
      break;
    case OBJECT_MISSILE:
      pcShip->m_bMissile = true;
      break;
    case OBJECT_POWERUP:
      pcShip->m_bPowerup = true;
      break;
  }
  // tell the collisions and the windows
  if (m_pcCollisions && iType != OBJECT_TARGET)
    m_pcCollisions->OnObjectCreated(pcShip);
  NotifyViews(GAMEVIEW_OBJECT_ALLOCATED, (int)pcShip);
  return pcShip;
}

// FUNCTION: AOA_2_8_0 0x4A81A0
// ?AllocNewPlayer@CAOAWorld@@QAEPAVCPlayer@@JK@Z
CPlayer* CAOAWorld::AllocNewPlayer(long lIndex, DWORD dwId) {
  if (!dwId) {
    if (lIndex < 0) {
      for (unsigned int i = 1u; i < MAX_PLAYERS; i++) {
        if (!m_acSelf[i].m_bActive) {
          lIndex = i;
          break;
        }
      }
    }
  } else if (lIndex < 0)
    lIndex = (unsigned short)dwId;
  lIndex = (unsigned short)lIndex;
  m_ucSelfSerial++;
  DWORD dwNetId = dwId;
  if (!dwNetId)
    dwNetId = ((short)(m_ucSelfSerial | (NETID_SELF >> NETID_KIND_SHIFT))
               << NETID_KIND_SHIFT) |
              lIndex;
  bool bNew = true;
  if ((unsigned short)lIndex == (unsigned short)m_acSelf[0].m_dwNetId) {
    lIndex = 0;
    bNew = false;
  } else {
#line LINE_IN(2016, 2021, 2052)
    AOA_ASSERT(lIndex < MAX_PLAYERS);
  }
  CPlayer* pcSelf = &m_acSelf[lIndex];
  if (pcSelf->m_bActive && lIndex) {
    g_cLog.Printf(
        "[WARNING: AllocNewPlayer]  Player is already Active. Current tag[%x], "
        "New tag[%x]",
        pcSelf->m_dwNetId, dwNetId);
    RemovePlayer((BYTE)lIndex);
  }
  if (bNew) pcSelf->Reset();
  pcSelf->m_dwNetId = dwNetId;
  pcSelf->Activate();
  if ((BYTE)pcSelf->m_dwNetId >= m_ucMaxPlayers)
    m_ucMaxPlayers = (BYTE)pcSelf->m_dwNetId + 1u;
  if (m_pcCollisions) m_pcCollisions->OnObjectCreated(pcSelf);
  g_cLog.Printf(
      "[AllocNewPlayer]: New Player (wanted 0x%08X) Tag[%d][0x%08X] [%s]", dwId,
      lIndex, pcSelf->m_dwNetId, pcSelf->m_szName);
  NotifyViews(GAMEVIEW_SELF_ADDED, (int)pcSelf);
  return pcSelf;
}

// FUNCTION: AOA_2_8_0 0x4A8490
// ?SetObjectName@CAOAWorld@@QAEXPAVCGameShip@@PBD@Z
void CAOAWorld::SetObjectName(CGameShip* pcShip, const char* pcName) {
  if (pcShip && pcName) {
    pcShip->SetName(pcName, SETNAME_QUIET);
    NotifyViews(GAMEVIEW_OBJECT_NAME, (int)pcShip);
  }
}

// FUNCTION: AOA_2_8_0 0x4A8630
// ?SetObjectDormant@CAOAWorld@@QAEXPAVCGameShip@@H@Z
void CAOAWorld::SetObjectDormant(CGameShip* pcObj, int iState) {
  if (!pcObj) {
    g_cLog.Printf("WARNING -- CAOAWorld::SetObjectDormant null pcObj");
    return;
  }
  pcObj->m_iDormant = iState;
  if (m_bServer) {
    for (int i = 1; i < m_ucMaxPlayers; i++) {
      if (m_acSelf[i].IsOnline())
        g_pcComm->SendDisableObject(i, (unsigned short)pcObj->m_dwNetId,
                                    iState);
    }
  } else
    g_pcComm->SendShipKilled(0u, pcObj);
}

// FUNCTION: AOA_2_8_0 0x4A86E0
// ?LoadPlayer@CAOAWorld@@QAEPAVCPlayer@@PAUSLoadPlayer@@@Z
CPlayer* CAOAWorld::LoadPlayer(SLoadPlayer* psPlayer) {
  if (memcmp(&s_sLastLoadPlayer, psPlayer, sizeof(SLoadPlayer)) == 0) {
    g_cLog.Printf("WARNING: multiple load for player [%s].",
                  psPlayer->m_cPlayer.m_szName);
    CPlayer* pcOld = FindSelfByNetId(psPlayer->m_dwNetId);
    if (pcOld && pcOld->m_bActive) return pcOld;
  }
  CPlayer* pcOld = FindSelfByNetId(psPlayer->m_dwNetId);
  if (pcOld && pcOld != GetSelf() &&
      strcmp(psPlayer->m_cPlayer.m_szName, pcOld->m_szName) == 0) {
    g_cLog.Printf("WARNING<2>: multiple load for player [%s].",
                  psPlayer->m_cPlayer.m_szName);
    return pcOld;
  }
  CPlayer* pcPlayer = AllocNewPlayer(psPlayer->m_dwNetId & NETID_INDEX_MASK,
                                     psPlayer->m_dwNetId);
  m_pcScripts->RemoveObject(pcPlayer);
  if (psPlayer->m_bHasPlayer) pcPlayer->SetPlayerInfo(&psPlayer->m_cPlayer);
  pcPlayer->m_sState.SetPos(psPlayer->m_fX, psPlayer->m_fY, psPlayer->m_fZ);
  if (psPlayer->m_dwTeamTag)
    SetObjectTeam(pcPlayer, psPlayer->m_szTeam, psPlayer->m_dwTeamTag);
  pcPlayer->SetOwnTeamSlot(psPlayer->m_ucOwnTeamSlot);
  pcPlayer->SetOtherTeamSlot(psPlayer->m_ucOtherTeamSlot);
  pcPlayer->SetAttitudeByTeam(GetSelf()->m_pcTeam);
#if AOA_VERSION >= AOA_2_9_2
  if (psPlayer->m_dwArena)
    pcPlayer->m_dwArena = psPlayer->m_dwArena;
  else
    pcPlayer->m_dwArena = GetSelf()->m_dwArena;
#endif
#if AOA_VERSION >= AOA_2_8_2
  DWORD dwSquad = pcPlayer->GetPlayer()->m_dwSquad;  // (never used)
#else
  g_pcComm->SetSquad(psPlayer->m_cPlayer.m_dwSquad);
#endif
  DWORD dwBlipType = g_cLoginInfo.GetPlayerBlipType(psPlayer->m_cPlayer.m_dwId);
  if (dwBlipType) pcPlayer->m_iBlipType = dwBlipType;
  s_sLastLoadPlayer = *psPlayer;
  ChangeObjectVessel(pcPlayer, psPlayer->m_szVesselName,
                     psPlayer->m_szDataBaseName);
  pcPlayer->m_bSimpleDamage = false;
#if AOA_VERSION >= AOA_2_9_2
  pcPlayer->SetTerrainType(TERRAIN_NONE);
#endif
  NotifyViews(GAMEVIEW_PLAYER_LOADED, (int)pcPlayer);
  g_cLog.Printf("[LoadPlayer complete] [%s] pcPlayer:0x%08X  tag:0x%08X",
                pcPlayer->GetName(), pcPlayer, pcPlayer->GetNetId());
  return pcPlayer;
}

// What LoadObject sets in a new object.
static inline void SetDeathType(CGameShip* pcShip, DWORD dwType) {
  pcShip->m_dwDeathType = dwType;
}
static inline void SetDormant(CGameShip* pcShip, int iDormant) {
  pcShip->m_iDormant = iDormant;
}
static inline void SetReportKill(CGameShip* pcShip, bool bReport) {
  pcShip->m_bReportKill = bReport;
}
static inline void SetSnapToServer(CGameShip* pcShip, bool bSnap) {
  pcShip->m_bSnapToServer = bSnap;
}
static inline void SetOwner(CGameShip* pcShip, CPlayer* pcOwner) {
  pcShip->m_pcOwner = pcOwner;
}
#if AOA_VERSION >= AOA_2_9_2
static inline void SetArena(CGameShip* pcShip, DWORD dwArena) {
  pcShip->m_dwArena = dwArena;
}
#endif

// Makes an object from the data of the server or of a mission. One that is here
// already is returned as it is.
// FUNCTION: AOA_2_8_0 0x4A8A80
// ?LoadObject@CAOAWorld@@QAEPAVCGameShip@@PAUSLoadObject@@@Z
CGameShip* CAOAWorld::LoadObject(SLoadObject* psObject) {
  CGameShip* pcShip;
  if (!psObject) return NULL;
  // an object that is here already is not loaded again
  if (psObject->m_dwNetId) {
    CGameShip* pcOld = FindShipByNetId(psObject->m_dwNetId);
    if (pcOld && pcOld->m_bActive) return pcOld;
  }
  // the server's number decides the place in the list
  if (psObject->m_dwNetId) {
    pcShip = AllocNewObject(OBJECT_SHIP, ANY_FREE_PLACE, psObject->m_dwNetId);
    if (pcShip != GetShip((unsigned short)psObject->GetNetId()))
      g_cLog.Printf(
          "WARNING CAOAWorld::LoadObject [%s][0x%08X]->[0x%08X]?! DID NOT GET "
          "MY INDEX",
          psObject->m_szName, psObject->m_dwNetId, pcShip->GetNetId());
  } else
    pcShip = AllocNewObject(OBJECT_SHIP, ANY_FREE_PLACE, 0u);
  GetAIScripts()->RemoveObject(pcShip);
  // name, place and life time
  SetObjectName(pcShip, psObject->m_szName);
  pcShip->SetLifeTime(psObject->m_dwLifeTime);
  pcShip->m_sState.SetPos(psObject->m_fX, psObject->m_fY, psObject->m_fZ);
  pcShip->m_sState.SetVelocity(0, 0, 0);
  pcShip->SetTerrainType(psObject->m_iTerrainType);
#if AOA_VERSION >= AOA_2_9_2
  if (psObject->m_dwArena)
    SetArena(pcShip, psObject->m_dwArena);
  else
    SetArena(pcShip, GetSelf()->m_dwArena);
#endif
  // its team, and with it what the player thinks of it
  if (psObject->m_dwTeamTag)
    m_pcteamHdlr->ObjectToTeam(pcShip, psObject->m_szTeam,
                               psObject->m_dwTeamTag);
  else
    SetObjectToNumberTeam(pcShip, FIRST_LONER_TEAM);
  pcShip->SetOwnTeamSlot(psObject->m_ucOwnTeamSlot);
  pcShip->SetOtherTeamSlot(psObject->m_ucOtherTeamSlot);
  pcShip->SetAttitudeByTeam(GetSelf()->GetTeam());
  if (psObject->m_bTarget)
    GetTargets()->SetTarget(pcShip, TARGETWINDOW_CURRENT);
  SetDeathType(pcShip, DEATH_NEVER);
  // what kind of terrain it is
  if (psObject->m_iTerrainType != TERRAIN_NONE) {
#if AOA_VERSION < AOA_2_9_2
    pcShip->SetTerrain(true);
#endif
    switch (psObject->m_iTerrainType) {
      case TERRAIN_FLAG:
        pcShip->SetDispSlot(DISPSLOT_UNFRIENDLY);
        pcShip->SetBlipType(BLIP_FLAG);
        break;
      case TERRAIN_TURRET:
        GetAIScripts()->ObjectToAI(pcShip, NULL, new CTurretAI, TURRET_SCRIPT,
                                   SCRIPT_FILE);
        SetDormant(pcShip, SHIP_AWAKE);
        SetDeathType(pcShip, DEATH_DISABLED_TIMED);
        SetReportKill(pcShip, true);
        pcShip->SetBlipType(BLIP_TURRET);
        break;
      case TERRAIN_CAPTURE_FLAG:
        SetSnapToServer(pcShip, true);
        pcShip->SetBlipType(BLIP_CAPTURE_FLAG);
        break;
      case TERRAIN_TEAM_FLAG:
        SetSnapToServer(pcShip, true);
        pcShip->SetBlipType(BLIP_TEAM_FLAG);
        break;
      case TERRAIN_WARPGATE:
        // the other end of the gate
        pcShip->m_sState.m_vTargetPos.x = psObject->m_vGateExit.x;
        pcShip->m_sState.m_vTargetPos.y = psObject->m_vGateExit.y;
        pcShip->m_sState.m_vTargetPos.z = psObject->m_vGateExit.z;
        break;
#if AOA_VERSION >= AOA_2_9_2
      case TERRAIN_FLY_THROUGH:
        // nothing collides with it
        pcShip->SetDispSlot(DISPSLOT_FRIENDLY);
        GetCollisions()->OnObjectGone(pcShip);
        break;
#endif
    }
  }
  SetOwner(pcShip, (CPlayer*)FindShipByNetId(psObject->m_dwOwnerId));
  // the vessel with its systems and its model
  ChangeObjectVessel(pcShip, psObject->m_szVesselName,
                     psObject->m_szDataBaseName);
  NotifyViews(GAMEVIEW_OBJECT_LOADED, (int)pcShip);
  return pcShip;
}

// FUNCTION: AOA_2_8_0 0x4A90B0
// ?OnObjectCreated@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::OnObjectCreated(CGameShip* pcObject) {
  NotifyViews(GAMEVIEW_OBJECT_CREATED, (int)pcObject);
  if (m_pcCollisions) m_pcCollisions->OnObjectCreated(pcObject);
}

// FUNCTION: AOA_2_8_0 0x4A9240
// ?GetECMShift@CAOAWorld@@QAEMMMMMM@Z
float CAOAWorld::GetECMShift(float fDist, float fECCM, float fECM, float fSpeed,
                             float fBreakEvenDist) {
  if (fBreakEvenDist == -1.0f) fBreakEvenDist = m_fEWBreakEvenDist;
  float fShare = fBreakEvenDist / (fDist + fBreakEvenDist);
  return (fShare * fECCM - (1.0f - fShare) * fECM) * m_fEWEffectiveness;
}

// FUNCTION: AOA_2_8_0 0x4A9290
// ?GetECCMRange@CAOAWorld@@QAEMMMMM@Z
float CAOAWorld::GetECCMRange(float fDist, float fECM, float fUnused,
                              float fBreakEvenDist) {
  if (fBreakEvenDist == -1.0f) fBreakEvenDist = m_fEWBreakEvenDist;
  return (fDist + fBreakEvenDist) / fBreakEvenDist * fECM - fECM;
}

// FUNCTION: AOA_2_8_0 0x4A92D0
// ?RemovePlayer@CAOAWorld@@QAEXE@Z
void CAOAWorld::RemovePlayer(BYTE ucSelf) {
  CPlayer* pcSelf = &m_acSelf[ucSelf];
#if AOA_VERSION >= AOA_2_9_2
  g_cLog.Printf("Removing Player [%s] tag[%x]", pcSelf->m_szName,
                pcSelf->m_dwNetId);
#endif
  g_cLog.Printf("[RemovePlayer]: Player Tag[0x%x]", pcSelf->m_dwNetId);
  NotifyViews(GAMEVIEW_SELF_REMOVED, (int)pcSelf);
  ReleaseShip(pcSelf);
  OnEnterSafeZone(pcSelf);
  pcSelf->Reset();
  if (pcSelf->GetGfxObj()) pcSelf->GetGfxObj()->Clear();
  if (m_ucMaxPlayers == ucSelf + 1u) {
    for (; ucSelf > 0u; ucSelf--) {
      if (m_acSelf[ucSelf].m_bActive) break;
    }
    m_ucMaxPlayers = ucSelf + 1u;
  }
}

// FUNCTION: AOA_2_8_0 0x4A9460
// ?RemoveShip@CAOAWorld@@QAEXG@Z
// FUNCTION: AOA_2_9_2 0x4A7170
// ?RemoveShip@CAOAWorld@@QAEXG_N@Z
#if AOA_VERSION >= AOA_2_9_2
void CAOAWorld::RemoveShip(unsigned short usNetId, bool bDestroyed) {
  RemoveObject(&m_acShips[usNetId], bDestroyed);
}
#else
void CAOAWorld::RemoveShip(unsigned short usNetId) {
  RemoveObject(&m_acShips[usNetId]);
}
#endif

// Makes the entry of a removed ship empty.
static inline void ResetShip(CGameShip* pcShip) { pcShip->Reset(); }

// FUNCTION: AOA_2_8_0 0x4A9490
// ?RemoveObject@CAOAWorld@@QAEXPAVCGameShip@@@Z
// FUNCTION: AOA_2_9_2 0x4A71A0
// ?RemoveObject@CAOAWorld@@QAEXPAVCGameShip@@_N@Z
#if AOA_VERSION >= AOA_2_9_2
void CAOAWorld::RemoveObject(CGameShip* pcShip, bool bDestroyed) {
  g_cLog.Printf("Removing [%s] blowing up[%s]", pcShip->m_szName,
                bDestroyed ? "true" : "false");
  if (pcShip->m_bMissile) bDestroyed = true;
  if (m_pcScripts->FindParams(pcShip) || pcShip->m_psMission || bDestroyed) {
    g_cLog.Printf("updating view");
    g_pcScene->OnObjectDestroyed(pcShip, pcShip == GetSelf(),
                                 pcShip->m_bShowDeath ? false : bDestroyed);
    NotifyViews(GAMEVIEW_OBJECT_DIED, (int)pcShip);
  }
#else
void CAOAWorld::RemoveObject(CGameShip* pcShip) {
  if (pcShip->m_bMissile || m_pcScripts->FindParams(pcShip))
    NotifyViews(GAMEVIEW_OBJECT_DIED, (int)pcShip);
#endif
  NotifyViews(GAMEVIEW_OBJECT_REMOVED, (int)pcShip);
  if (GetWarningNotify() && pcShip->m_bMissile &&
      pcShip->m_pcTargetShip == GetSelf())
    GetWarningNotify()->OnShipGone(pcShip);
  ReleaseShip(pcShip);
  GetSpawnHdlr()->ClearSpawnedObject(pcShip);
  ResetShip(pcShip);
  if (pcShip->m_pcGfxObj) pcShip->m_pcGfxObj->Clear();

  unsigned short usShip = (unsigned short)pcShip->m_dwNetId;
  if (m_usMaxObjects == usShip + 1u) {
    for (; usShip > 0u; usShip--) {
      if (m_acShips[usShip].m_bActive) break;
    }
    m_usMaxObjects = usShip + 1u;
  }
}

// FUNCTION: AOA_2_8_0 0x4A96B0
// ?RemoveObjects@CAOAWorld@@QAEXPBK@Z
void CAOAWorld::RemoveObjects(const DWORD* pdwIds) {
  int i = 0;
  const DWORD* pdwId = pdwIds;
  for (; i < MAX_REMOVED_OBJECTS; i++, pdwId++) {
    if (*pdwId == 0u) return;
    CGameShip* pcShip = FindShipByNetId(*pdwId);
    if (pcShip != NULL) RemoveObject(pcShip);
  }
}

#if AOA_VERSION >= AOA_2_9_2
// Takes the ships of a mission that ends out of the game.
// FUNCTION: AOA_2_9_2 0x4A7580
// ?RemoveMissionShips@CAOAWorld@@QAEXPAVCMission@@@Z
void CAOAWorld::RemoveMissionShips(CMission* pcMission) {
  for (unsigned short i = 0u; i < m_usMaxObjects; i++) {
    CGameShip* pcShip = GetShip(i);
    if (pcShip->m_bActive && pcShip->m_psMission &&
        pcShip->m_psMission->m_pcMission == pcMission)
      RemoveObject(pcShip);
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x4A9800
// ?AddBotShip@CAOAWorld@@QAEPAVCGameShip@@PBD00MMM@Z
CGameShip* CAOAWorld::AddBotShip(const char* pcName, const char* szVesselName,
                                 const char* szDataBaseName, float fX, float fY,
                                 float fZ) {
  CGameShip* pcShip = AllocNewObject(OBJECT_SHIP, 0, 0u);
  pcShip->m_dwDeathType = DEATH_DISABLED_TIMED;
  pcShip->m_iBlipType = BLIP_TURRET;
  pcShip->m_fMaxShield = TURRET_SHIELD;
  pcShip->SetShieldPercent(TURRET_SHIELD);
  SetObjectToBotTeam(pcShip);
  pcShip->m_iOwnTeamSlot = DISPSLOT_FRIENDLY;
  pcShip->m_iOtherTeamSlot = DISPSLOT_HOSTILE;
  pcShip->m_sState.SetPos(fX, fY, fZ);
  pcShip->m_bUnusedB = false;
  pcShip->SetAttitudeByTeam(GetSelf()->m_pcTeam);
  pcShip->Activate();
  pcShip->SetName(pcName, SETNAME_TELL_VIEWS);
  ChangeObjectVessel(pcShip, szVesselName, szDataBaseName);
  UpdateWarnings(1);
  return pcShip;
}

// FUNCTION: AOA_2_8_0 0x4A9980
// ?SetMentorMode@CAOAWorld@@QAEX_N@Z
void CAOAWorld::SetMentorMode(bool bOn) {
  if (m_acSelf[0].IsOnline())
    g_pcComm->SendSetMentorMode(0u, m_acSelf[0].m_dwNetId, bOn);
}

// FUNCTION: AOA_2_8_0 0x4A99C0
// ?SpawnMentor@CAOAWorld@@QAEXPBD0MMM@Z
void CAOAWorld::SpawnMentor(const char* pcName, const char* pcType, float fX,
                            float fY, float fZ) {
  if (GetSelf()->IsOnline()) {
    g_pcComm->SendSpawnMentorAI(0u, pcName, pcType, fX, fY, fZ);
    return;
  }
  OnEnterSafeZone(GetSelf());
  CGameShip* pcShip = AddAI(pcType, fX, fY, fZ, NULL);
  pcShip->m_pcOwner = GetSelf();
  pcShip->SetName(pcName, SETNAME_TELL_VIEWS);
  SetObjectToBotTeam(pcShip);
}

#if AOA_VERSION >= AOA_2_9_2
// The character that a player flies with; NULL takes it away.
// FUNCTION: AOA_2_9_2 0x4A7860
// ?SetCharacter@CAOAWorld@@QAEXPAUSCharacter@@PAVCPlayer@@@Z
void CAOAWorld::SetCharacter(SCharacter* psCharacter, CPlayer* pcPlayer) {
  if (!pcPlayer) return;
  if (!psCharacter) {
    pcPlayer->FreeCharacter();
    return;
  }
  SCharacter* psNew = pcPlayer->GetCharacter(true);
  if (!psNew) {
    g_cLog.Printf("CAOAWorld::SetCharacter NULL");
    return;
  }
  *psNew = *psCharacter;
}

// FUNCTION: AOA_2_9_2 0x4A78B0
// ?SetPlayerCharacter@CAOAWorld@@QAEXPAVCPlayerCharacter@@PAVCPlayer@@@Z
void CAOAWorld::SetPlayerCharacter(CPlayerCharacter* pcCharacter,
                                   CPlayer* pcPlayer) {
  if (!pcCharacter || !pcPlayer) return;
  CPlayerCharacter* pcNew = pcPlayer->GetPlayerCharacter(true);
  if (!pcNew) {
    g_cLog.Printf("CAOAWorld::SetPlayerCharacter NULL pc");
    return;
  }
  pcNew->SetValues(pcCharacter->GetValues());
}
#endif

// Tells the part of the AI that aims about a new model.
static inline void SetTargetingGfx(CGameShip* pcShip, CGfxObj* pcGfx) {
  if (pcShip->m_pcAI && pcGfx && pcShip->m_pcAI->m_pcTargeting)
    pcShip->m_pcAI->m_pcTargeting->SetGfxObj(pcGfx);
}

// FUNCTION: AOA_2_8_0 0x4A9AC0
// ?ChangeObjectGfx@CAOAWorld@@QAE_NPAVCGameShip@@PBD@Z
bool CAOAWorld::ChangeObjectGfx(CGameShip* pcShip, const char* pcName) {
  CGfxObj* pcGfx = pcShip->GetGfxObj();
#if AOA_VERSION >= AOA_2_9_2
  if (m_pcScripts) m_pcScripts->RemoveObject(pcShip);
#endif
  if (!pcGfx || pcGfx->m_cName != pcName) {
    if (!pcShip->ChangeGfxObj(pcName)) {
      g_cLog.Printf(
          "WARNING: CAOAWorld::ChangeObjectGfx(...) unable to locate GfxObj "
          "[%s]",
          pcName);
      g_cLog.Printf("SAFETY: assigning safety GfxObj [%s]", "ym");
      if (!ChangeObjectGfx(pcShip, "ym")) {
        g_cLog.Printf("WARNING: GfxObj safety failed!!");
        return false;
      }
      return true;
    }
    NotifyViews(GAMEVIEW_OBJECT_GFX, (int)pcShip);
  } else {
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
    if (!pcGfx->GetMeshLink())
#else
    if (!pcShip->GetGfxObj()->GetMeshLink())
#endif
      NotifyViews(GAMEVIEW_OBJECT_GFX, (int)pcShip);
  }
  pcShip->SyncModel(0u);
  pcGfx = pcShip->GetGfxObj();
  pcShip->GetSceneObj()->SetGfxObj(pcGfx);
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
  if (pcShip->m_pcAI && pcGfx && pcShip->m_pcAI->GetTargeting())
    pcShip->m_pcAI->GetTargeting()->SetGfxObj(pcGfx);
#else
  SetTargetingGfx(pcShip, pcGfx);
#endif
  return true;
}

// Gives a player the vessel that they fitted out in the station: the plain
// vessel, then its systems and pods.
// FUNCTION: AOA_2_8_0 0x4A9D60
// ?ChangeObjectVesselCustom@CAOAWorld@@QAE_NPAVCPlayer@@PAUSSelfShipData@@@Z
bool CAOAWorld::ChangeObjectVesselCustom(CPlayer* pcObject,
                                         SSelfShipData* psConfig) {
  if (!psConfig) {
    g_cLog.Printf("CAOAWorld::ChangeObjectVesselCustom psConfig NULL");
    return false;
  }
  if (!pcObject) {
    g_cLog.Printf("CAOAWorld::ChangeObjectVesselCustom pcObject NULL");
    return false;
  }
  if (!PreLoadObjectVessel(pcObject, psConfig->m_szVesselName,
                           psConfig->m_szDataBaseName))
    return false;
  CSceneObj* pcSystems = pcObject->m_pcSceneObj;
  if (!pcSystems) {
    g_cLog.Printf("CAOAWorld::ChangeObjectVesselCustom null SceneObject");
    return false;
  }
  // empty the racks that get something new
  unsigned int i;
  for (i = 0u; i < SSelfShipData::MAX_ITEMS; i++) {
    if (psConfig->m_asItems[i].m_wId) {
      CShipSystem* pcSystem =
          pcSystems->GetAt(psConfig->m_asItems[i].m_bySystem);
      if (pcSystem->m_iType == ceSystemRackMount)
        ((CMountSystemData*)pcSystem)->RemoveSlots();
    }
  }
  // an item is either a system that replaces the one there, or a pod for a rack
  for (i = 0u; i < SSelfShipData::MAX_ITEMS; i++) {
    m_fShieldPods = 0;
    m_fECMPods = 0;
    m_fScannerPods = 0;
    if (psConfig->m_asItems[i].m_wId) {
#if AOA_VERSION < AOA_2_9_2
      g_cLog.Printf("CAOAWorld::ChangeObjectVesselCustom %ld: [0x%04X]:[%d]", i,
                    psConfig->m_asItems[i].m_wId,
                    psConfig->m_asItems[i].m_bySystem);
#endif
      CShipSystem* pcSystem =
          pcSystems->GetAt(psConfig->m_asItems[i].m_bySystem);
      if (!pcSystem)
        g_cLog.Printf(
            "WARNING CAOAWorld::ChangeObjectVesselCustom no System %ld: "
            "[0x%04X]:[%d]",
            i, psConfig->m_asItems[i].m_wId, psConfig->m_asItems[i].m_bySystem);
      else if (psConfig->m_asItems[i].m_wId & ITEMID_SYSTEM) {
        CShipSystem* pcSrc = g_cResMgr.FindSystem(psConfig->m_asItems[i].m_wId);
        if (pcSrc) {
          if (pcSrc->m_iType != ceSystemGun)
            pcSystem->CopyFrom(pcSrc, true);
          else {
            pcSystem->CopyFrom(pcSrc, true);
            ((CGunSystemData*)pcSystem)->CopyGun((CGunSystemData*)pcSrc);
          }
        }
      } else if ((psConfig->m_asItems[i].m_wId & ITEMID_OBJECT) &&
                 pcSystem->m_iType == ceSystemRackMount) {
        CSceneObj* pcType = g_cResMgr.FindObjType(psConfig->m_asItems[i].m_wId);
        ((CMountSystemData*)pcSystem)->AddSlot(pcType);
        PreProcessPodAttach(pcObject, pcType);
      } else
        g_cLog.Printf(
            "PANIC CAOAWorld::ChangeObjectVesselCustom no match %ld: "
            "[0x%04X]:[%d]",
            i, psConfig->m_asItems[i].m_wId, psConfig->m_asItems[i].m_bySystem);
    }
  }
  return ApplyObjectVessel(pcObject);
}

// FUNCTION: AOA_2_8_0 0x4AA140
// ?ChangeObjectVessel@CAOAWorld@@QAE_NPAVCGameShip@@PBD1@Z
bool CAOAWorld::ChangeObjectVessel(CGameShip* pcObject,
                                   const char* szVesselName,
                                   const char* szDataBaseName) {
  if (!pcObject) {
    g_cLog.Printf("CAOAWorld::ChangeObjectVessel pcObject NULL");
    return false;
  }
  if (!szVesselName) {
    g_cLog.Printf("CAOAWorld::ChangeObjectVessel szVesselName NULL");
    return false;
  }
  if (!szDataBaseName) {
    g_cLog.Printf("CAOAWorld::ChangeObjectVessel szDataBaseName NULL");
    return false;
  }
  if (!PreLoadObjectVessel(pcObject, szVesselName, szDataBaseName))
    return false;
#if AOA_VERSION >= AOA_2_9_2
  bool bApplied = ApplyObjectVessel(pcObject);
  // the ship that is looked at instead of the own one changes too
  if (bApplied && g_pcViewShip && pcObject == GetSelf())
    return ChangeObjectVessel(g_pcViewShip, szVesselName, szDataBaseName);
  return bApplied;
#else
  return ApplyObjectVessel(pcObject);
#endif
}

// FUNCTION: AOA_2_8_0 0x4AA1D0
// ?SetParam@CAOAWorld@@QAEXPAUSPacketSetParam@@@Z
void CAOAWorld::SetParam(SPacketSetParam* psParam) {
  if (!psParam) return;
  int iLen = strlen(psParam->m_acName);
  for (int i = 0; i < iLen; i++)
    psParam->m_acName[i] = (char)tolower(psParam->m_acName[i]);
  if (strncmp(psParam->m_acName, "launchcount", iLen) == 0)
    m_iLaunchCount = (int)psParam->m_fValue;
  else if (strncmp(psParam->m_acName, "minlaunchdist", iLen) == 0)
    m_fMinLaunchDist = psParam->m_fValue;
  else if (strncmp(psParam->m_acName, "turretocv", iLen) == 0)
    m_fTurretOcv = psParam->m_fValue / PERCENT_PER_WHOLE;
  else
    g_cLog.Printf("CAOAWorld::SetParam [%s] to [%f] NOT UNDERSTOOD",
                  psParam->m_acName, psParam->m_fValue);
  g_cLog.Printf("CAOAWorld::SetParam [%s] to [%f]", psParam->m_acName,
                psParam->m_fValue);
}

// FUNCTION: AOA_2_8_0 0x4AA2C0
// ?WriteArenaMessage@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::WriteArenaMessage(const char* pcText) {
  g_cLog.Printf("CAOAWorld::WriteArenaMessage [%s]", pcText);
  ShowSceneMessage(pcText);
}

#if AOA_VERSION >= AOA_2_9_2
// Hides the ships that are not in the arena dwArena.
// FUNCTION: AOA_2_9_2 0x4A8130
// ?ClearArenaObjects@CAOAWorld@@QAEXK@Z
void CAOAWorld::ClearArenaObjects(DWORD dwArena) {
  for (int i = 0; i <= m_usMaxObjects; i++) {
    if (GetShip(i)->m_bActive && GetShip(i)->GetArena() != dwArena) {
      g_cLog.Printf("ClearArenaObject clearing object [%s] [%d:%d]",
                    GetShip(i)->GetName(), GetShip(i)->GetArena(), dwArena);
      GetShip(i)->SetEnabled(false);
      GetShip(i)->m_bOtherArena = true;
    }
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x4AA2F0
// ?AddAI@CAOAWorld@@QAEPAVCGameShip@@PBDMMM0@Z
CGameShip* CAOAWorld::AddAI(const char* pcType, float fX, float fY, float fZ,
                            const char* pcScript) {
  g_cLog.Printf("CAOAWorld::AddAI [%s].. ", pcType);
  SLoadObject sObject;
#if AOA_VERSION >= AOA_2_9_2
  memset(&sObject, 0, sizeof(sObject));
#endif
  strcpy(sObject.m_szVesselName, pcType);
  strcpy(sObject.m_szDataBaseName, OBJECT_DATABASE_FILE);
  strcpy(sObject.m_szName, "Testing");
  sObject.m_dwNetId = 0u;
  sObject.m_iTerrainType = TERRAIN_NONE;
  sObject.m_dwLifeTime = 0u;
  sObject.m_dwTeamTag = 0u;
  sObject.m_ucOwnTeamSlot = DISPSLOT_FRIENDLY;
  sObject.m_ucOtherTeamSlot = DISPSLOT_HOSTILE;
  sObject.m_fX = fX;
  sObject.m_fY = fY;
  sObject.m_fZ = fZ;
  sObject.m_dwOwnerId = 0u;
  CGameShip* pcShip = LoadObject(&sObject);
  if (pcShip->m_pcSceneObj) {
    CShipSystem* pcShield = pcShip->m_pcSceneObj->FindByName("Shield");
    if (pcShield) {
      float fMax = pcShield->m_fMax;
      pcShip->SetShieldPercent(fMax);
      pcShip->m_fMaxShield = pcShield->m_fMax;
    }
    for (CShipSystem* pcSystem = pcShip->m_pcSceneObj->Get(ceSystemGun);
         pcSystem; pcSystem = pcShip->m_pcSceneObj->GetNext())
      ((CGunSystemData*)pcSystem)->SetTriggered(true);
  } else
    g_cLog.Printf("WARNING CAOAWorld::AddAI no scene object!!!");
  CObjectAI* pcAI;
  CObjectAI* pcAttached;
  if (pcScript) {
    pcAI = new CScriptedAI;
    pcAttached =
        m_pcScripts->ObjectToAI(pcShip, NULL, pcAI, pcScript, SCRIPT_FILE);
  } else {
    pcAI = new CRobotAI;
    pcAttached = m_pcScripts->ObjectToAI(pcShip, NULL, pcAI, "robot_ai.scr",
                                         SCRIPT_FILE);
  }
  if (pcAttached) {
    pcAI->m_vHome.x = fX;
    pcAI->m_vHome.y = fY;
    pcAI->m_vHome.z = fZ;
    pcShip->m_dwDeathType = DEATH_DESTROYED;
    pcShip->m_bAITarget = true;
  } else {
    g_cLog.Printf("WARNING CAOAWorld::AddAI bad b");
    if (pcAI) delete pcAI;
  }
  return pcShip;
}

// What a pod adds to the ship that carries it: its first system's values, or a
// gun.
// FUNCTION: AOA_2_8_0 0x4AA590
// ?PreProcessPodAttach@CAOAWorld@@QAEXPAVCPlayer@@PAVCSceneObj@@@Z
void CAOAWorld::PreProcessPodAttach(CPlayer* pcObject, CSceneObj* pcType) {
  if (!pcObject || !pcType) return;
  CSceneObj* pcSceneObj = pcObject->m_pcSceneObj;
  if (!pcSceneObj) {
    g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach null SceneObj");
    return;
  }
  CShipSystem* pcPod = pcType->GetAt(0);
  if (!pcPod) {
    g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach null I");
    return;
  }
  SShipSystemDef sDef;
  pcPod->GetDefinition(&sDef);
  switch (pcType->m_iObjClass) {
    case OBJCLASS_ECCM_POD: {
      CShipSystem* pcSystem = pcSceneObj->Get(ceSystemScanner);
      if (!pcSystem) {
        g_cLog.Printf(
            "WARNING CAOAWorld::PreProcessPodAttach ceSystemScanner not found");
        return;
      }
      // the second pod of a kind adds half of its values, the third a third
      m_fScannerPods += 1.0f;
      pcSystem->m_fMaxCharge += pcPod->m_fMaxCharge / m_fScannerPods;
      pcSystem->m_fMaxChargePerSec +=
          pcPod->m_fMaxChargePerSec / m_fScannerPods;
      break;
    }
    case OBJCLASS_ECM_POD: {
      CShipSystem* pcSystem = pcSceneObj->Get(ceSystemECM);
      if (!pcSystem) {
        g_cLog.Printf(
            "WARNING CAOAWorld::PreProcessPodAttach ceSystemECM not found");
        return;
      }
      m_fECMPods += 1.0f;
      pcSystem->m_fMaxCharge += pcPod->m_fMaxCharge / m_fECMPods;
      pcSystem->m_fMaxChargePerSec += pcPod->m_fMaxChargePerSec / m_fECMPods;
      break;
    }
    case OBJCLASS_ENERGY_MODULE_POD: {
      CShipSystem* pcSystem = pcSceneObj->GetNthPowerPlant(0);
      if (!pcSystem) {
        g_cLog.Printf(
            "WARNING CAOAWorld::PreProcessPodAttach power system not found");
        return;
      }
      pcSystem->m_fMaxCharge += pcPod->m_fMaxCharge;
      pcSystem->m_fMaxChargePerSec += pcPod->m_fMaxChargePerSec;
      break;
    }
    case OBJCLASS_SHIELD_ENFORCER_POD: {
      CShipSystem* pcSystem = pcSceneObj->Get(ceSystemShield);
      if (!pcSystem) {
        g_cLog.Printf(
            "WARNING CAOAWorld::PreProcessPodAttach ceSystemShield not found");
        return;
      }
      m_fShieldPods += 1.0f;
      pcSystem->m_fMaxCharge += pcPod->m_fMaxCharge / m_fShieldPods;
      pcSystem->m_fMaxChargePerSec += pcPod->m_fMaxChargePerSec / m_fShieldPods;
      break;
    }
    // a gun pod is one more gun, with shots of its own
    case OBJCLASS_GUN_POD: {
      CShipSystem* pcSystem = pcSceneObj->AddSystemDef(CStr("Gun Pod"), &sDef);
      if (pcSystem && pcSystem->IsGunSystem())
        ((CGunSystemData*)pcSystem)->m_iShotsLeft = GUN_POD_SHOTS;
      break;
    }
    case OBJCLASS_CANNON_POD: {
      CShipSystem* pcSystem =
          pcSceneObj->AddSystemDef(CStr("Cannnon Pod"), &sDef);
      if (pcSystem && pcSystem->IsGunSystem())
        ((CGunSystemData*)pcSystem)->m_iShotsLeft = GUN_POD_SHOTS;
      break;
    }
    case OBJCLASS_REPAIR_BOOST_POD:
      pcSceneObj->m_fMaxRepair += pcPod->m_fMax;
      break;
    // nothing to add here
    case OBJCLASS_FIGHTER:
    case OBJCLASS_BOMBER:
    case OBJCLASS_CAPSHIP:
    case OBJCLASS_MISSILE:
    case OBJCLASS_TURRET:
    case OBJCLASS_GUN:
    case OBJCLASS_MINE_POD1:
    case OBJCLASS_MINE_POD2:
    case OBJCLASS_MINE_POD3:
    case OBJCLASS_TRANSPORT_POD:
    case OBJCLASS_GRAVITY_BOOST_POD:
    case OBJCLASS_SHIELD_BOOST_POD:
    case OBJCLASS_CHAFF_POD:
    case OBJCLASS_DECOY_POD1:
    case OBJCLASS_DECOY_POD2:
    case OBJCLASS_FUEL_POD:
    case OBJCLASS_TURRET_MINE_GUN:
    case OBJCLASS_ENTANGLE_GUN:
    case OBJCLASS_NUKE_POD:
    case OBJCLASS_MOD_POD:
      break;
    default:
      g_cLog.Printf("WARNING CAOAWorld::PreProcessPodAttach Unhandled [%d]",
                    pcType->m_iObjClass);
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x4AA8C0
// ?PreLoadObjectVessel@CAOAWorld@@QAE_NPAVCGameShip@@PBD1@Z
bool CAOAWorld::PreLoadObjectVessel(CGameShip* pcObject,
                                    const char* szVesselName,
                                    const char* szDataBaseName) {
  CGameShip* pcShip = pcObject;
  pcShip->m_iShields = 0;
  if (!g_cResMgr.FindObjType(szVesselName)) {
    g_cLog.Printf(
        "WARNING: [ChangeObjectVessel] unable to find scene object [%s] in "
        "[%s]",
        szVesselName, szDataBaseName);
    if (!pcShip->m_pcSceneObj) {
      g_cLog.Printf(
          "PANIC CAOAWorld::PreLoadObjectVessel pcObject->m_pcSceneObj null "
          "<1>");
      return false;
    }
    if (pcShip->m_pcSceneObj->m_cTypeName.IsEmpty()) {
      g_cLog.Printf("SAFETY: Invalid initial Vessel, setting default");
      CSceneObj* pcTemp = g_cResMgr.FindObjType("ym");
#line LINE_IN(3293, 3298, 3510)
      AOA_ASSERT(pcTemp);
      ChangeObjectVessel(pcObject, pcTemp->m_cTypeName.Str(), szDataBaseName);
    }
    return false;
  }
  CSceneObj* pcType = g_cResMgr.FindObjType(szVesselName);
  if (!pcType) return false;
  if (!pcShip->m_pcSceneObj) {
    g_cLog.Printf(
        "PANIC CAOAWorld::PreLoadObjectVessel pcObject->m_pcSceneObj null <2>");
    return false;
  }
  pcShip->m_pcSceneObj->Reset();
  pcShip->m_pcSceneObj->CopyFrom(pcType, true);
  // what the vessel can do: speed, thrust and turn rates
  pcShip->m_sState.m_sLimits = pcShip->m_pcSceneObj->m_sLimits;
  pcShip->SetVesselNames(pcShip->m_pcSceneObj->GetTypeName(), szDataBaseName);
  if (pcShip == GetSelf()) {
    g_cLog.Printf("CAOAWorld::LoadObjectVessel setting self");
#if AOA_VERSION >= AOA_2_8_2
    PrepareVesselSwap();
#endif
  }
  RechargeShip(pcShip);
  ChangeObjectGfx(pcShip, pcShip->m_pcSceneObj->m_cGfxName.Str());
  return true;
}

// Fills the shield completely.
static inline void FillShield(CGameShip* pcShip) {
  pcShip->SetShieldPercent(PERCENT_PER_WHOLE);
}

// FUNCTION: AOA_2_8_0 0x4AAAF0
// ?ApplyObjectVessel@CAOAWorld@@QAE_NPAVCGameShip@@@Z
bool CAOAWorld::ApplyObjectVessel(CGameShip* pcObject) {
  CGameShip* pcShip = pcObject;
  NotifyViews(GAMEVIEW_OBJECT_VESSEL, (int)pcShip);
  EnumerateTurrets(pcShip);
  if (pcShip != GetSelf()) {
    if (!m_bServer) {
      pcShip->SetSimpleDamage(pcShip->GetSceneObj()->m_iObjClass !=
                              OBJCLASS_CAPSHIP);
      FillShield(pcShip);
    }
    if (pcShip->GetSceneObj()) {
      CShipSystem* pcShield = pcShip->GetSceneObj()->FindByName("Shield");
      if (pcShield) {
        pcShip->SetShieldPercent(pcShield->GetLevel());
        return true;
      }
    }
  } else
    pcShip->SetSimpleDamage(false);
  return true;
}

// FUNCTION: AOA_2_8_0 0x4AAC20
// ?ReleaseShip@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::ReleaseShip(CGameShip* pcShip) {
  if (!pcShip) return;
#if AOA_VERSION >= AOA_2_9_2
  g_pcMissionHdlr->RemoveShip(pcShip);
#else
  unsigned short i;
  for (i = 0u; i < m_usMaxObjects; i++) {
    if (&m_acShips[i] != pcShip && m_acShips[i].m_psMission)
      ClearNeighbours(&m_acShips[i]);
  }
  for (i = 0u; i < m_ucMaxPlayers; i++) {
    if (&m_acSelf[i] != pcShip && m_acSelf[i].m_psMission)
      ClearNeighbours(&m_acSelf[i]);
  }
#endif
  m_pcScripts->RemoveObject(pcShip);
  FindNewTeamLeader(pcShip->m_pcTeam, pcShip);
  m_pcteamHdlr->Remove(pcShip);
  const bool& rbSelf = (pcShip->m_dwNetId & NETID_SELF) ? true : false;
  if (rbSelf) m_pcGameRules->Remove(pcShip);
  if (m_pcCollisions) m_pcCollisions->OnObjectGone(pcShip);
  CGameShip* pcOther = pcShip->m_pcFlag;
  if (pcOther) {
    pcShip->m_pcFlag = NULL;
    pcShip->m_iCarryTime = -1;
    SetObjectToBotTeam(pcOther);
    PickStartPos(pcOther);
    g_pcComm->SendTransferFlag(
        pcOther->m_dwNetId, 0u, 1u, 1u, pcOther->m_sState.m_vPos.x,
        pcOther->m_sState.m_vPos.y, pcOther->m_sState.m_vPos.z);
  }
  for (char cSelf = 0; cSelf < m_ucMaxPlayers; cSelf++) {
    if (m_acSelf[cSelf].m_pcTargetShip == pcShip)
      m_acSelf[cSelf].m_pcTargetShip = NULL;
  }
  pcShip->FreeMission();
}

// FUNCTION: AOA_2_8_0 0x4AAE40
// ?ProcessUserCommand@CAOAWorld@@QAE_NPBDPAUSChatMsg@@@Z
bool CAOAWorld::ProcessUserCommand(const char* pcText, SChatMsg* psMsg) {
  if (!psMsg) return false;
  if (!ParseChatLine(pcText, psMsg)) return false;
  if (psMsg->m_iTextSize > CHAT_LINE_MOST) return false;
  SPacketMessage sLine;
  if (psMsg->m_cTarget.IsCommandOn()) {
    ProcessAsCommand(pcText);
    return true;
  }
  if (psMsg->m_cTarget.IsAllOn())
    sLine.m_wFlags = MESSAGE_ALL;
  else {
    // gather the players who get the line, by name, disposition or team
    unsigned int uTargets = 0u;
    unsigned int j;
    if (psMsg->m_cTarget.IsPlayersOn()) {
      sLine.m_bPlayers = true;
      CStr& rcToName = psMsg->m_cToName;
      if (!rcToName.IsEmpty()) {
        CPlayer* pcSelf = FindSelfByName(rcToName, true);
        if (pcSelf) {
          psMsg->m_cTarget.AddPlayerId(pcSelf->m_dwNetId);
          rcToName = pcSelf->m_szName;
        }
      }
      for (unsigned int i = 0u; i < psMsg->m_cTarget.m_cPlayerIds.m_uCount;
           i++) {
        CPlayer* pcSelf =
            FindSelfByNetId(psMsg->m_cTarget.m_cPlayerIds.m_pacList[i]);
        if (pcSelf && pcSelf->m_bActive) {
          sLine.AddTarget((BYTE)pcSelf->m_dwNetId);
          uTargets++;
        }
      }
    }
    if (psMsg->m_cTarget.IsDispsOn()) {
      sLine.m_bDisps = true;
      unsigned int uCount = psMsg->m_cTarget.m_cDisps.m_uCount;
      if (!uCount) return false;
      for (BYTE i = 0u; i < m_ucMaxPlayers; i++) {
        if (!m_acSelf[i].m_bActive) continue;
        for (j = 0u; j < uCount; j++)
          if (m_acSelf[i].m_iDisposition ==
              (int)psMsg->m_cTarget.m_cDisps.m_pacList[j]) {
            sLine.AddTarget(i);
            uTargets++;
          }
      }
    }
    if (psMsg->m_cTarget.IsTeamsOn()) {
      sLine.m_bTeams = true;
      unsigned int uCount = psMsg->m_cTarget.m_cTeamTags.m_uCount;
      if (!uCount) return false;
      for (BYTE i = 0u; i < m_ucMaxPlayers; i++) {
        if (!m_acSelf[i].m_bActive || !m_acSelf[i].m_pcTeam) continue;
        DWORD dwTag = m_acSelf[i].m_pcTeam->m_dwTag;
        for (j = 0u; j < uCount; j++)
          if (dwTag == psMsg->m_cTarget.m_cTeamTags.m_pacList[j]) {
            sLine.AddTarget(i);
            uTargets++;
          }
      }
    }
    if (psMsg->m_cTarget.IsSquadsOn()) sLine.m_bSquads = true;
    if (!uTargets) {
      g_cLog.Printf("[ProcessUserCommand] No Valid msg target.");
      return false;
    }
    sLine.m_usTargets = uTargets;
    psMsg->m_iTargets = uTargets;
  }
  // send it without the part that named the receivers
  strcpy(sLine.m_acText, pcText + psMsg->m_iTextStart);
  g_pcComm->SendChatLine(&sLine, 0u);
  return true;
}

// The power ups by type: their database, vessel and name.
// GLOBAL: AOA_2_8_0 0x5D1FE0
const char* g_apcPowerUpDatabase[] = {
    OBJECT_DATABASE_FILE, OBJECT_DATABASE_FILE, OBJECT_DATABASE_FILE,
    OBJECT_DATABASE_FILE, OBJECT_DATABASE_FILE, ""};
// GLOBAL: AOA_2_8_0 0x5D1FF8
const char* g_apcPowerUpVessel[] = {"PowerUp1", "PowerUp1", "PowerUp1",
                                    "PowerUp1", "PowerUp1", ""};
// GLOBAL: AOA_2_8_0 0x5D2010
const char* g_apcPowerUpName[] = {"Missile Power Up", "Shield Power +5",
                                  "Shield Power +10", "Shield Power +20",
                                  "Repair Power Up",  ""};

// The commands that ProcessAsCommand knows, in the order of the CMD_ values.
// Players may shorten them. They need at least m_dwLevel (ACCESS_*) as their
// account's level.
struct SAsCommand {
  char m_szName[NAME_LEN];  // +0x00
  DWORD m_dwLevel;          // +0x20 ACCESS_*
};
enum {
  CMD_REMOTEPASSWORD,
  CMD_RESETCOMM,
  CMD_NODAM,
  CMD_ADAM,
  CMD_EDITT,
  CMD_APLAIN,
  CMD_READT,
  CMD_DELT,
  CMD_WRITET,
  CMD_ALIGNT,
  CMD_CLEART,
  CMD_QT,
  CMD_AGUN,
  CMD_CLEARGUN,
  CMD_ANAME,
  CMD_TURNT,
  CMD_ASAFE,
  CMD_ATURRET,
  CMD_AOBJ,
  CMD_DEATHT,
  CMD_AHEAT,
  CMD_ARAD,
  CMD_ST,
  CMD_RELT,
  CMD_MUTE,
  CMD_IGNORE,
  CMD_APOWERUP,
  CMD_AWARP,
  CMD_ALINK,
  CMD_AFLAG,
  CMD_AUTO,
  CMD_SQUADCREATE,
  CMD_SQUADINVITE,
  CMD_SQUADUNINVITE,
  CMD_SQUADDISBAND,
  CMD_SQUADACCEPTINVITE,
  CMD_SQUADDENYINVITE,
  CMD_SQUADDENYALLINVITES,
  CMD_SQUADUNDENYALLINVITES,
  CMD_SQUADDENYSOLICITATION,
  CMD_SQUADDENYALLSOLICITATIONS,
  CMD_SQUADUNDENYALLSOLICITATIONS,
  CMD_SQUADSETLEADER,
  CMD_SQUADLEAVE,
  CMD_SQUADKICK,
  CMD_SQUADACCEPTSOLICIT,
  CMD_SQUADSOLICITINVITE,
  CMD_SQUADUNSOLICITINVITE,
  CMD_WAYPOINT,
  CMD_SCRIPTLOAD,
  CMD_MYSC,
  CMD_MSET,
  CMD_SQUADJOIN,
  CMD_SCTEST,
  CMD_MOOD,
  CMD_MUSICVOL,
  CMD_LOCALAI,
  CMD_NOMOVE,
  CMD_MOTD,
  CMD_OBJAT,
  CMD_GETMOTDLIST,
  CMD_DELETEMOTD,
  CMD_ADDMOTD,
  CMD_RENUMBERMOTD,
  CMD_SHOTTRACK,
  CMD_SQUADDELETE,
  CMD_SQUADLIST,
  CMD_SQUADRETIRE,
  CMD_SQUADPURGE,
  CMD_LOCALSTAT,
  CMD_MP3,
  CMD_CLIP,
  CMD_DOCK,
  CMD_SCENE,
  CMD_MDOCK,
  CMD_MWARP,
  CMD_MTRAN,
  CMD_DMARK,
  CMD_NAV,
  CMD_NEXT,
  CMD_TESTSQUADS,
  CMD_NEWSCENE,
  CMD_GETROSTER,
#if AOA_VERSION >= AOA_2_9_2
  CMD_ARMTORPEDO,
  CMD_DISARMTORPEDO,
  CMD_UNARMTORPEDO,
  CMD_SETTRS,
  CMD_DUMPOBJ,
  CMD_LOADTEST,
  CMD_UNLOADTEST,
  CMD_MARKPOINT,
  CMD_LOADCHASE,
#else
  CMD_MISSIONJOIN,
  CMD_MISSIONLIST,
  CMD_MISSIONLOAD,
#endif
};
// GLOBAL: AOA_2_8_0 0x5D2028
static SAsCommand g_asCommands[] = {
    {"REMOTEPASSWORD", ACCESS_REF},
    {"RESETCOMM", ACCESS_REF},
    {"NODAM", ACCESS_REF},
    {"ADAM", ACCESS_PLAYER},
    {"EDITT", ACCESS_MOD},
    {"APLAIN", ACCESS_PLAYER},
    {"READT", ACCESS_PLAYER},
    {"DELT", ACCESS_PLAYER},
    {"WRITET", ACCESS_PLAYER},
    {"ALIGNT", ACCESS_PLAYER},
    {"CLEART", ACCESS_PLAYER},
    {"QT", ACCESS_PLAYER},
    {"AGUN", ACCESS_PLAYER},
    {"CLEARGUN", ACCESS_PLAYER},
    {"ANAME", ACCESS_PLAYER},
    {"TURNT", ACCESS_PLAYER},
    {"ASAFE", ACCESS_PLAYER},
    {"ATURRET", ACCESS_PLAYER},
    {"AOBJ", ACCESS_PLAYER},
    {"DEATHT", ACCESS_PLAYER},
    {"AHEAT", ACCESS_PLAYER},
    {"ARAD", ACCESS_PLAYER},
    {"ST", ACCESS_PLAYER},
    {"RELT", ACCESS_PLAYER},
    {"MUTE", ACCESS_PLAYER},
    {"IGNORE", ACCESS_PLAYER},
    {"APOWERUP", ACCESS_PLAYER},
    {"AWARP", ACCESS_PLAYER},
    {"ALINK", ACCESS_PLAYER},
    {"AFLAG", ACCESS_PLAYER},
#if AOA_VERSION >= AOA_2_8_2
    {"AUTO", ACCESS_SUPERMOD},
#else
    {"AUTO", ACCESS_PLAYER},
#endif
    {"SQUADCREATE", ACCESS_REF},
    {"SQUADINVITE", ACCESS_REF},
    {"SQUADUNINVITE", ACCESS_REF},
    {"SQUADDISBAND", ACCESS_REF},
    {"SQUADACCEPTINVITE", ACCESS_REF},
    {"SQUADDENYINVITE", ACCESS_REF},
    {"SQUADDENYALLINVITES", ACCESS_REF},
    {"SQUADUNDENYALLINVITES", ACCESS_REF},
    {"SQUADDENYSOLICITATION", ACCESS_REF},
    {"SQUADDENYALLSOLICITATIONS", ACCESS_REF},
    {"SQUADUNDENYALLSOLICITATIONS", ACCESS_REF},
    {"SQUADSETLEADER", ACCESS_REF},
    {"SQUADLEAVE", ACCESS_REF},
    {"SQUADKICK", ACCESS_REF},
    {"SQUADACCEPTSOLICIT", ACCESS_REF},
    {"SQUADSOLICITINVITE", ACCESS_REF},
    {"SQUADUNSOLICITINVITE", ACCESS_REF},
    {"WAYPOINT", ACCESS_REF},
    {"SCRIPTLOAD", ACCESS_REF},
    {"MYSC", ACCESS_MOD},
    {"MSET", ACCESS_MOD},
    {"SQUADJOIN", ACCESS_REF},
    {"SCTEST", ACCESS_SUPERMOD},
    {"MOOD", ACCESS_PLAYER},
    {"MUSICVOL", ACCESS_PLAYER},
    {"LOCALAI", ACCESS_PLAYER},
    {"NOMOVE", ACCESS_MOD},
    {"MOTD", ACCESS_PLAYER},
    {"OBJAT", ACCESS_SUPERMOD},
    {"GETMOTDLIST", ACCESS_MOD},
    {"DELETEMOTD", ACCESS_MOD},
    {"ADDMOTD", ACCESS_MOD},
    {"RENUMBERMOTD", ACCESS_MOD},
    {"SHOTTRACK", ACCESS_MOD},
    {"SQUADDELETE", ACCESS_REF},
    {"SQUADLIST", ACCESS_REF},
    {"SQUADRETIRE", ACCESS_COACH},
    {"SQUADPURGE", ACCESS_MOD},
    {"LOCALSTAT", ACCESS_REF},
    {"MP3", ACCESS_PLAYER},
    {"CLIP", ACCESS_MOD},
    {"DOCK", ACCESS_PLAYER},
    {"SCENE", ACCESS_SUPERMOD},
    {"MDOCK", ACCESS_SUPERMOD},
    {"MWARP", ACCESS_SUPERMOD},
    {"MTRAN", ACCESS_SUPERMOD},
    {"DMARK", ACCESS_SUPERMOD},
    {"NAV", ACCESS_SUPERMOD},
    {"NEXT", ACCESS_SUPERMOD},
    {"TESTSQUADS", ACCESS_SUPERMOD},
    {"NEWSCENE", ACCESS_SUPERMOD},
    {"GETROSTER", ACCESS_SUPERMOD},
#if AOA_VERSION >= AOA_2_9_2
    {"ARMTORPEDO", ACCESS_PLAYER},
    {"DISARMTORPEDO", ACCESS_PLAYER},
    {"UNARMTORPEDO", ACCESS_PLAYER},
    {"SETTRS", ACCESS_COACH},
    {"DUMPOBJ", ACCESS_PLAYER},
    {"LOADTEST", ACCESS_SUPERMOD},
    {"UNLOADTEST", ACCESS_SUPERMOD},
    {"MARKPOINT", ACCESS_PLAYER},
    {"LOADCHASE", ACCESS_PLAYER},
#else
    {"MISSIONJOIN", ACCESS_PLAYER},
    {"MISSIONLIST", ACCESS_PLAYER},
    {"MISSIONLOAD", ACCESS_PLAYER},
#endif
    {"nul", ACCESS_PLAYER},
};

// The names of the parameters with the passwords of the special ranks. Nothing
// in the exe reads them; 2.7.1 (0x505AE0) keeps their values in
// CAOAComm::m_aacRankPasswords.
// GLOBAL: AOA_2_8_0 0x5D2C64
static char* s_apcRankPasswords[] = {"CommandPasswordCoach",
                                     "CommandPasswordRef",
                                     "CommandPasswordMod",
                                     "CommandPasswordSuperMod",
                                     "LAST",
                                     ""};
#if AOA_VERSION < AOA_2_9_2
// GLOBAL: AOA_2_8_0 0x5D2C7C
static int s_iUnusedOne = 1;
#endif
#define MUSIC_VOLUME_FULL 256  // of the sound buffer for the music
#define MAX_CANDIDATES 10
#define MAX_ARGS 4
#define MAX_ARG_LEN 120

// Marks a place in the target window (the log texts' name).
inline void CAOAWorld::AddTargetOnlyObject(const char* pcVessel,
                                           const char* pcName, float fX,
                                           float fY, float fZ) {
  if (!pcVessel || !pcName) {
    g_cLog.Printf("WARNING CAOAWorld::AddTargetOnlyObject null name");
    return;
  }
  CGameShip* pcShip =
      AllocNewObject(OBJECT_TARGET, m_cTableShips.GetCount(), 0u);
  if (!pcShip) {
    g_cLog.Printf(
        "WARNING CAOAWorld::AddTargetOnlyObject Could not get Object [%s][%s]",
        pcName, pcVessel);
    return;
  }
  ChangeObjectGfx(pcShip, pcVessel);
  pcShip->m_sState.SetPos(fX, fY, fZ);
  g_cLog.Printf("CAOAWorld::AddTargetOnlyObject [%s][%s]:0x%08X", pcName,
                pcVessel, pcShip->GetNetId());
}

// Loads other terrain (the log texts' name).
inline void CAOAWorld::SwitchToNewScene(const char* pcScene) {
  if (!pcScene) return;
  g_cLog.Printf("CAOAWorld::SwitchToNewScene Switching to scene- %s", pcScene);
#if AOA_VERSION >= AOA_2_9_2
  g_pcScene->SwitchToNewNebulae(pcScene);
#endif
  CTerrainObjectHandler* pcTerrainObjects = m_pcTerrainObjects;
  if (!pcTerrainObjects) {
    g_cLog.Printf("CAOAWorld::SwitchToNewScene Null terrain handler");
    return;
  }
#if AOA_VERSION < AOA_2_9_2
  pcTerrainObjects->Clear();
  pcTerrainObjects->CreateTerrainFromGfxInfo(
      (CGfxItemBase*)g_cResMgr.FindGfxObj(pcScene), NULL);
#endif
}

#if AOA_VERSION >= AOA_2_9_2
// for the countdown in CGameShip, as in AoA_Input_Proc.cpp
#define TORPEDO_ARM_SECONDS 10

inline void ArmTorpedo(CGameShip* pcShip) {
  if (!pcShip || !pcShip->m_pcSceneObj) return;
  CSceneObj* pcSceneObj = pcShip->m_pcSceneObj;
  pcSceneObj->m_bArming = true;
  pcSceneObj->m_iTorpedoMount = 1;
  pcSceneObj->m_iArmTime = -1;
  pcShip->m_iArmText = TORPEDO_ARM_SECONDS;
  pcShip->m_dwNextRangeText = 0u;
}

inline void DisarmTorpedo(CGameShip* pcShip) {
  if (!pcShip || !pcShip->m_pcSceneObj) return;
  pcShip->m_pcSceneObj->m_bArming = false;
  pcShip->m_iArmText = 0;
  pcShip->m_dwNextRangeText = 0u;
}
#endif

// Carries out a chat line that starts with @ or /. The server gets commands
// that are not known here.
// FUNCTION: AOA_2_8_0 0x4AB250
// ?ProcessAsCommand@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::ProcessAsCommand(const char* pcText) {
  char acLine[TEXT_LEN];
  memset(acLine, 0, sizeof(acLine));
  strcpy(acLine, pcText);
  if (acLine[0] != '@' && acLine[0] != '/') {
    g_cLog.Printf("[WARNING: ProcessAsCommand] [%s] missing '@' or '/'",
                  acLine);
    return;
  }
  // the name of the command in capitals
  int i;
  for (i = 1; acLine[i] != ' ' && acLine[i] != '\0'; i++)
    acLine[i] = toupper(acLine[i]);
  if (strlen(acLine + 1) < COMMAND_LEAST_LEN) return;
  int iLen = strlen(GetWord(0, acLine + 1, NULL, MAX_WORD_LEN));
  int iFound = 0;
  if (!GetSelf()->GetPlayer()) {
    g_cLog.Printf("WARNING CAOAWorld::ProcessAsCommand self player info null");
    return;
  }
  g_cLog.Printf("CAOAWorld::ProcessAsCommand [%s] len[%d] max<%d>", acLine + 1,
                iLen, MAX_CANDIDATES);
  // a command may be shortened: collect all that begin like the word and that
  // this player may use
  int aiFound[MAX_CANDIDATES];
  for (i = 0; strcmp(g_asCommands[i].m_szName, "nul") != 0; i++) {
    if (strncmp(g_asCommands[i].m_szName,
                GetWord(0, acLine + 1, NULL, MAX_WORD_LEN), iLen) == 0 &&
        CanUse(g_asCommands[i].m_dwLevel)) {
      aiFound[iFound++] = i;
      if (iFound >= MAX_CANDIDATES) break;
    }
  }
  // not one of ours, so maybe one of the server
  if (!iFound) {
    g_pcComm->SendRemoteCommand(acLine + 1, m_szRemotePassword, 0u);
    return;
  }
  if (iFound > 1) {
    char acMessage[TEXT_LEN];
    sprintf(acMessage, "\"%s\" ambiguous, candidates are:",
            GetWord(0, acLine + 1, NULL, MAX_WORD_LEN));
    for (i = 0; i < iFound; i++) {
      strcat(acMessage, " ");
      const char* pcName = g_asCommands[aiFound[i]].m_szName;
      strcat(acMessage, pcName);
    }
    CTargetFilter cFilter;
    cFilter.SetSystem(true);
    g_pcScene->MessageFrom(0, &cFilter, acMessage);
    return;
  }
  // the command itself counts as the first argument
  char acArg0[MAX_ARG_LEN] = "";
  char acArg1[MAX_ARG_LEN] = "";
  char acArg2[MAX_ARG_LEN] = "";
  char acArg3[MAX_ARG_LEN] = "";
  char acText[MAX_ARG_LEN];
  int aiArgs[MAX_ARGS];
  float afArgs[MAX_ARGS];
  float fValue;
  i = strlen(GetWord(0, acLine + 1, NULL, MAX_WORD_LEN)) + 1u;
  while (i < (int)strlen(acLine) && isspace(acLine[i])) i++;
  strcpy(acText, acLine + i);
  int iArgCount = 0;
  // every byte gets the number of arguments here, in the original too
  memset(aiArgs, MAX_ARGS, sizeof(aiArgs));
  memset(afArgs, MAX_ARGS, sizeof(afArgs));
  if (*GetWord(0, acLine + 1, acArg0, MAX_ARG_LEN - 1u)) {
    aiArgs[0] = atoi(acArg0);
    afArgs[0] = (float)atof(acArg0);
    iArgCount = 1;
  }
  if (*GetWord(1, acLine + 1, acArg1, MAX_ARG_LEN - 1u)) {
    aiArgs[1] = atoi(acArg1);
    afArgs[1] = (float)atof(acArg1);
    iArgCount = 2;
  }
  if (*GetWord(2, acLine + 1, acArg2, MAX_ARG_LEN - 1u)) {
    aiArgs[2] = atoi(acArg2);
    afArgs[2] = (float)atof(acArg2);
    iArgCount = 3;
  }
  if (*GetWord(3, acLine + 1, acArg3, MAX_ARG_LEN - 1u)) {
    aiArgs[3] = atoi(acArg3);
    afArgs[3] = (float)atof(acArg3);
    iArgCount = 4;
  }
  // the player whose name begins like the first argument
  char acUpper[UPPER_ARG_LEN];
  CGameShip* pcShip = NULL;
  for (i = 0; i < (int)strlen(acArg1); i++) acUpper[i] = toupper(acArg1[i]);
  acUpper[i] = '\0';
  if (i) {
    int j;
    for (j = 0; j < GetSelfCount(); j++) {
#if AOA_VERSION >= AOA_2_9_2
      if (m_acSelf[j].m_bActive) {
        int iDiffers = strncmp(m_acSelf[j].m_szUpperName, acUpper, i);
        if (iDiffers == 0) {
          pcShip = &m_acSelf[j];
          break;
        }
      }
#else
      if (m_acSelf[j].m_bActive &&
          strncmp(m_acSelf[j].m_szUpperName, acUpper, i) == 0) {
        pcShip = &m_acSelf[j];
        break;
      }
#endif
    }
    if (!pcShip) {
      for (j = 0; j < MAX_OBJECTS; j++)
        if (GetShip(j)->m_bActive &&
            strncmp(GetShip(j)->m_szUpperName, acUpper, i) == 0)
          break;
    }
  }
  // and like the second one
  CGameShip* pcShip2 = NULL;
  for (i = 0; i < (int)strlen(acArg2); i++) acUpper[i] = toupper(acArg2[i]);
  acUpper[i] = '\0';
  if (i) {
    int j;
    for (j = 0; j < GetSelfCount(); j++) {
      if (m_acSelf[j].m_bActive &&
          strncmp(m_acSelf[j].m_szUpperName, acUpper, i) == 0) {
        pcShip2 = &m_acSelf[j];
        break;
      }
    }
    if (!pcShip2) {
      for (j = 0; j <= MAX_OBJECTS; j++)
        if (GetShip(j)->m_bActive &&
            strncmp(GetShip(j)->m_szUpperName, acUpper, i) == 0)
          break;
    }
  }
  CStr cText;
  CSquadInfo* pcSquad;
  FILE* pFile;
  // the place in g_asCommands
  switch (aiFound[0]) {
    // the player and testing
    case CMD_REMOTEPASSWORD:
      if (iArgCount >= 2) {
        strcpy(m_szRemotePassword, acText);
        g_pcComm->SendRemotePassword(0u, m_szRemotePassword, 0u, 0u);
      } else if (iArgCount == 1)
        g_pcComm->SendRemoteLogout(0u, 0u);
      break;
    case CMD_RESETCOMM:
      g_cLog.Printf("Resetting comm Stats");
      break;
    case CMD_NODAM:
      ToggleInvulnerable();
      break;
    case CMD_ADAM:
      if (m_bTrackTerrain)
        m_pcTerrainObjects->SetDamage(&GetSelf()->m_sState, aiArgs[0]);
      break;
    // making terrain: only in edit mode, always at the place of the own ship
    case CMD_EDITT:
      if (m_bTrackTerrain) {
        m_bTrackTerrain = false;
        g_pcFlightEngine->m_fSkewDivisor = SKEW_DIVISOR_FLIGHT;
        ShowSceneMessage("you are no longer in edit mode");
      } else if (!m_bOffline &&
                 GetSelf()->GetPlayer()->GetAccess() <= ACCESS_REF)
        ShowSceneMessage("edit mode not allowed -management");
      else {
        m_bTrackTerrain = true;
        g_pcFlightEngine->m_fSkewDivisor = SKEW_DIVISOR_EDIT;
        ShowSceneMessage("you are in edit mode");
      }
      break;
    case CMD_APLAIN:
      if (m_bTrackTerrain) {
        g_cLog.Printf("Loading terrain object [%s]", acText);
        m_pcTerrainObjects->AddObjectAt(OBJECT_DATABASE_FILE, acText,
                                        &GetSelf()->m_sState, TERRAIN_SOLID,
                                        true);
      }
      break;
    case CMD_READT:
      g_cLog.Printf("Reading terrain map from file [%s]", acText);
      m_pcTerrainObjects->ReadInTerrain(acText);
      break;
    case CMD_DELT:
      if (m_bTrackTerrain) m_pcTerrainObjects->Destroy(&GetSelf()->m_sState);
      break;
    case CMD_WRITET:
      if (m_bTrackTerrain) m_pcTerrainObjects->WriteOutTerrain(acText);
      break;
    case CMD_ALIGNT:
      if (m_bTrackTerrain) m_pcTerrainObjects->Align(&GetSelf()->m_sState);
      break;
    case CMD_CLEART:
      if (m_bTrackTerrain) {
        g_cLog.Printf("Clearing terrain");
        m_pcTerrainObjects->Clear();
      }
      break;
    case CMD_QT:
      if (m_bTrackTerrain) {
        CGameShip* pcTerrain =
            m_pcTerrainObjects->FindTerrain(&GetSelf()->m_sState);
        if (pcTerrain) {
          g_cLog.Printf("[%s] queued", pcTerrain->m_szName);
          m_psQueuedState = &pcTerrain->m_sState;
        } else
          g_cLog.Printf("No object found");
      }
      break;
    case CMD_ANAME:
      if (m_bTrackTerrain)
        m_pcTerrainObjects->SetName(&GetSelf()->m_sState, acText);
      break;
    case CMD_TURNT:
      if (m_bTrackTerrain) {
        g_cLog.Printf("Setting type of terrain to %d", aiArgs[0]);
        m_pcTerrainObjects->SetTurnRate(&GetSelf()->m_sState, aiArgs[0]);
      }
      break;
    case CMD_ASAFE:
      if (m_bTrackTerrain) {
        fValue = GetSelf()->m_sState.m_vTargetPos.x;
        GetSelf()->m_sState.m_vTargetPos.x = afArgs[1];
        m_pcTerrainObjects->AddObjectAt(OBJECT_DATABASE_FILE, acArg0,
                                        &GetSelf()->m_sState, TERRAIN_SAFE_ZONE,
                                        true);
        GetSelf()->m_sState.m_vTargetPos.x = fValue;
      }
      break;
    case CMD_ATURRET:
      if (m_bTrackTerrain) {
        g_cLog.Printf("Loading turret [%s] gun[%d] turn[%d]", acArg0, aiArgs[1],
                      aiArgs[2]);
        CGameShip* pcTurret = m_pcTerrainObjects->AddObjectAt(
            OBJECT_DATABASE_FILE, "TurretA", &GetSelf()->m_sState,
            TERRAIN_TURRET, true);
        SetObjectName(pcTurret, acArg0);
        m_pcTerrainObjects->SetTurnRate(&GetSelf()->m_sState, aiArgs[2]);
      }
      break;
    case CMD_AOBJ:
      if (m_bTrackTerrain) {
        g_cLog.Printf("Loading terrain object [%s]", acText);
        m_pcTerrainObjects->AddObjectAt(OBJECT_DATABASE_FILE, acText,
                                        &GetSelf()->m_sState, TERRAIN_PASSABLE,
                                        true);
      }
      break;
    case CMD_DEATHT:
      if (m_bTrackTerrain)
        m_pcTerrainObjects->SetDeathType(&GetSelf()->m_sState, aiArgs[0]);
      break;
    case CMD_AHEAT:
      if (m_bTrackTerrain) {
        fValue = GetSelf()->m_sState.m_vTargetPos.x;
        GetSelf()->m_sState.m_vTargetPos.x = afArgs[1];
        m_pcTerrainObjects->AddObjectAt(OBJECT_DATABASE_FILE, acArg0,
                                        &GetSelf()->m_sState, TERRAIN_HEAT_ZONE,
                                        true);
        GetSelf()->m_sState.m_vTargetPos.x = fValue;
      }
      break;
    case CMD_ARAD:
      if (m_bTrackTerrain) {
        fValue = GetSelf()->m_sState.m_vTargetPos.x;
        GetSelf()->m_sState.m_vTargetPos.x = afArgs[1];
        m_pcTerrainObjects->AddObjectAt(OBJECT_DATABASE_FILE, acArg0,
                                        &GetSelf()->m_sState,
                                        TERRAIN_RADIATION_ZONE, true);
        GetSelf()->m_sState.m_vTargetPos.x = fValue;
      }
      break;
    case CMD_RELT:
      g_cLog.Printf("Object released");
      m_psFlight = NULL;
      break;
    // sound, ignored players, autopilot
    case CMD_MUTE:
      if (m_bSoundOn) {
        m_bSoundOn = false;
        g_pcSound->SetMuted(true);
      } else {
        m_bSoundOn = true;
        g_pcSound->SetMuted(false);
      }
      break;
    case CMD_IGNORE:
      if (strlen(acText)) {
        if (pcShip) strcpy(acText, pcShip->m_szName);
        if (m_pcIgnoreList->IsIgnored(acText)) {
          m_pcIgnoreList->Remove(acText);
#if AOA_VERSION >= AOA_2_9_2
          cText.Format("[%s] %s", acText,
                       g_pcLocale->GetText(LTEXT_IGNORE_REMOVED));
#else
          cText.Format("[%s] removed from ignore list", acText);
#endif
          ShowSceneMessage(cText.Str());
        } else {
          m_pcIgnoreList->AddToIgnoreList(acText);
#if AOA_VERSION >= AOA_2_9_2
          cText.Format("[%s] %s", acText,
                       g_pcLocale->GetText(LTEXT_IGNORE_ADDED));
#else
          cText.Format("[%s] added to ignore list", acText);
#endif
          ShowSceneMessage(cText.Str());
        }
        m_pcIgnoreList->WriteOutIgnoreList("ignore.txt");
      } else
        ShowSceneMessage(
            LOCAL_TEXT(LTEXT_IGNORE_WHOM, "Please specify a player to ignore"));
      break;
    case CMD_AUTO:
      if (m_pcScripts->FindParams(GetSelf())) {
        m_pcScripts->RemoveObject(GetSelf());
        m_bSelfOnAI = false;
      } else {
        m_pcScripts->ObjectToAI(GetSelf(), NULL, new CRobotAI, "robot_ai.scr",
                                SCRIPT_FILE);
        m_bSelfOnAI = true;
      }
      break;
    // Squads. Most need a leader; the original goes on after "You are not in a
    // squad", since a player without a squad is no leader either.
    case CMD_SQUADCREATE:
      GetSquadMgr()->CreateSquad(GetSelf()->m_szName, acText, "---");
      break;
    case CMD_SQUADINVITE:
      if (strlen(acText)) {
        if (pcShip) strcpy(acText, pcShip->m_szName);
        if (!GetSelf()->GetPlayer()->m_dwSquad) {
          ShowSceneMessage("You are not in a squad");
          g_cLog.Printf("You are not in a squad");
        }
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
          ShowSceneMessage("You are not the squad leader");
          g_cLog.Printf("You are not the squad leader");
          break;
        }
        pcSquad =
            GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
        if (!pcSquad) {
          g_cLog.Printf(
              "PANIC -- CAOAWorld::ProcessAsCommand SQUADINVITE could not get "
              "squad [%ld] for [%s]",
              GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
          ShowSceneMessage("Squad not in database <panic>");
          g_cLog.Printf("Squad not in database <panic>");
        } else
          GetSquadMgr()->InviteToSquad(acText, pcSquad->m_cName.Str());
      } else
        ShowSceneMessage("Please specify a player to invite");
      break;
    case CMD_SQUADUNINVITE:
      if (strlen(acText)) {
        if (pcShip) strcpy(acText, pcShip->m_szName);
        if (!GetSelf()->GetPlayer()->m_dwSquad) {
          ShowSceneMessage("You are not in a squad");
          g_cLog.Printf("You are not in a squad");
        }
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
          ShowSceneMessage("You are not the squad leader");
          g_cLog.Printf("You are not the squad leader");
          break;
        }
        pcSquad =
            GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
        if (!pcSquad) {
          g_cLog.Printf(
              "PANIC -- CAOAWorld::ProcessAsCommand SQUADUNINVITE could not "
              "get squad [%ld] for [%s]",
              GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
          ShowSceneMessage("Squad not in database <panic>");
          g_cLog.Printf("Squad not in database <panic>");
        } else
          GetSquadMgr()->UnInviteToSquad(acText, pcSquad->m_cName.Str());
      } else
        ShowSceneMessage("Please specify a player to Un-invite");
      break;
    case CMD_SQUADDELETE:
    case CMD_SQUADRETIRE:
    case CMD_SQUADDISBAND:
      if (!GetSelf()->GetPlayer()->m_dwSquad) {
        ShowSceneMessage("You are not in a squad");
        g_cLog.Printf("You are not in a squad");
      }
      if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
        ShowSceneMessage("You are not the squad leader");
        g_cLog.Printf("You are not the squad leader");
        break;
      }
      pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
      if (!pcSquad) {
        g_cLog.Printf(
            "PANIC -- CAOAWorld::ProcessAsCommand SQUADDISBAND could not get "
            "squad [%ld] for [%s]",
            GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
        ShowSceneMessage("Squad not in database <panic>");
        g_cLog.Printf("Squad not in database <panic>");
      } else
        GetSquadMgr()->RetireSquad(pcSquad->m_cName.Str());
      break;
    case CMD_SQUADPURGE:
      if (!GetSelf()->GetPlayer()->m_dwSquad) {
        ShowSceneMessage("You are not in a squad");
        g_cLog.Printf("You are not in a squad");
      }
      if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
        ShowSceneMessage("You are not the squad leader");
        g_cLog.Printf("You are not the squad leader");
        break;
      }
      pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
      if (!pcSquad) {
        g_cLog.Printf(
            "PANIC -- CAOAWorld::ProcessAsCommand SQUADPURGE could not get "
            "squad [%ld] for [%s]",
            GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
        ShowSceneMessage("Squad not in database <panic>");
        g_cLog.Printf("Squad not in database <panic>");
      } else
        GetSquadMgr()->PurgeSquad(pcSquad->m_cName.Str());
      break;
    case CMD_SQUADJOIN:
    case CMD_SQUADACCEPTINVITE:
      if (strlen(acText)) {
        if (!GetSquadMgr()->m_cInvites.GetCount()) {
          ShowSceneMessage("You have not been invited to any squads");
          g_cLog.Printf("You have not been invited to any squads");
        } else {
          for (i = 0; i < (int)GetSquadMgr()->m_cInvites.GetCount(); i++) {
            if (GetSquadMgr()->m_cInvites[i].m_cName.CompareWild(acText,
                                                                 false)) {
              GetSquadMgr()->AcceptInvitation(GetSelf()->m_szName, acText);
              goto done;
            }
          }
          cText.Format("You have not been invited to squad [%s]", acText);
          ShowSceneMessage(cText.Str());
          g_cLog.Printf(cText.Str());
        }
      } else
        ShowSceneMessage("Please specify a squad to accept invite to");
      break;
    case CMD_SQUADDENYINVITE:
      if (GetSquadMgr()->m_cInvites.GetCount()) {
        for (i = 0; i < (int)GetSquadMgr()->m_cInvites.GetCount(); i++) {
          if (GetSquadMgr()->m_cInvites[i].m_cName.CompareWild(acText, false)) {
            GetSquadMgr()->DenyInvite(GetSelf()->m_szName, acText);
            goto done;
          }
        }
        cText.Format("You have not been invited to squad [%s]", acText);
        ShowSceneMessage(cText.Str());
        g_cLog.Printf(cText.Str());
        goto done;
      } else {
        ShowSceneMessage("You have not been invited to any squads");
        g_cLog.Printf("You have not been invited to any squads");
      }
      break;
    case CMD_SQUADDENYALLINVITES:
      GetSquadMgr()->DenyAllInvites(GetSelf()->m_szName);
      break;
    case CMD_SQUADUNDENYALLINVITES:
      GetSquadMgr()->UndenyAllInvites(GetSelf()->m_szName);
      break;
    case CMD_SQUADDENYSOLICITATION:
      if (strlen(acText)) {
        if (pcShip) strcpy(acText, pcShip->m_szName);
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
          ShowSceneMessage("You are not the squad leader");
          g_cLog.Printf("You are not the squad leader");
        } else {
          if (!GetSquadMgr()->m_cSolicits.GetCount()) {
            ShowSceneMessage("Your squad has not been solicted by any players");
            g_cLog.Printf("Your squad has not been solicted by any players");
            break;
          }
          pcSquad =
              GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
          if (!pcSquad)
            g_cLog.Printf(
                "PANIC -- 4 CAOAWorld::ProcessAsCommand could not get squad "
                "[%ld] for [%s]",
                GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
          else {
            for (i = 0; i < (int)GetSquadMgr()->m_cSolicits.GetCount(); i++) {
              if (GetSquadMgr()->m_cSolicits[i].m_cName.CompareWild(acText,
                                                                    false)) {
                GetSquadMgr()->DenySolicitation(acText, pcSquad->m_cName.Str());
                goto done;
              }
            }
          }
          cText.Format("You have not been solicited by %s", acText);
          ShowSceneMessage(cText.Str());
          g_cLog.Printf(cText.Str());
#if AOA_VERSION >= AOA_2_9_2
          break;
#endif
        }
      } else
        ShowSceneMessage(
            "Please specify the player who's solicitation you wish to deny");
      break;
    case CMD_SQUADDENYALLSOLICITATIONS:
      if (!GetSelf()->GetPlayer()->m_dwSquad) {
        ShowSceneMessage("You are not in a squad");
        g_cLog.Printf("You are not in a squad");
      }
      if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
        ShowSceneMessage("You are not the squad leader");
        g_cLog.Printf("You are not the squad leader");
        break;
      }
      pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
      if (!pcSquad) {
        g_cLog.Printf(
            "PANIC -- 5 CAOAWorld::ProcessAsCommand could not get squad [%ld] "
            "for [%s]",
            GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
      } else
        GetSquadMgr()->DenyAllSolicitations(pcSquad->m_cName.Str());
      break;
    case CMD_SQUADUNDENYALLSOLICITATIONS:
      if (!GetSelf()->GetPlayer()->m_dwSquad) {
        ShowSceneMessage("You are not in a squad");
        g_cLog.Printf("You are not in a squad");
      }
      if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
        ShowSceneMessage("You are not the squad leader");
        g_cLog.Printf("You are not the squad leader");
        break;
      }
      pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
      if (!pcSquad) {
        g_cLog.Printf(
            "PANIC -- 2 CAOAWorld::ProcessAsCommand could not get squad [%ld] "
            "for [%s]",
            GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
      } else
        GetSquadMgr()->UndenyAllSolicitations(pcSquad->m_cName.Str());
      break;
    case CMD_SQUADSETLEADER:
      if (strlen(acText)) {
        if (pcShip) strcpy(acText, pcShip->m_szName);
        if (!GetSelf()->GetPlayer()->m_dwSquad) {
          ShowSceneMessage("You are not in a squad");
          g_cLog.Printf("You are not in a squad");
        }
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
          ShowSceneMessage("You are not the squad leader");
          g_cLog.Printf("You are not the squad leader");
          break;
        }
        pcSquad =
            GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
        if (!pcSquad) {
          g_cLog.Printf(
              "PANIC -- 2 CAOAWorld::ProcessAsCommand could not get squad "
              "[%ld] for [%s]",
              GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
        } else
          GetSquadMgr()->SetSquadLeader(acText, pcSquad->m_cName.Str());
      } else
        ShowSceneMessage("Please specify a player to be the new leader");
      break;
    case CMD_SQUADLEAVE:
      if (!GetSelf()->GetPlayer()->m_dwSquad) {
        ShowSceneMessage("You are not in a squad");
        g_cLog.Printf("You are not in a squad");
        break;
      }
      pcSquad = GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
      if (!pcSquad) {
        g_cLog.Printf(
            "PANIC -- 2 CAOAWorld::ProcessAsCommand could not get squad [%ld] "
            "for [%s]",
            GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
      } else
        GetSquadMgr()->LeaveSquad(GetSelf()->m_szName, pcSquad->m_cName.Str());
      break;
    case CMD_SQUADKICK:
      if (strlen(acText)) {
        if (pcShip) strcpy(acText, pcShip->m_szName);
        if (!GetSelf()->GetPlayer()->m_dwSquad) {
          ShowSceneMessage("You are not in a squad");
          g_cLog.Printf("You are not in a squad");
        }
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
          ShowSceneMessage("You are not the squad leader");
          g_cLog.Printf("You are not the squad leader");
          break;
        }
        pcSquad =
            GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
        if (!pcSquad) {
          g_cLog.Printf(
              "PANIC -- 3 CAOAWorld::ProcessAsCommand could not get squad "
              "[%ld] for [%s]",
              GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
        } else
          GetSquadMgr()->ExpelMember(acText, pcSquad->m_cName.Str());
      } else
        ShowSceneMessage("Please specifiy a player to kick");
      break;
    case CMD_SQUADACCEPTSOLICIT:
      if (strlen(acText)) {
        if (pcShip) strcpy(acText, pcShip->m_szName);
        if (!GetSelf()->GetPlayer()->m_dwSquad) {
          ShowSceneMessage("You are not in a squad");
          g_cLog.Printf("You are not in a squad");
        }
        if (!(GetSelf()->GetPlayer()->m_dwFlags & PLAYER_SQUAD_LEADER)) {
          ShowSceneMessage("You are not the squad leader");
          g_cLog.Printf("You are not the squad leader");
        } else {
          pcSquad =
              GetSquadMgr()->FindSquadById(GetSelf()->GetPlayer()->m_dwSquad);
          if (!pcSquad) {
            g_cLog.Printf(
                "PANIC -- 4 CAOAWorld::ProcessAsCommand could not get squad "
                "[%ld] for [%s]",
                GetSelf()->GetPlayer()->m_dwSquad, GetSelf()->m_szName);
          } else
            GetSquadMgr()->AcceptSolicitation(acText, pcSquad->m_cName.Str());
        }
      } else
        ShowSceneMessage("Please specifiy a player to accept");
      break;
    case CMD_SQUADSOLICITINVITE:
      if (strlen(acText)) {
        GetSquadMgr()->SolicitInvitation(GetSelf()->m_szName, acText);
      } else
        ShowSceneMessage("Please specifiy a squad to solicit");
      break;
    case CMD_SQUADUNSOLICITINVITE:
      if (strlen(acText)) {
        GetSquadMgr()->UnSolicitInvitation(GetSelf()->m_szName, acText);
      } else
        ShowSceneMessage("Please specifiy a squad to un-solicit");
      break;
    // help for making arenas, missions and music
    case CMD_WAYPOINT:
      pFile = fopen("arena1_waypoints.txt", "a");
      if (pFile) {
        fprintf(pFile, "%s %f %f %f\n", acText, GetSelf()->m_sState.m_vPos.x,
                GetSelf()->m_sState.m_vPos.y, GetSelf()->m_sState.m_vPos.z);
        fclose(pFile);
      }
      break;
    case CMD_MSET:
      i = atoi(acArg0);
      g_cLog.Printf("going to try and give %d %s's to myself", i, acText);
      LoadObjectMissiles(GetSelf(), acText, i);
      break;
    case CMD_MOOD:
      i = atoi(acText);
      g_cLog.Printf("Setting mood [%d]", i);
      g_pcScene->SetMusicMood(i);
      break;
    case CMD_MUSICVOL:
#if AOA_VERSION >= AOA_2_8_2
      i = atoi(acText) * MUSIC_VOLUME_FULL / FULL_PERCENT;
#else
      i = atoi(acText);
#endif
#if AOA_VERSION >= AOA_2_9_2
      g_cLog.Printf("Setting volume to [%d]", i);
#else
      g_cLog.Printf("Setting music volume [%d]", i);
#endif
      g_pcSound->SetVolume(ceSoundSTREAMBUFFER, i);
      break;
    case CMD_LOCALAI:
      AddAI(acText, GetSelf()->m_sState.m_vPos.x, GetSelf()->m_sState.m_vPos.y,
            GetSelf()->m_sState.m_vPos.z + LOCAL_AI_DIST, NULL);
      break;
    case CMD_NOMOVE:
      if (GetSelf()->m_bImmobile) {
        GetSelf()->m_bImmobile = false;
        ShowSceneMessage("you are no longer immobile");
      } else {
        GetSelf()->m_bImmobile = true;
        ShowSceneMessage("you are immobile");
      }
      break;
    // messages of the day
    case CMD_MOTD:
      if ((int)g_pcComm->m_pcMsgQueue->m_dwTotal > 0) {
#if AOA_VERSION >= AOA_2_9_2
        sprintf(acArg0, "%d of %d %s",
                g_pcComm->m_pcMsgQueue->m_cMessages.GetCount(),
                g_pcComm->GetMsgQueue()->GetTotal(),
                g_pcLocale->GetText(LTEXT_MESSAGES_RECEIVED));
#else
        sprintf(acArg0, "%d of %d messages received",
                g_pcComm->m_pcMsgQueue->m_cMessages.GetCount(),
                g_pcComm->m_pcMsgQueue->m_dwTotal);
#endif
        ShowSceneMessage(acArg0);
        for (i = 0; i < (int)g_pcComm->GetMsgQueue()->m_cMessages.GetCount();
             i++) {
          CTargetFilter cFilter;
          cFilter.SetSystem(true);
          g_pcScene->MessageFrom(0, &cFilter,
                                 g_pcComm->GetMsgQueue()->GetMessage(i).Str());
        }
      } else {
        CTargetFilter cFilter;
        cFilter.SetSystem(true);
        g_pcScene->MessageFrom(0, &cFilter, "no messages");
      }
      break;
    case CMD_OBJAT: {
      SLoadObject sObject;
      memset(&sObject, 0, sizeof(sObject));
      strcpy(sObject.m_szVesselName, acArg1);
      strcpy(sObject.m_szDataBaseName, OBJECT_DATABASE_FILE);
      strcpy(sObject.m_szName, "TurretTest");
      sObject.m_fX = GetSelf()->m_sState.m_vPos.x;
      sObject.m_fY = GetSelf()->m_sState.m_vPos.y;
      sObject.m_fZ = GetSelf()->m_sState.m_vPos.z + TEST_TURRET_DIST;
#if AOA_VERSION >= AOA_2_9_2
      CGameShip* pcTurret = LoadObject(&sObject);
      pcTurret->SetTerrainType(TERRAIN_SOLID);
#else
      LoadObject(&sObject);
#endif
    } break;
    case CMD_GETMOTDLIST:
      g_pcComm->SendGetMOTDList();
      break;
    case CMD_DELETEMOTD:
      i = atoi(acText);
      if (i)
        g_pcComm->SendDeleteMOTD(i);
      else
        ShowSceneMessage("Invalid MOTD Index");
      break;
    case CMD_ADDMOTD:
      g_pcComm->SendAddMOTD(acText);
      break;
    case CMD_RENUMBERMOTD:
      g_pcComm->SendRenumberMOTD();
      break;
    case CMD_SHOTTRACK:
      if (pcShip) {
        m_pcWatchShip = pcShip;
        m_lSelfShots = 0;
        m_lWatchShots = 0;
        cText.Format("Shot tracking [%s]", pcShip->m_szName);
        ShowSceneMessage(cText.Str());
      } else {
        m_pcWatchShip = NULL;
        ShowSceneMessage("Shot track disabled");
      }
      break;
    case CMD_SQUADLIST:
      if (strlen(acText)) {
        GetSquadMgr()->RequestSquadList(acText);
      } else
        ShowSceneMessage("Please specifiy a squad to list");
      break;
    case CMD_LOCALSTAT:
      if (pcShip) {
        cText.Format("{L} %s: 0x%08X [x%.1f 0x%08X]", pcShip->m_szName,
                     pcShip->GetNetId(), pcShip->m_sState.m_vPos.x,
                     *(DWORD*)&pcShip->m_sState.m_vPos.x);
        ShowSceneMessage(cText.Str());
      }
      break;
    case CMD_MP3:
      g_pcSound->InputOpen(acText);
      g_pcSound->XaudioPlayer::Play();
      break;
    case CMD_CLIP:
      if (GetSelf()->m_bClipping) {
        GetSelf()->m_bClipping = false;
        ShowSceneMessage("you are no longer clipping");
      } else {
        GetSelf()->m_bClipping = true;
        ShowSceneMessage("you are clipping");
      }
      break;
    case CMD_DOCK:
      if (GetSelf()->m_bDocked)
        ShowSceneMessage(
            LOCAL_TEXT(LTEXT_ALREADY_DOCKED, "You are already docked"));
      else {
        fValue = 0.0f;
        CGameShip* pcDock = NULL;
        for (i = 0; i < GetShipCount(); i++) {
          if ((m_acShips[i].m_iTerrainType == TERRAIN_DOCK ||
               m_acShips[i].m_iTerrainType == TERRAIN_CUBE) &&
              m_acShips[i].m_iDormant == SHIP_AWAKE &&
              m_acShips[i].m_pcGfxObj &&
              (fValue == 0.0f || m_acShips[i].m_pcGfxObj->m_fDist < fValue)) {
            fValue = m_acShips[i].m_pcGfxObj->m_fDist;
            pcDock = &m_acShips[i];
          }
        }
        if (pcDock) g_pcScene->SetPilotTarget(pcDock);
      }
      break;
    case CMD_SCENE:
      cText.Format("[%d] objects", GetShipCount());
      ShowSceneMessage(cText);
      break;
    case CMD_MDOCK:
      pFile = fopen("docks.dat", "a");
      if (pFile) {
        fprintf(pFile,
                "{ %.0f, %.0f, %.0f, %ff, %ff, %ff, %ff, %ff, %ff, \"%s\" },\n",
                GetSelf()->m_sState.m_vPos.x, GetSelf()->m_sState.m_vPos.y,
                GetSelf()->m_sState.m_vPos.z, GetSelf()->m_sState.m_vDir.x,
                GetSelf()->m_sState.m_vDir.y, GetSelf()->m_sState.m_vDir.z,
                GetSelf()->m_sState.m_vRight.x, GetSelf()->m_sState.m_vRight.y,
                GetSelf()->m_sState.m_vRight.z, acText);
        fclose(pFile);
      } else
        g_cLog.Printf("Could not open the dock file");
      break;
    case CMD_MWARP:
      pFile = fopen("warps.dat", "a");
      if (pFile) {
        fprintf(pFile, "{ %.0f, %.0f, %.0f, %.0f, %.0f, %.0f, \"%s\" },\n",
                m_fMarkX, m_fMarkY, m_fMarkZ, GetSelf()->m_sState.m_vPos.x,
                GetSelf()->m_sState.m_vPos.y, GetSelf()->m_sState.m_vPos.z,
                acText);
        fclose(pFile);
      } else
        g_cLog.Printf("Could not open the warps file");
      break;
    case CMD_MTRAN:
      pFile = fopen("trans.dat", "a");
      if (pFile) {
        fprintf(pFile, "{ %.0f, %.0f, %.0f, \"%s\" },\n",
                GetSelf()->m_sState.m_vPos.x, GetSelf()->m_sState.m_vPos.y,
                GetSelf()->m_sState.m_vPos.z, acText);
        fclose(pFile);
      } else
        g_cLog.Printf("Could not open the dock file");
      break;
    case CMD_DMARK:
      m_fMarkX = GetSelf()->m_sState.m_vPos.x;
      m_fMarkY = GetSelf()->m_sState.m_vPos.y;
      m_fMarkZ = GetSelf()->m_sState.m_vPos.z;
      ShowSceneMessage("Mark Dropped");
      break;
    case CMD_NAV:
      AddTargetOnlyObject("Buoy", acText, GetSelf()->m_sState.m_vPos.x,
                          GetSelf()->m_sState.m_vPos.y,
                          GetSelf()->m_sState.m_vPos.z);
      break;
    case CMD_NEXT:
      m_pcTargets->TargetNextTableShip();
      break;
    case CMD_TESTSQUADS:
      (new CTestSquads)->Run();
      break;
    case CMD_NEWSCENE:
#if AOA_VERSION >= AOA_2_9_2
      SwitchToNewScene(acText);
#else
      SwitchToNewScene("test");
#endif
      break;
#if AOA_VERSION >= AOA_2_9_2
    case CMD_ARMTORPEDO:
      ShowSceneMessage("Torpedo ARMED");
      ArmTorpedo(GetSelf());
      break;
    case CMD_DISARMTORPEDO:
    case CMD_UNARMTORPEDO:
      ShowSceneMessage("Torpedo DISARMED");
      DisarmTorpedo(GetSelf());
      break;
    case CMD_SETTRS:
      g_pcWorld->SetTorpedoRunSpeed(afArgs[1]);
      sprintf(acLine, "Torpedo run speed set to [%.0f]", afArgs[1]);
      ShowSceneMessage(acLine);
      break;
    case CMD_DUMPOBJ:
      g_cLog.Printf("maxObj[%d] maxPlay[%d]", m_usMaxObjects, m_ucMaxPlayers);
      for (iFound = 0; iFound <= m_ucMaxPlayers; iFound++) {
        g_cLog.Printf(
            "%d, team[%s] p[%s] act[%s] scn[%s] a[%d] t[%s] v[%s] "
            "[%.0f,%.0f,%.0f]",
            iFound,
            m_acSelf[iFound].m_pcTeam ? m_acSelf[iFound].m_pcTeam->m_szName
                                      : "nul",
            m_acSelf[iFound].m_szName,
            m_acSelf[iFound].m_bActive ? "true" : "false",
            m_acSelf[iFound].m_bEnabled ? "true" : "false",
            m_acSelf[iFound].m_dwArena,
            IsTarget(&m_acSelf[iFound]) ? "true" : "false",
            IsVisible(&m_acSelf[iFound]) ? "true" : "false",
            m_acSelf[iFound].m_sState.m_vPos.x,
            m_acSelf[iFound].m_sState.m_vPos.y,
            m_acSelf[iFound].m_sState.m_vPos.z);
      }
      for (i = 0; i <= m_usMaxObjects; i++) {
        g_cLog.Printf(
            "%d team[%s] obj[%s] a[%d] active[%s] scene[%s] "
            "[%.0f,%.0f,%.0f]",
            i, m_acShips[i].m_pcTeam ? m_acShips[i].m_pcTeam->m_szName : "nul",
            m_acShips[i].m_szName, m_acShips[i].m_dwArena,
            m_acShips[i].m_bActive ? "true" : "false",
            m_acShips[i].m_bEnabled ? "true" : "false",
            m_acShips[i].m_sState.m_vPos.x, m_acShips[i].m_sState.m_vPos.y,
            m_acShips[i].m_sState.m_vPos.z);
      }
      break;
    case CMD_LOADTEST: {
      SLoadObject sObject;
      memset(&sObject, 0, sizeof(sObject));
      strcpy(sObject.m_szVesselName, "warp");
      strcpy(sObject.m_szDataBaseName, OBJECT_DATABASE_FILE);
      strcpy(sObject.m_szName, "TurretTest");
      sObject.m_fX = GetSelf()->m_sState.m_vPos.x;
      sObject.m_fY = GetSelf()->m_sState.m_vPos.y;
      sObject.m_fZ = GetSelf()->m_sState.m_vPos.z + TEST_TURRET_DIST;
      LoadObject(&sObject);
    } break;
    case CMD_UNLOADTEST:
      for (iArgCount = 0; iArgCount < m_usMaxObjects; iArgCount++) {
        if (strcmp(m_acShips[iArgCount].m_szName, "TurretTest") == 0)
          m_acShips[iArgCount].m_bDead = true;
      }
      break;
    case CMD_MARKPOINT:
      pFile = fopen("c:\\points.txt", "a");
      if (pFile) {
        fprintf(pFile, "%.0f, %.0f, %.0f, %s\n", GetSelf()->m_sState.m_vPos.x,
                GetSelf()->m_sState.m_vPos.y, GetSelf()->m_sState.m_vPos.z,
                acText);
        fclose(pFile);
      } else
        break;
      // the original goes on into the next command here
    case CMD_LOADCHASE:
      SLoadObject sObject;
      if (!g_pcViewShip) {
        memset(&sObject, 0, sizeof(sObject));
        strcpy(sObject.m_szVesselName, GetSelf()->m_cVesselName.Str());
        strcpy(sObject.m_szDataBaseName, OBJECT_DATABASE_FILE);
        strcpy(sObject.m_szName, "TurretTest");
        sObject.m_fX = 0.0f;
        sObject.m_fY = 0.0f;
        sObject.m_fZ = 0.0f;
        LoadObject(&sObject);
        g_pcViewShip = AllocNewObject(OBJECT_SHIP, ANY_FREE_PLACE, 0u);
        g_pcViewShip->SetName(GetSelf()->m_szName, SETNAME_TELL_VIEWS);
        ChangeObjectVessel(g_pcViewShip, GetSelf()->m_cVesselName.Str(),
                           GetSelf()->m_cDatabaseName.Str());
        g_pcViewShip->m_iOwnTeamSlot = DISPSLOT_ALLIED;
        g_pcViewShip->m_iOtherTeamSlot = DISPSLOT_UNFRIENDLY;
        g_pcViewShip->m_bSolid = false;
      }
      break;
#else
    case CMD_GETROSTER:
#if AOA_VERSION < AOA_2_8_2
      g_pcComm->SetSquad(aiArgs[1]);
#endif
      break;
    // missions
    case CMD_MISSIONJOIN:
      for (i = 0; i < (int)m_cMissions.m_uCount; i++) {
        for (iFound = 0;
             iFound < (int)m_cMissions.m_pacList[i]->m_cGroups.GetCount();
             iFound++) {
          if (m_cMissions.m_pacList[i]->m_cGroups[iFound].m_cName.Compare(
                  acText, true)) {
            g_cLog.Printf("JOINMISSION- joining group [%s]", acText);
            LoadMissionGroupPlayerMembers(
                GetSelf(), m_cMissions.m_pacList[i],
                &m_cMissions.m_pacList[i]->m_cGroups[iFound]);
            i = m_cMissions.m_uCount;
            break;
          }
        }
      }
      break;
    case CMD_MISSIONLIST: {
      CTargetFilter cFilter;
      cFilter.SetAll(true);
      g_pcScene->MessageFrom(0, &cFilter, m_pcMissions->GetNameList());
    } break;
    case CMD_MISSIONLOAD:
      g_cLog.Printf("%s", m_bServer ? "true" : "false");
      if (m_bOffline)
        LoadMission(acText, 0u);
      else
        g_pcComm->SendRemoteCommand(acLine + 1, m_szRemotePassword, 0u);
      break;
#endif
  }
done:;
}

// FUNCTION: AOA_2_8_0 0x4AEDF0
// ?UpdateTerrain@CAOAWorld@@QAEXXZ
void CAOAWorld::UpdateTerrain() {
  if (!m_bTrackTerrain) return;
  if (m_pcTerrainObjects->FindTerrain(&GetSelf()->m_sState) == m_pcTerrain)
    return;
  m_pcTerrain = m_pcTerrainObjects->FindTerrain(&GetSelf()->m_sState);
  if (m_pcTerrain)
    g_cLog.Printf("Selected new: [%s]", m_pcTerrain->m_szName);
  else
    g_cLog.Printf("No terrain selected");
}

// FUNCTION: AOA_2_8_0 0x4AEE60
// ?ShakeSelf@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::ShakeSelf(CGameShip* pcShip) {
  if (m_pcCollisions) m_pcCollisions->ShakeShip(GetSelf(), pcShip, 0.0f);
}

// Handles the collisions and the docks: undocks when the autopilot has no
// target any more, docks at the one it flies to, and tells when one is near.
// FUNCTION: AOA_2_8_0 0x4AEE90
// ?Update@CAOAWorld@@QAEXXZ
void CAOAWorld::Update() {
  if (m_pcCollisions) m_pcCollisions->ProcessCollisions();
#if AOA_VERSION >= AOA_2_8_2
  CGameShip* pcTarget = GetSelf()->GetAutoPilot()->m_pcTarget;
#else
  CGameShip* pcTarget = g_pcScene->m_pcPilot->m_pcTarget;
#endif
  if (pcTarget && pcTarget->m_iTerrainType == TERRAIN_DOCK)
    g_pcScene->SetPilotRange(DOCK_PILOT_RANGE);
  bool bDocked = GetSelf()->m_bDocked;
  if (bDocked && !pcTarget) {
    // the body of UnDockObject, repeated here
    CGameShip* pcObj = GetSelf();
    if (!pcObj)
      g_cLog.Printf("WARNING CAOAWorld::UnDockObject NULL pcObj");
    else if (pcObj->m_bDocked)
      pcObj->m_bDocked = false;
    ShowSceneMessage(
        LOCAL_TEXT(LTEXT_UNDOCKED, "Undocked shields re-energized"));
    return;
  }
  if (pcTarget && pcTarget->m_pcGfxObj &&
      pcTarget->m_pcGfxObj->m_fDist < DOCK_RANGE &&
      pcTarget->m_iTerrainType == TERRAIN_DOCK && !bDocked) {
    if (GetSelf()->m_sState.m_fSpeed > DOCK_MAX_SPEED) {
      ShowSceneMessage(LOCAL_TEXT(LTEXT_TOO_FAST_TO_DOCK,
                                  "You are travelling to fast to dock"));
      return;
    }
    DockObject(GetSelf(), pcTarget);
    ShowSceneMessage(LOCAL_TEXT(
        LTEXT_DOCKED, "Docked, You may change ships without penalty"));
    GetSelf()->m_bRefitted = false;
    g_pcSound->PlayBuffer(ceSoundDOCKING, false);
    return;
  }
  if (pcTarget && pcTarget->m_pcGfxObj &&
      pcTarget->m_pcGfxObj->m_fDist < DOCK_RANGE &&
      pcTarget->m_iTerrainType == TERRAIN_CUBE && !bDocked) {
    g_pcComm->SendQuitToStation(GetSelf(), pcTarget->m_szName);
    return;
  }
  for (unsigned short i = 0u; i < m_usMaxObjects; i++) {
    if (m_acShips[i].m_iTerrainType == TERRAIN_DOCK &&
        m_acShips[i].m_pcGfxObj &&
        m_acShips[i].m_pcGfxObj->m_fDist < m_fNearDockRange &&
        m_acShips[i].m_iDormant == SHIP_AWAKE) {
      if (!m_acShips[i].m_bNearNotified) {
        ShowSceneMessage(LOCAL_TEXT(LTEXT_NEAR_DOCK,
                                    "Near Dock, command: /dock to resupply"));
        m_acShips[i].m_bNearNotified = true;
      }
    } else if (m_acShips[i].m_iTerrainType == TERRAIN_CUBE &&
               m_acShips[i].m_pcGfxObj &&
               m_acShips[i].m_pcGfxObj->m_fDist < m_fNearDockRange &&
               m_acShips[i].m_iDormant == SHIP_AWAKE) {
      if (!m_acShips[i].m_bNearNotified) {
        ShowSceneMessage(LOCAL_TEXT(
            LTEXT_NEAR_RESUPPLY,
            "Near Resupply Center, command: /dock to Enter Station"));
        m_acShips[i].m_bNearNotified = true;
      }
    } else
      m_acShips[i].m_bNearNotified = false;
  }
}

// FUNCTION: AOA_2_8_0 0x4AF0E0
// ?SetObjectTeam@CAOAWorld@@QAEXPAVCGameShip@@PBDK@Z
void CAOAWorld::SetObjectTeam(CGameShip* pcShip, const char* pcTeam,
                              DWORD dwTag) {
  if (pcShip && pcTeam) {
    SPacketObjectToTeam sRequest;
    sRequest.SetObject(pcShip->m_dwNetId);
    sRequest.SetTeam(pcTeam, dwTag);
    sRequest.m_bEnabled = true;
    ObjectToTeam(&sRequest);
  }
}

// FUNCTION: AOA_2_8_0 0x4AF150
// ?SetObjectTeam@CAOAWorld@@QAEXPAVCGameShip@@PBVCTeam@@@Z
void CAOAWorld::SetObjectTeam(CGameShip* pcShip, const CTeam* pcTeam) {
  if (pcShip && pcTeam) {
    SPacketObjectToTeam sRequest;
    sRequest.m_dwObjectId = pcShip->m_dwNetId;
    sRequest.SetTeam(pcTeam->m_szName, pcTeam->m_dwTag);
    sRequest.m_bEnabled = true;
    ObjectToTeam(&sRequest);
  }
}

// FUNCTION: AOA_2_8_0 0x4AF1C0
// ?ObjectToTeam@CAOAWorld@@QAEXPAUSPacketObjectToTeam@@@Z
void CAOAWorld::ObjectToTeam(SPacketObjectToTeam* pRequest) {
  DWORD dwId = pRequest->m_dwObjectId;
  pRequest->m_bFound = false;
  CGameShip* pcObj = FindShipByNetId(dwId);
  if (!pcObj) {
    g_cLog.Printf("WARNING ::ObjectToTeam Did not match tag 0x%08X", dwId);
    return;
  }

  CTeam* pcTeam = m_pcteamHdlr->FindByTag(pRequest->m_dwTeamTag);
  pcObj->SetEnabled(pRequest->m_bEnabled != false);
  if (pcObj->m_pcTeam && pcTeam == pcObj->m_pcTeam) return;
  FindNewTeamLeader(pcObj->m_pcTeam, pcObj);
  m_pcteamHdlr->Remove(pcObj);
  if (IsSelfShip(pcObj)) m_pcGameRules->Remove(pcObj);
  if (!pcTeam) {
    pcTeam = m_pcteamHdlr->Create(pRequest->m_szTeam, pRequest->m_dwTeamTag);
    m_pcteamHdlr->ObjectToTeam(pcObj, pcTeam);
    FindNewTeamLeader(pcObj->m_pcTeam, NULL);
  } else {
    m_pcteamHdlr->ObjectToTeam(pcObj, pcTeam);
    if (!pcTeam->m_pcOwner) FindNewTeamLeader(pcObj->m_pcTeam, NULL);
  }
  if (m_pcGameRules->m_bActive && m_pcGameRules->HasTeam(pcTeam)) {
    const bool& rbSelf = (pcObj->m_dwNetId & NETID_SELF) ? true : false;
    if (rbSelf) m_pcGameRules->AddToTeam(pcTeam, pcObj);
  }
  pcObj->SetAttitudeByTeam(GetSelf()->m_pcTeam);
  if (m_bServer) m_pcTerrainObjects->UpdateTurretGroups();
  if (pcObj == GetSelf()) SetAllAttitudesByTeam(pcObj->m_pcTeam);
}

#pragma auto_inline( \
    off)  // open: ObjectToTeam calls it; an unused object with a destructor in
          // the function would explain it, but leaves no trace that proves it
// FUNCTION: AOA_2_8_0 0x4AF420
// ?IsSelfShip@CAOAWorld@@QAE_NPAVCGameShip@@@Z
bool CAOAWorld::IsSelfShip(CGameShip* pcShip) {
  if (!pcShip) return false;
  return (pcShip->m_dwNetId & NETID_SELF) ? true : false;
}

#pragma auto_inline(on)

// FUNCTION: AOA_2_8_0 0x4AF440
// ?SetObjectToBotTeam@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::SetObjectToBotTeam(CGameShip* pcShip) {
  const CTeam* pTeam = m_pcteamHdlr->Find("bot");
  SPacketObjectToTeam sRequest;
  sRequest.m_dwObjectId = pcShip->m_dwNetId;
  strcpy(sRequest.m_szTeam, "bot");
  sRequest.m_bEnabled = true;
  if (!pTeam)
    sRequest.m_dwTeamTag = 0u;
  else
    sRequest.m_dwTeamTag = pTeam->m_dwTag;
  ObjectToTeam(&sRequest);
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4AD890
// ?SetObjectToRedTeam@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::SetObjectToRedTeam(CGameShip* pcShip) {
  const CTeam* pTeam = m_pcteamHdlr->Find("red");
  SPacketObjectToTeam sRequest;
  sRequest.m_dwObjectId = pcShip->m_dwNetId;
  strcpy(sRequest.m_szTeam, "red");
  sRequest.m_bEnabled = true;
  if (!pTeam)
    sRequest.m_dwTeamTag = 0u;
  else
    sRequest.m_dwTeamTag = pTeam->m_dwTag;
  ObjectToTeam(&sRequest);
}

// GUESS: not in the exe, the linker dropped it. Known from: "blue" stands here
// in .data, behind the functions for "bot" and "red". Made up: the rest.
void SetObjectToBlueTeam(CAOAWorld* pcWorld, CGameShip* pcShip) {
  const CTeam* pTeam = pcWorld->m_pcteamHdlr->Find("blue");
  SPacketObjectToTeam sRequest;
  sRequest.m_dwObjectId = pcShip->m_dwNetId;
  strcpy(sRequest.m_szTeam, "blue");
  sRequest.m_bEnabled = true;
  if (!pTeam)
    sRequest.m_dwTeamTag = 0u;
  else
    sRequest.m_dwTeamTag = pTeam->m_dwTag;
  pcWorld->ObjectToTeam(&sRequest);
}
#endif

// FUNCTION: AOA_2_8_0 0x4AF4C0
// ?SetAllAttitudesByTeam@CAOAWorld@@QAEXPAVCTeam@@@Z
void CAOAWorld::SetAllAttitudesByTeam(CTeam* pcTeam) {
  if (!pcTeam) {
    g_cLog.Printf("WARNING CAOAWorld::SetAllAttitudesByTeam T NULL");
    return;
  }
  unsigned int i;
  for (i = 1u; i < m_ucMaxPlayers; i++) {
    if (m_acSelf[i].m_bActive) m_acSelf[i].SetAttitudeByTeam(pcTeam);
  }
  for (i = 0u; i < m_usMaxObjects; i++) {
    CGameShip* pcShip = &m_acShips[i];
    if (pcShip->m_bActive && pcShip->m_bFollowsTeam) {
      if ((!m_pcScripts->FindParams(pcShip) ||
           pcShip->m_iTerrainType == TERRAIN_TURRET) &&
          pcShip->m_iTerrainType != TERRAIN_POWERUP_ZONE)
        pcShip->SetAttitudeByTeam(pcTeam);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4AF590
// ?OnEnterSafeZone@CAOAWorld@@QAEXPAVCPlayer@@@Z
void CAOAWorld::OnEnterSafeZone(CPlayer* pcSelf) {
  for (unsigned short i = 0u; i < m_usMaxObjects; i++) {
    CGameShip* pcShip = GetShip(i);
    if (pcShip->m_pcOwner == pcSelf && pcShip->m_bKeepInSafeZone == false) {
      pcShip->m_bDead = true;
      if (m_bServer) {
        for (BYTE j = 1u; j < m_ucMaxPlayers; j++) {
#if AOA_VERSION >= AOA_2_9_2
          g_pcComm->SendRemoveObject(j, i, 0u);
#else
          g_pcComm->SendRemoveObject(j, i);
#endif
        }
      } else {
        g_pcComm->SendShipKilled(0u, pcShip);
      }
    }
  }
}

// The server reports that a ship has touched a flag: plays the sound, shows the
// message and notes who carries it.
// FUNCTION: AOA_2_8_0 0x4AF660
// ?ProcessHitFlag@CAOAWorld@@QAEXPAUSPacketHitFlag@@@Z
void CAOAWorld::ProcessHitFlag(SPacketHitFlag* psHit) {
  CGameShip* pcFlag = FindShipByNetId(psHit->m_dwFlagId);
  CGameShip* pcHolder = FindShipByNetId(psHit->m_dwHolder);
  if (!pcFlag) {
    g_cLog.Printf("CAOAWorld::ProcessHitFlag O Null");
    return;
  }
  if (!pcHolder) {
    g_cLog.Printf("CAOAWorld::ProcessHitFlag H Null");
    return;
  }
  CStr cText;
  long lTime;
  switch (pcFlag->m_iTerrainType) {
    // a flag that is carried for a while
    case TERRAIN_CAPTURE_FLAG:
      if (g_pcSound->SetSoundByKinetics(
              ceSoundCAPTURE_PICKUP, &GetSelf()->m_sState, &pcFlag->m_sState))
        g_pcSound->Play(ceSoundCAPTURE_PICKUP, SOUND_ONCE);
      if (psHit->m_bSameTeam) {
#if AOA_VERSION >= AOA_2_9_2
        cText.Format("%s [%s] %s [%s]", g_pcLocale->GetText(LTEXT_FLAG),
                     pcFlag->m_szName,
                     g_pcLocale->GetText(LTEXT_PICKED_UP_BY_TEAM),
                     pcHolder->m_szName);
#else
        cText.Format("Flag [%s] Picked up by your team [%s]", pcFlag->m_szName,
                     pcHolder->m_szName);
#endif
        pcFlag->SetDisposition(DISP_FRIENDLY);
        ShowSceneMessage(cText.Str());
      } else
        pcFlag->SetDisposition(DISP_UNFRIENDLY);
      pcHolder->m_pcFlag = pcFlag;
      lTime = m_lCarryFlagTime;
      pcHolder->m_iCarryTime = lTime;
      break;
    // a team's own flag: the others carry it away, its own team puts it back
    case TERRAIN_TEAM_FLAG:
      if (g_pcSound->SetSoundByKinetics(
              ceSoundCAPTURE_PICKUP, &m_acSelf[0].m_sState, &pcFlag->m_sState))
        g_pcSound->Play(ceSoundCAPTURE_PICKUP, SOUND_ONCE);
      if (pcFlag->GetTeam() != pcHolder->GetTeam()) {
#if AOA_VERSION >= AOA_2_9_2
        cText.Format("[%s] %s [%s]", pcFlag->m_szName,
                     g_pcLocale->GetText(LTEXT_PICKED_UP_BY),
                     pcHolder->m_szName);
#else
        cText.Format("[%s] Picked up by [%s]", pcFlag->m_szName,
                     pcHolder->m_szName);
#endif
        ShowSceneMessage(cText.Str());
        pcHolder->m_pcFlag = pcFlag;
        if (pcFlag->GetTeam() == m_apcFlags[1]->m_pcTeam)
          m_apcFlagCarriers[1] = pcHolder;
        else if (pcFlag == m_apcFlags[0])
          m_apcFlagCarriers[0] = pcHolder;
      } else {
#if AOA_VERSION >= AOA_2_9_2
        cText.Format("[%s] %s", pcFlag->m_szName,
                     g_pcLocale->GetText(LTEXT_HAS_BEEN_RESET));
#else
        cText.Format("[%s] has been reset", pcFlag->m_szName);
#endif
        ShowSceneMessage(cText.Str());
      }
      break;
    // any other flag stays where it is and changes its owner
    default:
      if (g_pcSound->SetSoundByKinetics(ceSoundHITFLAG, &GetSelf()->m_sState,
                                        &pcFlag->m_sState))
        g_pcSound->Play(ceSoundHITFLAG, SOUND_ONCE);
      if (psHit->m_bSameTeam) {
#if AOA_VERSION >= AOA_2_9_2
        cText.Format("%s [%s] %s [%s]", g_pcLocale->GetText(LTEXT_FLAG),
                     pcFlag->m_szName,
                     g_pcLocale->GetText(LTEXT_CLAIMED_BY_TEAM),
                     pcHolder->m_szName);
#else
        cText.Format("Flag [%s] has been claimed by your team [%s]",
                     pcFlag->m_szName, pcHolder->m_szName);
#endif
        pcFlag->SetDisposition(DISP_FRIENDLY);
        ShowSceneMessage(cText.Str());
      } else
        pcFlag->SetDisposition(DISP_UNFRIENDLY);
      break;
  }
}

#if AOA_VERSION >= AOA_2_9_2
// A flag was picked up, scored or dropped, as the server tells it.
// FUNCTION: AOA_2_9_2 0x4ADFF0
// ?ProcessFlagStatus@CAOAWorld@@QAEXPAUSFlagStatus@@@Z
void CAOAWorld::ProcessFlagStatus(SFlagStatus* psStatus) {
  if (!psStatus) return;
  CGameShip* pcFlag = FindShipByNetId(psStatus->m_dwFlagId);
  CGameShip* pcHolder = FindShipByNetId(psStatus->m_dwHolder);
  bool bEnabled = psStatus->m_bEnabled;
  bool bSilent = psStatus->m_bSilent;
  bool bScored = psStatus->m_bScored;
  if (!pcFlag) {
    g_cLog.Printf("CAOAWorld::ProcessFlagStatus did not find flag [%d]",
                  psStatus->m_dwFlagId);
    return;
  }
  char acText[TEXT_LEN];
  if (pcHolder) {
    g_pcSound->Play(ceSoundHITFLAG, SOUND_ONCE);
    sprintf(acText, "%s %s %s", pcHolder->m_szName,
            g_pcLocale->GetText(LTEXT_PICKED_UP), pcFlag->m_szName);
    if (pcFlag->m_pcOwner) pcFlag->m_pcOwner->m_pcFlag = NULL;
    pcHolder->m_pcFlag = pcFlag;
    pcFlag->m_pcOwner = (CPlayer*)pcHolder;
  } else {
    pcHolder = pcFlag->m_pcOwner;
    if (pcHolder) {
      if (bScored) {
        sprintf(acText, "%s %s %s!", pcHolder->m_szName,
                g_pcLocale->GetText(LTEXT_SCORED), pcFlag->m_szName);
        g_pcSound->Play(ceSoundALL_YOUR_BASE, SOUND_ONCE);
      } else {
        sprintf(acText, "%s %s %s", pcHolder->m_szName,
                g_pcLocale->GetText(LTEXT_DROPPED), pcFlag->m_szName);
      }
      pcFlag->m_pcOwner->m_pcFlag = NULL;
    } else if (bScored) {
      sprintf(acText, "%s %s!", pcFlag->m_szName,
              g_pcLocale->GetText(LTEXT_SCORED));
      g_pcSound->Play(ceSoundALL_YOUR_BASE, SOUND_ONCE);
    } else
      sprintf(acText, "%s %s", pcFlag->m_szName,
              g_pcLocale->GetText(LTEXT_DROPPED));
    pcFlag->m_pcOwner = NULL;
  }
  if (!bSilent) ShowSceneMessage(acText);
  pcFlag->SetEnabled(bEnabled);
  pcFlag->m_sState.SetPos(psStatus->m_fX, psStatus->m_fY, psStatus->m_fZ);
}
#endif

// FUNCTION: AOA_2_8_0 0x4AFB60
// ?CheckSelfNear@CAOAWorld@@QAEXXZ
void CAOAWorld::CheckSelfNear() {
  if (m_bServer) return;
  GetSelf()->m_bSelfNear = false;
  for (BYTE i = 0u; i < m_ucMaxPlayers; i++) {
    if (m_acSelf[i].m_bActive &&
        GetSelf()->m_sState.DistanceTo(&m_acSelf[i].m_sState) <
            m_fSelfNearRange) {
      GetSelf()->m_bSelfNear = true;
      return;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4AFBF0
// ?ToggleInvulnerable@CAOAWorld@@QAEXXZ
void CAOAWorld::ToggleInvulnerable() {
  if (GetSelf()->m_bInvulnerable) {
    GetSelf()->m_bInvulnerable = false;
    ShowSceneMessage("you are no longer invulnerable");
  } else {
    GetSelf()->m_bInvulnerable = true;
    ShowSceneMessage("you are invulnerable");
  }
}

// FUNCTION: AOA_2_8_0 0x4AFC30
// ?PlayLockWarning@CAOAWorld@@QAEHXZ
int CAOAWorld::PlayLockWarning() {
  int iCount = 0;
  float fNearest = FARTHER_THAN_ALL;
  for (unsigned short i = 0u; i < m_usMaxObjects; i++) {
    CGameShip* pcShip = &m_acShips[i];
    if (pcShip->m_bActive && pcShip->m_bMissile &&
        pcShip->m_pcTargetShip == GetSelf()) {
      iCount++;
      float fDist = (float)sqrt(
          (pcShip->m_sState.m_vPos.x - GetSelf()->m_sState.m_vPos.x) *
              (pcShip->m_sState.m_vPos.x - GetSelf()->m_sState.m_vPos.x) +
          (pcShip->m_sState.m_vPos.y - GetSelf()->m_sState.m_vPos.y) *
              (pcShip->m_sState.m_vPos.y - GetSelf()->m_sState.m_vPos.y) +
          (pcShip->m_sState.m_vPos.z - GetSelf()->m_sState.m_vPos.z) *
              (pcShip->m_sState.m_vPos.z - GetSelf()->m_sState.m_vPos.z));
      if (fDist < fNearest) fNearest = fDist;
    }
  }
  if (iCount != 0) {
    g_pcSound->Play(ceSoundMISSILEALARM1, SOUND_ONCE);
    float fDelay = fNearest * ALARM_DELAY_PER_DIST;
    if (fDelay < ALARM_LEAST_DELAY)
      fDelay = ALARM_LEAST_DELAY;
    else if (fDelay > ALARM_MOST_DELAY)
      fDelay = ALARM_MOST_DELAY;
    return (int)fDelay;
  }
  return MISSILE_ALARM_WAIT;
}

// FUNCTION: AOA_2_8_0 0x4AFD40
// ?ProcessEnterPrivMode@CAOAWorld@@QAEXPAUSEnterPrivMode@@@Z
void CAOAWorld::ProcessEnterPrivMode(SEnterPrivMode* psEnter) {
  if (!psEnter) {
    g_cLog.Printf("WARNING CAOAWorld::ProcessEnterPrivMode null psEnter");
    return;
  }
  CPlayer* pcSelf = FindSelfByNetId(psEnter->m_dwObjectId);
  if (pcSelf) pcSelf->m_bPrivMode = true;
}

// FUNCTION: AOA_2_8_0 0x4AFDC0
// ?ProcessExitPrivMode@CAOAWorld@@QAEXPAUSExitPrivMode@@@Z
void CAOAWorld::ProcessExitPrivMode(SExitPrivMode* psExit) {
  if (!psExit) {
    g_cLog.Printf("WARNING CAOAWorld::ProcessEnterPrivMode null psExit");
    return;
  }
  CPlayer* pcSelf = FindSelfByNetId(psExit->m_dwObjectId);
  if (pcSelf) pcSelf->m_bPrivMode = false;
}

// FUNCTION: AOA_2_8_0 0x4AFE40
// ?PickStartPos@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::PickStartPos(CGameShip* pcShip) {
  bool bTaken;
  do {
    bTaken = false;
    pcShip->m_iCarryTime = START_CARRY_TIME;
    pcShip->GetState()->SetPos(
        g_pcRandom->RandRange(-m_fStartRange, m_fStartRange) + m_vStart.x,
        g_pcRandom->RandRange(-m_fStartRange, m_fStartRange) + m_vStart.y,
        g_pcRandom->RandRange(-m_fStartRange, m_fStartRange) + m_vStart.z);
    for (CGameShip* pcOther = m_pcTerrainObjects->m_pcFirst; pcOther;
         pcOther = pcOther->GetNext()) {
      if (pcOther->GetGfxObj()) {
        float fRadius = pcOther->GetGfxObj()->m_fRadius;
        if (pcShip->GetState()->DistanceTo(pcOther->GetState()) <
            fRadius * START_GAP_RADII) {
          bTaken = true;
          break;
        }
      }
    }
  } while (bTaken);
}

// FUNCTION: AOA_2_8_0 0x4B0010
// ?ProcessTransferFlag@CAOAWorld@@QAEXPAUSTransferFlag@@@Z
void CAOAWorld::ProcessTransferFlag(STransferFlag* psTransfer) {
  CGameShip* pcFlag = FindShipByNetId(psTransfer->m_dwFlagId);
  CGameShip* pcHolder = FindShipByNetId(psTransfer->m_dwHolder);
  if (!pcFlag) {
    g_cLog.Printf("CAOAWorld::ProcessTransferFlag F Null");
    return;
  }
  pcFlag->SetEnabled(psTransfer->m_bShow != 0);
  // who aimed at the flag now aims at the one who carries it
  if (!psTransfer->m_bShow) {
    for (BYTE i = 0u; i < m_pcTargets->m_ucEntries; i++) {
      if (m_pcTargets->GetEntry(i) == pcFlag) {
        if (pcHolder == GetSelf())
          m_pcTargets->SetTarget(NULL, i);
        else if (pcHolder)
          m_pcTargets->SetTarget(pcHolder, i);
      }
    }
  }
  float fX = psTransfer->m_fX;
  pcFlag->m_sState.SetPos(fX, fX, fX);
  // nobody else carries it any more
  for (char cSelf = 0; cSelf < m_ucMaxPlayers; cSelf++) {
    if (m_acSelf[cSelf].m_pcFlag == pcFlag) {
      m_acSelf[cSelf].m_pcFlag = NULL;
      m_acSelf[cSelf].m_iCarryTime = -1;
    }
  }
  // the same as when the holder had flown into it, and the flag may change to
  // the holder's team or back to the bots
  if (pcHolder) {
    SPacketHitFlag sHit;
    sHit.m_dwFlagId = psTransfer->m_dwFlagId;
    sHit.m_bSameTeam = pcHolder->m_pcTeam == pcFlag->m_pcTeam;
    sHit.m_dwHolder = psTransfer->m_dwHolder;
    ProcessHitFlag(&sHit);
    if (psTransfer->m_bToTeam) {
      CTeam* pcTeam = pcHolder->m_pcTeam;
      if (pcTeam) {
        SPacketObjectToTeam sTeam;
        sTeam.m_dwObjectId = pcFlag->m_dwNetId;
        sTeam.m_dwTeamTag = pcTeam->m_dwTag;
        strcpy(sTeam.m_szTeam, pcTeam->m_szName);
        sTeam.m_bEnabled = true;
        ObjectToTeam(&sTeam);
      }
    }
  } else if (psTransfer->m_bToTeam) {
    CTeam* pcTeam = m_pcteamHdlr->Find("bot");
    SPacketObjectToTeam sTeam;
    sTeam.m_dwObjectId = pcFlag->m_dwNetId;
    strcpy(sTeam.m_szTeam, "bot");
    sTeam.m_bEnabled = true;
    if (!pcTeam)
      sTeam.m_dwTeamTag = 0u;
    else
      sTeam.m_dwTeamTag = pcTeam->m_dwTag;
    ObjectToTeam(&sTeam);
  }
}

// FUNCTION: AOA_2_8_0 0x4B0470
// ?SetupTfcGame@CAOAWorld@@QAEXH@Z
void CAOAWorld::SetupTfcGame(int bTfc) {
  if (bTfc) g_cLog.Printf("setting up TFC game, client-side");
}

// FUNCTION: AOA_2_8_0 0x4B0490
// ?PlayerSquadTransfer@CAOAWorld@@QAEXPAUSPlayerSquadTransfer@@@Z
void CAOAWorld::PlayerSquadTransfer(
    SPlayerSquadTransfer* psPlayerSquadTransfer) {
  if (!psPlayerSquadTransfer) {
    g_cLog.Printf("CAOAWorld::PlayerSquadTransfer null psPlayerSquadTransfer");
    return;
  }
  g_cLog.Printf("CAOAWorld::PlayerSquadTransfer");
  for (int i = 0; i < m_ucMaxPlayers; i++) {
    CPlayer* pcSelf = &m_acSelf[i];
    if (pcSelf->m_bActive && pcSelf->m_psPlayer &&
        pcSelf->m_psPlayer->m_dwId == psPlayerSquadTransfer->m_dwPlayer) {
      pcSelf->m_psPlayer->m_dwSquad = psPlayerSquadTransfer->m_dwSquad;
      pcSelf->m_psPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
      if (psPlayerSquadTransfer->m_dwSquad) {
#if AOA_VERSION < AOA_2_8_2
        g_pcComm->SetSquad(psPlayerSquadTransfer->m_dwSquad);
#endif
        if (psPlayerSquadTransfer->m_dwLeader == pcSelf->m_psPlayer->m_dwId)
          pcSelf->m_psPlayer->m_dwFlags |= PLAYER_SQUAD_LEADER;
      }
      break;
    }
  }
  if (psPlayerSquadTransfer->m_dwPlayer == GetSelf()->m_psPlayer->m_dwId)
    g_pcComm->SendRequestSquadListByPlayer();
}

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4AEE60
// ?ChangePlayerArena@CAOAWorld@@QAEXPAUSPlayerArena@@@Z
void CAOAWorld::ChangePlayerArena(SPlayerArena* psChange) {
  CPlayer* pcPlayer = FindSelfByNetId(psChange->m_dwPlayer);
  if (!pcPlayer) {
    g_cLog.Printf("Change player arena- player was not found");
    return;
  }
  if (!pcPlayer->m_bActive) {
    g_cLog.Printf("Change player arena- player was not active");
    return;
  }
  g_cLog.Printf("Changing player [%s] to arena [%d]", pcPlayer->m_szName,
                psChange->m_dwArena);
  pcPlayer->m_dwArena = psChange->m_dwArena;
  pcPlayer->SetEnabled(psChange->m_dwArena == GetSelf()->m_dwArena);
}
#endif

// FUNCTION: AOA_2_8_0 0x4B0570
// ?DockObject@CAOAWorld@@QAEXPAVCPlayer@@PAVCGameShip@@@Z
void CAOAWorld::DockObject(CPlayer* pcObj, CGameShip* pcDockingWith) {
  if (!pcObj) {
    g_cLog.Printf("WARNING CAOAWorld::DockObject NULL pcObj");
    return;
  }
  if (!pcDockingWith) {
    g_cLog.Printf("WARNING CAOAWorld::DockObject NULL pcDockingWith");
    return;
  }
  if (pcObj->m_bDocked) return;
  pcObj->m_sState.SetVelocity(0, 0, 0);
  pcObj->m_bDocked = true;
  switch (pcDockingWith->m_iTerrainType) {
    case TERRAIN_DOCK:
      break;
    case TERRAIN_CUBE:
      g_pcComm->SendQuitToStation(pcObj, pcDockingWith->m_szName);
      break;
    default:
      g_cLog.Printf(
          "CAOAWorld::DockObject Docking with unknown object [0x%08X:%s]:%d",
          pcDockingWith->m_dwNetId, pcDockingWith->m_szName,
          pcDockingWith->m_iTerrainType);
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x4B0620
// ?UnDockObject@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::UnDockObject(CGameShip* pcObj) {
  if (!pcObj) {
    g_cLog.Printf("WARNING CAOAWorld::UnDockObject NULL pcObj");
    return;
  }
  if (pcObj->m_bDocked) pcObj->m_bDocked = false;
}

// FUNCTION: AOA_2_8_0 0x4B0660
// ?SetArenaList@CAOAWorld@@QAEXPAUSArenaListEntry@@I@Z
void CAOAWorld::SetArenaList(SArenaListEntry* psEntries, unsigned int uCount) {
  m_cArenaList.Empty();
  m_bAllArenas = false;
  for (unsigned int i = 0u; i < uCount; i++) {
    if (!strcmp(psEntries[i].m_szName, "_all")) {
      m_bAllArenas = true;
      m_bArenaListSet = true;
      return;
    }
    m_cArenaList.Add(1u, &psEntries[i]);
  }
  m_bArenaListSet = true;
}

// FUNCTION: AOA_2_8_0 0x4B0860
// ?FindArenas@CAOAWorld@@QAEPAV?$CVarArray@USArenaListEntry@@@@AAVCStr@@@Z
CVarArray<SArenaListEntry>* CAOAWorld::FindArenas(CStr& rcServer) {
  m_cFoundArenas.Empty();
  for (unsigned int i = 0u; i < m_cArenaList.m_uCount; i++) {
    if (rcServer.Compare(m_cArenaList[i].m_szServer, true))
      m_cFoundArenas.Add(m_cArenaList[i]);
  }
  return m_cFoundArenas.m_uCount ? &m_cFoundArenas : NULL;
}

// FUNCTION: AOA_2_8_0 0x4B09F0
// ?GetTableShip@CAOAWorld@@QAEPAVCGameShip@@K@Z
CGameShip* CAOAWorld::GetTableShip(DWORD i) {
  if (i < m_cTableShips.m_uCount) return m_cTableShips.m_pacList[i];
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4B0A10
// ?SetObjectToNumberTeam@CAOAWorld@@QAEXPAVCGameShip@@H@Z
void CAOAWorld::SetObjectToNumberTeam(CGameShip* pcShip, int iNumber) {
  char szTeam[NUMBER_TEAM_LEN];
  for (; iNumber < NUMBER_TEAM_LIMIT; iNumber++) {
    sprintf(szTeam, "%d", iNumber);
    if (!m_pcteamHdlr->Find(szTeam)) {
      SetObjectTeam(pcShip, szTeam, 0u);
      return;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4B0AD0
// ?FindNewTeamLeader@CAOAWorld@@QAEXPAVCTeam@@PAVCGameShip@@@Z
void CAOAWorld::FindNewTeamLeader(CTeam* pcTeam, CGameShip* pcOld) {
  if (!IsServer() || !pcTeam) return;
  if (pcOld && pcOld != pcTeam->m_pcOwner) return;
  pcTeam->m_pcOwner = NULL;
  for (DWORD i = 1u; i < GetSelfCount(); i++) {
    CPlayer* pcSelf = &m_acSelf[i];
    if (pcSelf->m_bActive && pcSelf->m_pcTeam == pcTeam && pcSelf != pcOld) {
      pcTeam->m_pcOwner = pcSelf;
      g_cLog.Printf(
          "CAOAWorld::FindNewTeamLeader new leader of team [%s] is [%s]",
          pcTeam->m_szName, pcSelf->m_szName);
      if (m_bAnnounceLeader) {
        CStr cMsg;
#if AOA_VERSION >= AOA_2_9_2
        cMsg.Format("%s %s", g_pcLocale->GetText(LTEXT_NOW_WINGLEADER_OF),
                    pcTeam->m_szName);
#else
        cMsg.Format("You are now Wingleader of %s", pcTeam->m_szName);
#endif
        g_pcComm->SystemMessage(cMsg.Str(), (BYTE)pcSelf->m_dwNetId);
#if AOA_VERSION >= AOA_2_9_2
        cMsg.Format("%s %s %s", pcSelf->m_szName,
                    g_pcLocale->GetText(LTEXT_IS_NOW_WINGLEADER_OF),
                    pcTeam->m_szName);
#else
        cMsg.Format("%s is now Wingleader of %s", pcSelf->m_szName,
                    pcTeam->m_szName);
#endif
        for (BYTE j = 1u; j < GetSelfCount(); j++) {
          if (m_acSelf[j].m_bActive && j != i)
            g_pcComm->AttentionMessage(cMsg.Str(), j);
        }
      }
      return;
    }
  }
}

// The static init (ctor inlined + atexit) and its atexit destructor.
// SYNTHETIC: AOA_2_8_0 0x4B0C90
// $E
// SYNTHETIC: AOA_2_8_0 0x4B0CB0
// $E
// GLOBAL: AOA_2_8_0 0x5E3D58
static CTeam s_cErrTeam;
// 0x5E3D90 nothing in the exe refers to it
DWORD g_dwUnused1;
#if AOA_VERSION >= AOA_2_8_2
// 0x5E45C8 of 2.8.2; 2.8.0 has it in AoAWndProc.cpp
CAOAWorld* g_pcWorld;
#endif

// FUNCTION: AOA_2_8_0 0x4B0CC0
// ?GetTeamByTeamTag@CAOAWorld@@QAEPAVCTeam@@K@Z
CTeam* CAOAWorld::GetTeamByTeamTag(DWORD dwTag) {
  if (!m_pcteamHdlr) {
    g_cLog.Printf("PANIC -- CAOAWorld::GetTeamByTeamTag m_pcteamHdlr NULL");
    return NULL;
  }
  CTeam* pTeam = m_pcteamHdlr->FindByTag(dwTag);
  if (pTeam) return pTeam;
  s_cErrTeam.m_dwTag = dwTag;
  strcpy(s_cErrTeam.m_szName, "-ERR-");
  s_cErrTeam.m_pcOwner = GetSelf();
  return &s_cErrTeam;
}

// FUNCTION: AOA_2_8_0 0x4B0D40
// ?SetupSpecMode@CAOAWorld@@QAEXPAVCPlayer@@PAVCGameShip@@_N@Z
void CAOAWorld::SetupSpecMode(CPlayer* pcSelf, CGameShip* pcTarget, bool bOn) {
  if (!pcSelf) {
    g_cLog.Printf(
        "(Error) CAOAWorld::SetupSpecMode, player entering spec mode is NULL.");
    return;
  }
  bool bOwn = !m_bServer && GetSelf() == pcSelf;
  if (bOwn) {
    if (!pcSelf->m_bChaseTarget && !pcSelf->m_bInSafeZone) {
      // it dies, to whoever hit it in the last 15 seconds
      if (pcSelf->m_dwKillerTime + KILLER_TIME < g_pcTime->m_dwNow) {
        if (pcSelf->m_psPlayer) pcSelf->m_psPlayer->m_iDeaths++;
      } else
        DoHaveDiedTrivia(pcSelf, FindSelfByNetId(pcSelf->m_dwKiller));
    }
  }

  if (!pcTarget)
    bOn = false;
  else if (bOwn) {
    if (pcSelf->m_pcTarget == pcTarget) {
      pcTarget = NULL;
      bOn = false;
    } else if (pcSelf->m_bChaseTarget) {
      SetupSpecMode(GetSelf(), NULL, false);
      bOn = true;
    }
  }

  if (pcSelf->m_bInSafeZone) {
    if (bOwn)
      m_vBeforeSpec.Set(pcSelf->m_sState.m_vPos.x, pcSelf->m_sState.m_vPos.y,
                        pcSelf->m_sState.m_vPos.z);
    else
      m_vBeforeSpec.Set(0, 0, 0);
  }
  pcSelf->SetChaseTarget(bOn);
  pcSelf->SetEnabled(!bOn);
  pcSelf->m_pcTarget = pcTarget;
  pcSelf->m_sState.SetPos(0, 0, 0);
  pcSelf->m_sState.SetVelocity(0, 0, 0);
  if (bOn) {
    g_pcSound->Stop(ceSoundBACK1);
    if (pcSelf == GetSelf())
      g_pcComm->SendSpecMode(0u, bOn, pcTarget->m_dwNetId, GetSelf());
    pcSelf->m_fCareDistance = WATCH_CARE_DISTANCE;
  } else {
    if (pcSelf == GetSelf()) g_pcComm->SendSpecMode(0u, false, 0u, GetSelf());
    pcSelf->m_sState.SetPos(m_vBeforeSpec.x, m_vBeforeSpec.y, m_vBeforeSpec.z);
    // at rest, and the attitude from the server is the present one
    pcSelf->m_sState.m_vTurnRate.x = 0;
    pcSelf->m_sState.m_vTurnRate.y = 0;
    pcSelf->m_sState.m_vTurnRate.z = 0;
    pcSelf->m_sState.m_vTurnAccel.x = 0;
    pcSelf->m_sState.m_vTurnAccel.y = 0;
    pcSelf->m_sState.m_vTurnAccel.z = 0;
    pcSelf->m_sState.m_fTargetYaw = 0;
    pcSelf->m_sState.m_fTargetPitch = 0;
    pcSelf->m_sState.m_fTargetRoll = 0;
    pcSelf->m_sState.m_aafTargetAxis[0][0] = pcSelf->m_sState.m_aafAxis[0][0];
    pcSelf->m_sState.m_aafTargetAxis[0][1] = pcSelf->m_sState.m_aafAxis[0][1];
    pcSelf->m_sState.m_aafTargetAxis[0][2] = pcSelf->m_sState.m_aafAxis[0][2];
    pcSelf->m_sState.m_aafTargetAxis[1][0] = pcSelf->m_sState.m_aafAxis[1][0];
    pcSelf->m_sState.m_aafTargetAxis[1][1] = pcSelf->m_sState.m_aafAxis[1][1];
    pcSelf->m_sState.m_aafTargetAxis[1][2] = pcSelf->m_sState.m_aafAxis[1][2];
    pcSelf->m_sState.m_aafTargetAxis[2][0] = pcSelf->m_sState.m_aafAxis[2][0];
    pcSelf->m_sState.m_aafTargetAxis[2][1] = pcSelf->m_sState.m_aafAxis[2][1];
    pcSelf->m_sState.m_aafTargetAxis[2][2] = pcSelf->m_sState.m_aafAxis[2][2];
    pcSelf->m_sState.m_vTargetRight.x = pcSelf->m_sState.m_vRight.x;
    pcSelf->m_sState.m_vTargetRight.y = pcSelf->m_sState.m_vRight.y;
    pcSelf->m_sState.m_vTargetRight.z = pcSelf->m_sState.m_vRight.z;
    pcSelf->m_sState.m_vTargetDir.x = pcSelf->m_sState.m_vDir.x;
    pcSelf->m_sState.m_vTargetDir.y = pcSelf->m_sState.m_vDir.y;
    pcSelf->m_sState.m_vTargetDir.z = pcSelf->m_sState.m_vDir.z;
  }

  for (BYTE i = 0u; i < m_pcTargets->m_ucEntries; i++) {
    CGameShip* pcEntry = m_pcTargets->GetEntry(i);
    if (pcEntry) {
      int iDisposition = pcEntry->m_iDisposition;
      if (!m_pcTargets->IsTargetable(pcEntry, iDisposition))
        m_pcTargets->StepTarget(true, iDisposition, i);
    }
  }
  NotifyViews(GAMEVIEW_SELF_SPECTATES, (int)pcSelf);
}

// FUNCTION: AOA_2_8_0 0x4B1210
// ?SetSelfPlayerInfo@CAOAWorld@@QAEXPAUSYouHaveMadeAKill@@@Z
void CAOAWorld::SetSelfPlayerInfo(SYouHaveMadeAKill* psMsg) {
  GetSelf()->SetPlayerInfo(&psMsg->m_cPlayer);
}

// FUNCTION: AOA_2_8_0 0x4B1230
// ?IncShotsFired@CAOAWorld@@QAEXXZ
void CAOAWorld::IncShotsFired() {
  CGamePlayer* pPlayer = GetSelf()->m_psPlayer;
  if (pPlayer) pPlayer->m_dwShotsFired++;
}

// FUNCTION: AOA_2_8_0 0x4B1240
// ?IncShotsHit@CAOAWorld@@QAEXXZ
void CAOAWorld::IncShotsHit() {
  CGamePlayer* pPlayer = GetSelf()->m_psPlayer;
  if (pPlayer) pPlayer->m_dwShotsHit++;
}

// FUNCTION: AOA_2_8_0 0x4B1250
// ?ShiftScore@CAOAWorld@@QAEXKJ@Z
void CAOAWorld::ShiftScore(DWORD dwId, long lShift) {
  CPlayer* pcSelf = FindSelfByNetId(dwId);
  if (!pcSelf) {
    g_cLog.Printf("Self Tag: [0x%x]", GetSelf()->m_dwNetId);
    g_cLog.Printf("WARNING ::ShiftScore Could not locate [0x%08X]", dwId);
    return;
  }
  if (!pcSelf->m_psPlayer) {
    g_cLog.Printf("WARNING ::ShiftScore null player info");
    return;
  }
  long lOld = pcSelf->m_psPlayer->m_lScore;
  pcSelf->m_psPlayer->m_lScore = lShift + lOld;
  g_cLog.Printf("%s's score shift old[%d] new[%d]", pcSelf->m_szName, lOld,
                pcSelf->m_psPlayer->m_lScore);
}

// FUNCTION: AOA_2_8_0 0x4B1330
// ?ProcessTurretGroupStatus@CAOAWorld@@QAEXPAUSPacketTurretGroupStatus@@@Z
void CAOAWorld::ProcessTurretGroupStatus(SPacketTurretGroupStatus* psMsg) {
  for (int i = 0; i < GROUP_TURRETS; i++) {
    DWORD dwId = psMsg->m_adwObjects[i];
    if (!dwId) return;
    CGameShip* pcShip = FindShipByNetId(dwId);
    if (!pcShip) {
      g_cLog.Printf(
          "CAOAWorld::ProcessTurretGroupStatus could not locate object "
          "[0x%08X]",
          dwId);
      continue;
    }
    pcShip->m_iDormant = psMsg->m_dwAwake ? SHIP_AWAKE : SHIP_ASLEEP;
    if (psMsg->m_dwAwake) {
      CTeam* pcTeam = m_pcteamHdlr->Find(psMsg->m_szTeam);
      if (!pcTeam)
        SetObjectTeam(pcShip, psMsg->m_szTeam, 0u);
      else
        SetObjectTeam(pcShip, pcTeam);
    }
  }
}

// GUESS: not in the exe, the linker dropped it. Known from: ~CSquadInfo
// (0x4B1550) stands in front of UpdateSquadRoster, though VC6 writes it behind
// the first function that destroys a squad, so one stood above. Made up: the
// rest.
void ClearSquad(CAOAWorld* pcWorld, DWORD dwSquad) {
  CSquadInfo sSquad;
  sSquad.SetId(dwSquad);
  pcWorld->GetSquadMgr()->UpdateSquad(&sSquad);
}

// FUNCTION: AOA_2_8_0 0x4B16E0
// ?UpdateSquadRoster@CAOAWorld@@QAEXPAUSSquadInfo@@PAUSSquadInfoMember@@I@Z
void CAOAWorld::UpdateSquadRoster(SSquadInfo* psInfo,
                                  SSquadInfoMember* psMembers,
                                  unsigned int uCount) {
  if (!psInfo || !psMembers) return;
  CSquadInfo sSquad;
  sSquad.SetId(psInfo->m_dwId);
  sSquad.AddMember(psInfo->m_dwLeader);
  sSquad.SetLeader(psInfo->m_dwLeader);
  sSquad.SetName(psInfo->m_acName);
  for (unsigned int i = 0u; i < uCount; i++)
    if (psMembers[i].m_dwId != psInfo->m_dwLeader)
      sSquad.AddMember(psMembers[i].m_dwId);
  GetSquadMgr()->UpdateSquad(&sSquad);
}

// FUNCTION: AOA_2_8_0 0x4B19A0
// ?SetNewSquadLeader@CAOAWorld@@QAEXPAUSNewSquadLeader@@@Z
void CAOAWorld::SetNewSquadLeader(SNewSquadLeader* psNewSquadLeader) {
  if (!psNewSquadLeader) {
    g_cLog.Printf("CAOAWorld::SetNewSquadLeader null psNewSquadLeader");
    return;
  }
  for (BYTE i = 0u; i < m_ucMaxPlayers; i++) {
    CPlayer* pcSelf = &m_acSelf[i];
    if (pcSelf->m_bActive) {
      CGamePlayer* pPlayer = pcSelf->m_psPlayer;
      if (pPlayer && pPlayer->m_dwSquad == psNewSquadLeader->m_dwSquad) {
        if (pPlayer->m_dwId == psNewSquadLeader->m_dwOldLeader)
          pPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
        else if (pPlayer->m_dwId == psNewSquadLeader->m_dwNewLeader)
          pPlayer->m_dwFlags |= PLAYER_SQUAD_LEADER;
      }
    }
  }
  m_pcSquadMgr->SetLeader(psNewSquadLeader->m_dwSquad,
                          psNewSquadLeader->m_dwNewLeader);
  m_pcSquadMgr->NotifyLeaderChanged();
}

// FUNCTION: AOA_2_8_0 0x4B1A60
// ?SetSquadLeader@CAOAWorld@@QAEXKK@Z
void CAOAWorld::SetSquadLeader(DWORD dwSquad, DWORD dwLeader) {
  for (char i = 0; i < m_ucMaxPlayers; i++) {
    if (m_acSelf[i].m_bActive) {
      CGamePlayer* pPlayer = m_acSelf[i].m_psPlayer;
      if (pPlayer && pPlayer->m_dwSquad == dwSquad) {
        if (pPlayer->m_dwId == dwLeader)
          pPlayer->m_dwFlags |= PLAYER_SQUAD_LEADER;
        else
          pPlayer->m_dwFlags &= ~PLAYER_SQUAD_LEADER;
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4B1AD0
// ?SetHeldInZone@CAOAWorld@@QAEXPAUSHeldInZone@@@Z
void CAOAWorld::SetHeldInZone(SHeldInZone* psHeld) {
  DWORD dwId = psHeld->m_dwObjectId;
  CGameShip* pcObj = FindShipByNetId(dwId);
  if (pcObj) pcObj->m_bHeldInZone = psHeld->m_bHeld != 0u;
}

// FUNCTION: AOA_2_8_0 0x4B1C00
// ?GetSquadMgr@CAOAWorld@@QAEPAVCSquadMgr@@XZ
CSquadMgr* CAOAWorld::GetSquadMgr() {
  if (m_pcSquadMgr == NULL) {
    m_pcSquadMgr = new CSquadMgr;
#line LINE_IN(7690, 7700, 8214)
    AOA_ASSERT(m_pcSquadMgr);
    m_pcSquadMgr->SetLinker(this, 0u);
  }
  return m_pcSquadMgr;
}

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x4B1CB0
// ?StartMission@CAOAWorld@@QAEXPADI@Z
void CAOAWorld::StartMission(char* szBuffer, unsigned int uSize) {
  CMission* pcMission = new CMission(0);
  CDataStream cStream(0u);
  cStream.SetBuffer(szBuffer, uSize);
  pcMission->Read(cStream);
  cStream.Free();
  LoadMission(pcMission);
}

// FUNCTION: AOA_2_8_0 0x4B1E80
// ?LoadMission@CAOAWorld@@QAEXPBDK@Z
void CAOAWorld::LoadMission(const char* pcName, DWORD dwUnused) {
  m_bMissionRunning = false;
  if (!m_bServer && !IsOffline()) {
    g_cLog.Printf("CLIENT- Loading mission [%s]", pcName);
    g_pcComm->SendRequestTCPData(pcName, 0, JOB_MISSION, 0);
    return;
  }
  g_cLog.Printf("SERVER- Loading mission [%s]", pcName);
  CMission* pcMission = new CMission(0);
  if (!m_pcMissions->GetScenario(pcName, pcMission)) {
    g_cLog.Printf("CAOAWorld::LoadMission [%s] not found", pcName);
    delete pcMission;
    return;
  }
  LoadMission(pcMission);
}

// FUNCTION: AOA_2_8_0 0x4B1FA0
// ?LoadMission@CAOAWorld@@QAEXPAVCMission@@@Z
void CAOAWorld::LoadMission(CMission* pcMission) {
  if (!pcMission) return;
  m_pcMission = pcMission;
  m_pcMissions->SetScenario(pcMission->m_cName.Str(), pcMission);
  for (unsigned int i = 0u; i < pcMission->m_cGroups.m_uCount; i++) {
    SMissionGroup* psGroup = &pcMission->m_cGroups.m_pacList[i];
    switch (pcMission->m_cGroups[i].m_iType) {
      case MISSIONGROUP_PLAYERS:
        if (!m_bServer && !GetSelf()->m_psMissionGroup) {
          CVarArray<SMissionMember>& rcMembers = psGroup->m_cMembers;
          for (unsigned int j = 0u; j < rcMembers.m_uCount; j++) {
            if (strcmp(rcMembers.m_pacList[j].m_cName.Str(),
                       GetSelf()->GetPlayer()->m_szName) == 0)
              LoadMissionGroupPlayerMembers(GetSelf(), m_pcMission, psGroup);
          }
        }
        break;
      case MISSIONGROUP_SQUAD:
        LoadMissionGroupSquadMembers(psGroup, pcMission->m_dwMissionId);
        break;
      case MISSIONGROUP_BOTS:
        LoadMissionGroupObjectMembers(psGroup, pcMission->m_dwMissionId);
        break;
      default:
        g_cLog.Printf("CAOAWorld::LoadMission unhandled default [%d]",
                      psGroup->m_iType);
        break;
    }
  }
  m_cMissions.Add(pcMission);
}
#endif

// FUNCTION: AOA_2_8_0 0x4B21A0
// ?SetPlayerName@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::SetPlayerName(const char* pcName) {
  strcpy(m_szPlayerName, pcName);
}

// FUNCTION: AOA_2_8_0 0x4B21D0
// ?SetSquadName@CAOAWorld@@QAEXPBD@Z
void CAOAWorld::SetSquadName(const char* pcName) {
  strcpy(m_szSquadName, pcName);
}

// FUNCTION: AOA_2_8_0 0x4B2200
// ?DeflectSelf@CAOAWorld@@QAEXKPAU_D3DVECTOR@@@Z
void CAOAWorld::DeflectSelf(DWORD dwId, D3DVECTOR* pvVelocity) {
  if (m_pcCollisions)
    m_pcCollisions->DeflectShip(FindShipByNetId(dwId), GetSelf(),
                                (CVector*)pvVelocity);
}

// FUNCTION: AOA_2_8_0 0x4B2340
// ?RechargeShip@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::RechargeShip(CGameShip* pcShip) {
  CSceneObj* pcSystems = pcShip->m_pcSceneObj;
  if (!pcSystems) return;
  for (CPtrDNode<CShipSystem>* pcNode = pcSystems->m_cSystems.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CShipSystem* pcSystem = pcNode->m_pcItem;
    if (pcSystem->IsGunSystem()) {
      pcSystem->m_fBaseCharge = pcSystem->GetMinChargeRequired();
      ((CGunSystemData*)pcSystem)->m_iShotsLeft = -1;
    }
    pcSystem->SetEnabled(true);
    pcSystem->m_fLevel = pcSystem->GetMax();
  }
  CMountSystemData* pcMount =
      (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
  if (pcMount) {
#if AOA_VERSION >= AOA_2_8_2
    pcMount->SetArmed(true);
#else
    pcMount->m_bArmed = true;
#endif
    CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE);
    if (pcSlot) {
      pcSlot->m_iSelected = 1;
      pcSlot->m_bChanged = true;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4B23D0
// ?UpdateTimers@CAOAWorld@@QAEXXZ
void CAOAWorld::UpdateTimers() {
  m_pcScripts->Update(SCRIPT_TIME);
  if (g_pcTime->m_dwNow > m_dwNextSecond) {
    m_dwNextSecond += MS_PER_SECOND;
    if (m_bMissionRunning) m_dwMissionSeconds++;
    SAIEvent sTick;
    sTick.m_dwType = EVENT_TIME;
    sTick.m_dwTime = g_pcTime->m_dwNow;
    m_pcScripts->ProcessEvent(&sTick);
  }
#if AOA_VERSION < AOA_2_9_2
  if (g_pcTime->m_dwNow > m_dwNextUpdate) {
    m_dwNextUpdate = g_pcTime->m_dwNow + MISSION_CHECK_TIME;
    UpdateMissions();
  }
#else
  g_pcMissionHdlr->Update();
#endif
}

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x4B2460
// ?UpdateMissions@CAOAWorld@@QAEXXZ
void CAOAWorld::UpdateMissions() {
  for (unsigned int i = 0u; i < m_cMissions.m_uCount; i++) {
    CMission* pcMission = m_cMissions.m_pacList[i];
    int j;
    for (j = 0; j < (int)pcMission->m_cGroups.GetCount(); j++) {
      UpdateMissionGroup(pcMission, &pcMission->m_cGroups.m_pacList[j]);
    }
    for (j = 0; j < (int)pcMission->m_cShips.GetCount(); j++) {
      UpdateMissionShip(pcMission, pcMission->m_cShips.m_pacList[j]);
    }
  }
}
#endif

// SYNTHETIC: AOA_2_8_0 0x4A47F0
// ??_GCAOAWorld@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4B5270
// ?GetKind@CScriptedAI@@UAEHXZ
// FUNCTION: AOA_2_8_0 0x4B5260
// ?SetTarget@CObjectAI@@UAEXPAVCGameShip@@@Z
// SYNTHETIC: AOA_2_8_0 0x4B5280
// ??_GCScriptedAI@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4B52A0
// ??1CScriptedAI@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4B5440
// ??_G?$CLinkIDNode@II@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59DD94
// class CLinkIDNode<unsigned int, unsigned int>
// SYNTHETIC: AOA_2_8_0 0x4B51F0
// ??_G?$CClassLinker@VCSquadInfo@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59DD78
// class CClassLinker<CSquadInfo>

// What the text window's last page says until missions bring their own.
#define MISSION_TEXT                                                           \
  "Outline\n"                                                                  \
  "While scouring Hyrunian positions in the Great October Offensive of "       \
  "2496AD, a Zethi Strike Carrier "                                            \
  "has been pulled off of the front line to perform security sweeps in "       \
  "systems abandoned by the "                                                  \
  "retreating Hyrunians. Upon reaching a cluster of asteroids in system "      \
  "M3625, the CVS Quinzaratt "                                                 \
  "detected unusual emissions from what appeared to be an abandoned mining "   \
  "outpost. Fearful of a trap, "                                               \
  "the Zethi commander has dispatched a full squadron to scout and secure "    \
  "the facility ahead of the "                                                 \
  "Quinzaratt. Unknown to the Zethi, this facility is one of several "         \
  "Federation listening posts "                                                \
  "scattered throughout the sector and it is currently occupied by a "         \
  "squadron of Hyrunian attack "                                               \
  "fighters that have been cut off from the main Federation Fleet. Cornered, " \
  "short on supplies and "                                                     \
  "desperate, the Hyrunians have elected to make a last stand.\n"              \
  "Zethi\n"                                                                    \
  "Units: 1 ZCVS Quinzaratt; 15 Kafic and 5 Janha Vari fighters.\n"            \
  "Goal: Penetrate the facility and neutralize any defenses. Destroy any "     \
  "opposition encountered and "                                                \
  "protect the ZCVS.\n"                                                        \
  "Tactics: Anticipating trouble, the Commander has reinforced the squadron "  \
  "with a squad of Janha Vari "                                                \
  "superiority fighters. Go for the Mkulats and keep them from attacking the " \
  "ZCVS Quinzaratt.\n"                                                         \
  "Hyrunian\n"                                                                 \
  "Units: 1 Listening Post concealed in asteroid base. 20 Mkulat fighters.\n"  \
  "Goal Destroy as many of the enemy fighters as possible and inflict damage " \
  "on the enemy carrier.\n"                                                    \
  "Tactics: Make no doubt, this is a suicide run. Some of the fighters need "  \
  "to keep the Zethi fighters "                                                \
  "busy while enough of the force slips through to hit the Zethi carrier "     \
  "before it can close on the "                                                \
  "base. Concentrate on your attack run, but make sure you are lined up. You " \
  "are cut off and out of "                                                    \
  "supply, so you cannot reload and attack again - one shot is all you get.\n" \
  "Victory ConditionsTotal Zethi Victory/ Total Hyrunian Defeat\t Quinzaratt " \
  "20%% - DamagedModerate "                                                    \
  "Zethi Victory/ Moderate Hyrunian Defeat  Quinzaratt 30% DamagedMinor "      \
  "Zethi Victory/ Minor Hyrunian "                                             \
  "Defeat  Quinzaratt 40%% DamagedMinor Zethi Defeat/ Minor Hyrunian "         \
  "Victory\t Quinzaratt 60%% "                                                 \
  "DamagedModerate Zethi Defeat / Moderate Hyrunian Victory  Quinzaratt 70%% " \
  "DamagedTotal Zethi Defeat "                                                 \
  "/ Total Hyrunian Victory  Quinzaratt 80%% + Damaged"

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x4B24F0
// ?LoadMissionGroupPlayerMembers@CAOAWorld@@QAEXPAVCPlayer@@PAVCMission@@PAUSMissionGroup@@@Z
void CAOAWorld::LoadMissionGroupPlayerMembers(CPlayer* pcSelf,
                                              CMission* pcMission,
                                              SMissionGroup* psGroup) {
  if (!pcSelf || !pcMission || !psGroup) {
    g_cLog.Printf("WARNING CAOAWorld::PlayerToMissionGroup null arg");
    return;
  }
  SShipMission sData;
  sData.m_pcMission = m_pcMission;
  sData.m_psGroup = psGroup;
  pcSelf->SetMission(&sData);
  CTeam* pcTeam = m_pcteamHdlr->Find(psGroup->m_cTeam.GetBuffer());
  if (pcTeam) {
    SPacketObjectToTeam sRequest;
    sRequest.SetObject(pcSelf->m_dwNetId);
    sRequest.m_dwTeamTag = pcTeam->m_dwTag;
    strcpy(sRequest.m_szTeam, pcTeam->m_szName);
    sRequest.m_bEnabled = true;
    ObjectToTeam(&sRequest);
  }
  if (psGroup->m_cWaypoints.GetCount() == 0u)
    g_cLog.Printf(
        "WARNING CAOAWorld::LoadMissionGroupPlayerMembers no waypoints [%s]",
        psGroup->m_cName.Str());
  else
    pcSelf->m_sState.SetPos(
        (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwX,
        (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwY,
        (float)(int)psGroup->m_cWaypoints.GetList()[0].m_dwZ);
  m_pcMission->AddShip(pcSelf, psGroup->m_cName.Str());
  int iMission = pcMission->m_dwMissionId;
  SetShipGroup(psGroup, iMission, pcSelf);
  if (pcSelf == GetSelf()) {
    CGameInfoDisp* pcWin = g_pcScene->m_pcGameInfo;
    char* pcText = new char[BRIEFING_LEN];
    strcpy(pcText, "-- PRESS F1 TO TOGGLE THIS SCREEN --\n\n");
    strcat(pcText, MISSION_TEXT);
    pcWin->SetPageText(pcText, CGameInfoDisp::cePageBriefing);
    pcWin->ToggleVisible();
    pcWin->ShowPage(CGameInfoDisp::cePageBriefing);
    delete[] pcText;
  }
}

// Looks up the entries that psEntry watches, once, and sums their ships'
// damage.
// FUNCTION: AOA_2_8_0 0x4B2740
// ?UpdateMissionGroup@CAOAWorld@@QAEXPAVCMission@@PAUSMissionGroup@@@Z
void CAOAWorld::UpdateMissionGroup(CMission* pcMission,
                                   SMissionGroup* psEntry) {
  if (!pcMission || !psEntry) return;
  for (unsigned int i = 0u; i < psEntry->m_cGoals.m_uCount; i++) {
    SMissionGoal* psItem = &psEntry->m_cGoals.m_pacList[i];
    if (!psItem->m_bLookedUp) {
      psItem->m_bLookedUp = true;
      for (unsigned int j = 0u; j < pcMission->m_cGroups.m_uCount; j++) {
        if (!strcmp(pcMission->m_cGroups.m_pacList[j].m_cName.Str(),
                    psItem->m_cName.Str())) {
          psItem->m_psTarget = &pcMission->m_cGroups.m_pacList[j];
          psItem->m_fDamage = 0.0f;
          for (unsigned int k = 0u; k < psItem->m_psTarget->m_cShips.m_uCount;
               k++)
            psItem->m_fDamage +=
                psItem->m_psTarget->m_cShips.m_pacList[k]->GetDamageLevel();
          break;
        }
      }
    }
    if (psItem->m_psTarget &&
        (psItem->m_dwGoalLimitA || psItem->m_dwGoalLimitB)) {
      float fDamage = 0.0f;
      float fShips = 0.0f;
      // the original counts with the outer loop's variable here
      for (i = 0u; i < psItem->m_psTarget->m_cShips.m_uCount; i++) {
        fDamage += psItem->m_psTarget->m_cShips.m_pacList[i]->GetDamageLevel();
        fShips += 1.0f;
      }
    }
  }
}
#endif

// Where the ships of a formation fly, off their leader.
// GLOBAL: AOA_2_8_0 0x59D3F8
static const double s_adFormations[FORMATION_COUNT][FORMATION_SLOTS][AXES] = {
    {
        {0.0, 0.0, 0.0},
    },
    {
        {0.0, 0.0, 0.0},
        {-0.33, 0.0, 0.0},
        {0.33, 0.0, 0.0},
        {0.0, -0.33, 0.0},
        {0.0, 0.33, 0.0},
        {-0.66, 0.0, 0.0},
        {0.66, 0.0, 0.0},
        {0.0, -0.66, 0.0},
        {0.0, 0.66, 0.0},
        {-1.0, 0.0, 0.0},
        {1.0, 0.0, 0.0},
        {0.0, -1.0, 0.0},
        {0.0, 1.0, 0.0},
    },
    {
        {0.0, 0.0, 0.0},
        {0.0, 0.0, -0.1},
        {0.0, 0.0, -0.2},
        {0.0, 0.0, -0.3},
        {0.0, 0.0, -0.4},
        {0.0, 0.0, -0.5},
        {0.0, 0.0, -0.6},
        {0.0, 0.0, -0.7},
        {0.0, 0.0, -0.8},
        {0.0, 0.0, -0.9},
        {0.0, 0.0, -1.0},
    },
};

#if AOA_VERSION < AOA_2_9_2
// Leads a mission's ship: beside its group's leader if it flies in formation,
// else from waypoint to waypoint.
// FUNCTION: AOA_2_8_0 0x4B28F0
// ?UpdateMissionShip@CAOAWorld@@QAEXPAVCMission@@PAVCGameShip@@@Z
void CAOAWorld::UpdateMissionShip(CMission* pcMission, CGameShip* pcShip) {
  if (!pcMission || !pcShip) return;
  SShipMission* psData = pcShip->m_psMission;
  if (!psData || !psData->m_psGroup || pcShip == GetSelf()) return;
  CAutoPilot* pcPilot = pcShip->GetAutoPilot();
  if (strncmp(pcShip->m_szName, "Zkol", sizeof("Zkol") - 1u) == 0 &&
      m_pcScripts->FindParams(pcShip)) {
    g_cLog.Printf("engaged!");
    return;
  }
  // a ship in a formation keeps its place beside the group's leader
  int iFormation = pcShip->m_iFormation;
  int iSlot = pcShip->m_iFormationSlot;
  float fSpacing = pcShip->m_fSpacing;
  if (iFormation != FORMATION_NONE && psData->m_psGroup->m_pcLeader &&
      psData->m_psGroup->m_pcLeader != pcShip) {
    pcPilot->SetTarget(psData->m_psGroup->m_pcLeader);
    pcPilot->SetOffset((float)s_adFormations[iFormation][iSlot][0] * fSpacing,
                       (float)s_adFormations[iFormation][iSlot][1] * fSpacing,
                       (float)s_adFormations[iFormation][iSlot][2] * fSpacing);
    return;
  }
  // at the start fly to the second waypoint; the group begins at the first
  if (psData->m_iWaypoint == -1) {
    if (psData->m_psGroup->m_cWaypoints.GetCount() < 2u) {
      g_cLog.Printf("Too few waypoints for [%s] processing group [%s]",
                    pcShip->m_szName, psData->m_psGroup->m_cName.Str());
      return;
    }
    int iSpeed = psData->m_psGroup->m_cWaypoints[1u].m_dwSpeed;
    if (iSpeed == 0) iSpeed = WAYPOINT_FULL_SPEED;
    pcPilot->SetSpeed((float)iSpeed);
    pcPilot->SetPos((float)(int)psData->m_psGroup->m_cWaypoints[1u].m_dwX,
                    (float)(int)psData->m_psGroup->m_cWaypoints[1u].m_dwY,
                    (float)(int)psData->m_psGroup->m_cWaypoints[1u].m_dwZ);
    pcPilot->Update(pcShip);
    psData->m_psGroup->m_cWaypoints[0u].m_fSwitchDist =
        pcPilot->GetDist() * 0.5f;
    psData->m_psGroup->m_cWaypoints[0u].m_fLastDist = pcPilot->GetDist();
    psData->m_iWaypoint = 1;
  }
  // Go on to the next one when the ship is nearer than half the way and gets
  // farther away again
  if (psData->m_iWaypoint < (int)psData->m_psGroup->m_cWaypoints.GetCount() &&
      pcPilot->GetDist() <
          psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1]
              .m_fSwitchDist &&
      pcPilot->GetDist() >
          psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1]
              .m_fLastDist) {
    psData->m_iWaypoint++;
    if (psData->m_iWaypoint >= (int)psData->m_psGroup->m_cWaypoints.GetCount())
      return;
    int iSpeed = psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwSpeed;
    if (iSpeed == 0) iSpeed = WAYPOINT_FULL_SPEED;
    pcPilot->SetSpeed((float)iSpeed);
    pcPilot->SetPos(
        (float)(int)psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwX,
        (float)(int)psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwY,
        (float)(int)psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwZ);
    int iRange = psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint].m_dwStop
                     ? 0
                     : PASS_WAYPOINT_RANGE;
    pcPilot->SetRange((float)iRange);
    pcPilot->Update(pcShip);
    psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1].m_fSwitchDist =
        pcPilot->GetDist() * 0.5f;
    psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1].m_fLastDist =
        pcPilot->GetDist();
  } else if (psData->m_iWaypoint <
             (int)psData->m_psGroup->m_cWaypoints.GetCount())
    psData->m_psGroup->m_cWaypoints[psData->m_iWaypoint - 1].m_fLastDist =
        pcPilot->GetDist();
}
#endif

// Which of the own ship's gun groups are firing, one bit per group.
extern DWORD g_dwGunsFiring;  // 0x5E4284 (GunSystemData.cpp)

// Stores the own ship's control bits; when the fire bit is off the peer's
// firing state is reset and the server told.
static inline void SetSelfControls(CPlayer* pcSelf, DWORD dwBits) {
  pcSelf->m_sState.m_dwControls |= dwBits;
  if (!(pcSelf->m_sState.m_dwControls & CONTROL_FIRE) && pcSelf->IsOnline()) {
    pcSelf->m_pcNet->m_psSent->m_adwNext[UPDATE_ANY] = 0u;
    pcSelf->m_pcNet->m_psSent->m_adwNext[UPDATE_CONTROLS] = 0u;
    g_pcComm->SetNextEvent(EVENT_UPDATE_POSITIONS);
  }
}

#if AOA_VERSION < AOA_2_9_2
// GUESS: not in the exe, the linker dropped it. Known from: the ship types
// "Mkulat" and "Kafic" stand here in .data. Made up: the rest.
void AddGuards(CAOAWorld* pcWorld, const CVector& rvPos) {
  pcWorld->AddAI("Mkulat", rvPos.x, rvPos.y, rvPos.z, NULL);
  pcWorld->AddAI("Kafic", rvPos.x, rvPos.y, rvPos.z, NULL);
}
#endif

// FUNCTION: AOA_2_8_0 0x4B2C10
// ?SetSelfGunState@CAOAWorld@@QAEXH_N@Z
void CAOAWorld::SetSelfGunState(int iGroup, bool bOn) {
  CPlayer* pcSelf = GetSelf();
  CSceneObj* pcSystems = pcSelf->m_pcSceneObj;
  if (iGroup < 0) {
    g_dwGunsFiring = 0u;
    iGroup = pcSystems->GetGunGroup();
  }
  if (pcSelf->m_bInSafeZone)
    ShowSceneMessage(LOCAL_TEXT(LTEXT_NO_DAMAGE_FROM_SAFE_ZONE,
                                "SHOTS FROM SAFEZONE DO NO DAMAGE"));
  CGunSystemData::SetBit(g_dwGunsFiring, iGroup, bOn);
  pcSystems->SetGunState(iGroup, bOn);
  if (g_dwGunsFiring) {
    if (pcSelf->m_bInSafeZone)
      pcSelf->m_sState.m_dwControls |= CONTROL_FIRE_BLANK;
    else
      SetSelfControls(pcSelf, CONTROL_FIRE);
  } else
    pcSelf->m_sState.m_dwControls &= ~(CONTROL_FIRE | CONTROL_FIRE_BLANK);
  if (bOn) g_pcComm->SetNextEvent(EVENT_PROPAGATE_DELAYED_FIRE);
}

#if AOA_VERSION >= AOA_2_9_2
// Whether pcShip can be seen from the own ship's arena.
// FUNCTION: AOA_2_9_2 0x4B07C0
// ?IsVisible@CAOAWorld@@QAE_NPAVCGameShip@@@Z
bool CAOAWorld::IsVisible(CGameShip* pcShip) {
  if (pcShip && pcShip->m_bActive && pcShip->m_bEnabled &&
      !pcShip->m_bChaseTarget && !pcShip->m_bHidden &&
      pcShip->m_dwArena == GetSelf()->m_dwArena)
    return true;
  return false;
}

// Whether the own ship can take pcShip as its target.
// FUNCTION: AOA_2_9_2 0x4B0810
// ?IsTarget@CAOAWorld@@QAE_NPAVCGameShip@@@Z
bool CAOAWorld::IsTarget(CGameShip* pcShip) {
  if (!IsVisible(pcShip) || g_pcViewShip == pcShip) return false;
  if (pcShip->m_bTerrain) {
    switch (pcShip->m_iTerrainType) {
      case TERRAIN_SOLID:
      case TERRAIN_TURRET:
      case TERRAIN_SAFE_ZONE:
      case TERRAIN_HEAT_ZONE:
      case TERRAIN_RADIATION_ZONE:
      case TERRAIN_POWERUP_ZONE:
        return false;
    }
  }
  return true;
}
#endif

// FUNCTION: AOA_2_8_0 0x4B2D30
// ?FindSelfByName@CAOAWorld@@QAEPAVCPlayer@@VCStr@@_N@Z
CPlayer* CAOAWorld::FindSelfByName(CStr cName, bool bWild) {
  if (bWild) cName += "*";
  for (BYTE i = 0u; i < m_ucMaxPlayers; i++) {
    if (bWild && cName.CompareWild(m_acSelf[i].m_szName, false))
      return &m_acSelf[i];
    if (cName.Compare(m_acSelf[i].m_szName, false)) return &m_acSelf[i];
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4B2F00
// ?FindSelfById@CAOAWorld@@QAEPAVCPlayer@@K@Z
CPlayer* CAOAWorld::FindSelfById(DWORD dwId) {
  if (dwId) {
    for (BYTE i = 0u; i < m_ucMaxPlayers; i++) {
      CGamePlayer* pPlayer = m_acSelf[i].m_psPlayer;
      if (pPlayer && pPlayer->m_dwId == dwId) return &m_acSelf[i];
    }
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4B2F80
// ?FindObjectByName@CAOAWorld@@QAEPAVCGameShip@@PBD@Z
CGameShip* CAOAWorld::FindObjectByName(const char* szName) {
  if (!szName) {
    g_cLog.Printf("WARNING ::FindObjectByName NULL szName");
    return NULL;
  }
  for (unsigned int i = 0u; i < m_usMaxObjects; i++) {
    if (strcmp(m_acShips[i].m_szName, szName) == 0) return &m_acShips[i];
  }
  return NULL;
}

// FUNCTION: AOA_2_8_0 0x4B3030
// ?UpdateActiveTerrain@CAOAWorld@@QAEXKPAUSView@CDx7Api@@@Z
void CAOAWorld::UpdateActiveTerrain(DWORD dwFrameTime, CDx7Api::SView* pView) {
  CPlayer* pcSelf = GetSelf();
#if AOA_VERSION >= AOA_2_9_2
  // only the players of the own arena are seen
  for (int j = 0; j < GetSelfCount() + 1; j++) {
    CPlayer* pcPlayer = &m_acSelf[j];
    if (pcPlayer->m_bActive) {
      if (pcPlayer->m_dwArena == pcSelf->m_dwArena &&
          !pcPlayer->m_bChaseTarget) {
        pcPlayer->SetEnabled(true);
        pcPlayer->m_bOtherArena = false;
      } else {
        pcPlayer->SetEnabled(false);
        pcPlayer->m_bOtherArena = true;
      }
    } else
      pcPlayer->SetEnabled(false);
  }
#endif
  for (unsigned int i = 0u; i < m_cTableShips.m_uCount; i++) {
    if (!pView || pView->m_fViewDist == 0.0f)
      m_cTableShips.m_pacList[i]->SyncModel(g_pcTime->m_dwNow);
    else {
      m_cTableShips.m_pacList[i]->Update(dwFrameTime);
      m_cTableShips.m_pacList[i]->Project(pcSelf, pView, false);
    }
  }
  if (m_pcTerrainObjects) {
    for (CGameShip* pcShip = m_pcTerrainObjects->m_pcFirst; pcShip;
         pcShip = pcShip->m_pcNext) {
      switch (pcShip->m_iTerrainType) {
        case TERRAIN_SOLID:
        case TERRAIN_TURRET:
        case TERRAIN_PASSABLE:
        case TERRAIN_POWERUP_ZONE:
        case TERRAIN_WARPGATE:
        case TERRAIN_FLAG:
#if AOA_VERSION >= AOA_2_9_2
        case TERRAIN_FLY_THROUGH:
#endif
          if (!pView || pView->m_fViewDist == 0.0f)
            pcShip->SyncModel(g_pcTime->m_dwNow);
          else {
            pcShip->Update(dwFrameTime);
            pcShip->Project(pcSelf, pView, false);
          }
          break;
        case TERRAIN_SAFE_ZONE:
        case TERRAIN_HEAT_ZONE:
        case TERRAIN_RADIATION_ZONE:
        case TERRAIN_DOCK:
        case TERRAIN_CUBE:
#if AOA_VERSION < AOA_2_9_2
        case TERRAIN_TARGET:
#endif
          break;
        default:
          g_cLog.Printf("WARNING ::UpdateActiveTerrain Impossible default [%d]",
                        pcShip->m_iTerrainType);
          break;
      }
    }
  }
}

#if AOA_VERSION >= AOA_2_9_2
// The own ship fires a torpedo at its target.
// FUNCTION: AOA_2_9_2 0x4B0D30
// ?LaunchTorpedo@CAOAWorld@@QAEXH@Z
void CAOAWorld::LaunchTorpedo(int iMount) {
  if (!GetSelf()->m_pcGfxObj) return;
  if (GetSelf()->m_bInSafeZone) {
    ShowSceneMessage(g_pcLocale->GetText(LTEXT_NO_LAUNCH_IN_SAFE_ZONE));
    return;
  }
  if (GetSelf()->m_bChaseTarget) return;
  CGameShip* pcTgt = m_pcTargets->GetFocusShip();
  if (!pcTgt) {
    g_cLog.Printf("CAOAWorld::LaunchTorpedo NULL target");
    return;
  }
  if (!pcTgt->m_pcGfxObj) {
    g_cLog.Printf("WARNING CAOAWorld::LaunchTorpedo NULL pcTgt->GetGfxObj()");
    return;
  }
  if (!pcTgt->m_pcGfxObj->m_bInView) {
    ShowSceneMessage(g_pcLocale->GetText(LTEXT_LAUNCH_NOT_VISIBLE));
    return;
  }
  g_pcComm->SendFireTorpedo(0u, GetSelf(), pcTgt, iMount);
}
#endif

// FUNCTION: AOA_2_8_0 0x4B3160
// ?LaunchActiveMissiles@CAOAWorld@@QAEIPAVCGameShip@@@Z
// Fires a missile from each mount that is ready at the ship's target. Returns
// how many were fired.
unsigned int CAOAWorld::LaunchActiveMissiles(CGameShip* pcShip) {
  unsigned int uTotal = 0u;
  if (!pcShip || !pcShip->GetGfxObj()) return 0u;
  // what forbids it: a safe zone, no target, a friend, a target out of view
  if (pcShip->m_bInSafeZone) {
    ShowSceneMessage(LOCAL_TEXT(LTEXT_NO_LAUNCH_IN_SAFE_ZONE,
                                "Cannot launch from safezone"));
    return 0u;
  }
  if (pcShip->m_bChaseTarget) return 0u;
  // the target: the player's comes from the target window, with the system
  // chosen there
  CAOATarget* pcTargets;
  pcTargets = m_pcTargets;
  bool bSelf = pcShip == GetSelf();
  CGameShip* pcTgt;
  if (bSelf)
    pcTgt = pcTargets->GetFocusShip();
  else
    pcTgt = pcShip->m_pcTargetShip;
  if (!pcTgt) {
    g_cLog.Printf("CAOAWorld::LaunchActiveMissiles NULL target");
    return 0u;
  }
  if (!pcTgt->GetGfxObj()) {
    g_cLog.Printf(
        "WARNING CAOAWorld::LaunchActiveMissiles NULL pcTgt->GetGfxObj()");
    return 0u;
  }
  CShipSystem* pcTgtSystem = NULL;
  if (bSelf) {
    if (pcTgt->m_iDisposition == DISP_FRIENDLY ||
        pcTgt->m_iDisposition == DISP_ALLIED) {
      ShowSceneMessage(LOCAL_TEXT(LTEXT_NO_LAUNCH_AT_FRIEND,
                                  "Cannot launch at Friendly/Allied"));
      return 0u;
    }
    pcTgtSystem = pcTargets->GetWindow(pcTargets->GetCurWindow())->GetSystem();
  }
  if (pcShip == GetSelf() && !pcTgt->GetGfxObj()->m_bInView) {
    // (2.9.2 shows the text of a rack that is not ready, a slip)
    ShowSceneMessage(
        LOCAL_TEXT(LTEXT_RACK_NOT_RECYCLED, "Target not visibile"));
    return 0u;
  }
  // there has to be a missile that is ready
  CSceneObj* pcSystems = pcShip->m_pcSceneObj;
  pcSystems->GetFirstMount(OBJCLASS_MISSILE);
  if (!pcSystems->HasMissiles()) {
    g_cLog.Printf(
        "WARNING (CAOAWorld::LaunchActiveMissiles) detecting NO active "
        "missile. Selecting first available...");
    if (!pcSystems->SelectFirstMissile()) {
      g_cLog.Printf(
          "WARNING (CAOAWorld::LaunchActiveMissiles) launchable missiles is "
          "NOT available.");
      return 0u;
    }
  }
  // each armed mount fires from each of its slots
  SFireMissile sFire;
  bool bMore = false;
  CMountSystemData* pcMount;
  for (pcMount = (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
       pcMount; pcMount = (CMountSystemData*)pcSystems->GetNextMount()) {
    if (!pcMount->m_bArmed) continue;
    int iLaunched = 0;
    for (CMountSlot* pcAttachment = pcMount->FindSlot(OBJCLASS_MISSILE);
         pcAttachment; pcAttachment = pcMount->GetNextSlot()) {
      CSceneObj* pcType = g_cResMgr.FindObjType(pcAttachment->m_cName.Str());
      if (!pcType) {
        g_cLog.Printf(
            "WARNING: CAOAWorld::LaunchActiveMissiles Invalid missile(%s) type",
            pcAttachment->m_cName.Str());
        continue;
      }
      // one missile per slot, and not too many in all
      int iCount = pcAttachment->GetReadyCount();
      if (iCount > 1) {
        g_cLog.Printf(
            "WARNING CAOAWorld::LaunchActiveMissiles <!1> not meant to happen "
            "yet, had [%d]",
            iCount);
        iCount = 1;
      }
      unsigned int uNewTotal = uTotal + iCount;
      if (uNewTotal >= MAX_ACTIVE_MISSILES) {
        g_cLog.Printf(
            "WARNING CAOAWorld::LaunchActiveMissiles Total missile launch "
            "count[%ld] exceeds max limit[%d]",
            uNewTotal, MAX_ACTIVE_MISSILES);
        continue;
      }
      if (iCount == 0) {
        g_cLog.Printf(
            "WARNING CAOAWorld::LaunchActiveMissiles launch count[%d] from "
            "attachment(%s) available(%d)",
            iCount, pcAttachment->m_cName.Str(), pcAttachment->GetLoaded());
        continue;
      }
      CMissileSystemData* pcMissile =
          (CMissileSystemData*)pcType->Get(ceSystemMissile);
      if (!pcMissile) {
        g_cLog.Printf("WARNING CAOAWorld::LaunchActiveMissiles pcMissile null");
        continue;
      }
      // The player has to wait until the rack is loaded again, needs enough
      // lock and may not be too close. Others fire at once.
      DWORD dwReady = pcMount->GetLaunchTime() + pcMount->GetReloadTime();
      if (bSelf) {
        if (pcMount->m_dwLaunchTime && dwReady > g_pcTime->m_dwNow) {
          g_pcSound->Play(ceSoundWARNING1, SOUND_ONCE);
          CStr cText;
#if AOA_VERSION >= AOA_2_9_2
          cText.Format("%s [%.1f %s]",
                       g_pcLocale->GetText(LTEXT_RACK_NOT_RECYCLED),
                       (dwReady - g_pcTime->GetNow()) / MS_PER_SECOND_F,
                       g_pcLocale->GetText(LTEXT_SECONDS_REMAIN));
#else
          cText.Format("Rack has not recycled [%.1f seconds remain]",
                       (dwReady - g_pcTime->m_dwNow) / MS_PER_SECOND_F);
#endif
          ShowSceneMessage(cText);
          continue;
        }
        DWORD dwNeeded = pcMissile->m_dwAccuracy;
        if (pcTargets->GetPercentLock(TARGETWINDOW_CURRENT) < dwNeeded) {
          g_pcSound->Play(ceSoundWARNING1, SOUND_ONCE);
          ShowSceneMessage(LOCAL_TEXT(LTEXT_LOCK_TOO_WEAK,
                                      "Insufficient missile lock level"));
          continue;
        }
        CGfxObj* pcGfx = pcTgt->GetGfxObj();
        if (pcTgtSystem && GetGfxLink(pcTgtSystem))
          pcGfx = GetGfxLink(pcTgtSystem);
        if (pcGfx) {
          D3DVECTOR* pvFrom = pcShip->GetGfxObj()->GetWorldPos();
          D3DVECTOR* pvTo = pcGfx->GetWorldPos();
          int iDist = (int)((CVector*)pvTo)->GetDistance(*(CVector*)pvFrom);
          iDist -= (int)pcGfx->m_fRadius;
          if (iDist < (int)(m_fMinLaunchDist != 0.0f
                                ? m_fMinLaunchDist
                                : (float)pcMissile->m_dwMinRange)) {
            g_pcSound->Play(ceSoundWARNING1, SOUND_ONCE);
            ShowSceneMessage(LOCAL_TEXT(LTEXT_TOO_CLOSE_TO_LAUNCH,
                                        "Too close for missile launch"));
            continue;
          }
        }
        sFire.m_fLock = pcTargets->GetPercentLock(TARGETWINDOW_CURRENT);
      } else
        sFire.m_fLock = FULL_LOCK;
      // fill in the message
      sFire.m_dwTarget = pcTgt->m_dwNetId;
      sFire.m_dwOwner = pcShip->m_dwNetId;
      sFire.m_iCount = iCount;
#line LINE_IN(9044, 9054, 8955)
      AOA_ASSERT(pcAttachment->GetName().GetASCIILength() <=
                 SFireMissile::ceMaxNameSize);
      pcAttachment->GetName().GetASCII(sFire.m_szVesselName);
      AOA_ASSERT(pcMount->GetName().GetASCIILength() <=
                 SFireMissile::ceMaxNameSize);
      pcMount->GetName().GetASCII(sFire.m_szSystemName);
      // take the missile off the slot; when it is empty go on to the next one
      if (!pcShip->m_bInvulnerable || m_iLaunchCount) {
        if (pcAttachment->AddLoaded(-iCount) <= 0) {
          if (pcMount->CycleMissileSlot(true))
            bMore = true;
          else
#if AOA_VERSION >= AOA_2_8_2
            pcMount->SetArmed(false);
#else
            pcMount->m_bArmed = false;
#endif
        } else
          bMore = true;
      }
      // The system to hit. The original sets 0 for a number that is too high,
      // and then overwrites it with that number.
      if (pcTgtSystem) {
        if (pcTgtSystem->m_dwId > MAX_SYSTEM_ID) {
          g_cLog.Printf(
              "WARNING (LaunchActiveMissiles) Tgt(%s) sel system ID is too "
              "high (%d)",
              pcTgt->m_szName, pcTgtSystem->m_dwId);
          sFire.m_wSystemId = 0u;
        }
        sFire.m_wSystemId = (WORD)pcTgtSystem->m_dwId;
      } else
        sFire.m_wSystemId = 0u;
      memset(sFire.m_adwIds, 0, sizeof(sFire.m_adwIds));
      // the server launches it; offline that happens here
      if (bSelf && pcShip->IsOnline())
        g_pcComm->SendFireMissile(&sFire, 0u);
      else
        OnReceiveMissileLaunch(&sFire);
      uTotal = uNewTotal;
      iLaunched += iCount;
    }
    if (iLaunched) pcMount->m_dwLaunchTime = g_pcTime->m_dwNow;
  }
  if (!bMore) {
    // nothing is ready any more: arm the first slot that still has some
    for (pcMount =
             (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
         pcMount && !bMore;
         pcMount = (CMountSystemData*)pcSystems->GetNextMount()) {
      for (CMountSlot* pcSlot = pcMount->FindSlot(OBJCLASS_MISSILE); pcSlot;
           pcSlot = pcMount->GetNextSlot()) {
        if (pcSlot->m_iLoaded) {
#if AOA_VERSION >= AOA_2_8_2
          pcMount->SetArmed(true);
#else
          pcMount->m_bArmed = true;
#endif
          pcSlot->m_iSelected = 1;
          pcSlot->m_bChanged = true;
          bMore = true;
          break;
        }
      }
    }
  }
  // the lock has to be built up again
  if (bSelf && uTotal) {
    pcTargets->SetPercentLock(0.0f, TARGETWINDOW_CURRENT);
    pcTargets->SetWindowLocked(0, TARGETWINDOW_CURRENT);
  }
  return uTotal;
}

// FUNCTION: AOA_2_8_0 0x4B39C0
// ?OnReceiveMissileLaunch@CAOAWorld@@QAEXPAUSFireMissile@@@Z
void CAOAWorld::OnReceiveMissileLaunch(SFireMissile* psLaunch) {
  CGameShip* pcFrom;
  if (psLaunch->m_dwOwner == GetSelf()->m_dwNetId) {
    pcFrom = GetSelf();
    g_pcSound->SetVolume(ceSoundMISSILEFIRE1, SOUND_VOLUME_FULL);
    g_pcSound->SetPan(ceSoundMISSILEFIRE1, 0);
    g_pcSound->Play(ceSoundMISSILEFIRE1, SOUND_ONCE);
  } else {
    pcFrom = FindShipByNetId(psLaunch->m_dwOwner);
    if (!pcFrom) {
      g_cLog.Printf(
          "WARNING CAOAWorld::OnReceiveMissileLaunch pcFrom was null");
      return;
    }
    if (g_pcSound->SetSoundByKinetics(ceSoundMISSILEFIRE1, &GetSelf()->m_sState,
                                      &pcFrom->m_sState))
      g_pcSound->Play(ceSoundMISSILEFIRE1, SOUND_ONCE);
  }
  CGameShip* pcTgt;
  if (psLaunch->m_dwTarget == GetSelf()->m_dwNetId)
    pcTgt = GetSelf();
  else
    pcTgt = FindShipByNetId(psLaunch->m_dwTarget);
  if (!pcTgt) {
    g_cLog.Printf("WARNING CAOAWorld::OnReceiveMissileLaunch pcTgt was null");
    return;
  }
  if (!pcTgt->m_bActive) {
    g_cLog.Printf(
        "WARNING CAOAWorld::OnReceiveMissileLaunch pcTgt was not active");
    return;
  }
  if (!pcFrom->m_bActive) {
    g_cLog.Printf(
        "WARNING CAOAWorld::OnReceiveMissileLaunch pcFrom was not active");
    return;
  }
  for (int i = 0; i < psLaunch->m_iCount; i++) {
    CGameShip* pcMissile =
        AllocNewObject(OBJECT_MISSILE, ANY_FREE_PLACE, psLaunch->m_adwIds[i]);
    if (!pcMissile)
      g_cLog.Printf(
          "WARNING ::ReceiveFireMissile caused null pcMissile # [0x%08X]",
          psLaunch->m_adwIds[i]);
    else
      ObjectToMissile(pcMissile, psLaunch);
  }
}
// FUNCTION: AOA_2_8_0 0x4B3D30
// ?LoadObjectMissiles@CAOAWorld@@QAEXPAVCGameShip@@PBDH@Z
void CAOAWorld::LoadObjectMissiles(CGameShip* pcObject, const char* pcTypeName,
                                   int iCount) {
  CSceneObj* pcType = g_cResMgr.FindObjType(pcTypeName);
  if (!pcType) {
    g_cLog.Printf(
        "ERROR[LoadObjectMissiles]: Unable to find missile object type (%s).",
        pcTypeName);
    return;
  }
  if (pcType->m_iObjClass != OBJCLASS_MISSILE) {
    g_cLog.Printf(
        "WARNING[LoadObjectMissiles]: Missile(%s) is not a valid missile "
        "object.",
        pcTypeName);
    return;
  }
  CSceneObj* pcSystems = pcObject->m_pcSceneObj;
  for (CMountSystemData* pcMount =
           (CMountSystemData*)pcSystems->GetFirstMount(OBJCLASS_MISSILE);
       pcMount; pcMount = (CMountSystemData*)pcSystems->GetNextMount()) {
    // the original passes the ship's systems here, not pcType
    CMountSlot* pcSlot = pcMount->FindSlotOfType(pcSystems);
    if (pcSlot) {
      pcSlot->SetType(pcType);
      pcSlot->m_iCapacity = iCount;
      pcSlot->m_bChanged = true;
      pcSlot->SetLoadedCount(iCount);
      return;
    }
  }
}

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x4B3DE0
// ?LoadMissionGroupSquadMembers@CAOAWorld@@QAEXPAUSMissionGroup@@K@Z
void CAOAWorld::LoadMissionGroupSquadMembers(SMissionGroup* psGroup,
                                             DWORD dwMissionId) {
  if (m_bServer || GetSelf()->m_psMissionGroup) return;
  CGamePlayer* pcPlayer = GetSelf()->m_psPlayer;
  CSquadInfo* psSquad = GetSquadMgr()->FindSquadById(pcPlayer->m_dwSquad);
  if (!psSquad) return;
  CPlayer* pcSelf = GetSelf();
  for (unsigned int i = 0u; i < psGroup->m_cMembers.m_uCount; i++) {
    if (strcmp(psSquad->m_cName.Str(),
               psGroup->m_cMembers.m_pacList[i].m_cSquad.Str()) == 0) {
      CTeam* pcTeam = m_pcteamHdlr->Find(psGroup->m_cTeam.m_pcStr);
      SetObjectTeam(pcSelf, pcTeam);
      if (psGroup->m_cWaypoints.m_uCount == 0u)
        g_cLog.Printf(
            "WARNING CAOAWorld::LoadMissionGroupSquadMembers no waypoints [%s]",
            psGroup->m_cName.Str());
      else
        pcSelf->m_sState.SetPos(
            (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwX,
            (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwY,
            (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwZ);
      SShipMission sData;
      sData.m_pcMission = m_pcMission;
      sData.m_psGroup = psGroup;
      pcSelf->SetMission(&sData);
      m_pcMission->AddShip(pcSelf, psGroup->m_cName.Str());
      SetShipGroup(psGroup, dwMissionId, pcSelf);
    }
  }
}

// Makes the ships of a mission group at its first waypoint and puts them in
// formation. Only the server does this, or the game offline.
// FUNCTION: AOA_2_8_0 0x4B40D0
// ?LoadMissionGroupObjectMembers@CAOAWorld@@QAEXPAUSMissionGroup@@K@Z
void CAOAWorld::LoadMissionGroupObjectMembers(SMissionGroup* psGroup,
                                              DWORD dwMissionId) {
  if (!m_bServer && !m_bOffline) return;
  float fZ = 0.0f;
  SLoadObject sObject;
  memset(&sObject, 0, sizeof(sObject));
  strcpy(sObject.m_szDataBaseName, OBJECT_DATABASE_FILE);
  psGroup->m_pcLeader = NULL;
  for (unsigned int i = 0u; i < psGroup->m_cMembers.m_uCount; i++) {
    strcpy(sObject.m_szName,
           psGroup->m_cMembers.m_pacList[i].m_cShipName.Str());
    strcpy(sObject.m_szVesselName,
           psGroup->m_cMembers.m_pacList[i].m_cVessel.Str());
    // the ships start in a row at the group's first waypoint
    if (psGroup->m_cWaypoints.m_uCount == 0u) {
      sObject.m_fX = 0.0f;
      sObject.m_fY = 0.0f;
      sObject.m_fZ = fZ;
    } else {
      if (strncmp(sObject.m_szName, "Zethi Defect",
                  sizeof("Zethi Defect") - 1u) == 0) {
        sObject.m_fX = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwX;
        sObject.m_fY = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwY +
                       ZETHI_DEFECT_SHIFT_Y;
        sObject.m_fZ =
            (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwZ + fZ;
      } else {
        sObject.m_fX = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwX;
        sObject.m_fY = (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwY;
        sObject.m_fZ =
            (float)(int)psGroup->m_cWaypoints.m_pacList[0].m_dwZ + fZ;
      }
    }
    sObject.m_ucOwnTeamSlot = DISPSLOT_FRIENDLY;
    sObject.m_ucOtherTeamSlot = DISPSLOT_HOSTILE;
    sObject.m_iTerrainType = TERRAIN_NONE;
    CGameShip* pcShip = LoadObject(&sObject);
    fZ += GROUP_SPACING;
    // tell the players who are already here
    for (int j = 1; j < GetSelfCount(); j++) {
      CPlayer* pcSelf = &m_acSelf[j];
      if (pcSelf->IsOnline() && pcSelf->m_bActive)
        g_pcComm->SendLoadObject(j, pcShip, 0u);
    }
    // the mission, and the team of all bots
    SShipMission sData;
    sData.m_pcMission = m_pcMission;
    sData.m_psGroup = psGroup;
    pcShip->SetMission(&sData);
    pcShip->m_bAITarget = true;
    CTeam* pcTeam = m_pcteamHdlr->Find("bot");
    SPacketObjectToTeam sTeam;
    sTeam.m_dwObjectId = pcShip->m_dwNetId;
    strcpy(sTeam.m_szTeam, "bot");
    sTeam.m_bEnabled = true;
    if (!pcTeam)
      sTeam.m_dwTeamTag = 0u;
    else
      sTeam.m_dwTeamTag = pcTeam->m_dwTag;
    ObjectToTeam(&sTeam);
    m_pcMission->AddShip(pcShip, psGroup->m_cName.Str());
    // the first ship leads, the others fly in formation
    if (psGroup->m_cMembers.m_uCount > 1u) {
      if (i > 0u) {
        pcShip->m_iFormation = FORMATION_CROSS;
        pcShip->m_iFormationSlot = i;
        pcShip->m_fSpacing = FORMATION_SPACING;
      } else
        psGroup->m_pcLeader = pcShip;
    }
    SetShipGroup(psGroup, dwMissionId, pcShip);
  }
}

// FUNCTION: AOA_2_8_0 0x4B4490
// ?SetShipGroup@CAOAWorld@@QAEXPAUSMissionGroup@@KPAVCGameShip@@@Z
void CAOAWorld::SetShipGroup(SMissionGroup* psGroup, DWORD dwMissionId,
                             CGameShip* pcShip) {
  if (!psGroup || !pcShip) return;
  pcShip->SetGroup(psGroup, dwMissionId);
  unsigned short i;
  for (i = 0u; i < m_usMaxObjects; i++) {
    if (m_acShips[i].m_psMissionGroup &&
        m_acShips[i].m_psMissionGroup->m_dwId == psGroup->m_dwId &&
        &m_acShips[i] != pcShip) {
      m_acShips[i].GetMission()->m_cNeighbours.Add(pcShip);
      pcShip->GetMission()->m_cNeighbours.Add(&m_acShips[i]);
    }
  }
  for (i = 1u; i < m_ucMaxPlayers; i++) {
    if (m_acSelf[i].m_psMissionGroup &&
        m_acSelf[i].m_psMissionGroup->m_dwId == psGroup->m_dwId &&
        &m_acSelf[i] != pcShip) {
      m_acSelf[i].GetMission()->m_cNeighbours.Add(pcShip);
      pcShip->GetMission()->m_cNeighbours.Add(&m_acSelf[i]);
    }
  }
}

// Takes pcShip off its neighbours' lists and empties its own.
// FUNCTION: AOA_2_8_0 0x4B46B0
// ?ClearNeighbours@CAOAWorld@@QAEXPAVCGameShip@@@Z
void CAOAWorld::ClearNeighbours(CGameShip* pcShip) {
  if (!pcShip || !pcShip->m_psMission) return;
  for (unsigned int i = 0u; i < pcShip->m_psMission->m_cNeighbours.m_uCount;
       i++) {
    SShipMission* psOther =
        pcShip->m_psMission->m_cNeighbours.m_pacList[i]->m_psMission;
    if (psOther) {
      for (unsigned int j = 0u; j < psOther->m_cNeighbours.m_uCount; j++) {
        if (psOther->m_cNeighbours.m_pacList[j] == pcShip) {
          psOther->m_cNeighbours.Remove(j, j);
          break;
        }
      }
    }
  }
  pcShip->m_psMission->m_cNeighbours.Remove(-1, -1);
}

// FUNCTION: AOA_2_8_0 0x4B47E0
// ?ProcessWingTarget@CAOAWorld@@QAEXPAUSWingTarget@@@Z
void CAOAWorld::ProcessWingTarget(SWingTarget* psTarget) {
  CTargetFilter cFilter;
  cFilter.SetAll(true);
  if (GetSelf()->GetTeam()->GetOwner())
    g_cLog.Printf("My WingLeader is %s",
                  GetSelf()->GetTeam()->m_pcOwner->GetName());
  else
    g_cLog.Printf("My WingLeader is NULL");
  if (FindSelfByNetId(psTarget->m_dwFrom))
    g_cLog.Printf("Dude giving me orders is %s",
                  FindSelfByNetId(psTarget->m_dwFrom)->GetName());
  else
    g_cLog.Printf("Dude giving me orders is NULL");
  if (FindSelfByNetId(psTarget->m_dwFrom) == GetSelf()->GetTeam()->GetOwner()) {
    switch (psTarget->m_byOrder) {
      default:
        g_pcScene->MessageFrom(psTarget->m_dwFrom, &cFilter,
                               "Do something you don't know how to do.");
        break;
      case SWingTarget::ORDER_ATTACK:
        g_pcScene->MessageFrom(psTarget->m_dwFrom, &cFilter,
                               "Make yourself useful, kill somebody.");
        break;
      case SWingTarget::ORDER_FORM_UP:
        g_pcScene->MessageFrom(psTarget->m_dwFrom, &cFilter,
                               "Get up on my wing bitch!");
        break;
    }
  } else
    g_pcScene->MessageFrom(psTarget->m_dwFrom, &cFilter,
                           "I'm not your leader, but do what I say anyway");
}
#endif

// Empty in the original, folded with 0x4010F0.
void CAOAWorld::LoadTune(char* pcFile) {}

// only in 2.9.2 at a place of their own
// SYNTHETIC: AOA_2_9_2 0x4B2050
// ??_G?$CClassLinker@VCAOAWorld@@@@UAEPAXI@Z
// SYNTHETIC: AOA_2_9_2 0x4B2070
// ??_G?$CClassLinker@VCSquadInfo@@@@UAEPAXI@Z
