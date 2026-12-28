// The gamma ramp of the screen (0x52FA30-0x52FD5A; the original file name is
// unknown).
#ifndef DXGAMMA_HPP
#define DXGAMMA_HPP

#include <ddraw.h>

class CDxGamma  // 0x640 bytes
{
 public:
  CDxGamma();   // 0x52FA30
  ~CDxGamma();  // 0x52FA90

  // sets the ramp from the start and end of each color, 0 to 1
  void SetRamp(float fRedStart, float fRedEnd, float fGreenStart,
               float fGreenEnd, float fBlueStart, float fBlueEnd);  // 0x52FAB0
  // 0 to 1; 0.5 is the normal brightness
  void SetBrightness(float fBrightness);  // 0x52FC80

 private:
  struct SRange {
    float m_fMin;
    float m_fMax;
  };
  struct SRampRange {
    int m_iMin;
    int m_iMax;
  };

  // these two are always NULL; build 2.0.0 kept them (0x4CD8F0)
  IDirectDraw7* m_piDirectDraw;          // +0x00
  IDirectDrawSurface7* m_piSurface;      // +0x04
  IDirectDrawGammaControl* m_piControl;  // +0x08
  SRange m_sRed;                         // +0x0C
  SRange m_sGreen;                       // +0x14
  SRange m_sBlue;                        // +0x1C
  SRampRange m_sRampRed;                 // +0x24
  SRampRange m_sRampGreen;               // +0x2C
  SRampRange m_sRampBlue;                // +0x34
  DDGAMMARAMP m_sRamp;                   // +0x3C
  bool m_bActive;                        // +0x63C
};

#endif
