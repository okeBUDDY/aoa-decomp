// The AI scripts (scripts.aoa and *.scr) and the objects that run them
// (0x4E1520-0x4E3D20, original directory ..\..\Src\AoAAICode). CAIScriptHdlr's
// name and its method names come from log texts.
#ifndef AISCRIPT_HPP
#define AISCRIPT_HPP

#include "AIActions.hpp"
#include "TextLengths.hpp"

// An ELEMENT block: a ship that the script brings along (0x1C8 bytes).
struct SScriptElement {
  SScriptElement();   // 0x4E3B20
  ~SScriptElement();  // 0x448020 (empty, folded)

  int m_iNumber;                         // +0x000 NUMBER
  DWORD m_dwTeam;                        // +0x004 TEAM
  CVector m_vStart;                      // +0x008 STARTX..Z
  CVector m_vVelocity;                   // +0x014 VELX..Z
  float m_aafOrient[3][3];               // +0x020 ORIENT
  char m_szRecord[OBJECT_NAME_LEN];      // +0x044 RECORDNAME
  char m_szOdbFile[OBJECT_NAME_LEN];     // +0x084 ODBFILE
  char m_szAIRecord[OBJECT_NAME_LEN];    // +0x0C4 AIRECORD
  char m_szAIFile[OBJECT_NAME_LEN];      // +0x104 AIFILE
  char m_szUnusedText[OBJECT_NAME_LEN];  // +0x144
  char m_szName[OBJECT_NAME_LEN];        // +0x184 NAME
  SScriptElement* m_psNext;              // +0x1C4
};

// A waypoint in a script's list.
struct SScriptWaypoint : public SAIWaypoint {
  SScriptWaypoint() { m_psNext = NULL; }
  ~SScriptWaypoint();  // 0x4E1910 in AIScript.cpp

  SScriptWaypoint* m_psNext;  // +0x18
};

// One script, read for one object (0x50 bytes).
class CAIScript {
 public:
  CAIScript();   // 0x4E1520
  ~CAIScript();  // 0x4E1560

  // true once every event is over
  bool ProcessEvent(SAIEvent* psEvent);                          // 0x4E15F0
  void SetTerrain(const char* pcName);                           // 0x4E1630
  CTimeEvent* AddTimeEvent();                                    // 0x4E1660
  SScriptElement* AddElement();                                  // 0x4E16C0
  SScriptWaypoint* AddWaypoint();                                // 0x4E1730
  SScriptWaypoint* FindWaypoint(const char* pcName);             // 0x4E1770
  SScriptElement* FindElement(const char* pcName);               // 0x4E17B0
  void Subscribe(class CAIScriptHdlr* pcHdlr, CObjectAI* pcAI);  // 0x4E1890
  void RemoveEvent(CAIEvent* pcEvent);                           // 0x4E18C0

  CAIEvent* m_pcEvents;               // +0x00
  SScriptElement* m_psElements;       // +0x04
  char m_szTerrain[OBJECT_NAME_LEN];  // +0x08
  CObjectAI* m_pcAI;                  // +0x48
  SScriptWaypoint* m_psWaypoints;     // +0x4C
};

// An AI that waits for a kind of event.
struct SEventSubscriber {
  SEventSubscriber() {
    m_psNext = NULL;
    pcObject = NULL;
    m_bDone = false;
  }

  CObjectAI* pcObject;         // +0x00 (member name from a log text)
  SEventSubscriber* m_psNext;  // +0x04
  bool m_bDone;                // +0x08 to be removed
};

// Runs the AIs of the game (at +0x0DDB4C of it, 0x240 bytes).
class CAIScriptHdlr {
 public:
  enum { EVENT_TYPES = 2 };
  // what the parser's functions return and m_iError holds
  enum {
    SCRIPT_OK = 0,
    SCRIPT_END = 1,
    SCRIPT_UNKNOWN_KEYWORD = 2,
    SCRIPT_UNKNOWN_EVENT = 3,
    SCRIPT_UNKNOWN_ACTION = 4,
    SCRIPT_UNHANDLED_EVENT = 5,
    SCRIPT_UNHANDLED_ACTION = 6,
    SCRIPT_NULL = 7,
    SCRIPT_NO_OPEN_QUOTE = 8,
    SCRIPT_NO_CLOSE_QUOTE = 9,
    SCRIPT_BAD_EMIT_TYPE = 10,
    SCRIPT_UNKNOWN_PARAM = 11,
    SCRIPT_UNHANDLED_PARAM = 12,
    SCRIPT_BAD_PARAM = 13,
    SCRIPT_NO_USES = 16,
    SCRIPT_BAD_GUESS_TARGET = 17,
    SCRIPT_BAD_GUESS_ACCURACY = 18,
    SCRIPT_BAD_TIME_TYPE = 19,
    SCRIPT_BAD_RANGE = 20,
  };

  CAIScriptHdlr();   // 0x4E1920
  ~CAIScriptHdlr();  // 0x4E1970

