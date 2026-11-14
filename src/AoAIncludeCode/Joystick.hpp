#ifndef JOYSTICK_HPP
#define JOYSTICK_HPP
#include "KeyMgr.hpp"

// The joystick device (0x607c50). SJoyState is in KeyMgr.hpp.
class CJoystick
{
public:
    CJoystick();                      // 0x565690
    ~CJoystick();                     // 0x565740
    void Poll();                      // 0x565f20

    BYTE      m_abUnrecovered[0x1c];
    DWORD     m_dwCaps;               // +0x1c bit 0: a joystick is present
    int       m_iRangeX;              // +0x20
    int       m_iRangeY;              // +0x24
    int       m_iRangeZ;              // +0x28
    int       m_iRangeThrottle;       // +0x2c
    DWORD     m_dwUnk30;
    SJoyState m_sState;               // +0x34
};
#endif
