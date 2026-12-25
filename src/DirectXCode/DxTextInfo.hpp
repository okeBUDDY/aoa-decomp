// What CDxTextMgr::GetTextInfo fills in (placeholder names).
#ifndef DXTEXTINFO_HPP
#define DXTEXTINFO_HPP

#include "DxFVF.hpp"

struct SDxTextInfo
{
    union
    {
        DWORD m_adwInfo[2];              // +0x00 the item's m_adwInfo
        SIZE  m_size;
    };
    SFVFUV m_sMinUV;                     // +0x08 the item's corners in the texture
    SFVFUV m_sMaxUV;                     // +0x10
    DWORD m_dwFrame;                     // +0x18 handle of the item's current frame
};

#endif
