// The names of the sound files the game knows by number (placeholder class name).
#ifndef SOUNDNAMES_HPP
#define SOUNDNAMES_HPP

#include "../UtilCode/Str.hpp"

#define SOUND_NAMES     56
#define SOUND_UNKNOWN   58              // Find's answer for any other name

class CSoundNames
{
public:
    int  Find(CStr* pcName);                        // 0x4c4920 its index, or SOUND_UNKNOWN
    // log text: "::GetNameByIndex"
    void GetNameByIndex(int iIndex, CStr* pcStr);   // 0x4c4960
};

#endif
