// What CDxTextMgr::GetTextInfo fills in (placeholder names).
#ifndef DXTEXTINFO_HPP
#define DXTEXTINFO_HPP

struct SDxTextInfo
{
    union
    {
        DWORD m_adwInfo[2];              // +0x00 the item's m_adwInfo
        SIZE  m_size;
    };
    union
    {
        DWORD m_adwUnk08[4];             // +0x08 the item's m_adwUnk70
        float m_afUV[4];                 // top left and bottom right in the texture
    };
    DWORD m_dwFrame;                     // +0x18 handle of the item's current frame
};

#endif
