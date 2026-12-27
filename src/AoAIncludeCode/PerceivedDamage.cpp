// CPerceivedDamage: the hits that the HUD shows (0x495c00-0x495ca2).
// The original file name is not known.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAGame.h"

// FUNCTION: AOA_2_8_0 0x495c00
// ?Clear@CPerceivedDamage@@QAEXXZ
void CPerceivedDamage::Clear()
{
    m_dwCount = 0;
    for (int i = 0; i < HITLOG_MAX; i++)
        m_adwNetIds[i] = 0;
}

// FUNCTION: AOA_2_8_0 0x495c20
// ?AddEntry@CPerceivedDamage@@QAEXKD@Z
void CPerceivedDamage::AddEntry(DWORD dwNetId, char cGun)
{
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
