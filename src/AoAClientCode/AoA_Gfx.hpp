// The game's Direct3D layer (original: ..\..\Src\AoAClientCode\AoA_Gfx.hpp;
// AoA_Gfx.cpp, ctor 0x43A2A0, dtor 0x43AA10, sizeof 0x4694). The scene owns it
// as m_pcGfx and publishes it as g_pcGfx.
#ifndef AOA_GFX_HPP
#define AOA_GFX_HPP

// the headers below need this one first
#include "Dx7Api.hpp"

#include "AoAAssert.hpp"
#include "AoA_Grid.hpp"
#include "AoA_Gunshot.hpp"
#include "DxBox.hpp"
#include "DxFVF.hpp"
#include "DxWaveCube.hpp"
#include "DxWin.hpp"
#include "GdiFont.hpp"
#include "GfxSpline.hpp"
#include "LinkList.hpp"
#include "PointProjection.hpp"
#include "ShotPredictor.hpp"
#include "StarMap.hpp"
#include "VarArray.hpp"
#include "WinMgr.hpp"

// A ship's name tag (m_cShipTags; CVarArray Remove 0x465D00).
struct SShipNameTag {
  SShipNameTag() {
    m_pcMark = NULL;
    m_dwShipId = 0u;
    m_dwNameText = 0u;
    m_dwTimeText = 0u;
    m_dwDistText = 0u;
  }
  void SetMark(class CGfxLinkItem* pcMark) { m_pcMark = pcMark; }
  void SetShipId(DWORD dwId) { m_dwShipId = dwId; }
  void SetText(DWORD dwTextId) { m_dwNameText = dwTextId; }
  void ClearOtherTexts() {
    m_dwDistText = 0u;
    m_dwTimeText = 0u;
  }

  class CGfxLinkItem* m_pcMark;  // +0x00
  DWORD m_dwShipId;              // +0x04 the ship's net id
  DWORD m_dwNameText;            // +0x08 text item of the name
  DWORD m_dwTimeText;            // +0x0C of the time to meet it
  DWORD m_dwDistText;            // +0x10 of its distance
};
class CGfxUnusedElem {
 public:
  virtual ~CGfxUnusedElem();
};
// A zone of the arena as it is drawn: a cube with waves, or an edged frame.
class CGfxZone  // 0x4A8 bytes
{
 public:
  // implicit ctor (0x4433C0) and dtor (0x443420)
  CGfxBox m_cBox;       // +0x00
  CDxWaveCube m_cCube;  // +0x2C
  CDxBox m_cFrame;      // +0x38C
  bool m_bFrame;        // +0x4A4 draw the frame, not the cube
  bool m_bInUse;        // +0x4A5
};

// The size of a placed image.
struct SElemSize {
  void Set(int iWidth, int iHeight) {
    cx = iWidth;
    cy = iHeight;
  }
  int cx;
  int cy;
};

// 0x68-byte record of m_cPreRenderItems: a placed image with its own use of a
// texture frame (CVarArray<SPlacedImage>::Remove is 0x4424E0 and Add 0x442660).
struct SPlacedImage {
  SPlacedImage();                    // 0x43A1F0
  ~SPlacedImage();                   // 0x43A220
  void MoveTo(int iLeft, int iTop);  // 0x43A260

  D3DMATRIX m_sMatrix;     // +0x00
  CGfxItemBase* m_pcItem;  // +0x40 the item in the picture
  DWORD uTextureID;        // +0x44 (original name)
  DWORD m_dwUseId;         // +0x48 the use to free
  DWORD m_dwItemId;
  SElemSize m_sSize;  // +0x50
  SRect m_rcPlace;    // +0x58
};

// Half the width and height of the grid's marks, by brightness.
struct SMarkSides {
  SMarkSides() {}

  CVector m_avRight[COLOR_VALUES];  // +0x000
  CVector m_avUp[COLOR_VALUES];     // +0xC00
};

