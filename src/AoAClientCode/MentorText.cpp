// The tutorial behind the mentor display. The texts have '_' and '-' where one
// expects '.' and ',': that is how they are in the exe.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: functions change places otherwise (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
// clang-format on
#include "AoAGfxChatWin.hpp"
#include "AoAScene.h"
#include "MentorText.hpp"
#pragma hdrstop
#include "AutoPilot.hpp"
#include "DataStream.hpp"
#include "TerrainNames.hpp"
#include "Timer.hpp"

#define PRACTICE_SHIP_DIST 300.0f  // ahead
#define HINT_TIME 60000u           // ms without progress
#define HINT_TIME_LONG 120000u
// The two flight tests: fly to this place, as the mentor does
#define TEST_GOAL_POS 30000.0f, 67000.0f, 50000.0f
#define TEST_GOAL_RADIUS 10000.0f
#define TEST_MENTOR_SPEED 30000.0f
// where the mentor flies in the lesson on leading
#define LEAD_MENTOR_RIGHT 1500.0f
#define LEAD_MENTOR_UP 700.0f
#define LEAD_MENTOR_SPEED 1400.0f
#define LEAD_MENTOR_RANGE -15000.0f  // on past that place
#define SPARRING_UP 7000.0f          // where a sparring partner appears
#define SPARRING_AHEAD 5000.0f
// Winning in less time than this (ms) was too easy in the first fight, and is
// praised in the second
#define SPARRING_FAST_TIME 35000u
#define SPARRING2_FAST_TIME 15000u
#define MENTOR_TARGET_WINDOWS 3u  // the target windows on the screen
#define CHAT_ABOVE_GAP 18         // pixels between chat and mentor window
// The rows of the list of topics
#define TOPICROW_INTRO 0u
#define TOPICROW_FLIGHT 1u
#define TOPICROW_INTERCEPT 2u
#define TOPICROW_TARGETING 3u
#define TOPICROW_WEAPONS 4u
#define TOPICROW_COMM 5u
#define TOPICROW_OPTIONS 6u
// The lessons' names in the list
#define LESSONCOLOR_DONE 100, 100, 100
#define LESSONCOLOR_OPEN 200, 200, 200

// FUNCTION: AOA_2_8_0 0x46B4E0
// ??0CMentorText@@QAE@XZ
CMentorText::CMentorText() {
  m_pcGoals = new CPtrDataList<CMentorGoal>;
  m_uLesson = PLACE_INTRO;
  m_iTest = MENTORTEST_FIRST;
  m_uDone = 0u;
  m_bHints = false;
  m_pcTable = NULL;
  m_pcTitle = NULL;
  m_pcShip = NULL;
  m_bShown = false;
  m_pcChatWin = NULL;
}

// FUNCTION: AOA_2_8_0 0x46B550
// ??1CMentorText@@QAE@XZ
CMentorText::~CMentorText() {
  if (m_pcGoals) {
    // through the plain list, so that its destructor expands here
    delete (CPtrDataList<CMentorGoal>*)m_pcGoals;
    m_pcGoals = NULL;
  }
}

// FUNCTION: AOA_2_8_0 0x46B620
// ?Setup@CMentorText@@QAEXXZ
void CMentorText::Setup() {
  m_pcTitle->AddListener(this);
  InitOrder();
  m_pcShip = g_pcWorld->AddBotShip("Mentor", "ym'khtat", "AOAObjects.odb", 0.0f,
                                   0.0f, PRACTICE_SHIP_DIST);
  m_pcShip->m_sState.SetDirRight(0.0f, 0.0f, -1.0f, -1.0f, 0.0f, 0.0f);
  g_pcFlightEngine->UpdateAxes(&m_pcShip->m_sState);
  g_pcFlightEngine->UpdateTargetAxes(&m_pcShip->m_sState);
  m_pcShip->SetEnabled(m_bShown);
  if (m_bShown)
    g_pcWorld->m_pcTargets->SetTarget(m_pcShip, TARGETWINDOW_CURRENT);
  m_uLesson = PLACE_INTRO;
  m_iTest = MENTORTEST_FIRST;
  m_uDone = 0u;
  for (int i = 0; i < LESSON_COUNT; i++) m_abDone[i] = false;
}

// FUNCTION: AOA_2_8_0 0x46B730
// ?Show@CMentorText@@QAEX_N@Z
void CMentorText::Show(bool bShow) {
  m_bShown = bShow;
  if (m_pcShip) {
    m_pcShip->SetEnabled(bShow);
    if (bShow) {
      m_dwTime = g_pcTime->GetNow();
      ShowLesson();
    } else {
      for (BYTE i = 0u; i < MENTOR_TARGET_WINDOWS; i++)
        if (g_pcWorld->m_pcTargets->m_pdwWindowTarget[i] == m_pcShip->m_dwNetId)
          g_pcWorld->m_pcTargets->SetWindowTarget(i, 0u);
    }
  }
  if (m_pcChatWin && !bShow) m_pcChatWin->SetVisible(false);
}

// Reads the lesson and the lessons done from the settings.
// FUNCTION: AOA_2_8_0 0x46B7E0
// ?Read@CMentorText@@QAE_NPAVCDataStream@@@Z
bool CMentorText::Read(CDataStream* pcStream) {
  m_uLesson = PLACE_INTRO;
  m_iTest = MENTORTEST_FIRST;
  m_uDone = 0u;
  for (int k = 0; k < LESSON_COUNT; k++) m_abDone[k] = false;
  pcStream->Read((uint32&)m_uLesson);
  pcStream->Read((uint32&)m_uDone);
  for (unsigned int i = 0u; i < m_uDone; i++) {
    uint32 uKind;
    pcStream->Read(uKind);
    for (unsigned int j = 0u; j < LESSON_COUNT; j++)
      if ((uint32)m_aiOrder[j] == uKind) m_abDone[j] = true;
  }
  UpdateList();
  // go back to before a test or a chat window that is not there yet
  switch (m_uLesson) {
    case PLACE_SPARRING:
      m_uLesson = PLACE_TARGETING;
      break;
    case PLACE_INTERCEPT_TEST:
      m_uLesson = PLACE_INTERCEPT;
      break;
    case PLACE_FIRST_TEST:
      m_uLesson = PLACE_ROTATING;
      break;
  }
  return true;
}

