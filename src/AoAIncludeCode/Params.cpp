// CParams lookups (original file name unknown; linked just before
// SceneEntityList.cpp).
#include "Params.hpp"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "AoAAssert.hpp"
#include "Str.hpp"

#define PARAMS_END '~'

// The defaults; params.aoa changes them.
// GLOBAL: AOA_2_8_0 0x5D75F8
static SParamEntry s_asParams[] = {
    {"MaxPerTeam", 5.0f},
    {"TargettingAIProcessCountPerFrame", 15.0f},
    {"FlagGameRadius", 275000.0f},
    {"FlagsCanCarryAtOnce", 1.0f},
    {"CarryFlagTimer", 120000.0f},
    {"WarningDistToDock", 5000.0f},
    {"SHOTPROCESSMINDELTATIME", 125.0f},
    {"DEFAULTGUNSHOTPROJPLANE", 512.0f},
    {"MINTARGETBOUNTYBEFORESCOREACCUM", 2.0f},
    {"SCOREACCUMFACTOR", 0.05f},
    {"MINRADIUSBEFORESCOREACCUM", 1500.0f},
    {"ObjectAIECMBreakEvenDist", 100.0f},
    {"ObjectAISpeedECMIncreases", 3000.0f},
    {"ObjectAISpeedLockDEgredationFactor", 0.0004f},
    {"EWBreakEvenDistance", 8000.0f},
    {"EWEffectiveness", 7.0f},
    {"MISSILEPREDICTFACTOR", 1.0f},
    {"ECMEFFECTIVENESS", 2.0f},
    {"ECMACCELFACTOR", 0.8f},
    {"MISSILESELFDESTRUCTLOCKFACTOR", 70.0f},
    {"MissileMinimumLaunchDist", 5000.0f},
    {"ScaleECMGuessWith", 3000.0f},
    {"AIBaseAccelFactor", 0.8f},
    {"EWBaseLockOnLevel", 30.0f},
    {"MINDISTFORBOUNTYCOUNTENABLED", 150000.0f},
    {"BASEECFALLOFF", 10.0f},
    {"BASEECDFACTOR", 1.0f},
    {"MAXCONSECUTIVEPINGS", 5.0f},
    {"SYNCEVERY_MS", 50000.0f},
    {"MINCAREDISTANCE", 10000.0f},
    {"MAXPEERTOPEER", 0.0f},
    {"BOUNTYACCUMPERSECOND", 0.05f},
    {"EVENTPINGSTATION", 10000.0f},
    {"EVENTPINGPEERS", 3000.0f},
    {"EVENTCHECKWATCHDOGS", 3000.0f},
    {"EVENTRETRYMESSAGES", 850.0f},
    {"EVENTUPDATEPOSITIONS", 55.0f},
    {"EVENTRESETCOMMSTATS", 1000.0f},
    {"EVENTREFRESHWORLDINTERNALS", 5000.0f},
    {"EVENTHOUSEKEEPNAMESERVERRETRIES", 500.0f},
    {"EVENTSENDLOGINMESSAGE", 60000.0f},
    {"EVENTAWARDCYCLICFLAGSCORE", 60000.0f},
    {"EVENTZEROOUTOFRANGE", 2000.0f},
    {"EVENTCLEARINCOMINGDAMAGE", 1500.0f},
    {"EVENTCOMPUTEEW", 300.0f},
    {"EVENTCHECKMISSILELOCKS", 250.0f},
    {"EVENTRETRYGAMESERVERCONNECT", 1500.0f},
    {"EVENTSENDSCOREINFO", 1200.0f},
    {"EVENTREQUESTNOTIFYLIST", 4000.0f},
    {"EVENTSPAWNFROMOBJECT", 20000.0f},
    {"EVENTHEARTBEAT", 60000.0f},
    {"EVENTCHECKMISSILELOCKS", 200.0f},
    {"EVENTCHECKCHIMES", 7500.0f},
    {"EVENTCHECKBOUNTYDIST", 5000.0f},
    {"EventPropogateDelayedFire", 250.0f},
    {"EventTickStatCollector", 60000.0f},
    {"EventClientPingStation", 5000.0f},
    {"EventSendRequestGameServerList", 7000.0f},
    {"EventDecrementMaintenance", 60000.0f},
    {"EventComputeSeverities", 400.0f},
    {"SPAWNAISEVERY", 6000.0f},
    {"TIMEBETWEENOBJLOADS", 4000.0f},
    {"GAMESERVERFPS", 20.0f},
    {"OBJECTZONEUPDATEEVERY", 500.0f},
    {"OBJECTSYSTEMTICKEVERY", 750.0f},
    {"RATINGCONSTANT_1", 1.0f},
    {"RATINGCONSTANT_2", 1.0f},
    {"RATINGCONSTANT_3", 10.0f},
    {"MUSICCHUNKSIZE", 150000.0f},
    {"MUSICBUFFERSIZE", 400000.0f},
    {"MUSICWATCHTOLERANCE", 90000.0f},
    {"FLAGDISABLEDFOR", 300.0f},
    {"FLAGPERCENTONTEAM", 0.6f},
    {"SAFEZONESIZE", 3000.0f},
    {"PREDICTORSITEDISTTOFIRINGAT", 0.2f},
    {"ARENAMODE", 1.0f},
    {"DISTANCETOWAYPOINTENGINEHAPPY", 1500.0f},
    {"MAXPOWERUPSPERUNITDENSITY", 10.0f},
    {"POWERUPUNITDENSITY", 5000.0f},
    {"NUMBEROFTARGETINGWINDOWS", 3.0f},
    {"ROTATIONALCORRECTIONCONSTANT", 0.1f},
    {"POSITIONALCORRECTIONCONSTANT", 0.03f},
    {"MaxPositionalErrorUntilJump", 5000.0f},
    {"SKEWREDUCTIONDIVISOR", 4.0f},
    {"MOSTBYTESTOSENDPERSECOND", 3000.0f},
    {"MOSTPACKETSTOSENDPERSECOND", 12.0f},
    {"PermitTransmitResetInterval", 1800.0f},
    {"WATCHDOGTIMEOUT", 1000.0f},
    {"STATIONTIMEOUTWATCHDOG", 15000.0f},
    {"WATCHDOGGRACE", 40000.0f},
    {"CLIENTWATCHDOG", 1000.0f},
    {"CLIENTGRACE", 16000.0f},
    {"MAXLOGINS", 50.0f},
    {"DAMAGEALARMPERCENTLEVEL", 20.0f},
    {"OBJECTTEAMSTARTAT", 8960.0f},
    {"FLIGHTLOOPWATCHDOGTIMEOUT", 10000.0f},
    {"MILLISECONDSBETWEENPLAYERVISITS", 150.0f},
    {"GAMESERVERPORT", 5031.0f},
    {"NAMESERVERPORT", 5032.0f},
    {"LOCALPORT", 5033.0f},
    {"SERVERPORT", 5033.0f},
    {"STATION_RUNONPORT", 5033.0f},
    {"STATION_TCPJOBPORT", 5034.0f},
    {"STATION_PINGCONNECTIONS", 4000.0f},
    {"STATION_CHECKWATCHDOGS", 5000.0f},
    {"STATION_HOUSEKEEPRETRIES", 500.0f},
    {"STATION_PINGREGISTEREDSERVERS", 3000.0f},
    {"STATION_SERVERREGISTERHOLDOFF", 30000.0f},
    {"STATION_WATCHDOGTIMEOUT", 19000.0f},
    {"STATION_PLAYERONTIMES", 20000.0f},
    {"STATION_EventClearMissionCache", 60000.0f},
    {"FULLLOCKONLEVEL", 100.0f},
    {"ECMSHIFTLOCKDEGRADEFACTOR", 3.0f},
    {"MISSILELOCKACCELFACTOR", 4.0f},
    {"LOCKACCUMPERSECOND", 8.0f},
    {"~", 0.0f},
};

