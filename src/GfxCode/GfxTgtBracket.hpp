// The bracket drawn around a target ship (original:
// D:\dv\aoa\src\GfxCode\GfxTgtBracket.cpp, 0x50B7B0-0x50D82F, vtable 0x59EDE0,
// 0x948 bytes). Three kinds in AoAClientCode override some of its parts.
// The file's name is the original's.
#ifndef GFXTGTBRACKET_HPP
#define GFXTGTBRACKET_HPP

#include "GdiFont.hpp"
#include "GfxColor.hpp"
#include "Rect.hpp"
#include "Str.hpp"

#include "AoA_Gfx.hpp"

#define DARK_COLOR_PART 0.3265f  // of the main color

class CGfxObj;

// VTABLE: AOA_2_8_0 0x59EDE0
class CGfxTgtBracket {
 public:
  CGfxTgtBracket();           // 0x50B7B0
  virtual ~CGfxTgtBracket();  // 0x50B980, slot 0 0x50B960
  // draws the ring's left half in the middle of prcArea, as a sample
  virtual void DrawSample(CDxSurface* pcSurface, SRect* prcArea);  // 0x50D6C0
  virtual void Update();  // 0x50B9F0 lays the parts out around the target
  virtual void DrawSides(CDxSurface* pcSurface);   // 0x50BD10
  virtual void DrawTop(CDxSurface* pcSurface);     // 0x50C050
  virtual void DrawUnused(CDxSurface* pcSurface);  // 0x4010F0
  virtual void DrawTexts(
      CDxSurface* pcSurface);  // 0x50C160 name, distance and time to target
  virtual void DrawLead(CDxSurface* pcSurface);  // 0x50C570 the point to aim at
  virtual void DrawArrows(CDxSurface* pcSurface);    // 0x50C9F0
  virtual void DrawCorners(CDxSurface* pcSurface);   // 0x50CEE0
  virtual void DrawBottom(CDxSurface* pcSurface);    // 0x50CFD0
  virtual void DrawAttacker(CDxSurface* pcSurface);  // 0x50D0E0
  virtual void DrawTopMark(CDxSurface* pcSurface);   // 0x50BFC0
  virtual void DrawLock(CDxSurface* pcSurface);      // 0x50CC50

  void SetGfx(CAOAGfx* pcGfx);  // 0x50D180
  int GetMinSize() const { return m_iMinSize; }
  void SetSelf(CGfxObj* pcSelf);                // 0x50D540
  void SetTarget(CGfxObj* pcTarget);            // 0x50D560
  void SetName(const char* pcName);             // 0x50D580
  void SetTeamColor(const SGfxColor* psColor);  // 0x50D5F0

  void SetMainColor(const SGfxColor& rsColor) {
    if (!m_sMain.m_sColor.SameRGB(rsColor)) {
      m_sMain = SGfxPackedColor(rsColor);
      m_sDark = m_sMain;
      m_sDark.m_sColor.Scale(DARK_COLOR_PART);
      if (m_pcGfx && m_pcGfx->IsActive()) {
        m_pcGfx->m_cPrimary.PackColor(&m_sMain);
        m_pcGfx->m_cPrimary.PackColor(&m_sDark);
      }
    }
  }

  CAOAGfx* m_pcGfx;                // +0x04
  CGfxObj* m_pcTarget;             // +0x08
  CGfxObj* m_pcSelf;               // +0x0C
  CStr m_cName;                    // +0x10
  SGfxPackedColor m_sMain;         // +0x1C
  SGfxPackedColor m_sDark;         // +0x24 m_sMain, darker
  SGfxPackedColor m_sTeam;         // +0x2C
  SGfxPackedColor m_sAttackSelf;   // +0x34 red
  SGfxPackedColor m_sAttackOther;  // +0x3C purple
  float m_fMuzzleSpeed;            // +0x44 of the own guns, only stored
  bool m_bNoUpdate;                // +0x48
  bool m_bUnusedA;                 // +0x49
  bool m_bUnusedB;                 // +0x4A
  bool m_bUnusedC;                 // +0x4B
  bool m_bUnusedD;                 // +0x4C
  int m_iUnusedFarDist;            // +0x50
  int m_iFarDist;                  // +0x54
  SRect m_rcBox;                   // +0x58 the square around the target
  SRect m_rcSides;                 // +0x68 what DrawSides draws at
  SRect m_rcTop;                   // +0x78
  SRect m_rcBottom;                // +0x88
  int m_iSideGap;                  // +0x98
  int m_iStep;                     // +0x9C grows with the box
  int m_iTopWidth;                 // +0xA0
  int m_iSideHeight;               // +0xA4
  int m_iMaxSize;                  // +0xA8
  int m_iMinSize;                  // +0xAC
  bool m_bNear;                    // +0xB0 cleared beyond m_iFarDist
  POINT m_ptCenter;                // +0xB4
  POINT m_ptLead;                  // +0xBC
  float m_fUnusedFactor;           // +0xC4
  int m_iLeadState;                // +0xC8 the lead mark is bright when below 0
  bool m_bAttacker;                // +0xCC somebody shot the target
  bool m_bAttackerSelf;            // +0xCD it was the player
  bool m_bSelected;                // +0xCE
  CGdiFont m_acFont[2];            // +0xD0 the name's font, the other texts'
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CGfxTgtBracketSizeCheck[sizeof(CGfxTgtBracket) == 0x948u ? 1 : -1];
#endif

#endif
