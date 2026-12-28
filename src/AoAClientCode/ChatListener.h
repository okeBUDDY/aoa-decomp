// The requests to the station server, and the interface through which the
// client comm object passes on what the station sends about chat and the
// account. The lobby chat dialog and CAOAStationDlg derive from it.
#ifndef CHATLISTENER_H
#define CHATLISTENER_H

#include "IDQueue.hpp"
#include "Str.hpp"

#define OC_NAME_MAX 60
#define PLAYER_HANDLE_LEN 0x14
#define PLAYER_PASSWORD_LEN 0x13
#define EMAIL_LEN 0x3C
#define PLAYER_SQUAD_LEN 0x3C

// A player's record (0x19E bytes, packed; 0x15E in 2.9.2). The login dialog
// fills in the name, the passwords and the account for the station, which sends
// it back complete; a game server gets it as well.
#pragma pack(push, 1)
class CGamePlayer {
 public:
  char m_szName[PLAYER_HANDLE_LEN];  // +0x00 handle (e-mail for a new account)
  char m_acPassword[PLAYER_PASSWORD_LEN];  // +0x14
  BYTE m_abUnusedA[6];                     // +0x27
  BYTE m_ucLevel;                          // +0x2D account level
  DWORD m_dwRecord;  // +0x2E sent with cePacketSwitchToAlias
  DWORD m_dwFlags;   // +0x32 PLAYER_... bits
  BYTE m_abPaddingA[2];
  DWORD m_dwSquad;       // +0x38 0 for a player without one
  DWORD m_dwShotsFired;  // +0x3C
  DWORD m_dwShotsHit;    // +0x40
  WORD m_wServerStatA;   // +0x44 only copied, nothing shows what it counts
  // What the server's rating is made of, as build 2.7.1 still had it (0x4E57C0,
  // 0x4E59E0): m_fRating follows (won + 1) / (lost + 1).
  DWORD m_dwRatingWon;       // +0x46 points for the ships that the player shot
  DWORD m_dwRatingLost;      // +0x4A points to those who shot the player
  long m_lScore;             // +0x4E kill score (gunshot trivia adds to it)
  DWORD m_dwLoginTime;       // +0x52 not read here
#if AOA_VERSION < AOA_2_9_2  // later at the end
  float m_fX;                // +0x56 where the player starts
  float m_fY;                // +0x5A
  float m_fZ;                // +0x5E
#endif
  char m_acPassword2[PLAYER_PASSWORD_LEN];  // +0x62 password of a newly created
                                            // account
  BYTE m_abPaddingB[3];                     // +0x75
  bool m_bNewHandle;   // +0x78 handle chosen in the handle dialog
  bool m_bNewAccount;  // +0x79 account details entered
  bool m_bRelogin;     // +0x7A login details re-entered
  BYTE m_abUnusedC[8];
  DWORD m_dwSecondsPlayed;  // +0x83
  DWORD m_dwId;             // +0x87
  int m_iKills;             // +0x8B
  int m_iDeaths;            // +0x8F
  float m_fRating;          // +0x93
  DWORD m_dwAccess;         // +0x97 ACCESS_*
  BYTE m_byPadding;
  char m_acFirstName[NAME_LEN];  // +0x9C
  char m_acLastName[NAME_LEN];   // +0xBC
  char m_acEmail[EMAIL_LEN];     // +0xDC the account
  int GetShotsFired() { return m_dwShotsFired; }
  int GetShotsHit() { return m_dwShotsHit; }
  long GetScore() { return m_lScore; }
  int GetRating() { return (int)m_fRating; }
  int GetKills() { return m_iKills; }
  DWORD GetAccess() { return m_dwAccess; }
  DWORD GetSquad() { return m_dwSquad; }
  int GetDeaths() { return m_iDeaths; }
#if AOA_VERSION >= AOA_2_9_2         // 0x15E bytes
  BYTE m_abUnusedD[6];               // +0x10C
  char m_acSquad[PLAYER_SQUAD_LEN];  // +0x112 name of the own squad
  float m_fX;                        // +0x14E where the player starts
  float m_fY;                        // +0x152
  float m_fZ;                        // +0x156
  float m_fCredits;                  // +0x15A
#elif AOA_VERSION >= AOA_2_8_2
  BYTE m_abUnusedD[6];              // +0x118
  char m_acSquad[OBJECT_NAME_LEN];  // +0x11E name of the own squad
  BYTE m_abUnusedE[0x3C];           // +0x15E
  float m_fCredits;                 // +0x19A
#else
  BYTE m_abUnusedD[0x82];  // +0x118
  // +0x19A not read here; build 2.7.1 added ten times the bounty of each ship
  // that the player shot
  float m_fCredits;
#endif
};

