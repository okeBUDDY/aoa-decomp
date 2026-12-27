// CSystemPacker: packs and unpacks position updates (0x495ec0-0x4984ad). The
// original file name is not known.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "Timer.hpp"
#include "Random.hpp"
#include "ClientComm.h"
#include "AoAGame.h"
#include "AoA_ShipSystem.hpp"
#include "GunSystemData.hpp"

extern CTimer* g_pcTime;                // 0x5e350c
extern CRandom* g_pcRandom;              // 0x5e34ec

// FUNCTION: AOA_2_8_0 0x495ec0
// ?Reset@SNetFireState@@QAEXXZ
void SNetFireState::Reset()
{
    memset(this, 0, 0x210);
    m_pdwIntervals = NULL;
}

// FUNCTION: AOA_2_8_0 0x495ee0
// ??0CSystemPacker@@QAE@XZ
CSystemPacker::CSystemPacker()
{
    m_dwSize = 5000;
    m_pdwBuffer = new DWORD[5000];
}

// FUNCTION: AOA_2_8_0 0x495f00
// ??1CSystemPacker@@QAE@XZ
CSystemPacker::~CSystemPacker()
{
    delete[] m_pdwBuffer;
}

// The state being packed into, and how often its parts may be sent.
// GLOBAL: AOA_2_8_0 0x5e3b30
static SNetFireState* g_psSent = NULL;
// GLOBAL: AOA_2_8_0 0x5e3b34
static DWORD* g_pdwIntervals = NULL;

// Whether part i may be sent now; if so its next time is set and it is counted.
static inline bool IsDue(int i)
{
    if (g_pdwIntervals[i] != 1 && g_psSent->m_adwNext[i] < g_pcTime->m_dwNow)
    {
        DWORD dwNow = g_pcTime->m_dwNow;
        g_psSent->m_adwNext[i] = dwNow + g_pdwIntervals[i];
        g_psSent->m_adwSent[i]++;
        return true;
    }
    return false;
}
// Start the second set of flags when nothing did yet.
#define START_MORE() \
    if (!bMore) \
    { \
        bMore = true; \
        *pdwFlags |= 0x80000000; \
        pdwFlags = (DWORD*)pbOut; \
        *pdwFlags = 0; \
        pbOut += 4; \
    }

