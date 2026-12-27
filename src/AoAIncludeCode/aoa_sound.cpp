#line 2 "D:\\dv\\aoa\\Src\\AoAIncludeCode\\aoa_sound.cpp"
// CAOASound: the game's sounds, played with DirectSound
// (original: D:\dv\aoa\Src\AoAIncludeCode\aoa_sound.cpp, 0x492b30-0x494e6f).
#include <stddef.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include <stdio.h>
#include <mmsystem.h>
#include <dsound.h>
#include "LogFile.hpp"
#include "Random.hpp"
#include "DataFile.hpp"
#include "AoAGame.h"
#include "AoA_Notify.hpp"
#include "SoundNames.hpp"
#include "aoa_sound.hpp"
#pragma comment(lib, "dsound.lib")

#define SOUND_FILE "D:\\dv\\aoa\\Src\\AoAIncludeCode\\aoa_sound.cpp"

extern HWND g_hMain;             // 0x5e34d4
extern CRandom* g_pcRandom;          // 0x5e34ec
extern const char* g_apcSoundNames[];   // 0x5d97e0 (SoundNames.cpp)
long GetFileLength(FILE* pf);       // 0x56d650
void RefreshUpdateWnd();            // 0x445ab0 (placeholder name)

// The sounds with SOUND_LAYERS buffers, the streamed ones, and those that Init loads.
// GLOBAL: AOA_2_8_0 0x5ceeac
static BYTE s_aucLayered[] = { 9, 11, 12, 13, 14, 15, 16, 2, 5, 6, SOUND_LIST_END };
// GLOBAL: AOA_2_8_0 0x5ceeb8
static BYTE s_aucStreams[] = { SOUND_STREAM, SOUND_LIST_END };
// GLOBAL: AOA_2_8_0 0x5ceebc
static BYTE s_aucPreload[] = { 44, 9, 10, 11, 12, 13, 14, 15, 16, 44, 2, 3, 5, 6, 1, 17, 41, 42, SOUND_LIST_END };

// GLOBAL: AOA_2_8_0 0x5e3954
static IDirectSoundBuffer*  s_apBuffers[SOUND_COUNT] = { NULL };
// GLOBAL: AOA_2_8_0 0x5e3a3c
static HRESULT              s_hResult = 0;              // of the last call
// GLOBAL: AOA_2_8_0 0x5e3a40
static IDirectSoundBuffer** s_appLayers[SOUND_COUNT] = { NULL }; // SOUND_LAYERS each
// GLOBAL: AOA_2_8_0 0x5e3b28
static IDirectSound*        s_pDirectSound = NULL;

// Logs what went wrong with a DirectSound call.
#define CHECK_SOUND(call) \
    s_hResult = call; \
    if (s_hResult != DS_OK) \
        LogError(s_hResult, SOUND_FILE, __LINE__);

// The same, and gives up.
#define CHECK_SOUND_RETURN(call) \
    s_hResult = call; \
    if (s_hResult != DS_OK) \
    { \
        LogError(s_hResult, SOUND_FILE, __LINE__); \
        return; \
    }

static bool IsLayered(int iSound)
{
    for (int i = 0; s_aucLayered[i] != SOUND_LIST_END; i++)
        if (iSound == s_aucLayered[i])
            return true;
    return false;
}

// FUNCTION: AOA_2_8_0 0x492b30
// ??0CAOASound@@QAE@PAUHINSTANCE__@@@Z
CAOASound::CAOASound(HINSTANCE hInstance) : XaudioPlayer(hInstance)
{
    m_bInit = false;
    m_bMuted = false;
    m_piFileSizes = NULL;
    m_iPercent = 0;
    m_iLayer = -1;
    m_pcData = NULL;
    m_pcNames = NULL;
    for (int i = 0; i < SOUND_COUNT; i++)
    {
        s_apBuffers[i] = NULL;
        m_abLoaded[i] = false;
        s_appLayers[i] = NULL;
    }
    m_pfList = NULL;
    m_bTranslating = false;
    m_bTranslated = false;
}

