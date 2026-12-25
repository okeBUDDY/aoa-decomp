// CClientCommF88: packs and unpacks position updates (0x495ec0-0x4984ad). Its log
// text calls it CSystemPacker; the original file name is not known.
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/LogFile.hpp"
#include "../UtilCode/Timer.hpp"
#include "../UtilCode/Random.hpp"
#include "../AoAClientCode/ClientComm.h"
#include "../AoAClientCode/AoAGame.h"
#include "../AoADBaseCode/AoA_ShipSystem.hpp"
#include "../AoADBaseCode/GunSystemData.hpp"

extern CTimer* g_pTimer;                // 0x5e350c
extern CRandom* g_pRandom;              // 0x5e34ec

// FUNCTION: 0x495ec0 ?Reset@SNetFireState@@QAEXXZ
void SNetFireState::Reset()
{
    memset(this, 0, 0x210);
    m_pdwIntervals = NULL;
}

// FUNCTION: 0x495ee0 ??0CClientCommF88@@QAE@XZ
CClientCommF88::CClientCommF88()
{
    m_dwSize = 5000;
    m_pdwBuffer = new DWORD[5000];
}

// FUNCTION: 0x495f00 ??1CClientCommF88@@QAE@XZ
CClientCommF88::~CClientCommF88()
{
    delete[] m_pdwBuffer;
}

// The state being packed into, and how often its parts may be sent.
static SNetFireState* g_psSent;         // 0x5e3b30
static DWORD* g_pdwIntervals;           // 0x5e3b34

