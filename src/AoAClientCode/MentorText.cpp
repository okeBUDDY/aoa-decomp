// The tutorial behind the mentor display. The texts have '_' and '-' where one
// expects '.' and ',': that is how they are in the exe.
#include "StdAfx.h"
#include "MentorText.hpp"
#include "AoAScene.h"
#include "../UtilCode/DataStream.hpp"
#include "../UtilCode/Timer.hpp"
#include "../AoAAICode/AutoPilot.hpp"

extern CTimer* g_pTimer;           // 0x5e350c

// FUNCTION: 0x46b4e0 ??0CMentorText@@QAE@XZ
CMentorText::CMentorText()
{
    m_pcGoals = new CPtrDataList<CMentorGoal>;
    m_uLesson = 1;
    m_iTest = 1;
    m_uDone = 0;
    m_bHints = false;
    m_pcTable = NULL;
    m_pcTitle = NULL;
    m_pcShip = NULL;
    m_bShown = false;
    m_pcChatWin = NULL;
}

// FUNCTION: 0x46b550 ??1CMentorText@@QAE@XZ
CMentorText::~CMentorText()
{
    if (m_pcGoals)
    {
        // through the plain list, so that its destructor expands here
        delete (CPtrDList< CPtrDNode<CMentorGoal> >*)m_pcGoals;
        m_pcGoals = NULL;
    }
}

// FUNCTION: 0x46b620 ?Setup@CMentorText@@QAEXXZ
void CMentorText::Setup()
{
    m_pcTitle->AddListener(this);
    InitOrder();
    m_pcShip = g_pGame->AddBotShip("Mentor", "ym'khtat", "AOAObjects.odb", 0.0f, 0.0f, 300.0f);
    m_pcShip->m_sState.SetAxes(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f);
    g_pcShakeMgr->Update48fba0(&m_pcShip->m_sState);
    g_pcShakeMgr->Update48fef0(&m_pcShip->m_sState);
    m_pcShip->Fn49f1a0(m_bShown);
    if (m_bShown)
        g_pGame->m_pcArena->SetTarget(m_pcShip, 0xff);
    m_uLesson = 1;
    m_iTest = 1;
    m_uDone = 0;
    for (int i = 0; i < LESSON_COUNT; i++)
        m_abDone[i] = false;
}

// FUNCTION: 0x46b730 ?Show@CMentorText@@QAEX_N@Z
void CMentorText::Show(bool bShow)
{
    m_bShown = bShow;
    if (m_pcShip)
    {
        m_pcShip->Fn49f1a0(bShow);
        if (bShow)
        {
            m_dwTime = g_pTimer->GetNow();
            ShowLesson();
        }
        else
        {
            for (BYTE i = 0; i < 3; i++)
                if (g_pGame->m_pcArena->m_pdwWindowTarget[i] == m_pcShip->m_dwNetId)
                    g_pGame->m_pcArena->SetWindowTarget(i, 0);
        }
    }
    if (m_pcChatWin && !bShow)
        m_pcChatWin->SetVisible(false);
}

// FUNCTION: 0x46b7e0 ?Read@CMentorText@@QAE_NPAVCDataStream@@@Z
bool CMentorText::Read(CDataStream* pcStream)
{
    m_uLesson = 1;
    m_iTest = 1;
    m_uDone = 0;
    for (int k = 0; k < LESSON_COUNT; k++)
        m_abDone[k] = false;
    pcStream->Read((uint32&)m_uLesson);
    pcStream->Read((uint32&)m_uDone);
    for (unsigned int i = 0; i < m_uDone; i++)
    {
        uint32 uKind;
        pcStream->Read(uKind);
        for (unsigned int j = 0; j < LESSON_COUNT; j++)
            if ((uint32)m_aiOrder[j] == uKind)
                m_abDone[j] = true;
    }
    UpdateList();
    // go back to before a test or a chat window that is not there yet
    switch (m_uLesson)
    {
    case 21:
        m_uLesson = 11;
        break;
    case 10:
        m_uLesson = 9;
        break;
    case 8:
        m_uLesson = 3;
        break;
    }
    return true;
}

// FUNCTION: 0x46ba00 ?Write@CMentorText@@QAEXPAVCDataStream@@@Z
void CMentorText::Write(CDataStream* pcStream)
{
    pcStream->Write((uint32)m_uLesson);
    pcStream->Write((uint32)m_uDone);
    for (unsigned int i = 0; i < LESSON_COUNT; i++)
        if (m_abDone[i] == true)
            pcStream->Write((uint32)m_aiOrder[i]);
}

// FUNCTION: 0x46bb80 ?OnSelect@CMentorText@@UAEXHPAUSWinDropItem@@@Z
void CMentorText::OnSelect(int iId, SWinDropItem* pcItem)
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTable->SetColumnColor(0, &SWinColor(0xb6, 0x93, 0x64));
    m_uLesson = pcItem->m_dwData;
    m_bHints = true;
    ShowLesson();
}

