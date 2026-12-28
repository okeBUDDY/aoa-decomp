// The joystick device's obj (the switch at 0x5650D0 to 0x566490). It starts
// with the global.

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include "Joystick.hpp"

// DirectInput gives a dead zone in hundredths of a percent; the twist has one
// twice as wide.
#define DEAD_ZONE_UNITS 100
#define TWIST_DEAD_ZONE_UNITS 200
#define HAT_ANGLE_BITS 0xFFFFu
#define HAT_CENTERED 0xFFFFu
#define HAT_NOT_READ 0xFFFFFFFFu
#define HAT_STEP 4500u       // hundredths of a degree between two directions
#define BUTTON_DOWN_SHIFT 7  // the bit of a button's byte that says so
#define AXES_WITH_THROTTLE 4u
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "dinput.lib")

extern HWND g_hMain;
extern HINSTANCE g_hInstance;

// The name of a DirectInput result.
const char* GetDIErrorName(HRESULT hr);  // 0x5650D0

// SYNTHETIC: AOA_2_8_0 0x5653C0
// $E
// SYNTHETIC: AOA_2_8_0 0x5653E0
// $E
// SYNTHETIC: AOA_2_9_2 0x570CA0
// $E
// SYNTHETIC: AOA_2_9_2 0x570CC0
// $E
// GLOBAL: AOA_2_8_0 0x607C50
CInputDx g_cJoystick;

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x570CD0
// ??0SJoyDevice@@QAE@XZ
SJoyDevice::SJoyDevice() {
  memset(&m_sInstance, 0, sizeof(m_sInstance));
  piDxInputDevice = NULL;
  m_bPolled = true;
}

// FUNCTION: AOA_2_9_2 0x570CF0
// ??1SJoyDevice@@QAE@XZ
SJoyDevice::~SJoyDevice() {
  if (piDxInputDevice) piDxInputDevice->Release();
}
#endif

// What Init hands EnumJoysticks.
struct SJoyEnum {
  IDirectInput7* m_piInput;              // +0x0
  CLinkIDList<SJoyDevice>* m_pcDevices;  // +0x4
  int m_iCount;                          // +0x8
};

// Open one enumerated device and add it to the list.
// FUNCTION: AOA_2_8_0 0x5653F0
// ?EnumJoysticks@@YGHPBUDIDEVICEINSTANCEA@@PAX@Z
BOOL CALLBACK EnumJoysticks(const DIDEVICEINSTANCE* psInstance,
                            void* pvContext) {
  CStr cName(psInstance->tszProductName);
#if AOA_VERSION >= AOA_2_9_2
  bool bCommander = cName.Contains("Strategic Commander");
#else
  bool bCommander = cName.Find("Strategic Commander") >= 0;
#endif
  if (!((BYTE)psInstance->dwDevType & DIDEVTYPE_JOYSTICK) && !bCommander)
    return DIENUM_CONTINUE;

  SJoyEnum* psEnum = (SJoyEnum*)pvContext;
  IDirectInputDevice7* piDevice = NULL;
  HRESULT hr = psEnum->m_piInput->CreateDeviceEx(psInstance->guidInstance,
                                                 IID_IDirectInputDevice7,
                                                 (void**)&piDevice, NULL);
  if (FAILED(hr)) {
    g_cLog.Printf(
        "(Error:DxJoystickInput) CreateDevice( JOYSTICK ) failed (%s)",
        GetDIErrorName(hr));
    return DIENUM_CONTINUE;
  }
  hr = piDevice->SetDataFormat(&c_dfDIJoystick);
  if (FAILED(hr)) {
    g_cLog.Printf(
        "(Error:DxJoystickInput) SetDataFormat( JOYSTICK ) failed (%s)",
        GetDIErrorName(hr));
    piDevice->Release();
    return DIENUM_CONTINUE;
  }
  hr = piDevice->SetCooperativeLevel(g_hMain,
                                     DISCL_NONEXCLUSIVE | DISCL_FOREGROUND);
  if (FAILED(hr)) {
    g_cLog.Printf(
        "(Error:DxJoystickInput) SetCooperativeLevel( JOYSTICK ) failed (%s)",
        GetDIErrorName(hr));
    piDevice->Release();
    return DIENUM_CONTINUE;
  }

  DIDEVCAPS sCaps;
  memset(&sCaps, 0, sizeof(sCaps));
  sCaps.dwSize = sizeof(sCaps);
  piDevice->GetCapabilities(&sCaps);
  bool bPolled = (sCaps.dwFlags & DIDC_POLLEDDEVICE) != 0u;

  SJoyDevice* psDevice = psEnum->m_pcDevices->AddItem();
  psDevice->m_sCaps = sCaps;
  g_cLog.Printf(
      "(Input Device) Caps: Flags(0x%.8x) Axis(%d) Buttons(%d) POVs(%d)",
      sCaps.dwFlags, sCaps.dwAxes, sCaps.dwButtons, sCaps.dwPOVs);
  psDevice->m_sInstance = *psInstance;
  psDevice->piDxInputDevice = piDevice;
  psDevice->m_bPolled = bPolled;
  psEnum->m_iCount++;
  return DIENUM_CONTINUE;
}

