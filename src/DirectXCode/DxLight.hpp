// The lights of the 3D scene and their list (0x5352B0-0x535AD3; the original's
// file name is unknown).
#ifndef DXLIGHT_HPP
#define DXLIGHT_HPP

#include <d3d.h>
#include <string.h>
#include "Dx7Api.hpp"
#include "GfxLight.hpp"
#include "LinkList.hpp"

// A Direct3D light with setters.
struct SLight7 : public D3DLIGHT7 {
  void SetRange(float fRange) { dvRange = fRange; }
};

// A light and its place in the device.
// VTABLE: AOA_2_8_0 0x59F3E8
class CDxLight : public CGfxLight  // 0x2B4 bytes
{
 public:
  CDxLight();           // 0x5352B0
  virtual ~CDxLight();  // 0x535380
  void Apply();         // 0x535400 hands it to the device
  // tells the device whether it is on
  void Enable() {
    if (g_pcGfx && g_pcGfx->GetDev())
      g_pcGfx->GetDev()->LightEnable(m_dwIndex, m_bOn);
  }
#if AOA_VERSION >= AOA_2_9_2
  void TurnOff();        // 2.9.2: 0x569CA0
  void Update();         // 2.9.2: 0x569CB0 hands all of it to the device
  void SetOn(bool bOn);  // 2.9.2: 0x569CF0
#else
  void Update() {
    Apply();
    Enable();
  }
#endif

  unsigned long GetIndex() const { return m_dwIndex; }

  unsigned long m_dwIndex;  // +0x244
  bool m_bOn;               // +0x248
  SLight7 m_sLight;         // +0x24C

  static unsigned long s_dwNextIndex;  // 0x5DE06C
};

class CDxLightMgr {
 public:
  CDxLightMgr();                          // 0x448B90 (folded)
  ~CDxLightMgr();                         // 0x535640
  void ApplyAll();                        // 0x5356F0
  CDxLight* Add(const char* pcName);      // 0x535740
  CDxLight* Find(unsigned long dwIndex);  // 0x5357A0

  CLinkIDList<CDxLight, unsigned int> m_cLights;  // +0x00
};

#endif