// FUNCTION: 0x46bbe0 ?InitOrder@CMentorText@@QAEXXZ
void CMentorText::InitOrder()
{
    m_aiOrder[0] = 0;
    m_aiOrder[1] = LESSON_INTRO;
    m_aiOrder[2] = LESSON_BRIEF_COMM;
    m_aiOrder[3] = LESSON_ROTATING;
    m_aiOrder[4] = LESSON_THRUSTING;
    m_aiOrder[5] = LESSON_THRUSTING2;
    m_aiOrder[6] = LESSON_MAX_SPEED;
    m_aiOrder[7] = LESSON_MAX_SPEED2;
    m_aiOrder[8] = LESSON_FIRST_TEST;
    m_aiOrder[9] = LESSON_INTERCEPT;
    m_aiOrder[10] = LESSON_INTERCEPT_TEST;
    m_aiOrder[11] = LESSON_TARGETING;
    m_aiOrder[12] = LESSON_RADAR;
    m_aiOrder[13] = LESSON_RADAR2;
    m_aiOrder[14] = LESSON_DISPOSITIONS;
    m_aiOrder[15] = LESSON_DISPOSITIONS2;
    m_aiOrder[16] = LESSON_GUNS;
    m_aiOrder[17] = LESSON_MISSILES;
    m_aiOrder[18] = LESSON_MISSILES2;
    m_aiOrder[19] = LESSON_LEADING;
    m_aiOrder[20] = LESSON_DAMAGE;
    m_aiOrder[21] = LESSON_SPARRING;
    m_aiOrder[22] = LESSON_MORE_COMM;
    m_aiOrder[23] = LESSON_PRIVATE_CHAT;
    m_aiOrder[24] = LESSON_PRIVATE_CHAT2;
    m_aiOrder[25] = LESSON_CHANGING_SHIPS;
    m_aiOrder[26] = LESSON_KEYS;
    m_aiOrder[27] = LESSON_MOUSE_FLIGHT;
    m_aiOrder[28] = LESSON_THANK_YOU;
}

// FUNCTION: 0x46bcd0 ?UpdateList@CMentorText@@QAEXXZ
void CMentorText::UpdateList()
{
    if (m_abDone[LESSON_INTRO] == true)
        m_pcTitle->SetItem(0, 1, "Introduction", &SWinColor(100, 100, 100));
    else
        m_pcTitle->SetItem(0, 1, "Introduction", &SWinColor(200, 200, 200));
    if (m_abDone[LESSON_ROTATING] == true)
        m_pcTitle->SetItem(1, 3, "Basic Flight", &SWinColor(100, 100, 100));
    else
        m_pcTitle->SetItem(1, 3, "Basic Flight", &SWinColor(200, 200, 200));
    if (m_abDone[LESSON_INTERCEPT] == true)
        m_pcTitle->SetItem(2, 9, "Using Intercept", &SWinColor(100, 100, 100));
    else
        m_pcTitle->SetItem(2, 9, "Using Intercept", &SWinColor(200, 200, 200));
    if (m_abDone[LESSON_RADAR] == true)
        m_pcTitle->SetItem(3, 11, "Targeting", &SWinColor(100, 100, 100));
    else
        m_pcTitle->SetItem(3, 11, "Targeting", &SWinColor(200, 200, 200));
    if (m_abDone[LESSON_GUNS] == true)
        m_pcTitle->SetItem(4, 16, "Using Weapons", &SWinColor(100, 100, 100));
    else
        m_pcTitle->SetItem(4, 16, "Using Weapons", &SWinColor(200, 200, 200));
    if (m_abDone[LESSON_MORE_COMM] == true)
        m_pcTitle->SetItem(5, 22, "More Communications", &SWinColor(100, 100, 100));
    else
        m_pcTitle->SetItem(5, 22, "More Communications", &SWinColor(200, 200, 200));
    if (m_abDone[LESSON_CHANGING_SHIPS] == true)
        m_pcTitle->SetItem(6, 25, "User Options", &SWinColor(100, 100, 100));
    else
        m_pcTitle->SetItem(6, 25, "User Options", &SWinColor(200, 200, 200));
}

// FUNCTION: 0x46bef0 ?NextLesson@CMentorText@@QAEXXZ
void CMentorText::NextLesson()
{
    if (m_uLesson >= LESSON_LAST)
        m_uLesson = LESSON_LAST;
    else
        m_uLesson++;
    m_bHints = true;
    ShowLesson();
}

// FUNCTION: 0x46bf20 ?PrevLesson@CMentorText@@QAEXXZ
void CMentorText::PrevLesson()
{
    if (m_uLesson <= 1)
        m_uLesson = 1;
    else
        m_uLesson--;
    ShowLesson();
}

// FUNCTION: 0x46bf50 ?Stop@CMentorText@@QAEXXZ
void CMentorText::Stop()
{
    m_uLesson = 0;
}

