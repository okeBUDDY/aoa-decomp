// A line typed into a chat window, with whom it goes to. Placeholder names; the
// chat windows (0x423cc0, 0x4618f0) fill one and hand it to CGfxChatWin.
#ifndef CHATMSG_H
#define CHATMSG_H

#include "TargetFilter.hpp"

struct SChatMsg                         // 0x88 bytes
{
    SChatMsg()
    {
        m_iTextStart = 0;
        m_iTextSize = 0;
        m_iTargets = 0;
        m_bError = false;
    }

    CTargetFilter m_cTarget;            // +0x00
    int  m_iTextStart;                  // +0x60 where the text starts in the line
    int  m_iTextSize;                   // +0x64 size of the text
    CStr m_cToName;                     // +0x68 name of the player it goes to
    int  m_iTargets;                    // +0x74 how many players it goes to
    CStr m_cError;                      // +0x78 what is wrong with it
    bool m_bError;                      // +0x84 m_cError is set
};

// splits a typed line; false if it can't be sent (placeholder name)
bool ParseChatLine(const char* pcText, SChatMsg* psMsg);    // 0x49ffc0

#endif