// FUNCTION: AOA_2_8_0 0x46BA00
// ?Write@CMentorText@@QAEXPAVCDataStream@@@Z
void CMentorText::Write(CDataStream* pcStream) {
  pcStream->Write((uint32)m_uLesson);
  pcStream->Write((uint32)m_uDone);
  for (unsigned int i = 0u; i < LESSON_COUNT; i++)
    if (m_abDone[i] == true) pcStream->Write((uint32)m_aiOrder[i]);
}

// FUNCTION: AOA_2_8_0 0x46BB80
// ?OnSelect@CMentorText@@UAEXHPAUSWinDropItem@@@Z
void CMentorText::OnSelect(int iId, SWinDropItem* pcItem) {
  m_dwTime = g_pcTime->GetNow();
  m_pcTable->SetColumnColor(0u, &MENTOR_TEXT_COLOR);
  m_uLesson = pcItem->m_dwData;
  m_bHints = true;
  ShowLesson();
}

// The order of the lessons.
// FUNCTION: AOA_2_8_0 0x46BBE0
// ?InitOrder@CMentorText@@QAEXXZ
void CMentorText::InitOrder() {
  m_aiOrder[0] = 0;
  m_aiOrder[PLACE_INTRO] = LESSON_INTRO;
  m_aiOrder[2] = LESSON_BRIEF_COMM;
  m_aiOrder[PLACE_ROTATING] = LESSON_ROTATING;
  m_aiOrder[4] = LESSON_THRUSTING;
  m_aiOrder[5] = LESSON_THRUSTING2;
  m_aiOrder[6] = LESSON_MAX_SPEED;
  m_aiOrder[7] = LESSON_MAX_SPEED2;
  m_aiOrder[PLACE_FIRST_TEST] = LESSON_FIRST_TEST;
  m_aiOrder[PLACE_INTERCEPT] = LESSON_INTERCEPT;
  m_aiOrder[PLACE_INTERCEPT_TEST] = LESSON_INTERCEPT_TEST;
  m_aiOrder[PLACE_TARGETING] = LESSON_TARGETING;
  m_aiOrder[12] = LESSON_RADAR;
  m_aiOrder[13] = LESSON_RADAR2;
  m_aiOrder[14] = LESSON_DISPOSITIONS;
  m_aiOrder[15] = LESSON_DISPOSITIONS2;
  m_aiOrder[PLACE_GUNS] = LESSON_GUNS;
  m_aiOrder[17] = LESSON_MISSILES;
  m_aiOrder[18] = LESSON_MISSILES2;
  m_aiOrder[19] = LESSON_LEADING;
  m_aiOrder[20] = LESSON_DAMAGE;
  m_aiOrder[PLACE_SPARRING] = LESSON_SPARRING;
  m_aiOrder[PLACE_MORE_COMM] = LESSON_MORE_COMM;
  m_aiOrder[23] = LESSON_PRIVATE_CHAT;
  m_aiOrder[24] = LESSON_PRIVATE_CHAT2;
  m_aiOrder[PLACE_CHANGING_SHIPS] = LESSON_CHANGING_SHIPS;
  m_aiOrder[26] = LESSON_KEYS;
  m_aiOrder[27] = LESSON_MOUSE_FLIGHT;
  m_aiOrder[28] = LESSON_THANK_YOU;
}

// Lists the topics; those whose lesson has been seen get another color.
// FUNCTION: AOA_2_8_0 0x46BCD0
// ?UpdateList@CMentorText@@QAEXXZ
void CMentorText::UpdateList() {
  if (m_abDone[LESSON_INTRO] == true)
    m_pcTitle->SetItem(TOPICROW_INTRO, PLACE_INTRO, "Introduction",
                       &SWinColor(LESSONCOLOR_DONE));
  else
    m_pcTitle->SetItem(TOPICROW_INTRO, PLACE_INTRO, "Introduction",
                       &SWinColor(LESSONCOLOR_OPEN));
  if (m_abDone[LESSON_ROTATING] == true)
    m_pcTitle->SetItem(TOPICROW_FLIGHT, PLACE_ROTATING, "Basic Flight",
                       &SWinColor(LESSONCOLOR_DONE));
  else
    m_pcTitle->SetItem(TOPICROW_FLIGHT, PLACE_ROTATING, "Basic Flight",
                       &SWinColor(LESSONCOLOR_OPEN));
  if (m_abDone[LESSON_INTERCEPT] == true)
    m_pcTitle->SetItem(TOPICROW_INTERCEPT, PLACE_INTERCEPT, "Using Intercept",
                       &SWinColor(LESSONCOLOR_DONE));
  else
    m_pcTitle->SetItem(TOPICROW_INTERCEPT, PLACE_INTERCEPT, "Using Intercept",
                       &SWinColor(LESSONCOLOR_OPEN));
  if (m_abDone[LESSON_RADAR] == true)
    m_pcTitle->SetItem(TOPICROW_TARGETING, PLACE_TARGETING, "Targeting",
                       &SWinColor(LESSONCOLOR_DONE));
  else
    m_pcTitle->SetItem(TOPICROW_TARGETING, PLACE_TARGETING, "Targeting",
                       &SWinColor(LESSONCOLOR_OPEN));
  if (m_abDone[LESSON_GUNS] == true)
    m_pcTitle->SetItem(TOPICROW_WEAPONS, PLACE_GUNS, "Using Weapons",
                       &SWinColor(LESSONCOLOR_DONE));
  else
    m_pcTitle->SetItem(TOPICROW_WEAPONS, PLACE_GUNS, "Using Weapons",
                       &SWinColor(LESSONCOLOR_OPEN));
  if (m_abDone[LESSON_MORE_COMM] == true)
    m_pcTitle->SetItem(TOPICROW_COMM, PLACE_MORE_COMM, "More Communications",
                       &SWinColor(LESSONCOLOR_DONE));
  else
    m_pcTitle->SetItem(TOPICROW_COMM, PLACE_MORE_COMM, "More Communications",
                       &SWinColor(LESSONCOLOR_OPEN));
  if (m_abDone[LESSON_CHANGING_SHIPS] == true)
    m_pcTitle->SetItem(TOPICROW_OPTIONS, PLACE_CHANGING_SHIPS, "User Options",
                       &SWinColor(LESSONCOLOR_DONE));
  else
    m_pcTitle->SetItem(TOPICROW_OPTIONS, PLACE_CHANGING_SHIPS, "User Options",
                       &SWinColor(LESSONCOLOR_OPEN));
}

