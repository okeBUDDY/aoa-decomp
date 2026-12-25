// CHitLog: the hits that the HUD shows (0x495c00-0x495ca2). Its log text calls it
// CPerceivedDamage; the original file name is not known.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../AoAClientCode/AoAGame.h"

// FUNCTION: 0x495c00 ?Clear@CHitLog@@QAEXXZ
void CHitLog::Clear()
{
    m_dwCount = 0;
    for (int i = 0; i < HITLOG_MAX; i++)
        m_adwNetIds[i] = 0;
}

// FUNCTION: 0x495c20 ?Add@CHitLog@@QAEXKK@Z
void CHitLog::Add(DWORD dwNetId, DWORD dwSystemId)
{
    char cGun = (char)dwSystemId;
    for (DWORD i = 0; i < m_dwCount; i++)
    {
        if (m_adwNetIds[i] == dwNetId && m_acGuns[i] == cGun)
        {
            m_abHits[i]++;
            return;
        }
    }
    if (m_dwCount >= HITLOG_MAX)
    {
        g_cLog.Printf("CPerceivedDamage::AddEntry : too many entries? no way");
        return;
    }
    m_adwNetIds[m_dwCount] = dwNetId;
    m_acGuns[m_dwCount] = cGun;
    m_abHits[m_dwCount] = 1;
    m_dwCount++;
}
