// The gamma ramp of the screen (0x52fa30-0x52fd5a; the original file name is
// unknown). Placeholder names.
#ifndef DXGAMMA_HPP
#define DXGAMMA_HPP

#include <ddraw.h>

class CDxGamma                                      // 0x640 bytes
{
public:
    CDxGamma();                             // 0x52fa30
    ~CDxGamma();                            // 0x52fa90

    // sets the ramp from the start and end of each color, 0 to 1
    void SetRamp(float fRedStart, float fRedEnd, float fGreenStart, float fGreenEnd,
                 float fBlueStart, float fBlueEnd);     // 0x52fab0
    // 0 to 1; 0.5 is the normal brightness
    void SetBrightness(float fBrightness);  // 0x52fc80

private:
    struct SRange
    {
        float m_fMin;
        float m_fMax;
    };
    struct SRampRange
    {
        int m_iMin;
        int m_iMax;
    };

    DWORD  m_dwUnk00;                       // +0x00
    DWORD  m_dwUnk04;                       // +0x04
    IDirectDrawGammaControl* m_piControl;   // +0x08
    SRange m_sRed;                          // +0x0c
    SRange m_sGreen;                        // +0x14
    SRange m_sBlue;                         // +0x1c
    SRampRange m_sRampRed;                  // +0x24
    SRampRange m_sRampGreen;                // +0x2c
    SRampRange m_sRampBlue;                 // +0x34
    DDGAMMARAMP m_sRamp;                    // +0x3c
    bool   m_bActive;                       // +0x63c
};

#endif
