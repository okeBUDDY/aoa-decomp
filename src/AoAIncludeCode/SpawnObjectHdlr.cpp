// CSpawnObjectHdlr: the objects that a mission's spawners put out from time to
// time (0x4c49d0-0x4c4c88). The class name is from its log text; the original
// file name is not known.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/Random.hpp"
#include "../UtilCode/Timer.hpp"
#include "../AoAClientCode/AoAGame.h"

extern CRandom* g_pRandom;         // 0x5e34ec
extern CTimer* g_pTimer;           // 0x5e350c

// FUNCTION: 0x4c49d0 ??0CSpawnObjectHdlr@@QAE@XZ
CSpawnObjectHdlr::CSpawnObjectHdlr()
{
    m_pcFirst = NULL;
}

// Only the first object of each spawner is freed, in the original too.
// FUNCTION: 0x4c49e0 ?RemoveAll@CSpawnObjectHdlr@@QAEXXZ
void CSpawnObjectHdlr::RemoveAll()
{
    while (m_pcFirst)
    {
        SSpawner* pcNext = m_pcFirst->m_pcNext;
        delete m_pcFirst;
        m_pcFirst = pcNext;
    }
}

// FUNCTION: 0x4c4a20 ?Add@CSpawnObjectHdlr@@QAEXPAVCGameShip@@PBD1KKKK@Z
void CSpawnObjectHdlr::Add(CGameShip* pcSpawner, const char* pcName, const char* pcType, DWORD dwUnk44,
                           DWORD dwUnk48, DWORD dwUnk4c, DWORD dwInterval)
{
    SSpawner* psSpawner = NULL;
    if (pcSpawner)
        psSpawner = Find(pcSpawner);
    if (!psSpawner)
    {
        psSpawner = new SSpawner;
        psSpawner->m_pcShip = pcSpawner;
        psSpawner->m_dwInterval = dwInterval;
        psSpawner->m_dwNextTime = g_pTimer->GetNow() +
            g_pRandom->RandRange(dwInterval - dwInterval / 4, dwInterval + dwInterval / 4);
        psSpawner->m_pcNext = m_pcFirst;
        m_pcFirst = psSpawner;
    }
    SSpawnedObject* psObject = new SSpawnedObject;
    strcpy(psObject->m_acName, pcName);
    strcpy(psObject->m_acType, pcType);
    psObject->m_dwUnk44 = dwUnk44;
    psObject->m_dwUnk48 = dwUnk48;
    psObject->m_dwUnk4c = dwUnk4c;
    psObject->m_pcNext = psSpawner->m_pcObjects;
    psSpawner->m_pcObjects = psObject;
}

// FUNCTION: 0x4c4c40 ?ClearSpawnedObject@CSpawnObjectHdlr@@QAEXPAVCGameShip@@@Z
void CSpawnObjectHdlr::ClearSpawnedObject(CGameShip* pcShip)
{
    for (SSpawner* psSpawner = m_pcFirst; psSpawner; psSpawner = psSpawner->m_pcNext)
    {
        if (psSpawner->m_pcShip != pcShip)
        {
            for (SSpawnedObject* psObject = psSpawner->m_pcObjects; psObject; psObject = psObject->m_pcNext)
                if (psObject->m_pcShip == pcShip)
                    psObject->m_pcShip = NULL;
        }
        else
        {
            g_cLog.Printf("PANIC CSpawnObjectHdlr::ClearSpawnedObject unhandled!");
        }
    }
}
