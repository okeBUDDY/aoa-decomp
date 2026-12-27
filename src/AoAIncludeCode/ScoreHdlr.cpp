// CScoreHdlr: the players' scores (0x495cb0-0x495eb7). The original file name is
// not known.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "AoAGame.h"
#include "Compress.hpp"

// FUNCTION: AOA_2_8_0 0x495cb0
// ??0CScoreHdlr@@QAE@MMM@Z
CScoreHdlr::CScoreHdlr(float fRating1, float fRating2, float fRating3)
{
    m_pcCrc = new CCrc;
    m_afRating[0] = fRating1;
    m_afRating[1] = fRating2;
    m_afRating[2] = fRating3;
    if (!m_pcCrc)
        g_cLog.Printf("FATAL ERROR ::CScoreHdlr CRC creation failed");
}

// FUNCTION: AOA_2_8_0 0x495cf0
// ??1CScoreHdlr@@QAE@XZ
CScoreHdlr::~CScoreHdlr()
{
    if (m_pcCrc)
    {
        delete m_pcCrc;
        m_pcCrc = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x495d10
// ?GetChecksum@CScoreHdlr@@QAEGPAVCGamePlayer@@@Z
WORD CScoreHdlr::GetChecksum(CGamePlayer* psPlayer)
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
// ?GetStats@CScoreHdlr@@QAEXPAVCGamePlayer@@PAUSShotStats@@@Z
void CScoreHdlr::GetStats(CGamePlayer* psPlayer, SShotStats* psStats)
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
    psStats->m_dwShotsFired = psPlayer->m_dwShotsFired;
    psStats->m_dwShotsHit = psPlayer->m_dwShotsHit;
    psStats->m_wUnk14 = psPlayer->m_wUnk44;
    psStats->m_dwUnk18 = psPlayer->m_dwUnk46;
    psStats->m_dwUnk1c = psPlayer->m_dwUnk4a;
    psStats->m_lScore = psPlayer->m_lScore;
    psStats->m_sKills = (short)psPlayer->m_iKills;
    psStats->m_sDeaths = (short)psPlayer->m_iDeaths;
    psStats->m_lScore = psPlayer->m_lScore;
    psStats->m_bValid = true;
    psStats->m_bFullStats = true;
}

// FUNCTION: AOA_2_8_0 0x495e20
// ?SetStats@CScoreHdlr@@QAEXUSShotStats@@PAVCGamePlayer@@@Z
void CScoreHdlr::SetStats(SShotStats sStats, CGamePlayer* psPlayer)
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
// ?ProcessDeathStats@CScoreHdlr@@QAEXPAVCPlayer@@PAVCGamePlayer@@@Z
void CScoreHdlr::ProcessDeathStats(CPlayer* pcSelf, CGamePlayer* psPlayer)
{
    if (!psPlayer)
    {
        g_cLog.Printf("WARNING ::ProcessDeathStats was passed a NULL psPlayer");
        return;
    }
    psPlayer->m_iDeaths++;
}

// FUNCTION: AOA_2_8_0 0x495ea0
// ?SetRatings@CScoreHdlr@@QAEXMMM@Z
void CScoreHdlr::SetRatings(float fRating1, float fRating2, float fRating3)
{
    m_afRating[0] = fRating1;
    m_afRating[1] = fRating2;
    m_afRating[2] = fRating3;
}
