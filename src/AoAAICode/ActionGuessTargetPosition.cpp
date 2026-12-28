// What an AI script can do: Aims beside the target (0x4E09C0-0x4E0C5F).
// The file name is a guess.
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // its operator delete throws nothing
#endif
#include <math.h>
#include "AIActions.hpp"
#include "ClientComm.h"
#include "GfxObj.hpp"
#include "Random.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

extern CRandom* g_pcRandom;  // 0x5E34EC

// FUNCTION: AOA_2_8_0 0x4E09C0
// ??0CActionGuessTargetPosition@@QAE@XZ
CActionGuessTargetPosition::CActionGuessTargetPosition() {
  m_iUnusedAccuracy = 0;
  m_iMissBy = MISS_BY_ECM;
  m_fLastAccuracy = 0;
}

// FUNCTION: AOA_2_8_0 0x4E09F0
// ?DoAction@CActionGuessTargetPosition@@UAEXPAVCObjectAI@@@Z
void CActionGuessTargetPosition::DoAction(CObjectAI* pcObjAI) {
  if (!g_pcWorld->m_bServer) return;
  if (!pcObjAI) {
    g_cLog.Printf("WARNING CActionGuessTargetPosition::DoAction null pcObjAI");
    return;
  }
  if (!pcObjAI->m_pcObjControlling) {
    g_cLog.Printf(
        "WARNING CActionGuessTargetPosition::DoAction [%s] null Object "
        "Controlling",
        pcObjAI->m_szName);
    return;
  }
  if (!pcObjAI->m_pcTarget) {
    g_cLog.Printf(
        "WARNING CActionGuessTargetPosition::DoAction [%s] null Target "
        "Controlling",
        pcObjAI->m_szName);
    return;
  }
  float fMiss = 1.0f - pcObjAI->GetAccuracy();
  float fRange = g_pcWorld->m_fGuessRange;
  if (m_iMissBy == MISS_BY_RANDOM) fMiss = 1.0f;
  float fX = g_pcRandom->RandUpTo(fRange) * fMiss;
  float fY = g_pcRandom->RandUpTo(fRange) * fMiss;
  float fZ = g_pcRandom->RandUpTo(fRange) * fMiss;
  m_fLastAccuracy = pcObjAI->GetAccuracy();
  if (g_pcRandom->RandBit()) fX = -fX;
  if (g_pcRandom->RandBit()) fY = -fY;
  if (g_pcRandom->RandBit()) fZ = -fZ;
  pcObjAI->SetGuess(fX, fY, fZ);
}

// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x4E09E0
// ??1CActionGuessTargetPosition@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4E3850
// ??_GCActionGuessTargetPosition@@UAEPAXI@Z