// FUNCTION: AOA_2_8_0 0x46BEF0
// ?NextLesson@CMentorText@@QAEXXZ
void CMentorText::NextLesson() {
  if (m_uLesson >= LESSON_LAST)
    m_uLesson = LESSON_LAST;
  else
    m_uLesson++;
  m_bHints = true;
  ShowLesson();
}

// FUNCTION: AOA_2_8_0 0x46BF20
// ?PrevLesson@CMentorText@@QAEXXZ
void CMentorText::PrevLesson() {
  if (m_uLesson <= PLACE_INTRO)
    m_uLesson = PLACE_INTRO;
  else
    m_uLesson--;
  ShowLesson();
}

// FUNCTION: AOA_2_8_0 0x46BF50
// ?Stop@CMentorText@@QAEXXZ
void CMentorText::Stop() { m_uLesson = 0u; }

// Puts both ships back at the start and forgets the goals.
// FUNCTION: AOA_2_8_0 0x46BF60
// ?ResetShips@CMentorText@@QAEXXZ
void CMentorText::ResetShips() {
  g_pcWorld->GetSelf()->m_sState.SetPos(0.0f, 0.0f, 0.0f);
  m_pcShip->m_sState.SetPos(0.0f, 0.0f, PRACTICE_SHIP_DIST);
  m_pcShip->m_sState.SetDirRight(0.0f, 0.0f, -1.0f, -1.0f, 0.0f, 0.0f);
  g_pcWorld->GetSelf()->m_sState.SetDirRight(0.0f, 0.0f, 1.0f, 1.0f, 0.0f,
                                             0.0f);
  g_pcFlightEngine->UpdateAxes(&m_pcShip->m_sState);
  g_pcFlightEngine->UpdateTargetAxes(&m_pcShip->m_sState);
  g_pcFlightEngine->UpdateAxes(&g_pcWorld->GetSelf()->m_sState);
  g_pcFlightEngine->UpdateTargetAxes(&g_pcWorld->GetSelf()->m_sState);
  g_pcWorld->m_pcTargets->SetTarget(m_pcShip, TARGETWINDOW_CURRENT);
  m_pcShip->m_sState.SetVelocity(0.0f, 0.0f, 0.0f);
  m_pcShip->m_sState.SetTargetVelocity(0.0f, 0.0f, 0.0f);
  m_pcShip->m_sState.StopTurning();
  m_pcShip->m_sState.StopTurn();
  m_pcShip->GetAutoPilot()->SetActive(false, m_pcShip);
  g_pcScene->SetPilotTarget(0);
  m_pcGoals->RemoveAll();
  if (g_pcWorld->FindObjectByName("@ce"))
    g_pcWorld->FindObjectByName("@ce")->m_bDead = true;
  if (g_pcWorld->FindObjectByName("@matuer"))
    g_pcWorld->FindObjectByName("@matuer")->m_bDead = true;
  if (m_pcChatWin) m_pcChatWin->SetVisible(false);
}

// Shows the texts of the present lesson and starts its test if it has one.
// FUNCTION: AOA_2_8_0 0x46C230
// ?ShowLesson@CMentorText@@QAEXXZ
void CMentorText::ShowLesson() {
  m_pcTable->SetColumnColor(0u, &MENTOR_TEXT_COLOR);
  UpdateList();
  switch (m_aiOrder[m_uLesson]) {
    case LESSON_INTRO:
      ShowIntro();
      break;
    case LESSON_BRIEF_COMM:
      ShowBriefComm();
      break;
    case LESSON_ROTATING:
      ShowRotating();
      break;
    case LESSON_THRUSTING:
      ShowThrusting();
      break;
    case LESSON_THRUSTING2:
      ShowThrusting2();
      break;
    case LESSON_FIRST_TEST:
      ShowFirstTest();
      break;
    case LESSON_INTERCEPT_TEST:
      ShowInterceptTest();
      break;
    case LESSON_MAX_SPEED:
      ShowMaxSpeed();
      break;
    case LESSON_MAX_SPEED2:
      ShowMaxSpeed2();
      break;
    case LESSON_INTERCEPT:
      ShowIntercept();
      break;
    case LESSON_RADAR:
      ShowRadar();
      break;
    case LESSON_RADAR2:
      ShowRadar2();
      break;
    case LESSON_TARGETING:
      ShowTargeting();
      break;
    case LESSON_LEADING:
      ShowLeading();
      break;
    case LESSON_DAMAGE:
      ShowDamage();
      break;
    case LESSON_DISPOSITIONS:
      ShowDispositions();
      break;
    case LESSON_DISPOSITIONS2:
      ShowDispositions2();
      break;
    case LESSON_GUNS:
      ShowGuns();
      break;
    case LESSON_MISSILES:
      ShowMissiles();
      break;
    case LESSON_MISSILES2:
      ShowMissiles2();
      break;
    case LESSON_SPARRING:
      ShowSparring("@matuer", "Vermok");
      break;
    case LESSON_MORE_COMM:
      ShowMoreComm();
      break;
    case LESSON_PRIVATE_CHAT:
      ShowPrivateChat();
      break;
    case LESSON_PRIVATE_CHAT2:
      ShowPrivateChat2();
      break;
    case LESSON_CHANGING_SHIPS:
      ShowChangingShips();
      break;
    case LESSON_KEYS:
      ShowKeys();
      break;
    case LESSON_MOUSE_FLIGHT:
      ShowMouseFlight();
      break;
    case LESSON_THANK_YOU:
      ShowThankYou();
      break;
    default:
      g_cLog.Printf("Mentor has been passed and invalid State\n");
      break;
  }
  if (!m_abDone[m_aiOrder[m_uLesson]]) {
    m_uDone++;
    m_abDone[m_aiOrder[m_uLesson]] = true;
    UpdateList();
  }
}

