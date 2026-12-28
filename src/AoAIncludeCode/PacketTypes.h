// The types of the network packets (SPacketTrailer::m_byType), between the
// client and a game server or the station. Build 2.7.1 still has a function
// that logs the names and sizes of the packets' structs in the order of their
// numbers (0x476A20); both types that the exe's log texts name,
// cePacketPlayersOnlineGameInfo and cePacketRemoteXmit, are named like their
// structs, so the others here are too. Packets that are not in that list, most
// from 0x80 on, follow the names of the functions that send or handle them.
// "To" and "from" are seen from the client.
#ifndef PACKETTYPES_H
#define PACKETTYPES_H

#include "TextLengths.hpp"

enum {
  // the connection itself
  cePacketPing = 0x08,  // from: answered with cePacketPong
  cePacketPong =
      0x09,  // to: the sender's time and how long the last answer took
  cePacketConnectReq = 0x0A,  // to: login to the station or a game server
  cePacketAckConnect = 0x0B,  // from: result, own number and player record
  cePacketMessageAck =
      0x0F,  // both: the number of a cePacketRetry that arrived
  cePacketServerRequestConnectAck = 0x14,  // from: only logged
  cePacketRetry = 0x1B,  // both: sent again until confirmed; the real type and
                         // a number follow the body
  cePacketGameserverConnectStatus =
      0x1D,                    // to: a login to a game server was tried
  cePacketHangUp = 0x3E,       // from: takes back that the server was lost
  cePacketImQuitting = 0x4E,   // to: leaves
  cePacketKeepAlive = 0x4F,    // to
  cePacketStationPing = 0x94,  // to: player and version, every few seconds
  cePacketToggleRetryInterface = 0xA2,  // both: whether to repeat packets,
                                        // which rests while the terrain loads

  // login, updates and the station
  cePacketNotifyDetails = 0x0D,  // from: name and rank of a player asked for
                                 // with cePacketNotifyRequestDetails
  cePacketPreMappedResourceFiles = 0x10,  // from: up to 28 file names
  cePacketRequestPassword = 0x11,         // to: a fixed address
  cePacketRestart = 0x12,  // from: ends the client and starts another program
  cePacketHTTPResourceList = 0x16,       // from: only logged
  cePacketStartHTTPTransfer = 0x18,      // from: only logged
  cePacketRemoteXmit = 0x20,             // both: a text for the log
  cePacketGetMOTDList = 0x5D,            // to: messages of the day
  cePacketDeleteMOTD = 0x5E,             // to
  cePacketAddMOTD = 0x5F,                // to
  cePacketRenumberMOTD = 0x60,           // to
  cePacketPlayersOnlineGameInfo = 0x78,  // from: only logged
  cePacketNotifyRequestDetails = 0x79,  // to: asks for a player's name and rank
  cePacketMOTDPreview = 0x7E,           // from
  cePacketMOTD = 0x7F,                  // from
  cePacketBeginSerialLoad = 0x80,       // to: the resources are up to date
  cePacketChangePassword = 0x8E,  // both: the answer says whether it worked
  cePacketStationChat = 0x90,     // both: "name: text"
  cePacketIgnored = 0x91,         // from: ignored
  cePacketOCResult = 0x96,    // from: only logged, the answers come another way
  cePacketHandleList = 0x9A,  // from: the other names of the account
  cePacketRequestHandleAttach = 0x9B,  // to: adds a name to the account
  cePacketMessageBox = 0x9C,           // from
  cePacketSwitchToAlias = 0x9D,  // both: another name of the account; answered
                                 // with its player record
  cePacketHandleMissing = 0x9E,  // from
  cePacketQuitToStation =
      0xA1,                    // both; from a server it starts the client again
  cePacketAccountInfo = 0xA3,  // to
  cePacketRefreshWorld =
      0x9F,  // from: the client asks for the list of game servers