  void Update(int iTime);                    // 0x4E1A30 (30 each game tick)
  void DeleteRemoved();                      // 0x4E1A60
  CObjectAI* FindAI(CGameShip* pcShip);      // 0x4E1AB0
  SAIParams* FindParams(CGameShip* pcShip);  // 0x4E1AD0
  void RemoveObject(CGameShip* pcShip);      // 0x4E1B00
  // Gives pcShip (or one system of it) an AI that runs pcScript of pcDatabase;
  // 0 on failure.
  CObjectAI* ObjectToAI(CGameShip* pcShip, CShipSystem* pcSystem,
                        CObjectAI* pcAI, const char* pcScript,
                        const char* pcDatabase);  // 0x4E1BC0
  CAIScript* NewAIScript(const char* pcScript, const char* pcDatabase,
                         SAIParams* psParams);  // 0x4E1D40
  void ProcessEvent(SAIEvent* psEvent);         // 0x4E21B0 once a second
  void Subscribe(CObjectAI* pcAI, int iType);   // 0x4E2260

  int NextWord();                         // 0x4E22D0
  int ParseTimeEvent();                   // 0x4E2420
  int ParseActions(CTimeEvent* pcEvent);  // 0x4E2590
  int ParseParams(SAIParams* psParams);   // 0x4E2750
  int ParseElement();                     // 0x4E2AE0
  int ParseWaypoint();  // 0x4E30F0 (its log text says ParseTerrain)
  int ParseEmitAction(CTimeEvent* pcEvent);                 // 0x4E3320
  int ParseGuessTargetPositionAction(CTimeEvent* pcEvent);  // 0x4E35C0
  int ParseAcquireHostileAction(CTimeEvent* pcEvent);       // 0x4E3720
  int ParseInterceptAction(CTimeEvent* pcEvent);            // 0x4E3870

  int Fail(int iError) {
    m_iError = iError;
    return iError;
  }

  // Drops the script being read.
  CAIScript* Abort(int iError) {
    m_iError = iError;
    SAFE_DELETE(m_pcCurrentScript);
    return NULL;
  }

  int GetLine() {
    int iLine = 1;
    if (!m_pcText) return 0;
    for (unsigned int i = 0u; i < m_uTextSize - 1u && i <= m_uTextPos; i++)
      if (m_pcText[i] == '\n') iLine++;
    return iLine;
  }

  int ParseEvent();
  int ParseTerrain();
  int CheckEvent(int iEvent);

  // The raw word with what follows it on the line, up to a comment.
  const char* GetRestOfLine() {
    int iEnd = strlen(m_szRawWord);
    while (m_pcText[m_uTextPos] != '\n' && m_pcText[m_uTextPos] != '#' &&
           m_pcText[m_uTextPos]) {
      m_szRawWord[iEnd++] = m_pcText[m_uTextPos];
      m_szRawWord[iEnd] = '\0';
      m_uTextPos++;
    }
    return m_szRawWord;
  }

  // The index in a table of keywords of the word just read, or of the table's
  // end.
  int FindKeyword(char** apcTable) {
    int i = 0;
    while (strcmp(apcTable[i], m_szWord) != 0 && *apcTable[i] != '~') i++;
    return i;
  }

  // Drops the subscribers to iType that are done with it.
  void DeleteDone(int iType) {
    if (!m_apsSubscribers[iType]) return;
    bool bDeleted;
    do {
      bDeleted = false;
      SEventSubscriber* psPrev = NULL;
      for (SEventSubscriber* psSub = m_apsSubscribers[iType]; psSub;
           psSub = psSub->m_psNext) {
        if (psSub->m_bDone) {
          if (psPrev) {
            psPrev->m_psNext = psSub->m_psNext;
            delete psSub;
          } else {
            m_apsSubscribers[iType] = psSub->m_psNext;
            delete psSub;
          }
          bDeleted = true;
          break;
        }
        psPrev = psSub;
      }
    } while (bDeleted);
  }

  SEventSubscriber* m_apsSubscribers[EVENT_TYPES];  // +0x000 by event type
  int m_iUnused;                                    // +0x008
  DWORD m_dwUnused;                                 // +0x00C
  CObjectAI* m_pcFirstAI;                           // +0x010
  CObjectAI* m_pcLastAI;                            // +0x014
  char m_szWord[TEXT_LEN];       // +0x018 the parser's word in upper case
  char m_szRawWord[TEXT_LEN];    // +0x118 as written
  CStr m_cWord;                  // +0x218 as written
  CAIScript* m_pcCurrentScript;  // +0x224
  class CAOAWorld* m_pcGame;     // +0x228
  char* m_pcText;                // +0x22C
  int m_iError;                  // +0x230
  unsigned int m_uTextPos;       // +0x234
  unsigned int m_uTextSize;      // +0x238
  bool m_bEnd;                   // +0x23C
};

#endif
