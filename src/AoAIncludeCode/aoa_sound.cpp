#line 2 "D:\\dv\\aoa\\Src\\AoAIncludeCode\\aoa_sound.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\Src\\AoAIncludeCode\\aoa_sound.cpp"
#endif
// CAOASound: the game's sounds, played with DirectSound
// (original: D:\dv\aoa\Src\AoAIncludeCode\aoa_sound.cpp, 0x492B30-0x494E6F).

// the headers below need these first
#include <dsound.h>
#include <mmsystem.h>
#include <stdio.h>
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAGame.h"
#include "AoA_Notify.hpp"
#include "DataFile.hpp"
#include "Random.hpp"
#include "SoundNames.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "Timer.hpp"  // not used here, it only sets the number of declarations
#endif
#include "aoa_sound.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "Localization.hpp"  // not used here, it only sets the number of declarations
#endif
#pragma comment(lib, "dsound.lib")

#define SOUND_RANGE 40000.0f  // farther away than that nothing is heard

#if AOA_VERSION >= AOA_2_8_2
#define MUSIC_WAV "music.wav"
#define MUSIC_MP3 "music.mp3"
#endif

extern HWND g_hMain;                   // 0x5E34D4
extern CRandom* g_pcRandom;            // 0x5E34EC
extern const char* g_apcSoundNames[];  // 0x5D97E0 (SoundNames.cpp)
long GetFileLength(FILE* pf);          // 0x56D650
void RefreshUpdateWnd();               // 0x445AB0

// The sounds with SOUND_LAYERS buffers, the streamed ones, and those that
// InitSound should load.
// GLOBAL: AOA_2_8_0 0x5CEEAC
static BYTE s_aucLayered[] = {
    ceSoundGUN1,     ceSoundGUN3,    ceSoundGUN4,    ceSoundGUN5,
    ceSoundGUN6,     ceSoundGUN7,    ceSoundCANNON1, ceSoundMISSILEFIRE1,
    ceSoundCOLLIDE2, ceSoundIMPACT1, SOUND_LIST_END};
// GLOBAL: AOA_2_8_0 0x5CEEB8
static BYTE s_aucStreams[] = {ceSoundSTREAMBUFFER, SOUND_LIST_END};
// GLOBAL: AOA_2_8_0 0x5CEEBC
static BYTE s_aucPreload[] = {
    ceSoundSHIPEXPLODE, ceSoundGUN1,         ceSoundGUN2,
    ceSoundGUN3,        ceSoundGUN4,         ceSoundGUN5,
    ceSoundGUN6,        ceSoundGUN7,         ceSoundCANNON1,
    ceSoundSHIPEXPLODE, ceSoundMISSILEFIRE1, ceSoundMISSILEALARM1,
    ceSoundCOLLIDE2,    ceSoundIMPACT1,      ceSoundALARM1,
    ceSoundWARNING1,    ceSoundWARP1,        ceSoundHITFLAG,
    SOUND_LIST_END};

// GLOBAL: AOA_2_8_0 0x5E3954
static IDirectSoundBuffer* s_apBuffers[SOUND_COUNT] = {NULL};
// GLOBAL: AOA_2_8_0 0x5E3A3C
static HRESULT s_hResult = 0;  // of the last call
// GLOBAL: AOA_2_8_0 0x5E3A40
static IDirectSoundBuffer** s_appLayers[SOUND_COUNT] = {
    NULL};  // SOUND_LAYERS each
// GLOBAL: AOA_2_8_0 0x5E3B28
static IDirectSound* s_pDirectSound = NULL;

#define LAYER_ANY_VOLUME 0xFF    // FindLayer takes the quietest at any volume
#define SOUND_ENTRY_EXTRA 0x34u  // what an entry holds beside the samples
#define SHOT_PITCH_VARY 600.0f   // Hz up and down, for sounds with layers
#define PITCH_VARY 500.0f        // and for the others
#define SILENCE 10000.0f         // hundredths of a dB, -DSBVOLUME_MIN
#define LOUDEST_DROP 2   // the nearest sound is so much lower than the file
#define PAN_STEPS 128    // SetPan's number for one side only
#define PROGRESS_STEP 5  // percent between two redraws

// Logs what went wrong with a DirectSound call.
#define CHECK_SOUND(call) \
  s_hResult = call;       \
  if (s_hResult != DS_OK) LogError(s_hResult, __FILE__, __LINE__);

// The same, and gives up.
#define CHECK_SOUND_RETURN(call)             \
  s_hResult = call;                          \
  if (s_hResult != DS_OK) {                  \
    LogError(s_hResult, __FILE__, __LINE__); \
    return;                                  \
  }

// Whether several of this sound may play at once.
static bool IsLayered(int iSound) {
  for (int i = 0; s_aucLayered[i] != SOUND_LIST_END; i++)
    if (iSound == s_aucLayered[i]) return true;
  return false;
}

// FUNCTION: AOA_2_8_0 0x492B30
// ??0CAOASound@@QAE@PAUHINSTANCE__@@@Z
CAOASound::CAOASound(HINSTANCE hInstance) : XaudioPlayer(hInstance) {
  m_bInit = false;
  m_bMuted = false;
  m_piFileSizes = NULL;
  m_iPercent = 0;
  m_iLayer = -1;
  m_pcData = NULL;
  m_pcNames = NULL;
  for (int i = 0; i < SOUND_COUNT; i++) {
    s_apBuffers[i] = NULL;
    m_abLoaded[i] = false;
    s_appLayers[i] = NULL;
  }
  m_pfList = NULL;
  m_bTranslating = false;
  m_bTranslated = false;
}

