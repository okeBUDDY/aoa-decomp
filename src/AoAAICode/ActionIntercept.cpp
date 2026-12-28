// What an AI script can do: Flies to a waypoint or an object
// (0x4E0C60-0x4E0D6F).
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

// FUNCTION: AOA_2_8_0 0x4E0C60
// ??0CActionIntercept@@QAE@XZ
CActionIntercept::CActionIntercept() {}

// FUNCTION: AOA_2_8_0 0x4E0D00
// ?DoAction@CActionIntercept@@UAEXPAVCObjectAI@@@Z
void CActionIntercept::DoAction(CObjectAI* pcObjAI) {
  if (!pcObjAI) {
    g_cLog.Printf("WARNING CActionIntercept::DoAction null pcObjAI");
    return;
  }
  CGameShip* pcTarget = g_pcWorld->FindObjectByName(m_sWaypoint.m_cName.Str());
  if (pcTarget)
#if AOA_VERSION >= AOA_2_9_2
    pcObjAI->InitInterceptAI(pcTarget, 0);
#else
    pcObjAI->InitInterceptAI(pcTarget);
#endif
  else
    pcObjAI->InitInterceptAI(m_fSpeed, m_dwDelay, m_fInterceptUnused,
                             &m_sWaypoint);
}

// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x4E0CA0
// ??1CActionIntercept@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4E0C80
// ??_GCActionIntercept@@UAEPAXI@Z
