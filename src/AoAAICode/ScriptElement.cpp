// A ship that only does what its script says, and an ELEMENT block of an AI
// script (0x4E3B10-0x4E3B20, original directory D:\dv\aoa\src\AoAAICode; the
// file name is a guess).
#include "AIScript.hpp"
#include "AoAGame.h"
#include "GunSystemData.hpp"
#include "ObjectAI.hpp"
#if AOA_VERSION < AOA_2_8_2
#include "Random.hpp"
#endif
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#define RATE_PART 0.5f     // of the rate at which a gun may fire for good
#define MISS_DISTANCE 500  // how far off it aims to miss

// GUESS: not in the exe, the linker dropped the whole class. Known from: the
// number 0.86 stands in front of those of TimeEvent.cpp. Build 2.7.1 has
// another fighter AI in this place (0x54FE30 to 0x5515EF there), and the text
// is that of its only function with this number (0x550F90), but it goes through
// the guns as CRobotAI::TickAttack does since 2.8.0. From 2.8.2 on this file
// has no Random.hpp, whose static variable would move all of .bss behind it, so
// the part for bMiss is left out there. Made up: the names.
class COldFighterAI : public CObjectAI {
 public:
  void AimGuns(bool bMiss);
};

// Turns the ship so that its guns hit the target, or miss it by a little.
void COldFighterAI::AimGuns(bool bMiss) {
  CVector vMiss(0.0f, 0.0f, 0.0f);
  float fSpeeds = 0.0f;
  float fGuns = 0.0f;
  m_pcObjControlling->m_bSequentialFire = true;
  CSceneObj* pcSystems = m_pcObjControlling->m_pcSceneObj;
  CGunSystemData* pcGun = (CGunSystemData*)pcSystems->Get(ceSystemGun);
  while (pcGun) {
    fSpeeds += pcGun->m_usMuzzleSpeed;
    fGuns += 1.0f;
    pcGun->SetRate(pcGun->m_fMaxChargePerSec / pcGun->m_fMaxCharge * RATE_PART);
    pcGun = (CGunSystemData*)pcSystems->GetNext();
  }
  if (fGuns != 0.0f) fSpeeds /= fGuns;
#if AOA_VERSION < AOA_2_8_2
  if (bMiss) {
    vMiss.x = (float)g_pcRandom->RandRange(-MISS_DISTANCE, MISS_DISTANCE);
    vMiss.y = (float)g_pcRandom->RandRange(-MISS_DISTANCE, MISS_DISTANCE);
    vMiss.z = (float)g_pcRandom->RandRange(-MISS_DISTANCE, MISS_DISTANCE);
  }
#endif
  SAimPoint sPoint;
  sPoint.m_vPos.x = vMiss.x + m_pcTarget->m_sState.m_vPos.x;
  sPoint.m_vPos.y = vMiss.y + m_pcTarget->m_sState.m_vPos.y;
  sPoint.m_vPos.z = vMiss.z + m_pcTarget->m_sState.m_vPos.z;
  sPoint.m_vVelocity = m_pcTarget->m_sState.m_vTargetVelocity;
  TurnTo(&sPoint, 1.0f, fSpeeds * AI_SPEED_PART);
  m_pcObjControlling->m_sState.m_dwControls |= CONTROL_HOLD;
}

#if AOA_VERSION >= AOA_2_8_2
// GUESS: not in the exe, the linker dropped it. Known from: the text, which
// stands in front of those of this file, though its only user is in
// FighterAI.cpp. The other fighter AI of build 2.7.1 has an OnObjDamaged
// (0x551370) that ends like this. Made up: that the rest of it is missing here;
// it takes random numbers, and this file has no Random.hpp (see above).
void WarnDamageMode() { g_cLog.Printf("Unhandled case in OnObjDamaged"); }
#endif

// FUNCTION: AOA_2_8_0 0x4E3B10
// ?DoTick@CScriptedAI@@UAEXXZ
void CScriptedAI::DoTick() { CObjectAI::DoTick(); }

// FUNCTION: AOA_2_8_0 0x4E3B20
// ??0SScriptElement@@QAE@XZ
SScriptElement::SScriptElement() {
  m_psNext = NULL;
  m_iNumber = 0;
  m_dwTeam = 0u;
  m_vStart.x = 0.0f;
  m_vStart.y = 0.0f;
  m_vStart.z = 0.0f;
  m_vVelocity.x = 0.0f;
  m_vVelocity.y = 0.0f;
  m_vVelocity.z = 0.0f;
  m_aafOrient[0][0] = 1.0f;
  m_aafOrient[0][1] = 0.0f;
  m_aafOrient[0][2] = 0.0f;
  m_aafOrient[1][0] = 0.0f;
  m_aafOrient[1][1] = 1.0f;
  m_aafOrient[1][2] = 0.0f;
  m_aafOrient[2][0] = 0.0f;
  m_aafOrient[2][1] = 0.0f;
  m_aafOrient[2][2] = 1.0f;
  strcpy(m_szOdbFile, OBJECT_DATABASE_FILE);
  strcpy(m_szRecord, "---");
  strcpy(m_szAIFile, "Scripts.aoa");
  strcpy(m_szAIRecord, "---");
  strcpy(m_szName, "---");
  strcpy(m_szUnusedText, "---");
}

// Folded with 0x448020 in the exe.
SScriptElement::~SScriptElement() {}
