// CMusicEngine (original file name unknown; linked between the ship turn factor
// and CParams).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AOAStationDlg.h"
#include "Random.hpp"
#include "MusicEngine.hpp"

extern CAOASound*  g_pcSound;           // 0x5e34f0
extern CRandom* g_pcRandom;          // 0x5e34ec

#define MUSIC_SOUND             0x38        // the sound slot the music plays in
#define MUSIC_BYTES_PER_SEC     176400      // of the 44.1 kHz stereo original the tables count in

// Where the pieces start and end, in samples of the original.
// GLOBAL: AOA_2_8_0 0x5d71a4
static int s_aiPieceStarts[] =
{
    0, 93573, 187076, 281185, 374681, 468329, 561412, 748897,
    936097, 1123428, 1310404, 1497545, 1684815, 1965745, 2808772, 2902017,
    2996401, 3089297, 3183544, 3277057, 3370624, 3464490, 3558116, 3651725,
    3745305, 3838985, 3932767, 4026431, 4124913, 4307319, 4494840, 4682277,
    4867329, 5245839, 5620313, 5993644, 6368353, 6743848, 6932897, -1
};
// GLOBAL: AOA_2_8_0 0x5d7244
static int s_aiPieceEnds[] =
{
    93572, 187075, 281184, 374680, 468328, 561411, 748896, 936096,
    1123427, 1310403, 1497544, 1684814, 1965744, 2808771, 2902016, 2996400,
    3089296, 3183544, 3277056, 3370623, 3464490, 3558116, 3651724, 3745304,
    3838984, 3932766, 4026430, 4124912, 4307318, 4494840, 4682276, 4867329,
    5245838, 5620312, 5993643, 6368352, 6743847, 6932896, 7676457, -1
};
static int s_aiUnk5d72e4[] =        // 0x5d72e4 pieces something can begin with
{
    0, 1, 2, 6, 10, 14, 15, 16, 17, 18, 19, 20, 24, 31, 32, 33, 35, 37, -1
};
// The pieces after which the next one is chosen by mood.
// GLOBAL: AOA_2_8_0 0x5d7330
static int s_aiLastPieces[] =
{
    0, 1, 5, 9, 13, 14, 15, 16, 17, 18, 19, 31, 33, 34, 36, 38, -1
};

// FUNCTION: AOA_2_8_0 0x4c1200
// ??0CMusicEngine@@QAE@XZ
CMusicEngine::CMusicEngine()
{
    m_piSequence = NULL;
    m_bReady = false;
    m_psHeader = NULL;
    m_pFile = NULL;
    m_iMood = 5;
    m_piEnds = NULL;
    m_piStarts = NULL;
    m_piUnk1c = NULL;
    m_iSequencePos = 0;
    m_iPiece = 0;
    m_bFirst = false;
    m_iPieceDone = 0;
}

