// The tutorial behind the mentor display (CMentorDisplay): 28 lessons of eight
// lines each, some with a goal the player has to reach. The original file isn't
// known.
#ifndef MENTORTEXT_HPP
#define MENTORTEXT_HPP

#define MENTOR_TEXT_COLOR SWinColor(0xB6u, 0x93u, 0x64u)
#define MENTOR_GOOD_COLOR SWinColor(0x8Eu, 0xC5u, 0x82u)  // after a success

#include "AoAGame.h"
#include "GfxWinBase.hpp"
#include "PtrDList.hpp"
#include "TargetFilter.hpp"
#include "WinDropList.hpp"
#include "XYZ.hpp"
class CPrivateChatWin;  // GroupCommWin.hpp

class CDataStream;

// Something the player has to do before a lesson is over.
class CMentorGoal {
 public:
  CMentorGoal() { m_bUnused = false; }
  virtual bool IsReached(CPlayer* pcSelf) = 0;

  bool m_bUnused;  // +0x04
  int m_iUnused;   // +0x08 always 1
};

// Come to a stop next to a point.
// VTABLE: AOA_2_8_0 0x595CF8
class CMentorStopGoal : public CMentorGoal  // 0x24 bytes
{
 public:
  CMentorStopGoal();                        // 0x47C4D0
  virtual bool IsReached(CPlayer* pcSelf);  // 0x47C510

  void SetShip(CGameShip* pcShip) { m_pcShip = pcShip; }
  void SetRadius(float fRadius) { m_fRadius = fRadius; }
  void SetMaxSpeed(float fSpeed) { m_fMaxSpeed = fSpeed; }
  void SetPos(CVector vPos) { m_vPos = vPos; }  // 0x46EAE0

  CGameShip* m_pcShip;  // +0x0C
  CVector m_vPos;       // +0x10
  float m_fRadius;      // +0x1C
  float m_fMaxSpeed;    // +0x20 -1 for any
};

// Destroy a ship.
// VTABLE: AOA_2_8_0 0x595CFC
class CMentorKillGoal : public CMentorGoal  // 0x14 bytes
{
 public:
  CMentorKillGoal();                        // 0x47C4F0
  virtual bool IsReached(CPlayer* pcSelf);  // 0x47C5A0

  const char* m_pcName;  // +0x0C the ship's name
  bool m_bSeen;          // +0x10
};

// Places in the order in which the lessons are given (m_aiOrder).
#define PLACE_INTRO 1u
#define PLACE_ROTATING 3u
#define PLACE_FIRST_TEST 8u
#define PLACE_INTERCEPT 9u
#define PLACE_INTERCEPT_TEST 10u
#define PLACE_TARGETING 11u
#define PLACE_GUNS 16u
#define PLACE_SPARRING 21u
#define PLACE_MORE_COMM 22u
#define PLACE_CHANGING_SHIPS 25u

// The kinds of lesson, by title.
enum {
  LESSON_INTRO = 1,
  LESSON_BRIEF_COMM = 2,
  LESSON_ROTATING = 3,
  LESSON_THRUSTING = 4,
  LESSON_THRUSTING2 = 5,
  LESSON_MAX_SPEED = 6,
  LESSON_MAX_SPEED2 = 7,
  LESSON_RADAR = 8,
  LESSON_RADAR2 = 9,
  LESSON_TARGETING = 10,
  LESSON_LEADING = 11,
  LESSON_DAMAGE = 12,
  LESSON_DISPOSITIONS = 13,
  LESSON_DISPOSITIONS2 = 14,
  LESSON_FIRST_TEST = 15,
  LESSON_INTERCEPT = 16,
  LESSON_INTERCEPT_TEST = 17,
  LESSON_GUNS = 18,
  LESSON_MISSILES = 19,
  LESSON_MISSILES2 = 20,
  LESSON_SPARRING = 21,
  LESSON_MORE_COMM = 22,
  LESSON_PRIVATE_CHAT = 23,
  LESSON_PRIVATE_CHAT2 = 24,
  LESSON_CHANGING_SHIPS = 25,
  LESSON_KEYS = 26,
  LESSON_MOUSE_FLIGHT = 27,
  LESSON_THANK_YOU = 28,
  LESSON_COUNT = 29,  // with the unused kind 0
  LESSON_LAST = LESSON_COUNT - 1
};

