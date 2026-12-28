// The game's sounds (original: D:\dv\aoa\Src\AoAIncludeCode\aoa_sound.cpp).
#ifndef AOA_SOUND_HPP
#define AOA_SOUND_HPP

#include <stdio.h>
#include "TextLengths.hpp"
#include "XaudioPlayer.h"

// the last arguments of Play: not in a loop, and with a changed pitch
#define SOUND_ONCE false, true

class CDataHandler;
class CSoundNames;

// The sounds: ceSoundSTREAMBUFFER stands in a log text of the original, the
// others are the file names of g_apcSoundNames (SoundNames.cpp) in the same
// form.
#define ceSoundSWITCH1 0
#define ceSoundALARM1 1
#define ceSoundMISSILEFIRE1 2
#define ceSoundMISSILEALARM1 3
#define ceSoundOFF1 4
#define ceSoundCOLLIDE2 5
#define ceSoundIMPACT1 6
#define ceSoundBEEP1 7
#define ceSoundBACK1 8
#define ceSoundGUN1 9
#define ceSoundGUN2 10
#define ceSoundGUN3 11
#define ceSoundGUN4 12
#define ceSoundGUN5 13
#define ceSoundGUN6 14
#define ceSoundGUN7 15
#define ceSoundCANNON1 16
#define ceSoundWARNING1 17
#define ceSoundLAUGH1 18
#define ceSoundPIKASPEECH 19
#define ceSoundGAMEOVERMAN 20
#define ceSoundKNOCKEDDOWN 21
#define ceSoundCLOSEENCOUNTER 22
#define ceSoundABANDONSHIP 23
#define ceSoundARMWARHEADS 24
#define ceSoundCOLLISION 25
#define ceSoundCOVRFIRE 26
#define ceSoundFIRING 27
#define ceSoundLIGHTS 28
#define ceSoundSKULL 29
#define ceSoundMISTAKE 30
#define ceSoundHOMERHELL 31
#define ceSoundHELL 32
#define ceSoundCSCHECK 33
#define ceSoundGETOUT 34
#define ceSoundAHHELL 35
#define ceSoundONLINE 36
#define ceSoundCHIME 37
#define ceSoundMAIN_EVENT 38
#define ceSoundPRIMAL1 39
#define ceSoundGAMEGAME 40
#define ceSoundWARP1 41
#define ceSoundHITFLAG 42
#define ceSoundALSHORN 43
#define ceSoundSHIPEXPLODE 44
#define ceSoundENGINEHIT1 45
#define ceSoundCAPTURE_PICKUP 46
#define ceSoundALL_YOUR_BASE 47
#define ceSoundHA_HA_HA 48
#define ceSoundCHESS2 49
#define ceSoundPLAYGAME 50
#define ceSoundLOGOFF 51
#define ceSoundACT_OF_GOD 52
#define ceSoundASH 53
#define ceSoundDOCKING 54
#define ceSoundGASUP 55
#if AOA_VERSION >= AOA_2_9_2
#define ceSoundTORPEDO_FIRE 56
#endif

// The moods of the background music (CMusicEngine::SetMood). Most follow the
// strength of the shields in percent; each missile after the own ship takes one
// off. The two calm ones only come from the station or the command for it.
#define MUSICMOOD_SHIELDS_UNDER_10 0
#define MUSICMOOD_SHIELDS_UNDER_20 1
#define MUSICMOOD_SHIELDS_UNDER_30 2
#define MUSICMOOD_SHIELDS_UNDER_40 3  // also without shields
#define MUSICMOOD_SHIELDS_UNDER_60 4
#define MUSICMOOD_START 5
#define MUSICMOOD_SAFE_ZONE 6
#define MUSICMOOD_SHIELDS_UNDER_80 7
#define MUSICMOOD_SHIELDS_FULL 8
#define MUSICMOOD_CALM_LONG 9
#define MUSICMOOD_CALM 10
#define MUSICMOOD_COUNT 12

#define SOUND_VOLUME_FULL 0xFFu  // for CAOASound::SetVolume

enum {
#if AOA_VERSION >= AOA_2_9_2
  ceSoundSTREAMBUFFER = 57,  // the music
#else
  ceSoundSTREAMBUFFER = 56,  // the music
#endif
  SOUND_STREAM_END = ceSoundSTREAMBUFFER + 1,
  SOUND_COUNT = SOUND_STREAM_END + 1,
  SOUND_LIST_END = SOUND_COUNT,  // ends the lists of sounds
  SOUND_LAYERS = 3  // buffers of a sound that can play more than once at a time
};

#define SOUND_NAME_LEN 0x40
#define WAVE_TAG_LEN 4        // of the four letters in front of a part
#define FULL_VOLUME_F 255.0f  // of SetVolume