// SYNTHETIC: AOA_2_8_0 0x492BA0
// ??_GCAOASound@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x492BC0
// ??1CAOASound@@UAE@XZ
CAOASound::~CAOASound() {
  if (m_bInit) {
    for (unsigned int i = 0u; i < SOUND_COUNT; i++) {
      if (s_appLayers[i]) {
        for (int j = 0; j < SOUND_LAYERS; j++)
          if (s_appLayers[i][j]) s_appLayers[i][j]->Release();
        SAFE_DELETE_ARRAY(s_appLayers[i]);
      }
      if (s_apBuffers[i]) {
        Stop(i);
        s_apBuffers[i]->Release();
      }
    }
    if (s_pDirectSound) s_pDirectSound->Release();
  }
  if (m_pfList) fclose(m_pfList);
  SAFE_DELETE(m_pcData);
  SAFE_DELETE_ARRAY(m_piFileSizes);
  SAFE_DELETE(m_pcNames);
}

// FUNCTION: AOA_2_8_0 0x492CF0
// ?IsSFXCurrent@CAOASound@@QAE_NPBD@Z
bool CAOASound::IsSFXCurrent(const char* pcList) {
  char acSource[OBJECT_NAME_LEN];
  char acName[SOUND_NAME_LEN];
  unsigned int uCheck;

  m_bTranslating = false;
  m_bTranslated = false;
  OpenData();
  if (m_pcData && m_pcData->IsValid()) {
    if (m_pfList) fclose(m_pfList);
    m_pfList = fopen(pcList, "r");
    if (m_pfList) {
      m_iSoundCount = 0;
      m_iSoundsDone = 0;
      m_iPercent = 0;
      while (fscanf(m_pfList, "%s %s %x", acSource, acName, &uCheck) > 0) {
        if (acName[strlen(acName) - 1u] == '~') {
          acName[strlen(acName) - 1u] = '\0';
          strcpy(m_acSoundFile, acName);
          CDataFile cFile;
          if (cFile.Open(acName, FILE_READ | FILE_BINARY) != DATAFILE_OK ||
              uCheck != cFile.m_uSize)
            m_iSoundCount++;
        } else {
          strcpy(m_acSoundFile, acName);
          if (!m_pcData->GetEntrySize(acName, NULL) ||
              m_pcData->GetEntryCrc(acName) != uCheck)
            m_iSoundCount++;
        }
        RefreshUpdateWnd();
      }
      RefreshUpdateWnd();
      fclose(m_pfList);
      m_pfList = NULL;
      bool bDone = m_iSoundCount == 0;
      return bDone;
    }
  } else
    g_cLog.Printf("WARNING CAOASound::IsSFXCurrent bad sound datafile");
  return true;
}