// SYNTHETIC: AOA_2_8_0 0x492ba0
// ??_GCAOASound@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x492bc0
// ??1CAOASound@@UAE@XZ
CAOASound::~CAOASound()
{
    if (m_bInit)
    {
        for (unsigned int i = 0; i < SOUND_COUNT; i++)
        {
            if (s_appLayers[i])
            {
                for (int j = 0; j < SOUND_LAYERS; j++)
                    if (s_appLayers[i][j])
                        s_appLayers[i][j]->Release();
                if (s_appLayers[i])
                {
                    delete [] s_appLayers[i];
                    s_appLayers[i] = NULL;
                }
            }
            if (s_apBuffers[i])
            {
                Stop(i);
                s_apBuffers[i]->Release();
            }
        }
        if (s_pDirectSound)
            s_pDirectSound->Release();
    }
    if (m_pfList)
        fclose(m_pfList);
    if (m_pcData)
    {
        delete m_pcData;
        m_pcData = NULL;
    }
    if (m_piFileSizes)
    {
        delete [] m_piFileSizes;
        m_piFileSizes = NULL;
    }
    if (m_pcNames)
    {
        delete m_pcNames;
        m_pcNames = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x492cf0
// ?IsSFXCurrent@CAOASound@@QAE_NPBD@Z
bool CAOASound::IsSFXCurrent(const char* pcList)
{
    char acSource[0x40];
    char acName[0x40];
    unsigned int uCheck;

    m_bTranslating = false;
    m_bTranslated = false;
    OpenData();
    if (m_pcData && m_pcData->IsValid())
    {
        if (m_pfList)
            fclose(m_pfList);
        m_pfList = fopen(pcList, "r");
        if (m_pfList)
        {
            m_iSoundCount = 0;
            m_iSoundsDone = 0;
            m_iPercent = 0;
            while (fscanf(m_pfList, "%s %s %x", acSource, acName, &uCheck) > 0)
            {
                if (acName[strlen(acName) - 1] == '~')
                {
                    acName[strlen(acName) - 1] = '\0';
                    strcpy(m_acSoundFile, acName);
                    CDataFile cFile;
                    if (cFile.Load(acName, 5) != 2 || uCheck != cFile.m_uSize)
                        m_iSoundCount++;
                }
                else
                {
                    strcpy(m_acSoundFile, acName);
                    if (!m_pcData->GetEntrySize(acName, NULL) || m_pcData->GetEntryCrc(acName) != uCheck)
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
    }
    else
        g_cLog.Printf("WARNING CAOASound::IsSFXCurrent bad sound datafile");
    return true;
}

// FUNCTION: AOA_2_8_0 0x492f80
// ?MakeSFXCurrent@CAOASound@@QAEXPBD@Z
void CAOASound::MakeSFXCurrent(const char* pcList)
{
    char acOutput[0x100];
    char acSource[0x40];
    char acName[0x40];
    unsigned int uCheck;

    if (m_iSoundCount == 0)
    {
        m_iSoundCount = 0;
        if (!m_pfList)
        {
            fclose(m_pfList);
            m_pfList = NULL;
        }
        return;
    }
    OpenData();
    if (m_pcData && m_pcData->IsValid())
    {
        if (!m_pfList)
        {
            if (pcList)
                m_pfList = fopen(pcList, "r");
            if (!m_pfList)
            {
                m_iSoundCount = 0;
                return;
            }
        }
        while (fscanf(m_pfList, "%s %s %x", acSource, acName, &uCheck) > 0)
        {
            if (acSource[strlen(acSource) - 1] == '~')
            {
                acSource[strlen(acSource) - 1] = '\0';
                strcpy(m_acSoundFile, acName);
                RefreshUpdateWnd();
                if (acName[strlen(acName) - 1] == '~')
                {
                    acName[strlen(acName) - 1] = '\0';
                    CDataFile cFile;
                    if (cFile.Load(acName, 5) != 2 || uCheck != cFile.m_uSize)
                    {
                        InputOpen(acSource);
                        sprintf(acOutput, "wav:%s", acName);
                        OutputOpen(acOutput);
                        m_bTranslating = true;
                        XaudioPlayer::Play();
                        return;
                    }
                }
                else if (m_pcData->GetEntryCrc(acName) != uCheck)
                {
                    InputOpen(acSource);
                    sprintf(acOutput, "wav:%s", acName);
                    OutputOpen(acOutput);
                    m_bTranslating = true;
                    XaudioPlayer::Play();
                    return;
                }
            }
            else if (!m_pcData->GetEntrySize(acSource, NULL))
            {
                g_cLog.Printf("WARNING CAOASound::MakeSFXCurrent source <record> [%s] not found", acSource);
                m_iSoundsDone++;
            }
            else
            {
                unsigned int uSize;
                strcpy(m_acSoundFile, acName);
                RefreshUpdateWnd();
                if (acName[strlen(acName) - 1] == '~')
                {
                    acName[strlen(acName) - 1] = '\0';
                    CDataFile cFile;
                    if (cFile.Load(acName, 5) != 2 || uCheck != cFile.m_uSize)
                    {
                        char* pcData = m_pcData->GetEntry(acSource, &uSize);
                        FILE* pf = fopen("~temp.mp3", "wb");
                        if (!pf)
                        {
                            g_cLog.Printf("PANIC- could not open <~temp.mp3>");
                            MakeSFXCurrent(NULL);
                            return;
                        }
                        fwrite(pcData, uSize, 1, pf);
                        fclose(pf);
                        delete pcData;
                        InputOpen("~temp.mp3");
                        OutputOpen("wav:~temp.wav");
                        m_bTranslating = true;
                        XaudioPlayer::Play();
                        return;
                    }
                }
                else if (m_pcData->GetEntryCrc(acName) != uCheck)
                {
                    char* pcData = m_pcData->GetEntry(acSource, &uSize);
                    FILE* pf = fopen("~temp.mp3", "wb");
                    if (!pf)
                    {
                        g_cLog.Printf("PANIC- could not open <~temp.mp3>");
                        MakeSFXCurrent(NULL);
                        return;
                    }
                    fwrite(pcData, uSize, 1, pf);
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
        _unlink("~temp.mp3");
        _unlink("~temp.wav");
        m_bTranslated = true;
        m_iSoundCount = 0;
        RefreshUpdateWnd();
    }
    else
        g_cLog.Printf("WARNING CAOASound::IsSFXCurrent bad sound datafile");
}

// FUNCTION: AOA_2_8_0 0x493570
// ?SetMuted@CAOASound@@QAEX_N@Z
void CAOASound::SetMuted(bool bMuted)
{
    int i;
    if (bMuted)
    {
        for (i = 0; s_aucStreams[i] != SOUND_LIST_END; i++)
            Stop(s_aucStreams[i]);
    }
    else
    {
        for (i = 0; s_aucStreams[i] != SOUND_LIST_END; i++)
            PlayBuffer(s_aucStreams[i], true);
    }
    m_bMuted = bMuted;
}

// FUNCTION: AOA_2_8_0 0x4935e0
// ?StartStreams@CAOASound@@QAEXXZ
void CAOASound::StartStreams()
{
    for (int i = 0; s_aucStreams[i] != SOUND_LIST_END; i++)
        PlayBuffer(s_aucStreams[i], true);
}

// FUNCTION: AOA_2_8_0 0x493610
// ?InitSound@CAOASound@@QAEXXZ
void CAOASound::InitSound()
{
    if (m_bInit)
    {
        g_cLog.Printf("WARNING CAOASound::InitSound called when already initted. exiting");
        return;
    }
    OpenData();
    if (m_pcData && m_pcData->IsValid())
    {
        m_piFileSizes = new int[SOUND_COUNT];
#line 514
        CHECK_SOUND_RETURN(DirectSoundCreate(NULL, &s_pDirectSound, NULL));

        CHECK_SOUND_RETURN(s_pDirectSound->SetCooperativeLevel(g_hMain, DSSCL_NORMAL));
        for (int i = 0; s_aucPreload[i] != SOUND_LIST_END; i++)
        {
            if (!m_abLoaded[i])
            {
                ReadSound(g_apcSoundNames[i], i);
                m_abLoaded[i] = true;
            }
            else
                g_cLog.Printf("WARNING CAOASound::InitSound already loaded on preload call: [%s]", g_apcSoundNames[i]);
        }
        m_bInit = true;
        return;
    }
    g_cLog.Printf("WARNING CAOASound::InitSound sounds.aoa not valid datafile");
}

// FUNCTION: AOA_2_8_0 0x493740
// ?CreateStreamBuffer@CAOASound@@QAEXHPAUSWaveHeader@@H@Z
void CAOASound::CreateStreamBuffer(int iSound, SWaveHeader* psHeader, int iBytes)
{
    if (!m_bInit)
    {
        g_cLog.Printf("CAOASound::CreateStreamBuffer called but sound not Initilized");
        return;
    }
    if (iSound >= SOUND_STREAM && iSound < SOUND_STREAM_END)
    {
        if (m_abLoaded[iSound])
        {
            g_cLog.Printf("CAOASound::CreateStreamBuffer already loaded [%d]", iSound);
            return;
        }
        CreateBuffer(iSound, iBytes, psHeader->m_dwSamplesPerSec, psHeader->m_wBitsPerSample, psHeader->m_wBlockAlign, psHeader->m_sChannels > 1);
        m_abLoaded[iSound] = true;
        return;
    }
    g_cLog.Printf("CAOASound::CreateStreamBuffer invalid buffer [%d]", iSound);
}

// FUNCTION: AOA_2_8_0 0x4937e0
// ?PlayBuffer@CAOASound@@QAEXH_N@Z
void CAOASound::PlayBuffer(int iSound, bool bLoop)
{
    if (!IsReady(iSound))
        return;
    DWORD dwFlags = bLoop ? DSBPLAY_LOOPING : 0;
    if (IsLayered(iSound))
    {
        if (m_iLayer < 0 && FindLayer(iSound, 0xff) == -1)
            return;
#line 585
        CHECK_SOUND_RETURN(s_appLayers[iSound][m_iLayer]->Play(0, 0, dwFlags));
        m_iLayer = -1;
    }
    else
    {
#line 591
        CHECK_SOUND(s_apBuffers[iSound]->Play(0, 0, dwFlags));
    }
}

// FUNCTION: AOA_2_8_0 0x4938c0
// ?ReadSound@CAOASound@@QAEXPBDH@Z
void CAOASound::ReadSound(const char* pcName, int iSound)
{
    char* pcData;
    unsigned int uSize;
    DWORD dwFrequency;
    void* pvData1;
    void* pvData2;
    DWORD dwBytes1;
    DWORD dwBytes2;

    if (iSound == SOUND_STREAM)
    {
        g_cLog.Printf("WARNING CAOASound::ReadSound tried to load ceSoundSTREAMBUFFER");
        return;
    }
    FILE* pf = fopen(pcName, "rb");
    if (pf)
    {
        g_cLog.Printf("[AOA_SOUND] found alternate to [%s]", pcName);
        uSize = GetFileLength(pf);
        char* pcBuffer = new char[uSize];
        fread(pcBuffer, 1, uSize, pf);
        fclose(pf);
        pcData = pcBuffer;
    }
    else
    {
        if (!m_pcData->GetEntrySize(pcName, &uSize))
            return;
        pcData = m_pcData->GetEntry(pcName, NULL);
    }
    m_piFileSizes[iSound] = uSize - 0x34;
    SWaveHeader* psHeader = (SWaveHeader*)pcData;
    int iBytes = psHeader->m_iDataSize - sizeof(SWaveHeader);
    m_aiSize[iSound] = iBytes;
    CreateBuffer(iSound, iBytes, psHeader->m_dwSamplesPerSec, psHeader->m_wBitsPerSample, psHeader->m_wBlockAlign, psHeader->m_sChannels > 1);
    dwFrequency = 0;
    if (IsLayered(iSound))
    {
        for (int i = 0; i < SOUND_LAYERS; i++)
        {
#line 679
            CHECK_SOUND_RETURN(s_appLayers[iSound][i]->Lock(0, iBytes, &pvData1, &dwBytes1, &pvData2, &dwBytes2, 0));
            if (dwBytes1 != iBytes)
                g_cLog.Printf("WARNING CAOASound::ReadSound came back with 1[%ld] and 2[%ld] for size [%ld]", dwBytes1, dwBytes2, iBytes);
            else
                memcpy(pvData1, pcData + sizeof(SWaveHeader), dwBytes1);
            if (dwBytes2 > 0)
                g_cLog.Printf("WARNING CAOASound::ReadSound came back with 1[%ld] and 2[%ld] for sizes (expected 2 to be zero)", dwBytes1, dwBytes2);
#line 698
            CHECK_SOUND_RETURN(s_appLayers[iSound][i]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
            s_appLayers[iSound][i]->GetFrequency(&dwFrequency);
        }
    }
    else
    {
#line 706
        CHECK_SOUND_RETURN(s_apBuffers[iSound]->Lock(0, iBytes, &pvData1, &dwBytes1, &pvData2, &dwBytes2, 0));
        if (dwBytes1 != iBytes)
            g_cLog.Printf("WARNING CAOASound::ReadSound came back with 1[%ld] and 2[%ld] for size [%ld]", dwBytes1, dwBytes2, iBytes);
        else
            memcpy(pvData1, pcData + sizeof(SWaveHeader), dwBytes1);
        if (dwBytes2 > 0)
            g_cLog.Printf("WARNING CAOASound::ReadSound came back with 1[%ld] and 2[%ld] for sizes (expected 2 to be zero)", dwBytes1, dwBytes2);
#line 727
        CHECK_SOUND_RETURN(s_apBuffers[iSound]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
        s_apBuffers[iSound]->GetFrequency(&dwFrequency);
    }
    m_adwFrequency[iSound] = dwFrequency;
    m_abLoaded[iSound] = true;
    if (pcData)
        delete [] pcData;
}

// FUNCTION: AOA_2_8_0 0x493c40
// ?CreateBuffer@CAOASound@@QAEXHHKGG_N@Z
void CAOASound::CreateBuffer(int iSound, int iBytes, DWORD dwSamplesPerSec, WORD wBitsPerSample, WORD wBlockAlign, bool bStereo)
{
    PCMWAVEFORMAT sFormat;
    DSBUFFERDESC sDesc;
    void* pvData1;
    void* pvData2;
    DWORD dwBytes1;
    DWORD dwBytes2;

    memset(&sFormat, 0, sizeof(sFormat));
    sFormat.wf.wFormatTag = WAVE_FORMAT_PCM;
    sFormat.wf.nChannels = bStereo ? 2 : 1;
    sFormat.wf.nSamplesPerSec = dwSamplesPerSec;
    sFormat.wf.nBlockAlign = wBlockAlign;
    sFormat.wf.nAvgBytesPerSec = wBlockAlign * dwSamplesPerSec;
    sFormat.wBitsPerSample = wBitsPerSample;
    memset(&sDesc, 0, sizeof(sDesc));
    sDesc.dwSize = sizeof(sDesc);
    sDesc.dwFlags = DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME;
    sDesc.dwBufferBytes = iBytes;
    sDesc.lpwfxFormat = (WAVEFORMATEX*)&sFormat;
    if (IsLayered(iSound))
    {
        int i;
        if (s_appLayers[iSound])
        {
            for (i = 0; i < SOUND_LAYERS; i++)
                if (s_appLayers[iSound][i])
                    s_appLayers[iSound][i]->Release();
            if (s_appLayers[iSound])
            {
                delete [] s_appLayers[iSound];
                s_appLayers[iSound] = NULL;
            }
        }
        s_appLayers[iSound] = new IDirectSoundBuffer*[SOUND_LAYERS];
        for (i = 0; i < SOUND_LAYERS; i++)
            s_appLayers[iSound][i] = NULL;
        for (i = 0; i < SOUND_LAYERS; i++)
        {
#line 779
            CHECK_SOUND_RETURN(s_pDirectSound->CreateSoundBuffer(&sDesc, &s_appLayers[iSound][i], NULL));
            CHECK_SOUND_RETURN(s_appLayers[iSound][i]->Lock(0, iBytes, &pvData1, &dwBytes1, &pvData2, &dwBytes2, 0));
            memset(pvData1, 0, dwBytes1);
#line 784
            CHECK_SOUND_RETURN(s_appLayers[iSound][i]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
        }
    }
    else
    {
#line 790
        CHECK_SOUND_RETURN(s_pDirectSound->CreateSoundBuffer(&sDesc, &s_apBuffers[iSound], NULL));

        
        CHECK_SOUND_RETURN(s_apBuffers[iSound]->Lock(0, iBytes, &pvData1, &dwBytes1, &pvData2, &dwBytes2, 0));
        memset(pvData1, 0, dwBytes1);
#line 797
        CHECK_SOUND_RETURN(s_apBuffers[iSound]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
    }
}

// FUNCTION: AOA_2_8_0 0x493f30
// ?Stop@CAOASound@@QAEXH@Z
void CAOASound::Stop(int iSound)
{
    if (!IsReady(iSound))
        return;
    if (IsLayered(iSound))
    {
        for (int i = 0; i < SOUND_LAYERS; i++)
        {
#line 811
            CHECK_SOUND_RETURN(s_appLayers[iSound][i]->Stop());
        }
    }
    else
    {
#line 816
        CHECK_SOUND(s_apBuffers[iSound]->Stop());
    }
}

// FUNCTION: AOA_2_8_0 0x493fe0
// ?Play@CAOASound@@QAEXH_N0@Z
void CAOASound::Play(int iSound, bool bLoop, bool bVary)
{
    if (!IsReady(iSound))
        return;
    DWORD dwFlags = bLoop ? DSBPLAY_LOOPING : 0;
    if (IsLayered(iSound))
    {
        if (m_iLayer < 0 && FindLayer(iSound, 0xff) == -1)
            return;
        if (bVary)
        {
            float fVary = g_pcRandom->Ran1() * 1201.0f;
            s_appLayers[iSound][m_iLayer]->SetFrequency(m_adwFrequency[iSound] + (int)(fVary - 600.0f));
        }
#line 843
        CHECK_SOUND_RETURN(s_appLayers[iSound][m_iLayer]->SetCurrentPosition(0));
        CHECK_SOUND_RETURN(s_appLayers[iSound][m_iLayer]->Play(0, 0, dwFlags));
        m_iLayer = -1;
    }
    else
    {
        if (bVary)
        {
            float fVary = g_pcRandom->Ran1() * 1001.0f;
            s_apBuffers[iSound]->SetFrequency(m_adwFrequency[iSound] + (int)(fVary - 500.0f));
        }
#line 857
        CHECK_SOUND_RETURN(s_apBuffers[iSound]->SetCurrentPosition(0));
        CHECK_SOUND(s_apBuffers[iSound]->Play(0, 0, dwFlags));
    }
}

// FUNCTION: AOA_2_8_0 0x494290
// ?SetVolume@CAOASound@@QAEXHE@Z
void CAOASound::SetVolume(int iSound, BYTE ucVolume)
{
    if (!IsReady(iSound))
        return;
    float fVolume = ucVolume * (1.0f / 255.0f);
    int iVolume = (int)(fVolume * 10000.0f - 10000.0f);
    if (IsLayered(iSound))
    {
        if (m_iLayer < 0 && FindLayer(iSound, iVolume) == -1)
            return;
#line 884
        CHECK_SOUND(s_appLayers[iSound][m_iLayer]->SetVolume(iVolume));
    }
    else
    {
#line 888
        CHECK_SOUND(s_apBuffers[iSound]->SetVolume(iVolume));
    }
}

// FUNCTION: AOA_2_8_0 0x494370
// ?SetPan@CAOASound@@QAEXHD@Z
void CAOASound::SetPan(int iSound, char cPan)
{
    if (!IsReady(iSound))
        return;
    if (IsLayered(iSound))
    {
        if (m_iLayer < 0 && FindLayer(iSound, 0xff) == -1)
            return;
#line 910
        CHECK_SOUND(s_appLayers[iSound][m_iLayer]->SetPan(cPan * 78));
    }
    else
    {
#line 914
        CHECK_SOUND(s_apBuffers[iSound]->SetPan(cPan * 78));
    }
}

// FUNCTION: AOA_2_8_0 0x494440
// ?IsAudible@CAOASound@@QAE_NHPAUSShipState@@0@Z
bool CAOASound::IsAudible(int iSound, SShipState* pFrom, SShipState* pTo)
{
    if (!IsReady(iSound))
        return false;
    float fDistance = pTo->DistanceTo(pFrom);
    if (fDistance >= 40000.0f)
        return false;
    int iVolume;
    if (fDistance == 0.0f)
        iVolume = -2;
    else
        iVolume = (int)((1.0f - fDistance * (1.0f / 40000.0f)) * 9998.0f - 10000.0f);
    {
        long lOldVolume = 0;
        if (!IsLayered(iSound))
            s_apBuffers[iSound]->GetVolume(&lOldVolume);
        if (IsLayered(iSound))
        {
            if (m_iLayer < 0 && FindLayer(iSound, iVolume) == -1)
                return false;
        }
        else
        {
            DWORD dwStatus;
            if (IsReady(iSound) && !IsLayered(iSound))
            {
#line 1214
                s_hResult = s_apBuffers[iSound]->GetStatus(&dwStatus);
                if (s_hResult != DS_OK)
                    LogError(s_hResult, SOUND_FILE, 1214);
                else if (((BYTE&)dwStatus &= DSBSTATUS_PLAYING) && iVolume < lOldVolume)
                    return false;
            }
            s_apBuffers[iSound]->SetVolume(0);
            s_apBuffers[iSound]->Stop();
            s_apBuffers[iSound]->SetVolume(iVolume);
        }
    }
    float fTempX = (pTo->m_vPos.x - pFrom->m_vPos.x) * pFrom->m_aafAxis[0][0]
        + (pTo->m_vPos.y - pFrom->m_vPos.y) * pFrom->m_aafAxis[1][0]
        + (pTo->m_vPos.z - pFrom->m_vPos.z) * pFrom->m_aafAxis[2][0];
    if (fTempX < -40000.0f || fTempX > 40000.0f)
    {
        g_cLog.Printf("WARNING: Bad fTempX in SetSoundByKinetics [%f]", fTempX);
        return false;
    }
    fTempX *= 1.0f / 40000.0f;
    SetPan(iSound, (char)(fTempX * 128.0f));
    return true;
}

// FUNCTION: AOA_2_8_0 0x494660
// ?FindLayer@CAOASound@@QAEHHJ@Z
int CAOASound::FindLayer(int iSound, long lVolume)
{
    m_iLayer = -1;
    if (!IsLayered(iSound))
        return -1;
    int i;
    for (i = 0; i < SOUND_LAYERS; i++)
    {
        DWORD dwStatus;
        s_appLayers[iSound][i]->GetStatus(&dwStatus);
        if (!(dwStatus & DSBSTATUS_PLAYING))
        {
            s_appLayers[iSound][i]->SetVolume(lVolume);
            m_iLayer = i;
            return i;
        }
    }
    for (i = 0; i < SOUND_LAYERS; i++)
    {
        long lOldVolume = 0;
        s_appLayers[iSound][i]->GetVolume(&lOldVolume);
        if (lOldVolume <= lVolume)
        {
            s_appLayers[iSound][i]->SetVolume(0);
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
bool CAOASound::IsReady(int iSound)
{
    if (iSound < 0 || iSound >= SOUND_COUNT)
        return false;
    if (m_bMuted)
        return false;
    if (!m_bInit)
        return false;
    if (!m_abLoaded[iSound])
        ReadSound(g_apcSoundNames[iSound], iSound);
    if (IsLayered(iSound))
    {
        for (int i = 0; i < SOUND_LAYERS; i++)
            if (!s_appLayers[iSound][i])
                return false;
    }
    else if (!s_apBuffers[iSound])
        return false;
    return true;
}

// FUNCTION: AOA_2_8_0 0x494800
// ?GetWritePosition@CAOASound@@QAEHH@Z
int CAOASound::GetWritePosition(int iSound)
{
    if (!IsReady(iSound))
        return 0;
    if (IsLayered(iSound))
    {
        g_cLog.Printf("WARNING CAOASound::GetWritePosition called for layered sound [%d]", iSound);
        return 0;
    }
    DWORD dwPos;
    s_apBuffers[iSound]->GetCurrentPosition(NULL, &dwPos);
    return dwPos;
}

// FUNCTION: AOA_2_8_0 0x494870
// ?GetPlayPosition@CAOASound@@QAEHH@Z
int CAOASound::GetPlayPosition(int iSound)
{
    if (!IsReady(iSound))
        return 0;
    if (IsLayered(iSound))
    {
        g_cLog.Printf("WARNING CAOASound::GetPlayPosition called for layered sound [%d]", iSound);
        return 0;
    }
    DWORD dwPos;
    s_apBuffers[iSound]->GetCurrentPosition(&dwPos, NULL);
    return dwPos;
}

// FUNCTION: AOA_2_8_0 0x4948e0
// ?StreamChunkFromFile@CAOASound@@QAEXHPAU_iobuf@@HH@Z
void CAOASound::StreamChunkFromFile(int iSound, FILE* pFile, int iBytes, int iPos)
{
    void* pvData1;
    void* pvData2;
    DWORD dwBytes1;
    DWORD dwBytes2;

    if (!IsReady(iSound))
        return;
    if (IsLayered(iSound))
    {
        g_cLog.Printf("WARNING CAOASound::StreamChunkFromFile called for layered sound [5d]", iSound);
        return;
    }
#line 1192
    CHECK_SOUND_RETURN(s_apBuffers[iSound]->Lock(iPos, iBytes, &pvData1, &dwBytes1, &pvData2, &dwBytes2, 0));
    fread(pvData1, dwBytes1, 1, pFile);
    if (dwBytes2)
        fread(pvData2, dwBytes2, 1, pFile);
#line 1199
    CHECK_SOUND(s_apBuffers[iSound]->Unlock(pvData1, dwBytes1, pvData2, dwBytes2));
}

// FUNCTION: AOA_2_8_0 0x4949f0
// ?LogError@CAOASound@@QAEXJPBDH@Z
void CAOASound::LogError(HRESULT hResult, const char* pcFile, int iLine)
{
    char acError[0x100];
    switch (hResult)
    {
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
    g_cLog.Printf("DirectSound Error %s in file %s at line %d", acError, pcFile, iLine);
}

// FUNCTION: AOA_2_8_0 0x494c00
// ?OpenData@CAOASound@@QAEXXZ
void CAOASound::OpenData()
{
    if (!m_pcData)
        m_pcData = new CDataHandler("sounds.aoa", 0);
    if (!m_pcNames)
        m_pcNames = new CSoundNames;
}

// FUNCTION: AOA_2_8_0 0x494c80
// ?OnNotifyInputPosition@CAOASound@@UAEXKK@Z
void CAOASound::OnNotifyInputPosition(unsigned long ulOffset, unsigned long ulRange)
{
    m_iPercent = ulOffset * 100 / ulRange;
    if (m_iPercent % 5 == 0)
        RefreshUpdateWnd();
}

// FUNCTION: AOA_2_8_0 0x494cb0
// ?OnNotifyPlayerState@CAOASound@@UAEXW4XA_PlayerState@@@Z
void CAOASound::OnNotifyPlayerState(XA_PlayerState eState)
{
    if (eState == XA_PLAYER_STATE_EOS)
        OnTranslated();
}

// FUNCTION: AOA_2_8_0 0x494cc0
// ?OnNotifyNack@CAOASound@@UAEXPAUXA_NackInfo@@@Z
void CAOASound::OnNotifyNack(XA_NackInfo* psInfo)
{
    g_cLog.Printf("WARNING CClueretDlg::OnNotifyNack Command %d failed\n[%s]", psInfo->command, xaudio_error_string(psInfo->code));
}

// FUNCTION: AOA_2_8_0 0x494cf0
// ?OnNotifyReady@CAOASound@@UAEXXZ
void CAOASound::OnNotifyReady()
{
    SetPlayerMode(XA_PLAYER_MODE_OUTPUT_AUTO_CLOSE_ON_EOS);
}

// FUNCTION: AOA_2_8_0 0x494d10
// ?OnTranslated@CAOASound@@QAEXXZ
void CAOASound::OnTranslated()
{
    m_iPercent = 0;
    if (m_acSoundFile[strlen(m_acSoundFile) - 1] != '~')
    {
        CDataFile* pcFile = new CDataFile;
        if (pcFile->Open("~temp.wav", 5) == 2)
            m_pcData->WriteRecord(m_acSoundFile, pcFile->m_cData.GetBuffer(), pcFile->GetSize(), 1, 1, 0);
        delete pcFile;
        _unlink("~temp.mp3");
        _unlink("~temp.wav");
    }
    m_iSoundsDone++;
    if (m_iSoundCount > m_iSoundsDone)
        MakeSFXCurrent(NULL);
    else
    {
        m_iSoundCount = 0;
        m_iSoundsDone = 0;
        if (!m_pfList)
        {
            fclose(m_pfList);
            m_pfList = NULL;
        }
    }
}
