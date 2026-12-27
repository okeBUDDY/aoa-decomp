// The dispositions a ship can have towards the player: their names, keys and
// colours (AoA_DispMgr.cpp).
#ifndef AOA_DISPMGR_HPP
#define AOA_DISPMGR_HPP

#include "BlipTypes.h"
#include "GfxColor.hpp"
#include "Str.hpp"
#include "VarArray.hpp"

class CDxSurface;
class CDataStream;

enum EDisposition {
  DISP_NONE,
  DISP_FRIENDLY,
  DISP_UNFRIENDLY,
  DISP_NEUTRAL,
  DISP_HOSTILE,
  DISP_ALLIED,
  DISP_USER1,
  DISP_USER2,
  DISP_USER3,
  DISP_USER4,
  DISP_USER5,
  DISP_COUNT
};

// The colours of a disposition (SDispInfo::m_asColors)
#define DISPCOLOR_PLAIN 0
#define DISPCOLOR_DARK 1  // the same darker
#define DISP_DARK_SCALE 0.6f

// One disposition (0x20 bytes).
struct SDispInfo {
  SDispInfo()  // 0x49C830
  {
    m_acKey[0] = '\0';
    m_acKey[1] = '\0';
    m_bShown = true;
  }
  void Write(CDataStream& rcStream);
  void Read(CDataStream& rcStream);
  void Show(bool bShown) { m_bShown = bShown; }
  void SetColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue) {
    m_asColors[DISPCOLOR_PLAIN].m_sColor.Set(ucRed, ucGreen, ucBlue, COLOR_MAX);
    m_asColors[DISPCOLOR_DARK].m_sColor.Set(ucRed, ucGreen, ucBlue, COLOR_MAX);
    m_asColors[DISPCOLOR_DARK].m_sColor.Scale(DISP_DARK_SCALE);
  }

  SGfxPackedColor m_asColors[2];  // +0x00 DISPCOLOR_..
  bool m_bShown;    // +0x10 ships of this disposition are marked on the HUD
  char m_acKey[2];  // +0x11 the letter that stands for it
  CStr m_cName;     // +0x14
};

class CDispMgr {
 public:
  CDispMgr();  // 0x49B1B0
  // (the destructor 0x49B170 is the compiler's)

  void Write(CDataStream& rcStream);                       // 0x49B5E0
  void Read(CDataStream& rcStream);                        // 0x49B8F0
  void SetName(int iDisp, char cKey, const char* pcName);  // 0x49BCC0
  // the disposition of a letter, DISP_NONE if there is none
  unsigned int Find(char cKey);  // 0x49BD00
  // a small mark, BLIP_*, in the colour of a disposition
  void DrawMark(int iBlipType, int iDisposition, CDxSurface* pcSurface, int iX,
                int iY);  // 0x49BD40
  // packs the colours for the format of a surface
  void PackColors(CDxSurface* pcSurface);  // 0x49C1E0

  void Show(int iDisp, bool bShown) { m_cInfos[iDisp].Show(bShown); }

  CVarArray<SDispInfo> m_cInfos;  // +0x00
};
extern CDispMgr g_cDispMgr;  // 0x5E3B48

#endif