// FUNCTION: AOA_2_8_0 0x492F80
// ?MakeSFXCurrent@CAOASound@@QAEXPBD@Z
void CAOASound::MakeSFXCurrent(const char* pcList) {
#if AOA_VERSION < AOA_2_8_2
  char acOutput[TEXT_LEN];
#endif
  char acSource[OBJECT_NAME_LEN];
  char acName[SOUND_NAME_LEN];
  unsigned int uCheck;

  if (m_iSoundCount == 0) {
    m_iSoundCount = 0;
    if (!m_pfList) {  // the original's slip: an open list stays open
      fclose(m_pfList);
      m_pfList = NULL;
    }
    return;
  }
  // open the list of the sounds, or go on with it: this function is called
  // again after each sound that was unpacked
  OpenData();
  if (m_pcData && m_pcData->IsValid()) {
    if (!m_pfList) {
      if (pcList) m_pfList = fopen(pcList, "r");
      if (!m_pfList) {
        m_iSoundCount = 0;
        return;
      }
    }
#if AOA_VERSION >= AOA_2_8_2
    // Each row holds the source, the name of the unpacked sound and its
    // checksum.
    // The sources are entries of the data file, only the music is a file.
    while (fscanf(m_pfList, "%s %s %x", acSource, acName, &uCheck) > 0) {
      if (!m_pcData->GetEntrySize(acSource, NULL) &&
          strcmp(acName, MUSIC_WAV) != 0) {
        g_cLog.Printf(
            "WARNING CAOASound::MakeSFXCurrent source <record> [%s] not found",
            acSource);
      } else {
        strcpy(m_acSoundFile, acName);
        RefreshUpdateWnd();
        if (strcmp(acName, MUSIC_WAV) == 0) {
          FILE* pf = fopen(MUSIC_WAV, "rb");
          if (!pf) {
            pf = fopen(MUSIC_MP3, "rb");
            if (pf) {
              fclose(pf);
              InputOpen(MUSIC_MP3);
              OutputOpen("wav:" MUSIC_WAV);
              m_bTranslating = true;
              XaudioPlayer::Play();
              return;
            }
          } else
            fclose(pf);
        } else if (m_pcData->GetEntryCrc(acName) != uCheck) {
          unsigned int uSize;
          char* pcData = m_pcData->GetEntry(acSource, &uSize);
          FILE* pf = fopen("~temp.mp3", "wb");
          if (!pf) {
            g_cLog.Printf("PANIC- could not open <~temp.mp3>");
            MakeSFXCurrent(NULL);
            return;
          }
          fwrite(pcData, uSize, 1u, pf);
          fclose(pf);
          delete pcData;
          InputOpen("~temp.mp3");
          OutputOpen("wav:~temp.wav");
          m_bTranslating = true;
          XaudioPlayer::Play();
          return;
        }
      }
      m_iSoundsDone++;
    }
#else
    // Each row holds the source, the name of the unpacked sound and a number to
    // check it by. A "~" behind the source or the name means a file, else it is
    // an entry of the data file. An entry is checked by its checksum, a file by
    // its size.
    while (fscanf(m_pfList, "%s %s %x", acSource, acName, &uCheck) > 0) {
      if (acSource[strlen(acSource) - 1u] == '~') {
        acSource[strlen(acSource) - 1u] = '\0';
        strcpy(m_acSoundFile, acName);
        RefreshUpdateWnd();
        if (acName[strlen(acName) - 1u] == '~') {
          acName[strlen(acName) - 1u] = '\0';
          CDataFile cFile;
          if (cFile.Open(acName, FILE_READ | FILE_BINARY) != DATAFILE_OK ||
              uCheck != cFile.m_uSize) {
            // the target is missing or old: unpack the file
            InputOpen(acSource);
            sprintf(acOutput, "wav:%s", acName);
            OutputOpen(acOutput);
            m_bTranslating = true;
            XaudioPlayer::Play();
            return;
          }
        } else if (m_pcData->GetEntryCrc(acName) != uCheck) {
          InputOpen(acSource);
          sprintf(acOutput, "wav:%s", acName);
          OutputOpen(acOutput);
          m_bTranslating = true;
          XaudioPlayer::Play();
          return;
        }
      } else if (!m_pcData->GetEntrySize(acSource, NULL)) {
        g_cLog.Printf(
            "WARNING CAOASound::MakeSFXCurrent source <record> [%s] not found",
            acSource);
        m_iSoundsDone++;
      } else {
        unsigned int uSize;
        strcpy(m_acSoundFile, acName);
        RefreshUpdateWnd();
        if (acName[strlen(acName) - 1u] == '~') {
          acName[strlen(acName) - 1u] = '\0';
          CDataFile cFile;
          if (cFile.Open(acName, FILE_READ | FILE_BINARY) != DATAFILE_OK ||
              uCheck != cFile.m_uSize) {
            // an entry is written to a file first, which is then unpacked
            char* pcData = m_pcData->GetEntry(acSource, &uSize);
            FILE* pf = fopen("~temp.mp3", "wb");
            if (!pf) {
              g_cLog.Printf("PANIC- could not open <~temp.mp3>");
              MakeSFXCurrent(NULL);
              return;
            }
            fwrite(pcData, uSize, 1u, pf);
            fclose(pf);
            delete pcData;
            InputOpen("~temp.mp3");
            OutputOpen("wav:~temp.wav");
            m_bTranslating = true;
            XaudioPlayer::Play();
            return;
          }
        } else if (m_pcData->GetEntryCrc(acName) != uCheck) {
          char* pcData = m_pcData->GetEntry(acSource, &uSize);
          FILE* pf = fopen("~temp.mp3", "wb");
          if (!pf) {
            g_cLog.Printf("PANIC- could not open <~temp.mp3>");
            MakeSFXCurrent(NULL);
            return;
          }
          fwrite(pcData, uSize, 1u, pf);
          fclose(pf);
          delete pcData;
          InputOpen("~temp.mp3");
          OutputOpen("wav:~temp.wav");
          m_bTranslating = true;
          XaudioPlayer::Play();
          return;
        }
      }
    }
#endif
    // the end of the list: everything is unpacked
    _unlink("~temp.mp3");
    _unlink("~temp.wav");
    m_bTranslated = true;
    m_iSoundCount = 0;
    RefreshUpdateWnd();
  } else
    g_cLog.Printf("WARNING CAOASound::IsSFXCurrent bad sound datafile");
}

// FUNCTION: AOA_2_8_0 0x493570
// ?SetMuted@CAOASound@@QAEX_N@Z
void CAOASound::SetMuted(bool bMuted) {
  int i;
  if (bMuted) {
    for (i = 0; s_aucStreams[i] != SOUND_LIST_END; i++) Stop(s_aucStreams[i]);
  } else {
    for (i = 0; s_aucStreams[i] != SOUND_LIST_END; i++)
      PlayBuffer(s_aucStreams[i], true);
  }
  m_bMuted = bMuted;
}

// FUNCTION: AOA_2_8_0 0x4935E0
// ?StartStreams@CAOASound@@QAEXXZ
void CAOASound::StartStreams() {
  for (int i = 0; s_aucStreams[i] != SOUND_LIST_END; i++)
    PlayBuffer(s_aucStreams[i], true);
}

