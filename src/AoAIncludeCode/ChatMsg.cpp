// Splits a line typed into a chat window into whom it goes to and its text
// (0x49ffc0; the original's file is unknown). The forms are "/command", "@command",
// "\\text" to all, "\p name: text" or "\p: text" to a player, "\s ..." to a squad,
// and "\letters text" to the players of those dispositions.
#include "../AoAClientCode/StdAfx.h"
#include "../AoAClientCode/AoAGame.h"
#include "../AoAClientCode/ChatMsg.h"
#include "AoA_DispMgr.hpp"

inline bool IsAlnum(BYTE c)
{
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

enum { CHAT_TO_PLAYER = 1, CHAT_TO_SQUAD = 2 };

// the first uLen characters of pcText; like CStr::Set, but it reads the size back from the string
inline void AllocPart(CStr& rcStr, unsigned int uLen)
{
    if (rcStr.m_pcStr != 0)
        delete [] rcStr.m_pcStr;
    rcStr.m_uAlloc = uLen;
    rcStr.m_uLength = 0;
    rcStr.m_pcStr = new char[rcStr.m_uAlloc + 1];
    rcStr.m_pcStr[0] = '\0';
}

inline void SetPart(CStr& rcStr, const char* pcText, unsigned int uLen)
{
    AllocPart(rcStr, uLen + 1);
    memcpy(rcStr.m_pcStr, pcText, uLen);
    rcStr.m_pcStr[uLen] = '\0';
    rcStr.UpdateLength();
}

// FUNCTION: 0x49ffc0 ?ParseChatLine@@YA_NPBDPAUSChatMsg@@@Z
bool ParseChatLine(const char* pcText, SChatMsg* psMsg)
{
    int iTo = 0;
    const char* pc = pcText;
    if (!pc)
    {
        psMsg->m_bUnk84 = true;
        psMsg->m_cUnk78 = "No Msg";
        return false;
    }
    const char* pcName = NULL;
    const char* pcEnd = NULL;
    psMsg->m_iUnk60 = 0;
    psMsg->m_iUnk64 = 0;
    while (*pc == ' ' && *pc)
        pc++;
    if (!*pc)
        return false;
    if (*pc != '@' && *pc != '/')
    {
        if (*pc == '\\')
        {
            pc++;
            if (*pc == '\\')
            {
                pc++;
                psMsg->m_cTarget.SetFlag20(true);
            }
            else
            {
                while (*pc == ' ' && *pc)
                    pc++;
                if (!*pc)
                    goto Fail;
                const char* pcNext = pc + 1;
                if (!*pcNext)
                    goto Fail;
                if (!IsAlnum(*pcNext))
                {
                    switch (*pc)
                    {
                    case 'P':
                    case 'p':
                        iTo = CHAT_TO_PLAYER;
                        break;
                    case 'S':
                    case 's':
                        iTo = CHAT_TO_SQUAD;
                        break;
                    }
                }
                if (iTo)
                {
                    while (!IsAlnum(*pcNext) && *pcNext && *pcNext != ':')
                        pcNext++;
                    if (!*pcNext)
                        goto Fail;
                    pc = pcNext + 1;
                    if (!*pc)
                        goto Fail;
                    if (*pcNext == ':')
                    {
                        if (!g_pGame)
                            return false;
                        if (iTo == CHAT_TO_PLAYER)
                        {
                            // the player who wrote last
                            BYTE ucSelf = g_pGame->m_acSelf[0].m_ucLastSender;
                            if (!ucSelf)
                                return false;
                            CGameSelf* pcSelf = &g_pGame->m_acSelf[ucSelf];
                            if (!pcSelf || !pcSelf->m_bUnk223)
                                goto Fail;
                            psMsg->m_cTarget.AddUnk4c(pcSelf->m_dwNetId);
                            pcName = pcSelf->m_szName;
                            pcEnd = pcName + strlen(pcName) + 1;
                        }
                        pc = pcNext + 1;
                    }
                    else
                    {
                        pcName = pcNext;
                        const char* pcColon = pcNext;
                        while (*pcColon != ':' && *pcColon)
                            pcColon++;
                        if (!*pcColon)
                            goto Fail;
                        pc = pcColon + 1;
                        if (!*pc)
                            goto Fail;
                        pcEnd = pcColon--;
                        while (*pcColon == ' ')
                            pcEnd = pcColon--;
                        if (iTo == CHAT_TO_PLAYER)
                        {
                            if (!g_pGame)
                                return false;
                            CStr cName;
                            cName.Set(pcName, pcEnd - pcName);
                            g_cLog.Printf("Seek Name [%s]", cName.Str());
                            CGameSelf* pcSelf = g_pGame->FindSelfByName(cName, true);
                            if (!pcSelf)
                            {
                                psMsg->m_bUnk84 = true;
                                psMsg->m_cUnk78 = "Player Not Found";
                                goto Fail;
                            }
                            psMsg->m_cTarget.AddUnk4c(pcSelf->GetNetId());
                        }
                    }
                }
                else
                {
                    while (IsAlnum(*pc))
                    {
                        unsigned int uDisp = g_cDispMgr.Find(*pc);
                        if (uDisp)
                        {
                            psMsg->m_cTarget.AddUnk38(uDisp);
                            pc++;
                        }
                        else
                            pc++;
                    }
                    if (*pc == ':')
                        pc++;
                    if (!*pc || !pc[1] || !psMsg->m_cTarget.m_cUnk38.m_uCount)
                        return false;
                }
                if (pcName && pcEnd)
                    SetPart(psMsg->m_cUnk68, pcName, pcEnd - pcName);
            }
        }
        else if (!psMsg->m_cTarget.HasConditions(1))
            psMsg->m_cTarget.SetFlag20(true);
    }
    else
    {
        pc++;
        psMsg->m_cTarget.SetFlag10(true);
        while (*pc == ' ' && *pc)
            pc++;
        if (!*pc)
            return false;
        while (IsAlnum(*pc) && *pc)
            pc++;
        while (*pc == ' ' && *pc)
            pc++;
    }
    while (*pc == ' ' && *pc)
        pc++;
    psMsg->m_iUnk60 = pc - pcText;
    psMsg->m_iUnk64 = strlen(pc) + 1;
    return true;
Fail:
    return false;
}
