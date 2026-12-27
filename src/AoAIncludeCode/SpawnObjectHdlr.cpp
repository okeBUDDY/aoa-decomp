// CSpawnObjectHdlr: the objects that a mission's spawners put out from time to
// time (0x4C49D0-0x4C4C88). The class name is from its log text; the original
// file name is not known.
#include "AoAGame.h"
#include "Random.hpp"
#include "Str.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"

#define INTERVAL_SPREAD_PART 4u  // the first wait varies by this part of it

extern CRandom* g_pcRandom;  // 0x5E34EC
extern CTimer* g_pcTime;     // 0x5E350C

// FUNCTION: AOA_2_8_0 0x4C49D0
// ??0CSpawnObjectHdlr@@QAE@XZ
CSpawnObjectHdlr::CSpawnObjectHdlr() { m_pcFirst = NULL; }

// Only the first object of each spawner is freed, in the original too.
// FUNCTION: AOA_2_8_0 0x4C49E0
// ?RemoveAll@CSpawnObjectHdlr@@QAEXXZ
void CSpawnObjectHdlr::RemoveAll() {
  while (m_pcFirst) {
    SSpawner* pcNext = m_pcFirst->m_pcNext;
    delete m_pcFirst;
    m_pcFirst = pcNext;
  }
}

// FUNCTION: AOA_2_8_0 0x4C4A20
// ?Add@CSpawnObjectHdlr@@QAEXPAVCGameShip@@PBD1MMMK@Z
void CSpawnObjectHdlr::Add(CGameShip* pcSpawner, const char* pcName,
                           const char* pcType, float fX, float fY, float fZ,
                           DWORD dwInterval) {
  SSpawner* psSpawner = NULL;
  if (pcSpawner) psSpawner = Find(pcSpawner);
  if (!psSpawner) {
    psSpawner = new SSpawner;
    psSpawner->m_pcShip = pcSpawner;
    psSpawner->m_dwInterval = dwInterval;
    psSpawner->m_dwNextTime =
        g_pcTime->GetNow() +
        g_pcRandom->RandRange(dwInterval - dwInterval / INTERVAL_SPREAD_PART,
                              dwInterval + dwInterval / INTERVAL_SPREAD_PART);
    psSpawner->m_pcNext = m_pcFirst;
    m_pcFirst = psSpawner;
  }
  SSpawnedObject* psObject = new SSpawnedObject;
  strcpy(psObject->m_acName, pcName);
  strcpy(psObject->m_acType, pcType);
  psObject->m_fX = fX;
  psObject->m_fY = fY;
  psObject->m_fZ = fZ;
  psObject->m_pcNext = psSpawner->m_pcObjects;
  psSpawner->m_pcObjects = psObject;
}

// FUNCTION: AOA_2_8_0 0x4C4C40
// ?ClearSpawnedObject@CSpawnObjectHdlr@@QAEXPAVCGameShip@@@Z
void CSpawnObjectHdlr::ClearSpawnedObject(CGameShip* pcShip) {
  for (SSpawner* psSpawner = m_pcFirst; psSpawner;
       psSpawner = psSpawner->m_pcNext) {
    if (psSpawner->m_pcShip != pcShip) {
      for (SSpawnedObject* psObject = psSpawner->m_pcObjects; psObject;
           psObject = psObject->m_pcNext)
        if (psObject->m_pcShip == pcShip) psObject->m_pcShip = NULL;
    } else {
      g_cLog.Printf("PANIC CSpawnObjectHdlr::ClearSpawnedObject unhandled!");
    }
  }
}