// FUNCTION: AOA_2_8_0 0x46C470
// ?ShowIntro@CMentorText@@QAEXXZ
void CMentorText::ShowIntro() {
  ResetShips();
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Introduction");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Welcome to Ace of Angels!");
  m_pcTable->AddLine("I am Mentor- your tutorial program_");
  m_pcTable->AddLine("To make me go away- click on the X in my upper");
  m_pcTable->AddLine("right-hand corner_ To get me back- press F2 and I");
  m_pcTable->AddLine("will pick up where I left off_ To jump to the next");
  m_pcTable->AddLine("message- click on the next button or press <ENTER>");
  m_pcTable->AddLine("Try that now_");
  m_pcTable->AddLine("");
}

// FUNCTION: AOA_2_8_0 0x46C550
// ?ShowBriefComm@CMentorText@@QAEXXZ
void CMentorText::ShowBriefComm() {
  ResetShips();
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Brief Communications");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("In the upper left hand corner you will see your");
  m_pcTable->AddLine("communications window with the rest of the");
  m_pcTable->AddLine("players_");
  m_pcTable->AddLine("Press <INSERT> to type messages or click on the");
  m_pcTable->AddLine("window_ When you hit <ENTER> your message is");
  m_pcTable->AddLine("transmitted_ We will talk more about");
  m_pcTable->AddLine("communications later_");
  m_pcTable->AddLine("Click Next to continue");
}

// FUNCTION: AOA_2_8_0 0x46C630
// ?ShowRotating@CMentorText@@QAEXXZ
void CMentorText::ShowRotating() {
  ResetShips();
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Rotating your Ship");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Your joystick or arrow keys will control your");
  m_pcTable->AddLine("Yaw & Pitch_ If your joystick has twisting action it ");
  m_pcTable->AddLine("will control your Roll- or you can use the Q and E");
  m_pcTable->AddLine("keys_ Try Rotating your ship now_");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Click on Next to continue.");
}

// FUNCTION: AOA_2_8_0 0x46C710
// ?ShowThrusting@CMentorText@@QAEXXZ
void CMentorText::ShowThrusting() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Thrusting");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("I know you're ready to fly- so let's get to it_");
  m_pcTable->AddLine("Hold W a few seconds to thrust forward_ You will");
  m_pcTable->AddLine("continue to thrust while W is pressed_ Once released");
  m_pcTable->AddLine("you will keep travelling in that direction_ In this");
  m_pcTable->AddLine("way Ace of Angels flies much like a game of 3D");
  m_pcTable->AddLine("asteroids_ Your direction will not change until you");
  m_pcTable->AddLine("thrust with a new facing_ You can also thrust");
  m_pcTable->AddLine("backwards using the S key_ Reverse thrust >>>");
}

// FUNCTION: AOA_2_8_0 0x46C7E0
// ?ShowThrusting2@CMentorText@@QAEXXZ
void CMentorText::ShowThrusting2() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Thrusting");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("works the same as Forward thrust_ To come to a ");
  m_pcTable->AddLine("a stop- press and hold X_");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Your fighter also has limited lateral thrust:");
  m_pcTable->AddLine("right (D)- left (A)- up (R)- and down (V)");
  m_pcTable->AddLine("Try those now_");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Click on Next to continue_");
}

// FUNCTION: AOA_2_8_0 0x46C8B0
// ?ShowMaxSpeed@CMentorText@@QAEXXZ
void CMentorText::ShowMaxSpeed() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Maximum Speed");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Now that you are getting the hang of thrusting- I");
  m_pcTable->AddLine("need to bring up another important point_ The");
  m_pcTable->AddLine("default maximum speed for your fighter can be");
  m_pcTable->AddLine("changed! At the top to your screen is your speed");
  m_pcTable->AddLine("indicator_ Right now it shows yourtop speed on the");
  m_pcTable->AddLine("left and your current speed on the right_the blue bar");
  m_pcTable->AddLine("in between gives a visual reference for the");
  m_pcTable->AddLine("difference between the two_ By using the >>>");
}

// FUNCTION: AOA_2_8_0 0x46C980
// ?ShowMaxSpeed2@CMentorText@@QAEXXZ
void CMentorText::ShowMaxSpeed2() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Maximum Speed");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("equals key- you can increase your top speed_ The");
  m_pcTable->AddLine("minus key will lower your top speed. As you can");
  m_pcTable->AddLine("see- you can increase your top speed by quite a");
  m_pcTable->AddLine("bit_ The max is 3000m/s! To turn off your max");
  m_pcTable->AddLine("speed governor- use the <TAB> key_ If your");
  m_pcTable->AddLine("joystick has a throttle- you can use the throttle to");
  m_pcTable->AddLine("change your max speed_");
  m_pcTable->AddLine("Click on Next to continue.");
}

