// CMusicEngine (original file name unknown; linked between the ship turn factor
// and CParams).
#include "MusicEngine.hpp"
#include "AOAStationDlg.h"
#include "Random.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

extern CAOASound* g_pcSound;  // 0x5E34F0
extern CRandom* g_pcRandom;   // 0x5E34EC

#define MUSIC_BYTES_PER_SEC \
  176400  // of the 44.1 kHz stereo original the tables count in

// Where the pieces start and end, in samples of the original.
// GLOBAL: AOA_2_8_0 0x5D71A4
static int s_aiPieceStarts[] = {
    0,       93573,   187076,  281185,  374681,  468329,  561412,  748897,
    936097,  1123428, 1310404, 1497545, 1684815, 1965745, 2808772, 2902017,
    2996401, 3089297, 3183544, 3277057, 3370624, 3464490, 3558116, 3651725,
    3745305, 3838985, 3932767, 4026431, 4124913, 4307319, 4494840, 4682277,
    4867329, 5245839, 5620313, 5993644, 6368353, 6743848, 6932897, -1};
// GLOBAL: AOA_2_8_0 0x5D7244
static int s_aiPieceEnds[] = {
    93572,   187075,  281184,  374680,  468328,  561411,  748896,  936096,
    1123427, 1310403, 1497544, 1684814, 1965744, 2808771, 2902016, 2996400,
    3089296, 3183544, 3277056, 3370623, 3464490, 3558116, 3651724, 3745304,
    3838984, 3932766, 4026430, 4124912, 4307318, 4494840, 4682276, 4867329,
    5245838, 5620312, 5993643, 6368352, 6743847, 6932896, 7676457, -1};
// GLOBAL: AOA_2_8_0 0x5D72E4
static int s_aiUnk5d72e4[] =  // pieces something can begin with
    {0, 1, 2, 6, 10, 14, 15, 16, 17, 18, 19, 20, 24, 31, 32, 33, 35, 37, -1};
// The pieces after which the next one is chosen by mood.
// GLOBAL: AOA_2_8_0 0x5D7330
static int s_aiLastPieces[] = {0,  1,  5,  9,  13, 14, 15, 16, 17,
                               18, 19, 31, 33, 34, 36, 38, -1};

// FUNCTION: AOA_2_8_0 0x4C1200
// ??0CMusicEngine@@QAE@XZ
CMusicEngine::CMusicEngine() {
  m_piSequence = NULL;
  m_bReady = false;
  m_psHeader = NULL;
  m_pFile = NULL;
  m_iMood = MUSICMOOD_START;
  m_piEnds = NULL;
  m_piStarts = NULL;
  m_piUnk1c = NULL;
  m_iSequencePos = 0;
  m_iPiece = 0;
  m_bFirst = false;
  m_iPieceDone = 0;
}

// FUNCTION: AOA_2_8_0 0x4C1230
// ??1CMusicEngine@@QAE@XZ
CMusicEngine::~CMusicEngine() {
  SAFE_DELETE_ARRAY(m_piSequence);
  SAFE_DELETE(m_psHeader);
  if (m_pFile) fclose(m_pFile);
  SAFE_DELETE_ARRAY(m_piEnds);
  SAFE_DELETE_ARRAY(m_piStarts);
  SAFE_DELETE_ARRAY(m_piUnk1c);
}

