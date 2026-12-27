// The lights of the 3D scene and their list (0x5352B0-0x535AD3; the original's
// file name is unknown). Placeholder names.
#ifndef DXLIGHT_HPP
#define DXLIGHT_HPP

#include <d3d.h>
#include <string.h>
#include "Dx7Api.hpp"
#include "GfxLight.hpp"
#include "LinkList.hpp"

// A Direct3D light with setters.
struct SLight7 : public D3DLIGHT7 {
  void SetRange(float f) { dvRange = f; }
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