// FUNCTION: AOA_2_8_0 0x46CA50
// ?ShowFirstTest@CMentorText@@QAEXXZ
void CMentorText::ShowFirstTest() {
  ResetShips();
  m_dwTime = g_pcTime->GetNow();
  CMentorStopGoal* pcGoal = new CMentorStopGoal;
  pcGoal->SetShip(m_pcShip);
  pcGoal->SetRadius(TEST_GOAL_RADIUS);
  pcGoal->SetMaxSpeed(0.0f);
  CVector vPos(TEST_GOAL_POS);
  pcGoal->SetPos(vPos);
  m_pcGoals->Add(pcGoal, true);
  m_pcShip->GetAutoPilot()->SetPos(TEST_GOAL_POS);
  m_pcShip->GetAutoPilot()->SetFromEdge(false);
  m_pcShip->GetAutoPilot()->SetSpeed(TEST_MENTOR_SPEED);
  m_pcShip->GetAutoPilot()->SetRange(0.0f);
  m_pcShip->GetAutoPilot()->SetActive(true, NULL);
  m_iTest = MENTORTEST_FIRST;
  m_pcTitle->SetText("First Test");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Now its time for a little test!");
  m_pcTable->AddLine("I will fly out into space and stop. You try to");
  m_pcTable->AddLine("bring your ship to a stop within 1000m of me");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Come and get me!");
}

// FUNCTION: AOA_2_8_0 0x46CD00
// ?ShowIntercept@CMentorText@@QAEXXZ
void CMentorText::ShowIntercept() {
  ResetShips();
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Using Intercept");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Now I'll show you an easier way");
  m_pcTable->AddLine("Intercept Mode gets you to your target ASAP");
  m_pcTable->AddLine("and brings you to a complete stop");
  m_pcTable->AddLine("It even adjusts your Max speed to get you");
  m_pcTable->AddLine("there quicker");
  m_pcTable->AddLine("I toggles Intercept on and off");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Click Next to continue");
}

// FUNCTION: AOA_2_8_0 0x46CDE0
// ?ShowInterceptTest@CMentorText@@QAEXXZ
void CMentorText::ShowInterceptTest() {
  m_dwTime = g_pcTime->GetNow();
  CMentorStopGoal* pcGoal = new CMentorStopGoal;
  pcGoal->SetShip(m_pcShip);
  pcGoal->SetRadius(TEST_GOAL_RADIUS);
  pcGoal->SetMaxSpeed(0.0f);
  CVector vPos(TEST_GOAL_POS);
  pcGoal->SetPos(vPos);
  m_pcGoals->Add(pcGoal, true);
  m_iTest = MENTORTEST_INTERCEPT;
  m_pcShip->GetAutoPilot()->SetPos(TEST_GOAL_POS);
  m_pcShip->GetAutoPilot()->SetFromEdge(false);
  m_pcShip->GetAutoPilot()->SetSpeed(TEST_MENTOR_SPEED);
  m_pcShip->GetAutoPilot()->SetRange(0.0f);
  m_pcShip->GetAutoPilot()->SetActive(true, NULL);
  m_pcTitle->SetText("Testing Intercept");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Let's try that first test again. This time");
  m_pcTable->AddLine("use Intercept mode");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Come and get me!");
}

// FUNCTION: AOA_2_8_0 0x46D090
// ?ShowTargeting@CMentorText@@QAEXXZ
void CMentorText::ShowTargeting() {
  ResetShips();
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Targeting");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("OK. Now you know how to fly- let's talk about");
  m_pcTable->AddLine("ways to find your enemy!");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Click Next to continue");
}

// FUNCTION: AOA_2_8_0 0x46D170
// ?ShowRadar@CMentorText@@QAEXXZ
void CMentorText::ShowRadar() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("How to use your RADAR");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Your RADAR is composed of three circles.");
  m_pcTable->AddLine("The center circle is your forward 90 degree view.");
  m_pcTable->AddLine("The right circle is the rear 90 degree view.");
  m_pcTable->AddLine("The outer circle covers the other 180 degrees.");
  m_pcTable->AddLine("Those different colored dots are various targets.");
  m_pcTable->AddLine("Take a look at the target window marked '2'_");
  m_pcTable->AddLine("As you can see- you are targeting me_ The fact");
  m_pcTable->AddLine("that my name is backlit shows I am your >>>");
}

// FUNCTION: AOA_2_8_0 0x46D240
// ?ShowRadar2@CMentorText@@QAEXXZ
void CMentorText::ShowRadar2() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("RADAR continued");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("primary target_ To the right of my name- you see");
  m_pcTable->AddLine("a red letter 'H'; that means you currently ");
  m_pcTable->AddLine("consider me hostile! Don't worry though- that is");
  m_pcTable->AddLine("the default for all player units_ To cycle through");
  m_pcTable->AddLine("all hostile targets- you can use 'h' or 'shift-h'_");
  m_pcTable->AddLine("Go ahead and cycle them now. Looking at your");
  m_pcTable->AddLine("RADAR you can see other hostile targets as red");
  m_pcTable->AddLine("dots_ The other colored dots are other >>>");
}

// FUNCTION: AOA_2_8_0 0x46D310
// ?ShowDispositions@CMentorText@@QAEXXZ
void CMentorText::ShowDispositions() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Dispositions");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("dispositions_ Disposition is the attitude you take");
  m_pcTable->AddLine("towards a target_ The 5 main dispositions are:");
  m_pcTable->AddLine("(H)ostile [red]- a(L)lied [green]- (N)eutral [white]-");
  m_pcTable->AddLine("(F)riendly [blue]- and (U)nfriendly [yellow]_ The");
  m_pcTable->AddLine("cycle key for each disposition is the letter in ()_");
  m_pcTable->AddLine("Try cycling through each_ eg To cycle Neutrals use");
  m_pcTable->AddLine("'n' and 'shift-n'_ You can also change a target's");
  m_pcTable->AddLine("disposition_ Simply press <CTRL> and the >>>");
}