// Whether part i may be sent now; if so its next time is set and it is counted.
static inline bool IsDue(int i)
{
    if (g_pdwIntervals[i] != 1 && g_psSent->m_adwNext[i] < g_pTimer->GetNow())
    {
        g_psSent->m_adwNext[i] = g_pTimer->GetNow() + g_pdwIntervals[i];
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

// NEAR MISS: 2 of 7,292 bytes: the add in the aim point's IsDue has its operands the other way.
// FUNCTION: 0x495f10 ?Encode@CClientCommF88@@QAEXPAEPAK1PAUSPositionData@@PAUSNetFireState@@@Z
void CClientCommF88::Encode(BYTE* pbOut, DWORD* pdwLen, DWORD* pdwFlags, SPositionData* psData, SNetFireState* psFire)
{
    if (!pbOut || !pdwLen || !pdwFlags || !psData || !psFire || !psFire->m_pdwIntervals || !psData->m_psStats)
        return;
    BYTE* pbStart = pbOut;
    SShipState* psState = psData->m_psState;
    CGameShip* pcShip = psData->m_pcShip;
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
            iX = (int)psState->m_vUnk054.x - g_psSent->m_sVelocity.x;
            iY = (int)psState->m_vUnk054.y - g_psSent->m_sVelocity.y;
            iZ = (int)psState->m_vUnk054.z - g_psSent->m_sVelocity.z;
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
            else if (uX || uY || uZ || g_pRandom->RandInt(1, 10) == 10)
            {
                *pdwFlags |= 0x1;
                g_psSent->m_adwSent[UPDATE_VELOCITY]--;
                *(float*)pbOut = psState->m_vUnk054.x;
                pbOut += 4;
                *(float*)pbOut = psState->m_vUnk054.y;
                pbOut += 4;
                *(float*)pbOut = psState->m_vUnk054.z;
                pbOut += 4;
            }
            g_psSent->m_sVelocity.x = (int)psState->m_vUnk054.x;
            g_psSent->m_sVelocity.y = (int)psState->m_vUnk054.y;
            g_psSent->m_sVelocity.z = (int)psState->m_vUnk054.z;
        }
        if (IsDue(UPDATE_UNKE8))
        {
            iX = (int)psState->m_vUnk0e8.x - g_psSent->m_sUnk0e8.x;
            iY = (int)psState->m_vUnk0e8.y - g_psSent->m_sUnk0e8.y;
            iZ = (int)psState->m_vUnk0e8.z - g_psSent->m_sUnk0e8.z;
            if (iX || iY || iZ || bFull)
            {
                uX = iX > 0 ? iX : -iX;
                uY = iY > 0 ? iY : -iY;
                uZ = iZ > 0 ? iZ : -iZ;
                if (uX < 0x7f && uY < 0x7f && uZ < 0x7f && !bFull)
                {
                    *pdwFlags |= 0x20;
                    g_psSent->m_adwSent[UPDATE_UNKE8_CHAR]++;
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
                    g_psSent->m_adwSent[UPDATE_UNKE8_SHORT]++;
                    *(short*)pbOut = iX;
                    pbOut += 2;
                    *(short*)pbOut = iY;
                    pbOut += 2;
                    *(short*)pbOut = iZ;
                    pbOut += 2;
                }
                else if (uX || uY || uZ || g_pRandom->RandInt(1, 10) == 10)
                {
                    *pdwFlags |= 0x8;
                    g_psSent->m_adwSent[UPDATE_UNKE8]--;
                    *(float*)pbOut = psState->m_vUnk0e8.x;
                    pbOut += 4;
                    *(float*)pbOut = psState->m_vUnk0e8.y;
                    pbOut += 4;
                    *(float*)pbOut = psState->m_vUnk0e8.z;
                    pbOut += 4;
                }
                g_psSent->m_sUnk0e8.x = (int)psState->m_vUnk0e8.x;
                g_psSent->m_sUnk0e8.y = (int)psState->m_vUnk0e8.y;
                g_psSent->m_sUnk0e8.z = (int)psState->m_vUnk0e8.z;
            }
        }
        if (IsDue(UPDATE_UNK60))
        {
            iX = (int)psState->m_vUnk060.x - g_psSent->m_sUnk060.x;
            iY = (int)psState->m_vUnk060.y - g_psSent->m_sUnk060.y;
            iZ = (int)psState->m_vUnk060.z - g_psSent->m_sUnk060.z;
            if (iX || iY || iZ || bFull)
            {
                uX = iX > 0 ? iX : -iX;
                uY = iY > 0 ? iY : -iY;
                uZ = iZ > 0 ? iZ : -iZ;
                if (!bFull && uX < 0x7f && uY < 0x7f && uZ < 0x7f)
                {
                    *pdwFlags |= 0x100000;
                    g_psSent->m_adwSent[UPDATE_UNK60_CHAR]++;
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
                    g_psSent->m_adwSent[UPDATE_UNK60_SHORT]++;
                    *(short*)pbOut = iX;
                    pbOut += 2;
                    *(short*)pbOut = iY;
                    pbOut += 2;
                    *(short*)pbOut = iZ;
                    pbOut += 2;
                }
                else if (uX || uY || uZ || g_pRandom->RandInt(1, 10) == 10)
                {
                    *pdwFlags |= 0x40000;
                    g_psSent->m_adwSent[UPDATE_UNK60]--;
                    *(float*)pbOut = psState->m_vUnk060.x;
                    pbOut += 4;
                    *(float*)pbOut = psState->m_vUnk060.y;
                    pbOut += 4;
                    *(float*)pbOut = psState->m_vUnk060.z;
                    pbOut += 4;
                }
                g_psSent->m_sUnk060.x = (int)psState->m_vUnk060.x;
                g_psSent->m_sUnk060.y = (int)psState->m_vUnk060.y;
                g_psSent->m_sUnk060.z = (int)psState->m_vUnk060.z;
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
        if ((int)psState->m_dwUnk02c < 0)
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
        else if (psState->m_dwControls != g_psSent->m_dwControls || g_pRandom->RandInt(1, 10) == 10)
        {
            *pdwFlags |= 0x400;
            *(DWORD*)pbOut = psState->m_dwControls & ~2;
            pbOut += 4;
        }
        g_psSent->m_dwControls = psState->m_dwControls;
    }
    if (((int)psState->m_vUnk03c.z != (int)g_psSent->m_fUnk03cZ && IsDue(UPDATE_UNK3C_Z)) || bFull)
    {
        *pdwFlags |= 0x1000;
        *(float*)pbOut = psState->m_vUnk03c.z;
        pbOut += 4;
        g_psSent->m_fUnk03cZ = psState->m_vUnk03c.z;
    }
    if (((int)psState->m_vUnk03c.y != (int)g_psSent->m_fUnk03cY && IsDue(UPDATE_UNK3C_Y)) || bFull)
    {
        *pdwFlags |= 0x2000;
        *(float*)pbOut = psState->m_vUnk03c.y;
        pbOut += 4;
        g_psSent->m_fUnk03cY = psState->m_vUnk03c.y;
    }
    if (((int)psState->m_vUnk03c.x != (int)g_psSent->m_fUnk03cX && IsDue(UPDATE_UNK3C_X)) || bFull)
    {
        *pdwFlags |= 0x4000;
        *(float*)pbOut = psState->m_vUnk03c.x;
        pbOut += 4;
        g_psSent->m_fUnk03cX = psState->m_vUnk03c.x;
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
    if (pcShip->m_pcSystems && (IsDue(UPDATE_GUNS) || bFull))
    {
        bool bChanged = false;
        CPtrDNode<CShipSystem>* pcNode;
        for (pcNode = pcShip->m_pcSystems->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->GetNext())
        {
            if (pcNode->GetItem()->IsGunSystem())
            {
                CGunShipSystem* pcGun = (CGunShipSystem*)pcNode->GetItem();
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
            for (pcNode = pcShip->m_pcSystems->m_cSystems.m_pcFirstNode; pcNode; pcNode = pcNode->GetNext())
            {
                if (pcNode->GetItem()->IsGunSystem())
                {
                    CGunShipSystem* pcGun = (CGunShipSystem*)pcNode->GetItem();
                    (*pbCount)++;
                    if (pcGun->m_dwId > 65000)
                        g_cLog.Printf("WARNING CSystemPacker::PackSystemInfo Unique ID[%d] too large for 16-bit", pcGun->m_dwId);
                    *(WORD*)pbOut = (WORD)pcGun->GetId();
                    pbOut += 2;
                    *pbOut++ = (BYTE)(pcGun->m_fSentRate * 10.0f);
                }
            }
            *pdwFlags |= 0x10000000;
            if (pcShip->m_bUnk198)
                *pbCount |= 0x80;
        }
    }
    if (IsDue(UPDATE_GUESS))
    {
        float fGuess = psData->m_fGuessX;
        fGuess += psData->m_fGuessY;
        fGuess += psData->m_fGuessZ;
        if (g_psSent->m_fGuess != fGuess)
        {
            g_psSent->m_fGuess = fGuess;
            *pdwFlags |= 0x20000000;
            *(float*)pbOut = psData->m_fGuessX;
            pbOut += 4;
            *(float*)pbOut = psData->m_fGuessY;
            pbOut += 4;
            *(float*)pbOut = psData->m_fGuessZ;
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
        for (i = 0; i < g_pGame->m_pcArena->m_ucEntries; i++)
        {
            *(DWORD*)pbOut = g_pGame->m_pcArena->m_pdwWindowTarget[(BYTE)i];
            pbOut += 4;
            CGameShip* pcTarget = g_pGame->m_pcArena->GetEntry(i);
            if (pcTarget)
            {
                if (i == (BYTE)g_pGame->m_pcArena->m_cWindow)
                    *pbOut = pcTarget->GetWindowSlot() | 0x80;
                else
                    *pbOut = pcTarget->GetWindowSlot();
            }
            else
                *pbOut = 0;
            pbOut++;
        }
    }
    if (psData->m_pcHitLog && IsDue(UPDATE_HITS))
    {
        START_MORE();
        *pdwFlags |= 0x2;
        if (psData->m_pcHitLog->m_dwCount >= 0xff)
            return;
        *pbOut++ = (BYTE)psData->m_pcHitLog->m_dwCount;
        for (i = 0; i < (int)psData->m_pcHitLog->m_dwCount; i++)
        {
            *(DWORD*)pbOut = psData->m_pcHitLog->m_adwNetIds[i];
            pbOut += 4;
            *pbOut++ = psData->m_pcHitLog->m_acGuns[i];
            *pbOut++ = psData->m_pcHitLog->m_abHits[i];
        }
        g_pGame->m_pcHitLog->Clear();
    }
    if (psData->m_psStatus)
    {
        if (IsDue(UPDATE_DAMAGE))
        {
            if (psData->m_psStatus->m_cDamageLevel)
            {
                START_MORE();
                *pdwFlags |= 0x20;
                *pbOut++ = psData->m_psStatus->m_cDamageLevel;
            }
        }
        if (IsDue(UPDATE_PING))
        {
            if (psData->m_psStatus->m_dwPing)
            {
                START_MORE();
                DWORD dwPing = psData->m_psStatus->m_dwPing / 10;
                if (dwPing > 0xff)
                    dwPing = 0xff;
                *pdwFlags |= 0x4;
                *pbOut++ = (BYTE)dwPing;
            }
        }
        if (IsDue(UPDATE_FPS))
        {
            if (psData->m_psStatus->m_byFps)
            {
                START_MORE();
                *pdwFlags |= 0x8;
                *pbOut++ = psData->m_psStatus->m_byFps;
            }
        }
        if (IsDue(UPDATE_SHIELDS))
        {
            if (psData->m_psStatus->m_sShields)
            {
                START_MORE();
                *pdwFlags |= 0x10;
                *(short*)pbOut = psData->m_psStatus->m_sShields;
                pbOut += 2;
            }
        }
    }
    if (IsDue(UPDATE_ECM))
    {
        if (psData->m_cEcm)
        {
            START_MORE();
            *pdwFlags |= 0x40;
            *pbOut++ = psData->m_cEcm;
            *pbOut++ = psData->m_cEccm;
        }
    }
    if (IsDue(UPDATE_SCORE))
    {
        if (psData->m_psStats->m_bValid && !psData->m_psStats->m_bUnk21)
        {
            START_MORE();
            *pdwFlags |= 0x100;
            *(short*)pbOut = psData->m_psStats->m_sKills;
            pbOut += 2;
            *(short*)pbOut = psData->m_psStats->m_sDeaths;
            pbOut += 2;
            *(short*)pbOut = psData->m_sBounty;
            pbOut += 2;
            *(short*)pbOut = 0;
            pbOut += 2;
            *(long*)pbOut = psData->m_psStats->m_lScore;
            pbOut += 4;
        }
    }
    if (IsDue(UPDATE_STATS))
    {
        if (psData->m_psStats->m_bUnk21)
        {
            START_MORE();
            *pdwFlags |= 0x200;
            *(short*)pbOut = psData->m_psStats->m_sKills;
            pbOut += 2;
            *(short*)pbOut = psData->m_psStats->m_sDeaths;
            pbOut += 2;
            *(short*)pbOut = psData->m_sBounty;
            pbOut += 2;
            *(short*)pbOut = 0;
            pbOut += 2;
            *(DWORD*)pbOut = psData->m_psStats->m_dwShotsFired;
            pbOut += 4;
            *(DWORD*)pbOut = psData->m_psStats->m_dwShotsHit;
            pbOut += 4;
            *(WORD*)pbOut = psData->m_psStats->m_wUnk14;
            pbOut += 2;
            *(DWORD*)pbOut = psData->m_psStats->m_dwUnk18;
            pbOut += 4;
            *(DWORD*)pbOut = psData->m_psStats->m_dwUnk1c;
            pbOut += 4;
            *(long*)pbOut = psData->m_psStats->m_lScore;
            pbOut += 4;
        }
    }
    if (IsDue(UPDATE_ALLIED))
    {
        if (psData->m_psStats->m_bValid)
        {
            START_MORE();
            int j = 0;
            for (i = 1; i < g_pGame->m_ucGameType; i++)
                if (g_pGame->m_acSelf[i].m_iWindowMode == 5)
                    j++;
            if (j)
            {
                *pdwFlags |= 0x800;
                *pbOut++ = j;
                for (i = 1; i < g_pGame->m_ucGameType; i++)
                {
                    if (g_pGame->m_acSelf[i].m_iWindowMode == 5)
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
        if (psData->m_bHasChecksum)
        {
            START_MORE();
            *pdwFlags |= 0x80;
            *(WORD*)pbOut = psData->m_wChecksum;
            pbOut += 2;
        }
    }
    *pdwLen = pbOut - pbStart;
}

// NEAR MISS: 7 bytes: two stack slots are swapped, and the index order of the allied loop.
// FUNCTION: 0x497b90 ?Decode@CClientCommF88@@QAEHPAEPAUSPositionData@@K@Z
int CClientCommF88::Decode(BYTE* pbData, SPositionData* psData, DWORD dwFlags)
{
    int i;
    SShipState* psState = psData->m_psState;
    STargetShares* psTargets = psData->m_psTargets;
    CGameShip* pcShip = psData->m_pcShip;
    psData->m_cEcm = 0;
    psData->m_cEccm = 0;
    psData->m_psStats->m_bValid = false;
    psData->m_psStats->m_bUnk21 = false;
    psData->m_bHasChecksum = false;
    if (psData->m_pcHitLog)
        psData->m_pcHitLog->m_dwCount = 0;
    BYTE* pbStart = pbData;
    if (dwFlags & 0x40)
    {
        psState->m_vUnk070.x = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk070.y = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk070.z = *(float*)pbData;
        pbData += 4;
        if (pcShip->m_bUnk310)
            psState->SetPos(psState->m_vUnk070.x, psState->m_vUnk070.y, psState->m_vUnk070.z);
    }
    if (dwFlags & 0x1)
    {
        psState->m_vUnk054.x = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk054.y = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk054.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x2)
    {
        psState->m_vUnk054.x += *(short*)pbData;
        pbData += 2;
        psState->m_vUnk054.y += *(short*)pbData;
        pbData += 2;
        psState->m_vUnk054.z += *(short*)pbData;
        pbData += 2;
    }
    else if (dwFlags & 0x4)
    {
        psState->m_vUnk054.x += *(char*)pbData;
        pbData += 1;
        psState->m_vUnk054.y += *(char*)pbData;
        pbData += 1;
        psState->m_vUnk054.z += *(char*)pbData;
        pbData += 1;
    }
    if (dwFlags & 0x8)
    {
        psState->m_vUnk0e8.x = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk0e8.y = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk0e8.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x10)
    {
        psState->m_vUnk0e8.x += *(short*)pbData;
        pbData += 2;
        psState->m_vUnk0e8.y += *(short*)pbData;
        pbData += 2;
        psState->m_vUnk0e8.z += *(short*)pbData;
        pbData += 2;
    }
    else if (dwFlags & 0x20)
    {
        psState->m_vUnk0e8.x += *(char*)pbData;
        pbData += 1;
        psState->m_vUnk0e8.y += *(char*)pbData;
        pbData += 1;
        psState->m_vUnk0e8.z += *(char*)pbData;
        pbData += 1;
    }
    if (dwFlags & 0x40000)
    {
        psState->m_vUnk060.x = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk060.y = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk060.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x80000)
    {
        psState->m_vUnk060.x += *(short*)pbData;
        pbData += 2;
        psState->m_vUnk060.y += *(short*)pbData;
        pbData += 2;
        psState->m_vUnk060.z += *(short*)pbData;
        pbData += 2;
    }
    else if (dwFlags & 0x100000)
    {
        psState->m_vUnk060.x += *(char*)pbData;
        pbData += 1;
        psState->m_vUnk060.y += *(char*)pbData;
        pbData += 1;
        psState->m_vUnk060.z += *(char*)pbData;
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
        psState->m_vUnk03c.z = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x2000)
    {
        psState->m_vUnk03c.y = *(float*)pbData;
        pbData += 4;
    }
    if (dwFlags & 0x4000)
    {
        psState->m_vUnk03c.x = *(float*)pbData;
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
        psState->m_vUnk088.x = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk088.y = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk088.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x400000)
    {
        psState->m_vUnk088.x += *(short*)pbData * 0.0000005f;
        pbData += 2;
        psState->m_vUnk088.y += *(short*)pbData * 0.0000005f;
        pbData += 2;
        psState->m_vUnk088.z += *(short*)pbData * 0.0000005f;
        pbData += 2;
    }
    else if (dwFlags & 0x800000)
    {
        psState->m_vUnk088.x += *(char*)pbData * 0.0000005f;
        pbData += 1;
        psState->m_vUnk088.y += *(char*)pbData * 0.0000005f;
        pbData += 1;
        psState->m_vUnk088.z += *(char*)pbData * 0.0000005f;
        pbData += 1;
    }
    if (dwFlags & 0x1000000)
    {
        psState->m_vUnk07c.x = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk07c.y = *(float*)pbData;
        pbData += 4;
        psState->m_vUnk07c.z = *(float*)pbData;
        pbData += 4;
    }
    else if (dwFlags & 0x2000000)
    {
        psState->m_vUnk07c.x += *(short*)pbData * 0.0000005f;
        pbData += 2;
        psState->m_vUnk07c.y += *(short*)pbData * 0.0000005f;
        pbData += 2;
        psState->m_vUnk07c.z += *(short*)pbData * 0.0000005f;
        pbData += 2;
    }
    else if (dwFlags & 0x4000000)
    {
        psState->m_vUnk07c.x += *(char*)pbData * 0.0000005f;
        pbData += 1;
        psState->m_vUnk07c.y += *(char*)pbData * 0.0000005f;
        pbData += 1;
        psState->m_vUnk07c.z += *(char*)pbData * 0.0000005f;
        pbData += 1;
    }
    if (dwFlags & 0x10000000)
    {
        memset(m_pdwBuffer, 0, m_dwSize * sizeof(DWORD));
        BYTE ucGuns = *pbData++;
        pcShip->m_bUnk198 = ucGuns >> 7;
        ucGuns &= 0x7f;
        for (i = 0; i < ucGuns; i++)
        {
            unsigned int uGun = *(WORD*)pbData;
            pbData += 2;
            float fRate = *pbData * 0.1f;
            if (pcShip->m_pcSystems)
            {
                CGunShipSystem* pcGun = (CGunShipSystem*)pcShip->m_pcSystems->FindGunById(uGun, m_pdwBuffer[uGun]);
                if (pcGun)
                    pcGun->SetRate(fRate);
                m_pdwBuffer[uGun]++;
            }
            pbData++;
        }
    }
    psData->m_fGuessX = 0.0f;
    psData->m_fGuessY = 0.0f;
    psData->m_fGuessZ = 0.0f;
    if (dwFlags & 0x20000000)
    {
        psData->m_fGuessX = *(float*)pbData;
        pbData += 4;
        psData->m_fGuessY = *(float*)pbData;
        pbData += 4;
        psData->m_fGuessZ = *(float*)pbData;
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
                CGameSelf* pcSelf = g_pGame->FindSelfByNetId(psTargets->m_adwIds[i]);
                if (pcSelf)
                    psTargets->m_adwShares[(BYTE)pcSelf->m_dwNetId] = ucShare;
            }
        }
        if (dwFlags & 0x2)
        {
            psData->m_pcHitLog->m_dwCount = *pbData++;
            for (i = 0; i < (int)psData->m_pcHitLog->m_dwCount; i++)
            {
                psData->m_pcHitLog->m_adwNetIds[i] = *(DWORD*)pbData;
                pbData += 4;
                psData->m_pcHitLog->m_acGuns[i] = *pbData++;
                psData->m_pcHitLog->m_abHits[i] = *pbData++;
            }
        }
        if (dwFlags & 0x20)
            psData->m_psStatus->m_cDamageLevel = *pbData++;
        if (dwFlags & 0x4)
        {
            psData->m_psStatus->m_dwPing = *pbData++;
            psData->m_psStatus->m_dwPing *= 10;
        }
        if (dwFlags & 0x8)
            psData->m_psStatus->m_byFps = *pbData++;
        if (dwFlags & 0x10)
        {
            psData->m_psStatus->m_sShields = *(short*)pbData;
            pbData += 2;
        }
        if (dwFlags & 0x40)
        {
            psData->m_cEcm = *pbData++;
            psData->m_cEccm = *pbData++;
        }
        else
            psData->m_cEcm = 0;
        if (dwFlags & 0x100)
        {
            psData->m_psStats->m_bValid = true;
            psData->m_psStats->m_sKills = *(short*)pbData;
            pbData += 2;
            psData->m_psStats->m_sDeaths = *(short*)pbData;
            pbData += 2;
            psData->m_sBounty = (short)*(long*)pbData;
            pbData += 4;
            psData->m_psStats->m_lScore = *(long*)pbData;
            pbData += 4;
        }
        if (dwFlags & 0x200)
        {
            psData->m_psStats->m_bUnk21 = true;
            psData->m_psStats->m_sKills = *(short*)pbData;
            pbData += 2;
            psData->m_psStats->m_sDeaths = *(short*)pbData;
            pbData += 2;
            psData->m_sBounty = (short)*(long*)pbData;
            pbData += 4;
            psData->m_psStats->m_dwShotsFired = *(DWORD*)pbData;
            pbData += 4;
            psData->m_psStats->m_dwShotsHit = *(DWORD*)pbData;
            pbData += 4;
            psData->m_psStats->m_wUnk14 = *(WORD*)pbData;
            pbData += 10;
            psData->m_psStats->m_lScore = *(long*)pbData;
            pbData += 4;
        }
        if (dwFlags & 0x400)
        {
            if (!psData->m_pubHostiles)
                g_cLog.Printf("WARNING: psSU->pubHostiles was NULL");
            else
                for (int j = 0; j < psData->m_iPlayers + 1; j++)
                    psData->m_pubHostiles[j] = 0;
            for (i = *pbData++; i > 0; i--)
            {
                if (psData->m_pubHostiles)
                    psData->m_pubHostiles[i] = *pbData;
                pbData++;
            }
        }
        if (dwFlags & 0x800)
        {
            if (!psData->m_pubAllied)
                g_cLog.Printf("WARNING: psSU->pubAllied was NULL");
            else
            {
                for (i = 0; i < psData->m_iPlayers + 1; i++)
                    psData->m_pubAllied[i] = 0;
                for (i = *pbData++; i > 0; i--)
                    psData->m_pubAllied[*pbData++] = 5;
            }
        }
        if (dwFlags & 0x80)
        {
            psData->m_bHasChecksum = true;
            psData->m_wChecksum = *(WORD*)pbData;
            pbData += 2;
        }
    }
    return pbData - pbStart;
}
