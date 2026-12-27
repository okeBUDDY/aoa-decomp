// CDeathStats: the players' scores (0x495cb0-0x495eb7). Its log text calls it
// CScoreHdlr; the original file name is not known.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAGame.h"
#include "Compress.hpp"

// FUNCTION: AOA_2_8_0 0x495cb0
// ??0CDeathStats@@QAE@MMM@Z
CDeathStats::CDeathStats(float fRating1, float fRating2, float fRating3)
{
    m_pcCrc = new CCrc;
    m_afRating[0] = fRating1;
    m_afRating[1] = fRating2;
    m_afRating[2] = fRating3;
    if (!m_pcCrc)
        g_cLog.Printf("FATAL ERROR ::CScoreHdlr CRC creation failed");
}

// FUNCTION: AOA_2_8_0 0x495cf0
// ??1CDeathStats@@QAE@XZ
CDeathStats::~CDeathStats()
{
    if (m_pcCrc)
    {
        delete m_pcCrc;
        m_pcCrc = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x495d10
// ?GetChecksum@CDeathStats@@QAEGPAVCGamePlayer@@@Z
WORD CDeathStats::GetChecksum(CGamePlayer* psPlayer)
{
    if (!psPlayer)
    {
        g_cLog.Printf("WARNING ::GetChecksum passed a NULL psPlayer");
        return 0;
    }
    WORD wCrc = CalcCrc16((BYTE*)&psPlayer->m_iKills, sizeof(psPlayer->m_iKills), 0);
    wCrc = CalcCrc16((BYTE*)&psPlayer->m_iDeaths, sizeof(psPlayer->m_iDeaths), wCrc);
    wCrc = CalcCrc16((BYTE*)&psPlayer->m_lScore, sizeof(psPlayer->m_lScore), wCrc);
    return CalcCrc16((BYTE*)&psPlayer->m_fRating, sizeof(psPlayer->m_fRating), wCrc);
}

// FUNCTION: AOA_2_8_0 0x495d80
// ?GetStats@CDeathStats@@QAEXPAVCGamePlayer@@PAUSShotStats@@@Z
void CDeathStats::GetStats(CGamePlayer* psPlayer, SShotStats* psStats)
{
    memset(psStats, 0, sizeof(*psStats));
    if (!psPlayer)
    {
        g_cLog.Printf("WARNING ::GetStats Was passed a NULL psPlayer");
        return;
    }
    if (!psStats)
    {
        g_cLog.Printf("WARNING ::GetStats Was passed a NULL psStats");
        return;
    }
    psStats->m_fRating = psPlayer->m_fRating;
    psStats->m_dwShotsFired = psPlayer->m_dwUnk3c;
    psStats->m_dwShotsHit = psPlayer->m_dwUnk40;
    psStats->m_wUnk14 = psPlayer->m_wUnk44;
    psStats->m_dwUnk18 = psPlayer->m_dwUnk46;
    psStats->m_dwUnk1c = psPlayer->m_dwUnk4a;
    psStats->m_lScore = psPlayer->m_lScore;
    psStats->m_sKills = (short)psPlayer->m_iKills;
    psStats->m_sDeaths = (short)psPlayer->m_iDeaths;
    psStats->m_lScore = psPlayer->m_lScore;
    psStats->m_bValid = true;
    psStats->m_bUnk21 = true;
}

// FUNCTION: AOA_2_8_0 0x495e20
// ?SetStats@CDeathStats@@QAEXUSShotStats@@PAVCGamePlayer@@@Z
void CDeathStats::SetStats(SShotStats sStats, CGamePlayer* psPlayer)
{
    if (!psPlayer)
    {
        g_cLog.Printf("WARNING ::SetStats Was passed a NULL psPlayer");
        return;
    }
    psPlayer->m_iKills = sStats.m_sKills;
    psPlayer->m_iDeaths = sStats.m_sDeaths;
    psPlayer->m_lScore = sStats.m_lScore;
    psPlayer->m_fRating = sStats.m_fRating;
}

// FUNCTION: AOA_2_8_0 0x495e70
// ?ProcessDeathStats@CDeathStats@@QAEXPAVCGameSelf@@PAVCGamePlayer@@@Z
void CDeathStats::ProcessDeathStats(CGameSelf* pcSelf, CGamePlayer* psPlayer)
{
    if (!psPlayer)
    {
        g_cLog.Printf("WARNING ::ProcessDeathStats was passed a NULL psPlayer");
        return;
    }
    psPlayer->m_iDeaths++;
}

// FUNCTION: AOA_2_8_0 0x495ea0
// ?SetRatings@CDeathStats@@QAEXMMM@Z
void CDeathStats::SetRatings(float fRating1, float fRating2, float fRating3)
{
    m_afRating[0] = fRating1;
    m_afRating[1] = fRating2;
    m_afRating[2] = fRating3;
}
