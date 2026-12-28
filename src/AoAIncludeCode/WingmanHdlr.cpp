// The wingmen's orders (0x4C8B90-0x4C8E61 of build 2.9.2; the file's name is
// ours).

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AIScript.hpp"
#include "AoAGame.h"
#include "ClientComm.h"
#include "TerrainNames.hpp"
#include "WingmanAI.hpp"
#include "WingmanHdlr.hpp"

// FUNCTION: AOA_2_9_2 0x4C8B90
// ??1CUnusedBuffer@@QAE@XZ
CUnusedBuffer::~CUnusedBuffer() { delete m_pbBuffer; }

// FUNCTION: AOA_2_9_2 0x4C8BA0
// ??0CWingmanHdlr@@QAE@XZ
CWingmanHdlr::CWingmanHdlr() {}

// Empty in the original, folded with 0x4010F0.
CWingmanHdlr::~CWingmanHdlr() {}

// FUNCTION: AOA_2_9_2 0x4C8BB0
// ?ProcessWingCommand@CWingmanHdlr@@QAEXPAVCGameShip@@HK@Z
void CWingmanHdlr::ProcessWingCommand(CGameShip* pcLeader, int iCommand,
                                      DWORD dwTarget) {
  if (!pcLeader) return;
  if (!g_pcWorld->IsServer()) {
    g_cLog.Printf(
        "CWingmanHdlr::ProcessWingCommand passing upstream [%s][%d][0x%08X]",
        pcLeader->GetName(), iCommand, dwTarget);
    g_pcComm->SendWingCommand(iCommand, 0u, dwTarget);
    return;
  }
  g_cLog.Printf(
      "CWingmanHdlr::ProcessWingCommand processing command [%s][%d][0x%08X]",
      pcLeader->GetName(), iCommand, dwTarget);
  CGameShip* pcTarget = g_pcWorld->FindShipByNetId(dwTarget);
  if (pcTarget)
    g_cLog.Printf("Found Target [%s]", pcTarget->GetName());
  else
    g_cLog.Printf("did not find target");
  for (int i = 0; i < g_pcWorld->GetShipCount(); i++) {
    CGameShip* pcShip = g_pcWorld->GetShip(i);
    if (pcShip && pcShip->m_bActive && pcShip->m_pcOwner == pcLeader) {
      if (g_pcWorld->GetAIScripts()->FindParams(pcShip) &&
          g_pcWorld->GetAIScripts()->FindAI(pcShip)->GetKind() == AI_WINGMAN) {
        CWingmanAI* pcAI =
            (CWingmanAI*)g_pcWorld->GetAIScripts()->FindAI(pcShip);
        SWingOrder sCommand;
        memset(&sCommand, 0, sizeof(sCommand));
        sCommand.m_iCommand = iCommand;
        sCommand.m_pcTarget = pcTarget;
        pcAI->ProcessCommand(&sCommand);
      }
    }
  }
}
