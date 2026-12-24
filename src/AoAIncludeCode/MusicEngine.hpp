// The background music: music.wav is cut into pieces that are streamed one after
// another in an order that depends on what goes on in the game (0x4c1200-0x4c1f33).
// The class name is from its log messages; member names are placeholders.
#ifndef MUSICENGINE_HPP
#define MUSICENGINE_HPP

#include <stdio.h>

// The start of a .wav file.
struct SWaveHeader
{
    BYTE  m_abUnk00[0x1c];
    int   m_iBytesPerSec;               // +0x1c
    BYTE  m_abUnk20[0xc];
};

class CMusicEngine
{
public:
    CMusicEngine();                                     // 0x4c1200
    ~CMusicEngine();                                    // 0x4c1230
    void Init(int iChunk, int iBufferSize, int iMargin);    // 0x4c12b0
    void Stop();                                        // 0x4c1430
    void SetMood(int iMood);                            // 0x4c1450
    void Update();                                      // 0x4c1490
    void StartPiece(int iSound, int iPiece);            // 0x4c1570
    int  GetNextInSequence();                           // 0x4c1600

    int*         m_piSequence;          // +0x00 pieces to play before choosing by mood
    int          m_iSequenceCount;      // +0x04
    int          m_iMood;               // +0x08
    bool         m_bFirst;              // +0x0c the mood has just changed
    bool         m_bMoodChanged;        // +0x0d
    bool         m_bReady;              // +0x0e
    SWaveHeader* m_psHeader;            // +0x10
    int*         m_piEnds;              // +0x14 file offsets of the pieces
    int*         m_piStarts;            // +0x18
    int*         m_piUnk1c;             // +0x1c
    FILE*        m_pFile;               // +0x20
    int          m_iUnk24;              // +0x24
    int          m_iPieceDone;          // +0x28 bytes of the piece already streamed
    int          m_iPieceSize;          // +0x2c
    int          m_iFillPos;            // +0x30 where the stream buffer is filled next
    int          m_iChunk;              // +0x34
    int          m_iBufferSize;         // +0x38
    int          m_iMargin;             // +0x3c
    int          m_iSequencePos;        // +0x40
    int          m_iPiece;              // +0x44 the piece being streamed
    int          m_iCurrent;            // +0x48 the piece chosen last
};

#endif
