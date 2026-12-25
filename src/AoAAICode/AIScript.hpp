// The AI scripts (scripts.aoa and *.scr) and the objects that run them
// (0x4e1520-0x4e3d20, original directory ..\..\Src\AoAAICode). CAIScriptHdlr's
// name and its method names come from log texts; the rest are placeholders.
#ifndef AISCRIPT_HPP
#define AISCRIPT_HPP

#include "AIActions.hpp"

// An ELEMENT block: a ship that the script brings along (0x1c8 bytes).
struct SScriptElement
{
    SScriptElement();                       // 0x4e3b20
    ~SScriptElement();                      // 0x448020 (empty, folded)

    int             m_iNumber;              // +0x000 NUMBER
    DWORD           m_dwTeam;               // +0x004 TEAM
    D3DVECTOR       m_vStart;               // +0x008 STARTX..Z
    D3DVECTOR       m_vVelocity;            // +0x014 VELX..Z
    float           m_aafOrient[3][3];      // +0x020 ORIENT
    char            m_szRecord[0x40];       // +0x044 RECORDNAME
    char            m_szOdbFile[0x40];      // +0x084 ODBFILE
    char            m_szAIRecord[0x40];     // +0x0c4 AIRECORD
    char            m_szAIFile[0x40];       // +0x104 AIFILE
    char            m_szUnk144[0x40];       // +0x144
    char            m_szName[0x40];         // +0x184 NAME
    SScriptElement* m_psNext;               // +0x1c4
};

// A waypoint in a script's list.
struct SScriptWaypoint : public SAIWaypoint
{
    SScriptWaypoint() { m_psNext = NULL; }

    SScriptWaypoint* m_psNext;              // +0x18
};

// One script, read for one object (0x50 bytes).
class CAIScript
{
public:
    CAIScript();                            // 0x4e1520
    ~CAIScript();                           // 0x4e1560

    // true once every event is over
    bool ProcessEvent(SAlliesTick* psEvent);        // 0x4e15f0
    void SetTerrain(const char* pcName);            // 0x4e1630
    CTimeEvent* AddTimeEvent();                     // 0x4e1660
    SScriptElement* AddElement();                   // 0x4e16c0
    SScriptWaypoint* AddWaypoint();                 // 0x4e1730
    SScriptWaypoint* FindWaypoint(const char* pcName);  // 0x4e1770
    SScriptElement* FindElement(const char* pcName);  // 0x4e17b0
    void Subscribe(class CAIScriptHdlr* pcHdlr, CObjectAI* pcAI);   // 0x4e1890
    void RemoveEvent(CAIEvent* pcEvent);            // 0x4e18c0

    CAIEvent*        m_pcEvents;            // +0x00
    SScriptElement*  m_psElements;          // +0x04
    char             m_szTerrain[0x40];     // +0x08
    CObjectAI*       m_pcAI;                // +0x48
    SScriptWaypoint* m_psWaypoints;         // +0x4c
};

// An AI that waits for a kind of event.
struct SEventSubscriber
{
    SEventSubscriber()
    {
        m_psNext = NULL;
        m_pcAI = NULL;
        m_bDone = false;
    }

    CObjectAI*        m_pcAI;               // +0x00
    SEventSubscriber* m_psNext;             // +0x04
    bool              m_bDone;              // +0x08 to be removed
};

// Runs the AIs of the game (at +0x0ddb4c of it, 0x240 bytes).
class CAIScriptHdlr
{
public:
    enum { EVENT_TYPES = 2 };
    // what the parser's functions return and m_iError holds
    enum
    {
        SCRIPT_OK                = 0,
        SCRIPT_END               = 1,
        SCRIPT_UNKNOWN_KEYWORD   = 2,
        SCRIPT_UNKNOWN_EVENT     = 3,
        SCRIPT_UNKNOWN_ACTION    = 4,
        SCRIPT_UNHANDLED_EVENT   = 5,
        SCRIPT_UNHANDLED_ACTION  = 6,
        SCRIPT_NULL              = 7,
        SCRIPT_NO_OPEN_QUOTE     = 8,
        SCRIPT_NO_CLOSE_QUOTE    = 9,
        SCRIPT_BAD_EMIT_TYPE     = 10,
        SCRIPT_UNKNOWN_PARAM     = 11,
        SCRIPT_UNHANDLED_PARAM   = 12,
        SCRIPT_BAD_PARAM         = 13,
        SCRIPT_NO_USES           = 16,
        SCRIPT_BAD_GUESS_TARGET  = 17,
        SCRIPT_BAD_GUESS_ACCURACY = 18,
        SCRIPT_BAD_TIME_TYPE     = 19,
        SCRIPT_BAD_RANGE         = 20,
    };

    CAIScriptHdlr();                        // 0x4e1920
    ~CAIScriptHdlr();                       // 0x4e1970