// FUNCTION: AOA_2_8_0 0x46D3E0
// ?ShowDispositions2@CMentorText@@QAEXXZ
void CMentorText::ShowDispositions2() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Dispositions");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("letter of the disposition you want the target to");
  m_pcTable->AddLine("become_ Note: Changing a disposition only changes");
  m_pcTable->AddLine("what you see_ If you change another ship in the");
  m_pcTable->AddLine("game from hostile to allied- that person will still");
  m_pcTable->AddLine("see you has hostile_");
  m_pcTable->AddLine("Using 'c' and 'shift-c' you can cycle which target");
  m_pcTable->AddLine("window is primary_");
  m_pcTable->AddLine("");
}

// FUNCTION: AOA_2_8_0 0x46D4B0
// ?ShowGuns@CMentorText@@QAEXXZ
void CMentorText::ShowGuns() {
  ResetShips();
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Guns");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Now I'll show you how to use your weapons_");
  m_pcTable->AddLine("Use your Joystick trigger or SPACE to fire");
  m_pcTable->AddLine("your guns and cannons_ Try that now_ Notice");
  m_pcTable->AddLine("that while you fire the circles to your left");
  m_pcTable->AddLine("change colors_ Each circle represents one of");
  m_pcTable->AddLine("your guns or cannons_ When the circle turns");
  m_pcTable->AddLine("red- it is overheated and you must wait before");
  m_pcTable->AddLine("it will fire again_ >>>");
}

// FUNCTION: AOA_2_8_0 0x46D590
// ?ShowMissiles@CMentorText@@QAEXXZ
void CMentorText::ShowMissiles() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Missiles");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Notice the small green text_ It tells you");
  m_pcTable->AddLine("your current missile complement_ The top");
  m_pcTable->AddLine("line shows what missile type will be fired_");
  m_pcTable->AddLine("To cycle through them- use PERIOD_ To fire");
  m_pcTable->AddLine("a missile either use Joystick button 2 or");
  m_pcTable->AddLine("'M'_ The number under the name of your target");
  m_pcTable->AddLine("shows the current missile lock_ The higher");
  m_pcTable->AddLine("the lock- the better chance your >>>");
}

// FUNCTION: AOA_2_8_0 0x46D660
// ?ShowMissiles2@CMentorText@@QAEXXZ
void CMentorText::ShowMissiles2() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Missiles Continued");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("missile will hit the target_ The missile lock");
  m_pcTable->AddLine("is dependant of your distance- your target's");
  m_pcTable->AddLine("ECM and your ECCM_ When you fire a missile- it");
  m_pcTable->AddLine("will be fired at whatever target is set as your");
  m_pcTable->AddLine("primary target_");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Click next to continue");
}

// FUNCTION: AOA_2_8_0 0x46D730
// ?ShowLeading@CMentorText@@QAEXXZ
void CMentorText::ShowLeading() {
  m_dwTime = g_pcTime->GetNow();
  SShipState* psSelf = &g_pcWorld->GetSelf()->m_sState;
  m_pcShip->GetAutoPilot()->SetPos(psSelf->m_vPos.x + LEAD_MENTOR_RIGHT,
                                   psSelf->m_vPos.y + LEAD_MENTOR_UP,
                                   psSelf->m_vPos.z);
  m_pcShip->GetAutoPilot()->SetFromEdge(false);
  m_pcShip->GetAutoPilot()->SetSpeed(LEAD_MENTOR_SPEED);
  m_pcShip->GetAutoPilot()->SetRange(LEAD_MENTOR_RANGE);
  m_pcShip->GetAutoPilot()->SetActive(true, NULL);
  m_pcTitle->SetText("Leading your Target");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("I'm going to fly around- try to keep me in");
  m_pcTable->AddLine("your sights_ Notice that while I am targeted-");
  m_pcTable->AddLine("there is a diamond with a line drawn back to my");
  m_pcTable->AddLine("ship_ This is a target's leading site_ To hit a");
  m_pcTable->AddLine("target with your guns- put your center sight over");
  m_pcTable->AddLine("the lead and fire_ Come on and try to shoot me!");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Click Next to continue");
}

// FUNCTION: AOA_2_8_0 0x46D890
// ?ShowDamage@CMentorText@@QAEXXZ
void CMentorText::ShowDamage() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Observing Damage");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("The red bar over me shows you hit me_ If the bar");
  m_pcTable->AddLine("were purple- it would mean someone else hit me_");
  m_pcTable->AddLine("You can see the damage done to me in the graph");
  m_pcTable->AddLine("in your target window_ The green line is my");
  m_pcTable->AddLine("shield strength- and the red line is my internal");
  m_pcTable->AddLine("damage_ If your ready to test your skills- I'll");
  m_pcTable->AddLine("spawn a bot for you to spar with_");
  m_pcTable->AddLine("Click Next to continue_");
}

// Brings an opponent of the type pcType who has to be destroyed. Only a Vermok
// comes with a text.
// FUNCTION: AOA_2_8_0 0x46D960
// ?ShowSparring@CMentorText@@QAEXPBD0@Z
void CMentorText::ShowSparring(const char* pcName, const char* pcType) {
  m_dwTime = g_pcTime->GetNow();
  SShipState* psSelf = &g_pcWorld->GetSelf()->m_sState;
  g_pcWorld->SpawnMentor(pcName, pcType, psSelf->m_vPos.x,
                         psSelf->m_vPos.y + SPARRING_UP,
                         psSelf->m_vPos.z + SPARRING_AHEAD);
  CMentorKillGoal* pcGoal = new CMentorKillGoal;
  pcGoal->m_pcName = pcName;
  m_pcGoals->Add(pcGoal, true);
  m_iTest = MENTORTEST_SPARRING;
  if (pcType == "Vermok") {
    ResetShips();
    m_pcTitle->SetText("Sparring");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("I've spawned a Bot for you to practice with", 0u, NULL);
    m_pcTable->AddRow("", 0u, NULL);
    m_pcTable->AddRow("Fly out and engage it. Try to destroy it", 0u, NULL);
    m_pcTable->AddRow("before it gets you", 0u, NULL);
    m_pcTable->AddRow("", 0u, NULL);
    m_pcTable->AddRow("", 0u, NULL);
    m_pcTable->AddRow("", 0u, NULL);
    m_pcTable->AddRow("Good Luck!", 0u, NULL);
  }
}

