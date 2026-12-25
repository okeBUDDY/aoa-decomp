// The flags of the offline arena.
#ifndef FLAGPLACE_HPP
#define FLAGPLACE_HPP

// The flags, one for each fight, and where they are, ending with "~" (placeholder names).
struct SFlagPlace
{
    struct SPos { float x, y, z; };     // no constructor, so that the list can be initialized

    char m_szName[0x20];
    SPos m_vPos;
};
extern SFlagPlace g_asFlags[];     // 0x5cd620 (AoAComm.cpp)

#endif
