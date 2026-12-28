// What an AI script can do: Sends a text to players (0x4E0580-0x4E09BF).
// The file name is a guess.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include <math.h>
#include "AIActions.hpp"
#include "ClientComm.h"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

// FUNCTION: AOA_2_8_0 0x4E0580
// ??0CActionEmit@@QAE@XZ
CActionEmit::CActionEmit() {
  m_pcString = NULL;
  m_iEmitType = 0;
}

// FUNCTION: AOA_2_8_0 0x4E05C0
// ??1CActionEmit@@UAE@XZ
CActionEmit::~CActionEmit() { SAFE_DELETE(m_pcString); }

// FUNCTION: AOA_2_8_0 0x4E0630
// ?SetStringToEmit@CActionEmit@@QAEXPBD@Z
void CActionEmit::SetStringToEmit(const char* pcStr) {
  if (!pcStr) {
    g_cLog.Printf("PANIC ::SetStringToEmit buf NULL");
    return;
  }
  SAFE_DELETE(m_pcString);
  m_pcString = new char[strlen(pcStr) + 1u];
  strcpy(m_pcString, pcStr);
}

// Sends player iSelf a text that comes from object dwFromId.
static inline void Tell(int iSelf, DWORD dwFromId, CStr& rcText) {
  g_pcComm->SendDirectMessage(iSelf, dwFromId, 0u, &rcText);
}

// FUNCTION: AOA_2_8_0 0x4E06B0
// ?DoAction@CActionEmit@@UAEXPAVCObjectAI@@@Z
void CActionEmit::DoAction(CObjectAI* pcObjAI) {
  if (!m_pcString) {
    g_cLog.Printf("WARNING CActionEmit::DoAction null String");
    return;
  }
  if (!pcObjAI) {
    g_cLog.Printf("WARNING CActionEmit::DoAction null pcObjAI");
    return;
  }
  CGameShip* pcObj = pcObjAI->m_pcObjControlling;
  if (!pcObj) {
    g_cLog.Printf("WARNING CActionEmit::DoAction null O");
    return;
  }
  for (int i = 1; i < g_pcWorld->m_ucMaxPlayers; i++) {
    CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
    switch (m_iEmitType) {
      case EMIT_HOSTILE:
      case EMIT_FRIEND:
      case EMIT_UNFRIENDLY:
      case EMIT_ALLIED:
      case EMIT_NEUTRAL:
        break;
      case EMIT_TEAM:
        if (pcObj->GetTeam() == pcSelf->m_pcTeam)
          Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
        break;
      case EMIT_NOT_TEAM:
        if (pcObj->GetTeam() != pcSelf->GetTeam())
          Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
        break;
      case EMIT_ARENA:
        Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
        break;
      case EMIT_LAST_ATTACKED:
        if (pcObjAI->m_pcTarget && pcObjAI->m_pcTarget == pcSelf)
          Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
        break;
      default:
        g_cLog.Printf("CActionEmit::DoAction unhandled emit type [%d]",
                      m_iEmitType);
        break;
    }
  }
}

// Compiled from the headers.
// SYNTHETIC: AOA_2_8_0 0x4E05A0
// ??_GCActionEmit@@UAEPAXI@Z