// Puts both ships back at the start and forgets the goals.
// FUNCTION: 0x46bf60 ?ResetShips@CMentorText@@QAEXXZ
void CMentorText::ResetShips()
{
    g_pGame->GetSelf()->m_sState.SetPos(0.0f, 0.0f, 0.0f);
    m_pcShip->m_sState.SetPos(0.0f, 0.0f, 300.0f);
    m_pcShip->m_sState.SetAxes(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f);
    g_pGame->GetSelf()->m_sState.SetAxes(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    g_pcShakeMgr->Update48fba0(&m_pcShip->m_sState);
    g_pcShakeMgr->Update48fef0(&m_pcShip->m_sState);
    g_pcShakeMgr->Update48fba0(&g_pGame->GetSelf()->m_sState);
    g_pcShakeMgr->Update48fef0(&g_pGame->GetSelf()->m_sState);
    g_pGame->m_pcArena->SetTarget(m_pcShip, 0xff);
    m_pcShip->m_sState.SetVelocity(0.0f, 0.0f, 0.0f);
    m_pcShip->m_sState.SetUnk0e8(0.0f, 0.0f, 0.0f);
    m_pcShip->m_sState.StopRoll();
    m_pcShip->m_sState.StopTurn();
    m_pcShip->GetUnk31c()->SetActive(false, m_pcShip);
    g_pScene->ClearMissileLock(0);
    m_pcGoals->RemoveAll();
    if (g_pGame->FindObjectByName("@ce"))
        g_pGame->FindObjectByName("@ce")->m_bDead = true;
    if (g_pGame->FindObjectByName("@matuer"))
        g_pGame->FindObjectByName("@matuer")->m_bDead = true;
    if (m_pcChatWin)
        m_pcChatWin->SetVisible(false);
}

// FUNCTION: 0x46c230 ?ShowLesson@CMentorText@@QAEXXZ
void CMentorText::ShowLesson()
{
    m_pcTable->SetColumnColor(0, &SWinColor(0xb6, 0x93, 0x64));
    UpdateList();
    switch (m_aiOrder[m_uLesson])
    {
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
    if (!m_abDone[m_aiOrder[m_uLesson]])
    {
        m_uDone++;
        m_abDone[m_aiOrder[m_uLesson]] = true;
        UpdateList();
    }
}

// FUNCTION: 0x46c470 ?ShowIntro@CMentorText@@QAEXXZ
void CMentorText::ShowIntro()
{
    ResetShips();
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Introduction");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Welcome to Ace of Angels!", 0, NULL);
    m_pcTable->AddRow("I am Mentor- your tutorial program_", 0, NULL);
    m_pcTable->AddRow("To make me go away- click on the X in my upper", 0, NULL);
    m_pcTable->AddRow("right-hand corner_ To get me back- press F2 and I", 0, NULL);
    m_pcTable->AddRow("will pick up where I left off_ To jump to the next", 0, NULL);
    m_pcTable->AddRow("message- click on the next button or press <ENTER>", 0, NULL);
    m_pcTable->AddRow("Try that now_", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
}

// FUNCTION: 0x46c550 ?ShowBriefComm@CMentorText@@QAEXXZ
void CMentorText::ShowBriefComm()
{
    ResetShips();
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Brief Communications");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("In the upper left hand corner you will see your", 0, NULL);
    m_pcTable->AddRow("communications window with the rest of the", 0, NULL);
    m_pcTable->AddRow("players_", 0, NULL);
    m_pcTable->AddRow("Press <INSERT> to type messages or click on the", 0, NULL);
    m_pcTable->AddRow("window_ When you hit <ENTER> your message is", 0, NULL);
    m_pcTable->AddRow("transmitted_ We will talk more about", 0, NULL);
    m_pcTable->AddRow("communications later_", 0, NULL);
    m_pcTable->AddRow("Click Next to continue", 0, NULL);
}

// FUNCTION: 0x46c630 ?ShowRotating@CMentorText@@QAEXXZ
void CMentorText::ShowRotating()
{
    ResetShips();
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Rotating your Ship");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Your joystick or arrow keys will control your", 0, NULL);
    m_pcTable->AddRow("Yaw & Pitch_ If your joystick has twisting action it ", 0, NULL);
    m_pcTable->AddRow("will control your Roll- or you can use the Q and E", 0, NULL);
    m_pcTable->AddRow("keys_ Try Rotating your ship now_", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Click on Next to continue.", 0, NULL);
}

// FUNCTION: 0x46c710 ?ShowThrusting@CMentorText@@QAEXXZ
void CMentorText::ShowThrusting()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Thrusting");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("I know you're ready to fly- so let's get to it_", 0, NULL);
    m_pcTable->AddRow("Hold W a few seconds to thrust forward_ You will", 0, NULL);
    m_pcTable->AddRow("continue to thrust while W is pressed_ Once released", 0, NULL);
    m_pcTable->AddRow("you will keep travelling in that direction_ In this", 0, NULL);
    m_pcTable->AddRow("way Ace of Angels flies much like a game of 3D", 0, NULL);
    m_pcTable->AddRow("asteroids_ Your direction will not change until you", 0, NULL);
    m_pcTable->AddRow("thrust with a new facing_ You can also thrust", 0, NULL);
    m_pcTable->AddRow("backwards using the S key_ Reverse thrust >>>", 0, NULL);
}

// FUNCTION: 0x46c7e0 ?ShowThrusting2@CMentorText@@QAEXXZ
void CMentorText::ShowThrusting2()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Thrusting");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("works the same as Forward thrust_ To come to a ", 0, NULL);
    m_pcTable->AddRow("a stop- press and hold X_", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Your fighter also has limited lateral thrust:", 0, NULL);
    m_pcTable->AddRow("right (D)- left (A)- up (R)- and down (V)", 0, NULL);
    m_pcTable->AddRow("Try those now_", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Click on Next to continue_", 0, NULL);
}

// FUNCTION: 0x46c8b0 ?ShowMaxSpeed@CMentorText@@QAEXXZ
void CMentorText::ShowMaxSpeed()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Maximum Speed");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Now that you are getting the hang of thrusting- I", 0, NULL);
    m_pcTable->AddRow("need to bring up another important point_ The", 0, NULL);
    m_pcTable->AddRow("default maximum speed for your fighter can be", 0, NULL);
    m_pcTable->AddRow("changed! At the top to your screen is your speed", 0, NULL);
    m_pcTable->AddRow("indicator_ Right now it shows yourtop speed on the", 0, NULL);
    m_pcTable->AddRow("left and your current speed on the right_the blue bar", 0, NULL);
    m_pcTable->AddRow("in between gives a visual reference for the", 0, NULL);
    m_pcTable->AddRow("difference between the two_ By using the >>>", 0, NULL);
}

