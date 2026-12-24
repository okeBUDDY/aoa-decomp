// A line typed into a chat window, with whom it goes to. Placeholder names; the
// chat windows (0x423cc0, 0x4618f0) fill one and hand it to CGfxChatWin.
#ifndef CHATMSG_H
#define CHATMSG_H

#include "../AoAIncludeCode/TargetFilter.hpp"

struct SChatMsg                         // 0x88 bytes
{
    SChatMsg()
    {
        m_iUnk60 = 0;
        m_iUnk64 = 0;
        m_iUnk74 = 0;
        m_bUnk84 = false;
    }

    CTargetFilter m_cTarget;            // +0x00
    int  m_iUnk60;                      // +0x60
    int  m_iUnk64;                      // +0x64
    CStr m_cUnk68;                      // +0x68
    int  m_iUnk74;                      // +0x74
    CStr m_cUnk78;                      // +0x78
    bool m_bUnk84;                      // +0x84
};

#endif
