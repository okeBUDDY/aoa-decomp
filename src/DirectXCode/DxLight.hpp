// The lights of the 3D scene and their list (0x5352b0-0x535ad3; the original's
// file name is unknown). Placeholder names.
#ifndef DXLIGHT_HPP
#define DXLIGHT_HPP

#include <string.h>
#include <d3d.h>
#include "../UtilCode/LinkList.hpp"
#include "../GfxCode/GfxLight.hpp"
#include "Dx7Api.hpp"

// A Direct3D light with setters.
struct SLight7 : public D3DLIGHT7
{
    void SetRange(float f) { dvRange = f; }
    void SetFalloff(float f) { dvFalloff = f; }
    void SetAttenuation0(float f) { dvAttenuation0 = f; }
    void SetAttenuation1(float f) { dvAttenuation1 = f; }
    void SetAttenuation2(float f) { dvAttenuation2 = f; }
    void SetTheta(float f) { dvTheta = f; }
    void SetPhi(float f) { dvPhi = f; }
};

// A light and its place in the device (vtable 0x59f3e8).
class CDxLight : public CGfxLight                   // 0x2b4 bytes
{
public:
    CDxLight();                                     // 0x5352b0
    virtual ~CDxLight();                            // 0x535380
    void Apply();                                   // 0x535400 hands it to the device
    // tells the device whether it is on
    void Enable()
    {
        if (g_pDx7Api && g_pDx7Api->GetDev())
            g_pDx7Api->GetDev()->LightEnable(m_dwIndex, m_bOn);
    }

    unsigned long GetIndex() const { return m_dwIndex; }

    unsigned long m_dwIndex;            // +0x244
    bool          m_bOn;                // +0x248
    SLight7       m_sLight;             // +0x24c

    static unsigned long s_dwNextIndex;     // 0x5de06c
};

class CDxLightMgr
{
public:
    CDxLightMgr();                                  // 0x448b90 (folded)
    ~CDxLightMgr();                                 // 0x535640
    void ApplyAll();                                // 0x5356f0
    CDxLight* Add(const char* pcName);              // 0x535740
    CDxLight* Find(unsigned long dwIndex);          // 0x5357a0

    CLinkIDList<CDxLight, unsigned int> m_cLights;  // +0x00
};

#endif