// What the screen shows of a ship, keyed by its net id. What is
// shown is worked out by DrawArena, and CDxTgtIcon draws it.
class CGfxLinkItem  // 0x54 bytes
{
 public:
  CGfxLinkItem() {
    m_pcShip = NULL;
    m_pcGfxObj = NULL;
    m_bMarked = false;
    m_bNamed = false;
    m_bShowDist = false;
    m_bDot = false;
    m_bAlwaysShown = false;
    m_bInView = false;
    m_iDist = -1;
    m_bFocus = false;
    m_iWindow = -1;
    m_iPoint = -1;
    m_bWarned = false;
    m_iTimeLeft = 0;
  }
  class CGameShip* m_pcShip;  // +0x00
  class CGfxObj* m_pcGfxObj;  // +0x04
  bool m_bMarked;             // +0x08 any of the next three
  bool m_bNamed;              // +0x09
  bool m_bShowDist;           // +0x0A
  bool m_bDot;                // +0x0B
  int m_iDist;                // +0x0C
  bool m_bAlwaysShown;        // +0x10 set by CAOAGfx::SetAlwaysShown
  int m_iPoint;               // +0x14 its place in m_cMarkPoints
  bool m_bInView;             // +0x18
  bool m_bFocus;              // +0x19 the current target
  int m_iWindow;    // +0x1C the target window it is in, a TGTMARK_ or -1
  bool m_bWarned;   // +0x20
  int m_iTimeLeft;  // +0x24 the warning's
  SShotPrediction m_sLead;  // +0x28 where to aim
};
typedef CLinkIDList<CGfxLinkItem> CGfxLinkList;  // 0x10 bytes, dtor 0x5293C0

// Objects the constructor creates.

class CDxGunHeatDisplay;  // DxGunHeatDisplay.hpp
class CDxBillboardMgr;    // DxBillboard.hpp
class CDxTgtIcon;         // DxTgtIcon.hpp
class CDxGunshot;         // DxGunshot.hpp
class CDxShotHitMgr;      // DxShotHit.hpp
class CDxStarmap;         // DxStarBkg.hpp
class CDxTrails;          // DxTrails.hpp

class CDxCenterAim;
class CGfxObj;

// Direct3D layer as the game extends it. No members; it only gets its own
// vtable (0x595358) and destructor.
// VTABLE: AOA_2_8_0 0x595358
class CAoAGfxBase : public CDx7Api {};

// how fast the field of view changes, in radians a millisecond: 50 degrees a
// second
#define GFX_FOV_SPEED ((float)(3.14159265 * 50.0 / 180.0 / 1000.0))

extern float g_fGfxFov;  // 0x5C5030 75 degrees

// Windows whose pictures a frame may draw in front of the scene
#define PRE_RENDER_WINDOWS 3
// CAOAGfx::m_afDepthRange: how deep the scene goes
#define DEPTH_NEAREST 0
#define DEPTH_FARTHEST 1
#define DEPTH_NEAR_CLIP 10.0f
#define DEPTH_LEAST_FAR 10010.0f
#define DEPTH_NOTHING 100000000.0f  // the nearest, before anything was seen

// CAOAGfx::m_cHudTexts
#define HUDTEXT_FPS 0u
#define HUDTEXT_FPS_LABEL 1u
#if AOA_VERSION >= AOA_2_9_2
#define HUDTEXT_SHIELD 2u
#else
#define HUDTEXT_SHIP_NAME 2u
#define HUDTEXT_SHIELD 3u
#endif
#define HUDTEXT_COUNT 4u

// VTABLE: AOA_2_8_0 0x595344
class CAOAGfx : public CAoAGfxBase {
 public:
  CAOAGfx();                     // 0x43A2A0
  virtual ~CAOAGfx();            // 0x43AA10
  virtual void ResetSurfaces();  // 0x43AE80

  CGdiFont* GetAppFont() {
#line 162
    AOA_ASSERT(m_pcAppFont);
    return m_pcAppFont;
  }