// FUNCTION: AOA_2_8_0 0x493610
// ?InitSound@CAOASound@@QAEXXZ
void CAOASound::InitSound() {
  if (m_bInit) {
    g_cLog.Printf(
        "WARNING CAOASound::InitSound called when already initted. exiting");
    return;
  }
  OpenData();
  if (m_pcData && m_pcData->IsValid()) {
    m_piFileSizes = new int[SOUND_COUNT];
#line LINE_IN(514, 554, 554)
    CHECK_SOUND_RETURN(DirectSoundCreate(NULL, &s_pDirectSound, NULL));

#line LINE_IN(515, 555, 555)
    CHECK_SOUND_RETURN(
        s_pDirectSound->SetCooperativeLevel(g_hMain, DSSCL_NORMAL));
    // The original's slip: it loads as many sounds as the list has, but the
    // first ones, not those in the list. The others are read when they are
    // played.
    for (int i = 0; s_aucPreload[i] != SOUND_LIST_END; i++) {
      if (!m_abLoaded[i]) {
        ReadSound(g_apcSoundNames[i], i);
        m_abLoaded[i] = true;
      } else
        g_cLog.Printf(
            "WARNING CAOASound::InitSound already loaded on preload call: [%s]",
            g_apcSoundNames[i]);
    }
    m_bInit = true;
    return;
  }
  g_cLog.Printf("WARNING CAOASound::InitSound sounds.aoa not valid datafile");
}

// FUNCTION: AOA_2_8_0 0x493740
// ?CreateStreamBuffer@CAOASound@@QAEXHPAUSWaveHeader@@H@Z
void CAOASound::CreateStreamBuffer(int iSound, SWaveHeader* psHeader,
                                   int iBytes) {
  if (!m_bInit) {
    g_cLog.Printf(
        "CAOASound::CreateStreamBuffer called but sound not Initilized");
    return;
  }
  if (iSound >= ceSoundSTREAMBUFFER && iSound < SOUND_STREAM_END) {
    if (m_abLoaded[iSound]) {
      g_cLog.Printf("CAOASound::CreateStreamBuffer already loaded [%d]",
                    iSound);
      return;
    }
    CreateBuffer(iSound, iBytes, psHeader->m_dwSamplesPerSec,
                 psHeader->m_wBitsPerSample, psHeader->m_wBlockAlign,
                 psHeader->m_sChannels > 1);
    m_abLoaded[iSound] = true;
    return;
  }
  g_cLog.Printf("CAOASound::CreateStreamBuffer invalid buffer [%d]", iSound);
}

// FUNCTION: AOA_2_8_0 0x4937E0
// ?PlayBuffer@CAOASound@@QAEXH_N@Z
void CAOASound::PlayBuffer(int iSound, bool bLoop) {
  if (!IsReady(iSound)) return;
  DWORD dwFlags = bLoop ? DSBPLAY_LOOPING : 0u;
  if (IsLayered(iSound)) {
    if (m_iLayer < 0 && FindLayer(iSound, LAYER_ANY_VOLUME) == -1) return;
#line LINE_IN(585, 625, 625)
    CHECK_SOUND_RETURN(s_appLayers[iSound][m_iLayer]->Play(0u, false, dwFlags));
    m_iLayer = -1;
  } else {
#line LINE_IN(591, 631, 631)
    CHECK_SOUND(s_apBuffers[iSound]->Play(0u, false, dwFlags));
  }
}

