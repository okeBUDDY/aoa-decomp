// CMusicEngine (original file name unknown; linked between the ship turn factor
// and CParams).
#include "MusicEngine.hpp"
#include "AOAStationDlg.h"
#include "Random.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

// of the 44.1 kHz stereo original the tables count in
#define MUSIC_BYTES_PER_SEC 176400

#define BYTES_PER_SAMPLE 4  // stereo, 16 bits each
#define PIECES_END -1       // behind the last piece of a table

// The pieces of music.wav that the moods pick, named after how they sound. A
// piece goes on with the next ones up to one of s_aiLastPieces.
#define PIECE_SILENCE 0
#define PIECE_HUSH 1
#define PIECE_SHORT_BEATS 2
#define PIECE_BEATS 6
#define PIECE_BUILDUP 10  // gets louder up to the loudest one, 13
#define PIECE_FILL_BEAT 15
#define PIECE_FILL_SOFT 16
#define PIECE_FILL_DRUMS 18
#define PIECE_FILL_QUIET 19
#define PIECE_THEME 20
#define PIECE_THEME_SECOND_HALF 24
#define PIECE_BRIGHT 28
#define PIECE_BRIGHT_SECOND_HALF 30
#define PIECE_BRIGHT_LONG 32
#define PIECE_DEEP 35
#define PIECE_CALM 37
#define PIECE_CALM_LONG 38

// Where the pieces start and end, in samples of the original.
// GLOBAL: AOA_2_8_0 0x5D71A4
static int s_aiPieceStarts[] = {
    0,       93573,   187076,  281185,  374681,  468329,  561412,  748897,
    936097,  1123428, 1310404, 1497545, 1684815, 1965745, 2808772, 2902017,
    2996401, 3089297, 3183544, 3277057, 3370624, 3464490, 3558116, 3651725,
    3745305, 3838985, 3932767, 4026431, 4124913, 4307319, 4494840, 4682277,
    4867329, 5245839, 5620313, 5993644, 6368353, 6743848, 6932897, PIECES_END};
// GLOBAL: AOA_2_8_0 0x5D7244
static int s_aiPieceEnds[] = {
    93572,   187075,  281184,  374680,  468328,  561411,  748896,  936096,
    1123427, 1310403, 1497544, 1684814, 1965744, 2808771, 2902016, 2996400,
    3089296, 3183544, 3277056, 3370623, 3464490, 3558116, 3651724, 3745304,
    3838984, 3932766, 4026430, 4124912, 4307318, 4494840, 4682276, 4867329,
    5245838, 5620312, 5993643, 6368352, 6743847, 6932896, 7676457, PIECES_END};
// GLOBAL: AOA_2_8_0 0x5D72E4
static int s_aiFirstPieces[] =  // pieces something can begin with
    {0,  1,  2,  6,  10, 14, 15, 16, 17,        18,
     19, 20, 24, 31, 32, 33, 35, 37, PIECES_END};
// The pieces after which the next one is chosen by mood.
// GLOBAL: AOA_2_8_0 0x5D7330
static int s_aiLastPieces[] = {0,  1,  5,  9,  13, 14, 15, 16,        17,
                               18, 19, 31, 33, 34, 36, 38, PIECES_END};

// FUNCTION: AOA_2_8_0 0x4C1200
// ??0CMusicEngine@@QAE@XZ
CMusicEngine::CMusicEngine() {
  m_piSequence = NULL;
  m_bReady = false;
  m_psHeader = NULL;
  m_pfFile = NULL;
  m_iMood = MUSICMOOD_START;
  m_piEnds = NULL;
  m_piStarts = NULL;
  m_piTimeOffsets = NULL;
  m_iSequencePos = 0;
  m_iPiece = PIECE_SILENCE;
  m_bFirst = false;
  m_iPieceDone = 0;
}

// FUNCTION: AOA_2_8_0 0x4C1230
// ??1CMusicEngine@@QAE@XZ
CMusicEngine::~CMusicEngine() {
  SAFE_DELETE_ARRAY(m_piSequence);
  SAFE_DELETE(m_psHeader);
  if (m_pfFile) fclose(m_pfFile);
  SAFE_DELETE_ARRAY(m_piEnds);
  SAFE_DELETE_ARRAY(m_piStarts);
  SAFE_DELETE_ARRAY(m_piTimeOffsets);
}