// FUNCTION: 0x46c980 ?ShowMaxSpeed2@CMentorText@@QAEXXZ
void CMentorText::ShowMaxSpeed2()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Maximum Speed");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("equals key- you can increase your top speed_ The", 0, NULL);
    m_pcTable->AddRow("minus key will lower your top speed. As you can", 0, NULL);
    m_pcTable->AddRow("see- you can increase your top speed by quite a", 0, NULL);
    m_pcTable->AddRow("bit_ The max is 3000m/s! To turn off your max", 0, NULL);
    m_pcTable->AddRow("speed governor- use the <TAB> key_ If your", 0, NULL);
    m_pcTable->AddRow("joystick has a throttle- you can use the throttle to", 0, NULL);
    m_pcTable->AddRow("change your max speed_", 0, NULL);
    m_pcTable->AddRow("Click on Next to continue.", 0, NULL);
}

// near-miss: the search in the list (0x46ea10) is a call in the exe, here and in 0x46cde0
// FUNCTION: 0x46ca50 ?ShowFirstTest@CMentorText@@QAEXXZ
void CMentorText::ShowFirstTest()
{
    ResetShips();
    m_dwTime = g_pTimer->GetNow();
    CMentorStopGoal* pcGoal = new CMentorStopGoal;
    pcGoal->SetShip(m_pcShip);
    pcGoal->SetRadius(10000.0f);
    pcGoal->SetMaxSpeed(0.0f);
    CVector vPos(30000.0f, 67000.0f, 50000.0f);
    pcGoal->SetPos(vPos);
    m_pcGoals->Add(pcGoal, true);
    m_pcShip->GetUnk31c()->SetPos(30000.0f, 67000.0f, 50000.0f);
    m_pcShip->GetUnk31c()->SetUnk08(false);
    m_pcShip->GetUnk31c()->SetSpeed(30000.0f);
    m_pcShip->GetUnk31c()->SetUnk04(0.0f);
    m_pcShip->GetUnk31c()->SetActive(true, NULL);
    m_iTest = 1;
    m_pcTitle->SetText("First Test");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Now its time for a little test!", 0, NULL);
    m_pcTable->AddRow("I will fly out into space and stop. You try to", 0, NULL);
    m_pcTable->AddRow("bring your ship to a stop within 1000m of me", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Come and get me!", 0, NULL);
}

// FUNCTION: 0x46cd00 ?ShowIntercept@CMentorText@@QAEXXZ
void CMentorText::ShowIntercept()
{
    ResetShips();
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Using Intercept");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Now I'll show you an easier way", 0, NULL);
    m_pcTable->AddRow("Intercept Mode gets you to your target ASAP", 0, NULL);
    m_pcTable->AddRow("and brings you to a complete stop", 0, NULL);
    m_pcTable->AddRow("It even adjusts your Max speed to get you", 0, NULL);
    m_pcTable->AddRow("there quicker", 0, NULL);
    m_pcTable->AddRow("I toggles Intercept on and off", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Click Next to continue", 0, NULL);
}

// FUNCTION: 0x46cde0 ?ShowInterceptTest@CMentorText@@QAEXXZ
void CMentorText::ShowInterceptTest()
{
    m_dwTime = g_pTimer->GetNow();
    CMentorStopGoal* pcGoal = new CMentorStopGoal;
    pcGoal->SetShip(m_pcShip);
    pcGoal->SetRadius(10000.0f);
    pcGoal->SetMaxSpeed(0.0f);
    CVector vPos(30000.0f, 67000.0f, 50000.0f);
    pcGoal->SetPos(vPos);
    m_pcGoals->Add(pcGoal, true);
    m_iTest = 2;
    m_pcShip->GetUnk31c()->SetPos(30000.0f, 67000.0f, 50000.0f);
    m_pcShip->GetUnk31c()->SetUnk08(false);
    m_pcShip->GetUnk31c()->SetSpeed(30000.0f);
    m_pcShip->GetUnk31c()->SetUnk04(0.0f);
    m_pcShip->GetUnk31c()->SetActive(true, NULL);
    m_pcTitle->SetText("Testing Intercept");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Let's try that first test again. This time", 0, NULL);
    m_pcTable->AddRow("use Intercept mode", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Come and get me!", 0, NULL);
}

// FUNCTION: 0x46d090 ?ShowTargeting@CMentorText@@QAEXXZ
void CMentorText::ShowTargeting()
{
    ResetShips();
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Targeting");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("OK. Now you know how to fly- let's talk about", 0, NULL);
    m_pcTable->AddRow("ways to find your enemy!", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Click Next to continue", 0, NULL);
}

// FUNCTION: 0x46d170 ?ShowRadar@CMentorText@@QAEXXZ
void CMentorText::ShowRadar()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("How to use your RADAR");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Your RADAR is composed of three circles.", 0, NULL);
    m_pcTable->AddRow("The center circle is your forward 90 degree view.", 0, NULL);
    m_pcTable->AddRow("The right circle is the rear 90 degree view.", 0, NULL);
    m_pcTable->AddRow("The outer circle covers the other 180 degrees.", 0, NULL);
    m_pcTable->AddRow("Those different colored dots are various targets.", 0, NULL);
    m_pcTable->AddRow("Take a look at the target window marked '2'_", 0, NULL);
    m_pcTable->AddRow("As you can see- you are targeting me_ The fact", 0, NULL);
    m_pcTable->AddRow("that my name is backlit shows I am your >>>", 0, NULL);
}

// FUNCTION: 0x46d240 ?ShowRadar2@CMentorText@@QAEXXZ
void CMentorText::ShowRadar2()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("RADAR continued");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("primary target_ To the right of my name- you see", 0, NULL);
    m_pcTable->AddRow("a red letter 'H'; that means you currently ", 0, NULL);
    m_pcTable->AddRow("consider me hostile! Don't worry though- that is", 0, NULL);
    m_pcTable->AddRow("the default for all player units_ To cycle through", 0, NULL);
    m_pcTable->AddRow("all hostile targets- you can use 'h' or 'shift-h'_", 0, NULL);
    m_pcTable->AddRow("Go ahead and cycle them now. Looking at your", 0, NULL);
    m_pcTable->AddRow("RADAR you can see other hostile targets as red", 0, NULL);
    m_pcTable->AddRow("dots_ The other colored dots are other >>>", 0, NULL);
}

// FUNCTION: 0x46d310 ?ShowDispositions@CMentorText@@QAEXXZ
void CMentorText::ShowDispositions()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Dispositions");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("dispositions_ Disposition is the attitude you take", 0, NULL);
    m_pcTable->AddRow("towards a target_ The 5 main dispositions are:", 0, NULL);
    m_pcTable->AddRow("(H)ostile [red]- a(L)lied [green]- (N)eutral [white]-", 0, NULL);
    m_pcTable->AddRow("(F)riendly [blue]- and (U)nfriendly [yellow]_ The", 0, NULL);
    m_pcTable->AddRow("cycle key for each disposition is the letter in ()_", 0, NULL);
    m_pcTable->AddRow("Try cycling through each_ eg To cycle Neutrals use", 0, NULL);
    m_pcTable->AddRow("'n' and 'shift-n'_ You can also change a target's", 0, NULL);
    m_pcTable->AddRow("disposition_ Simply press <CTRL> and the >>>", 0, NULL);
}