// FUNCTION: AOA_2_8_0 0x4938C0
// ?ReadSound@CAOASound@@QAEXPBDH@Z
void CAOASound::ReadSound(const char* pcName, int iSound) {
  char* pcData;
  unsigned int uSize;
  DWORD dwFrequency;
  void* pvData1;
  void* pvData2;
  DWORD dwBytes1;
  DWORD dwBytes2;

  if (iSound == ceSoundSTREAMBUFFER) {
    g_cLog.Printf(
        "WARNING CAOASound::ReadSound tried to load ceSoundSTREAMBUFFER");
    return;
  }
  FILE* pf = fopen(pcName, "rb");
  if (pf) {
    g_cLog.Printf("[AOA_SOUND] found alternate to [%s]", pcName);
    uSize = GetFileLength(pf);
    char* pcBuffer = new char[uSize];
    fread(pcBuffer, 1u, uSize, pf);
    fclose(pf);
    pcData = pcBuffer;
  } else {
    if (!m_pcData->GetEntrySize(pcName, &uSize)) return;
    pcData = m_pcData->GetEntry(pcName, NULL);
  }
  m_piFileSizes[iSound] = uSize - SOUND_ENTRY_EXTRA;
  SWaveHeader* psHeader = (SWaveHeader*)pcData;
  int iBytes = psHeader->m_iDataSize - sizeof(SWaveHeader);
  m_aiSize[iSound] = iBytes;
  CreateBuffer(iSound, iBytes, psHeader->m_dwSamplesPerSec,
               psHeader->m_wBitsPerSample, psHeader->m_wBlockAlign,
               psHeader->m_sChannels > 1);
  dwFrequency = 0u;
  if (IsLayered(iSound)) {
    for (int i = 0; i < SOUND_LAYERS; i++) {
      // clang-format off: the text is compiled
#line LINE_IN(679, 719, 719)
      CHECK_SOUND_RETURN(s_appLayers[iSound][i]->Lock(0u, iBytes, &pvData1, &dwBytes1, &pvData2, &dwBytes2, 0u));
      // clang-format on
      if (dwBytes1 != iBytes)
        g_cLog.Printf(
            "WARNING CAOASound::ReadSound came back with 1[%ld] and 2[%ld] for "
            "size [%ld]",
            dwBytes1, dwBytes2, iBytes);
      else
        memcpy(pvData1, pcData + sizeof(SWaveHeader), dwBytes1);
      if (dwBytes2 > 0u)
        g_cLog.Printf(
            "WARNING CAOASound::ReadSound came back with 1[%ld] and 2[%ld] for "
            "sizes (expected 2 to be zero)",
            dwBytes1, dwBytes2);
#line LINE_IN(697, 737, 737)
      CHECK_SOUND_RETURN(
          s_appLayers[iSound][i]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
      s_appLayers[iSound][i]->GetFrequency(&dwFrequency);
    }
  } else {
    // clang-format off: the text is compiled
#line LINE_IN(705, 745, 745)
    CHECK_SOUND_RETURN(s_apBuffers[iSound]->Lock(0u, iBytes, &pvData1, &dwBytes1,
                                                 &pvData2, &dwBytes2, 0u));
    // clang-format on
    if (dwBytes1 != iBytes)
      g_cLog.Printf(
          "WARNING CAOASound::ReadSound came back with 1[%ld] and 2[%ld] for "
          "size [%ld]",
          dwBytes1, dwBytes2, iBytes);
    else
      memcpy(pvData1, pcData + sizeof(SWaveHeader), dwBytes1);
    if (dwBytes2 > 0u)
      g_cLog.Printf(
          "WARNING CAOASound::ReadSound came back with 1[%ld] and 2[%ld] for "
          "sizes (expected 2 to be zero)",
          dwBytes1, dwBytes2);
#line LINE_IN(726, 766, 766)
    CHECK_SOUND_RETURN(
        s_apBuffers[iSound]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
    s_apBuffers[iSound]->GetFrequency(&dwFrequency);
  }
  m_adwFrequency[iSound] = dwFrequency;
  m_abLoaded[iSound] = true;
  if (pcData) delete[] pcData;
}

// FUNCTION: AOA_2_8_0 0x493C40
// ?CreateBuffer@CAOASound@@QAEXHHKGG_N@Z
void CAOASound::CreateBuffer(int iSound, int iBytes, DWORD dwSamplesPerSec,
                             WORD wBitsPerSample, WORD wBlockAlign,
                             bool bStereo) {
  PCMWAVEFORMAT sFormat;
  DSBUFFERDESC sDesc;
  void* pvData1;
  void* pvData2;
  DWORD dwBytes1;
  DWORD dwBytes2;

  memset(&sFormat, 0, sizeof(sFormat));
  sFormat.wf.wFormatTag = WAVE_FORMAT_PCM;
  sFormat.wf.nChannels = bStereo ? 2u : 1u;
  sFormat.wf.nSamplesPerSec = dwSamplesPerSec;
  sFormat.wf.nBlockAlign = wBlockAlign;
  sFormat.wf.nAvgBytesPerSec = wBlockAlign * dwSamplesPerSec;
  sFormat.wBitsPerSample = wBitsPerSample;
  memset(&sDesc, 0, sizeof(sDesc));
  sDesc.dwSize = sizeof(sDesc);
  sDesc.dwFlags = DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME;
  sDesc.dwBufferBytes = iBytes;
  sDesc.lpwfxFormat = (WAVEFORMATEX*)&sFormat;
  if (IsLayered(iSound)) {
    int i;
    if (s_appLayers[iSound]) {
      for (i = 0; i < SOUND_LAYERS; i++)
        if (s_appLayers[iSound][i]) s_appLayers[iSound][i]->Release();
      SAFE_DELETE_ARRAY(s_appLayers[iSound]);
    }
    s_appLayers[iSound] = new IDirectSoundBuffer*[SOUND_LAYERS];
    for (i = 0; i < SOUND_LAYERS; i++) s_appLayers[iSound][i] = NULL;
    for (i = 0; i < SOUND_LAYERS; i++) {
      // clang-format off: the text is compiled
#line LINE_IN(779, 819, 819)
      CHECK_SOUND_RETURN(s_pDirectSound->CreateSoundBuffer(&sDesc, &s_appLayers[iSound][i], NULL));
      // clang-format on
      // clang-format off: the text is compiled
#line LINE_IN(780, 820, 820)
      CHECK_SOUND_RETURN(s_appLayers[iSound][i]->Lock(0u, iBytes, &pvData1, &dwBytes1, &pvData2, &dwBytes2, 0u));
      // clang-format on
      memset(pvData1, 0, dwBytes1);
      CHECK_SOUND_RETURN(
          s_appLayers[iSound][i]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
    }
  } else {
#line LINE_IN(789, 829, 829)
    CHECK_SOUND_RETURN(
        s_pDirectSound->CreateSoundBuffer(&sDesc, &s_apBuffers[iSound], NULL));

    // clang-format off: the text is compiled
#line LINE_IN(792, 832, 832)
    CHECK_SOUND_RETURN(s_apBuffers[iSound]->Lock(0u, iBytes, &pvData1, &dwBytes1,
                                                 &pvData2, &dwBytes2, 0u));
    // clang-format on
    memset(pvData1, 0, dwBytes1);
    CHECK_SOUND_RETURN(
        s_apBuffers[iSound]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
  }
}

// FUNCTION: AOA_2_8_0 0x493F30
// ?Stop@CAOASound@@QAEXH@Z
void CAOASound::Stop(int iSound) {
  if (!IsReady(iSound)) return;
  if (IsLayered(iSound)) {
    for (int i = 0; i < SOUND_LAYERS; i++) {
#line LINE_IN(811, 851, 851)
      CHECK_SOUND_RETURN(s_appLayers[iSound][i]->Stop());
    }
  } else {
#line LINE_IN(816, 856, 856)
    CHECK_SOUND(s_apBuffers[iSound]->Stop());
  }
}

// FUNCTION: AOA_2_8_0 0x493FE0
// ?Play@CAOASound@@QAEXH_N0@Z
void CAOASound::Play(int iSound, bool bLoop, bool bVary) {
  if (!IsReady(iSound)) return;
  DWORD dwFlags = bLoop ? DSBPLAY_LOOPING : 0u;
  if (IsLayered(iSound)) {
    if (m_iLayer < 0 && FindLayer(iSound, LAYER_ANY_VOLUME) == -1) return;
    if (bVary) {
      float fVary = g_pcRandom->Ran1() * (2.0f * SHOT_PITCH_VARY + 1.0f);
      s_appLayers[iSound][m_iLayer]->SetFrequency(
          m_adwFrequency[iSound] + (int)(fVary - SHOT_PITCH_VARY));
    }
#line LINE_IN(843, 883, 883)
    CHECK_SOUND_RETURN(s_appLayers[iSound][m_iLayer]->SetCurrentPosition(0u));
    CHECK_SOUND_RETURN(s_appLayers[iSound][m_iLayer]->Play(0u, false, dwFlags));
    m_iLayer = -1;
  } else {
    if (bVary) {
      float fVary = g_pcRandom->Ran1() * (2.0f * PITCH_VARY + 1.0f);
      s_apBuffers[iSound]->SetFrequency(m_adwFrequency[iSound] +
                                        (int)(fVary - PITCH_VARY));
    }
#line LINE_IN(857, 897, 897)
    CHECK_SOUND_RETURN(s_apBuffers[iSound]->SetCurrentPosition(0u));
    CHECK_SOUND(s_apBuffers[iSound]->Play(0u, false, dwFlags));
  }
}

// FUNCTION: AOA_2_8_0 0x494290
// ?SetVolume@CAOASound@@QAEXHE@Z
void CAOASound::SetVolume(int iSound, BYTE ucVolume) {
  if (!IsReady(iSound)) return;
  float fVolume = ucVolume * (1.0f / FULL_VOLUME_F);
  int iVolume = (int)(fVolume * SILENCE - SILENCE);
  if (IsLayered(iSound)) {
    if (m_iLayer < 0 && FindLayer(iSound, iVolume) == -1) return;
#line LINE_IN(884, 924, 924)
    CHECK_SOUND(s_appLayers[iSound][m_iLayer]->SetVolume(iVolume));
  } else {
#line LINE_IN(888, 928, 928)
    CHECK_SOUND(s_apBuffers[iSound]->SetVolume(iVolume));
  }
}

// FUNCTION: AOA_2_8_0 0x494370
// ?SetPan@CAOASound@@QAEXHD@Z
void CAOASound::SetPan(int iSound, char cPan) {
  if (!IsReady(iSound)) return;
  if (IsLayered(iSound)) {
    if (m_iLayer < 0 && FindLayer(iSound, LAYER_ANY_VOLUME) == -1) return;
    // clang-format off: the text is compiled
#line LINE_IN(909, 949, 949)
    CHECK_SOUND(
        s_appLayers[iSound][m_iLayer]->SetPan(cPan * (DSBPAN_RIGHT / PAN_STEPS)));
    // clang-format on
  } else {
#line LINE_IN(914, 954, 954)
    CHECK_SOUND(s_apBuffers[iSound]->SetPan(cPan * (DSBPAN_RIGHT / PAN_STEPS)));
  }
}

// FUNCTION: AOA_2_8_0 0x494440
// ?SetSoundByKinetics@CAOASound@@QAE_NHPAUSShipState@@0@Z
bool CAOASound::SetSoundByKinetics(int iSound, SShipState* pFrom,
                                   SShipState* pTo) {
  if (!IsReady(iSound)) return false;
  float fDistance = pTo->DistanceTo(pFrom);
  if (fDistance >= SOUND_RANGE) return false;
  int iVolume;
  if (fDistance == 0.0f)
    iVolume = -LOUDEST_DROP;
  else
    iVolume = (int)((1.0f - fDistance * (1.0f / SOUND_RANGE)) *
                        (SILENCE - (float)LOUDEST_DROP) -
                    SILENCE);
  {
    long lOldVolume = 0;
    if (!IsLayered(iSound)) s_apBuffers[iSound]->GetVolume(&lOldVolume);
    if (IsLayered(iSound)) {
      if (m_iLayer < 0 && FindLayer(iSound, iVolume) == -1) return false;
    } else {
      DWORD dwStatus;
      if (IsReady(iSound) && !IsLayered(iSound)) {
        s_hResult = s_apBuffers[iSound]->GetStatus(&dwStatus);
        if (s_hResult != DS_OK)
#line LINE_IN(1214, 1254, 1254)
          LogError(s_hResult, __FILE__, __LINE__);
        else if (((BYTE&)dwStatus &= DSBSTATUS_PLAYING) && iVolume < lOldVolume)
          return false;
      }
      s_apBuffers[iSound]->SetVolume(DSBVOLUME_MAX);
      s_apBuffers[iSound]->Stop();
      s_apBuffers[iSound]->SetVolume(iVolume);
    }
  }
  float fTempX = (pTo->m_vPos.x - pFrom->m_vPos.x) * pFrom->m_aafAxis[0][0] +
                 (pTo->m_vPos.y - pFrom->m_vPos.y) * pFrom->m_aafAxis[1][0] +
                 (pTo->m_vPos.z - pFrom->m_vPos.z) * pFrom->m_aafAxis[2][0];
  if (fTempX < -SOUND_RANGE || fTempX > SOUND_RANGE) {
    g_cLog.Printf("WARNING: Bad fTempX in SetSoundByKinetics [%f]", fTempX);
    return false;
  }
  fTempX *= 1.0f / SOUND_RANGE;
  SetPan(iSound, (char)(fTempX * (float)PAN_STEPS));
  return true;
}

// FUNCTION: AOA_2_8_0 0x494660
// ?FindLayer@CAOASound@@QAEHHJ@Z
int CAOASound::FindLayer(int iSound, long lVolume) {
  m_iLayer = -1;
  if (!IsLayered(iSound)) return -1;
  int i;
  for (i = 0; i < SOUND_LAYERS; i++) {
    DWORD dwStatus;
    s_appLayers[iSound][i]->GetStatus(&dwStatus);
    if (!(dwStatus & DSBSTATUS_PLAYING)) {
      s_appLayers[iSound][i]->SetVolume(lVolume);
      m_iLayer = i;
      return i;
    }
  }
  for (i = 0; i < SOUND_LAYERS; i++) {
    long lOldVolume = 0;
    s_appLayers[iSound][i]->GetVolume(&lOldVolume);
    if (lOldVolume <= lVolume) {
      s_appLayers[iSound][i]->SetVolume(DSBVOLUME_MAX);
      s_appLayers[iSound][i]->Stop();
      s_appLayers[iSound][i]->SetVolume(lVolume);
      m_iLayer = i;
      return i;
    }
  }
  return m_iLayer;
}

// FUNCTION: AOA_2_8_0 0x494770
// ?IsReady@CAOASound@@QAE_NH@Z
bool CAOASound::IsReady(int iSound) {
  if (iSound < 0 || iSound >= SOUND_COUNT) return false;
  if (m_bMuted) return false;
  if (!m_bInit) return false;
  if (!m_abLoaded[iSound]) ReadSound(g_apcSoundNames[iSound], iSound);
  if (IsLayered(iSound)) {
    for (int i = 0; i < SOUND_LAYERS; i++)
      if (!s_appLayers[iSound][i]) return false;
  } else if (!s_apBuffers[iSound])
    return false;
  return true;
}

// FUNCTION: AOA_2_8_0 0x494800
// ?GetWritePosition@CAOASound@@QAEHH@Z
int CAOASound::GetWritePosition(int iSound) {
  if (!IsReady(iSound)) return 0;
  if (IsLayered(iSound)) {
    g_cLog.Printf(
        "WARNING CAOASound::GetWritePosition called for layered sound [%d]",
        iSound);
    return 0;
  }
  DWORD dwPos;
  s_apBuffers[iSound]->GetCurrentPosition(NULL, &dwPos);
  return dwPos;
}

// FUNCTION: AOA_2_8_0 0x494870
// ?GetPlayPosition@CAOASound@@QAEHH@Z
int CAOASound::GetPlayPosition(int iSound) {
  if (!IsReady(iSound)) return 0;
  if (IsLayered(iSound)) {
    g_cLog.Printf(
        "WARNING CAOASound::GetPlayPosition called for layered sound [%d]",
        iSound);
    return 0;
  }
  DWORD dwPos;
  s_apBuffers[iSound]->GetCurrentPosition(&dwPos, NULL);
  return dwPos;
}

// FUNCTION: AOA_2_8_0 0x4948E0
// ?StreamChunkFromFile@CAOASound@@QAEXHPAU_iobuf@@HH@Z
void CAOASound::StreamChunkFromFile(int iSound, FILE* pFile, int iBytes,
                                    int iPos) {
  void* pvData1;
  void* pvData2;
  DWORD dwBytes1;
  DWORD dwBytes2;

  if (!IsReady(iSound)) return;
  if (IsLayered(iSound)) {
    g_cLog.Printf(
        "WARNING CAOASound::StreamChunkFromFile called for layered sound [5d]",
        iSound);
    return;
  }
  // clang-format off: the text is compiled
#line LINE_IN(1192, 1232, 1232)
  CHECK_SOUND_RETURN(s_apBuffers[iSound]->Lock(iPos, iBytes, &pvData1, &dwBytes1, &pvData2, &dwBytes2, 0u));
  // clang-format on
  fread(pvData1, dwBytes1, 1u, pFile);
  if (dwBytes2) fread(pvData2, dwBytes2, 1u, pFile);
#line LINE_IN(1198, 1238, 1238)
  CHECK_SOUND(
      s_apBuffers[iSound]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
}

// FUNCTION: AOA_2_8_0 0x4949F0
// ?LogError@CAOASound@@QAEXJPBDH@Z
void CAOASound::LogError(HRESULT hResult, const char* pcFile, int iLine) {
  char acError[TEXT_LEN];
  switch (hResult) {
    case DSERR_ALLOCATED:
      strcpy(acError, "DSERR_ALLOCATED");
      break;
    case DSERR_CONTROLUNAVAIL:
      strcpy(acError, "DSERR_CONTROLUNAVAIL");
      break;
    case DSERR_INVALIDPARAM:
      strcpy(acError, "DSERR_INVALIDPARAM");
      break;
    case DSERR_INVALIDCALL:
      strcpy(acError, "DSERR_INVALIDCALL");
      break;
    case DSERR_GENERIC:
      strcpy(acError, "DSERR_GENERIC");
      break;
    case DSERR_PRIOLEVELNEEDED:
      strcpy(acError, "DSERR_PRIOLEVELNEEDED");
      break;
    case DSERR_OUTOFMEMORY:
      strcpy(acError, "DSERR_OUTOFMEMORY");
      break;
    case DSERR_BADFORMAT:
      strcpy(acError, "DSERR_BADFORMAT");
      break;
    case DSERR_UNSUPPORTED:
      strcpy(acError, "DSERR_UNSUPPORTED");
      break;
    case DSERR_NODRIVER:
      strcpy(acError, "DSERR_NODRIVER");
      break;
    case DSERR_ALREADYINITIALIZED:
      strcpy(acError, "DSERR_ALREADYINITIALIZED");
      break;
    case DSERR_NOAGGREGATION:
      strcpy(acError, "DSERR_NOAGGREGATION");
      break;
    case DSERR_BUFFERLOST:
      strcpy(acError, "DSERR_BUFFERLOST");
      break;
    case DSERR_OTHERAPPHASPRIO:
      strcpy(acError, "DSERR_OTHERAPPHASPRIO");
      break;
    case DSERR_UNINITIALIZED:
      strcpy(acError, "DSERR_UNINITIALIZED");
      break;
    default:
      strcpy(acError, "Unknown");
      break;
  }
  g_cLog.Printf("DirectSound Error %s in file %s at line %d", acError, pcFile,
                iLine);
}

// FUNCTION: AOA_2_8_0 0x494C00
// ?OpenData@CAOASound@@QAEXXZ
void CAOASound::OpenData() {
  if (!m_pcData) m_pcData = new CDataHandler("sounds.aoa", false);
  if (!m_pcNames) m_pcNames = new CSoundNames;
}

// FUNCTION: AOA_2_8_0 0x494C80
// ?OnNotifyInputPosition@CAOASound@@UAEXKK@Z
void CAOASound::OnNotifyInputPosition(unsigned long ulOffset,
                                      unsigned long ulRange) {
  m_iPercent = ulOffset * FULL_PERCENT / ulRange;
  if (m_iPercent % PROGRESS_STEP == 0) RefreshUpdateWnd();
}

// FUNCTION: AOA_2_8_0 0x494CB0
// ?OnNotifyPlayerState@CAOASound@@UAEXW4XA_PlayerState@@@Z
void CAOASound::OnNotifyPlayerState(XA_PlayerState eState) {
  if (eState == XA_PLAYER_STATE_EOS) OnTranslated();
}

// FUNCTION: AOA_2_8_0 0x494CC0
// ?OnNotifyNack@CAOASound@@UAEXPAUXA_NackInfo@@@Z
void CAOASound::OnNotifyNack(XA_NackInfo* psInfo) {
  g_cLog.Printf("WARNING CClueretDlg::OnNotifyNack Command %d failed\n[%s]",
                psInfo->command, xaudio_error_string(psInfo->code));
}

// FUNCTION: AOA_2_8_0 0x494CF0
// ?OnNotifyReady@CAOASound@@UAEXXZ
void CAOASound::OnNotifyReady() {
  SetPlayerMode(XA_PLAYER_MODE_OUTPUT_AUTO_CLOSE_ON_EOS);
}

// FUNCTION: AOA_2_8_0 0x494D10
// ?OnTranslated@CAOASound@@QAEXXZ
void CAOASound::OnTranslated() {
  m_iPercent = 0;
#if AOA_VERSION >= AOA_2_8_2
  if (m_acSoundFile[strlen(m_acSoundFile) - 1u] != '~' &&
      strcmp(m_acSoundFile, MUSIC_WAV) != 0) {
#else
  if (m_acSoundFile[strlen(m_acSoundFile) - 1u] != '~') {
#endif
    CDataFile* pcFile = new CDataFile;
    if (pcFile->Load("~temp.wav", FILE_READ | FILE_BINARY) == DATAFILE_OK)
      m_pcData->PutData(m_acSoundFile, pcFile->m_cData.GetBuffer(),
                        pcFile->GetSize(), 1u, DATA_CIPHER_FILE_KEY,
                        DATA_COMPRESS);
    delete pcFile;
#if AOA_VERSION >= AOA_2_8_2
    _unlink("~temp.wav");
    _unlink("~temp.mp3");
#else
    _unlink("~temp.mp3");
    _unlink("~temp.wav");
#endif
  }
  m_iSoundsDone++;
  if (m_iSoundCount > m_iSoundsDone)
    MakeSFXCurrent(NULL);
  else {
    m_iSoundCount = 0;
    m_iSoundsDone = 0;
    if (!m_pfList) {  // the original's slip: an open list stays open
      fclose(m_pfList);
      m_pfList = NULL;
    }
  }
}