// FUNCTION: AOA_2_8_0 0x4C12B0
// ?Init@CMusicEngine@@QAEXHHH@Z
void CMusicEngine::Init(int iChunk, int iBufferSize, int iMargin) {
  g_cLog.Printf("CMusicEngine::Init()");
  m_pfFile = fopen("music.wav", "rb");
  if (!m_pfFile) return;
  m_psHeader = new SWaveHeader;
  fread(m_psHeader, sizeof(SWaveHeader), 1u, m_pfFile);
  m_iChunk = iChunk;
  m_iBufferSize = iBufferSize;
  m_iMargin = iMargin;
  g_pcSound->CreateStreamBuffer(ceSoundSTREAMBUFFER, m_psHeader, iBufferSize);

  int i;
  int iCount = 0;
  while (s_aiPieceStarts[iCount] != PIECES_END) iCount++;
  SAFE_DELETE_ARRAY(m_piStarts);
  m_piStarts = new int[iCount];
  for (i = 0; i < iCount; i++)
    m_piStarts[i] = s_aiPieceStarts[i] * BYTES_PER_SAMPLE /
                        (MUSIC_BYTES_PER_SEC / m_psHeader->m_iBytesPerSec) +
                    sizeof(SWaveHeader);

  iCount = 0;
  while (s_aiPieceEnds[iCount] != PIECES_END) iCount++;
  SAFE_DELETE_ARRAY(m_piEnds);
  m_piEnds = new int[iCount];
  for (i = 0; i < iCount; i++)
    m_piEnds[i] = s_aiPieceEnds[i] * BYTES_PER_SAMPLE /
                      (MUSIC_BYTES_PER_SEC / m_psHeader->m_iBytesPerSec) +
                  sizeof(SWaveHeader);

  m_bReady = true;
  m_iFillPos = 0;
  StartPiece(ceSoundSTREAMBUFFER, PIECE_SILENCE);
}

// FUNCTION: AOA_2_8_0 0x4C1430
// ?Play@CMusicEngine@@QAEXXZ
void CMusicEngine::Play() {
  if (m_bReady) g_pcSound->PlayBuffer(ceSoundSTREAMBUFFER, true);
}

// FUNCTION: AOA_2_8_0 0x4C1450
// ?SetMood@CMusicEngine@@QAEXH@Z
void CMusicEngine::SetMood(int iMood) {
  if (m_iMood == iMood) return;
  m_iMood = iMood;
  m_bFirst = true;
  m_bMoodChanged = true;
  SAFE_DELETE_ARRAY(m_piSequence);
  m_iSequenceCount = 0;
}

// FUNCTION: AOA_2_8_0 0x4C1490
// ?Update@CMusicEngine@@QAEXXZ
void CMusicEngine::Update() {
  if (!m_bReady) return;
  int iPlayPos = g_pcSound->GetPlayPosition(ceSoundSTREAMBUFFER);
  g_pcSound->GetWritePosition(ceSoundSTREAMBUFFER);
  if (m_iFillPos < iPlayPos) {
    if (iPlayPos < m_iBufferSize - m_iMargin + m_iFillPos) return;
  } else if (iPlayPos < m_iFillPos - m_iMargin)
    return;
  if (m_iPieceDone >= m_iPieceSize) {
    StartPiece(ceSoundSTREAMBUFFER, GetNextInSequence());
    return;
  }
  int iLeft = m_iPieceSize - m_iPieceDone;
  if (iLeft < m_iChunk) {
    g_pcSound->StreamChunkFromFile(ceSoundSTREAMBUFFER, m_pfFile, iLeft,
                                   m_iFillPos);
    m_iPieceDone += iLeft;
    m_iFillPos += iLeft;
  } else {
    g_pcSound->StreamChunkFromFile(ceSoundSTREAMBUFFER, m_pfFile, m_iChunk,
                                   m_iFillPos);
    m_iPieceDone += m_iChunk;
    m_iFillPos += m_iChunk;
  }
  if (m_iFillPos > m_iBufferSize) m_iFillPos -= m_iBufferSize;
}

