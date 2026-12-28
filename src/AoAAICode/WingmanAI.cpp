// The wingman's AI (0x4E9A30-0x4EA097 of build 2.9.2; the file's name is ours).
#include <new>  // its operator delete throws nothing

#include "AoAGame.h"
#include "ClientComm.h"
#include "TerrainNames.hpp"

#include "AutoPilot.hpp"
#include "ObjectAI.hpp"
#include "Random.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#include "WingmanAI.hpp"

extern CRandom* g_pcRandom;  // 0x5E34EC of build 2.8.0

#define FULL_SPEED 30000u     // of the ship's limits
#define PILOT_SPEED 64000.0f  // the most the auto pilot may fly
#define FORMATION_SPREAD 999  // how far off its leader it may fly
#define FULL_LOCK 100.0f      // percent
#define WINGMAN_MISSILE "Type II 1.1"
#define ANSWER_LEN 256u

// FUNCTION: AOA_2_9_2 0x4E9A30
// ?ProcessCommand@CWingmanAI@@QAEXPAUSWingOrder@@@Z
void CWingmanAI::ProcessCommand(SWingOrder* psCommand) {
  if (!m_pcObjControlling) return;
  g_cLog.Printf(
      "command recieved! [%s] [%d][%s]", m_pcObjControlling->GetName(),
      psCommand->m_iCommand,
      psCommand->m_pcTarget ? psCommand->m_pcTarget->GetName() : "NULL");
  AnswerCommand(psCommand->m_iCommand, m_iFlightMode);
  switch (psCommand->m_iCommand) {
    case WINGCMD_FORM_UP: {
      m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FIRE;
      m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed = FULL_SPEED;
      m_iFlightMode = FLIGHTMODE_FORMATION;
      int iX = g_pcRandom->RandRange(-FORMATION_SPREAD, FORMATION_SPREAD);
      int iY = g_pcRandom->RandRange(-FORMATION_SPREAD, FORMATION_SPREAD);
      int iZ = g_pcRandom->RandRange(-FORMATION_SPREAD, FORMATION_SPREAD);
      m_pcObjControlling->GetAutoPilot()->m_vOffset.Set(iX, iY, iZ);
      m_pcObjControlling->GetAutoPilot()->SetActive(true, NULL);
      m_pcGuarded = NULL;
      m_pcTarget = NULL;
      break;
    }
    case WINGCMD_ATTACK_TARGET:
      m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed = FULL_SPEED;
      m_pcObjControlling->GetAutoPilot()->SetSpeed(PILOT_SPEED);
      m_pcObjControlling->GetAutoPilot()->SetRollLikeTarget(false);
      m_iFlightMode = FLIGHTMODE_ATTACK;
      m_pcTarget = psCommand->m_pcTarget;
      m_pcGuarded = NULL;
      break;
    case WINGCMD_ESCORT_TARGET:
      m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FIRE;
      m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed = FULL_SPEED;
      m_pcObjControlling->GetAutoPilot()->SetSpeed(PILOT_SPEED);
      m_pcObjControlling->GetAutoPilot()->SetRollLikeTarget(true);
      m_iFlightMode = FLIGHTMODE_GUARD;
      m_pcTarget = NULL;
      m_pcGuarded = psCommand->m_pcTarget;
      break;
    case WINGCMD_FIRE_MISSILES:
      if (m_iMissiles && m_pcTarget) {
        SFireMissile sFire;
        memset(&sFire, 0, sizeof(sFire));
        sFire.m_fLock = FULL_LOCK;
        sFire.m_dwTarget = m_pcTarget->GetNetId();
        sFire.m_dwOwner = m_pcObjControlling->GetNetId();
        sFire.m_iCount = 1;
        strcpy(sFire.m_szVesselName, WINGMAN_MISSILE);
        m_iMissiles--;
        g_pcComm->FireMissile(&sFire);
      }
      break;
    case WINGCMD_PATROL:
      m_pcObjControlling->m_sState.m_dwControls &= ~CONTROL_FIRE;
      m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed = FULL_SPEED;
      m_pcObjControlling->GetAutoPilot()->SetSpeed(PILOT_SPEED);
      m_iFlightMode = FLIGHTMODE_PATROL;
      m_pcGuarded = NULL;
      m_pcTarget = NULL;
      break;
    default:
      m_pcObjControlling->m_sState.m_sLimits.m_usMaxSpeed = FULL_SPEED;
      m_iFlightMode = FLIGHTMODE_FORMATION;
      m_pcGuarded = NULL;
      m_pcTarget = NULL;
      g_cLog.Printf("CWingmanAI Unhandled Flight Mode, Formation Assumed");
      break;
  }
}

inline void CWingmanAI::TellLeader(const char* pcText) {
  g_pcComm->SystemMessage(pcText, (BYTE)m_pcLeader->m_dwNetId);
}

// FUNCTION: AOA_2_9_2 0x4E9D70
// ?AnswerCommand@CWingmanAI@@QAEXHH@Z
void CWingmanAI::AnswerCommand(int iCommand, int iFlightMode) {
  if (!m_pcLeader) return;
  CStr cText(ANSWER_LEN);
  cText.Format("%s> ", m_pcObjControlling->GetName());
  switch (iCommand) {
    case WINGCMD_FORM_UP:
      cText += "Forming up!";
      break;
    case WINGCMD_ATTACK_TARGET:
      cText += "won't know what hit 'em!";
      break;
    case WINGCMD_ESCORT_TARGET:
      cText += "I'll guard with my life!";
      break;
    case WINGCMD_PATROL:
      cText += "Patrol? Sounds like Jolly forgot to tell me something!";
      break;
    case WINGCMD_FIRE_MISSILES:
      cText += "I'll try!";
      break;
    default:
      cText += "Aye aye, sir!";
      break;
  }
  TellLeader(cText.Str());
}
