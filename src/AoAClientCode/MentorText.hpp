// The tutorial behind the mentor display (CMentorDisplay): 28 lessons of eight
// lines each, some with a goal the player has to reach. Placeholder names; the
// original file isn't known.
#ifndef MENTORTEXT_HPP
#define MENTORTEXT_HPP

#include "../GfxCode/WinDropList.hpp"
#include "../GfxCode/GfxWinBase.hpp"
#include "../UtilCode/PtrDList.hpp"
#include "../UtilCode/XYZ.hpp"
#include "../AoAIncludeCode/TargetFilter.hpp"
#include "AoAGame.h"

class CDataStream;

// Something the player has to do before a lesson is over.
class CMentorGoal
{
public:
    CMentorGoal() { m_bUnk04 = false; }
    virtual bool IsReached(CGameSelf* pcSelf) = 0;

    bool  m_bUnk04;                     // +0x04
    int   m_iUnk08;                     // +0x08 1
};

// Come to a stop next to a point.
class CMentorStopGoal : public CMentorGoal          // 0x24 bytes
{
public:
    CMentorStopGoal();                              // 0x47c4d0
    virtual bool IsReached(CGameSelf* pcSelf);      // 0x47c510

    void SetShip(CGameShip* pcShip) { m_pcShip = pcShip; }
    void SetRadius(float fRadius) { m_fRadius = fRadius; }
    void SetMaxSpeed(float fSpeed) { m_fMaxSpeed = fSpeed; }
    void SetPos(CVector cPos) { m_cPos = cPos; }     // 0x46eae0

    CGameShip* m_pcShip;                // +0x0c
    CVector    m_cPos;                  // +0x10
    float      m_fRadius;               // +0x1c
    float      m_fMaxSpeed;             // +0x20 -1 for any
};

// Destroy a ship.
class CMentorKillGoal : public CMentorGoal          // 0x14 bytes
{
public:
    CMentorKillGoal();                              // 0x47c4f0
    virtual bool IsReached(CGameSelf* pcSelf);      // 0x47c5a0

    const char* m_pcName;               // +0x0c the ship's name
    bool        m_bUnk10;               // +0x10
};

// A chat window with one other player (GfxCode window, AoAGfxChatWin.cpp).
class CPrivateChatWin : public CGfxWinBase
{
public:
    BYTE          m_abUnk12c[0xadc - 0x12c];
    CTargetFilter m_cTarget;            // +0xadc whom the lines go to
};

// The kinds of lesson, by title.
enum
{
    LESSON_INTRO          = 1,
    LESSON_BRIEF_COMM     = 2,
    LESSON_ROTATING       = 3,
    LESSON_THRUSTING      = 4,
    LESSON_THRUSTING2     = 5,
    LESSON_MAX_SPEED      = 6,
    LESSON_MAX_SPEED2     = 7,
    LESSON_RADAR          = 8,
    LESSON_RADAR2         = 9,
    LESSON_TARGETING      = 10,
    LESSON_LEADING        = 11,
    LESSON_DAMAGE         = 12,
    LESSON_DISPOSITIONS   = 13,
    LESSON_DISPOSITIONS2  = 14,
    LESSON_FIRST_TEST     = 15,
    LESSON_INTERCEPT      = 16,
    LESSON_INTERCEPT_TEST = 17,
    LESSON_GUNS           = 18,
    LESSON_MISSILES       = 19,
    LESSON_MISSILES2      = 20,
    LESSON_SPARRING       = 21,
    LESSON_MORE_COMM      = 22,
    LESSON_PRIVATE_CHAT   = 23,
    LESSON_PRIVATE_CHAT2  = 24,
    LESSON_CHANGING_SHIPS = 25,
    LESSON_KEYS           = 26,
    LESSON_MOUSE_FLIGHT   = 27,
    LESSON_THANK_YOU      = 28,
    LESSON_COUNT          = 29,         // with the unused kind 0
    LESSON_LAST           = LESSON_COUNT - 1
};

class CMentorText : public IWinDropNotify           // 0xc4 bytes
{
public:
    CMentorText();                                  // 0x46b4e0
    ~CMentorText();                                 // 0x46b550
    virtual void OnSelect(int iId, SWinDropItem* pcItem);   // 0x46bb80

    void Setup();                                   // 0x46b620
    void Show(bool bShow);                          // 0x46b730
    bool Read(CDataStream* pcStream);               // 0x46b7e0
    void Write(CDataStream* pcStream);              // 0x46ba00
    void InitOrder();                               // 0x46bbe0
    void UpdateList();                              // 0x46bcd0
    void NextLesson();                              // 0x46bef0
    void PrevLesson();                              // 0x46bf20
    void Stop();                                    // 0x46bf50
    void ResetShips();                              // 0x46bf60
    void ShowLesson();                              // 0x46c230
    void ShowIntro();                               // 0x46c470
    void ShowBriefComm();                           // 0x46c550
    void ShowRotating();                            // 0x46c630
    void ShowThrusting();                              // 0x46c710
    void ShowThrusting2();                           // 0x46c7e0
    void ShowMaxSpeed();                            // 0x46c8b0
    void ShowMaxSpeed2();                           // 0x46c980
    void ShowFirstTest();                           // 0x46ca50
    void ShowIntercept();                           // 0x46cd00
    void ShowInterceptTest();                       // 0x46cde0
    void ShowTargeting();                           // 0x46d090
    void ShowRadar();                          // 0x46d170
    void ShowRadar2();                          // 0x46d240
    void ShowDispositions();                            // 0x46d310
    void ShowDispositions2();                            // 0x46d3e0
    void ShowGuns();                            // 0x46d4b0
    void ShowMissiles();                            // 0x46d590
    void ShowMissiles2();                            // 0x46d660
    void ShowLeading();                             // 0x46d730
    void ShowDamage();                              // 0x46d890
    void ShowSparring(const char* pcName, const char* pcType);  // 0x46d960
    void ShowMoreComm();                            // 0x46dc30
    void ShowPrivateChat();                         // 0x46dd10
    void ShowPrivateChat2();                        // 0x46df30
    void ShowChangingShips();                            // 0x46e000
    void ShowKeys();                            // 0x46e0e0
    void ShowMouseFlight();                            // 0x46e1b0
    void ShowThankYou();                            // 0x46e280
    void OnGoalsReached();                          // 0x46e350
    void ShowHint();                                // 0x46e770
    void Update();                                  // 0x46e850

    DWORD m_dwUnk04;                    // +0x04
    CPtrDataList<CMentorGoal>* m_pcGoals;   // +0x08 what is left to do
    bool  m_abDone[LESSON_COUNT];       // +0x0c lessons shown, by kind
    int   m_aiOrder[LESSON_COUNT];      // +0x2c the kind of each lesson
    unsigned int m_uLesson;             // +0xa0 the current one
    int   m_iTest;                      // +0xa4 1 to 4: which text follows when the goals are reached
    unsigned int m_uDone;               // +0xa8 lessons shown
    CWinTable*    m_pcTable;            // +0xac the display's text
    CWinDropList* m_pcTitle;            // +0xb0 its title and list of lessons
    CGameShip*    m_pcShip;             // +0xb4 the mentor's ship
    DWORD         m_dwTime;             // +0xb8 when the lesson began
    bool          m_bHints;             // +0xbc
    bool          m_bShown;             // +0xbd
    CPrivateChatWin* m_pcChatWin;       // +0xc0
};

#endif
