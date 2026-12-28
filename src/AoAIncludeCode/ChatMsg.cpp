// Splits a line typed into a chat window into whom it goes to and its text
// (0x49FFC0; the original's file is unknown).

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAGame.h"
#include "AoA_DispMgr.hpp"
#include "ChatMsg.h"
#include "TerrainNames.hpp"

// A letter or a digit, in any locale.
inline bool IsAlnum(BYTE c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
         (c >= '0' && c <= '9');
}

enum { CHAT_TO_PLAYER = 1, CHAT_TO_SQUAD = 2 };

// the first uLen characters of pcText; like CStr::Set, but it reads the size
// back from the string
inline void SetPart(CStr& rcStr, const char* pcText, unsigned int uLen) {
  if (rcStr.m_pcStr != 0) delete[] rcStr.m_pcStr;
  rcStr.m_uAlloc = uLen + 1u;
  rcStr.m_uLength = 0u;
  rcStr.m_pcStr = new char[rcStr.m_uAlloc + 1u];
  rcStr.m_pcStr[0] = '\0';
  memcpy(rcStr.m_pcStr, pcText, uLen);
  rcStr.m_pcStr[uLen] = '\0';
  rcStr.UpdateLength();
}

// Finds out for whom a line of the chat is and where its text starts: "text"
// goes to the present target or to all, "\\text" to all, "\P name:text" to a
// player, "\P:text" to the one who wrote last, "\S name:text" to a squad,
// "\AH:text" to the dispositions with these letters, and "@" or "/" starts a
// command.
// Returns false for a line without a text or with a receiver that is not known;
// a line without a prefix goes to the receivers that psMsg has already, or to
// all.
// FUNCTION: AOA_2_8_0 0x49FFC0
// ?ParseChatLine@@YA_NPBDPAUSChatMsg@@@Z
bool ParseChatLine(const char* pcText, SChatMsg* psMsg) {
  int iTo = 0;
  const char* pc = pcText;
  if (!pc) {
    psMsg->m_bError = true;
    psMsg->m_cError = "No Msg";
    return false;
  }
  const char* pcName = NULL;
  const char* pcEnd = NULL;
  psMsg->m_iTextStart = 0;
  psMsg->m_iTextSize = 0;
  while (*pc == ' ' && *pc) pc++;
  if (!*pc) return false;
  // @ or / starts a command, a backslash names the receivers
  if (*pc != '@' && *pc != '/') {
    if (*pc == '\\') {
      pc++;
      // two backslashes: to everyone
      if (*pc == '\\') {
        pc++;
        psMsg->m_cTarget.SetAll(true);
      } else {
        while (*pc == ' ' && *pc) pc++;
        if (!*pc) goto Fail;
        const char* pcNext = pc + 1;
        if (!*pcNext) goto Fail;
        // P or S alone is a player or a squad, anything else a row of letters
        // for dispositions
        if (!IsAlnum(*pcNext)) {
          switch (*pc) {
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
        if (iTo) {
          while (!IsAlnum(*pcNext) && *pcNext && *pcNext != ':') pcNext++;
          if (!*pcNext) goto Fail;
          pc = pcNext + 1;
          if (!*pc) goto Fail;
          if (*pcNext == ':') {
            if (!g_pcWorld) return false;
            if (iTo == CHAT_TO_PLAYER) {
              // the player who wrote last
              BYTE ucSender = g_pcWorld->m_acSelf[0].m_ucLastSender;
              if (!ucSender) return false;
              CPlayer* pcSender = &g_pcWorld->m_acSelf[ucSender];
              if (!pcSender || !pcSender->m_bActive) goto Fail;
              psMsg->m_cTarget.AddPlayerId(pcSender->m_dwNetId);
              pcName = pcSender->m_szName;
              pcEnd = pcName + strlen(pcName) + 1u;
            }
            pc = pcNext + 1;
          } else {
            // the name goes up to the colon, without the spaces in front of it
            pcName = pcNext;
            const char* pcColon = pcNext;
            while (*pcColon != ':' && *pcColon) pcColon++;
            if (!*pcColon) goto Fail;
            pc = pcColon + 1;
            if (!*pc) goto Fail;
            pcEnd = pcColon--;
            while (*pcColon == ' ') pcEnd = pcColon--;
            if (iTo == CHAT_TO_PLAYER) {
              if (!g_pcWorld) return false;
              CStr cName;
              cName.Set(pcName, pcEnd - pcName);
              g_cLog.Printf("Seek Name [%s]", cName.Str());
              CPlayer* pcPlayer = g_pcWorld->FindSelfByName(cName, true);
              if (!pcPlayer) {
                psMsg->m_bError = true;
                psMsg->m_cError = "Player Not Found";
                goto Fail;
              }
              psMsg->m_cTarget.AddPlayerId(pcPlayer->GetNetId());
            }
          }
        } else {
          // each letter adds the players of one disposition
          while (IsAlnum(*pc)) {
            unsigned int uDisp = g_cDispMgr.Find(*pc);
            if (uDisp) {
              psMsg->m_cTarget.AddDisp((EDisposition)uDisp);
              pc++;
            } else
              pc++;
          }
          if (*pc == ':') pc++;
          if (!*pc || !pc[1] || !psMsg->m_cTarget.m_cDisps.m_uCount)
            return false;
        }
        if (pcName && pcEnd) SetPart(psMsg->m_cToName, pcName, pcEnd - pcName);
      }
    } else if (!psMsg->m_cTarget.HasConditions(1))
      psMsg->m_cTarget.SetAll(true);
  } else {
    pc++;
    psMsg->m_cTarget.SetCommand(true);
    while (*pc == ' ' && *pc) pc++;
    if (!*pc) return false;
    // the text starts behind the word of the command
    while (IsAlnum(*pc) && *pc) pc++;
    while (*pc == ' ' && *pc) pc++;
  }
  while (*pc == ' ' && *pc) pc++;
  psMsg->m_iTextStart = pc - pcText;
  psMsg->m_iTextSize = strlen(pc) + 1u;
  return true;
Fail:
  return false;
}
