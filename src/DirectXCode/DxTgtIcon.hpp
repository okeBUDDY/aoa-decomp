// The marks around the targets in the view: dots, brackets, leads and the
// arrows to those out of it (original: D:\dv\aoa\src\DirectXCode\DxTgtIcon.cpp,
// 0x5561E0-0x557DA2). The original's names here: m_pcTarget and the file's.
#ifndef DXTGTICON_HPP
#define DXTGTICON_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "DxPoster.hpp"
#include "GfxItemBase.hpp"
#include "LinkList.hpp"
#include "Rect.hpp"
#include "ShotPredictor.hpp"

// Marks in the view that belong to no target window (0 to 2).
#define TGTMARK_MISSILE 3  // a missile on its way to the player
#define TGTMARK_WARNED 4   // a ship that is or was in warning range
#define TARGET_WINDOWS 5   // that a target can be shown in

class CDx3DSurface;
class CGameShip;

// What the HUD shows of one ship (0x54 bytes).
class CGfxLinkItem;  // AoA_Gfx.hpp

typedef CLinkIDList<CGfxLinkItem, unsigned int> CShipMarkList;

// VTABLE: AOA_2_8_0 0x59F640
class CDxTgtIcon : public CDxTexView  // 0x344 bytes
{
 public:
  CDxTgtIcon();                            // 0x5561E0
  virtual ~CDxTgtIcon();                   // 0x5563A0
  void SetTarget(CDx3DSurface* pcTarget);  // 0x5577B0
  void Update(CShipMarkList* pcMarks,
              CVarArray<CVector>* pcPoints);  // 0x556470
  void Draw(IDirect3DDevice7* piDevice);      // 0x557C60

  // the marks at pvPos on the screen
  void AddAttacker(CGfxLinkItem* psMark, SGfxPoint* pvPos);  // 0x556950
  void AddDot(CGfxLinkItem* psMark, SGfxPoint* pvPos);       // 0x556AB0
  void AddLead(CGfxLinkItem* psMark, SGfxPoint* pvPos);      // 0x556C00
  void AddLead(SShotPrediction* psLead, int iWindow, DWORD dwColor,
               SGfxPoint* pvPos);                            // 0x556EA0
  void AddBrackets(CGfxLinkItem* psMark, SGfxPoint* pvPos);  // 0x557080
  void AddArrow(CGfxLinkItem* psMark);                       // 0x5573B0

  enum {
    ceListLines = 0,
    ceListTriangles = 1,
    ceListIcons = 2,
    ceListCount = 3,
    ceWindowCount = 3
  };

  CDx3DSurface* m_pcTarget;                  // +0x58
  CShotPredictor m_cPredictor;               // +0x5C
  SShotPrediction m_asLeads[ceWindowCount];  // +0x6C for the systems targeted
  CVarArray<CGfxList> m_cLists;              // +0xF0
  CVarArray<DWORD> m_cTexts;  // +0x104 the numbers of the windows
  DWORD m_dwUnusedA;
  DWORD m_dwUnusedB;
  SRect m_arcMarks[TARGET_WINDOWS];  // +0x120 the marked ships' rectangles, by
                                     // window
#if AOA_VERSION >= AOA_2_9_2
  CIndexList<CDxPoster> m_cRings;  // +0x170 around the systems targeted
#else
  CDxPoster m_acRings[ceWindowCount];  // +0x170 around the systems targeted
#endif
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CDxTgtIconSizeCheck[sizeof(CDxTgtIcon) == 0x344u ? 1 : -1];
#endif

#endif