// The tests, by the text that follows when the goals are reached
// (CMentorText::m_iTest)
#define MENTORTEST_FIRST 1      // fly to a point
#define MENTORTEST_INTERCEPT 2  // the same with the intercept autopilot
#define MENTORTEST_SPARRING 3   // destroy a ship
#define MENTORTEST_SPARRING2 4  // destroy a better one

// VTABLE: AOA_2_8_0 0x5958F4
class CMentorText : public IWinDropNotify  // 0xC4 bytes
{
 public:
  CMentorText();                                         // 0x46B4E0
  ~CMentorText();                                        // 0x46B550
  virtual void OnSelect(int iId, SWinDropItem* pcItem);  // 0x46BB80

  void Setup();                                               // 0x46B620
  void Show(bool bShow);                                      // 0x46B730
  bool Read(CDataStream* pcStream);                           // 0x46B7E0
  void Write(CDataStream* pcStream);                          // 0x46BA00
  void InitOrder();                                           // 0x46BBE0
  void UpdateList();                                          // 0x46BCD0
  void NextLesson();                                          // 0x46BEF0
  void PrevLesson();                                          // 0x46BF20
  void Stop();                                                // 0x46BF50
  void ResetShips();                                          // 0x46BF60
  void ShowLesson();                                          // 0x46C230
  void ShowIntro();                                           // 0x46C470
  void ShowBriefComm();                                       // 0x46C550
  void ShowRotating();                                        // 0x46C630
  void ShowThrusting();                                       // 0x46C710
  void ShowThrusting2();                                      // 0x46C7E0
  void ShowMaxSpeed();                                        // 0x46C8B0
  void ShowMaxSpeed2();                                       // 0x46C980
  void ShowFirstTest();                                       // 0x46CA50
  void ShowIntercept();                                       // 0x46CD00
  void ShowInterceptTest();                                   // 0x46CDE0
  void ShowTargeting();                                       // 0x46D090
  void ShowRadar();                                           // 0x46D170
  void ShowRadar2();                                          // 0x46D240
  void ShowDispositions();                                    // 0x46D310
  void ShowDispositions2();                                   // 0x46D3E0
  void ShowGuns();                                            // 0x46D4B0
  void ShowMissiles();                                        // 0x46D590
  void ShowMissiles2();                                       // 0x46D660
  void ShowLeading();                                         // 0x46D730
  void ShowDamage();                                          // 0x46D890
  void ShowSparring(const char* pcName, const char* pcType);  // 0x46D960
  void ShowMoreComm();                                        // 0x46DC30
  void ShowPrivateChat();                                     // 0x46DD10
  void ShowPrivateChat2();                                    // 0x46DF30
  void ShowChangingShips();                                   // 0x46E000
  void ShowKeys();                                            // 0x46E0E0
  void ShowMouseFlight();                                     // 0x46E1B0
  void ShowThankYou();                                        // 0x46E280
  void OnGoalsReached();                                      // 0x46E350
  void ShowHint();                                            // 0x46E770
  void Update();                                              // 0x46E850

  DWORD m_dwUnused;                      // +0x04
  CPtrDataList<CMentorGoal>* m_pcGoals;  // +0x08 what is left to do
  bool m_abDone[LESSON_COUNT];           // +0x0C lessons shown, by kind
  int m_aiOrder[LESSON_COUNT];           // +0x2C the kind of each lesson
  unsigned int m_uLesson;                // +0xA0 the current one
  int m_iTest;                           // +0xA4 MENTORTEST_..
  unsigned int m_uDone;                  // +0xA8 lessons shown
  CWinTable* m_pcTable;                  // +0xAC the display's text
  CWinDropList* m_pcTitle;               // +0xB0 its title and list of lessons
  CGameShip* m_pcShip;                   // +0xB4 the mentor's ship
  DWORD m_dwTime;                        // +0xB8 when the lesson began
  bool m_bHints;                         // +0xBC
  bool m_bShown;                         // +0xBD
  CPrivateChatWin* m_pcChatWin;          // +0xC0
};

#endif