// What a station request of type 3 carries: a command for the outerchange
// (OCHdlr.hpp). 0xEE bytes.
struct SOCRequest {
  char m_cType;                  // +0x00 OC_*
  DWORD m_dwPlayerId;            // +0x01
  int m_iCredits;                // +0x05
  char m_acTo[OC_NAME_MAX];      // +0x09
  int m_iSquad;                  // +0x45
  int m_iQuantity;               // +0x49
  BYTE m_abUnused[0x18];         // +0x4D
  char m_cStorePage;             // +0x65
  char m_acItem[OC_NAME_MAX];    // +0x66
  int m_iAmount;                 // +0xA2
  int m_iConfig;                 // +0xA6
  int m_iMount;                  // +0xAA
  char m_acConfig[OC_NAME_MAX];  // +0xAE
  int m_iCost;                   // +0xEA
};
#pragma pack(pop)

// SStationRequest::m_dwState
#define REQUEST_HTTP 0u  // a file from the web server
#define REQUEST_JOB 1u   // one of these from the station:
// SStationRequest::m_byType
#define JOB_FILE 0u  // written to disk as m_acName
#define JOB_MISSION 1u
#define JOB_RECORD 2u       // m_acName of the data file m_acPassword
#define JOB_OUTERCHANGE 3u  // SOCRequest, SOCReply
#define JOB_ARENAS 4u
#define JOB_GAME_SERVERS 5u
#define JOB_MOTD 6u
#define JOB_TREATIES_TO 8u
#define JOB_TREATIES_FROM 9u
#define JOB_TREATIES_WITH 10u
#define JOB_ONLINE 11u
#define JOB_SQUAD 12u
#define JOB_DOWNLOADS 14u
#if AOA_VERSION >= AOA_2_8_2
#define JOB_OWN_SQUADS 15u      // SSquadListRecord
#define JOB_SQUAD_MESSAGES 16u  // SSquadMessageRecord
#endif
#if AOA_VERSION >= AOA_2_9_2
#define JOB_CHARACTERS 17u        // SCharacterEntry
#define JOB_CHARACTER 18u         // SCharacter, the own one
#define JOB_NATIONS 19u           // those of a race, or all
#define JOB_RACES 20u             // those of a nation, or all
#define JOB_TRAITS_UNUSED_A 21u   // nothing asks for it
#define JOB_NATION_TEXT 22u       // what the new character's dialog tells
#define JOB_RACE_TEXT 23u         // the same
#define JOB_TEXT_UNUSED 24u       // nothing shows it
#define JOB_TRAITS_UNUSED_B 25u   // asked for a race, nothing shows it
#define JOB_SKILLS 26u            // what a race and a nation can learn
#define JOB_PERKS 27u             // the same
#define JOB_BACKGROUNDS 28u       // the same
#define JOB_ATTRIBUTES 29u        // all
#define JOB_PLAYER_CHARACTER 30u  // SCharacter
#define JOB_DELETE_CHARACTER 31u  // no answer
#define JOB_ATTRIBUTE_TEXT 32u
#define JOB_SKILL_TEXT 33u
#define JOB_BACKGROUND_TEXT 34u
#define JOB_PERK_TEXT 35u
#define JOB_WARP_TARGETS 36u   // SWarpTarget
#define JOB_NEW_CHARACTER 65u  // SCharacter, sent along with the request
#endif