  CDxTrails* GetTrails() { return m_pcTrails; }
  bool IsNebulae() const { return m_bNebulae; }
  void DrawCursor(int x, int y, bool bScene);  // 0x440D90
  void SetBillboarding(bool bOn);  // 0x43E250 login option bit 4 changed
  void ShowCenterSight(bool bOn);  // 0x43E240
  // room for a picture that is drawn before the rest, NULL without any
  SPlacedImage* AddPreRenderItem(int cx, int cy);  // 0x43E680
  void ClearPicture(bool bZOnly);                  // 0x43FAC0
  void UpdateView(CDx7Api::SView* pView);  // 0x43E310 takes over the camera
  // the parts of a frame; bScene: with a scene of their own
  void DrawBackground(bool bScene);    // 0x43FC00 the object "DxSpaceBkgd"
  void DrawStars(bool bScene);         // 0x43FDB0 and the grid marks
  void DrawSceneObjects(bool bScene);  // 0x440110
  void DrawHud(bool bScene);           // 0x440930
  void DrawPreRendered(bool bScene);   // 0x440C60
  // the ship shown at a point of the screen, or NULL
  class CGameShip* FindShipAt(int iX, int iY);  // 0x440470
  void DrawArena(class CAOATarget* pcTargets,
                 CDx7Api::SView* pView);  // 0x43B390
  // the names and distances of the ships that DrawArena marked
  void DrawShipTexts(class CAOATarget* pcTargets);  // 0x43C260
  DWORD NextText(int& riNext, class CDxTextMgr* pcTextMgr);
  DWORD NextText(int& riNext, class CDxTextMgr* pcTextMgr,
                 const char* pcText);  // inline in AoA_Gfx.cpp
  void AddShipGfxObj(class CSceneObj* pcSystems,
                     CGfxObj* pcGfxObj);  // 0x440FD0
  void AddZone(const CGfxBox* pcBox);     // 0x441090
  void DrawZones();                       // 0x4411F0
  void SetAlwaysShown(class CGameShip* pcShip,
                      bool bOn);  // 0x43B350
  // widens the near/far range to include fNear..fFar, then keeps it sane
  void ExtendRange(float fNear, float fFar);  // 0x43CBE0
  // shows iFps bottom left (when it changes)
  void ShowFps(DWORD dwPlayTime, DWORD dwFrames,
               int iFps);  // 0x440F60
  // draws pre-rendered items and billboards on their textures
  void UpdateRenderElements(bool bScene);  // 0x43E850
  // the iIndex'th m_cPreRenderItems record, NULL past the end
  SPlacedImage* GetPreRenderItem(int iIndex);   // 0x43E820
  void CaptureScreenImage(const char* pcFile);  // 0x441300 as a TGA file
  // detaches m_pcShotHits from CGunshot
  virtual void Shutdown();            // 0x43CC90 (does not call the base)
  virtual void On3dGfxInitialized();  // 0x43CCC0
  // resets the projection and hands the new view distance to the parts that
  // draw
  void ResetProjection();            // 0x43E280
  class CGameShip* GetPickedShip();  // 0x440570
  // re-makes the name text of pcShip's tag, if it has one
  void UpdateShipName(class CGameShip* pcShip);  // 0x43B140
  // the ships it draws
  void AddShip(class CGameShip* pcShip);                // 0x43AEB0
  void SetupShip(class CGameShip* pcShip, bool bSelf);  // 0x43AFE0
  void RemoveShip(class CGameShip* pcShip);             // 0x43B1B0
  // the tag of a ship, or NULL
  SShipNameTag* GetShipTag(DWORD dwShipId) {
    for (unsigned int i = 0u; i < m_cShipTags.GetCount(); i++)
      if (m_cShipTags[i].m_dwShipId == dwShipId) return &m_cShipTags[i];
    return NULL;
  }
  // the place of a ship's tag in m_cShipTags, -1 without one
  int FindShipTag(DWORD dwShipId) {
    for (int i = 0; i < (int)m_cShipTags.m_uCount; i++)
      if (m_cShipTags.m_pacList[i].m_dwShipId == dwShipId) return i;
    return -1;
  }

  D3DMATRIX m_sViewMatrix;                   // +0x2660
  CVector m_vCamPos;                         // +0x26A0
  CVector m_vCamDir;                         // +0x26AC
  CVector m_vCamRight;                       // +0x26B8
  BYTE m_abPadding[0x10];                    // +0x26C4
  CVarArray<CGfxUnusedElem> m_cUnusedElems;  // +0x26D4
  // from 2.9.2 on:
  void SwitchToNewNebulae(const char* pcName);  // 2.9.2: 0x43C820

