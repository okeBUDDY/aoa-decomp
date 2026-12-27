#ifndef JOYSTICK_HPP
#define JOYSTICK_HPP
#define DIRECTINPUT_VERSION 0x0700
#include <dinput.h>
#include "KeyMgr.hpp"
#include "LinkList.hpp"

// One attached joystick (0x278 bytes).
struct SJoyDevice
{
    SJoyDevice()
    {
        memset(&m_sInstance, 0, sizeof(m_sInstance));
        piDxInputDevice = NULL;
        m_bPolled = true;
    }
    ~SJoyDevice()
    {
        if (piDxInputDevice)
            piDxInputDevice->Release();
    }

    IDirectInputDevice7* piDxInputDevice;    // +0x000
    DIDEVICEINSTANCE     m_sInstance;   // +0x004
    DIDEVCAPS            m_sCaps;       // +0x248
    bool                 m_bPolled;     // +0x274 has to be polled before it is read
};

typedef CLinkIDNode<SJoyDevice, unsigned int> CJoyDeviceNode;

// CInputDx::m_dwOptions
#define JOY_READY           0x01        // a joystick was found and set up
#define JOY_INVERT_X        2           // bit numbers from here on
#define JOY_INVERT_Y        3
#define JOY_INVERT_THROTTLE 4
#define JOY_INVERT_Z        5

// The joystick device (0x607c50). SJoyState is in KeyMgr.hpp. The class name
// is the one in SetRange; other messages say DxJoystickInput.
class CInputDx
{
public:
    CInputDx();                      // 0x565690
    ~CInputDx();                     // 0x565740
    void Enable();                    // 0x565830 start reading in Poll
    void SetWindow(HWND hWnd, HINSTANCE hInstance);     // 0x565840 empty (placeholder name)
    // find the joysticks and use the one picked; true when there is one
    bool Init(int iRange, int iDeadZone);               // 0x565850
    void Free();                      // 0x565ac0 (placeholder name)
    // the largest value of each axis; 0 leaves the value that is kept here
    bool SetRange(int iX, int iY, int iZ, int iThrottle);   // 0x565b90
    bool SetDeadZone(int iPercent);   // 0x565df0
    bool Poll();                      // 0x565f20 read the device into m_sState

    IDirectInputDevice7* GetDevice() const
    {
        if (m_pcDevice)
            return m_pcDevice->m_pcItem->piDxInputDevice;
        return NULL;
    }
    bool HasOption(int iBit) const { return (m_dwOptions >> iBit) & 1; }
    void Acquire();
    long GetThrottle() { return m_lThrottle; }
    void Unacquire()
    {
        IDirectInputDevice7* piDevice = GetDevice();
        if (piDevice)
            piDevice->Unacquire();
    }
    void SelectDevice();

    CLinkIDList<SJoyDevice> m_cDevices; // +0x00
    CJoyDeviceNode* m_pcDevice;         // +0x10 the one in use
    unsigned int m_uDevice;             // +0x14 its position in the list
    DWORD     m_bHasZ : 1;              // +0x18
    DWORD     m_bHasThrottle : 1;
    DWORD     m_bHasXY : 1;
    DWORD     m_bEnabled : 1;
    DWORD     m_dwOptions;              // +0x1c JOY_...
    int       m_iRangeX;                // +0x20
    int       m_iRangeY;                // +0x24
    int       m_iRangeZ;                // +0x28
    int       m_iRangeThrottle;         // +0x2c
    int       m_iDeadZone;              // +0x30 percent
    SJoyState m_sState;                 // +0x34
    DIDEVCAPS m_sCaps;                  // +0x50
    DIJOYSTATE m_sRaw;                  // +0x7c
    long      m_lX;                     // +0xcc
    long      m_lY;                     // +0xd0
    long      m_lThrottle;              // +0xd4
    long      m_lZ;                     // +0xd8
    DWORD     m_dwButtons;              // +0xdc
    DWORD     m_dwUnkE0;
};
#endif