// Copies word iWord of pcLine, at most uMax characters.
char* GetWord(int iWord, const char* pcLine, char* pcWord,
              unsigned int uMax);  // 0x56D690

// GLOBAL: AOA_2_8_0 0x5E3DC4
static char s_acLine[0x400];  // the line being read

// FUNCTION: AOA_2_8_0 0x4C1F60
// ??0CParams@@QAE@XZ
CParams::CParams() { m_bLoaded = false; }

// FUNCTION: AOA_2_8_0 0x4C1F70
// ?Init@CParams@@QAEXPBD@Z
void CParams::Init(const char* pcFile) {
  if (!pcFile) return;
  m_bLoaded = false;
  FILE* pFile = fopen(pcFile, "r");
  if (!pFile) return;

  bool bEnd = false;
  while (true) {
    int i = 0;
    do {
      if (fread(&s_acLine[0], 1u, 1u, pFile) != 1u) bEnd = true;
    } while (isspace(s_acLine[0]) && !bEnd);
    i = 0;
    do {
      i++;
      if (fread(&s_acLine[i], 1u, 1u, pFile) != 1u) bEnd = true;
    } while (s_acLine[i] != '\n' && s_acLine[i] != '\r' && !bEnd);
    if (bEnd) break;
    if (s_acLine[0] == '#') continue;
    s_acLine[i] = '\0';

    char acName[TEXT_LEN];
    char acValue[TEXT_LEN];
    GetWord(0, s_acLine, acName, TEXT_LEN - 1u);
    GetWord(1, s_acLine, acValue, TEXT_LEN - 1u);
    float fValue = (float)atof(acValue);
    if (GetIndexedLookup(acName, &i))
      s_asParams[i].m_fValue = fValue;
    else
      g_cLog.Printf("WARNING CParams::Init could not match [%s]:[%s]", acName,
                    acValue);
  }
  m_bLoaded = true;
  fclose(pFile);
}