// FUNCTION: 0x46d3e0 ?ShowDispositions2@CMentorText@@QAEXXZ
void CMentorText::ShowDispositions2()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Dispositions");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("letter of the disposition you want the target to", 0, NULL);
    m_pcTable->AddRow("become_ Note: Changing a disposition only changes", 0, NULL);
    m_pcTable->AddRow("what you see_ If you change another ship in the", 0, NULL);
    m_pcTable->AddRow("game from hostile to allied- that person will still", 0, NULL);
    m_pcTable->AddRow("see you has hostile_", 0, NULL);
    m_pcTable->AddRow("Using 'c' and 'shift-c' you can cycle which target", 0, NULL);
    m_pcTable->AddRow("window is primary_", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
}

// FUNCTION: 0x46d4b0 ?ShowGuns@CMentorText@@QAEXXZ
void CMentorText::ShowGuns()
{
    ResetShips();
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Guns");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Now I'll show you how to use your weapons_", 0, NULL);
    m_pcTable->AddRow("Use your Joystick trigger or SPACE to fire", 0, NULL);
    m_pcTable->AddRow("your guns and cannons_ Try that now_ Notice", 0, NULL);
    m_pcTable->AddRow("that while you fire the circles to your left", 0, NULL);
    m_pcTable->AddRow("change colors_ Each circle represents one of", 0, NULL);
    m_pcTable->AddRow("your guns or cannons_ When the circle turns", 0, NULL);
    m_pcTable->AddRow("red- it is overheated and you must wait before", 0, NULL);
    m_pcTable->AddRow("it will fire again_ >>>", 0, NULL);
}

// FUNCTION: 0x46d590 ?ShowMissiles@CMentorText@@QAEXXZ
void CMentorText::ShowMissiles()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Missiles");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Notice the small green text_ It tells you", 0, NULL);
    m_pcTable->AddRow("your current missile complement_ The top", 0, NULL);
    m_pcTable->AddRow("line shows what missile type will be fired_", 0, NULL);
    m_pcTable->AddRow("To cycle through them- use PERIOD_ To fire", 0, NULL);
    m_pcTable->AddRow("a missile either use Joystick button 2 or", 0, NULL);
    m_pcTable->AddRow("'M'_ The number under the name of your target", 0, NULL);
    m_pcTable->AddRow("shows the current missile lock_ The higher", 0, NULL);
    m_pcTable->AddRow("the lock- the better chance your >>>", 0, NULL);
}