// FUNCTION: AOA_2_8_0 0x565690
// ??0CInputDx@@QAE@XZ
CInputDx::CInputDx() {
  m_iRangeX = 1;
  m_iRangeY = 1;
  m_iRangeZ = 1;
  m_iRangeThrottle = 1;
  m_iDeadZone = 1;
  m_bHasZ = false;
  m_bHasThrottle = false;
  m_bHasXY = false;
  m_bEnabled = false;
  m_dwOptions = 0u;
  m_pcDevice = NULL;
  m_lX = 0;
  m_lY = 0;
  m_lThrottle = 0;
  m_lZ = 0;
  m_dwButtons = 0u;
  m_uDevice = 0u;
  m_dwUnused = 0u;
  memset(&m_sCaps, 0, sizeof(m_sCaps));
  memset(&m_sRaw, 0, sizeof(m_sRaw));
  m_sRaw.rgdwPOV[0] = HAT_NOT_READ;
  m_sRaw.rgdwPOV[1] = HAT_NOT_READ;
  m_sRaw.rgdwPOV[2] = HAT_NOT_READ;
  m_sRaw.rgdwPOV[3] = HAT_NOT_READ;
}

// FUNCTION: AOA_2_8_0 0x565740
// ??1CInputDx@@QAE@XZ
CInputDx::~CInputDx() {
  m_pcDevice = NULL;
#if AOA_VERSION >= AOA_2_9_2
  Free();
#else
  m_cDevices.RemoveAll();
  m_dwOptions = 0u;
#endif
}

// FUNCTION: AOA_2_8_0 0x565830
// ?Enable@CInputDx@@QAEXXZ
void CInputDx::Enable() { m_bEnabled = true; }

void CInputDx::SetWindow(HWND hWnd, HINSTANCE hInstance) {}

#if AOA_VERSION < AOA_2_9_2
// Takes hold of the current device, which DirectInput wants before it is read.
inline void CInputDx::Acquire() {
  if (m_pcDevice && m_pcDevice->m_pcItem->piDxInputDevice) {
    HRESULT hr = m_pcDevice->m_pcItem->piDxInputDevice->Acquire();
    if (FAILED(hr)) {
      SJoyDevice* psDevice = m_pcDevice->m_pcItem;
      g_cLog.Printf(
          "(Error:DxJoystickInput) Failed to acquire joystick device (%s) "
          "HRESULT(%s)",
          psDevice->m_sInstance.tszProductName, GetDIErrorName(hr));
    }
  }
}

// Use the device at m_uDevice.
inline void CInputDx::SelectDevice() {
  CJoyDeviceNode* pcOld = m_pcDevice;
  m_pcDevice = m_cDevices.GetNode(m_uDevice);
  if (m_pcDevice) {
    IDirectInputDevice7* piDevice = m_pcDevice->m_pcItem->piDxInputDevice;
    if (pcOld && pcOld->m_pcItem->piDxInputDevice != piDevice)
      pcOld->m_pcItem->piDxInputDevice->Unacquire();
    Acquire();
    m_sCaps.dwSize = sizeof(m_sCaps);
    piDevice->GetCapabilities(&m_sCaps);
  }
}
#endif