// GUESS: not in the exe, the linker dropped it. Known from: the place of
// strchr among the exe's imports, and by the order of its import table one more
// of MSVCRT.dll that was dropped with it. In 2.8.2 that one comes behind strchr
// in the linker's list, so it is called in front of it. Made up: which one,
// that it stood here, and the rest.
char* GetFirstWord(char* pcText) {
  char* pcWord = strtok(pcText, " ");
  char* pcEnd = strchr(pcWord, PARAMS_END);
  if (pcEnd) *pcEnd = '\0';
  return pcWord;
}

// FUNCTION: AOA_2_8_0 0x4C2100
// ?GetValue@CParams@@QAE_NPBDPAH@Z
bool CParams::GetValue(const char* pcName, int* piValue) {
  int iIndex;
  bool bFound = GetIndexedLookup(pcName, &iIndex);
  *piValue = (int)s_asParams[iIndex].m_fValue;
  return bFound;
}

// FUNCTION: AOA_2_8_0 0x4C2140
// ?GetValue@CParams@@QAE_NPBDPAI@Z
bool CParams::GetValue(const char* pcName, unsigned int* puValue) {
  int iIndex;
  bool bFound = GetIndexedLookup(pcName, &iIndex);
  *puValue = (unsigned int)s_asParams[iIndex].m_fValue;
  return bFound;
}

// FUNCTION: AOA_2_8_0 0x4C2180
// ?GetValue@CParams@@QAE_NPBDPAJ@Z
bool CParams::GetValue(const char* pcName, long* plValue) {
  int iIndex;
  bool bFound = GetIndexedLookup(pcName, &iIndex);
  *plValue = (long)s_asParams[iIndex].m_fValue;
  return bFound;
}

// FUNCTION: AOA_2_8_0 0x4C21C0
// ?GetValue@CParams@@QAE_NPBDPAG@Z
bool CParams::GetValue(const char* pcName, unsigned short* pusValue) {
  int iIndex;
  bool bFound = GetIndexedLookup(pcName, &iIndex);
  *pusValue = (unsigned short)s_asParams[iIndex].m_fValue;
  return bFound;
}

// FUNCTION: AOA_2_8_0 0x4C2200
// ?GetValue@CParams@@QAE_NPBDPAM@Z
bool CParams::GetValue(const char* pcName, float* pfValue) {
  int iIndex;
  if (GetIndexedLookup(pcName, &iIndex)) {
    *pfValue = s_asParams[iIndex].m_fValue;
    return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x4C2240
bool CParams::GetIndexedLookup(const char* pcName, int* piIndex) {
  if (pcName == NULL || piIndex == NULL) return false;

  CStr cName(pcName);
  *piIndex = 0;
  while (s_asParams[*piIndex].m_acName[0] != PARAMS_END) {
    if (cName.Compare(s_asParams[*piIndex].m_acName, false)) return true;
    (*piIndex)++;
  }
  g_cLog.Printf("WARNING CParams::GetIndexedLookup Could not match [%s]",
                pcName);
  return false;
}

// Folded with 0x448020 in the exe.
CParams::~CParams() {}