// FUNCTION: AOA_2_8_0 0x46DC30
// ?ShowMoreComm@CMentorText@@QAEXXZ
void CMentorText::ShowMoreComm() {
  ResetShips();
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("More Communications");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("While there has not been anyone to talk to_");
  m_pcTable->AddLine("you can still see how it works_ Press the");
  m_pcTable->AddLine("'insert' button- or click on the Comm window");
  m_pcTable->AddLine("with your mouse to open it_ Then type normally");
  m_pcTable->AddLine("and hit <ENTER> If you activate <Scroll Lock>-");
  m_pcTable->AddLine("when you hit <ENTER> you will stay in Comm");
  m_pcTable->AddLine("mode_ This is handy for long conversations_");
  m_pcTable->AddLine("Click Next to continue");
}

// FUNCTION: AOA_2_8_0 0x46DD10
// ?ShowPrivateChat@CMentorText@@QAEXXZ
void CMentorText::ShowPrivateChat() {
  m_dwTime = g_pcTime->GetNow();
  if (!m_pcChatWin) {
    m_pcChatWin =
        g_pcScene->GetChatWin()->OpenPrivate("Private Chat", true, NULL);
    m_pcChatWin->m_cTarget.AddPlayerId(0u);
  }
  if (m_pcChatWin) {
    m_pcChatWin->Unfocus(true);
    if (!m_pcChatWin->m_rcWin.left && !m_pcChatWin->m_rcWin.top) {
      int iX = m_pcTable->m_sScreen.left;
      int iY = m_pcTable->m_sScreen.top - m_pcChatWin->m_rcWin.GetHeight() -
               CHAT_ABOVE_GAP;
      m_pcChatWin->SetWinPos(iX, iY, true);
    }
    CTargetFilter cTarget;
    cTarget.AddPlayerId(0u);
    g_pcScene->MessageFrom(0, &cTarget,
                           "Hello, If I were a real person you could reply to "
                           "my private message.");
  } else
    m_pcChatWin->SetVisible(true);
  m_pcTitle->SetText("Private Chat");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddRow("I've just sent you a private message_", 0u, NULL);
  m_pcTable->AddRow("This message is echoed to the main Comm", 0u, NULL);
  m_pcTable->AddRow("window- which is handy if you do not", 0u, NULL);
  m_pcTable->AddRow("have a chat window open to the person", 0u, NULL);
  m_pcTable->AddRow("sending the message_ To send a private", 0u, NULL);
  m_pcTable->AddRow("message- double click on the name of the", 0u, NULL);
  m_pcTable->AddRow("player in the user list_ You can use", 0u, NULL);
  m_pcTable->AddRow("<DELETE> for the last person you >>>", 0u, NULL);
}

// FUNCTION: AOA_2_8_0 0x46DF30
// ?ShowPrivateChat2@CMentorText@@QAEXXZ
void CMentorText::ShowPrivateChat2() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Private Chat");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("sent a private message to_");
  m_pcTable->AddLine("Finally- if someone just sent a message");
  m_pcTable->AddLine("to you- you can use 'ctrl-delete' to");
  m_pcTable->AddLine("pop up a message box to send them a ");
  m_pcTable->AddLine("quick message_");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Click Next to continue");
}

// FUNCTION: AOA_2_8_0 0x46E000
// ?ShowChangingShips@CMentorText@@QAEXXZ
void CMentorText::ShowChangingShips() {
  ResetShips();
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Changing Ships");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("There are a variety of different fighters");
  m_pcTable->AddLine("to fly in Ace of Angels_ To change to a");
  m_pcTable->AddLine("different fighter- press 'ESC' to bring up");
  m_pcTable->AddLine("the options menu_ Select a new fighter and");
  m_pcTable->AddLine("press Commit_ Each fighter has its strengths");
  m_pcTable->AddLine("and weaknesses_ Find the one that best suits");
  m_pcTable->AddLine("your flying style_");
  m_pcTable->AddLine("Click Next to Continue");
}

// FUNCTION: AOA_2_8_0 0x46E0E0
// ?ShowKeys@CMentorText@@QAEXXZ
void CMentorText::ShowKeys() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Key Configuration");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("If you are unhappy with your Keyboard");
  m_pcTable->AddLine("configuration- it can easily be changed_");
  m_pcTable->AddLine("Press 'ESC' for the options menu and click");
  m_pcTable->AddLine("on the Controls button_ This brings up a");
  m_pcTable->AddLine("list of controls_ Click the action and type");
  m_pcTable->AddLine("a new key followed by ENTER_ That control");
  m_pcTable->AddLine("will now be changed_");
  m_pcTable->AddLine("Click on Next to Continue.");
}

// FUNCTION: AOA_2_8_0 0x46E1B0
// ?ShowMouseFlight@CMentorText@@QAEXXZ
void CMentorText::ShowMouseFlight() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Mouse Flight");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("If you prefer_ you can fly with your mouse_");
  m_pcTable->AddLine("Press CTRL-M to toggle mouse flight mode_");
  m_pcTable->AddLine("While in mouse flight you can hold SHIFT to");
  m_pcTable->AddLine("bring back you mouse cursor for HUD management.");
  m_pcTable->AddLine("Left Button fires guns- Right button fires");
  m_pcTable->AddLine("missiles_");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("Click on Next to Continue.");
}