// FUNCTION: AOA_2_8_0 0x4C12B0
// ?Init@CMusicEngine@@QAEXHHH@Z
void CMusicEngine::Init(int iChunk, int iBufferSize, int iMargin) {
  g_cLog.Printf("CMusicEngine::Init()");
  m_pFile = fopen("music.wav", "rb");
  if (!m_pFile) return;
  m_psHeader = new SWaveHeader;
  fread(m_psHeader, sizeof(SWaveHeader), 1, m_pFile);
  m_iChunk = iChunk;
  m_iBufferSize = iBufferSize;
  m_iMargin = iMargin;
  g_pcSound->CreateStreamBuffer(ceSoundSTREAMBUFFER, m_psHeader, iBufferSize);

  int i;
  int iCount = 0;
  while (s_aiPieceStarts[iCount] != -1) iCount++;
  SAFE_DELETE_ARRAY(m_piStarts);
  m_piStarts = new int[iCount];
  for (i = 0; i < iCount; i++)
    m_piStarts[i] = s_aiPieceStarts[i] * 4 /
                        (MUSIC_BYTES_PER_SEC / m_psHeader->m_iBytesPerSec) +
                    sizeof(SWaveHeader);

  iCount = 0;
  while (s_aiPieceEnds[iCount] != -1) iCount++;
  SAFE_DELETE_ARRAY(m_piEnds);
  m_piEnds = new int[iCount];
  for (i = 0; i < iCount; i++)
    m_piEnds[i] = s_aiPieceEnds[i] * 4 /
                      (MUSIC_BYTES_PER_SEC / m_psHeader->m_iBytesPerSec) +
                  sizeof(SWaveHeader);

  m_bReady = true;
  m_iFillPos = 0;
  StartPiece(ceSoundSTREAMBUFFER, 0);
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
    g_pcSound->StreamChunkFromFile(ceSoundSTREAMBUFFER, m_pFile, iLeft,
                                   m_iFillPos);
    m_iPieceDone += iLeft;
    m_iFillPos += iLeft;
  } else {
    g_pcSound->StreamChunkFromFile(ceSoundSTREAMBUFFER, m_pFile, m_iChunk,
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
  fseek(m_pFile, m_piStarts[iPiece], SEEK_SET);
  m_iPiece = iPiece;
  if (m_iPieceSize < m_iChunk) {
    g_pcSound->StreamChunkFromFile(iSound, m_pFile, m_iPieceSize, m_iFillPos);
    m_iPieceDone = m_iPieceSize;
    m_iFillPos += m_iPieceSize;
  } else {
    g_pcSound->StreamChunkFromFile(iSound, m_pFile, m_iChunk, m_iFillPos);
    m_iPieceDone = m_iChunk;
    m_iFillPos += m_iChunk;
  }
  if (m_iFillPos > m_iBufferSize) m_iFillPos -= m_iBufferSize;
}

// FUNCTION: AOA_2_8_0 0x4C1600
// ?GetNextInSequence@CMusicEngine@@QAEHXZ
int CMusicEngine::GetNextInSequence() {
  if (m_iSequencePos < m_iSequenceCount && !m_bMoodChanged) {
    int iPiece = m_piSequence[m_iSequencePos++];
    m_iCurrent = iPiece;
    return iPiece;
  }

  bool bChoose = false;
  for (int i = 0; s_aiLastPieces[i] != -1; i++) {
    if (s_aiLastPieces[i] == m_iPiece) bChoose = true;
  }
  m_iPiece++;
  if (!bChoose && !m_bMoodChanged) return m_iPiece;

  m_bMoodChanged = false;
  int iRoll;
  int iNext;
  do {
    switch (m_iMood) {
      case 0:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = 10;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 10)
          iNext = 15;
        else if (iRoll < 20)
          iNext = 18;
        else if (iRoll < 30)
          iNext = 2;
        else if (iRoll < 50)
          iNext = 6;
        else if (iRoll < 60)
          iNext = 35;
        else
          iNext = 10;
        break;
      case 1:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = 10;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 12)
          iNext = 15;
        else if (iRoll < 24)
          iNext = 18;
        else if (iRoll < 36)
          iNext = 6;
        else if (iRoll < 45)
          iNext = 2;
        else if (iRoll < 60)
          iNext = 35;
        else if (iRoll < 85)
          iNext = 20;
        else
          iNext = 10;
        break;
      case 2:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = 6;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 15)
          iNext = 15;
        else if (iRoll < 30)
          iNext = 16;
        else if (iRoll < 45)
          iNext = 2;
        else if (iRoll < 60)
          iNext = 6;
        else if (iRoll < 72)
          iNext = 35;
        else if (iRoll < 85)
          iNext = 24;
        else
          iNext = 19;
        break;
      case 3:
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 12)
          iNext = 15;
        else if (iRoll < 24)
          iNext = 1;
        else if (iRoll < 36)
          iNext = 18;
        else if (iRoll < 45)
          iNext = 2;
        else if (iRoll < 60)
          iNext = 6;
        else if (iRoll < 85)
          iNext = 35;
        else
          iNext = 2;
        break;
      case 4:
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 25)
          iNext = 35;
        else if (iRoll < 50)
          iNext = 6;
        else if (iRoll < 75)
          iNext = 15;
        else
          iNext = 18;
        break;
      case MUSICMOOD_START:
        iNext = m_iCurrent == 0;
        break;
      case MUSICMOOD_SAFE_ZONE:
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 25)
          iNext = 15;
        else if (iRoll < 50)
          iNext = 35;
        else if (iRoll < 75)
          iNext = 18;
        else
          iNext = 6;
        break;
      case 7:
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 12)
          iNext = 18;
        else if (iRoll < 24)
          iNext = 20;
        else if (iRoll < 36)
          iNext = 15;
        else if (iRoll < 45)
          iNext = 2;
        else if (iRoll < 60)
          iNext = 28;
        else if (iRoll < 85)
          iNext = 24;
        else
          iNext = 35;
        break;
      case 8:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = 28;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 15)
          iNext = 15;
        else if (iRoll < 30)
          iNext = 18;
        else if (iRoll < 45)
          iNext = 6;
        else if (iRoll < 60)
          iNext = 2;
        else if (iRoll < 72)
          iNext = 35;
        else if (iRoll < 85)
          iNext = 30;
        else
          iNext = 32;
        break;
      case 9:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = 38;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 12)
          iNext = 15;
        else if (iRoll < 24)
          iNext = 18;
        else if (iRoll < 36)
          iNext = 6;
        else if (iRoll < 45)
          iNext = 2;
        else if (iRoll < 60)
          iNext = 35;
        else if (iRoll < 85)
          iNext = 20;
        else
          iNext = 28;
        break;
      case 10:
        if (m_bFirst) {
          m_bFirst = false;
          iNext = 37;
          break;
        }
        iRoll = g_pcRandom->RandRange(0, 100);
        if (iRoll < 10)
          iNext = 15;
        else if (iRoll < 20)
          iNext = 18;
        else if (iRoll < 30)
          iNext = 6;
        else if (iRoll < 50)
          iNext = 35;
        else if (iRoll < 60)
          iNext = 28;
        else
          iNext = 32;
        break;
      default:
        g_cLog.Printf("CMusicEngine::GetNextInSequence Impossible default [%d]",
                      m_iMood);
        iNext = 0;
        break;
    }
  } while (iNext == m_iCurrent);
  m_iCurrent = iNext;
  return iNext;
}