  // objects and their movement
  cePacketPositionUpdate = 0x1F,   // both
  cePacketPositionUpdate2 = 0x23,  // from: handled like the other
  cePacketSetPosition = 0x24,      // from: puts the own ship there
  cePacketLoadObject = 0x25,       // both
  cePacketLoadPlayer = 0x26,       // from
  cePacketLoadShip = 0x27,         // from: another ship for one of the players
  cePacketEnterFlightLoop = 0x2C,  // from
  cePacketRemovePlayer = 0x2D,     // from
  cePacketChangeGfx = 0x2F,        // from: another model, the systems stay
  cePacketManueverChange = 0x32,   // from: turn rates of the own ship
  cePacketThrustChange = 0x33,  // from: acceleration and speed of the own ship
  cePacketRequestSendObject = 0x34,   // to
  cePacketRequestShipLoad = 0x3C,     // to: the ship to fly
  cePacketRemoveObject = 0x45,        // both
  cePacketSwapVessel = 0x47,          // from: another ship for the own player
  cePacketDisableObject = 0x49,       // both
  cePacketYouHaveMadeAKill = 0x42,    // from: the own player record
  cePacketUpdateStoredPlayer = 0x6E,  // both: a player record
  cePacketSetKinetics = 0x8C,    // from: place and movement of terrain objects
  cePacketRemoveObjects = 0x8D,  // from
  cePacketSetMentorMode = 0x92,  // both: shows or hides the player's ship
  cePacketSpawnMentorAI = 0x93,  // to: an enemy to practice with
  cePacketSelfShip = 0x99,       // from
  cePacketRequestCustomConfig = 0xA0,  // to: a ship as the player set it up
  cePacketRequestCustomConfigByPlayer = 0xA4,  // to

  // fighting
  cePacketFireMissile = 0x2A,    // both: the server's answer launches it
  cePacketImpactMissile = 0x30,  // both
  cePacketECMChange = 0x35,      // from: strength of the own countermeasures
  cePacketECCMChange = 0x36,     // from
  cePacketIHaveDied = 0x37,      // to
  cePacketObjectHasDied = 0x38,  // from: another player died
  cePacketYouDie = 0x39,         // from: destroys the own ship
  cePacketObjectCollision =
      0x3A,                      // from: new velocity of an object that was hit
  cePacketResetShip = 0x3B,      // from: repairs a ship
  cePacketWYSIWIGDamage = 0x3D,  // from: gun hits on the own ship
  cePacketSetGunDamage = 0x41,   // from: damage of a grade of guns
  cePacketToggleHitBySelf =
      0x46,  // from: whether the own shots can hit the own ship
  cePacketCollisionKtx = 0x48,        // both
  cePacketRatingConstants = 0x55,     // from
  cePacketShiftScore = 0x56,          // from
  cePacketRequestStats = 0x4D,        // to
  cePacketExecuteFireMissile = 0x6A,  // from: launches the selected missiles
  cePacketTurretGroupStatus = 0x70,   // both: which turrets of a group work
  cePacketSetToTargetsTarget = 0x72,  // to: asks for another player's target
  cePacketSetTarget =
      0x73,  // from: puts an object in a target window, the answer to it
  cePacketIDestroyedObject = 0x74,  // to
  cePacketToggleNodam = 0x81,       // from
  cePacketHeldInZone = 0x83,        // from
  cePacketWingCommand = 0xA5,       // to a peer
  cePacketWingTarget = 0xA7,        // from

  // flags and powerups
  cePacketSpawnPowerUp = 0x43,   // from
  cePacketHitPowerup = 0x44,     // to: the own ship took one
  cePacketHitFlag = 0x52,        // both: a ship touches a flag
  cePacketMovePowerupTo = 0x53,  // from
  cePacketTransferFlag = 0x8F,   // both: who has the flag
  cePacketTfcGame = 0xA9,        // from

  // teams and squads
  cePacketObjectToTeam = 0x50,         // from
  cePacketPendingSolicitation = 0x5B,  // from: a player asks to join the squad
  cePacketPendingInvite = 0x5C,        // from: a squad invites the player
  cePacketSquadCommand = 0x7A,        // to: SPacketSquadCommand, one of SQUAD_*
  cePacketSquadReturn = 0x7B,         // from: the answer to it
  cePacketSquadRoster = 0x7D,         // from: only logged
  cePacketNewSquadLeader = 0x82,      // from
  cePacketSquadList = 0x88,           // from: the squads of a player
  cePacketSquadMOTD = 0x89,           // from
  cePacketDeleteSquadMessage = 0x8A,  // to
  cePacketSquadMgrActive =
      0x8B,  // from: whether the station offers the squad manager
  cePacketSquadTransfer = 0xAA,  // from
  cePacketSquad = 0xAB,          // from: the own squad