// FUNCTION: AOA_2_8_0 0x4c1230
// ??1CMusicEngine@@QAE@XZ
CMusicEngine::~CMusicEngine()
{
    if (m_piSequence)
    {
        delete [] m_piSequence;
        m_piSequence = NULL;
    }
    if (m_psHeader)
    {
        delete m_psHeader;
        m_psHeader = NULL;
    }
    if (m_pFile)
        fclose(m_pFile);
    if (m_piEnds)
    {
        delete [] m_piEnds;
        m_piEnds = NULL;
    }
    if (m_piStarts)
    {
        delete [] m_piStarts;
        m_piStarts = NULL;
    }
    if (m_piUnk1c)
    {
        delete [] m_piUnk1c;
        m_piUnk1c = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4c12b0
// ?Init@CMusicEngine@@QAEXHHH@Z
void CMusicEngine::Init(int iChunk, int iBufferSize, int iMargin)
{
    g_cLog.Printf("CMusicEngine::Init()");
    m_pFile = fopen("music.wav", "rb");
    if (!m_pFile)
        return;
    m_psHeader = new SWaveHeader;
    fread(m_psHeader, sizeof(SWaveHeader), 1, m_pFile);
    m_iChunk = iChunk;
    m_iBufferSize = iBufferSize;
    m_iMargin = iMargin;
    g_pcSound->CreateStreamBuffer(MUSIC_SOUND, m_psHeader, iBufferSize);

    int i;
    int iCount = 0;
    while (s_aiPieceStarts[iCount] != -1)
        iCount++;
    if (m_piStarts)
    {
        delete [] m_piStarts;
        m_piStarts = NULL;
    }
    m_piStarts = new int[iCount];
    for (i = 0; i < iCount; i++)
        m_piStarts[i] = s_aiPieceStarts[i] * 4 / (MUSIC_BYTES_PER_SEC / m_psHeader->m_iBytesPerSec) + sizeof(SWaveHeader);

    iCount = 0;
    while (s_aiPieceEnds[iCount] != -1)
        iCount++;
    if (m_piEnds)
    {
        delete [] m_piEnds;
        m_piEnds = NULL;
    }
    m_piEnds = new int[iCount];
    for (i = 0; i < iCount; i++)
        m_piEnds[i] = s_aiPieceEnds[i] * 4 / (MUSIC_BYTES_PER_SEC / m_psHeader->m_iBytesPerSec) + sizeof(SWaveHeader);

    m_bReady = true;
    m_iFillPos = 0;
    StartPiece(MUSIC_SOUND, 0);
}

// FUNCTION: AOA_2_8_0 0x4c1430
// ?Stop@CMusicEngine@@QAEXXZ
void CMusicEngine::Stop()
{
    if (m_bReady)
        g_pcSound->PlayBuffer(MUSIC_SOUND, 1);
}

// FUNCTION: AOA_2_8_0 0x4c1450
// ?SetMood@CMusicEngine@@QAEXH@Z
void CMusicEngine::SetMood(int iMood)
{
    if (m_iMood == iMood)
        return;
    m_iMood = iMood;
    m_bFirst = true;
    m_bMoodChanged = true;
    if (m_piSequence)
    {
        delete [] m_piSequence;
        m_piSequence = NULL;
    }
    m_iSequenceCount = 0;
}

// FUNCTION: AOA_2_8_0 0x4c1490
// ?Update@CMusicEngine@@QAEXXZ
void CMusicEngine::Update()
{
    if (!m_bReady)
        return;
    int iPlayPos = g_pcSound->GetPlayPosition(MUSIC_SOUND);
    g_pcSound->GetWritePosition(MUSIC_SOUND);
    if (m_iFillPos < iPlayPos)
    {
        if (iPlayPos < m_iBufferSize - m_iMargin + m_iFillPos)
            return;
    }
    else if (iPlayPos < m_iFillPos - m_iMargin)
        return;
    if (m_iPieceDone >= m_iPieceSize)
    {
        StartPiece(MUSIC_SOUND, GetNextInSequence());
        return;
    }
    int iLeft = m_iPieceSize - m_iPieceDone;
    if (iLeft < m_iChunk)
    {
        g_pcSound->StreamChunkFromFile(MUSIC_SOUND, m_pFile, iLeft, m_iFillPos);
        m_iPieceDone += iLeft;
        m_iFillPos += iLeft;
    }
    else
    {
        g_pcSound->StreamChunkFromFile(MUSIC_SOUND, m_pFile, m_iChunk, m_iFillPos);
        m_iPieceDone += m_iChunk;
        m_iFillPos += m_iChunk;
    }
    if (m_iFillPos > m_iBufferSize)
        m_iFillPos -= m_iBufferSize;
}

// FUNCTION: AOA_2_8_0 0x4c1570
// ?StartPiece@CMusicEngine@@QAEXHH@Z
void CMusicEngine::StartPiece(int iSound, int iPiece)
{
    m_iPieceSize = m_piEnds[iPiece] - m_piStarts[iPiece];
    fseek(m_pFile, m_piStarts[iPiece], SEEK_SET);
    m_iPiece = iPiece;
    if (m_iPieceSize < m_iChunk)
    {
        g_pcSound->StreamChunkFromFile(iSound, m_pFile, m_iPieceSize, m_iFillPos);
        m_iPieceDone = m_iPieceSize;
        m_iFillPos += m_iPieceSize;
    }
    else
    {
        g_pcSound->StreamChunkFromFile(iSound, m_pFile, m_iChunk, m_iFillPos);
        m_iPieceDone = m_iChunk;
        m_iFillPos += m_iChunk;
    }
    if (m_iFillPos > m_iBufferSize)
        m_iFillPos -= m_iBufferSize;
}

// FUNCTION: AOA_2_8_0 0x4c1600
// ?GetNextInSequence@CMusicEngine@@QAEHXZ
int CMusicEngine::GetNextInSequence()
{
    if (m_iSequencePos < m_iSequenceCount && !m_bMoodChanged)
    {
        int iPiece = m_piSequence[m_iSequencePos++];
        m_iCurrent = iPiece;
        return iPiece;
    }

    bool bChoose = false;
    for (int i = 0; s_aiLastPieces[i] != -1; i++)
    {
        if (s_aiLastPieces[i] == m_iPiece)
            bChoose = true;
    }
    m_iPiece++;
    if (!bChoose && !m_bMoodChanged)
        return m_iPiece;

    m_bMoodChanged = false;
    int iRoll;
    int iNext;
    do
    {
        switch (m_iMood)
        {
        case 0:
            if (m_bFirst)
            {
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
            if (m_bFirst)
            {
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
            if (m_bFirst)
            {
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
        case 5:
            iNext = m_iCurrent == 0;
            break;
        case 6:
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
            if (m_bFirst)
            {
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
            if (m_bFirst)
            {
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
            if (m_bFirst)
            {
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
            g_cLog.Printf("CMusicEngine::GetNextInSequence Impossible default [%d]", m_iMood);
            iNext = 0;
            break;
        }
    } while (iNext == m_iCurrent);
    m_iCurrent = iNext;
    return iNext;
}