// FUNCTION: AOA_2_8_0 0x46E280
// ?ShowThankYou@CMentorText@@QAEXXZ
void CMentorText::ShowThankYou() {
  m_dwTime = g_pcTime->GetNow();
  m_pcTitle->SetText("Thank You");
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("Thanks for running through the tutorial_");
  m_pcTable->AddLine("Please log onto Ace of Angels to fly with");
  m_pcTable->AddLine("other players and test your new skills_");
  m_pcTable->AddLine("If you ever need me- I'll be right here");
  m_pcTable->AddLine("in Tutorial mode_ Also- you can check out");
  m_pcTable->AddLine("the online flight manual at-");
  m_pcTable->AddLine("www_aceofangels_com");
  m_pcTable->AddLine("Good luck and happy hunting!");
}

// The player has passed a test: praise, and after the first fight a second one
// with a stronger opponent. (The time is set anew at the top, so the fight
// always counts as fast.)
// FUNCTION: AOA_2_8_0 0x46E350
// ?OnGoalsReached@CMentorText@@QAEXXZ
void CMentorText::OnGoalsReached() {
  m_dwTime = g_pcTime->GetNow();
  m_dwTime = g_pcTime->GetNow();
  m_pcTable->SetColumnColor(0u, &MENTOR_GOOD_COLOR);
  switch (m_iTest) {
    case MENTORTEST_FIRST:
      m_pcTable->RemoveRows(0);
      m_pcTable->AddLine("Good Job! Let's Move On.");
      m_pcTable->AddLine("");
      m_pcTable->AddLine("");
      m_pcTable->AddLine("");
      m_pcTable->AddLine("");
      m_pcTable->AddLine("");
      m_pcTable->AddLine("");
      m_pcTable->AddLine("Click on Next to Continue.");
      break;
    case MENTORTEST_INTERCEPT:
      m_pcTable->RemoveRows(0);
      m_pcTable->AddLine("Wasn't that much easier?");
      m_pcTable->AddLine("Intercept makes getting across");
      m_pcTable->AddLine("large spaces an easy task_ It's");
      m_pcTable->AddLine("also useful for getting to a ");
      m_pcTable->AddLine("dogfight as quick as possible_");
      m_pcTable->AddLine("");
      m_pcTable->AddLine("");
      m_pcTable->AddLine("Click on Next to Continue.");
      break;
    case MENTORTEST_SPARRING:
      // always true, since m_dwTime was set to now above: a slip of the
      // original
      if (g_pcTime->m_dwNow - m_dwTime < SPARRING_FAST_TIME) {
        m_pcTable->RemoveRows(0);
        m_pcTable->AddLine("That was too easy.");
        m_pcTable->AddLine("Let's try it again with a");
        m_pcTable->AddLine("tougher opponent");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("Or Click on Next to Continue.");
        ShowSparring("@ce", "Vrak Stat");
        m_iTest = MENTORTEST_SPARRING2;
      } else {
        m_pcTable->RemoveRows(0);
        m_pcTable->AddLine("Nice work! Let's Move On.");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("Click on Next to Continue-");
        m_pcTable->AddLine("or Play to repeat.");
      }
      break;
    case MENTORTEST_SPARRING2:
      if (g_pcTime->m_dwNow - m_dwTime < SPARRING2_FAST_TIME) {
        m_pcTable->RemoveRows(0);
        m_pcTable->AddLine("Congratulations!");
        m_pcTable->AddLine("It's not often that a novice");
        m_pcTable->AddLine("can take care of two ships so");
        m_pcTable->AddLine("quickly_");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("Or Click on Next to Continue.");
      } else {
        m_pcTable->RemoveRows(0);
        m_pcTable->AddLine("That one was a little tougher.");
        m_pcTable->AddLine("make sure to stay on your toes.");
        m_pcTable->AddLine("Let's move on.");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("");
        m_pcTable->AddLine("Click on Next to Continue.");
      }
      break;
  }
}

// FUNCTION: AOA_2_8_0 0x46E770
// ?ShowHint@CMentorText@@QAEXXZ
void CMentorText::ShowHint() {
  m_pcTable->SetColumnColor(0u, &MENTOR_TEXT_COLOR);
  m_pcTable->RemoveRows(0);
  m_pcTable->AddLine("If you are having trouble, click play to restart");
  m_pcTable->AddLine("this lesson or next to skip to the next lesson.");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
  m_pcTable->AddLine("");
}

// Shows the hint again after a while and checks the goals of a test.
// FUNCTION: AOA_2_8_0 0x46E850
// ?Update@CMentorText@@QAEXXZ
void CMentorText::Update() {
  DWORD dwNow = g_pcTime->m_dwNow;
  DWORD dwElapsed = dwNow - m_dwTime;
  if (m_bHints && (dwElapsed > HINT_TIME || dwElapsed > HINT_TIME_LONG)) {
    m_dwTime = dwNow;
    ShowHint();
  }
  CPtrDNode<CMentorGoal>* pcNode = m_pcGoals->GetFirstNode();
  if (!pcNode) return;
  while (pcNode) {
    if (pcNode->m_pcItem->IsReached(g_pcWorld->GetSelf())) {
      delete pcNode;
      pcNode = m_pcGoals->GetFirstNode();
    } else
      pcNode = pcNode->GetNext();
  }
  if (!m_pcGoals->GetFirstNode()) OnGoalsReached();
}

// Compiled from the headers in this file.
// SYNTHETIC: AOA_2_8_0 0x46E8E0
// ??_G?$CPtrDNode@VCMentorGoal@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x5958FC
// class CPtrDNode<CMentorGoal>
// TEMPLATE: AOA_2_8_0 0x46EA10
// ?FindNode@?$CPtrDataList@VCMentorGoal@@@@QAEPAV?$CPtrDNode@VCMentorGoal@@@@PAVCMentorGoal@@@Z
// TEMPLATE: AOA_2_8_0 0x46EA30
// ??0?$CPtrDNode@VCMentorGoal@@@@QAE@PAV?$CPtrDataList@VCMentorGoal@@@@PAVCMentorGoal@@PBK@Z
// FUNCTION: AOA_2_8_0 0x46EAE0
// ?SetPos@CMentorStopGoal@@QAEXVCVector@@@Z
