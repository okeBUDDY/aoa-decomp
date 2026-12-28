// CScoreHdlr: the players' scores (0x495CB0-0x495EB7). The original file name
// is not known.

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAGame.h"
#include "Compress.hpp"

// FUNCTION: AOA_2_8_0 0x495CB0
// ??0CScoreHdlr@@QAE@MMM@Z
CScoreHdlr::CScoreHdlr(float fRatingConstant1, float fRatingConstant2,
                       float fRatingConstant3) {
  m_pcCrc = new CCrc;
  m_afRatingConstants[0] = fRatingConstant1;
  m_afRatingConstants[1] = fRatingConstant2;
  m_afRatingConstants[2] = fRatingConstant3;
  if (!m_pcCrc) g_cLog.Printf("FATAL ERROR ::CScoreHdlr CRC creation failed");
}

// FUNCTION: AOA_2_8_0 0x495CF0
// ??1CScoreHdlr@@QAE@XZ
CScoreHdlr::~CScoreHdlr() { SAFE_DELETE(m_pcCrc); }

// FUNCTION: AOA_2_8_0 0x495D10
// ?GetChecksum@CScoreHdlr@@QAEGPAVCGamePlayer@@@Z
WORD CScoreHdlr::GetChecksum(CGamePlayer* psPlayer) {
  if (!psPlayer) {
    g_cLog.Printf("WARNING ::GetChecksum passed a NULL psPlayer");
    return 0u;
  }
  WORD wCrc =
      CalcCrc16((BYTE*)&psPlayer->m_iKills, sizeof(psPlayer->m_iKills), 0u);
  wCrc =
      CalcCrc16((BYTE*)&psPlayer->m_iDeaths, sizeof(psPlayer->m_iDeaths), wCrc);
  wCrc =
      CalcCrc16((BYTE*)&psPlayer->m_lScore, sizeof(psPlayer->m_lScore), wCrc);
  return CalcCrc16((BYTE*)&psPlayer->m_fRating, sizeof(psPlayer->m_fRating),
                   wCrc);
}

// FUNCTION: AOA_2_8_0 0x495D80
// ?GetStats@CScoreHdlr@@QAEXPAVCGamePlayer@@PAUSShotStats@@@Z
void CScoreHdlr::GetStats(CGamePlayer* psPlayer, SShotStats* psStats) {
  memset(psStats, 0, sizeof(*psStats));
  if (!psPlayer) {
    g_cLog.Printf("WARNING ::GetStats Was passed a NULL psPlayer");
    return;
  }
  if (!psStats) {
    g_cLog.Printf("WARNING ::GetStats Was passed a NULL psStats");
    return;
  }
  psStats->m_fRating = psPlayer->m_fRating;
  psStats->m_dwShotsFired = psPlayer->m_dwShotsFired;
  psStats->m_dwShotsHit = psPlayer->m_dwShotsHit;
  psStats->m_wServerStatA = psPlayer->m_wServerStatA;
  psStats->m_dwRatingWon = psPlayer->m_dwRatingWon;
  psStats->m_dwRatingLost = psPlayer->m_dwRatingLost;
  psStats->m_lScore = psPlayer->m_lScore;
  psStats->m_sKills = (short)psPlayer->m_iKills;
  psStats->m_sDeaths = (short)psPlayer->m_iDeaths;
  psStats->m_lScore = psPlayer->m_lScore;
  psStats->m_bValid = true;
  psStats->m_bFullStats = true;
}

// FUNCTION: AOA_2_8_0 0x495E20
// ?SetStats@CScoreHdlr@@QAEXUSShotStats@@PAVCGamePlayer@@@Z
void CScoreHdlr::SetStats(SShotStats sStats, CGamePlayer* psPlayer) {
  if (!psPlayer) {
    g_cLog.Printf("WARNING ::SetStats Was passed a NULL psPlayer");
    return;
  }
  psPlayer->m_iKills = sStats.m_sKills;
  psPlayer->m_iDeaths = sStats.m_sDeaths;
  psPlayer->m_lScore = sStats.m_lScore;
  psPlayer->m_fRating = sStats.m_fRating;
}

// FUNCTION: AOA_2_8_0 0x495E70
// ?ProcessDeathStats@CScoreHdlr@@QAEXPAVCPlayer@@PAVCGamePlayer@@@Z
void CScoreHdlr::ProcessDeathStats(CPlayer* pcSelf, CGamePlayer* psPlayer) {
  if (!psPlayer) {
    g_cLog.Printf("WARNING ::ProcessDeathStats was passed a NULL psPlayer");
    return;
  }
  psPlayer->m_iDeaths++;
}

// FUNCTION: AOA_2_8_0 0x495EA0
// ?SetRatingConstants@CScoreHdlr@@QAEXMMM@Z
void CScoreHdlr::SetRatingConstants(float fRatingConstant1,
                                    float fRatingConstant2,
                                    float fRatingConstant3) {
  m_afRatingConstants[0] = fRatingConstant1;
  m_afRatingConstants[1] = fRatingConstant2;
  m_afRatingConstants[2] = fRatingConstant3;
}