    void Update(int iArg);                  // 0x4e1a30 (30 each game tick)
    void DeleteRemoved();                   // 0x4e1a60
    CObjectAI* FindAI(CGameShip* pcShip);   // 0x4e1ab0
    SAIParams* FindParams(CGameShip* pcShip);   // 0x4e1ad0
    void RemoveObject(CGameShip* pcShip);   // 0x4e1b00
    // Gives pcShip (or one system of it) an AI that runs pcScript of pcDatabase; 0 on failure.
    // log text: "::ObjectToAI"
    CObjectAI* ObjectToAI(CGameShip* pcShip, CShipSystem* pcSystem, CObjectAI* pcAI,
                          const char* pcScript, const char* pcDatabase);    // 0x4e1bc0
    CAIScript* NewAIScript(const char* pcScript, const char* pcDatabase, SAIParams* psParams);  // 0x4e1d40
    void ProcessEvent(SAlliesTick* psEvent);        // 0x4e21b0 once a second
    void Subscribe(CObjectAI* pcAI, int iType);     // 0x4e2260

    int  NextWord();                        // 0x4e22d0
    int  ParseTimeEvent();                  // 0x4e2420
    int  ParseActions(CTimeEvent* pcEvent); // 0x4e2590
    int  ParseParams(SAIParams* psParams);  // 0x4e2750
    int  ParseElement();                    // 0x4e2ae0
    int  ParseWaypoint();                   // 0x4e30f0 (its log text says ParseTerrain)
    int  ParseEmitAction(CTimeEvent* pcEvent);                  // 0x4e3320
    int  ParseGuessTargetPositionAction(CTimeEvent* pcEvent);   // 0x4e35c0
    int  ParseAcquireHostileAction(CTimeEvent* pcEvent);        // 0x4e3720
    int  ParseInterceptAction(CTimeEvent* pcEvent);             // 0x4e3870

    int Fail(int iError)
    {
        m_iError = iError;
        return iError;
    }

    // Drops the script being read.
    CAIScript* Abort(int iError)
    {
        m_iError = iError;
        if (m_pcCurrentScript)
        {
            delete m_pcCurrentScript;
            m_pcCurrentScript = NULL;
        }
        return NULL;
    }

    int GetLine()
    {
        int iLine = 1;
        if (!m_pcText)
            return 0;
        for (unsigned int i = 0; i < m_uTextSize - 1 && i <= m_uTextPos; i++)
            if (m_pcText[i] == '\n')
                iLine++;
        return iLine;
    }

    // log text: "::ParseEvent"
    int ParseEvent();
    int ParseTerrain();
    int CheckEvent(int iEvent);

    // The raw word with what follows it on the line, up to a comment.
    const char* GetRestOfLine()
    {
        int iEnd = strlen(m_szRawWord);
        while (m_pcText[m_uTextPos] != '\n' && m_pcText[m_uTextPos] != '#' && m_pcText[m_uTextPos])
        {
            m_szRawWord[iEnd++] = m_pcText[m_uTextPos];
            m_szRawWord[iEnd] = '\0';
            m_uTextPos++;
        }
        return m_szRawWord;
    }

    // The index in a table of keywords of the word just read, or of the table's end.
    int FindKeyword(char** apcTable)
    {
        int i = 0;
        while (strcmp(apcTable[i], m_szWord) != 0 && *apcTable[i] != '~')
            i++;
        return i;
    }

    // Drops the subscribers to iType that are done with it.
    void DeleteDone(int iType)
    {
        if (!m_apsSubscribers[iType])
            return;
        bool bDeleted;
        do
        {
            bDeleted = false;
            SEventSubscriber* psPrev = NULL;
            for (SEventSubscriber* psSub = m_apsSubscribers[iType]; psSub; psSub = psSub->m_psNext)
            {
                if (psSub->m_bDone)
                {
                    if (psPrev)
                    {
                        psPrev->m_psNext = psSub->m_psNext;
                        delete psSub;
                    }
                    else
                    {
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

    SEventSubscriber* m_apsSubscribers[EVENT_TYPES];    // +0x000 by event type
    int          m_iUnk08;                  // +0x008
    DWORD        m_dwUnk0c;                 // +0x00c
    CObjectAI*   m_pcFirstAI;               // +0x010
    CObjectAI*   m_pcLastAI;                // +0x014
    char         m_szWord[0x100];           // +0x018 the parser's word in upper case
    char         m_szRawWord[0x100];        // +0x118 as written
    CStr         m_cWord;                   // +0x218 as written
    CAIScript*   m_pcCurrentScript;         // +0x224
    class CAoAGame* m_pcGame;               // +0x228
    char*        m_pcText;                  // +0x22c
    int          m_iError;                  // +0x230
    unsigned int m_uTextPos;                // +0x234
    unsigned int m_uTextSize;               // +0x238
    bool         m_bEnd;                    // +0x23c
};

#endif
