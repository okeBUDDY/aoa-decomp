// The other shapes a target bracket can have (0x45FF60-0x4615DF, after
// KeyMgr's code). Placeholder names; the original file isn't known.
#ifndef TGTBRACKETKINDS_HPP
#define TGTBRACKETKINDS_HPP

#include "GfxTgtBracket.hpp"

// the ring, as CGfxTgtBracket draws it
// VTABLE: AOA_2_8_0 0x594450
class CTgtBracketRing : public CGfxTgtBracket {};

// "[ ]" with pointed ends
// VTABLE: AOA_2_8_0 0x594418
class CTgtBracketSquare : public CGfxTgtBracket {
 public:
  virtual void DrawSample(CDxSurface* pcSurface, SRect* prcArea);  // 0x4606B0
  virtual void DrawSides(CDxSurface* pcSurface);                   // 0x45FF60
  virtual void DrawLead(CDxSurface* pcSurface);                    // 0x460160
  virtual void DrawBottom(CDxSurface* pcSurface);                  // 0x460550
};

// arrow heads that point at the target
// VTABLE: AOA_2_8_0 0x5943E0
class CTgtBracketArrow : public CGfxTgtBracket {
 public:
  virtual void DrawSample(CDxSurface* pcSurface, SRect* prcArea);  // 0x4613C0
  virtual void DrawSides(CDxSurface* pcSurface);                   // 0x4607B0
  virtual void DrawLead(CDxSurface* pcSurface);                    // 0x460CB0
  virtual void DrawBottom(CDxSurface* pcSurface);                  // 0x461220
};

#endif