// FUNCTION: 0x46d660 ?ShowMissiles2@CMentorText@@QAEXXZ
void CMentorText::ShowMissiles2()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Missiles Continued");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("missile will hit the target_ The missile lock", 0, NULL);
    m_pcTable->AddRow("is dependant of your distance- your target's", 0, NULL);
    m_pcTable->AddRow("ECM and your ECCM_ When you fire a missile- it", 0, NULL);
    m_pcTable->AddRow("will be fired at whatever target is set as your", 0, NULL);
    m_pcTable->AddRow("primary target_", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Click next to continue", 0, NULL);
}

// FUNCTION: 0x46d730 ?ShowLeading@CMentorText@@QAEXXZ
void CMentorText::ShowLeading()
{
    m_dwTime = g_pTimer->GetNow();
    SShipState* psSelf = &g_pGame->GetSelf()->m_sState;
    m_pcShip->GetUnk31c()->SetPos(psSelf->m_vPos.x + 1500.0f, psSelf->m_vPos.y + 700.0f, psSelf->m_vPos.z);
    m_pcShip->GetUnk31c()->SetUnk08(false);
    m_pcShip->GetUnk31c()->SetSpeed(1400.0f);
    m_pcShip->GetUnk31c()->SetUnk04(-15000.0f);
    m_pcShip->GetUnk31c()->SetActive(true, NULL);
    m_pcTitle->SetText("Leading your Target");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("I'm going to fly around- try to keep me in", 0, NULL);
    m_pcTable->AddRow("your sights_ Notice that while I am targeted-", 0, NULL);
    m_pcTable->AddRow("there is a diamond with a line drawn back to my", 0, NULL);
    m_pcTable->AddRow("ship_ This is a target's leading site_ To hit a", 0, NULL);
    m_pcTable->AddRow("target with your guns- put your center sight over", 0, NULL);
    m_pcTable->AddRow("the lead and fire_ Come on and try to shoot me!", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Click Next to continue", 0, NULL);
}

// FUNCTION: 0x46d890 ?ShowDamage@CMentorText@@QAEXXZ
void CMentorText::ShowDamage()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Observing Damage");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("The red bar over me shows you hit me_ If the bar", 0, NULL);
    m_pcTable->AddRow("were purple- it would mean someone else hit me_", 0, NULL);
    m_pcTable->AddRow("You can see the damage done to me in the graph", 0, NULL);
    m_pcTable->AddRow("in your target window_ The green line is my", 0, NULL);
    m_pcTable->AddRow("shield strength- and the red line is my internal", 0, NULL);
    m_pcTable->AddRow("damage_ If your ready to test your skills- I'll", 0, NULL);
    m_pcTable->AddRow("spawn a bot for you to spar with_", 0, NULL);
    m_pcTable->AddRow("Click Next to continue_", 0, NULL);
}