// FUNCTION: AOA_2_8_0 0x4C1570
// ?StartPiece@CMusicEngine@@QAEXHH@Z
void CMusicEngine::StartPiece(int iSound, int iPiece) {
  m_iPieceSize = m_piEnds[iPiece] - m_piStarts[iPiece];
  fseek(m_pfFile, m_piStarts[iPiece], SEEK_SET);
  m_iPiece = iPiece;
  if (m_iPieceSize < m_iChunk) {
    g_pcSound->StreamChunkFromFile(iSound, m_pfFile, m_iPieceSize, m_iFillPos);
    m_iPieceDone = m_iPieceSize;
    m_iFillPos += m_iPieceSize;
  } else {
    g_pcSound->StreamChunkFromFile(iSound, m_pfFile, m_iChunk, m_iFillPos);
    m_iPieceDone = m_iChunk;
    m_iFillPos += m_iChunk;
  }
  if (m_iFillPos > m_iBufferSize) m_iFillPos -= m_iBufferSize;
}

// Chooses the next piece of the music: from a fixed sequence, the one that
// follows in the file, or by chance one that fits the mood.
// FUNCTION: AOA_2_8_0 0x4C1600
// ?GetNextInSequence@CMusicEngine@@QAEHXZ
int CMusicEngine::GetNextInSequence() {
  // a fixed sequence first, as long as the mood stays the same
  if (m_iSequencePos < m_iSequenceCount && !m_bMoodChanged) {
    int iPiece = m_piSequence[m_iSequencePos++];
    m_iCurrent = iPiece;
    return iPiece;
  }

  // then the pieces in the order of the file, up to one after which there is a
  // choice
  bool bChoose = false;
  for (int i = 0; s_aiLastPieces[i] != PIECES_END; i++) {
    if (s_aiLastPieces[i] == m_iPiece) bChoose = true;
  }
  m_iPiece++;
  if (!bChoose && !m_bMoodChanged) return m_iPiece;

  m_bMoodChanged = false;
  int iRoll;  // in percent; each piece has the share up to its number
  int iNext;
  // choose a piece that fits the mood, but not the same one again
  do {
    switch (m_iMood) {
      case MUSICMOOD_SHIELDS_UNDER_10:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = PIECE_BUILDUP;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 10)
          iNext = PIECE_FILL_BEAT;
        else if (iRoll < 20)
          iNext = PIECE_FILL_DRUMS;
        else if (iRoll < 30)
          iNext = PIECE_SHORT_BEATS;
        else if (iRoll < 50)
          iNext = PIECE_BEATS;
        else if (iRoll < 60)
          iNext = PIECE_DEEP;
        else
          iNext = PIECE_BUILDUP;
        break;
      case MUSICMOOD_SHIELDS_UNDER_20:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = PIECE_BUILDUP;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 12)
          iNext = PIECE_FILL_BEAT;
        else if (iRoll < 24)
          iNext = PIECE_FILL_DRUMS;
        else if (iRoll < 36)
          iNext = PIECE_BEATS;
        else if (iRoll < 45)
          iNext = PIECE_SHORT_BEATS;
        else if (iRoll < 60)
          iNext = PIECE_DEEP;
        else if (iRoll < 85)
          iNext = PIECE_THEME;
        else
          iNext = PIECE_BUILDUP;
        break;
      case MUSICMOOD_SHIELDS_UNDER_30:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = PIECE_BEATS;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 15)
          iNext = PIECE_FILL_BEAT;
        else if (iRoll < 30)
          iNext = PIECE_FILL_SOFT;
        else if (iRoll < 45)
          iNext = PIECE_SHORT_BEATS;
        else if (iRoll < 60)
          iNext = PIECE_BEATS;
        else if (iRoll < 72)
          iNext = PIECE_DEEP;
        else if (iRoll < 85)
          iNext = PIECE_THEME_SECOND_HALF;
        else
          iNext = PIECE_FILL_QUIET;
        break;
      case MUSICMOOD_SHIELDS_UNDER_40:
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 12)
          iNext = PIECE_FILL_BEAT;
        else if (iRoll < 24)
          iNext = PIECE_HUSH;
        else if (iRoll < 36)
          iNext = PIECE_FILL_DRUMS;
        else if (iRoll < 45)
          iNext = PIECE_SHORT_BEATS;
        else if (iRoll < 60)
          iNext = PIECE_BEATS;
        else if (iRoll < 85)
          iNext = PIECE_DEEP;
        else
          iNext = PIECE_SHORT_BEATS;
        break;
      case MUSICMOOD_SHIELDS_UNDER_60:
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 25)
          iNext = PIECE_DEEP;
        else if (iRoll < 50)
          iNext = PIECE_BEATS;
        else if (iRoll < 75)
          iNext = PIECE_FILL_BEAT;
        else
          iNext = PIECE_FILL_DRUMS;
        break;
      case MUSICMOOD_START:
        iNext = m_iCurrent == PIECE_SILENCE;  // PIECE_HUSH behind it
        break;
      case MUSICMOOD_SAFE_ZONE:
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 25)
          iNext = PIECE_FILL_BEAT;
        else if (iRoll < 50)
          iNext = PIECE_DEEP;
        else if (iRoll < 75)
          iNext = PIECE_FILL_DRUMS;
        else
          iNext = PIECE_BEATS;
        break;
      case MUSICMOOD_SHIELDS_UNDER_80:
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 12)
          iNext = PIECE_FILL_DRUMS;
        else if (iRoll < 24)
          iNext = PIECE_THEME;
        else if (iRoll < 36)
          iNext = PIECE_FILL_BEAT;
        else if (iRoll < 45)
          iNext = PIECE_SHORT_BEATS;
        else if (iRoll < 60)
          iNext = PIECE_BRIGHT;
        else if (iRoll < 85)
          iNext = PIECE_THEME_SECOND_HALF;
        else
          iNext = PIECE_DEEP;
        break;
      case MUSICMOOD_SHIELDS_FULL:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = PIECE_BRIGHT;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 15)
          iNext = PIECE_FILL_BEAT;
        else if (iRoll < 30)
          iNext = PIECE_FILL_DRUMS;
        else if (iRoll < 45)
          iNext = PIECE_BEATS;
        else if (iRoll < 60)
          iNext = PIECE_SHORT_BEATS;
        else if (iRoll < 72)
          iNext = PIECE_DEEP;
        else if (iRoll < 85)
          iNext = PIECE_BRIGHT_SECOND_HALF;
        else
          iNext = PIECE_BRIGHT_LONG;
        break;
      case MUSICMOOD_CALM_LONG:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = PIECE_CALM_LONG;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 12)
          iNext = PIECE_FILL_BEAT;
        else if (iRoll < 24)
          iNext = PIECE_FILL_DRUMS;
        else if (iRoll < 36)
          iNext = PIECE_BEATS;
        else if (iRoll < 45)
          iNext = PIECE_SHORT_BEATS;
        else if (iRoll < 60)
          iNext = PIECE_DEEP;
        else if (iRoll < 85)
          iNext = PIECE_THEME;
        else
          iNext = PIECE_BRIGHT;
        break;
      case MUSICMOOD_CALM:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = PIECE_CALM;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, FULL_PERCENT);
        if (iRoll < 10)
          iNext = PIECE_FILL_BEAT;
        else if (iRoll < 20)
          iNext = PIECE_FILL_DRUMS;
        else if (iRoll < 30)
          iNext = PIECE_BEATS;
        else if (iRoll < 50)
          iNext = PIECE_DEEP;
        else if (iRoll < 60)
          iNext = PIECE_BRIGHT;
        else
          iNext = PIECE_BRIGHT_LONG;
        break;
      default:
        g_cLog.Printf("CMusicEngine::GetNextInSequence Impossible default [%d]",
                      m_iMood);
        iNext = PIECE_SILENCE;
        break;
    }
  } while (iNext == m_iCurrent);
  m_iCurrent = iNext;
  return iNext;
}