// FUNCTION: AOA_2_8_0 0x495f10
// ?PackSystemInfo@CSystemPacker@@QAEXPAEPAK1PAUSPositionData@@PAUSNetFireState@@@Z
void CSystemPacker::PackSystemInfo(BYTE* pbOut, DWORD* pdwLen, DWORD* pdwFlags, SPositionData* psSU, SNetFireState* psFire)
{
    if (!pbOut || !pdwLen || !pdwFlags || !psSU || !psFire || !psFire->m_pdwIntervals || !psSU->m_psStats)
        return;
    BYTE* pbStart = pbOut;
    SShipState* psState = psSU->m_psState;
    CGameShip* pcShip = psSU->m_pcShip;
    *pdwLen = 0;
    g_psSent = psFire;
    g_pdwIntervals = psFire->m_pdwIntervals;
    psFire->m_dwCalls++;
    if (!IsDue(UPDATE_ANY))
        return;
    bool bFull;
    if (IsDue(UPDATE_FULL))
        bFull = true;
    else
        bFull = false;
    *pdwFlags = 0;
    int iX, iY, iZ;
    unsigned int uX, uY, uZ;
    if ((psState->m_dwControls & 0x20) || (psState->m_dwControls & 0x1) ||
        (psState->m_dwControls & 0x2) || (psState->m_dwControls & 0x80) || IsDue(UPDATE_ALL))
    {
        if (IsDue(UPDATE_POSITION))
        {
            iX = (int)psState->m_vPos.x - g_psSent->m_sPos.x;
            iY = (int)psState->m_vPos.y - g_psSent->m_sPos.y;
            iZ = (int)psState->m_vPos.z - g_psSent->m_sPos.z;
            g_psSent->m_sPos.x = (int)psState->m_vPos.x;
            g_psSent->m_sPos.y = (int)psState->m_vPos.y;
            g_psSent->m_sPos.z = (int)psState->m_vPos.z;
            if (iX || iY || iZ)
            {
                *pdwFlags |= 0x40;
                *(float*)pbOut = psState->m_vPos.x;
                pbOut += 4;
                *(float*)pbOut = psState->m_vPos.y;
                pbOut += 4;
                *(float*)pbOut = psState->m_vPos.z;
                pbOut += 4;
            }
        }
        if (IsDue(UPDATE_VELOCITY))
        {
            iX = (int)psState->m_vVelocity.x - g_psSent->m_sVelocity.x;
            iY = (int)psState->m_vVelocity.y - g_psSent->m_sVelocity.y;
            iZ = (int)psState->m_vVelocity.z - g_psSent->m_sVelocity.z;
            uX = iX > 0 ? iX : -iX;
            uY = iY > 0 ? iY : -iY;
            uZ = iZ > 0 ? iZ : -iZ;
            if (uX < 0x7f && uY < 0x7f && uZ < 0x7f && !bFull)
            {
                *pdwFlags |= 0x4;
                g_psSent->m_adwSent[UPDATE_VELOCITY_CHAR]++;
                *(char*)pbOut = iX;
                pbOut += 1;
                *(char*)pbOut = iY;
                pbOut += 1;
                *(char*)pbOut = iZ;
                pbOut += 1;
            }
            else if (uX < 0x7fff && uY < 0x7fff && uZ < 0x7fff && !bFull)
            {
                *pdwFlags |= 0x2;
                g_psSent->m_adwSent[UPDATE_VELOCITY_SHORT]++;
                *(short*)pbOut = iX;
                pbOut += 2;
                *(short*)pbOut = iY;
                pbOut += 2;
                *(short*)pbOut = iZ;
                pbOut += 2;
            }
            else if (uX || uY || uZ || g_pcRandom->RandInt(1, 10) == 10)
            {
                *pdwFlags |= 0x1;
                g_psSent->m_adwSent[UPDATE_VELOCITY]--;
                *(float*)pbOut = psState->m_vVelocity.x;
                pbOut += 4;
                *(float*)pbOut = psState->m_vVelocity.y;
                pbOut += 4;
                *(float*)pbOut = psState->m_vVelocity.z;
                pbOut += 4;
            }
            g_psSent->m_sVelocity.x = (int)psState->m_vVelocity.x;
            g_psSent->m_sVelocity.y = (int)psState->m_vVelocity.y;
            g_psSent->m_sVelocity.z = (int)psState->m_vVelocity.z;
        }
        if (IsDue(UPDATE_WANT_VELOCITY))
        {
            iX = (int)psState->m_vWantVelocity.x - g_psSent->m_sWantVelocity.x;
            iY = (int)psState->m_vWantVelocity.y - g_psSent->m_sWantVelocity.y;
            iZ = (int)psState->m_vWantVelocity.z - g_psSent->m_sWantVelocity.z;
            if (iX || iY || iZ || bFull)
            {
                uX = iX > 0 ? iX : -iX;
                uY = iY > 0 ? iY : -iY;
                uZ = iZ > 0 ? iZ : -iZ;
                if (uX < 0x7f && uY < 0x7f && uZ < 0x7f && !bFull)
                {
                    *pdwFlags |= 0x20;
                    g_psSent->m_adwSent[UPDATE_WANT_VELOCITY_CHAR]++;
                    *(char*)pbOut = iX;
                    pbOut += 1;
                    *(char*)pbOut = iY;
                    pbOut += 1;
                    *(char*)pbOut = iZ;
                    pbOut += 1;
                }
                else if (uX < 0x7fff && uY < 0x7fff && uZ < 0x7fff && !bFull)
                {
                    *pdwFlags |= 0x10;
                    g_psSent->m_adwSent[UPDATE_WANT_VELOCITY_SHORT]++;
                    *(short*)pbOut = iX;
                    pbOut += 2;
                    *(short*)pbOut = iY;
                    pbOut += 2;
                    *(short*)pbOut = iZ;
                    pbOut += 2;
                }
                else if (uX || uY || uZ || g_pcRandom->RandInt(1, 10) == 10)
                {
                    *pdwFlags |= 0x8;
                    g_psSent->m_adwSent[UPDATE_WANT_VELOCITY]--;
                    *(float*)pbOut = psState->m_vWantVelocity.x;
                    pbOut += 4;
                    *(float*)pbOut = psState->m_vWantVelocity.y;
                    pbOut += 4;
                    *(float*)pbOut = psState->m_vWantVelocity.z;
                    pbOut += 4;
                }
                g_psSent->m_sWantVelocity.x = (int)psState->m_vWantVelocity.x;
                g_psSent->m_sWantVelocity.y = (int)psState->m_vWantVelocity.y;
                g_psSent->m_sWantVelocity.z = (int)psState->m_vWantVelocity.z;
            }
        }
        if (IsDue(UPDATE_ACCEL))
        {
            iX = (int)psState->m_vAccel.x - g_psSent->m_sAccel.x;
            iY = (int)psState->m_vAccel.y - g_psSent->m_sAccel.y;
            iZ = (int)psState->m_vAccel.z - g_psSent->m_sAccel.z;
            if (iX || iY || iZ || bFull)
            {
                uX = iX > 0 ? iX : -iX;
                uY = iY > 0 ? iY : -iY;
                uZ = iZ > 0 ? iZ : -iZ;
                if (!bFull && uX < 0x7f && uY < 0x7f && uZ < 0x7f)
                {
                    *pdwFlags |= 0x100000;
                    g_psSent->m_adwSent[UPDATE_ACCEL_CHAR]++;
                    *(char*)pbOut = iX;
                    pbOut += 1;
                    *(char*)pbOut = iY;
                    pbOut += 1;
                    *(char*)pbOut = iZ;
                    pbOut += 1;
                }
                else if (!bFull && uX < 0x7fff && uY < 0x7fff && uZ < 0x7fff)
                {
                    *pdwFlags |= 0x80000;
                    g_psSent->m_adwSent[UPDATE_ACCEL_SHORT]++;
                    *(short*)pbOut = iX;
                    pbOut += 2;
                    *(short*)pbOut = iY;
                    pbOut += 2;
                    *(short*)pbOut = iZ;
                    pbOut += 2;
                }
                else if (uX || uY || uZ || g_pcRandom->RandInt(1, 10) == 10)
                {
                    *pdwFlags |= 0x40000;
                    g_psSent->m_adwSent[UPDATE_ACCEL]--;
                    *(float*)pbOut = psState->m_vAccel.x;
                    pbOut += 4;
                    *(float*)pbOut = psState->m_vAccel.y;
                    pbOut += 4;
                    *(float*)pbOut = psState->m_vAccel.z;
                    pbOut += 4;
                }
                g_psSent->m_sAccel.x = (int)psState->m_vAccel.x;
                g_psSent->m_sAccel.y = (int)psState->m_vAccel.y;
                g_psSent->m_sAccel.z = (int)psState->m_vAccel.z;
            }
        }
    }
    if ((psState->m_fTurnZ != g_psSent->m_fTurnZ && IsDue(UPDATE_TURN_Z)) || bFull)
    {
        *pdwFlags |= 0x80;
        *(float*)pbOut = psState->m_fTurnZ;
        pbOut += 4;
        g_psSent->m_fTurnZ = psState->m_fTurnZ;
    }
    if (((int)psState->m_fTurnY != (int)g_psSent->m_fTurnY && IsDue(UPDATE_TURN_Y)) || bFull)
    {
        *pdwFlags |= 0x100;
        *(float*)pbOut = psState->m_fTurnY;
        pbOut += 4;
        g_psSent->m_fTurnY = psState->m_fTurnY;
    }
    if (((int)psState->m_fTurnX != (int)g_psSent->m_fTurnX && IsDue(UPDATE_TURN_X)) || bFull)
    {
        *pdwFlags |= 0x200;
        *(float*)pbOut = psState->m_fTurnX;
        pbOut += 4;
        g_psSent->m_fTurnX = psState->m_fTurnX;
    }
    if (psState->m_dwControls != g_psSent->m_dwControls || IsDue(UPDATE_CONTROLS))
    {
        if ((int)psState->m_dwDirection < 0)
            psState->m_dwControls |= 0x1000;
        else
            psState->m_dwControls &= ~0x1000;
        if (!((g_psSent->m_dwControls ^ psState->m_dwControls) & 0xffff0000) && !bFull)
        {
            *pdwFlags |= 0x800;
            g_psSent->m_adwSent[UPDATE_CONTROLS_SHORT]++;
            *(WORD*)pbOut = (WORD)psState->m_dwControls & 0xfffd;
            pbOut += 2;
        }
        else if (psState->m_dwControls != g_psSent->m_dwControls || g_pcRandom->RandInt(1, 10) == 10)
        {
            *pdwFlags |= 0x400;
            *(DWORD*)pbOut = psState->m_dwControls & ~2;
            pbOut += 4;
        }
        g_psSent->m_dwControls = psState->m_dwControls;
    }
    if (((int)psState->m_vTurnNow.z != (int)g_psSent->m_fTurnNowZ && IsDue(UPDATE_TURN_NOW_Z)) || bFull)
    {
        *pdwFlags |= 0x1000;
        *(float*)pbOut = psState->m_vTurnNow.z;
        pbOut += 4;
        g_psSent->m_fTurnNowZ = psState->m_vTurnNow.z;
    }
    if (((int)psState->m_vTurnNow.y != (int)g_psSent->m_fTurnNowY && IsDue(UPDATE_TURN_NOW_Y)) || bFull)
    {
        *pdwFlags |= 0x2000;
        *(float*)pbOut = psState->m_vTurnNow.y;
        pbOut += 4;
        g_psSent->m_fTurnNowY = psState->m_vTurnNow.y;
    }
    if (((int)psState->m_vTurnNow.x != (int)g_psSent->m_fTurnNowX && IsDue(UPDATE_TURN_NOW_X)) || bFull)
    {
        *pdwFlags |= 0x4000;
        *(float*)pbOut = psState->m_vTurnNow.x;
        pbOut += 4;
        g_psSent->m_fTurnNowX = psState->m_vTurnNow.x;
    }
    if ((int)psState->m_vUnk048.z != (int)g_psSent->m_fUnk048Z && IsDue(UPDATE_UNK48_Z))
    {
        *pdwFlags |= 0x8000;
        *(float*)pbOut = psState->m_vUnk048.z;
        pbOut += 4;
        g_psSent->m_fUnk048Z = psState->m_vUnk048.z;
    }
    if ((int)psState->m_vUnk048.y != (int)g_psSent->m_fUnk048Y && IsDue(UPDATE_UNK48_Y))
    {
        *pdwFlags |= 0x10000;
        *(float*)pbOut = psState->m_vUnk048.y;
        pbOut += 4;
        g_psSent->m_fUnk048Y = psState->m_vUnk048.y;
    }
    if ((int)psState->m_vUnk048.x != (int)g_psSent->m_fUnk048X && IsDue(UPDATE_UNK48_X))
    {
        *pdwFlags |= 0x20000;
        *(float*)pbOut = psState->m_vUnk048.x;
        pbOut += 4;
        g_psSent->m_fUnk048X = psState->m_vUnk048.x;
    }
    if (IsDue(UPDATE_AXES))
    {
        float fX, fY, fZ;
        fX = psState->m_vDir.x * 2000000.0f;
        fY = psState->m_vDir.y * 2000000.0f;
        fZ = psState->m_vDir.z * 2000000.0f;
        iX = (int)fX - g_psSent->m_sDir.x;
        iY = (int)fY - g_psSent->m_sDir.y;
        iZ = (int)fZ - g_psSent->m_sDir.z;
        if (iX || iY || iZ || bFull)
        {
            uX = iX > 0 ? iX : -iX;
            uY = iY > 0 ? iY : -iY;
            uZ = iZ > 0 ? iZ : -iZ;
            if (uX < 0x7f && uY < 0x7f && uZ < 0x7f && !bFull)
            {
                *pdwFlags |= 0x800000;
                g_psSent->m_adwSent[UPDATE_AXES_CHAR]++;
                *(char*)pbOut = iX;
                pbOut += 1;
                *(char*)pbOut = iY;
                pbOut += 1;
                *(char*)pbOut = iZ;
                pbOut += 1;
            }
            else if (uX < 0x7fff && uY < 0x7fff && uZ < 0x7fff && !bFull)
            {
                *pdwFlags |= 0x400000;
                g_psSent->m_adwSent[UPDATE_AXES_SHORT]++;
                *(short*)pbOut = iX;
                pbOut += 2;
                *(short*)pbOut = iY;
                pbOut += 2;
                *(short*)pbOut = iZ;
                pbOut += 2;
            }
            else
            {
                *pdwFlags |= 0x200000;
                *(float*)pbOut = psState->m_vDir.x;
                pbOut += 4;
                *(float*)pbOut = psState->m_vDir.y;
                pbOut += 4;
                *(float*)pbOut = psState->m_vDir.z;
                pbOut += 4;
            }
            g_psSent->m_sDir.x = (int)fX;
            g_psSent->m_sDir.y = (int)fY;
            g_psSent->m_sDir.z = (int)fZ;
        }
        fX = psState->m_vRight.x * 2000000.0f;
        fY = psState->m_vRight.y * 2000000.0f;
        fZ = psState->m_vRight.z * 2000000.0f;
        iX = (int)fX - g_psSent->m_sRight.x;
        iY = (int)fY - g_psSent->m_sRight.y;
        iZ = (int)fZ - g_psSent->m_sRight.z;
        if (iX || iY || iZ || bFull)
        {
            uX = iX > 0 ? iX : -iX;
            uY = iY > 0 ? iY : -iY;
            uZ = iZ > 0 ? iZ : -iZ;
            if (uX < 0x7f && uY < 0x7f && uZ < 0x7f && !bFull)
            {
                *pdwFlags |= 0x4000000;
                g_psSent->m_adwSent[UPDATE_RIGHT_CHAR]++;
                *(char*)pbOut = iX;
                pbOut += 1;
                *(char*)pbOut = iY;
                pbOut += 1;
                *(char*)pbOut = iZ;
                pbOut += 1;
            }
            else if (uX < 0x7fff && uY < 0x7fff && uZ < 0x7fff && !bFull)
            {
                *pdwFlags |= 0x2000000;
                g_psSent->m_adwSent[UPDATE_RIGHT_SHORT]++;
                *(short*)pbOut = iX;
                pbOut += 2;
                *(short*)pbOut = iY;
                pbOut += 2;
                *(short*)pbOut = iZ;
                pbOut += 2;
            }
            else
            {
                *pdwFlags |= 0x1000000;
                g_psSent->m_adwSent[UPDATE_RIGHT]++;
                *(float*)pbOut = psState->m_vRight.x;
                pbOut += 4;
                *(float*)pbOut = psState->m_vRight.y;
                pbOut += 4;
                *(float*)pbOut = psState->m_vRight.z;
                pbOut += 4;
            }
            g_psSent->m_sRight.x = (int)fX;
            g_psSent->m_sRight.y = (int)fY;
            g_psSent->m_sRight.z = (int)fZ;
        }
    }
    if (pcShip->m_pcSceneObj && (IsDue(UPDATE_GUNS) || bFull))
    {
        bool bChanged = false;
        CPtrDNode<CShipSystem>* pcNode;
        for (pcNode = pcShip->m_pcSceneObj->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->GetNext())
        {
            if (pcNode->GetItem()->IsGunSystem())
            {
                CGunSystemData* pcGun = (CGunSystemData*)pcNode->GetItem();
                float fRate = pcGun->GetSentRate();
                if (fRate != pcGun->GetLastRate())
                {
                    pcGun->m_fSentRate = fRate;
                    bChanged = true;
                }
            }
        }
        if (bChanged || bFull)
        {
            BYTE* pbCount = pbOut++;
            *pbCount = 0;
            for (pcNode = pcShip->m_pcSceneObj->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->GetNext())
            {
                if (pcNode->GetItem()->IsGunSystem())
                {
                    CGunSystemData* pcGun = (CGunSystemData*)pcNode->GetItem();
                    (*pbCount)++;
                    if (pcGun->m_dwId > 65000)
                        g_cLog.Printf("WARNING CSystemPacker::PackSystemInfo Unique ID[%d] too large for 16-bit", pcGun->m_dwId);
                    *(WORD*)pbOut = (WORD)pcGun->GetId();
                    pbOut += 2;
                    *pbOut++ = (BYTE)(pcGun->m_fSentRate * 10.0f);
                }
            }
            *pdwFlags |= 0x10000000;
            if (pcShip->m_bSequentialFire)
                *pbCount |= 0x80;
        }
    }
    if (IsDue(UPDATE_GUESS))
    {
        float fGuess = psSU->m_fGuessX;
        fGuess += psSU->m_fGuessY;
        fGuess += psSU->m_fGuessZ;
        if (g_psSent->m_fGuess != fGuess)
        {
            g_psSent->m_fGuess = fGuess;
            *pdwFlags |= 0x20000000;
            *(float*)pbOut = psSU->m_fGuessX;
            pbOut += 4;
            *(float*)pbOut = psSU->m_fGuessY;
            pbOut += 4;
            *(float*)pbOut = psSU->m_fGuessZ;
            pbOut += 4;
        }
    }
    if (IsDue(UPDATE_THROTTLE))
    {
        if (psState->m_sThrottle != g_psSent->m_sThrottle)
        {
            g_psSent->m_sThrottle = psState->m_sThrottle;
            *pdwFlags |= 0x40000000;
            *(DWORD*)pbOut = (WORD)psState->m_sThrottle;
            pbOut += 2;
        }
    }
    bool bMore = false;
    int i;
    if (IsDue(UPDATE_TARGETS))
    {
        START_MORE();
        *pdwFlags |= 0x1;
        for (i = 0; i < g_pcWorld->m_pcArena->m_ucEntries; i++)
        {
            *(DWORD*)pbOut = g_pcWorld->m_pcArena->m_pdwWindowTarget[(BYTE)i];
            pbOut += 4;
            CGameShip* pcTarget = g_pcWorld->m_pcArena->GetEntry(i);
            if (pcTarget)
            {
                if (i == (BYTE)g_pcWorld->m_pcArena->m_cWindow)
                    *pbOut = pcTarget->GetWindowSlot() | 0x80;
                else
                    *pbOut = pcTarget->GetWindowSlot();
            }
            else
                *pbOut = 0;
            pbOut++;
        }
    }
    if (psSU->m_pcHitLog && IsDue(UPDATE_HITS))
    {
        START_MORE();
        *pdwFlags |= 0x2;
        if (psSU->m_pcHitLog->m_dwCount >= 0xff)
            return;
        *pbOut++ = (BYTE)psSU->m_pcHitLog->m_dwCount;
        for (i = 0; i < (int)psSU->m_pcHitLog->m_dwCount; i++)
        {
            *(DWORD*)pbOut = psSU->m_pcHitLog->m_adwNetIds[i];
            pbOut += 4;
            *pbOut++ = psSU->m_pcHitLog->m_acGuns[i];
            *pbOut++ = psSU->m_pcHitLog->m_abHits[i];
        }
        g_pcWorld->m_pcHitLog->Clear();
    }
    if (psSU->m_psStatus)
    {
        if (IsDue(UPDATE_DAMAGE))
        {
            if (psSU->m_psStatus->m_cDamageLevel)
            {
                START_MORE();
                *pdwFlags |= 0x20;
                *pbOut++ = psSU->m_psStatus->m_cDamageLevel;
            }
        }
        if (IsDue(UPDATE_PING))
        {
            if (psSU->m_psStatus->m_dwPing)
            {
                START_MORE();
                DWORD dwPing = psSU->m_psStatus->m_dwPing / 10;
                if (dwPing > 0xff)
                    dwPing = 0xff;
                *pdwFlags |= 0x4;
                *pbOut++ = (BYTE)dwPing;
            }
        }
        if (IsDue(UPDATE_FPS))
        {
            if (psSU->m_psStatus->m_byFps)
            {
                START_MORE();
                *pdwFlags |= 0x8;
                *pbOut++ = psSU->m_psStatus->m_byFps;
            }
        }
        if (IsDue(UPDATE_SHIELDS))
        {
            if (psSU->m_psStatus->m_sShields)
            {
                START_MORE();
                *pdwFlags |= 0x10;
                *(short*)pbOut = psSU->m_psStatus->m_sShields;
                pbOut += 2;
            }
        }
    }
    if (IsDue(UPDATE_ECM))
    {
        if (psSU->m_cEcm)
        {
            START_MORE();
            *pdwFlags |= 0x40;
            *pbOut++ = psSU->m_cEcm;
            *pbOut++ = psSU->m_cEccm;
        }
    }
    if (IsDue(UPDATE_SCORE))
    {
        if (psSU->m_psStats->m_bValid && !psSU->m_psStats->m_bFullStats)
        {
            START_MORE();
            *pdwFlags |= 0x100;
            *(short*)pbOut = psSU->m_psStats->m_sKills;
            pbOut += 2;
            *(short*)pbOut = psSU->m_psStats->m_sDeaths;
            pbOut += 2;
            *(short*)pbOut = psSU->m_sBounty;
            pbOut += 2;
            *(short*)pbOut = 0;
            pbOut += 2;
            *(long*)pbOut = psSU->m_psStats->m_lScore;
            pbOut += 4;
        }
    }
    if (IsDue(UPDATE_STATS))
    {
        if (psSU->m_psStats->m_bFullStats)
        {
            START_MORE();
            *pdwFlags |= 0x200;
            *(short*)pbOut = psSU->m_psStats->m_sKills;
            pbOut += 2;
            *(short*)pbOut = psSU->m_psStats->m_sDeaths;
            pbOut += 2;
            *(short*)pbOut = psSU->m_sBounty;
            pbOut += 2;
            *(short*)pbOut = 0;
            pbOut += 2;
            *(DWORD*)pbOut = psSU->m_psStats->m_dwShotsFired;
            pbOut += 4;
            *(DWORD*)pbOut = psSU->m_psStats->m_dwShotsHit;
            pbOut += 4;
            *(WORD*)pbOut = psSU->m_psStats->m_wUnk14;
            pbOut += 2;
            *(DWORD*)pbOut = psSU->m_psStats->m_dwUnk18;
            pbOut += 4;
            *(DWORD*)pbOut = psSU->m_psStats->m_dwUnk1c;
            pbOut += 4;
            *(long*)pbOut = psSU->m_psStats->m_lScore;
            pbOut += 4;
        }
    }
    if (IsDue(UPDATE_ALLIED))
    {
        if (psSU->m_psStats->m_bValid)
        {
            START_MORE();
            int j = 0;
            for (i = 1; i < g_pcWorld->m_ucMaxPlayers; i++)
                if (g_pcWorld->m_acSelf[i].m_iWindowMode == 5)
                    j++;
            if (j)
            {
                *pdwFlags |= 0x800;
                *pbOut++ = j;
                for (i = 1; i < g_pcWorld->m_ucMaxPlayers; i++)
                {
                    if (g_pcWorld->m_acSelf[i].m_iWindowMode == 5)
                    {
                        *pbOut++ = i;
                        j--;
                    }
                }
                if (j)
                    g_cLog.Printf("WARNING: j not 0 (was %d) after Allied packed", j);
            }
        }
    }
    if (IsDue(UPDATE_CHECKSUM))
    {
        if (psSU->m_bHasChecksum)
        {
            START_MORE();
            *pdwFlags |= 0x80;
            *(WORD*)pbOut = psSU->m_wChecksum;
            pbOut += 2;
        }
    }
    *pdwLen = pbOut - pbStart;
}