  void SetNebulae(bool bOn) { m_bNebulae = bOn; }
  bool m_bNebulae;  // +0x26E8
  bool m_bShowGrid;
  bool m_bShowStars;
  bool m_bShowCenterSight;
  bool m_bZones;          // +0x26EC there are some
  bool m_bShowZones;      // +0x26ED
  BYTE m_byBillboarding;  // +0x26EE login option bit 4, if the device allows it
  bool m_bShowTexts;
  bool m_bShowTgtIcon;
  bool m_bUnused;
  bool m_bShowReticle;
  bool m_bShowHud;
  CVarArray<CGfxZone> m_aZones;            // +0x26F4
  CGfxList m_acLists[PRE_RENDER_WINDOWS];  // +0x2708
  SGfxColor m_sShieldColor;                // +0x2840 of the bar and its text
  DWORD m_dwCursorTexture;                 // +0x2844
  CGfxList m_cCursorQuad;                  // +0x2848
  CDxSurface m_cPreRenderZBuffer;          // +0x28B0
  CGfxList m_cSight;                       // +0x2A18
  CGfxList m_cPicture;                     // +0x2A80 nothing draws it
  float m_fUnusedSizePercent;  // +0x2AE8 how much smaller than 800 the picture
                               // is, in percent
  DWORD m_uIconsTextureID;     // +0x2AEC (original name)
  CVarArray<SPlacedImage> m_cPreRenderItems;  // +0x2AF0
  CSimpleVarArray<DWORD> m_cTagTexts;         // +0x2B04
  CSimpleVarArray<DWORD> m_cTimeTexts;        // +0x2B18
  float m_afDepthRange[2];     // +0x2B2C DEPTH_NEAREST, DEPTH_FARTHEST
  DWORD m_dwPreRenderTexture;  // +0x2B34 the texture of all
  DWORD m_dwNextItemId;        // +0x2B38 the next number in m_cPreRenderItems
  DWORD m_dwSpotLight;         // +0x2B3C its number in m_pcLightMgr
  CGfxList m_cShieldBar;       // +0x2B40
  CGfxList m_cDustPoints;      // +0x2BA8 filled up to 2.7.1 (2.3.1 0x43AD70)
  CGridView m_cDustView;       // +0x2C10
  SRect m_rcCursor;            // +0x2C78 its picture, from the point it is at
  CDxBillboardMgr* m_pcBillboardMgr;  // +0x2C88
  CDxTgtIcon* m_pcTgtIcon;            // +0x2C8C
  CDxGunshot* m_pcGunshots;           // +0x2C90
  CDxShotHitMgr* m_pcShotHits;        // +0x2C94
  CDxStarmap* m_pcDxStarmap;          // +0x2C98
  CDxGunHeatDisplay* GetGunHeatDisplay() { return m_pcGunHeatDisplay; }
  CDxGunHeatDisplay* m_pcGunHeatDisplay;      // +0x2C9C
  CDxCenterAim* m_pcWarning;                  // +0x2CA0
  CSimpleVarArray<DWORD> m_cHudTexts;         // +0x2CA4 HUDTEXT_..
  CSimpleVarArray<SShipNameTag> m_cShipTags;  // +0x2CB8
  DWORD m_dwUnusedA;                          // +0x2CCC
  DWORD m_dwUnusedB;                          // +0x2CD0
  DWORD m_dwUnusedC;                          // +0x2CD4
  CVarArray<CGfxSpline> m_cArcs;              // +0x2CD8
  CVarArray<CGfxList> m_cArcLines;            // +0x2CEC
  // the blocks that show what is at the points of the grid, one of 256
  // brightnesses each
  CDxFVFBlock m_cMarkBlock;         // +0x2D00
  DWORD m_dwMarkRects;              // +0x2DA8
  SMarkSides m_sMarkSides;          // +0x2DAC
  DWORD m_dwStarTexture;            // +0x45AC
  CDxTrails* m_pcTrails;            // +0x45B0
  CWinMgr m_cWinMgr;                // +0x45B4
  CGdiFont* m_pcAppFont;            // +0x45D4
  CPointProjection* m_pcProjector;  // +0x45D8
  CGfxLinkList m_cShipMarks;        // +0x45DC
  CSimpleVarArray<CVector>
      m_cMarkPoints;  // +0x45EC the places of the marked ships on the screen
  CShotPredictor m_cPredictor;     // +0x4600
  CVarArray<DWORD> m_cMarkColors;  // +0x4610 by brightness
  CStarMap* m_pcStarMap;           // +0x4624
  CGfxList m_cCrossHair;           // +0x4628
  DWORD m_dwReticle;               // +0x4690 RETICLE_*
};

#endif