// FUNCTION: 0x46d960 ?ShowSparring@CMentorText@@QAEXPBD0@Z
void CMentorText::ShowSparring(const char* pcName, const char* pcType)
{
    m_dwTime = g_pTimer->GetNow();
    SShipState* psSelf = &g_pGame->GetSelf()->m_sState;
    g_pGame->SpawnMentor(pcName, pcType, psSelf->m_vPos.x, psSelf->m_vPos.y + 7000.0f, psSelf->m_vPos.z + 5000.0f);
    CMentorKillGoal* pcGoal = new CMentorKillGoal;
    pcGoal->m_pcName = pcName;
    m_pcGoals->Add(pcGoal, true);
    m_iTest = 3;
    if (pcType == "Vermok")
    {
        ResetShips();
        m_pcTitle->SetText("Sparring");
        m_pcTable->RemoveRows(0);
        m_pcTable->AddRow("I've spawned a Bot for you to practice with", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("Fly out and engage it. Try to destroy it", 0, NULL);
        m_pcTable->AddRow("before it gets you", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("Good Luck!", 0, NULL);
    }
}

// FUNCTION: 0x46dc30 ?ShowMoreComm@CMentorText@@QAEXXZ
void CMentorText::ShowMoreComm()
{
    ResetShips();
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("More Communications");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("While there has not been anyone to talk to_", 0, NULL);
    m_pcTable->AddRow("you can still see how it works_ Press the", 0, NULL);
    m_pcTable->AddRow("'insert' button- or click on the Comm window", 0, NULL);
    m_pcTable->AddRow("with your mouse to open it_ Then type normally", 0, NULL);
    m_pcTable->AddRow("and hit <ENTER> If you activate <Scroll Lock>-", 0, NULL);
    m_pcTable->AddRow("when you hit <ENTER> you will stay in Comm", 0, NULL);
    m_pcTable->AddRow("mode_ This is handy for long conversations_", 0, NULL);
    m_pcTable->AddRow("Click Next to continue", 0, NULL);
}

// near-miss: the exe reads the window's top again, where we know it is 0
// FUNCTION: 0x46dd10 ?ShowPrivateChat@CMentorText@@QAEXXZ
void CMentorText::ShowPrivateChat()
{
    m_dwTime = g_pTimer->GetNow();
    if (!m_pcChatWin)
    {
        m_pcChatWin = g_pScene->GetChatWin()->OpenPrivate("Private Chat", 1, NULL);
        m_pcChatWin->m_cTarget.AddUnk4c(0);
    }
    if (m_pcChatWin)
    {
        m_pcChatWin->Unfocus(true);
        if (!m_pcChatWin->m_rcWin.left && !m_pcChatWin->m_rcWin.top)
            m_pcChatWin->SetScreenPos(m_pcTable->m_sScreen.left,
                                      m_pcTable->m_sScreen.top - m_pcChatWin->m_rcWin.bottom + m_pcChatWin->m_rcWin.top - 19,
                                      true);
        CTargetFilter cTarget;
        cTarget.AddUnk4c(0);
        g_pScene->ShowChat(0, &cTarget, "Hello, If I were a real person you could reply to my private message.");
    }
    else
        m_pcChatWin->SetVisible(true);
    m_pcTitle->SetText("Private Chat");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("I've just sent you a private message_", 0, NULL);
    m_pcTable->AddRow("This message is echoed to the main Comm", 0, NULL);
    m_pcTable->AddRow("window- which is handy if you do not", 0, NULL);
    m_pcTable->AddRow("have a chat window open to the person", 0, NULL);
    m_pcTable->AddRow("sending the message_ To send a private", 0, NULL);
    m_pcTable->AddRow("message- double click on the name of the", 0, NULL);
    m_pcTable->AddRow("player in the user list_ You can use", 0, NULL);
    m_pcTable->AddRow("<DELETE> for the last person you >>>", 0, NULL);
}

// FUNCTION: 0x46df30 ?ShowPrivateChat2@CMentorText@@QAEXXZ
void CMentorText::ShowPrivateChat2()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Private Chat");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("sent a private message to_", 0, NULL);
    m_pcTable->AddRow("Finally- if someone just sent a message", 0, NULL);
    m_pcTable->AddRow("to you- you can use 'ctrl-delete' to", 0, NULL);
    m_pcTable->AddRow("pop up a message box to send them a ", 0, NULL);
    m_pcTable->AddRow("quick message_", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Click Next to continue", 0, NULL);
}

// FUNCTION: 0x46e000 ?ShowChangingShips@CMentorText@@QAEXXZ
void CMentorText::ShowChangingShips()
{
    ResetShips();
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Changing Ships");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("There are a variety of different fighters", 0, NULL);
    m_pcTable->AddRow("to fly in Ace of Angels_ To change to a", 0, NULL);
    m_pcTable->AddRow("different fighter- press 'ESC' to bring up", 0, NULL);
    m_pcTable->AddRow("the options menu_ Select a new fighter and", 0, NULL);
    m_pcTable->AddRow("press Commit_ Each fighter has its strengths", 0, NULL);
    m_pcTable->AddRow("and weaknesses_ Find the one that best suits", 0, NULL);
    m_pcTable->AddRow("your flying style_", 0, NULL);
    m_pcTable->AddRow("Click Next to Continue", 0, NULL);
}

// FUNCTION: 0x46e0e0 ?ShowKeys@CMentorText@@QAEXXZ
void CMentorText::ShowKeys()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Key Configuration");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("If you are unhappy with your Keyboard", 0, NULL);
    m_pcTable->AddRow("configuration- it can easily be changed_", 0, NULL);
    m_pcTable->AddRow("Press 'ESC' for the options menu and click", 0, NULL);
    m_pcTable->AddRow("on the Controls button_ This brings up a", 0, NULL);
    m_pcTable->AddRow("list of controls_ Click the action and type", 0, NULL);
    m_pcTable->AddRow("a new key followed by ENTER_ That control", 0, NULL);
    m_pcTable->AddRow("will now be changed_", 0, NULL);
    m_pcTable->AddRow("Click on Next to Continue.", 0, NULL);
}

// FUNCTION: 0x46e1b0 ?ShowMouseFlight@CMentorText@@QAEXXZ
void CMentorText::ShowMouseFlight()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Mouse Flight");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("If you prefer_ you can fly with your mouse_", 0, NULL);
    m_pcTable->AddRow("Press CTRL-M to toggle mouse flight mode_", 0, NULL);
    m_pcTable->AddRow("While in mouse flight you can hold SHIFT to", 0, NULL);
    m_pcTable->AddRow("bring back you mouse cursor for HUD management.", 0, NULL);
    m_pcTable->AddRow("Left Button fires guns- Right button fires", 0, NULL);
    m_pcTable->AddRow("missiles_", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("Click on Next to Continue.", 0, NULL);
}

// FUNCTION: 0x46e280 ?ShowThankYou@CMentorText@@QAEXXZ
void CMentorText::ShowThankYou()
{
    m_dwTime = g_pTimer->GetNow();
    m_pcTitle->SetText("Thank You");
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("Thanks for running through the tutorial_", 0, NULL);
    m_pcTable->AddRow("Please log onto Ace of Angels to fly with", 0, NULL);
    m_pcTable->AddRow("other players and test your new skills_", 0, NULL);
    m_pcTable->AddRow("If you ever need me- I'll be right here", 0, NULL);
    m_pcTable->AddRow("in Tutorial mode_ Also- you can check out", 0, NULL);
    m_pcTable->AddRow("the online flight manual at-", 0, NULL);
    m_pcTable->AddRow("www_aceofangels_com", 0, NULL);
    m_pcTable->AddRow("Good luck and happy hunting!", 0, NULL);
}

// FUNCTION: 0x46e350 ?OnGoalsReached@CMentorText@@QAEXXZ
void CMentorText::OnGoalsReached()
{
    m_dwTime = g_pTimer->GetNow();
    m_dwTime = g_pTimer->GetNow();
    m_pcTable->SetColumnColor(0, &SWinColor(0x8e, 0xc5, 0x82));
    switch (m_iTest)
    {
    case 1:
        m_pcTable->RemoveRows(0);
        m_pcTable->AddRow("Good Job! Let's Move On.", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("Click on Next to Continue.", 0, NULL);
        break;
    case 2:
        m_pcTable->RemoveRows(0);
        m_pcTable->AddRow("Wasn't that much easier?", 0, NULL);
        m_pcTable->AddRow("Intercept makes getting across", 0, NULL);
        m_pcTable->AddRow("large spaces an easy task_ It's", 0, NULL);
        m_pcTable->AddRow("also useful for getting to a ", 0, NULL);
        m_pcTable->AddRow("dogfight as quick as possible_", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("", 0, NULL);
        m_pcTable->AddRow("Click on Next to Continue.", 0, NULL);
        break;
    case 3:
        if (g_pTimer->m_dwNow - m_dwTime < 35000)
        {
            m_pcTable->RemoveRows(0);
            m_pcTable->AddRow("That was too easy.", 0, NULL);
            m_pcTable->AddRow("Let's try it again with a", 0, NULL);
            m_pcTable->AddRow("tougher opponent", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("Or Click on Next to Continue.", 0, NULL);
            ShowSparring("@ce", "Vrak Stat");
            m_iTest = 4;
        }
        else
        {
            m_pcTable->RemoveRows(0);
            m_pcTable->AddRow("Nice work! Let's Move On.", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("Click on Next to Continue-", 0, NULL);
            m_pcTable->AddRow("or Play to repeat.", 0, NULL);
        }
        break;
    case 4:
        if (g_pTimer->m_dwNow - m_dwTime < 15000)
        {
            m_pcTable->RemoveRows(0);
            m_pcTable->AddRow("Congratulations!", 0, NULL);
            m_pcTable->AddRow("It's not often that a novice", 0, NULL);
            m_pcTable->AddRow("can take care of two ships so", 0, NULL);
            m_pcTable->AddRow("quickly_", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("Or Click on Next to Continue.", 0, NULL);
        }
        else
        {
            m_pcTable->RemoveRows(0);
            m_pcTable->AddRow("That one was a little tougher.", 0, NULL);
            m_pcTable->AddRow("make sure to stay on your toes.", 0, NULL);
            m_pcTable->AddRow("Let's move on.", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("", 0, NULL);
            m_pcTable->AddRow("Click on Next to Continue.", 0, NULL);
        }
        break;
    }
}

// FUNCTION: 0x46e770 ?ShowHint@CMentorText@@QAEXXZ
void CMentorText::ShowHint()
{
    m_pcTable->SetColumnColor(0, &SWinColor(0xb6, 0x93, 0x64));
    m_pcTable->RemoveRows(0);
    m_pcTable->AddRow("If you are having trouble, click play to restart", 0, NULL);
    m_pcTable->AddRow("this lesson or next to skip to the next lesson.", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
    m_pcTable->AddRow("", 0, NULL);
}

// FUNCTION: 0x46e850 ?Update@CMentorText@@QAEXXZ
void CMentorText::Update()
{
    DWORD dwNow = g_pTimer->m_dwNow;
    DWORD dwElapsed = dwNow - m_dwTime;
    if (m_bHints && (dwElapsed > 60000 || dwElapsed > 120000))
    {
        m_dwTime = dwNow;
        ShowHint();
    }
    CPtrDNode<CMentorGoal>* pcNode = m_pcGoals->GetFirstNode();
    if (!pcNode)
        return;
    while (pcNode)
    {
        if (pcNode->m_pcItem->IsReached(g_pGame->GetSelf()))
        {
            delete pcNode;
            pcNode = m_pcGoals->GetFirstNode();
        }
        else
            pcNode = pcNode->GetNext();
    }
    if (!m_pcGoals->GetFirstNode())
        OnGoalsReached();
}

// Compiled from the headers in this file.
// FUNCTION: 0x46e8e0 ??_G?$CPtrDNode@VCMentorGoal@@@@UAEPAXI@Z
// FUNCTION: 0x46ea10 ?FindNode@?$CPtrDataList@VCMentorGoal@@@@QAEPAV?$CPtrDNode@VCMentorGoal@@@@PAVCMentorGoal@@@Z
// FUNCTION: 0x46ea30 ??0?$CPtrDNode@VCMentorGoal@@@@QAE@PAV?$CPtrDList@V?$CPtrDNode@VCMentorGoal@@@@@@PAVCMentorGoal@@PBK@Z
// FUNCTION: 0x46eae0 ?SetPos@CMentorStopGoal@@QAEXVCVector@@@Z