// FUNCTION: AOA_2_8_0 0x497b90
// ?Decode@CSystemPacker@@QAEHPAEPAUSPositionData@@K@Z
int CSystemPacker::Decode(BYTE* pbData, SPositionData* psSU, DWORD dwFlags)
{
    int i;
    SShipState* psState = psSU->m_psState;
    STargetShares* psTargets = psSU->m_psTargets;
    CGameShip* pcShip = psSU->m_pcShip;
    psSU->m_cEcm = 0;
    psSU->m_cEccm = 0;
    psSU->m_psStats->m_bValid = false;
    psSU->m_psStats->m_bFullStats = false;
    psSU->m_bHasChecksum = false;
    if (psSU->m_pcHitLog)
        psSU->m_pcHitLog->m_dwCount = 0;
    BYTE* pbStart = pbData;
    if (dwFlags & 0x40)
    {
        psState->m_vServerPos.x = *(float*)pbData;
        pbData += 4;
        psState->m_vServerPos.y = *(float*)pbData;
        pbData += 4;
        D3DVECTOR & rvPos = psState->m_vServerPos;
        rvPos.z = *(float*)pbData;
        pbData += 4;
        if (pcShip->m_bSnapToServer)
            psState->SetPos(rvPos.x, rvPos.y, rvPos.z);
    }
    if (dwFlags & 0x1)
    {
        psState->m_vVelocity.x = *(float*)pbData;
        pbData += 4;
        psState->m_vVelocity.y = *(float*)pbData;
        pbData += 4;
        psState->m_vVelocity.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x2)
    {
        psState->m_vVelocity.x += *(short*)pbData;
        pbData += 2;
        psState->m_vVelocity.y += *(short*)pbData;
        pbData += 2;
        psState->m_vVelocity.z += *(short*)pbData;
        pbData += 2;
    }
    else if (dwFlags & 0x4)
    {
        psState->m_vVelocity.x += *(char*)pbData;
        pbData += 1;
        psState->m_vVelocity.y += *(char*)pbData;
        pbData += 1;
        psState->m_vVelocity.z += *(char*)pbData;
        pbData += 1;
    }
    if (dwFlags & 0x8)
    {
        psState->m_vWantVelocity.x = *(float*)pbData;
        pbData += 4;
        psState->m_vWantVelocity.y = *(float*)pbData;
        pbData += 4;
        psState->m_vWantVelocity.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x10)
    {
        psState->m_vWantVelocity.x += *(short*)pbData;
        pbData += 2;
        psState->m_vWantVelocity.y += *(short*)pbData;
        pbData += 2;
        psState->m_vWantVelocity.z += *(short*)pbData;
        pbData += 2;
    }
    else if (dwFlags & 0x20)
    {
        psState->m_vWantVelocity.x += *(char*)pbData;
        pbData += 1;
        psState->m_vWantVelocity.y += *(char*)pbData;
        pbData += 1;
        psState->m_vWantVelocity.z += *(char*)pbData;
        pbData += 1;
    }
    if (dwFlags & 0x40000)
    {
        psState->m_vAccel.x = *(float*)pbData;
        pbData += 4;
        psState->m_vAccel.y = *(float*)pbData;
        pbData += 4;
        psState->m_vAccel.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x80000)
    {
        psState->m_vAccel.x += *(short*)pbData;
        pbData += 2;
        psState->m_vAccel.y += *(short*)pbData;
        pbData += 2;
        psState->m_vAccel.z += *(short*)pbData;
        pbData += 2;
    }
    else if (dwFlags & 0x100000)
    {
        psState->m_vAccel.x += *(char*)pbData;
        pbData += 1;
        psState->m_vAccel.y += *(char*)pbData;
        pbData += 1;
        psState->m_vAccel.z += *(char*)pbData;
        pbData += 1;
    }
    if (dwFlags & 0x80)
    {
        psState->m_fTurnZ = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x100)
    {
        psState->m_fTurnY = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x200)
    {
        psState->m_fTurnX = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x400)
    {
        psState->m_dwControls = *(DWORD*)pbData;
        pbData += 4;
        psState->KeepControls();
    }
    else if (dwFlags & 0x800)
    {
        psState->m_dwControls = *(short*)pbData;
        pbData += 2;
        psState->KeepControls();
    }
    if (dwFlags & 0x1000)
    {
        psState->m_vTurnNow.z = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x2000)
    {
        psState->m_vTurnNow.y = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x4000)
    {
        psState->m_vTurnNow.x = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x8000)
    {
        psState->m_vUnk048.z = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x10000)
    {
        psState->m_vUnk048.y = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x20000)
    {
        psState->m_vUnk048.x = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x200000)
    {
        psState->m_vServerDir.x = *(float*)pbData;
        pbData += 4;
        psState->m_vServerDir.y = *(float*)pbData;
        pbData += 4;
        psState->m_vServerDir.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x400000)
    {
        psState->m_vServerDir.x += *(short*)pbData * 0.0000005f;
        pbData += 2;
        psState->m_vServerDir.y += *(short*)pbData * 0.0000005f;
        pbData += 2;
        psState->m_vServerDir.z += *(short*)pbData * 0.0000005f;
        pbData += 2;
    }
    else if (dwFlags & 0x800000)
    {
        psState->m_vServerDir.x += *(char*)pbData * 0.0000005f;
        pbData += 1;
        psState->m_vServerDir.y += *(char*)pbData * 0.0000005f;
        pbData += 1;
        psState->m_vServerDir.z += *(char*)pbData * 0.0000005f;
        pbData += 1;
    }
    if (dwFlags & 0x1000000)
    {
        psState->m_vServerRight.x = *(float*)pbData;
        pbData += 4;
        psState->m_vServerRight.y = *(float*)pbData;
        pbData += 4;
        psState->m_vServerRight.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x2000000)
    {
        psState->m_vServerRight.x += *(short*)pbData * 0.0000005f;
        pbData += 2;
        psState->m_vServerRight.y += *(short*)pbData * 0.0000005f;
        pbData += 2;
        psState->m_vServerRight.z += *(short*)pbData * 0.0000005f;
        pbData += 2;
    }
    else if (dwFlags & 0x4000000)
    {
        psState->m_vServerRight.x += *(char*)pbData * 0.0000005f;
        pbData += 1;
        psState->m_vServerRight.y += *(char*)pbData * 0.0000005f;
        pbData += 1;
        psState->m_vServerRight.z += *(char*)pbData * 0.0000005f;
        pbData += 1;
    }
    if (dwFlags & 0x10000000)
    {
        memset(m_pdwBuffer, 0, m_dwSize * sizeof(DWORD));
        BYTE ucGuns = *pbData++;
        pcShip->m_bSequentialFire = ucGuns >> 7;
        ucGuns &= 0x7f;
        for (i = 0; i < ucGuns; i++)
        {
            unsigned int uGun = *(WORD*)pbData;
            pbData += 2;
            float fRate = *pbData / 10.0f;
            if (pcShip->m_pcSceneObj)
            {
                CGunSystemData* pcGun = (CGunSystemData*)pcShip->m_pcSceneObj->FindGunById(uGun, m_pdwBuffer[uGun]);
                if (pcGun)
                    pcGun->SetRate(fRate);
                m_pdwBuffer[uGun]++;
            }
            pbData++;
        }
    }
    psSU->m_fGuessX = 0.0f;
    psSU->m_fGuessY = 0.0f;
    psSU->m_fGuessZ = 0.0f;
    if (dwFlags & 0x20000000)
    {
        psSU->m_fGuessX = *(float*)pbData;
        pbData += 4;
        psSU->m_fGuessY = *(float*)pbData;
        pbData += 4;
        psSU->m_fGuessZ = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x40000000)
    {
        psState->m_sThrottle = *(short*)pbData;
        pbData += 2;
    }
    if (dwFlags & 0x80000000)
    {
        dwFlags = *(DWORD*)pbData;
        pbData += 4;
        if (dwFlags & 0x1)
        {
            for (i = 0; i < 3; i++)
            {
                psTargets->m_adwIds[i] = *(DWORD*)pbData;
                pbData += 4;
                BYTE ucShare = *pbData++;
                if (ucShare & 0x80)
                {
                    ucShare &= 0x7f;
                    psTargets->m_dwTarget = psTargets->m_adwIds[i];
                }
                CPlayer* pcSelf = g_pcWorld->FindSelfByNetId(psTargets->m_adwIds[i]);
                if (pcSelf)
                    psTargets->m_adwShares[(BYTE)pcSelf->m_dwNetId] = ucShare;
            }
        }
        if (dwFlags & 0x2)
        {
            psSU->m_pcHitLog->m_dwCount = *pbData++;
            for (i = 0; i < (int)psSU->m_pcHitLog->m_dwCount; i++)
            {
                psSU->m_pcHitLog->m_adwNetIds[i] = *(DWORD*)pbData;
                pbData += 4;
                psSU->m_pcHitLog->m_acGuns[i] = *pbData++;
                psSU->m_pcHitLog->m_abHits[i] = *pbData++;
            }
        }
        if (dwFlags & 0x20)
            psSU->m_psStatus->m_cDamageLevel = *pbData++;
        if (dwFlags & 0x4)
        {
            psSU->m_psStatus->m_dwPing = *pbData++;
            psSU->m_psStatus->m_dwPing *= 10;
        }
        if (dwFlags & 0x8)
            psSU->m_psStatus->m_byFps = *pbData++;
        if (dwFlags & 0x10)
        {
            psSU->m_psStatus->m_sShields = *(short*)pbData;
            pbData += 2;
        }
        if (dwFlags & 0x40)
        {
            psSU->m_cEcm = *pbData++;
            psSU->m_cEccm = *pbData++;
        }
        else
            psSU->m_cEcm = 0;
        if (dwFlags & 0x100)
        {
            psSU->m_psStats->m_bValid = true;
            psSU->m_psStats->m_sKills = *(short*)pbData;
            pbData += 2;
            psSU->m_psStats->m_sDeaths = *(short*)pbData;
            pbData += 2;
            psSU->m_sBounty = (short)*(long*)pbData;
            pbData += 4;
            psSU->m_psStats->m_lScore = *(long*)pbData;
            pbData += 4;
        }
        if (dwFlags & 0x200)
        {
            psSU->m_psStats->m_bFullStats = true;
            psSU->m_psStats->m_sKills = *(short*)pbData;
            pbData += 2;
            psSU->m_psStats->m_sDeaths = *(short*)pbData;
            pbData += 2;
            psSU->m_sBounty = (short)*(long*)pbData;
            pbData += 4;
            psSU->m_psStats->m_dwShotsFired = *(DWORD*)pbData;
            pbData += 4;
            psSU->m_psStats->m_dwShotsHit = *(DWORD*)pbData;
            pbData += 4;
            psSU->m_psStats->m_wUnk14 = *(WORD*)pbData;
            pbData += 10;
            psSU->m_psStats->m_lScore = *(long*)pbData;
            pbData += 4;
        }
        if (dwFlags & 0x400)
        {
            if (!psSU->pubHostiles)
                g_cLog.Printf("WARNING: psSU->pubHostiles was NULL");
            else
                for (int j = 0; j < psSU->m_iPlayers + 1; j++)
                    psSU->pubHostiles[j] = 0;
            for (i = *pbData++; i > 0; i--)
            {
                if (psSU->pubHostiles)
                    psSU->pubHostiles[i] = *pbData;
                pbData++;
            }
        }
        if (dwFlags & 0x800)
        {
            if (!psSU->pubAllied)
                g_cLog.Printf("WARNING: psSU->pubAllied was NULL");
            else
            {
                for (i = 0; i < psSU->m_iPlayers + 1; i++)
                    psSU->pubAllied[i] = 0;
                for (i = *pbData++; i > 0; i--)
                    psSU->pubAllied[*pbData++] = 5;
            }
        }
        if (dwFlags & 0x80)
        {
            psSU->m_bHasChecksum = true;
            psSU->m_wChecksum = *(WORD*)pbData;
            pbData += 2;
        }
        return pbData - pbStart;
    }
    return pbData - pbStart;
}