// FUNCTION: AOA_2_8_0 0x565850
// ?Init@CInputDx@@QAE_NHH@Z
bool CInputDx::Init(int iRange, int iDeadZone) {
  m_pcDevice = NULL;
  m_cDevices.RemoveAll();

  IDirectInput7* piInput = NULL;
  HRESULT hr = DirectInputCreateEx(g_hInstance, DIRECTINPUT_VERSION,
                                   IID_IDirectInput7, (void**)&piInput, NULL);
  if (FAILED(hr)) {
    g_cLog.Printf("(Error:DxJoystickInput) DirectInputCreate7 failed (%s)",
                  GetDIErrorName(hr));
    return false;
  }
  SJoyEnum sEnum;
  sEnum.m_piInput = piInput;
  sEnum.m_pcDevices = &m_cDevices;
  sEnum.m_iCount = 0;
  hr = piInput->EnumDevices(DIDEVTYPE_JOYSTICK, EnumJoysticks, &sEnum,
                            DIEDFL_ATTACHEDONLY);
  if (FAILED(hr)) {
    g_cLog.Printf("(Error:DxJoystickInput) EnumDevices failed (%s)",
                  GetDIErrorName(hr));
    return false;
  }
  if (piInput) piInput->Release();

#if AOA_VERSION >= AOA_2_9_2
  if (SelectDevice(m_uDevice) == true && GetDevice()) {
#else
  SelectDevice();
  if (GetDevice()) {
#endif
    SetRange(iRange, iRange, m_iRangeZ, m_iRangeThrottle);
    SetDeadZone(iDeadZone);
    m_dwOptions |= JOY_READY;
    Poll();
    return true;
  }
  return false;
}

// FUNCTION: AOA_2_8_0 0x565AC0
// ?Free@CInputDx@@QAEXXZ
void CInputDx::Free() {
  Unacquire();
  m_pcDevice = NULL;
  m_cDevices.RemoveAll();
  m_dwOptions = 0u;
}

#if AOA_VERSION >= AOA_2_9_2
// Use the device at uDevice.
// FUNCTION: AOA_2_9_2 0x5711E0
// ?SelectDevice@CInputDx@@QAE_NI@Z
bool CInputDx::SelectDevice(unsigned int uDevice) {
  CJoyDeviceNode* pcOld = m_pcDevice;
  m_pcDevice = m_cDevices.GetNode(uDevice);
  if (m_pcDevice) {
    m_uDevice = uDevice;
    IDirectInputDevice7* piDevice = m_pcDevice->m_pcItem->piDxInputDevice;
    if (pcOld && pcOld->m_pcItem->piDxInputDevice != piDevice)
      pcOld->m_pcItem->piDxInputDevice->Unacquire();
    Acquire();
    m_sCaps.dwSize = sizeof(m_sCaps);
    piDevice->GetCapabilities(&m_sCaps);
  }
  return true;
}

// Takes hold of the current device, which DirectInput wants before it is read.
// FUNCTION: AOA_2_9_2 0x571260
// ?Acquire@CInputDx@@QAE_NXZ
bool CInputDx::Acquire() {
  if (m_pcDevice && m_pcDevice->m_pcItem->piDxInputDevice) {
    HRESULT hr = m_pcDevice->m_pcItem->piDxInputDevice->Acquire();
    if (FAILED(hr)) {
      SJoyDevice* psDevice = m_pcDevice->m_pcItem;
      g_cLog.Printf(
          "(Error:DxJoystickInput) Failed to acquire joystick device (%s) "
          "HRESULT(%s)",
          psDevice->m_sInstance.tszProductName, GetDIErrorName(hr));
      return false;
    }
  }
  return true;
}
#endif

// FUNCTION: AOA_2_8_0 0x565B90
// ?SetRange@CInputDx@@QAE_NHHHH@Z
bool CInputDx::SetRange(int iX, int iY, int iZ, int iThrottle) {
  IDirectInputDevice7* piDevice = GetDevice();
  if (!piDevice) return false;
  HRESULT hr = piDevice->Unacquire();
  if (FAILED(hr))
    g_cLog.Printf("ERROR(CInputDx::SetRange) Unaquire() failed(%s)",
                  GetDIErrorName(hr));

  // a stick without X and Y is of no use, the other axes may be missing
  DIPROPRANGE sRange;
  sRange.diph.dwSize = sizeof(sRange);
  sRange.diph.dwHeaderSize = sizeof(sRange.diph);
  sRange.diph.dwObj = DIJOFS_X;
  sRange.diph.dwHow = DIPH_BYOFFSET;
  sRange.lMin = -iX;
  sRange.lMax = iX;
  m_bHasXY = true;
  hr = piDevice->SetProperty(DIPROP_RANGE, &sRange.diph);
  if (FAILED(hr)) {
    g_cLog.Printf(
        "(Error:DxJoystickInput) IDirectInput::SetProperty( X-AXIS ) (%s)",
        GetDIErrorName(hr));
    m_bHasXY = false;
    return false;
  }
  sRange.diph.dwObj = DIJOFS_Y;
  sRange.lMin = -iY;
  sRange.lMax = iY;
  hr = piDevice->SetProperty(DIPROP_RANGE, &sRange.diph);
  if (FAILED(hr)) {
    g_cLog.Printf(
        "(Error:DxJoystickInput) IDirectInput::SetProperty( Y-AXIS ) (%s)",
        GetDIErrorName(hr));
    m_bHasXY = false;
    return false;
  }
  // turning the stick, for the roll
  m_bHasZ = true;
  sRange.diph.dwObj = DIJOFS_RZ;
  sRange.lMin = -iZ;
  sRange.lMax = iZ;
  hr = piDevice->SetProperty(DIPROP_RANGE, &sRange.diph);
  if (FAILED(hr)) {
    if (hr != DIERR_OBJECTNOTFOUND)
      g_cLog.Printf(
          "(Error:DxJoystickInput) IDirectInput::SetProperty( Roll-AXIS ) (%s)",
          GetDIErrorName(hr));
    m_bHasZ = false;
  }
  // the throttle, from 0 up
  m_bHasThrottle = true;
  sRange.diph.dwObj = DIJOFS_SLIDER(0u);
  sRange.lMin = 0;
  sRange.lMax = iThrottle;
  hr = piDevice->SetProperty(DIPROP_RANGE, &sRange.diph);
  if (FAILED(hr)) {
    m_bHasThrottle = false;
    if (m_pcDevice) {
      // some drivers have a fixed range
      if (m_pcDevice->m_pcItem->m_sCaps.dwAxes >= AXES_WITH_THROTTLE) {
        hr = piDevice->GetProperty(DIPROP_RANGE, &sRange.diph);
        if (FAILED(hr))
          g_cLog.Printf(
              "(Error:DxJoystickInput) failed "
              "IDirectInput::GetProperty(Slider) (%s)",
              GetDIErrorName(hr));
        else if (sRange.lMax > 1) {
          iThrottle = sRange.lMax;
          m_bHasThrottle = true;
        }
      }
    } else if (hr != DIERR_OBJECTNOTFOUND)
      g_cLog.Printf(
          "(Error:DxJoystickInput) IDirectInput::SetProperty( Slider-AXIS ) "
          "(%s)",
          GetDIErrorName(hr));
  }

  if (iX) m_iRangeX = iX;
  if (iY) m_iRangeY = iY;
  if (iZ) m_iRangeZ = iZ;
  if (iThrottle) m_iRangeThrottle = iThrottle;
  hr = piDevice->Acquire();
  if (FAILED(hr))
    g_cLog.Printf("ERROR(CInputDx::SetRange) Acquire failed(%s)",
                  GetDIErrorName(hr));
  return true;
}

// FUNCTION: AOA_2_8_0 0x565DF0
// ?SetDeadZone@CInputDx@@QAE_NH@Z
bool CInputDx::SetDeadZone(int iPercent) {
  IDirectInputDevice7* piDevice = GetDevice();
  if (!piDevice) return false;

  DIPROPDWORD sZone;
  sZone.diph.dwSize = sizeof(sZone);
  sZone.diph.dwHeaderSize = sizeof(sZone.diph);
  sZone.diph.dwObj = DIJOFS_X;
  sZone.diph.dwHow = DIPH_BYOFFSET;
  sZone.dwData = iPercent * DEAD_ZONE_UNITS;
  HRESULT hr = piDevice->SetProperty(DIPROP_DEADZONE, &sZone.diph);
  if (FAILED(hr)) {
    g_cLog.Printf(
        "(Error:DxJoystickInput) setting DeadZone(X-Axis) failed (%s)",
        GetDIErrorName(hr));
    return false;
  }
  sZone.diph.dwObj = DIJOFS_Y;
  hr = piDevice->SetProperty(DIPROP_DEADZONE, &sZone.diph);
  if (FAILED(hr)) {
    g_cLog.Printf(
        "(Error:DxJoystickInput) setting DeadZone(Y-Axis) failed (%s)",
        GetDIErrorName(hr));
    return false;
  }
  if (m_bHasZ) {
    sZone.diph.dwObj = DIJOFS_RZ;
    sZone.dwData = iPercent * TWIST_DEAD_ZONE_UNITS;
    hr = piDevice->SetProperty(DIPROP_DEADZONE, &sZone.diph);
    if (FAILED(hr) && hr != DIERR_OBJECTNOTFOUND)
      g_cLog.Printf(
          "(Error:DxJoystickInput) setting DeadZone(Roll-Axis) failed (%s)",
          GetDIErrorName(hr));
  }
  m_iDeadZone = iPercent;
  return true;
}

// FUNCTION: AOA_2_8_0 0x565F20
// ?Poll@CInputDx@@QAE_NXZ
bool CInputDx::Poll() {
  if (!m_pcDevice) return false;
  SJoyDevice* psDevice = m_pcDevice->m_pcItem;
  IDirectInputDevice7* piDevice = psDevice->piDxInputDevice;
  if (!piDevice) {
    g_cLog.Printf(
        "(Error) updating joystick... piDxInputDevice not available.");
    return false;
  }
  if (!m_bEnabled) {
    m_lX = 0;
    m_lY = 0;
    m_lThrottle = 0;
    m_lZ = 0;
    m_dwButtons = 0u;
    return true;
  }

  // ask the device, and get it back once if another program had it
  HRESULT hr;
  if (psDevice->m_bPolled) {
    hr = piDevice->Poll();
    if (FAILED(hr)) {
      if (hr == DIERR_INPUTLOST || hr == DIERR_NOTACQUIRED) {
        Acquire();
        hr = piDevice->Poll();
        if (FAILED(hr)) {
          g_cLog.Printf(
              "(Error:DxJoystickInput) Poll failed even after reacquiring "
              "input (%s)",
              GetDIErrorName(hr));
          return false;
        }
      } else {
        g_cLog.Printf("(Error:DxJoystickInput) Poll failed (%s)",
                      GetDIErrorName(hr));
        return false;
      }
    }
  }

  hr = piDevice->GetDeviceState(sizeof(m_sRaw), &m_sRaw);
  if (FAILED(hr)) {
    if (hr == DIERR_INPUTLOST)
#if AOA_VERSION >= AOA_2_9_2
      SelectDevice(m_uDevice);
#else
      SelectDevice();
#endif
    else {
      m_lX = 0;
      m_lY = 0;
      m_lThrottle = 0;
      m_lZ = 0;
      m_dwButtons = 0u;
      return false;
    }
  }

  // the axes, turned round where the player wants it
  if (m_bHasXY) {
    m_lX = HasOption(JOY_INVERT_X) ? -m_sRaw.lX : m_sRaw.lX;
    m_lY = HasOption(JOY_INVERT_Y) ? -m_sRaw.lY : m_sRaw.lY;
    m_sState.m_lX = m_lX;
    m_sState.m_lY = m_lY;
  }
  if (m_bHasThrottle) {
    m_lThrottle = HasOption(JOY_INVERT_THROTTLE) ? -m_sRaw.rglSlider[0]
                                                 : m_sRaw.rglSlider[0];
    m_sState.m_lThrottle = m_lThrottle;
  }
  if (m_bHasZ) {
    m_lZ = HasOption(JOY_INVERT_Z) ? -m_sRaw.lRz : m_sRaw.lRz;
    m_sState.m_lZ = m_lZ;
  }

  // a hat gives an angle, or a value for its middle; it becomes one bit for
  // each direction
  unsigned int i;
  for (i = 0u; i < m_sCaps.dwPOVs; i++) {
    DWORD dwPOV = m_sRaw.rgdwPOV[i];
    if ((dwPOV & HAT_ANGLE_BITS) == HAT_CENTERED)
      m_sState.m_abHats[i] = 0u;
    else
      m_sState.m_abHats[i] = 1u << (BYTE)(dwPOV / HAT_STEP);
  }
  m_dwButtons = 0u;
  for (i = 0u; i < JOYBTN_COUNT; i++)
    m_dwButtons |= (m_sRaw.rgbButtons[i] >> BUTTON_DOWN_SHIFT) << i;
  m_sState.m_dwButtons = m_dwButtons;
  return true;
}

// TEMPLATE: AOA_2_8_0 0x566260
// ??0?$CLinkIDNode@USJoyDevice@@I@@QAE@PAV?$CLinkIDList@USJoyDevice@@I@@@Z
// SYNTHETIC: AOA_2_8_0 0x566360
// ??_G?$CLinkIDNode@USJoyDevice@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F8C8
// class CLinkIDNode<SJoyDevice, unsigned int>