// A request to the station server, sent over its own TCP socket.
struct SStationRequest {
  SOCKET m_hSocket;  // +0x00
#if AOA_VERSION >= AOA_2_9_2
  DWORD m_dwUnused;
#endif
  unsigned int m_uReceived;  // +0x04 bytes of the reply so far
  unsigned int m_uSize;      // +0x08 size of the reply (its first four bytes)
  DWORD m_dwState;           // +0x0C REQUEST_..
  bool m_bDone;              // +0x10 the whole reply is here
  char* m_pcData;            // +0x14 the reply
#if AOA_VERSION >= AOA_2_9_2
  char* m_pcSendData;        // +0x1C packed data that goes with the request
  unsigned int m_uSendSize;  // +0x20 0 without such data
#endif
  char m_acName[OC_NAME_MAX];          // +0x18
  DWORD m_dwPlayerId;                  // +0x54
  char m_acPassword[OBJECT_NAME_LEN];  // +0x58
  BYTE m_byType;                       // +0x98 JOB_..
  BYTE m_byPlayerAccess;               // +0x99
  BYTE m_abUnused[0xC];                // +0x9A
  SOCRequest m_cData;                  // +0xA6
};

#if AOA_VERSION >= AOA_2_9_2
struct SCharacter;  // (Character.hpp)
struct SCharacterEntry;
struct STraitEntry;

#define ATTRIBUTE_NAME_LEN 0x100

// An attribute that every character has.
struct SAttributeKind  // 0x108 bytes
{
  char m_acName[ATTRIBUTE_NAME_LEN];  // +0x000
  DWORD m_dwId;                       // +0x100
  unsigned int m_uCost;               // +0x104
};
#endif

// VTABLE: AOA_2_8_0 0x592A90
class IChatListener {
 public:
  virtual void OnPasswordChanged() {}  // slot 0
  virtual void OnChatText() {}
  virtual void OnHandleList(char (*pacHandles)[NAME_LEN]) {
  }  // slot 2: the account's ten handles
  virtual void StationMessageBox(const char* pcText) {
  }  // slot 3 (CAOAStationDlg 0x45F120)
  // slot 4: no such handle; offer to create it
  virtual void OnHandleMissing(const char* pcHandle, const char* pcPassword) {}
#if AOA_VERSION >= AOA_2_9_2
  // slot 5: empty everywhere; takes 0x108 bytes, the size of this type
  virtual void OnUnusedAttribute(SAttributeKind sKind) {}
#else
  // slot 5: empty everywhere; takes 0x19C bytes, the size of a queued request
  virtual void OnRequestDone(SIDQueueNode<SStationRequest> sNode) {}
#endif
  virtual void OnRequestFailed(BYTE byType) {
  }  // slot 6: a station request got no full answer
  // slot 7: nothing calls it; the name is in the log text of CFighterAI's own
  virtual void OnObjDamaged(DWORD dwObject) {}
#if AOA_VERSION >= AOA_2_9_2
  // slot 8: the name is in a log text
  virtual void OnCharacterListReturned(SCharacterEntry* psEntries,
                                       unsigned int uCount) {}
  virtual void OnUnusedEventB(DWORD dwUnused) {}  // slot 9: nothing calls it
  virtual void OnNations(STraitEntry* psNations, int iCount) {}
  virtual void OnRaces(STraitEntry* psRaces, int iCount) {}
  virtual void OnUnusedTraitsA(STraitEntry* psTraits, int iCount) {}
  virtual void OnNationText(const char* pcText) {}
  virtual void OnAttributeText(const char* pcText) {}
  virtual void OnSkillText(const char* pcText) {}
  virtual void OnBackgroundText(const char* pcText) {}
  virtual void OnPerkText(const char* pcText) {}
  virtual void OnRaceText(const char* pcText) {}
  virtual void OnUnusedText(const char* pcText) {}
  virtual void OnUnusedTraitsB(STraitEntry* psTraits, int iCount) {}
  virtual void OnSkills(STraitEntry* psSkills, int iCount) {}
  virtual void OnPerks(STraitEntry* psPerks, int iCount) {}
  virtual void OnBackgrounds(STraitEntry* psBackgrounds, int iCount) {}
  virtual void OnAttributes(STraitEntry* psAttributes, int iCount) {}
#endif
};

#endif
