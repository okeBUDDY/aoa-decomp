// The game's sounds (original: D:\dv\aoa\Src\AoAIncludeCode\aoa_sound.cpp). Its log
// texts call the class CAOASound; ours is the older name.
#ifndef AOA_SOUND_HPP
#define AOA_SOUND_HPP

#include <stdio.h>
#include "../Xaudio/XaudioPlayer.h"

class CDataHdlr;
class CSoundNames;

enum
{
    SOUND_COUNT      = 58,
    SOUND_STREAM     = 56,          // the original's ceSoundSTREAMBUFFER: the music
    SOUND_STREAM_END = 57,
    SOUND_LIST_END   = 58,          // ends the lists of sounds
    SOUND_LAYERS     = 3            // buffers of a sound that can play more than once at a time
};

// The start of a .wav file.
struct SWaveHeader
{
    char  m_acRiff[4];                  // +0x00
    DWORD m_dwRiffSize;                 // +0x04
    char  m_acWave[4];                  // +0x08
    char  m_acFormat[4];                // +0x0c
    DWORD m_dwFormatSize;               // +0x10
    short m_sFormatTag;                 // +0x14
    short m_sChannels;                  // +0x16
    DWORD m_dwSamplesPerSec;            // +0x18
    int   m_iBytesPerSec;               // +0x1c
    WORD  m_wBlockAlign;                // +0x20
    WORD  m_wBitsPerSample;             // +0x22
    char  m_acData[4];                  // +0x24
    int   m_iDataSize;                  // +0x28
};

// Plays the sounds, and unpacks them from .mp3 to .wav with the Xaudio player.
class CSound : public XaudioPlayer
{
public:
    CSound(HINSTANCE hInstance);        // 0x492b30
    virtual ~CSound();                  // 0x492bc0

    // Check the list of unpacked sounds; false when some are missing or out of
    // date, and then TranslateSounds unpacks them, the next one each time
    // (placeholder names; the log texts have IsSFXCurrent and MakeSFXCurrent).
    bool CheckSounds(const char* pcList);           // 0x492cf0
    void TranslateSounds(const char* pcList);       // 0x492f80
    void SetMuted(bool bMuted);                     // 0x493570 (placeholder name)
    void StartStreams();                            // 0x4935e0 (placeholder name)
    // log text: "InitSound"
    void Init();                                    // 0x493610
    // A sound streamed from a file (names from the log texts).
    void CreateStreamBuffer(int iSound, SWaveHeader* psHeader, int iBytes);     // 0x493740
    void Fn4937e0(int iSound, bool bLoop);          // 0x4937e0 plays it from where it is
    // log text: "ReadSound"
    void ReadSound(const char* pcName, int iSound); // 0x4938c0
    // a buffer of iBytes, or one for each layer (placeholder name)
    void CreateBuffer(int iSound, int iBytes, DWORD dwSamplesPerSec, WORD wBitsPerSample, WORD wBlockAlign, bool bStereo);  // 0x493c40
    void Stop(int iSound);                          // 0x493f30 (placeholder name)
    // plays it from the start; bVary changes its pitch a little (placeholder name)
    void Play(int iSound, bool bLoop, bool bVary);  // 0x493fe0
    void SetVolume(int iSound, BYTE ucVolume);      // 0x494290 (placeholder name)
    void SetPan(int iSound, char cPan);             // 0x494370 (placeholder name)
    // Whether sound iSound at pTo is heard from pFrom, and sets its volume and
    // pan (placeholder name; the log text has SetSoundByKinetics).
    bool IsAudible(int iSound, struct SShipState* pFrom, struct SShipState* pTo);   // 0x494440
    // the layer to play at lVolume next, also in m_iLayer; -1 if all are busy with louder ones
    int  FindLayer(int iSound, long lVolume);       // 0x494660 (placeholder name)
    // whether it can be played; reads it when it is not loaded (placeholder name)
    bool IsReady(int iSound);                       // 0x494770
    int  GetWritePos(int iSound);                   // 0x494800
    int  GetPlayPos(int iSound);                    // 0x494870
    // log text: "StreamChunkFromFile"
    void FillStream(int iSound, FILE* pFile, int iBytes, int iPos);     // 0x4948e0
    bool IsPlaying(int iSound);                     // (inlined, placeholder name)
    void LogError(HRESULT hResult, const char* pcFile, int iLine);      // 0x4949f0 (placeholder name)
    void OpenData();                                // 0x494c00 (placeholder name)

    virtual void OnNotifyInputPosition(unsigned long ulOffset, unsigned long ulRange);  // 0x494c80
    virtual void OnNotifyPlayerState(XA_PlayerState eState);    // 0x494cb0
    virtual void OnNotifyNack(XA_NackInfo* psInfo);             // 0x494cc0
    virtual void OnNotifyReady();                               // 0x494cf0
    void OnTranslated();                            // 0x494d10 (placeholder name)

    int  GetSoundCount() { return m_iSoundCount; }
    int  GetSoundsDone() { return m_iSoundsDone; }
    int  GetPercent() { return m_iPercent; }

    bool         m_bInit;                           // +0x14
    bool         m_bMuted;                          // +0x15
    bool         m_bUnk16;
    bool         m_bTranslating;                    // +0x17 set while the player unpacks a sound
    bool         m_bTranslated;                     // +0x18 set after the last one
    DWORD        m_dwUnk1c;
    CDataHdlr*   m_pcData;                          // +0x20 sounds.aoa
    CSoundNames* m_pcNames;                         // +0x24
    DWORD        m_dwUnk28;
    int*         m_piFileSizes;                     // +0x2c of each sound, less 0x34
    DWORD        m_adwFrequency[SOUND_COUNT];       // +0x30
    DWORD        m_dwUnk118;
    bool         m_abLoaded[SOUND_COUNT];           // +0x11c
    int          m_aiSize[SOUND_COUNT];             // +0x158 bytes of sound data
    int          m_iSoundCount;                     // +0x240 sounds to unpack
    int          m_iSoundsDone;                     // +0x244
    int          m_iPercent;                        // +0x248 of the current sound
    DWORD        m_dwUnk24c;
    FILE*        m_pfList;                          // +0x250 the list of unpacked sounds
    char         m_acSoundFile[0x40];               // +0x254 name of the current sound
    int          m_iLayer;                          // +0x294 the one to play next, or -1
    DWORD        m_dwUnk298;                        // +0x298
};
extern CSound* g_pSound;                // 0x5e34f0

#endif
