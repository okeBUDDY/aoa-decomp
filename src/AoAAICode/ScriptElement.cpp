// A ship that only does what its script says, and an ELEMENT block of an AI
// script (0x4E3B10-0x4E3B20, original directory D:\dv\aoa\src\AoAAICode; the
// file name is a guess).
#include "AIScript.hpp"
#include "ObjectAI.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#if AOA_VERSION >= AOA_2_8_2
// GUESS: not in the exe, the linker dropped it. Known from: the text, which
// stands in front of those of this file, though its only user is in
// FighterAI.cpp. Build 2.7.1 has another fighter AI in this place (0x54FE30 to
// 0x5515EF there), whose OnObjDamaged (0x551370) ends like this. Made up: that
// the rest of it is missing here.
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

// GUESS: not in the exe, the linker dropped it. Known from: the number 0.86,
// the part of the speed that the AIs want, stands in front of those of
// TimeEvent.cpp. Made up: the rest.
float GetWantedSpeed(float fCruiseSpeed) {
  return fCruiseSpeed * AI_SPEED_PART;
}

// Folded with 0x448020 in the exe.
SScriptElement::~SScriptElement() {}
