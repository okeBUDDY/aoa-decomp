// What an AI script can do and the events it does it on (0x4e0300-0x4e0d6f,
// original directory D:\dv\aoa\src\AoAAICode; the file name is a guess).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "GfxObj.hpp"
#include <math.h>
#include "ClientComm.h"
#include "Random.hpp"
#include "AIActions.hpp"

extern CRandom* g_pcRandom;          // 0x5e34ec

// FUNCTION: AOA_2_8_0 0x4e0300
// ?DoAction@CActionAcquireHostile@@UAEXPAVCObjectAI@@@Z
void CActionAcquireHostile::DoAction(CObjectAI* pcObjAI)
{
    g_cLog.Printf("Acquiring Hostile Target");
    if (!pcObjAI)
    {
        g_cLog.Printf("WARNING CActionAcquireHostile::DoAction pcObjAI null");
        return;
    }
    CGameShip* pcObj = pcObjAI->m_pcObjControlling;
    CShipSystem* pcSystem = pcObjAI->m_pcSystem;
    if (!pcObj)
    {
        g_cLog.Printf("WARNING CActionAcquireHostile::DoAction pcObj null");
        return;
    }
    pcObjAI->SetTarget(NULL);
    float fX, fY, fZ;
    if (pcSystem)
    {
        CGfxObj* pcGfx = (CGfxObj*)pcSystem->LookUpLink(0x51870005);
        if (!pcGfx)
        {
            g_cLog.Printf("WARNING CActionAcquireHostile::DoAction GetGfxLink returned NULL");
            return;
        }
        fX = pcGfx->GetWorldPos()->x;
        fY = pcGfx->GetWorldPos()->y;
        fZ = pcGfx->GetWorldPos()->z;
    }
    else
    {
        fX = pcObj->m_sState.m_vPos.x;
        fY = pcObj->m_sState.m_vPos.y;
        fZ = pcObj->m_sState.m_vPos.z;
    }
    float fBest2 = m_fRange2;
    pcObjAI->m_iTargetDist = 0;
    int i;
    for (i = 0; i < g_pcWorld->m_ucMaxPlayers; i++)
    {
        CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
        if (pcSelf->m_bActive && pcSelf->m_pTeam != pcObj->m_pTeam && !pcSelf->m_bChaseTarget)
        {
            float fDZ = pcSelf->m_sState.m_vPos.z - fZ;
            float fDY = pcSelf->m_sState.m_vPos.y - fY;
            float fDX = pcSelf->m_sState.m_vPos.x - fX;
            float fDist2 = fDX * fDX + fDY * fDY + fDZ * fDZ;
            if (fDist2 < fBest2)
            {
                fBest2 = fDist2;
                pcObjAI->m_iTargetDist = (int)sqrtf(fDist2);
                pcObjAI->SetTarget(pcSelf);
            }
        }
    }
    for (i = 0; i < g_pcWorld->m_usMaxObjects; i++)
    {
        CGameShip* pcShip = g_pcWorld->GetShip(i);
        if (pcShip->m_bActive && pcShip->m_pTeam != pcObj->m_pTeam && !pcShip->m_bChaseTarget &&
            pcShip->m_bAITarget)
        {
            float fDZ = pcShip->m_sState.m_vPos.z - fZ;
            float fDY = pcShip->m_sState.m_vPos.y - fY;
            float fDX = pcShip->m_sState.m_vPos.x - fX;
            float fDist2 = fDX * fDX + fDY * fDY + fDZ * fDZ;
            if (fDist2 < fBest2)
            {
                fBest2 = fDist2;
                pcObjAI->m_iTargetDist = (int)sqrtf(fDist2);
                pcObjAI->SetTarget(pcShip);
            }
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4e0580
// ??0CActionEmit@@QAE@XZ
CActionEmit::CActionEmit()
{
    m_pcString = NULL;
    m_iEmitType = 0;
}

// FUNCTION: AOA_2_8_0 0x4e05c0
// ??1CActionEmit@@UAE@XZ
CActionEmit::~CActionEmit()
{
    if (m_pcString)
    {
        delete m_pcString;
        m_pcString = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4e0630
// ?SetStringToEmit@CActionEmit@@QAEXPBD@Z
void CActionEmit::SetStringToEmit(const char* pcStr)
{
    if (!pcStr)
    {
        g_cLog.Printf("PANIC ::SetStringToEmit buf NULL");
        return;
    }
    if (m_pcString)
    {
        delete m_pcString;
        m_pcString = NULL;
    }
    m_pcString = new char[strlen(pcStr) + 1];
    strcpy(m_pcString, pcStr);
}

static inline void Tell(int iSelf, DWORD dwTo, CStr& rcText)
{
    g_pcComm->SendDirectMessage(iSelf, dwTo, 0, &rcText);
}

// FUNCTION: AOA_2_8_0 0x4e06b0
// ?DoAction@CActionEmit@@UAEXPAVCObjectAI@@@Z
void CActionEmit::DoAction(CObjectAI* pcObjAI)
{
    if (!m_pcString)
    {
        g_cLog.Printf("WARNING CActionEmit::DoAction null String");
        return;
    }
    if (!pcObjAI)
    {
        g_cLog.Printf("WARNING CActionEmit::DoAction null pcObjAI");
        return;
    }
    CGameShip* pcObj = pcObjAI->m_pcObjControlling;
    if (!pcObj)
    {
        g_cLog.Printf("WARNING CActionEmit::DoAction null O");
        return;
    }
    for (int i = 1; i < g_pcWorld->m_ucMaxPlayers; i++)
    {
        CPlayer* pcSelf = &g_pcWorld->m_acSelf[i];
        switch (m_iEmitType)
        {
        case EMIT_HOSTILE:
        case EMIT_FRIEND:
        case EMIT_UNFRIENDLY:
        case EMIT_ALLIED:
        case EMIT_NEUTRAL:
            break;
        case EMIT_TEAM:
            if (pcObj->GetTeam() == pcSelf->m_pTeam)
                Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
            break;
        case EMIT_NOT_TEAM:
            if (pcObj->GetTeam() != pcSelf->GetTeam())
                Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
            break;
        case EMIT_ARENA:
            Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
            break;
        case EMIT_LAST_ATTACKED:
            if (pcObjAI->m_pcTarget && pcObjAI->m_pcTarget == pcSelf)
                Tell(i, pcObj->m_dwNetId, CStr(m_pcString));
            break;
        default:
            g_cLog.Printf("CActionEmit::DoAction unhandled emit type [%d]", m_iEmitType);
            break;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4e09c0
// ??0CActionGuessTargetPosition@@QAE@XZ
CActionGuessTargetPosition::CActionGuessTargetPosition()
{
    m_iTarget = 0;
    m_iAccuracy = ACCURACY_ECM;
    m_fLastAccuracy = 0;
}

// FUNCTION: AOA_2_8_0 0x4e09f0
// ?DoAction@CActionGuessTargetPosition@@UAEXPAVCObjectAI@@@Z
void CActionGuessTargetPosition::DoAction(CObjectAI* pcObjAI)
{
    if (!g_pcWorld->m_bServer)
        return;
    if (!pcObjAI)
    {
        g_cLog.Printf("WARNING CActionGuessTargetPosition::DoAction null pcObjAI");
        return;
    }
    if (!pcObjAI->m_pcObjControlling)
    {
        g_cLog.Printf("WARNING CActionGuessTargetPosition::DoAction [%s] null Object Controlling", pcObjAI->m_szName);
        return;
    }
    if (!pcObjAI->m_pcTarget)
    {
        g_cLog.Printf("WARNING CActionGuessTargetPosition::DoAction [%s] null Target Controlling", pcObjAI->m_szName);
        return;
    }
    float fMiss = 1.0f - pcObjAI->GetAccuracy();
    float fRange = g_pcWorld->m_fGuessRange;
    if (m_iAccuracy == ACCURACY_RANDOM)
        fMiss = 1.0f;
    float fX = g_pcRandom->RandUpTo(fRange) * fMiss;
    float fY = g_pcRandom->RandUpTo(fRange) * fMiss;
    float fZ = g_pcRandom->RandUpTo(fRange) * fMiss;
    m_fLastAccuracy = pcObjAI->GetAccuracy();
    if (g_pcRandom->RandBit())
        fX = -fX;
    if (g_pcRandom->RandBit())
        fY = -fY;
    if (g_pcRandom->RandBit())
        fZ = -fZ;
    pcObjAI->SetGuess(fX, fY, fZ);
}

// FUNCTION: AOA_2_8_0 0x4e0c60
// ??0CActionIntercept@@QAE@XZ
CActionIntercept::CActionIntercept()
{
}

// FUNCTION: AOA_2_8_0 0x4e0d00
// ?DoAction@CActionIntercept@@UAEXPAVCObjectAI@@@Z
void CActionIntercept::DoAction(CObjectAI* pcObjAI)
{
    if (!pcObjAI)
    {
        g_cLog.Printf("WARNING CActionIntercept::DoAction null pcObjAI");
        return;
    }
    CGameShip* pcTarget = g_pcWorld->FindObjectByName(m_sWaypoint.m_cName.Str());
    if (pcTarget)
        pcObjAI->InitInterceptAI(pcTarget);
    else
        pcObjAI->InitInterceptAI(m_fSpeed, m_dwDelay, m_fUnk10, &m_sWaypoint);
}

// Compiled from the headers.
// FUNCTION: AOA_2_8_0 0x4e09e0
// ??1CActionGuessTargetPosition@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4e0ca0
// ??1CActionIntercept@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x4e05a0
// ??_GCActionEmit@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4e0c80
// ??_GCActionIntercept@@UAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4e3850
// ??_GCActionGuessTargetPosition@@UAEPAXI@Z