// The start of a .wav file.
struct SWaveHeader {
  char m_acRiff[WAVE_TAG_LEN];    // +0x00
  DWORD m_dwRiffSize;             // +0x04
  char m_acWave[WAVE_TAG_LEN];    // +0x08
  char m_acFormat[WAVE_TAG_LEN];  // +0x0C
  DWORD m_dwFormatSize;           // +0x10
  short m_sFormatTag;             // +0x14
  short m_sChannels;              // +0x16
  DWORD m_dwSamplesPerSec;        // +0x18
  int m_iBytesPerSec;             // +0x1C
  WORD m_wBlockAlign;             // +0x20
  WORD m_wBitsPerSample;          // +0x22
  char m_acData[WAVE_TAG_LEN];    // +0x24
  int m_iDataSize;                // +0x28
};

// Plays the sounds, and unpacks them from .mp3 to .wav with the Xaudio player.
// VTABLE: AOA_2_8_0 0x59D270
class CAOASound : public XaudioPlayer {
 public:
  CAOASound(HINSTANCE hInstance);  // 0x492B30
  virtual ~CAOASound();            // 0x492BC0

  // Check the list of unpacked sounds; false when some are missing or out of
  // date, and then MakeSFXCurrent unpacks them, the next one each time.
  bool IsSFXCurrent(const char* pcList);    // 0x492CF0
  void MakeSFXCurrent(const char* pcList);  // 0x492F80
  void SetMuted(bool bMuted);               // 0x493570
  void StartStreams();                      // 0x4935E0
  void InitSound();                         // 0x493610
  // A sound streamed from a file (names from the log texts).
  void CreateStreamBuffer(int iSound, SWaveHeader* psHeader,
                          int iBytes);  // 0x493740
  void PlayBuffer(int iSound,
                  bool bLoop);  // 0x4937E0 plays it from where it is
  void ReadSound(const char* pcName, int iSound);  // 0x4938C0
  // a buffer of iBytes, or one for each layer
  void CreateBuffer(int iSound, int iBytes, DWORD dwSamplesPerSec,
                    WORD wBitsPerSample, WORD wBlockAlign,
                    bool bStereo);  // 0x493C40
  void Stop(int iSound);            // 0x493F30
  // plays it from the start; bVary changes its pitch a little
  void Play(int iSound, bool bLoop, bool bVary);  // 0x493FE0
  void SetVolume(int iSound, BYTE ucVolume);      // 0x494290
  void SetPan(int iSound, char cPan);             // 0x494370
  // Whether sound iSound at pTo is heard from pFrom, and sets its volume and
  // pan (name from its log text).
  bool SetSoundByKinetics(int iSound, struct SShipState* pFrom,
                          struct SShipState* pTo);  // 0x494440
  // the layer to play at lVolume next, also in m_iLayer; -1 if all are busy
  // with louder ones
  int FindLayer(int iSound, long lVolume);  // 0x494660
  // whether it can be played; reads it when it is not loaded
  bool IsReady(int iSound);          // 0x494770
  int GetWritePosition(int iSound);  // 0x494800
  int GetPlayPosition(int iSound);   // 0x494870
  void StreamChunkFromFile(int iSound, FILE* pFile, int iBytes,
                           int iPos);  // 0x4948E0
  CSoundNames* GetNames() { return m_pcNames; }
  void LogError(HRESULT hResult, const char* pcFile,
                int iLine);  // 0x4949F0
  void OpenData();           // 0x494C00

  virtual void OnNotifyInputPosition(unsigned long ulOffset,
                                     unsigned long ulRange);  // 0x494C80
  virtual void OnNotifyPlayerState(XA_PlayerState eState);    // 0x494CB0
  virtual void OnNotifyNack(XA_NackInfo* psInfo);             // 0x494CC0
  virtual void OnNotifyReady();                               // 0x494CF0
  void OnTranslated();                                        // 0x494D10

  int GetSoundCount() { return m_iSoundCount; }
  int GetSoundsDone() { return m_iSoundsDone; }
  int GetPercent() { return m_iPercent; }

  bool m_bInit;   // +0x14
  bool m_bMuted;  // +0x15
  bool m_bUnused;
  bool m_bTranslating;  // +0x17 set while the player unpacks a sound
  bool m_bTranslated;   // +0x18 set after the last one
  DWORD m_dwUnusedA;
  CDataHandler* m_pcData;  // +0x20 sounds.aoa
  CSoundNames* m_pcNames;  // +0x24
  DWORD m_dwUnusedB;
  int* m_piFileSizes;                 // +0x2C of each sound, less 0x34
  DWORD m_adwFrequency[SOUND_COUNT];  // +0x30
  DWORD m_dwUnusedC;
  bool m_abLoaded[SOUND_COUNT];  // +0x11C
  int m_aiSize[SOUND_COUNT];     // +0x158 bytes of sound data
  int m_iSoundCount;             // +0x240 sounds to unpack
  int m_iSoundsDone;             // +0x244
  int m_iPercent;                // +0x248 of the current sound
  DWORD m_dwUnusedD;
  FILE* m_pfList;                      // +0x250 the list of unpacked sounds
  char m_acSoundFile[SOUND_NAME_LEN];  // +0x254 name of the current sound
  int m_iLayer;                        // +0x294 the one to play next, or -1
  DWORD m_dwUnusedE;                   // +0x298
};
extern CAOASound* g_pcSound;  // 0x5E34F0

#endif