  // everything else in flight
  cePacketMessage = 0x21,  // both: a chat line, or a command for the server
  cePacketSetCommParam = 0x2E,     // from: without effect
  cePacketMissileManuever = 0x3F,  // from: two numbers that nothing reads
  cePacketPlaySound = 0x40,        // from
  cePacketEmitSound = 0x51,        // both: a sound at an object
  cePacketPlayerSpecMode = 0x54,   // both: a player watches another
  cePacketECMEffectiveness =
      0x66,  // from: strength of countermeasures in this arena
  cePacketEWEffectiveness = 0x67,       // from
  cePacketMissilePredictFactor = 0x68,  // from: how well missiles aim ahead
  cePacketSetECM = 0x69,                // from
  cePacketSetParam = 0x6D,              // from: a game setting by its name
  cePacketChangeMood = 0x71,            // from
  cePacketRemotePassword =
      0x85,  // both; to a client: that player has special rights now
  cePacketRemoteLogout = 0x86,   // both; the opposite
  cePacketDirectMessage = 0x87,  // both: a text that an object says
  cePacketLoadTune = 0xAC,       // from: without effect
#if AOA_VERSION >= AOA_2_8_2
  // The station: what these three do is known from their senders' callers only.
  cePacketStationReady = 0xAD,            // to: the station window is up
  cePacketDeleteAllSquadMessages = 0xAE,  // to
  cePacketActOnSquadMessage = 0xAF,       // to: accept or turn down a message
#endif
#if AOA_VERSION >= AOA_2_9_2
  // missions that the server runs, and what became of flags and arenas
  cePacketLoadMission = 0x64,        // from
  cePacketEnterMissionGroup = 0x6B,  // from
  cePacketUnloadMission = 0xB0,      // from
  cePacketFireTorpedo = 0xB2,        // to
  cePacketFlagStatus = 0xB3,         // from
  cePacketChangeMyArena = 0xB4,      // to a peer
  cePacketPlayerArena = 0xB5         // from
#endif
};

#pragma pack(push, 1)
#if AOA_VERSION >= AOA_2_9_2
#define MISSION_NAME_LEN 0x40
struct SLoadMission  // cePacketLoadMission
{
  char m_acName[MISSION_NAME_LEN];  // +0x00
  char m_cEnd;                      // +0x40 cleared by the receiver
};
#endif

struct SMentorMode  // cePacketSetMentorMode
{
  DWORD m_dwNetId;  // +0x00
  bool m_bOn;       // +0x04
  BYTE m_abPadding[3];
};

#if AOA_VERSION >= AOA_2_8_2
struct SActOnSquadMessage  // cePacketActOnSquadMessage
{
  DWORD m_dwId;    // +0x00 of the message
  bool m_bAccept;  // +0x04
};
#endif

// cePacketChangePassword: the station sends it back with m_bOk set or not.
struct SChangePasswordMsg {
  DWORD m_dwId;                // +0x00
  char m_acOld[NAME_LEN + 1];  // +0x04
  char m_acNew[NAME_LEN + 1];  // +0x25
  bool m_bOk;                  // +0x46
};

// cePacketNotifyRequestDetails asks for a player by id; cePacketNotifyDetails
// is the answer.
#define SQUAD_PLAYER_NAME_LEN 0x24
struct SPacketNotifyRequestDetails {
  DWORD m_dwId;                          // +0x00
  char m_acName[SQUAD_PLAYER_NAME_LEN];  // +0x04 only in the answer, like the
                                         // rank
  BYTE m_byRank;                         // +0x28
};

// cePacketSwitchToAlias: use another handle of the account. The station sends
// it back with that handle's player record.
struct SSwitchToAlias {
  char m_acHandle[NAME_LEN];  // +0x000
  CGamePlayer m_cPlayer;      // +0x020 only in the answer
  DWORD m_dwRecord;           // +0x1BE the own player record's m_dwRecord
};

// cePacketImpactMissile: a missile hits something or, with no target, just ends
// (handler 0x437700).
struct SPacketImpactMissile {
  DWORD m_dwMissile;       // +0x00
  DWORD m_dwTarget;        // +0x04 0 for none
  float m_fX, m_fY, m_fZ;  // +0x08 where the missile is; not read here
  bool m_bTarget;          // +0x14
};

// A power up appears (handler 0x4355D0).
struct SPacketSpawnPowerUp {
  int m_iX;         // +0x00
  int m_iY;         // +0x04
  int m_iZ;         // +0x08
  char m_cType;     // +0x0C
  DWORD m_dwNetId;  // +0x0D
};
#pragma pack(pop)

#endif
