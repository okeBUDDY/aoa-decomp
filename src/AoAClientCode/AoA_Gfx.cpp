// D:\dv\aoa\src\AoAClientCode\AoA_Gfx.cpp (0x43A0E0-0x443CBF): the
// 3D view of the game, its marks, texts and head-up display.
#if AOA_VERSION == AOA_2_8_2
#include <time.h>  // not used here, it only sets the number of declarations (docs/pch.md)
#endif
#if AOA_VERSION >= AOA_2_8_2
#include <new>  // 2.8.2 has a header of the C++ library here
#endif
// clang-format off: the order decides how VC6 compiles the file (docs/pch.md)
#include <memory.h>
#include "StarMap.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"
#include "ResMgr.hpp"
#include <vector>
#include "AoA_SceneObj.hpp"
#include "DxGunHeatDisplay.hpp"
#include "DxErrorString.hpp"
#include "PlayerLoginInfo.hpp"
#include "Random.hpp"
#include "DxSmokeEmitter.hpp"
#include "DxMesh.hpp"
#include "AoAScene.h"
#include "DxTrails.hpp"
#include "AIScript.hpp"
#include "DxLight.hpp"
#include "DxObj.hpp"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "AoAAssert.hpp"
#include "DxStarBkg.hpp"
#include "DxGunshot.hpp"
#include "TargetBase.hpp"
#pragma hdrstop
#include "AoA_ShipSystem.hpp"
#include "DxTgtIcon.hpp"
#include "DxBillboard.hpp"
#include "DxCapShipMesh.hpp"
#include "DxSurface.hpp"
#include "DxCenterAim.hpp"
#include "DataFile.hpp"
#include "AoA_DispMgr.hpp"
#include "AoAGame.h"
#include "TerrainNames.hpp"
#include <math.h>
#include "DxShotHit.hpp"
// clang-format on
#line 4 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_Gfx.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 4 "C:\\dv\\aoa\\src\\AoAClientCode\\AoA_Gfx.cpp"
#endif

#define DEFAULT_FOV 1.3089969f  // 75 degrees
// nearer than an eighth of the range is always shown
#define NEAR_RANGE_SHIFT 3
#define NEEDLE_BULGE 2.0f  // the middle of its upper edge is higher
#define PICTURE_TEXTURES 3u

// The field of view that is moved to.
// SYNTHETIC: AOA_2_8_0 0x43A0E0
// $E
// GLOBAL: AOA_2_8_0 0x5C5030
float g_fGfxFov = DEFAULT_FOV;
// GLOBAL: AOA_2_8_0 0x5E2F58
static float s_fTargetFOV = g_fGfxFov;
// GLOBAL: AOA_2_8_0 0x5E2F5C
static CGameShip* s_pcPicked;  // what GetPickedShip found last
// GLOBAL: AOA_2_8_0 0x5E2F60
static DWORD s_dwDrawnTex;  // the texture of the last billboard drawn
// GLOBAL: AOA_2_8_0 0x5E2F64
static bool s_bLockDrawnTex;  // s_dwDrawnTex stays as it is
// GLOBAL: AOA_2_8_0 0x5E2F6C
static bool s_bCenterDot = false;  // a dot shows the middle of the picture
// GLOBAL: AOA_2_8_0 0x5E2F6D
static bool s_bOutside = false;  // the camera is behind the ship
// SYNTHETIC: AOA_2_8_0 0x43A0F0
// $E
// SYNTHETIC: AOA_2_8_0 0x43A110
// $E
// GLOBAL: AOA_2_8_0 0x5E2EB0
static CDxFVFBlock s_cSpaceDust(0);  // the grid marks
#if AOA_VERSION >= AOA_2_9_2
// SYNTHETIC: AOA_2_9_2 0x437050
// $E
// SYNTHETIC: AOA_2_9_2 0x437070
// $E
static CGfxList s_cScreenFlash;  // covers the picture after a hit
static int s_iLastShield = 0;    // percent of the shields in the last frame
static int s_iHitTime = 0;       // ms that s_cScreenFlash is still shown
#endif

// ms that a mark stays after its ship left the warning range
#define WARNING_HOLD_TIME 2500
#define SAFE_ZONE_COLOR 0xFF0000FFu  // of its lines, blue
#define HALF_SHIP_PART 0.45454545f   // a little less than half its height
#define BILLBOARD_CORNERS 8          // of the box around the object in it
#define BILLBOARD_VIEW 128           // the size of a texture to begin with
#define PLACE_FLOATS 4u              // x, y, z and rhw of a corner
#define ALMOST_FARTHEST 0.999f       // depth of a quad behind everything
#define ZONE_SHOW_RANGE 70000.0f     // farther zones are not drawn
#define DEPTH_NO_MARGIN_FAR 100.0f   // the first picture's farthest thing
#define MATRIX_ROWS 4
#define PRE_RENDER_COLOR 0xD2FFFFFFu  // of the small windows' pictures
#define TAGS_GROW_BY 32u
#define MARK_TEXTS_GROW_BY 5u
#define SYSTEM_HITS_GROW_BY 100u
// the screen width that the pictures are made for
#define PICTURE_LAYOUT_WIDTH 800
#define MARK_LEAST_HALF 7  // of a mark's height, where the text goes below
// The names and distances at ships are clear up to the first distance (as
// shown, a tenth of the real one) and weakest from the second on
#define MARK_NEAR_DIST 500
#define MARK_FAR_DIST 3000
#define MARK_TEXT_LEN 64
#define FLAG_SIGN_SIZE 10   // of the sign beside a flag's carrier
#define FLAG_SIGN_DROP 12   // below the mark
#define FLAG_TIME_SPACE 12  // the sign moves this far to the left for the time
// a flag carrier whose ECM shifts it this much shows no time
#define ECMSHIFT_TIME_HIDDEN -2
#define FLAG_TIME_GAP 4
#define FLAG_COLOR 0xEEEEEE
#define HUD_TEXT_COLOR 0xFFFFFF00u  // yellow
#define SHIP_NAME_LEN 128
#define SHIELD_BAR_WIDTH 156
#define SHIELD_BAR_HEIGHT 7
#define SHIELD_BAR_FRAME -1, -2
#define HIT_FLASH_TIME 1000        // ms
#define HIT_FLASH_ALPHA 55         // at first
#define HIT_FLASH_SETUP_ALPHA 100  // until the first hit
#define SHIELD_TEXT_UP 18u         // from the bottom
#define FPS_LABEL_X 22u
#define FPS_UP 28u
#define FPS_LABEL_UP 12u     // from the bottom
#define SHIP_NAME_RIGHT 10u  // from the right edge
#define SHIP_NAME_UP 16u     // from the bottom
#define SHIP_NAME_SIZE_UNUSED 18u
#define FPS_SIZE_UNUSED 12u
#define MARK_DIST_RISE 12  // the distance stands above the mark
#define MARK_TIME_RISE 4   // the time to meet, beside it
#define FLAG_ICON_SIZE 16, 16
#define CURSOR_SIZE 8, 11
#define ARC_COUNT 2u
#define ARC_WIDTH 150.0f
#define ARC_BEND 450.0f
#define ARC_STEPS 11
#define ARC_COLOR SGfxColor(50u, 50u, 50u, 120u)
#define ZBUFFER_BITS 16
#define FARTHEST_DEPTH 0xFFFFu
#define APP_FONT_HEIGHT 9
#define MARK_KM_DIST 1200  // meters, from there on kilometers are shown
#define MARK_NEAR_ALPHA 255
#define MARK_FAR_ALPHA 90
#define MARK_MAX_FLAGS 5  // flag signs drawn at once

#define VIEW_NEAREST 10.0f  // what is drawn
#define VIEW_FARTHEST 65000.0f
// longer times until a ship arrives are not shown
#define MARK_MAX_TIME 9999.0f
#define MARK_EXACT_TIME 9.0f  // shorter times are shown with tenths

#define ZONE_RADIUS_SCALE 1.1f
#define ZONE_VIEW_ANGLE 0.89605206f  // from straight ahead to a zone's edge
#define NO_SHIELD_MAX 100.0f         // for a ship without a shield

#define SCENE_LIGHT 0.9f  // brightness
#define SPOT_LIGHT 0.34f
#define SPOT_RANGE 1200.0f
// its cones' angles are these parts of 180 degrees
#define SPOT_INNER_PART 7.0f
#define SPOT_OUTER_PART 5.0f
#define SPOT_FALLOFF 0.2f
#define SPOT_FADE 0.3f
#define LIGHT_SLANT 45.0f  // the two far lights shine across, from both sides
#define AMBIENT_LIGHT 0xFF4F4F4Fu
#define SPOT_BACK 150.0f  // so far behind the own ship its spotlight stands

#define DUST_LEAST_SIZE 2.0f
#define DUST_MORE_SIZE 6.0f  // of the nearest dust
#define DUST_INTERVAL 1600u  // between two points
#define DUST_PER_AXIS 10u
#define DUST_RED 189u  // of the brightest dust
#define DUST_GREEN 213u
#define DUST_BLUE 173u
#define DUST_ALPHA 180u
#define DUST_FADE_DARK 40u     // the darker shades are more transparent
#define DUST_FADE_BRIGHT 225u  // and so are the brighter ones
// of half the diagonal: from there on it is dark and small
#define DUST_FAR_PART 0.75f

// so near (pixels, squared) to where to aim it changes its color
#define SIGHT_NEAR_SQ 255
#define SIGHT_RED 246u
#define SIGHT_GREEN 68u
#define SIGHT_BLUE 60u
#define SIGHT_FADED_ALPHA 0x44000000u
#define NEEDLE_END_CORNERS 3  // the first corner is the tip
#define SIGHT_COLOR_TIP SGfxColor(SIGHT_RED, SIGHT_GREEN, SIGHT_BLUE, 51)
#define SIGHT_COLOR_END SGfxColor(SIGHT_RED, SIGHT_GREEN, SIGHT_BLUE, 180)
#define SIGHT_SIDE_X 63.0f  // of the two needles beside the middle one
#define SIGHT_SIDE_Y 13.0f
#define SIGHT_SIDE_WIDTH 0.8f  // of the middle one's
#define SIGHT_SIDE_LENGTH 0.9f
#define NEEDLE_HALF_WIDTH 19  // the middle needle, from the screen's middle
#define NEEDLE_TOP 45
#define NEEDLE_TIP 34
#define CROSSHAIR_SCALE 2.5f  // of its mesh on the screen

#define CROSSHAIR_COLOR_DARK SGfxColor(47u, 63u, 95u, 90u)
#define CROSSHAIR_COLOR_BRIGHT SGfxColor(124u, 155u, 218u, COLOR_MAX)
#define CROSSHAIR_COLOR_FRAME SGfxColor(47u, 63u, 95u, 180u)
#define SHIELD_GREEN_FADE 55.0f  // less green in the color of full shields
#define COLOR_ROUNDING 128u

#define OUTSIDE_VIEW_UP 100.0f  // the camera with s_bOutside, from the ship
#define OUTSIDE_VIEW_BACK 420.0f
#define PICTURE_VIEW_PART 6      // their view angle is this part of 180 degrees
#define SHIP_PICTURE_RIGHT 266u  // from the edge of the screen to its left side
#define SHIP_PICTURE_TOP 100
#define SHIP_PICTURE_SIZE 256
#define PICTURE_NEAREST 10.0f  // what the ship pictures' projection shows
#define PICTURE_FARTHEST 30000.0f
#define TRAILS_FARTHEST 1000000.0f
#define BILLBOARD_RADIUS 400.0f  // larger objects than this get one

#define REDRAWS_AT_LEAST 2u  // ship pictures drawn new in one frame
#define REDRAW_TIME 12u      // ms, then the others wait for the next one
#define FPS_COLOR 0xFF637DE7u
#define PICK_DIST_LEAST 0.1f     // so that no distance is 0
#define PICK_LEAST_RADIUS 10.0f  // pixels around a ship that count as hit
// the same when picking at the middle of the view
#define PICK_NEXT_RADIUS 20.0f
// pixels from the middle, for systems of capital ships
#define PICK_SYSTEM_DIST 300.0f
#define PICK_MOST_DIST 128.0f

// FUNCTION: AOA_2_8_0 0x43A1F0
// ??0SPlacedImage@@QAE@XZ
SPlacedImage::SPlacedImage() {
  memset(this, 0, sizeof(*this));
  for (int i = 0; i < MATRIX_ROWS; i++) m_sMatrix.m[i][i] = 1.0f;
}

// FUNCTION: AOA_2_8_0 0x43A220
// ??1SPlacedImage@@QAE@XZ
SPlacedImage::~SPlacedImage() {
  if (m_dwUseId && g_pcGfx) {
    CDxImageMgr* pcImageMgr = g_pcGfx->m_pcImageMgr;
    CDxTex* psFrame = pcImageMgr->GetTexture(uTextureID, 0);
    if (psFrame) psFrame->FreeUse(m_dwUseId);
  }
  uTextureID = 0u;
  m_dwUseId = 0u;
}

// FUNCTION: AOA_2_8_0 0x43A260
// ?MoveTo@SPlacedImage@@QAEXHH@Z
void SPlacedImage::MoveTo(int iLeft, int iTop) {
  m_rcPlace.SetPos(iLeft, iTop);
}

// FUNCTION: AOA_2_8_0 0x43A2A0
// ??0CAOAGfx@@QAE@XZ
CAOAGfx::CAOAGfx() : m_cPreRenderItems(true), m_cMarkBlock(0) {
#if AOA_VERSION >= AOA_2_9_2
  g_pcGfx = this;
#endif
  m_bShowTexts = true;
  m_bShowTgtIcon = true;
  m_bUnused = true;
  m_bShowReticle = true;
  m_bShowHud = true;
  m_vCamRight = CVector(1.0f, 0.0f, 0.0f);
  m_dwUnusedA = 0u;
  m_dwUnusedB = 0u;
  m_dwUnusedC = 0u;
  m_pcProjector = new CPointProjection;
  m_pcAppFont = new CGdiFont;
  m_bAllowNebulae = true;
  m_bNebulae = true;
  m_bShowStars = true;
  m_bShowGrid = true;
  m_bShowCenterSight = true;
  m_byBillboarding = true;
  m_afDepthRange[DEPTH_NEAREST] = 1.0f;
  m_afDepthRange[DEPTH_FARTHEST] = DEPTH_NO_MARGIN_FAR;
  m_dwPreRenderTexture = 0u;
  m_dwCursorTexture = 0u;
  m_dwNextItemId = 1u;
  m_dwStarTexture = 0u;
  m_dwReticle = RETICLE_DOT;
  m_cArcs.SetSize(ARC_COUNT);
  m_cArcLines.SetSize(ARC_COUNT);
  m_pcGunHeatDisplay = new CDxGunHeatDisplay;
  m_cShipTags.SetGrowBy(TAGS_GROW_BY);
  m_cPreRenderItems.SetGrowBy(PRE_RENDER_WINDOWS);
  m_pcWarning = new CDxCenterAim;
  m_pcBillboardMgr = new CDxBillboardMgr;
  m_pcBillboardMgr->Init(this);
  m_pcTgtIcon = new CDxTgtIcon;
  m_pcGunshots = new CDxGunshot;
  m_pcShotHits = new CDxShotHitMgr;
  m_bZones = false;
  m_bShowZones = true;
  SelectImage("hud.aoa");
  SelectImage("textures.aoa");
  SelectImage("terrain.aoa");
  SelectImage("data.aoa");
  m_pcStarMap = new CStarMap;
#line LINE_IN(217, 217, 225)
  AOA_ASSERT(m_pcStarMap);
  m_pcDxStarmap = new CDxStarmap;
#line LINE_IN(220, 220, 228)
  AOA_ASSERT(m_pcDxStarmap);
  m_pcTrails = new CDxTrails;
  for (int i = 0; i < PRE_RENDER_WINDOWS; i++) {
    m_acLists[i].Setup(VERTEX_SCREEN_COLOR_PICTURE);
    m_acLists[i].AddRect(true);
    m_acLists[i].SetColor(0, RECT_CORNERS, PRE_RENDER_COLOR);
  }
  m_cShieldBar.Setup(VERTEX_SCREEN_COLOR);
  m_cShieldBar.AddRect(true);
  m_cTagTexts.SetGrowBy(MARK_TEXTS_GROW_BY);
  m_cTimeTexts.SetGrowBy(MARK_TEXTS_GROW_BY);
}

extern bool g_bHideMeshes;     // 0x60784C
extern CLogFile g_cReportLog;  // 0x5E41C8
extern const float g_fPi;      // 0x59F0B8
// 34 degrees; the exe has the value rounded to float
#define SIGHT_ANGLE 0.5934119f

// FUNCTION: AOA_2_8_0 0x43AA10
// ??1CAOAGfx@@UAE@XZ
CAOAGfx::~CAOAGfx() {
  m_cPreRenderZBuffer.Free();
  SAFE_DELETE(m_pcTrails);
  SAFE_DELETE(m_pcAppFont);
  SAFE_DELETE(m_pcProjector);
  SAFE_DELETE(m_pcDxStarmap);
  SAFE_DELETE(m_pcStarMap);
  SAFE_DELETE(m_pcShotHits);
  SAFE_DELETE(m_pcGunshots);
  SAFE_DELETE(m_pcTgtIcon);
  SAFE_DELETE(m_pcBillboardMgr);
  SAFE_DELETE(m_pcWarning);
  SAFE_DELETE(m_pcGunHeatDisplay);
}

// FUNCTION: AOA_2_8_0 0x43AE80
// ?ResetSurfaces@CAOAGfx@@UAEXXZ
void CAOAGfx::ResetSurfaces() {
  CDx7Api::ResetSurfaces();
  if (m_bActive) {
    m_cPreRenderZBuffer.Reset(false, 0);
    m_pcBillboardMgr->Restore();
  }
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// TEMPLATE: AOA_2_8_0 0x441FB0
// ?Add@?$CVarArray@VCGfxZone@@@@QAEIIPBVCGfxZone@@@Z
// FUNCTION: AOA_2_8_0 0x442490
// ??4CGfxBox@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x443950
// ??4CDxRoundBox@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x4433C0
// ??0CGfxZone@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x443420
// ??1CGfxZone@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x443360
// ??_ECGfxZone@@QAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x443830
// ??1CGfxSpline@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x443860
// ??_ECGfxList@@QAEPAXI@Z
// SYNTHETIC: AOA_2_8_0 0x4435C0
// ??_GCLifeLinker@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4435E0
// ??1CLifeLinker@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x4438C0
// ??1CDxWaveCube@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x441AB0
// ??1?$vector@GV?$allocator@G@std@@@std@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x442A90
// ?Remove@?$CVarArray@VCGfxSpline@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x442C50
// ?Add@?$CVarArray@VCGfxSpline@@@@QAEIIPBVCGfxSpline@@@Z
// TEMPLATE: AOA_2_8_0 0x4439B0
// ?Add@?$CVarArray@USSystemHit@@@@QAEIIPBUSSystemHit@@@Z
// TEMPLATE: AOA_2_8_0 0x441900
// ?AddNode@?$CLinkIDList@VCGfxLinkItem@@I@@QAEPAV?$CLinkIDNode@VCGfxLinkItem@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x441AE0
// ??_G?$CLinkIDNode@VCGfxLinkItem@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x5953E4
// class CLinkIDNode<CGfxLinkItem, unsigned int>
// TEMPLATE: AOA_2_8_0 0x442660
// ?Add@?$CVarArray@USPlacedImage@@@@QAEIIPBUSPlacedImage@@@Z
// TEMPLATE: AOA_2_8_0 0x4428F0
// ?Add@?$CVarArray@USShipNameTag@@@@QAEIIPBUSShipNameTag@@@Z

// FUNCTION: AOA_2_8_0 0x43AEB0
// ?AddShip@CAOAGfx@@QAEXPAVCGameShip@@@Z
void CAOAGfx::AddShip(CGameShip* pcShip) {
  if (pcShip == NULL) return;
  CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
  for (pcNode = m_cShipMarks.m_pcFirstNode; pcNode != NULL;
       pcNode = pcNode->m_pcNext) {
    if (pcNode->m_pcItem->m_pcShip == pcShip) return;
  }
  pcNode = m_cShipMarks.AddNode();
#line LINE_IN(314, 314, 322)
  AOA_ASSERT(pcNode);
  pcNode->SetNodeID(pcShip->m_dwNetId);
  CGfxLinkItem* pcItem = pcNode->m_pcItem;
  pcItem->m_pcShip = pcShip;

  if (FindShipTag(pcShip->m_dwNetId) >= 0) return;
  SShipNameTag* pcTag = &m_cShipTags.m_pacList[m_cShipTags.AddNew(1u)];
  pcTag->SetMark(pcItem);
  pcTag->SetShipId(pcShip->m_dwNetId);
  if (m_bActive) {
    if (pcShip->IsPlayer()) {
      CDxTextMgr* pcTextMgr = m_pcTextMgr;
      pcTag->SetText(pcTextMgr->FindText(pcShip->m_szName, DXFONT_SMALL));
    } else
      pcTag->SetText(0u);
    pcTag->ClearOtherTexts();
  }
}

// Gives a new ship its trails: one at each "trail" point of its model, or one
// in its middle. The own ship gets none, but the display of the guns' heat
// shows its systems.
// FUNCTION: AOA_2_8_0 0x43AFE0
// ?SetupShip@CAOAGfx@@QAEXPAVCGameShip@@_N@Z
void CAOAGfx::SetupShip(CGameShip* pcShip, bool bSelf) {
  if (bSelf) {
    m_pcGunHeatDisplay->SetSystems(pcShip->m_pcSceneObj);
    return;
  }
  bool bScripted =
      g_pcWorld->m_pcScripts->FindParams(pcShip) && !pcShip->m_bMissile;
  bool bSelfShip = pcShip->m_bPlayer;
  if (!pcShip->m_bMissile && pcShip->m_pcGfxObj &&
      (pcShip->IsPlayer() || bScripted || bSelfShip)) {
    m_pcTrails->Release(pcShip);
    int iTrails = 0;
    for (CLinkIDNode<CGfxDummy, unsigned int>* pcNode =
             pcShip->m_pcGfxObj->m_cDummies.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext) {
      CGfxDummy* pcAttachment = pcNode->GetItem();
      if (pcAttachment->m_cName.CompareWild("trail", false)) {
        m_pcTrails->Add(
            pcShip, false,
            (const CVector&)pcNode->m_pcItem->m_cNode.m_cFrame.m_vPos);
        iTrails++;
      }
    }
    if (iTrails <= 0) m_pcTrails->Add(pcShip, false, CVector(0.0f, 0.0f, 0.0f));
  } else if (pcShip->m_bMissile && !pcShip->m_bHidden)
    m_pcTrails->Add(pcShip, false,
                    CVector(0.0f, 0.0f, pcShip->m_pcGfxObj->m_cBox.m_vMin.z));
}

// FUNCTION: AOA_2_8_0 0x43B140
// ?UpdateShipName@CAOAGfx@@QAEXPAVCGameShip@@@Z
void CAOAGfx::UpdateShipName(CGameShip* pcShip) {
  if (!m_bActive || pcShip == NULL) return;
  for (int i = 0; i < (int)m_cShipTags.m_uCount; i++) {
    SShipNameTag* pcTag = &m_cShipTags.m_pacList[i];
    if (pcTag->m_dwShipId == pcShip->m_dwNetId) {
      if (pcShip->IsPlayer())
        pcTag->m_dwNameText =
            m_pcTextMgr->FindText(pcShip->m_szName, DXFONT_SMALL);
      return;
    }
  }
}

// Takes away a ship's texts, its mark and, for a missile, its trail.
// FUNCTION: AOA_2_8_0 0x43B1B0
// ?RemoveShip@CAOAGfx@@QAEXPAVCGameShip@@@Z
void CAOAGfx::RemoveShip(CGameShip* pcShip) {
  if (pcShip == NULL) return;
  CDxTextMgr* pcTextMgr = m_pcTextMgr;
  for (int i = 0; i < (int)m_cShipTags.m_uCount; i++) {
    if (m_cShipTags.GetList()[i].m_dwShipId == pcShip->m_dwNetId) {
      SShipNameTag* pcTag = &m_cShipTags[i];
      if (pcTag->m_dwNameText) pcTextMgr->RemoveText(pcTag->m_dwNameText);
      if (pcTag->m_dwDistText) pcTextMgr->RemoveText(pcTag->m_dwDistText);
      if (pcTag->m_dwTimeText) pcTextMgr->RemoveText(pcTag->m_dwTimeText);
      m_cShipTags.Remove(i, i);
      break;
    }
  }

  unsigned int uId = pcShip->m_dwNetId;
  CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
  for (pcNode = m_cShipMarks.m_pcFirstNode; pcNode != NULL;
       pcNode = pcNode->m_pcNext) {
    if (pcNode->m_cID == uId) break;
  }
  if (pcNode) {
    delete pcNode;
    if (pcShip->m_bMissile) m_pcTrails->Release(pcShip);
  }
}

// FUNCTION: AOA_2_8_0 0x43B350
// ?SetAlwaysShown@CAOAGfx@@QAEXPAVCGameShip@@_N@Z
void CAOAGfx::SetAlwaysShown(CGameShip* pcShip, bool bOn) {
  unsigned int uId = pcShip->m_dwNetId;
  CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
  for (pcNode = m_cShipMarks.m_pcFirstNode; pcNode != NULL;
       pcNode = pcNode->m_pcNext) {
    if (pcNode->m_cID == uId) break;
  }
  if (pcNode && pcNode->m_pcItem) pcNode->m_pcItem->m_bAlwaysShown = bOn;
}

// a mix of two colors; the amounts add up to 255
inline BYTE BlendByte(unsigned int uColor, unsigned int uAmount,
                      unsigned int uOther, unsigned int uOtherAmount) {
  return (BYTE)((uColor * uAmount + uOther * uOtherAmount + COLOR_ROUNDING) /
                COLOR_MAX);
}

// the way a frame faces, one long
inline void GetAhead(const CFrame* pcFrame, CVector* pvAhead) {
  pvAhead->Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
  pvAhead->NormalizeLen();
}

// the world's ships and other objects
inline CTerrainObjectHandler* GetShips(CAOAWorld* pcGame) {
  return pcGame->m_pcTerrainObjects;
}
// whether the last frame had the object in view
inline bool IsInView(CGfxObj* pcGfxObj) { return pcGfxObj->m_bInView; }

// the way from rvB to rvA
inline CVector GetDiff(const CVector& rvA, const CVector& rvB) {
  CVector vDiff;
  vDiff.x = rvA.x - rvB.x;
  vDiff.y = rvA.y - rvB.y;
  vDiff.z = rvA.z - rvB.z;
  return vDiff;
}

// Draws the arena with its ships. First it decides for each ship what to show
// of it and sorts the ships by distance, then it draws the 3D picture, and over
// it the marks, texts and hits.
// FUNCTION: AOA_2_8_0 0x43B390
// ?DrawArena@CAOAGfx@@QAEXPAVCAOATarget@@PAUSView@CDx7Api@@@Z
void CAOAGfx::DrawArena(CAOATarget* pcTargets, CDx7Api::SView* pView) {
  if (!IsActive()) return;
  m_cMarkPoints.Remove(-1, -1);
  m_afDepthRange[DEPTH_NEAREST] = DEPTH_NOTHING;
  m_afDepthRange[DEPTH_FARTHEST] = 0.0f;
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  if (!g_pcWorld->GetSelf()->m_pcGfxObj) return;
  CFrame* pcFrame = g_pcWorld->GetSelf()->m_pcGfxObj->m_cNode.GetMatrix();
  CVector vAhead;
  GetAhead(pcFrame, &vAhead);
  int iHeight = m_uHeight;
  int iWidth = m_uWidth;
  POINT ptMid;
  ptMid.x = iWidth >> 1;
  ptMid.y = iHeight >> 1;
  s_bCenterDot = false;
  bool bInRange;
  CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
  // what to mark at each ship
  for (pcNode = m_cShipMarks.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext) {
    CGfxLinkItem* pcItem = pcNode->GetItem();
    pcItem->m_sLead.Clear();
    CGameShip* pcObject = pcItem->m_pcShip;
#if AOA_VERSION >= AOA_2_9_2
    if (!pcObject) {
      pcItem->m_bMarked = false;
      pcItem->m_bInView = false;
      continue;
    }
#else
#line 538
    AOA_ASSERT(pcObject);
#endif
    CGfxObj* pcGfxObj = pcObject->m_pcGfxObj;
    if (!pcGfxObj) {
      pcItem->m_bMarked = false;
      pcItem->m_bInView = false;
      continue;
    }
    pcItem->m_pcGfxObj = pcGfxObj;
#if AOA_VERSION >= AOA_2_9_2
    if (!g_pcWorld->IsVisible(pcObject)) {
#else
    if (!pcObject->m_bEnabled || pcObject->m_bHidden == true) {
#endif
      pcItem->m_bMarked = false;
      pcItem->m_bInView = false;
      continue;
    }

    // which window it is in
    if (pcTargets->HasShip(pcObject->GetNetId())) {
      pcItem->m_iWindow = (char)pcTargets->FindWindow(pcObject->GetNetId());
      pcItem->m_bFocus = pcTargets->GetFocusShip() == pcObject;
    } else {
      pcItem->m_bFocus = false;
      if (pcItem->m_iTimeLeft > 0) pcItem->m_iTimeLeft -= pView->m_dwElapsed;
      if (pcItem->m_pcShip->m_bInWarningRange)
        pcItem->m_bWarned = true;
      else if (pcItem->m_bWarned) {
        pcItem->m_iTimeLeft = WARNING_HOLD_TIME;
        pcItem->m_bWarned = false;
      }
      if (pcObject->m_bMissile && pcObject->m_pcTargetShip == pcSelf)
        pcItem->m_iWindow = TGTMARK_MISSILE;
      else if ((pcItem->m_bWarned || pcItem->m_iTimeLeft > 0) &&
               !pcItem->m_pcShip->m_bTerrain)
        pcItem->m_iWindow = TGTMARK_WARNED;
      else
        pcItem->m_iWindow = -1;
    }

    // too far away for a mark, unless it is in a window
    pcItem->m_iDist = (int)pcGfxObj->m_fDist;
    int iDisposition = pcItem->m_pcShip->m_iDisposition;
    bool bShown = g_cDispMgr.m_cInfos[iDisposition].m_bShown;
    bInRange =
        (unsigned int)pcItem->m_iDist >= (unsigned int)pcTargets->GetNear() &&
        (unsigned int)pcItem->m_iDist <= (unsigned int)pcTargets->GetFar();
    bool bNear = (unsigned int)pcItem->m_iDist <
                 ((unsigned int)pcTargets->GetFar() -
                  (unsigned int)pcTargets->GetNear()) >>
                 NEAR_RANGE_SHIFT;
    if (!pcItem->m_bAlwaysShown && !(bInRange && (bShown || bNear)) &&
        pcItem->m_iWindow < 0) {
      pcItem->m_bMarked = false;
      pcItem->m_bInView = false;
      continue;
    }

    // where to aim at it, and how near and far the picture has to reach
#if AOA_VERSION >= AOA_2_9_2
    if (IsInView(pcGfxObj)) {
#else
    if (pcGfxObj->m_bInView) {
#endif
      if (pcItem->m_iWindow >= 0) {
        CGfxObj* pcSelfGfx = pcSelf->m_pcGfxObj;
        unsigned int uSpeed = pcSelf->m_pcSceneObj->UpdateMuzzleSpeed();
        m_cPredictor.Predict(&pcItem->m_sLead, pcSelfGfx, pcItem->m_pcGfxObj,
                             (float)uSpeed);
      }
      if (pcGfxObj->m_bInRange) {
        float fRadius = pcGfxObj->m_fRadius;
        CGfxSfx* pcSfx =
            (CGfxSfx*)pcGfxObj->GetLinkByData(CGfxSfx::ceLinkGfxSfx);
        if (pcSfx) fRadius += pcSfx->m_fLoad;
        float fTop = pcGfxObj->m_fDepth;
        fTop += fRadius;
        if (m_afDepthRange[DEPTH_FARTHEST] < fTop)
          m_afDepthRange[DEPTH_FARTHEST] = fTop;
        if (pcGfxObj->m_fDepth - fRadius < m_afDepthRange[DEPTH_NEAREST])
          m_afDepthRange[DEPTH_NEAREST] = pcGfxObj->m_fDepth - fRadius;
      }
    }

    // what to show of it
    if (pcGfxObj->m_bInView) {
      if (pcObject->m_iTerrainType != TERRAIN_TURRET) {
        if (pcItem->m_iWindow < 0 && !pcObject->m_pcFlag) {
          pcItem->m_bNamed = pcGfxObj->m_fEdgeDist <= SHOW_NAME_RANGE
                                 ? 1
                                 : pcItem->m_bAlwaysShown;
        } else {
          pcItem->m_bNamed = true;
        }
        pcItem->m_bShowDist = pcItem->m_bNamed | pcItem->m_bAlwaysShown;
      } else {
        bool bSoon = pcGfxObj->m_fTimeToMeet >= 0.0f &&
                     pcGfxObj->m_fTimeToMeet < SHOW_MEET_TIME;
        bInRange = pcGfxObj->m_fEdgeDist < SHOW_TURRET_RANGE || bSoon;
        pcItem->m_bNamed = pcItem->m_iWindow >= 0;
      }
      pcItem->m_bShowDist = pcItem->m_bNamed | pcItem->m_bAlwaysShown;
      if (pcGfxObj->IsDrawn()) {
        pcItem->m_bDot =
            pcGfxObj->m_fEdgeDist <= SHOW_SHAPE_RANGE ? false : true;
        if (pcObject->m_iTerrainType == TERRAIN_TURRET) pcItem->m_bNamed = true;
      } else if (pcObject->m_iDormant == SHIP_AWAKE)
        pcItem->m_bDot = (bInRange || pcItem->m_bAlwaysShown) ? true : false;
      else
        pcItem->m_bDot = false;
      pcItem->m_bMarked =
          pcItem->m_bDot | pcItem->m_bShowDist | pcItem->m_bNamed;
    } else
      pcItem->m_bMarked = false;
    pcItem->m_bInView = pcItem->m_bMarked || pcGfxObj->IsDrawn();
    if (pcSelf->m_bChaseTarget) {
      pcItem->m_bShowDist = false;
      pcItem->m_bDot = false;
    }
    if (pcItem->m_bInView)
      pcItem->m_iPoint =
          m_cMarkPoints.Add((CVector&)pcGfxObj->m_cNode.m_cFrame.m_vPos);

    // the sight glows when it is over the place to aim at
    if (!pcSelf->m_bChaseTarget && pcItem->m_iWindow >= 0 &&
        pcItem->m_sLead.m_iResult != SShotPrediction::SHOT_NONE &&
        pcItem->m_sLead.m_iResult != SShotPrediction::SHOT_FAR) {
      int iX = (int)pcItem->m_sLead.m_vScreen.x - ptMid.x;
      int iY = (int)pcItem->m_sLead.m_vScreen.y - ptMid.y;
      int iDistSq = iX * iX + iY * iY;
      if (iDistSq < SIGHT_NEAR_SQ) {
        int iNear = SIGHT_NEAR_SQ - iDistSq;
        s_bCenterDot = true;
        SGfxColor sColor;
        sColor.m_ucRed = BlendByte(COLOR_MAX, iDistSq, SIGHT_RED, iNear);
        sColor.m_ucGreen = BlendByte(COLOR_MAX, iDistSq, SIGHT_GREEN, iNear);
        sColor.m_ucBlue = BlendByte(0u, iDistSq, SIGHT_BLUE, iNear);
        sColor.m_ucAlpha = BlendByte(0u, iDistSq, COLOR_MAX, iNear);
        DWORD dwColor = sColor.GetARGB();
        DWORD dwFaded = (dwColor & COLOR_RGB_MASK) | SIGHT_FADED_ALPHA;
        m_cSight.SetColor(0, 1, dwFaded);
        m_cSight.SetColor(RECT_CORNERS, 1, dwFaded);
        m_cSight.SetColor(2 * RECT_CORNERS, 1, dwFaded);
        m_cSight.SetColor(1, NEEDLE_END_CORNERS, dwColor);
        m_cSight.SetColor(RECT_CORNERS + 1, NEEDLE_END_CORNERS, dwColor);
        m_cSight.SetColor(2 * RECT_CORNERS + 1, NEEDLE_END_CORNERS, dwColor);
      }
    }

    // keeps the list in order, the nearest first
    bool bMove = false;
    CLinkIDNode<CGfxLinkItem, unsigned int>* pcPrev;
    for (pcPrev = pcNode->m_pcPrev; pcPrev; pcPrev = pcPrev->m_pcPrev) {
      if ((unsigned int)pcPrev->GetItem()->m_iDist <=
          (unsigned int)pcItem->m_iDist)
        break;
      bMove = true;
    }
    if (bMove) {
      if (pcPrev)
        pcNode->MoveAfter(pcPrev);
      else
        pcNode->MoveBefore(m_cShipMarks.GetFirstNode());
    }
  }

  // where the marked ones are on the screen
  if (m_cMarkPoints.GetCount()) {
    m_pcProjector->m_psK = &g_pcWorld->GetSelf()->m_sState;
    m_pcProjector->Project(m_cMarkPoints.GetList(), m_cMarkPoints.GetCount(),
                           true);
  }

  // the picture has to reach as far as all ships in sight
  CGameShip* pcFirst = GetShips(g_pcWorld)->m_pcFirst;
  CGameShip* pcShip = pcFirst;
  while (pcShip) {
    CGfxObj* pcGfxObj = pcShip->m_pcGfxObj;
    if (pcGfxObj && IsInView(pcGfxObj) && pcGfxObj->m_bInRange) {
      float fRadius = pcGfxObj->m_fRadius;
      float fTop = pcGfxObj->m_fDepth;
      fTop += fRadius;
      if (m_afDepthRange[DEPTH_FARTHEST] < fTop)
        m_afDepthRange[DEPTH_FARTHEST] = fTop;
      if (pcGfxObj->m_fDepth - fRadius < m_afDepthRange[DEPTH_NEAREST])
        m_afDepthRange[DEPTH_NEAREST] = pcGfxObj->m_fDepth - fRadius;
    }
    if (pcShip->m_pcNext == pcFirst) break;
    pcShip = pcShip->m_pcNext;
  }

  // and the zones that are near and in view
  for (unsigned int i = 0u; i < m_aZones.GetCount(); i++) {
    CGfxObj* pcSelfGfx = pcSelf->m_pcGfxObj;
    CVector vTo = GetDiff(m_aZones[i].m_cBox.m_vCenter,
                          (const CVector&)pcSelfGfx->m_cNode.m_cFrame.m_vPos);
    float fAhead = vTo.x * vAhead.x + vTo.y * vAhead.y + vTo.z * vAhead.z;
    float fDistSq = vTo.x * vTo.x;
    fDistSq += vTo.z * vTo.z;
    fDistSq += vTo.y * vTo.y;
    float fDist = sqrtf(fDistSq);
    float fRadius = m_aZones[i].m_cBox.m_fRadius * ZONE_RADIUS_SCALE;
    m_aZones[i].m_bInUse = false;
    if (fDist < ZONE_SHOW_RANGE) {
      float fAngle = (float)acos(fAhead / fDist);
      fAngle -= (float)asin(fRadius / fDist);
      if (fAngle <= ZONE_VIEW_ANGLE) {
        m_aZones[i].m_bInUse = true;
        if (fAhead - fRadius < m_afDepthRange[DEPTH_NEAREST])
          m_afDepthRange[DEPTH_NEAREST] = fAhead - fRadius;
        if (fRadius + fAhead > m_afDepthRange[DEPTH_FARTHEST])
          m_afDepthRange[DEPTH_FARTHEST] = fRadius + fAhead;
        m_aZones[i].m_bInUse = true;
      }
    }
  }

  // (the nearest distance worked out is not used)
  m_afDepthRange[DEPTH_NEAREST] = DEPTH_NEAR_CLIP;
  if (m_afDepthRange[DEPTH_FARTHEST] < DEPTH_LEAST_FAR)
    m_afDepthRange[DEPTH_FARTHEST] = DEPTH_LEAST_FAR;
  // marks, shots, hits and texts
  m_pcTgtIcon->Update(&m_cShipMarks, &m_cMarkPoints);
  m_pcGunshots->Update(g_pcWorld->GetSelf(),
                       g_pcGunShotsMgr->m_cShots.GetFirstNode(), pView);
  m_pcShotHits->UpdateHitEffects(g_pcTime->GetNow(), &m_cShipMarks);
  DrawShipTexts(pcTargets);

  CAOAWorld* pcGame = g_pcWorld;
  CPlayer* pcShown = pcGame->GetSelf();
  CStr cText;
  CSceneObj* pcSystems = pcGame->GetSelf()->m_pcSceneObj;
  if (!pcSystems) return;
#if AOA_VERSION < AOA_2_9_2
  // the name of the own ship, or of the one it watches
  if (pcSelf->m_bChaseTarget) {
    CStr cSpectating(OBJECT_NAME_LEN, CStr::CLEAR_BUFFER);
    cSpectating.Format("Spectating %s", pcSelf->m_pcTarget
                                            ? pcSelf->m_pcTarget->m_szName
                                            : "none");
    GetTextMgr()->SetText(m_cHudTexts[HUDTEXT_SHIP_NAME], cSpectating.m_pcStr);
  } else
    m_pcTextMgr->SetText(m_cHudTexts[HUDTEXT_SHIP_NAME],
                         pcSystems->GetTypeName());
#endif

  // the shields, from green to red
  m_sShieldColor.m_ucBlue = 0u;
  CShipSystem* pcShield = pcShown->m_pcSceneObj->FindByName("Shield");
  float fHalf = pcShield ? pcShield->m_fMax : NO_SHIELD_MAX;
  float fShields = (float)pcShown->GetShields();
  m_sShieldColor.m_ucAlpha = COLOR_MAX;
  fHalf *= 0.5f;
  if (fShields >= fHalf) {
    fShields -= fHalf;
    m_sShieldColor.m_ucGreen =
        (BYTE)(COLOR_MAX - (int)(fShields * SHIELD_GREEN_FADE / fHalf));
    m_sShieldColor.m_ucRed =
        (BYTE)(COLOR_MAX - (int)(fShields * COLOR_MAX_F / fHalf));
  } else {
    m_sShieldColor.m_ucRed = COLOR_MAX;
    m_sShieldColor.m_ucGreen = (BYTE)(int)(fShields * COLOR_MAX_F / fHalf);
  }
  pcShown->GetShields();
  cText.Format("%d", pcShown->GetShields());
  {
    POINT ptText;
    ptText.x = m_uWidth >> 1;
    ptText.y = m_uHeight - SHIELD_TEXT_UP;
    m_pcTextMgr->PlaceText(0, m_cHudTexts[HUDTEXT_SHIELD], cText.m_pcStr,
                           m_sShieldColor.GetARGB(), TEXT_SIZE_UNUSED, &ptText,
                           false, DXTEXT_CENTER);
  }

  if (!g_pcWorld->GetSelf()->m_bChaseTarget && g_pcWorld->GetSelf()->m_bEnabled)
    m_pcWarning->Update();
  m_pcGunHeatDisplay->UpdateGauges();
}

// the next text item for this frame, made if there is none left
inline DWORD CAOAGfx::NextText(int& riNext, CDxTextMgr* pcTextMgr) {
  if (riNext >= (int)m_cTagTexts.GetCount()) {
    DWORD dwNewText;
    dwNewText = pcTextMgr->CreateText(NULL, DXFONT_SMALL, false, MARK_TEXT_LEN);
    riNext = m_cTagTexts.Add(1u, &dwNewText);
    return m_cTagTexts[riNext++];
  }
  return m_cTagTexts[riNext++];
}

// the same with a text
inline DWORD CAOAGfx::NextText(int& riNext, CDxTextMgr* pcTextMgr,
                               const char* pcText) {
  DWORD dwText;
  if (riNext >= (int)m_cTagTexts.GetCount()) {
    DWORD dwNewText;
    dwNewText =
        pcTextMgr->CreateText(pcText, DXFONT_SMALL, false, MARK_TEXT_LEN);
    riNext = m_cTagTexts.Add(1u, &dwNewText);
    dwText = m_cTagTexts[riNext++];
  } else {
    dwText = m_cTagTexts[riNext++];
    pcTextMgr->SetText(dwText, pcText);
  }
  return dwText;
}

// the disposition of a slot, as CGameShip::SetDispSlot does it
inline int SlotToDisposition(int iSlot) {
  switch (iSlot) {
    case DISPSLOT_FRIENDLY:
      return DISP_FRIENDLY;
    case DISPSLOT_UNFRIENDLY:
      return DISP_UNFRIENDLY;
    case DISPSLOT_NEUTRAL:
      return DISP_NEUTRAL;
    case DISPSLOT_HOSTILE:
      return DISP_HOSTILE;
    case DISPSLOT_ALLIED:
      return DISP_ALLIED;
    default:
      return DISP_NONE;
  }
}

// how solid a mark on the screen is: the farther off, the fainter
inline int DistToAlpha(int iDist) {
  if (iDist < MARK_FAR_DIST) {
    if (iDist > MARK_NEAR_DIST)
      return MARK_NEAR_ALPHA + (MARK_NEAR_DIST - iDist) *
                                   (MARK_NEAR_ALPHA - MARK_FAR_ALPHA) /
                                   (MARK_FAR_DIST - MARK_NEAR_DIST);
    return MARK_NEAR_ALPHA;
  }
  return MARK_FAR_ALPHA;
}

// (as methods in AoA_Gfx.hpp these two turn 0x4813D0, 0x4B0860 and 0x4ED550)
inline CGameShip* GetShip(CGfxLinkItem* pcItem) { return pcItem->m_pcShip; }
// the target window that shows an item, or TGTMARK_..
inline int GetWindow(CGfxLinkItem* pcItem) { return pcItem->m_iWindow; }

// Writes the texts at the marked ships, from the farthest to the nearest.
// FUNCTION: AOA_2_8_0 0x43C260
// ?DrawShipTexts@CAOAGfx@@QAEXPAVCAOATarget@@@Z
void CAOAGfx::DrawShipTexts(CAOATarget* pcTargets) {
  CTeam* pcTeam = g_pcWorld->GetSelf()->GetTeam();
  DWORD dwSelfTeam = pcTeam ? pcTeam->m_dwTag : 0u;
  CStr cUnused(NAME_LEN);
  CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
  // no texts for ships behind the camera
  for (pcNode = m_cShipMarks.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev) {
    CGfxLinkItem* pcItem = pcNode->GetItem();
    if (pcItem->m_bMarked) {
      if (m_cMarkPoints[pcItem->m_iPoint].z <= 0.0f)
        pcItem->m_bMarked = false;
      else if (GetShip(pcItem)->m_pcGfxObj == NULL)
        return;
    }
  }

  m_cMarkBlock.HideAll();
  unsigned int uFlags = 0u;
  CStr cText(NAME_LEN);
  int iText = 0;
  int iTimeText = 0;
  CDxTextMgr* pcTextMgr = m_pcTextMgr;
  for (pcNode = m_cShipMarks.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev) {
    CGfxLinkItem* pcItem = pcNode->GetItem();
    if (!pcItem->m_bMarked) continue;
    CGameShip* pcObject = pcItem->m_pcShip;
#if AOA_VERSION >= AOA_2_9_2
    if (!pcObject) continue;
    if (!pcObject->m_iTerrainType) continue;
    CGfxObj* pcGfxObj = pcObject->m_pcGfxObj;
    if (!pcGfxObj) continue;
#else
#line 979
    AOA_ASSERT(pcObject);
    CGfxObj* pcGfxObj = pcObject->m_pcGfxObj;
#line 982
    AOA_ASSERT(pcGfxObj);
#endif
    // half the height of the ship on the screen: the texts stand above and
    // below it
    int iHalf =
        (int)((pcGfxObj->m_sScreen.bottom - pcGfxObj->m_sScreen.top + 1) *
              HALF_SHIP_PART);
    CVector* pvPoint = &m_cMarkPoints[pcItem->m_iPoint];
    int iX = (int)pvPoint->x;
    int iY = (int)pvPoint->y;
    if (GetWindow(pcItem) >= 0) {
      int iWindow = pcItem->m_iWindow;
      if (iHalf < m_pcTgtIcon->m_arcMarks[iWindow].bottom - iY)
        iHalf = m_pcTgtIcon->m_arcMarks[iWindow].bottom - iY;
    } else if (iHalf < MARK_LEAST_HALF)
      iHalf = MARK_LEAST_HALF;
    int iDist = (int)(pcGfxObj->m_fEdgeDist / UNITS_PER_METER_F);
    int iDisposition = SlotToDisposition(pcObject->m_iDispSlot);
    SShipNameTag* pcTag = GetShipTag(pcObject->GetNetId());
    if (!pcTag) continue;
    DWORD dwRGB = g_cDispMgr.m_cInfos[iDisposition]
                      .m_asColors[DISPCOLOR_PLAIN]
                      .m_sColor.GetARGB() &
                  COLOR_RGB_MASK;
    DWORD dwColor = dwRGB;
    int iAlpha = DistToAlpha(iDist);
    dwColor |= iAlpha << ALPHA_SHIFT;

    // the name below, for a flag carrier with a sign and the time
    if (pcItem->m_bNamed) {
      DWORD dwText = pcTag->m_dwNameText;
      if (!dwText) dwText = NextText(iText, pcTextMgr);
      CPoint pt(iX, iY + iHalf);
      int iTextY = iY + iHalf;
      pcTextMgr->PlaceText(0, dwText, pcItem->m_pcShip->m_szName, dwColor,
                           TEXT_SIZE_UNUSED, &pt, false, DXTEXT_CENTER);
      if (pcObject->m_pcFlag && uFlags < MARK_MAX_FLAGS) {
        DWORD dwTeam = pcObject->GetTeam() ? pcObject->GetTeam()->m_dwTag : 1u;
        int iSpace =
            ((char)(int)pcObject->m_fECMShift <= ECMSHIFT_TIME_HIDDEN &&
             dwTeam != dwSelfTeam)
                ? 0
                : FLAG_TIME_SPACE;
        pcTextMgr->GetTextSize(dwText);
        int iBlock = m_dwMarkRects + uFlags;
        m_cMarkBlock.Show(iBlock);
        DWORD dwFlagColor = (iAlpha << ALPHA_SHIFT) | FLAG_COLOR;
        m_cMarkBlock.SetColor(iBlock, dwFlagColor);
        SRect rc;
        rc.SetPosSize(iX - iSpace - FLAG_SIGN_SIZE / 2, iTextY + FLAG_SIGN_DROP,
                      FLAG_SIGN_SIZE, FLAG_SIGN_SIZE);
        m_cMarkBlock.SetRect(iBlock, &rc);
        uFlags++;
        if (iSpace > 0) {
          dwText = NextText(iText, pcTextMgr);
          int iTime = ABS(pcObject->m_iCarryTime);
          cText.Format("- %.1fs", iTime / MS_PER_SECOND_F);
          CPoint ptTime(rc.right + FLAG_TIME_GAP, rc.top);
          pcTextMgr->PlaceText(0, dwText, cText, dwFlagColor, TEXT_SIZE_UNUSED,
                               &ptTime, false, DXTEXT_LEFT);
        }
      }
    }

    // the distance above, in meters or kilometers
    if (pcItem->m_bShowDist && iDist > MARK_NEAR_DIST) {
      if (iDist < MARK_KM_DIST)
        cText.Format("%d", iDist);
      else
        cText.Format("%.1fk", pcGfxObj->m_fEdgeDist * KM_PER_UNIT);
      DWORD dwText = pcTag->m_dwDistText;
      if (!dwText) dwText = NextText(iText, pcTextMgr, cText);
      CPoint pt(iX, iY - iHalf - MARK_DIST_RISE);
      pcTextMgr->PlaceText(0, dwText, NULL, dwColor, TEXT_SIZE_UNUSED, &pt,
                           false, DXTEXT_CENTER);
    }

    // for a target the time until they meet, to the right
    if (GetWindow(pcItem) >= 0 && pcItem->m_bShowDist) {
      float fTime = pcGfxObj->m_fTimeToMeet;
      if (fTime < MARK_MAX_TIME && fTime >= 0.0f &&
          (unsigned int)pcItem->m_iDist >
              (unsigned int)(int)pcGfxObj->m_fRadius) {
        if (fTime <= MARK_EXACT_TIME)
          cText.Format("%.1f", fTime);
        else
          cText.Format("%d", (int)fTime);
        DWORD dwText = pcTag->m_dwTimeText;
        if (!dwText) {
          if (iTimeText >= (int)m_cTimeTexts.GetCount()) {
            DWORD dwNewText;
            dwNewText = pcTextMgr->CreateText(cText, DXFONT_SMALLEST, false,
                                              MARK_TEXT_LEN);
            iTimeText = m_cTimeTexts.Add(1u, &dwNewText);
            dwText = m_cTimeTexts[iTimeText++];
          } else {
            dwText = m_cTimeTexts[iTimeText++];
            pcTextMgr->SetText(dwText, cText);
          }
        }
        CPoint pt(m_pcTgtIcon->m_arcMarks[pcItem->m_iWindow].right,
                  iY - MARK_TIME_RISE);
        pcTextMgr->PlaceText(0, dwText, NULL, dwColor, TEXT_SIZE_UNUSED, &pt,
                             true, DXTEXT_LEFT);
      }
    }
  }
}

// FUNCTION: AOA_2_8_0 0x43CBE0
// ?ExtendRange@CAOAGfx@@QAEXMM@Z
void CAOAGfx::ExtendRange(float fNear, float fFar) {
  if (fNear == 0.0f && fFar == 0.0f) return;
  if (m_afDepthRange[DEPTH_NEAREST] > fNear)
    m_afDepthRange[DEPTH_NEAREST] = fNear;
  if (m_afDepthRange[DEPTH_FARTHEST] < fFar)
    m_afDepthRange[DEPTH_FARTHEST] = fFar;
  if (m_afDepthRange[DEPTH_NEAREST] <= 0.0f ||
      m_afDepthRange[DEPTH_NEAREST] >= DEPTH_NOTHING)
    m_afDepthRange[DEPTH_NEAREST] = DEPTH_NEAR_CLIP;
  if (m_afDepthRange[DEPTH_FARTHEST] < DEPTH_LEAST_FAR)
    m_afDepthRange[DEPTH_FARTHEST] = DEPTH_LEAST_FAR;
}

// FUNCTION: AOA_2_8_0 0x43CC90
// ?Shutdown@CAOAGfx@@UAEXXZ
void CAOAGfx::Shutdown() {
  if (g_pcGunShotsMgr) g_pcGunShotsMgr->ClearNotify(m_pcShotHits);
}

// Template instantiations emitted in this obj:
// TEMPLATE: AOA_2_8_0 0x443080
// ?Add@?$CVarArray@VCGfxList@@@@QAEIIPBVCGfxList@@@Z
// CVarArray<4-byte POD>::Remove. The linker folds every such instance into this
// one.
// TEMPLATE: AOA_2_8_0 0x41EA50
// ?Remove@?$CVarArray@K@@QAEXJJ@Z
// CLinkIDList::RemoveAll (the same code for every item type, so the linker
// folds them all here).
// TEMPLATE: AOA_2_8_0 0x5293C0
// ?RemoveAll@?$CLinkIDList@VCGfxLinkItem@@I@@QAEXXZ

// the same grey for all three parts of a light
static inline void SetLightColor(CRGB_f& rsColor, float fGrey) {
  rsColor.r = fGrey;
  rsColor.g = fGrey;
  rsColor.b = fGrey;
}

// a text item that is drawn with its layer
static inline DWORD CreateLayeredText(CDxTextMgr* pcTextMgr, const char* pcText,
                                      int iFont, int iWidth) {
  return pcTextMgr->CreateText(pcText, iFont, true, iWidth);
}
// An area of a surface as the view.
inline void SetView(D3DVIEWPORT7& rsView, int iX, int iY, int iHeight,
                    int iWidth) {
  rsView.dwX = iX;
  rsView.dwY = iY;
  rsView.dwWidth = iWidth;
  rsView.dwHeight = iHeight;
  rsView.dvMinZ = 0.0f;
  rsView.dvMaxZ = 1.0f;
}

// Makes everything that needs the 3D device (original log name:
// On3dGfxInitialized).
// FUNCTION: AOA_2_8_0 0x43CCC0
// ?On3dGfxInitialized@CAOAGfx@@UAEXXZ
void CAOAGfx::On3dGfxInitialized() {
  g_cReportLog.Printf("Entering On3dGfxInitialized()");
  g_cLog.Printf("D3d Init");
  CDx7Api::On3dGfxInitialized();
  g_bHideMeshes = true;
  CDx3DSurface* pc3DSurface = &m_c3DSurface;
  pc3DSurface->SetProjection(g_fGfxFov, VIEW_NEAREST, VIEW_FARTHEST, false);
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
  // tell the parts that draw what they draw on, and how far away the screen is
  m_pcTgtIcon->SetTarget(pc3DSurface);
  m_pcGunshots->SetTarget(pc3DSurface);
  m_pcShotHits->SetTarget(pc3DSurface);
  g_pcGunShotsMgr->SetNotify(m_pcShotHits);
  m_cPredictor.SetView((float)(int)GetWidth(), (float)(int)GetHeight(),
                       pc3DSurface->GetViewDist());
  m_cDustView.SetViewDist(pc3DSurface->GetViewDist());
  m_pcProjector->SetViewDist(pc3DSurface->GetViewDist());
  m_pcStarMap->SetViewDist(pc3DSurface->GetViewDist());
  m_pcTrails->LoadTexture();
#if AOA_VERSION >= AOA_2_9_2
  CGfxSfxMgr* pcSfxMgr = m_pcSfxMgr;
  pcSfxMgr->m_fScale = UNITS_PER_METER_F;
  m_pcSfxMgr->LoadArchive("fx.aoa");
#endif
  rcRenderStates.SetDefault(D3DRENDERSTATE_AMBIENT, AMBIENT_LIGHT);

  // two lights from opposite sides, and a spotlight that goes with the ship
  CDxLight* pcLight = m_pcLightMgr->Add("SceneLight 1");
  pcLight->m_dwLightType = GFXLIGHT_DIRECTIONAL;
  pcLight->SetPos(0.0f, 0.0f, 0.0f);
  pcLight->m_sData.m_vTarget = CVector(-LIGHT_SLANT, LIGHT_SLANT, -LIGHT_SLANT);
  SetLightColor(pcLight->m_cColor, SCENE_LIGHT);
  pcLight->Apply();

  pcLight = m_pcLightMgr->Add("SceneLight 2");
  pcLight->m_dwLightType = GFXLIGHT_DIRECTIONAL;
  pcLight->SetPos(0.0f, 0.0f, 0.0f);
  pcLight->m_sData.m_vTarget = CVector(LIGHT_SLANT, -LIGHT_SLANT, LIGHT_SLANT);
  SetLightColor(pcLight->m_cColor, SCENE_LIGHT);
  pcLight->Apply();

  pcLight = m_pcLightMgr->Add("Self Spotlight");
  m_dwSpotLight = pcLight->GetIndex();
  pcLight->m_dwLightType = GFXLIGHT_SPOT;
  pcLight->SetPos(0.0f, 0.0f, 0.0f);
  pcLight->m_sData.m_vTarget = CVector(0.0f, 0.0f, 1.0f);
  SetLightColor(pcLight->m_cColor, SPOT_LIGHT);
  pcLight->m_sData.m_fInnerCone = g_fPi / SPOT_INNER_PART;
  float fOuter = g_fPi / SPOT_OUTER_PART;
  pcLight->m_sData.m_fOuterRange = SPOT_RANGE;
  pcLight->m_sAttenuation.m_fSpotFalloff = SPOT_FALLOFF;
  pcLight->m_sAttenuation.m_fConstant = SPOT_FADE;
  pcLight->m_sAttenuation.m_fLinear = SPOT_FADE;
  pcLight->m_sAttenuation.m_fQuadratic = SPOT_FADE;
  pcLight->m_sData.m_fOuterCone = fOuter;
  pcLight->Apply();

  // the arc around the middle, as a row of lines
  float fCenterX = (float)(int)(m_uWidth >> 1);
  float fCenterY = (float)(int)(m_uHeight >> 1);
  CGfxSpline* pcCurve = &m_cArcs.m_pacList[0];
  pcCurve->SetArc(fCenterX, fCenterY, ARC_WIDTH, ARC_BEND, ARC_STEPS);
  CVarArray<CVector>* pcPoints = pcCurve->Build();
  unsigned int uPoints = pcPoints->GetCount();
  CGfxList& rcLine = m_cArcLines.m_pacList[0];
  rcLine.SetupLines(false, true);
  rcLine.AddVertices(uPoints, false);
  rcLine.SetVertices(0, uPoints, pcPoints->m_pacList);
  unsigned int uIndices = uPoints * 2u - 2u;
  WORD* pwIndex = rcLine.AddIndices(uIndices, false);
  for (WORD w = 0; w < uIndices; w++) *pwIndex++ = (w >> 1) + w % 2;
  rcLine.SetAllColors(ARC_COLOR);

  // the depth buffer for drawing on textures
  g_cLog.Printf("Initializing Test FVF RHW object with 3d redner texture.");
  m_cPreRenderZBuffer.SetZBuffer(g_cDxSettings.m_sMaxTexSize.lx,
                                 g_cDxSettings.m_sMaxTexSize.ly, ZBUFFER_BITS);
  if (!m_cPreRenderZBuffer.Allocate(1u, false, false) ||
      !m_cPreRenderZBuffer.IsVideoMemory(ACTIVE_SURFACE)) {
    g_cReportLog.Printf("Unable to create texture z-buffer");
    m_cPreRenderZBuffer.Free();
  }
  ClearPicture(false);
  m_fUnusedSizePercent =
      (float)((PICTURE_LAYOUT_WIDTH - (int)m_uWidth) * FULL_PERCENT) /
      (int)m_uWidth;

  // the colors of the space dust, by brightness
  m_cMarkColors.SetGrowBy(1u);
  m_cMarkColors.SetSize(COLOR_VALUES);
  for (unsigned int uShade = 0u; uShade < COLOR_VALUES; uShade++) {
    SGfxColor sColor;
    sColor.m_ucRed = (BYTE)(uShade * DUST_RED / COLOR_MAX);
    sColor.m_ucGreen = (BYTE)(uShade * DUST_GREEN / COLOR_MAX);
    sColor.m_ucBlue = (BYTE)(uShade * DUST_BLUE / COLOR_MAX);
    if (uShade < DUST_FADE_DARK)
      sColor.m_ucAlpha = (BYTE)(uShade * DUST_ALPHA / DUST_FADE_DARK);
    else if (uShade > DUST_FADE_BRIGHT)
      sColor.m_ucAlpha =
          (BYTE)(DUST_ALPHA - (uShade - DUST_FADE_BRIGHT) * DUST_ALPHA /
                                  (COLOR_MAX - DUST_FADE_BRIGHT));
    else
      sColor.m_ucAlpha = DUST_ALPHA;
    m_cMarkColors.m_pacList[uShade] = sColor.GetARGB();
  }

  // the font and the box for warnings
#if AOA_VERSION < AOA_2_9_2
  m_pcAppFont->SetSurface(&m_cPrimary);
#endif
  m_pcAppFont->Create("Verdana", APP_FONT_HEIGHT, 0);
  m_pcWarning->Setup(pc3DSurface);
#line LINE_IN(1336, 1336, 1370)
  AOA_ASSERT(m_pcAppFont);
  // the space dust: a square for each grain, in sizes by brightness
  m_cDustView.SetWidth(m_rcClip.GetWidth());
  m_cDustView.SetHeight(m_rcClip.GetHeight());
  m_cDustView.SetInterval(DUST_INTERVAL);
  m_cDustView.SetGranularity(DUST_PER_AXIS);
  m_cDustView.SetView(g_pcWorld->GetSelf()->GetState());
  s_cSpaceDust.Setup(VERTEX_WORLD_COLOR_PICTURE);
  int iBlock = s_cSpaceDust.Add3DRects(m_cDustView.GetMaxPoints());
  unsigned int n;
  for (n = 0u; n < m_cDustView.GetMaxPoints(); n++)
    s_cSpaceDust.SetTex(iBlock + n, (const float*)&SFVFUV(0.0f, 0.0f),
                        (const float*)&SFVFUV(1.0f, 1.0f));
  for (n = 0u; n < COLOR_VALUES; n++) {
    float fSize = n * DUST_MORE_SIZE;
    fSize /= (float)COLOR_VALUES;
    fSize += DUST_LEAST_SIZE;
    m_sMarkSides.m_avRight[n].Set(fSize, 0.0f, 0.0f);
    m_sMarkSides.m_avUp[n].Set(0.0f, fSize, 0.0f);
  }
  // the stars
  m_dwStarTexture = m_pcImageMgr->Load("spikestar.tga", false, false, false);

  m_pcProjector->SetSize(pc3DSurface->m_pcTarget->GetSurfWidth(),
                         pc3DSurface->m_pcTarget->GetSurfHeight());
  m_pcProjector->SetViewer(g_pcWorld->GetSelf()->GetState());
  m_pcStarMap->SetSize(m_rcClip.GetWidth(), m_rcClip.GetHeight());
  m_pcStarMap->SetViewer(g_pcWorld->GetSelf()->GetState());
  m_pcStarMap->MakeStars();
  m_pcDxStarmap->SetTarget(pc3DSurface);
  m_pcDxStarmap->SetStars(m_pcStarMap->m_cStars);

  // the arena's background
  CGfxObj* pcGfxObj =
      (CGfxObj*)g_cResMgr.FindGfxObj(g_pcWorld->m_cBackground.Str());
  g_cLog.Printf("CAOAGfx::On3dGfxInitialized Loading [%s]",
                g_pcWorld->m_cBackground.Str());
#line LINE_IN(1380, 1380, 1414)
  AOA_ASSERT(pcGfxObj);
  CDxObj* pcDxObj = GetObjMgr()->Add("DxSpaceBkgd");
  AOA_ASSERT(pcDxObj);
  pcDxObj->SetGfxObj(pcGfxObj);
  pcDxObj->Show(false);
  pcDxObj->m_bCheckDrawn = false;

  // the mouse cursor
  m_dwCursorTexture = m_pcImageMgr->Load("Cursor1.tga", false, false, false);
  CDxTex* pcTexture = m_pcImageMgr->GetTexture(m_dwCursorTexture, NULL);
#line LINE_IN(1389, 1389, 1424)
  AOA_ASSERT(pcTexture);
  CDxSurface* pcCursorSurface = pcTexture->m_pcSurface;
  AOA_ASSERT(pcCursorSurface);
  pcCursorSurface->SetTransparencyColor(0u, 0u, -1);
  m_cCursorQuad.Setup(VERTEX_SCREEN_PICTURE);
  m_cCursorQuad.AddRect(true);
  m_rcCursor.SetPosSize(0, 0, CURSOR_SIZE);
  m_cCursorQuad.SetTexRect(0, 0, &m_rcCursor,
                           (float)(int)pcCursorSurface->m_dwSurfWidth,
                           (float)(int)pcCursorSurface->m_dwSurfHeight);

  // what always holds when textures are drawn
  DxLog(this, "Min Tex Size [%d %d] Max [%d %d]",
        pc3DSurface->m_sCaps.dwMinTextureWidth,
        pc3DSurface->m_sCaps.dwMinTextureHeight,
        pc3DSurface->m_sCaps.dwMaxTextureWidth,
        pc3DSurface->m_sCaps.dwMaxTextureHeight);
  g_cLog.Printf("Setting Texture Params.");
  m_c3DSurface.m_cStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_DITHERENABLE, TRUE);
  m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_SPECULARENABLE, FALSE);
  if (!m_bAllowNebulae) m_bNebulae = false;

  // the texts on the screen that are always there
  m_cHudTexts.SetSize(HUDTEXT_COUNT);
  m_cHudTexts[HUDTEXT_FPS] =
      CreateLayeredText(m_pcTextMgr, "199", DXFONT_LCD, 0);
  m_cHudTexts[HUDTEXT_FPS_LABEL] =
      CreateLayeredText(m_pcTextMgr, "Fps", DXFONT_LCD, 0);
  {
    CPoint ptFps(FPS_LABEL_X, m_uHeight - FPS_LABEL_UP);
    m_pcTextMgr->PlaceText(0, m_cHudTexts[HUDTEXT_FPS_LABEL], NULL,
                           HUD_TEXT_COLOR, FPS_SIZE_UNUSED, &ptFps, true,
                           DXTEXT_CENTER);
  }
#if AOA_VERSION < AOA_2_9_2
  m_cHudTexts[HUDTEXT_SHIP_NAME] = CreateLayeredText(
      m_pcTextMgr, "Ship Name", DXFONT_BANK_GOTHIC, SHIP_NAME_LEN);
  {
    CPoint ptName(m_uWidth - SHIP_NAME_RIGHT, m_uHeight - SHIP_NAME_UP);
    m_pcTextMgr->PlaceText(0, m_cHudTexts[HUDTEXT_SHIP_NAME], NULL,
                           HUD_TEXT_COLOR, SHIP_NAME_SIZE_UNUSED, &ptName, true,
                           DXTEXT_RIGHT);
  }
#endif
  m_cHudTexts[HUDTEXT_SHIELD] =
      CreateLayeredText(m_pcTextMgr, "Shield", DXFONT_BANK_GOTHIC, 0);

  // the ships' names; their other texts are made when they are needed
  CDxTextMgr* pcTextMgr = m_pcTextMgr;
  for (n = 0u; n < m_cShipTags.GetCount(); n++) {
    SShipNameTag* pcTag = &m_cShipTags[n];
    if (pcTag->m_pcMark) {
      if (pcTag->m_pcMark->m_pcShip->IsPlayer())
        pcTag->SetText(pcTextMgr->FindText(pcTag->m_pcMark->m_pcShip->m_szName,
                                           DXFONT_SMALL));
      else
        pcTag->SetText(0u);
      pcTag->ClearOtherTexts();
    }
  }

  // the marks at the players' ships
  m_cMarkBlock.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_uIconsTextureID = m_pcImageMgr->Load("iconsh1.tga", false, false, false);
#line LINE_IN(1474, 1474, 1507)
  AOA_ASSERT(m_uIconsTextureID);
  CDxTex* pcIconImg = m_pcImageMgr->GetTexture(m_uIconsTextureID, NULL);
#line LINE_IN(1477, 1477, 1510)
  AOA_ASSERT(pcIconImg);
  CSize sTex(pcIconImg->m_pcSurface->m_dwSurfWidth,
             pcIconImg->m_pcSurface->m_dwSurfHeight);
  SRect rcIcon;
  rcIcon.SetPosSize(0, 0, FLAG_ICON_SIZE);
  m_dwMarkRects = m_cMarkBlock.AddRects(MARK_MAX_FLAGS, 0);
  for (n = 0u; n < MARK_MAX_FLAGS; n++)
    m_cMarkBlock.SetTex(m_dwMarkRects + n, &rcIcon, sTex.cx, sTex.cy);
  m_cMarkBlock.HideAll();

  // the sight: an arrow above the middle, and one at each side turned towards
  // it
  {
    int iX = m_uWidth >> 1;
    int iY = m_uHeight >> 1;
    SRect rc(iX - NEEDLE_HALF_WIDTH, iY - NEEDLE_TOP, iX + NEEDLE_HALF_WIDTH,
             iY - NEEDLE_TIP);
    m_cSight.Setup(VERTEX_SCREEN_COLOR);
    m_cSight.AddVertices(RECT_CORNERS, false);
    WORD* pwIndex = m_cSight.AddIndices(INDICES_PER_RECT, false);
    *pwIndex++ = 0u;
    *pwIndex++ = 1u;
    *pwIndex++ = 2u;
    *pwIndex++ = 0u;
    *pwIndex++ = 2u;
    *pwIndex++ = 3u;
    float fX = (float)iX;
    m_cSight.SetVertexRHW(0, fX, (float)rc.bottom, 0.0f, 1.0f);
    float fTop = (float)rc.top;
    m_cSight.SetVertexRHW(1, (float)rc.left, fTop, 0.0f, 1.0f);
    m_cSight.SetVertexRHW(2, fX, fTop - NEEDLE_BULGE, 0.0f, 1.0f);
    m_cSight.SetVertexRHW(3, (float)rc.right, fTop, 0.0f, 1.0f);
    m_cSight.SetColor(0, 1, SIGHT_COLOR_TIP.GetARGB());
    m_cSight.SetColor(1, NEEDLE_END_CORNERS, SIGHT_COLOR_END.GetARGB());

    float fSideX = fX + SIGHT_SIDE_X;
    float fSideY = iY + SIGHT_SIDE_Y;
    float fHalf = (float)rc.GetWidth();
    fHalf *= 0.5f;
    fHalf *= SIGHT_SIDE_WIDTH;
    float fLength = rc.GetHeight() * SIGHT_SIDE_LENGTH;
    float fSin = (float)sin(SIGHT_ANGLE);
    float fHalfSin = fSin * fHalf;
    float fCos = (float)cos(SIGHT_ANGLE);
    float fHalfCos = fCos * fHalf;
    float fLenX = fCos * fLength;
    float fLenY = fSin * fLength;
    WORD wFirst = m_cSight.AddVertices(RECT_CORNERS, true);
    pwIndex = m_cSight.AddIndices(INDICES_PER_RECT, true);
    *pwIndex++ = wFirst;
    *pwIndex++ = wFirst + 1u;
    *pwIndex++ = wFirst + 2u;
    *pwIndex++ = wFirst;
    *pwIndex++ = wFirst + 2u;
    *pwIndex++ = wFirst + 3u;
    m_cSight.SetVertexRHW(wFirst, fSideX, fSideY, 0.0f, 1.0f);
    float fY = fLenY + fSideY;
    float fY1 = fY - fHalfCos;
    m_cSight.SetVertexRHW(wFirst + 1u, fLenX + fHalfSin + fSideX, fY1, 0.0f,
                          1.0f);
    float fY2 = fY + 1.0f;
    float fEndX = fLenX + fSideX;
    m_cSight.SetVertexRHW(wFirst + 2u, fEndX + 1.0f, fY2, 0.0f, 1.0f);
    float fY3 = fLenY + fHalfCos + fSideY;
    m_cSight.SetVertexRHW(wFirst + 3u, fEndX - fHalfSin, fY3, 0.0f, 1.0f);
    m_cSight.SetColor(wFirst, 1, SIGHT_COLOR_TIP.GetARGB());
    m_cSight.SetColor(wFirst + 1u, NEEDLE_END_CORNERS,
                      SIGHT_COLOR_END.GetARGB());

    wFirst = m_cSight.AddVertices(RECT_CORNERS, true);
    pwIndex = m_cSight.AddIndices(INDICES_PER_RECT, true);
    fSideX = fX - SIGHT_SIDE_X;
    *pwIndex++ = wFirst;
    *pwIndex++ = wFirst + 3u;
    *pwIndex++ = wFirst + 2u;
    *pwIndex++ = wFirst;
    *pwIndex++ = wFirst + 2u;
    *pwIndex++ = wFirst + 1u;
    m_cSight.SetVertexRHW(wFirst, fSideX, fSideY, 0.0f, 1.0f);
    float fEndW = fSideX - fLenX;
    m_cSight.SetVertexRHW(wFirst + 1u, fEndW - fHalfSin, fY1, 0.0f, 1.0f);
    m_cSight.SetVertexRHW(wFirst + 2u, fEndW - 1.0f, fY2, 0.0f, 1.0f);
    m_cSight.SetVertexRHW(wFirst + 3u, fEndW + fHalfSin, fY3, 0.0f, 1.0f);
    m_cSight.SetColor(wFirst, 1, SIGHT_COLOR_TIP.GetARGB());
    m_cSight.SetColor(wFirst + 1u, NEEDLE_END_CORNERS,
                      SIGHT_COLOR_END.GetARGB());
  }

  // the picture of a ship at the top right, which nothing draws
  m_cPicture.Setup(true, true, false, PICTURE_TEXTURES);
  m_cPicture.AddRect(false);
  SRect rcPicture;
  rcPicture.SetPosSize(m_uWidth - SHIP_PICTURE_RIGHT, SHIP_PICTURE_TOP,
                       SHIP_PICTURE_SIZE, SHIP_PICTURE_SIZE);
  m_cPicture.SetPosition(0, &rcPicture, 0.0f, 1.0f);
  m_cPicture.SetTexCoords(0, 0, (const float*)&SFVFUV(0.0f, 0.0f),
                          (const float*)&SFVFUV(1.0f, 1.0f));
  m_cPicture.SetAllColors(
      SGfxColor(COLOR_MAX, COLOR_MAX, COLOR_MAX, COLOR_MAX));

  // the crosshair: two meshes of an object, laid flat on the screen
  m_cCrossHair.Setup(VERTEX_SCREEN_COLOR);
  CGfxObj* pcCrossHair = (CGfxObj*)g_cResMgr.FindGfxObj("crosshair1");
  if (pcCrossHair) {
    unsigned int uIndex;
    CGfxMesh* pcMesh = pcCrossHair->FindMesh("Center");
    if (pcMesh) {
      unsigned int uVertices = pcMesh->m_cVertices.GetCount();
      WORD wFirst = m_cCrossHair.AddVertices(uVertices, true);
      WORD* pwIndex = m_cCrossHair.AddIndices(
          pcMesh->m_cFaces.GetCount() * TRIANGLE_CORNERS, true);
      float* pfPlace = m_cCrossHair.GetVertex(wFirst);
      int iSkip = m_cCrossHair.GetStride() - PLACE_FLOATS;
      float fX = (float)(int)(m_uWidth >> 1);
      float fY = (float)(int)(m_uHeight >> 1);
      for (uIndex = 0u; uIndex < uVertices; uIndex++, pfPlace += iSkip) {
        *pfPlace++ =
            pcMesh->m_cVertices.m_pacList[uIndex].m_vPos.x * CROSSHAIR_SCALE +
            fX;
        *pfPlace++ = fY - pcMesh->m_cVertices.m_pacList[uIndex].m_vPos.z *
                              CROSSHAIR_SCALE;
        *pfPlace++ = 0.0f;
        *pfPlace++ = 1.0f;
      }
      for (uIndex = 0u; uIndex < pcMesh->m_cFaces.GetCount(); uIndex++) {
        *pwIndex++ = pcMesh->m_cFaces.m_pacList[uIndex].m_awVertex[0] + wFirst;
        *pwIndex++ = pcMesh->m_cFaces.m_pacList[uIndex].m_awVertex[1] + wFirst;
        *pwIndex++ = pcMesh->m_cFaces.m_pacList[uIndex].m_awVertex[2] + wFirst;
      }
      m_cCrossHair.SetColor(wFirst, uVertices >> 1,
                            CROSSHAIR_COLOR_DARK.GetARGB());
      m_cCrossHair.SetColor(wFirst + (uVertices >> 1), uVertices >> 1,
                            CROSSHAIR_COLOR_BRIGHT.GetARGB());
    }
    // the same for its frame, in one color
    pcMesh = pcCrossHair->FindMesh("Frame");
    if (pcMesh) {
      WORD wFirst =
          m_cCrossHair.AddVertices(pcMesh->m_cVertices.GetCount(), true);
      WORD* pwIndex = m_cCrossHair.AddIndices(
          pcMesh->m_cFaces.GetCount() * TRIANGLE_CORNERS, true);
      float* pfPlace = m_cCrossHair.GetVertex(wFirst);
      int iSkip = m_cCrossHair.GetStride() - PLACE_FLOATS;
      float fX = (float)(int)(m_uWidth >> 1);
      float fY = (float)(int)(m_uHeight >> 1);
      for (uIndex = 0u; uIndex < pcMesh->m_cVertices.GetCount();
           uIndex++, pfPlace += iSkip) {
        *pfPlace++ =
            pcMesh->m_cVertices.m_pacList[uIndex].m_vPos.x * CROSSHAIR_SCALE +
            fX;
        *pfPlace++ = fY - pcMesh->m_cVertices.m_pacList[uIndex].m_vPos.z *
                              CROSSHAIR_SCALE;
        *pfPlace++ = 0.0f;
        *pfPlace++ = 1.0f;
      }
      for (uIndex = 0u; uIndex < pcMesh->m_cFaces.GetCount(); uIndex++) {
        *pwIndex++ = pcMesh->m_cFaces.m_pacList[uIndex].m_awVertex[0] + wFirst;
        *pwIndex++ = pcMesh->m_cFaces.m_pacList[uIndex].m_awVertex[1] + wFirst;
        *pwIndex++ = pcMesh->m_cFaces.m_pacList[uIndex].m_awVertex[2] + wFirst;
      }
      m_cCrossHair.SetColor(wFirst, pcMesh->m_cVertices.GetCount(),
                            CROSSHAIR_COLOR_FRAME.GetARGB());
    }
  }
  m_cWinMgr.Restore();
#if AOA_VERSION >= AOA_2_9_2
  s_cScreenFlash.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  s_cScreenFlash.AddRect(true);
  SRect rcFlash = pc3DSurface->m_pcTarget->m_rcArea;
  s_cScreenFlash.SetPosition(0, &rcFlash, 0.0f, 1.0f);
  s_cScreenFlash.SetAllColors(
      SGfxColor(COLOR_MAX, 0u, 0u, HIT_FLASH_SETUP_ALPHA));
  s_cScreenFlash.SetTexCoords(0, 0, (const float*)&SFVFUV(0.0f, 0.0f),
                              (const float*)&SFVFUV(1.0f, 1.0f));
#endif
  g_cReportLog.Printf("Exiting On3dGfxInitialized()");
}

// FUNCTION: AOA_2_8_0 0x43E240
// ?ShowCenterSight@CAOAGfx@@QAEX_N@Z
void CAOAGfx::ShowCenterSight(bool bOn) { m_bShowCenterSight = bOn; }

// FUNCTION: AOA_2_8_0 0x43E250
// ?SetBillboarding@CAOAGfx@@QAEX_N@Z
void CAOAGfx::SetBillboarding(bool bOn) {
  if (m_byBillboarding != bOn)
    m_byBillboarding = (BYTE)(g_cDxSettings.m_dwFlags >> 1) & bOn & 1u;
}

// FUNCTION: AOA_2_8_0 0x43E280
// ?ResetProjection@CAOAGfx@@QAEXXZ
void CAOAGfx::ResetProjection() {
#line LINE_IN(1697, 1697, 1741)
  AOA_ASSERT(IsActive());
  CDx3DSurface* pcSurface = &m_c3DSurface;
  pcSurface->SetProjection(g_fGfxFov, VIEW_NEAREST, VIEW_FARTHEST, false);
  m_cDustView.SetViewDist(pcSurface->GetViewDist());
  m_pcProjector->SetViewDist(pcSurface->GetViewDist());
  m_pcStarMap->SetViewDist(pcSurface->GetViewDist());
}

// a vector times a number
inline CVector ScaleVector(const D3DVECTOR& rv, float f) {
  return (const CVector&)rv * f;
}
// hands the camera's matrix to the device
inline HRESULT SetViewTransform(IDirect3DDevice7*& rpDevice,
                                D3DMATRIX* psMatrix) {
  return rpDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, psMatrix);
}

// Sets the camera for this frame, with the zoom on its way to the wanted angle
// and in the view from outside behind the ship, and updates what follows the
// camera.
// FUNCTION: AOA_2_8_0 0x43E310
// ?UpdateView@CAOAGfx@@QAEXPAUSView@CDx7Api@@@Z
void CAOAGfx::UpdateView(CDx7Api::SView* pView) {
  CPlayer* pcSelf = g_pcWorld->GetSelf();
#line LINE_IN(1749, 1749, 1793)
  AOA_ASSERT(IsActive());
  if (g_fGfxFov > s_fTargetFOV) {
    g_fGfxFov -= pView->m_dwElapsed * GFX_FOV_SPEED;
    if (g_fGfxFov < s_fTargetFOV) g_fGfxFov = s_fTargetFOV;
  } else {
    g_fGfxFov += pView->m_dwElapsed * GFX_FOV_SPEED;
    if (g_fGfxFov > s_fTargetFOV) g_fGfxFov = s_fTargetFOV;
  }
  m_c3DSurface.SetProjection(g_fGfxFov, VIEW_NEAREST, VIEW_FARTHEST, false);

#if AOA_VERSION >= AOA_2_9_2
  const CVector& rvDir = pView->GetDirAxis();
  const CVector& rvUp = pView->GetUpAxis();
  const CVector& rvRight = pView->GetRightAxis();
#endif
  CVector vPos;
  CVector vAxis;
  CVector vRight;
  const CVector& rvPos = pView->GetPos();
  vPos.x = rvPos.x;
  vPos.y = rvPos.y;
  vPos.z = rvPos.z;
  m_vCamPos = vPos;
#if AOA_VERSION >= AOA_2_9_2
  vAxis.x = rvDir.x;
  vAxis.y = rvDir.y;
  vAxis.z = rvDir.z;
#else
  vAxis.x = pView->m_cFrame.m_vDir.x;
  vAxis.y = pView->m_cFrame.m_vDir.y;
  vAxis.z = pView->m_cFrame.m_vDir.z;
#endif
  m_vCamDir = vAxis;
  if (s_bOutside) {
#if AOA_VERSION >= AOA_2_9_2
    CVector vUp = ScaleVector(rvUp, OUTSIDE_VIEW_UP);
#else
    CVector vUp = ScaleVector(pView->m_cFrame.m_vUp, OUTSIDE_VIEW_UP);
#endif
    CVector vBack = vPos - m_vCamDir * OUTSIDE_VIEW_BACK;
    CVector vCam;
    vCam.x = vUp.x + vBack.x;
    vCam.y = vUp.y + vBack.y;
    vCam.z = vUp.z + vBack.z;
    m_vCamPos = vCam;
    pcSelf->m_pcGfxObj->SetEnabled(true);
  } else
    pcSelf->m_pcGfxObj->SetEnabled(false);
#if AOA_VERSION >= AOA_2_9_2
  vRight.x = rvRight.x;
  vRight.y = rvRight.y;
  vRight.z = rvRight.z;
#else
  vRight.x = pView->m_cFrame.m_vRight.x;
  vRight.y = pView->m_cFrame.m_vRight.y;
  vRight.z = pView->m_cFrame.m_vRight.z;
#endif
  m_vCamRight = vRight;
  m_sViewMatrix = ViewMatrix(m_vCamPos, m_vCamDir, m_vCamRight, 0.0f);
  HRESULT hr = SetViewTransform(m_c3DSurface.m_piDevice, &m_sViewMatrix);
  if (hr) DxReportError(hr, "WARNING: set View Transform failed!", NULL, -1);
  m_pcSfxMgr->SetMatrix(0u, NULL);
  m_pcSfxMgr->Update(pView, true);
#if AOA_VERSION >= AOA_2_9_2
  GetMeshMgr()->ProjectBumpTextures(&rvPos, (const D3DVECTOR&)rvDir, &rvRight);
#else
  GetMeshMgr()->ProjectBumpTextures((CVector*)&rvPos, pView->m_cFrame.m_vDir,
                                    (CVector*)&pView->m_cFrame.m_vRight);
#endif
  m_pcObjMgr->OnFrame((DWORD)pView);
  for (unsigned int i = 0u; i < m_aZones.GetCount(); i++) {
    if (m_aZones[i].m_bInUse) m_aZones[i].m_cCube.Update(pView);
  }
  m_pcTrails->Update(pView);
}

// Adds a place for the picture of a ship in a target window. Builds before
// 2.9.2 also reserve room for it in a texture. NULL if there is none.
// FUNCTION: AOA_2_8_0 0x43E680
// ?AddPreRenderItem@CAOAGfx@@QAEPAUSPlacedImage@@HH@Z
SPlacedImage* CAOAGfx::AddPreRenderItem(int cx, int cy) {
#if AOA_VERSION < AOA_2_9_2
  if (!m_cPreRenderZBuffer.m_bAllocated) return NULL;
  if (!m_dwPreRenderTexture) {
    IDirectDrawSurface7* piLike =
        m_c3DSurface.m_pcTarget->GetSurface(ACTIVE_SURFACE).piDxSurface;
    CDxTex* psFrame = GetImageMgr()->AllocCompatibleTexture(
        g_cDxSettings.m_sMaxTexSize.lx, g_cDxSettings.m_sMaxTexSize.ly, piLike);
    if (psFrame && psFrame->m_pcSurface->IsVideoMemory(ACTIVE_SURFACE)) {
      DxLog(this, "Pre Render texture (%s : %d)", psFrame->GetName(),
            psFrame->GetTextureID());
      m_dwPreRenderTexture = psFrame->m_dwHandle;
    } else {
      psFrame->Free();
      DxLog(this,
            "Status (AddPreRenderItem) Unable to allocate render surface in "
            "video memory.");
      return NULL;
    }
  }
  CDxTex* psFrame = m_pcImageMgr->GetTexture(m_dwPreRenderTexture, NULL);
  if (!psFrame) return NULL;
  SDxFrameUse* psUse = psFrame->Alloc(cx, cy, 0);
  if (!psUse) {
    g_cLog.Printf(
        "Error (AddPreRenderItem) Unable to alocate item block (%d %d)", cx,
        cy);
    return NULL;
  }
#endif
  long lIndex = m_cPreRenderItems.AddNew(1u);
  g_cLog.Printf("Status (CAOAGfx::AddPreRenderItem) lIndex(%d) size(%d %d)",
                lIndex, cx, cy);
  SPlacedImage* psItem = &m_cPreRenderItems.m_pacList[lIndex];
  psItem->m_dwItemId = m_dwNextItemId++;
#if AOA_VERSION >= AOA_2_9_2
  // it gets its place in the texture later
  psItem->uTextureID = 0u;
  psItem->m_dwUseId = 0u;
#else
  psItem->uTextureID = m_dwPreRenderTexture;
  psItem->m_dwUseId = psUse->GetId();
#endif
  psItem->m_sSize.Set(cx, cy);
  psItem->m_rcPlace.SetSize(cx, cy);
  return psItem;
}

// FUNCTION: AOA_2_8_0 0x43E820
// ?GetPreRenderItem@CAOAGfx@@QAEPAUSPlacedImage@@H@Z
SPlacedImage* CAOAGfx::GetPreRenderItem(int iIndex) {
  if (iIndex >= (int)m_cPreRenderItems.m_uCount) return NULL;
  return &m_cPreRenderItems.m_pacList[iIndex];
}

// Small steps of the function below, each expanded inline there.
inline CMatrix* GetItemFrame(CGfxItemBase* pcGfxObj) {
  return &pcGfxObj->m_cNode.m_cFrame;
}
// the item whose picture a billboard shows
inline void GetBillboardItem(CDxBillboard* pcBillboard,
                             CGfxItemBase*& rpcGfxObj) {
  rpcGfxObj =
      (CGfxItemBase*)pcBillboard->GetLinkByData(CDxBillboard::ceLinkItem);
}
// like CMatrix::TransformBackAll, with each product in brackets
inline void TransformBack(CMatrix* pcMatrix, CVector* pvVecs,
                          unsigned char ucNum) {
  for (unsigned int i = 0u; i < ucNum; i++) {
    CVector& rvVec = pvVecs[i];
    float fZ = (pcMatrix->m_vDir.x * rvVec.x) + (pcMatrix->m_vDir.y * rvVec.y) +
               (pcMatrix->m_vDir.z * rvVec.z);
    float fY = (pcMatrix->m_vUp.x * rvVec.x) + (pcMatrix->m_vUp.y * rvVec.y) +
               (pcMatrix->m_vUp.z * rvVec.z);
    rvVec.x = (pcMatrix->m_vRight.x * rvVec.x) +
              (pcMatrix->m_vRight.y * rvVec.y) +
              (pcMatrix->m_vRight.z * rvVec.z);
    rvVec.y = fY;
    rvVec.z = fZ;
  }
}
// whether an object is drawn without its meshes
inline bool HidesMeshes(CDxObj* pcDxObj) { return pcDxObj->m_bHideMeshes; }
// draws an object without its meshes, or with them again
inline void SetHideMeshes(CDxObj* pcDxObj, bool bHide) {
  pcDxObj->m_bHideMeshes = bHide;
}
// remembers the texture that was drawn on last
inline void SetDrawnTex(DWORD dwHandle) { s_dwDrawnTex = dwHandle; }
// takes iX off a rectangle at the left and right, iY at the top and bottom
inline void Shrink(SRect& rrc, int iX, int iY) {
  rrc.left += iX;
  rrc.right -= iX;
  rrc.top += iY;
  rrc.bottom -= iY;
}

#define PRE_RENDER_TO_TEXTURE 0  // the items go straight into the picture

// Draws the next pre-rendered item on its texture, and then the far-away items
// that need a new picture on the textures of their billboards, until that has
// taken long enough.
// FUNCTION: AOA_2_8_0 0x43E850
// ?UpdateRenderElements@CAOAGfx@@QAEX_N@Z
void CAOAGfx::UpdateRenderElements(bool bScene) {
  CGfxItemBase* pcCamera = g_pcWorld->GetSelf()->m_pcGfxObj;
  if (!pcCamera || !g_cDxSettings.m_bBillboarding ||
      !m_cPreRenderZBuffer.m_bAllocated)
    return;
  // is there anything to draw?
  bool bItems = m_cPreRenderItems.GetCount() > 0u;
  if (m_byBillboarding) m_pcBillboardMgr->Update(pcCamera);
  if (!bItems) {
    if (!m_byBillboarding) return;
    bool bRedraw =
        m_pcBillboardMgr->GetFirst(CDxBillboardMgr::ceFindRedraw, 0u) != NULL;
    if (!bRedraw) return;
  }

  // what has to be put back at the end
  CDx3DSurface& rc3DSurface = m_c3DSurface;
  IDirect3DDevice7* piDevice = rc3DSurface.m_piDevice;
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
  float fViewDist = rc3DSurface.m_fViewDist;
  IDirectDrawSurface7* piZBuffer =
      m_cPreRenderZBuffer.GetSurface(ACTIVE_SURFACE).piDxSurface;
  IDirectDrawSurface7* piOldTarget;
  piDevice->GetRenderTarget(&piOldTarget);
  float fNear = rc3DSurface.m_fNear;
  float fFar = rc3DSurface.m_fFar;
  D3DVIEWPORT7 sOldView;
  memset(&sOldView, 0, sizeof(sOldView));
  piDevice->GetViewport(&sOldView);
  // how the pictures are drawn
  CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, TRUE);
  rcStageStates.Set(0u, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  rcStageStates.Set(0u, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
#if AOA_VERSION >= AOA_2_9_2
  // the pre-rendered items are drawn straight into the picture
  // (DrawPreRendered); a square that clears a part of a texture
  D3DMATRIX sMatrix;
  IDirectDrawSurface7* piTarget = NULL;
  CGfxList cQuad;
  cQuad.Setup(VERTEX_SCREEN_COLOR);
  cQuad.AddRect(false);
  cQuad.SetAllColors(SGfxColor(0u, 0u, 0u, 0u));
  D3DVIEWPORT7 sView = {0, 0, BILLBOARD_VIEW, BILLBOARD_VIEW, 0.0f, 1.0f};
#else
  // the texture of the pre-rendered items, and a square that clears a part of
  // it
  D3DMATRIX sMatrix;
  IDirectDrawSurface7* piTarget = NULL;
  CDxTex* pcTex = m_pcImageMgr->GetTexture(m_dwPreRenderTexture, 0);
  if (!pcTex) return;
  int iTexWidth = pcTex->m_pcSurface->m_dwSurfWidth;
  int iTexHeight = pcTex->m_pcSurface->m_dwSurfHeight;
  D3DVIEWPORT7 sView = {0, 0, iTexWidth, iTexHeight, 0.0f, 1.0f};
  CGfxList cQuad;
  cQuad.Setup(VERTEX_SCREEN_COLOR);
  cQuad.AddRect(false);
  cQuad.SetAllColors(SGfxColor(0u, 0u, 0u, 0u));
#endif

  // one pre-rendered item in each frame, in turn
#if AOA_VERSION >= AOA_2_9_2
  // Switched off here. It leaves no code, but the order of the operands further
  // down shows that a text of about this size was still compiled; its words
  // can't be known. This is the older build's with the item's corners and view
  // added as for the billboards.
  if (PRE_RENDER_TO_TEXTURE && m_cPreRenderItems.GetCount()) {
    CDxTex* pcTex = m_pcImageMgr->GetTexture(m_dwPreRenderTexture, 0);
    int iTexWidth = pcTex->m_pcSurface->m_dwSurfWidth;
    int iTexHeight = pcTex->m_pcSurface->m_dwSurfHeight;
#else
  if (m_cPreRenderItems.GetCount()) {
#endif
    piTarget = pcTex->m_pcSurface->GetSurface(ACTIVE_SURFACE).piDxSurface;
    if (!piTarget) {
      g_cLog.Printf("Error (UpdateRenderElements) render target is NULL.");
#if AOA_VERSION >= AOA_2_9_2
      goto Done;
#else
      return;
#endif
    }
    HRESULT hr = piTarget->AddAttachedSurface(piZBuffer);
    if (FAILED(hr)) {
#line 2019
      DxReportError(
          hr, "Error (AoAGfx) Unable to attach Z-Buffer to render texture",
          __FILE__, __LINE__);
#if AOA_VERSION >= AOA_2_9_2
      goto Done;
#else
      return;
#endif
    }
    rc3DSurface.SetProjection(MATRIX_PI / PICTURE_VIEW_PART, PICTURE_NEAREST,
                              PICTURE_FARTHEST, false);
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, FALSE);
    hr = piDevice->SetRenderTarget(piTarget, 0u);
    if (FAILED(hr))
#line 2030
      DxReportError(hr,
                    "Error (UpdateRenderElements) Unable set texture surface "
                    "as device render target",
                    __FILE__, __LINE__);
    if (bScene) piDevice->BeginScene();
#if AOA_VERSION >= AOA_2_9_2
    unsigned int uItem = g_cFrameStats.m_dwTime % m_cPreRenderItems.GetCount();
#else
    static unsigned int s_uNextItem = 0u;  // 0x5E2F70
    unsigned int uItem = s_uNextItem++ % m_cPreRenderItems.GetCount();
#endif
    SPlacedImage* psItem = &m_cPreRenderItems[uItem];
    CGfxItemBase* pcItem = psItem->m_pcItem;
    if (pcItem) {
#line 2048
      AOA_ASSERT(pcTex->GetTextureID() == psItem->uTextureID);
      // clear the item's part of the texture
      const SRect& rcArea = pcTex->GetUse(psItem->m_dwUseId)->GetArea();
      int iWidth = rcArea.GetWidth();
      int iHeight = rcArea.GetHeight();
      CGfxList& rcList = m_acLists[uItem];
      rcList.SetPosition(0, &psItem->m_rcPlace, 0.0f, 1.0f);
      rcList.SetTexRect(0, 0, &rcArea, (float)iTexWidth, (float)iTexHeight);
      sView.dwX = rcArea.left;
      sView.dwY = rcArea.top;
      sView.dwWidth = iWidth;
      sView.dwHeight = iHeight;
      piDevice->SetViewport(&sView);
      rc3DSurface.SetSize(iWidth, iHeight, true);
      SRect rcClear = rcArea;
#if AOA_VERSION >= AOA_2_9_2
      CVector avCorners[BILLBOARD_CORNERS];
      for (int i = 0; i < BILLBOARD_CORNERS; i++)
        avCorners[i] = pcItem->GetPos();
      GetItemFrame(pcItem)->TransformAll(avCorners, BILLBOARD_CORNERS);
      TransformBack((CMatrix*)&psItem->m_sMatrix, avCorners, BILLBOARD_CORNERS);
      sMatrix = ViewMatrix(
          CVector(pcCamera->GetPos().x, pcCamera->GetPos().y,
                  pcCamera->GetPos().z),
          CVector(pcItem->GetPos().x, pcItem->GetPos().y, pcItem->GetPos().z),
          CVector(0.0f, 1.0f, 0.0f), 0.0f);
      SRect rcTex = rcArea;
      rcTex.Offset(iWidth >> 1, iHeight >> 1);
      rcClear.Offset(-rcArea.left, -rcArea.top);
      Shrink(rcClear, 1, 1);
#endif
      cQuad.SetPosition(0, &rcClear, ALMOST_FARTHEST, 1.0f);
      m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
      m_c3DSurface.m_cStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_DISABLE);
      cQuad.Draw(piDevice, 0u);
      m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
      // draw the item with all its meshes
      piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &psItem->m_sMatrix);
      CDxObj* pcDxObj =
          (CDxObj*)pcItem->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
      if (pcDxObj) {
        bool bCheckDrawn = pcDxObj->m_bCheckDrawn;
        bool bHideMeshes = HidesMeshes(pcDxObj);
        SetHideMeshes(pcDxObj, false);
        pcDxObj->SetCheckDrawn(false);
        pcDxObj->Draw(piDevice, (CGfxObj*)pcItem, 0u);
        pcDxObj->SetCheckDrawn(bCheckDrawn);
        SetHideMeshes(pcDxObj, bHideMeshes);
      } else
        g_cLog.Printf(
            "Error (Texture Render) Unable to find DxObj for (%s:%d).",
            pcItem->m_cName.Str(), pcItem->m_cLinks.GetCount());
    }
    m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
  }

  // the billboards that need a new picture
  if (m_byBillboarding) {
    CDxBillboard* pcBillboard =
        m_pcBillboardMgr->GetFirst(CDxBillboardMgr::ceFindRedraw, 0u);
    if (pcBillboard) {
#if AOA_VERSION >= AOA_2_9_2
      cQuad.SetAllColors(SGfxColor(0u, 0u, 0u, 0u));
#else
      cQuad.SetAllColors(SGfxColor(0u, 0u, 0u, COLOR_MAX));
#endif
      CSimpleVarArray<CVector> cCorners;
      cCorners.SetSize(BILLBOARD_CORNERS);
      CSimpleVarArray<CVector> cScreen;
      cScreen.SetSize(BILLBOARD_CORNERS);
      CSimpleVarArray<CVector> cUnused;
      cUnused.SetSize(BILLBOARD_CORNERS);
      unsigned int uDrawn = 0u;
      DWORD dwStart = g_pcTime->Now();
      for (; pcBillboard; pcBillboard = m_pcBillboardMgr->GetNext()) {
        CGfxItemBase* pcGfxObj;
        GetBillboardItem(pcBillboard, pcGfxObj);
#line LINE_IN(2138, 2138, 2186)
        AOA_ASSERT(pcGfxObj);
        float fDist = pcGfxObj->m_fDist;
        float fRadius = pcGfxObj->m_fRadius;
        // the corners of the box around the item, as the camera sees them
        pcGfxObj->m_cBox.GetCorners(cCorners);
        GetItemFrame(pcGfxObj)->TransformAll(cCorners.GetList(),
                                             BILLBOARD_CORNERS);
        TransformBack(&pcBillboard->m_cMatrix, cCorners.m_pacList,
                      BILLBOARD_CORNERS);
        for (int i = 0; i < BILLBOARD_CORNERS; i++) {
          const CVector& rvCorner = cCorners.m_pacList[i];
          float fScale = fViewDist / (rvCorner.z + fDist);
          cScreen[i].x = rvCorner.x * fScale;
          cScreen[i].y = -(rvCorner.y * fScale);
        }
        // the rectangle around the corners; the picture is as large to both
        // sides of its middle
        float fMinX, fMaxX, fMinY, fMaxY;
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
        fMaxX = fMinX = cScreen[0].x;
        fMaxY = fMinY = cScreen[0].y;
#else
        fMaxX = fMinX = cScreen.m_pacList[0].x;
        fMaxY = fMinY = cScreen.m_pacList[0].y;
#endif
        float fMax = max(fMinX, fMinY);
        for (int j = 0; j < BILLBOARD_CORNERS; j++) {
          float fX = cScreen.m_pacList[j].x;
          if (fMinX > fX) fMinX = fX;
          if (fMaxX < fX) fMaxX = fX;
          float fY = cScreen[j].y;
          if (fMinY > fY) fMinY = fY;
          if (fMaxY < fY) fMaxY = fY;
          if (fMaxX > fMax) fMax = fMaxX;
          if (ABS(fMinX) > fMax) fMax = ABS(fMinX);
          if (fMaxY > fMax) fMax = fMaxY;
          if (ABS(fMinY) > fMax) fMax = ABS(fMinY);
        }
        SRect rcItem;
        rcItem.SetPosSize((int)(fMinX - 0.5f), (int)(fMinY - 0.5f),
                          (int)(fMaxX - fMinX + 0.5f),
                          (int)(fMaxY - fMinY + 0.5f));
        int iHalfWidth = max(ABS(rcItem.right), ABS(rcItem.left));
        int iHalfHeight = max(ABS(rcItem.top), ABS(rcItem.bottom));
        int iWidth = iHalfWidth * 2 + 2;
        int iHeight = iHalfHeight * 2 + 2;
        if (iWidth && iHeight) {
          // a place of that size in a texture; if the texture is another one
          // than before, draw on it from here on
          pcBillboard->Resize(iWidth, iHeight, 0);
          CDxTex* pcTex = pcBillboard->GetFrame(0u);
#line LINE_IN(2202, 2202, 2250)
          AOA_ASSERT(pcTex);
          if (piTarget !=
              pcTex->m_pcSurface->GetSurface(ACTIVE_SURFACE).piDxSurface) {
            HRESULT hr;
            if (piTarget) {
              if (bScene) piDevice->EndScene();
              hr = piTarget->DeleteAttachedSurface(0u, piZBuffer);
              if (FAILED(hr)) {
#line LINE_IN(2211, 2211, 2259)
                DxReportError(hr,
                              "Error (AoAGfx) Unable to delete attached "
                              "Z-Buffer from render texture",
                              __FILE__, __LINE__);
                goto Done;
              }
            }
            piTarget =
                pcTex->m_pcSurface->GetSurface(ACTIVE_SURFACE).piDxSurface;
            hr = piTarget->AddAttachedSurface(piZBuffer);
            if (FAILED(hr)) {
              DxReportError(
                  hr,
                  "Error (AoAGfx) Unable to attach Z-Buffer to render texture",
                  __FILE__, __LINE__);
              goto Done;
            }
            hr = piDevice->SetRenderTarget(piTarget, 0u);
            if (FAILED(hr))
#line LINE_IN(2232, 2232, 2280)
              DxReportError(hr,
                            "Error (UpdateRenderElements) Unable set texture "
                            "surface as device render target",
                            __FILE__, __LINE__);
            if (bScene) piDevice->BeginScene();
          }
          // clear the place
          const SRect& rcFrame = *pcBillboard->GetFrameRect(0u);
          pcBillboard->GetTextureRect(0u);
          SRect rcArea = rcFrame;
          sView.dwX = rcArea.left;
          sView.dwY = rcArea.top;
          sView.dwWidth = rcArea.GetWidth();
          sView.dwHeight = rcArea.GetHeight();
          sView.dvMinZ = 0.0f;
          sView.dvMaxZ = 1.0f;
          HRESULT hr = piDevice->SetViewport(&sView);
          if (FAILED(hr))
#line LINE_IN(2264, 2264, 2312)
            DxReportError(
                hr, "Error (UpdateRenderElements) Unable set viewport texture",
                __FILE__, __LINE__);
          SRect rcClear = rcFrame;
          m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
          m_c3DSurface.m_cStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_DISABLE);
          cQuad.SetPosition(0, &rcClear, ALMOST_FARTHEST, 1.0f);
          cQuad.Draw(piDevice, 0u);
          m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_ZFUNC,
                                           D3DCMP_LESSEQUAL);
          // a view that just holds the item, from the camera's place
          int iY = (rcArea.GetHeight() - iHeight + 2) >> 1;
          int iX = (rcArea.GetWidth() - iWidth + 2) >> 1;
          Shrink(rcArea, iX, iY);
          SetView(sView, rcArea.left, rcArea.top, rcArea.GetHeight(),
                  rcArea.GetWidth());
          piDevice->SetViewport(&sView);
          float fFov =
              (float)(atan((float)(sView.dwWidth >> 1) / fViewDist) * 2.0);
          rc3DSurface.SetSize(rcArea.GetWidth(), rcArea.GetHeight(), false);
          float fEdge = pcGfxObj->m_fEdgeDist;
          rc3DSurface.SetProjection(fFov, fEdge - fRadius, fRadius + fDist,
                                    false);
          SRect rcTex = rcItem;
          rcTex.Offset(rcArea.left + (rcArea.GetWidth() >> 1),
                       rcArea.top + (rcArea.GetHeight() >> 1));
          sMatrix = ViewMatrix(
              CVector(pcCamera->GetPos().x, pcCamera->GetPos().y,
                      pcCamera->GetPos().z),
              CVector(-pcBillboard->m_vDir.x, -pcBillboard->m_vDir.y,
                      -pcBillboard->m_vDir.z),
              CVector(pcBillboard->m_vRight.x, pcBillboard->m_vRight.y,
                      pcBillboard->m_vRight.z),
              0.0f);
          SetViewTransform(piDevice, &sMatrix);
          // draw the item; from now on its billboard stands for it
          CDxObj* pcDxObj =
              (CDxObj*)pcGfxObj->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
#line LINE_IN(2321, 2321, 2369)
          AOA_ASSERT(pcDxObj);
          pcDxObj->SetCheckDrawn(false);
          SetHideMeshes(pcDxObj, false);
          pcDxObj->Draw(piDevice, (CGfxObj*)pcGfxObj, NULL);
          pcDxObj->m_bCheckDrawn = true;
          pcDxObj->m_bHideMeshes = true;
          if (!s_bLockDrawnTex) SetDrawnTex(pcTex->m_dwHandle);
          pcBillboard->m_bRedraw = false;
          uDrawn++;
          pcBillboard->SetArea(&rcItem, fViewDist, &rcTex);
          // the rest has to wait for the next frame when this took too long
          DWORD dwElapsed = g_pcTime->Now() - dwStart;
          bool bEnd = uDrawn > REDRAWS_AT_LEAST && dwElapsed > REDRAW_TIME;
          if (bEnd) break;
        }
      }
    }
  }
Done:
  HRESULT hr;
  // back to the screen
  if (piTarget) {
    if (bScene) piDevice->EndScene();
    hr = piTarget->DeleteAttachedSurface(0u, piZBuffer);
    if (hr)
#line LINE_IN(2363, 2363, 2411)
      DxReportError(hr,
                    "Error (AoAGfx) Unable to delete attached Z-Buffer from "
                    "render texture",
                    __FILE__, __LINE__);
  }
  hr = piDevice->SetRenderTarget(piOldTarget, 0u);
  if (FAILED(hr))
    g_cLog.Printf(
        "ERROR: failed to re-attach backbuffer to render device. (%s)",
        DxErrorString(hr));
  piDevice->SetViewport(&sOldView);
  rc3DSurface.SetSize(rc3DSurface.m_pcTarget->m_dwSurfWidth,
                      rc3DSurface.m_pcTarget->m_dwSurfHeight, false);
  rc3DSurface.SetProjection(g_fGfxFov, fNear, fFar, false);
}

// Compiler-generated members emitted in this obj:
// SYNTHETIC: AOA_2_8_0 0x43A9C0
// ??_GCAOAGfx@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x43A9E0
// ??1CAoAGfxBase@@UAE@XZ
// SYNTHETIC: AOA_2_8_0 0x43A9F0
// ??_GCAoAGfxBase@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x43A120
// ??1CDxFVFBlock@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x43A960
// ??1CGfxList@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4417C0
// ??1?$CVarArray@VCGfxUnusedElem@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4417F0
// ??1?$CVarArray@VCGfxZone@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x441840
// ??1?$CVarArray@USPlacedImage@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x441880
// ??1?$CVarArray@VCGfxSpline@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x4418C0
// ??1?$CVarArray@VCGfxList@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x441C10
// ?Remove@?$CVarArray@G@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x441CE0
// ?Remove@?$CVarArray@VCVector@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4424E0
// ?Remove@?$CVarArray@USPlacedImage@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x442F70
// ?Remove@?$CVarArray@VCGfxList@@@@QAEXJJ@Z

// FUNCTION: AOA_2_8_0 0x43FAA0
// ??0CVector@@QAE@ABU_D3DVECTOR@@@Z
// In 2.9.2 the exe has the copy of this file:
// FUNCTION: AOA_2_9_2 0x43B5A0
// ?GetLengthSq@CVector@@QBEMXZ
INLINE_FROM_2_9_2 CVector::CVector(const D3DVECTOR& rvVec) : D3DVECTOR(rvVec) {}

// Clears the picture and the z buffer, or with bZOnly only the latter.
// FUNCTION: AOA_2_8_0 0x43FAC0
// ?ClearPicture@CAOAGfx@@QAEX_N@Z
void CAOAGfx::ClearPicture(bool bZOnly) {
  D3DRECT sRect;
  sRect.x1 = 0;
  sRect.y1 = 0;
  sRect.x2 = m_uWidth;
  sRect.y2 = m_uHeight;
  if (bZOnly) {
    HRESULT hr = m_c3DSurface.m_piDevice->Clear(1u, &sRect, D3DCLEAR_ZBUFFER,
                                                0u, 1.0f, 0u);
    if (hr) DxReportError(hr, "Z-Clear", NULL, -1);
    return;
  }
  HRESULT hr = m_c3DSurface.m_piDevice->Clear(
      1u, &sRect, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0u, 1.0f, 0u);
  if (hr == E_NOTIMPL) {
    m_cPrimary.FillArea(1);
    CDxSurface* pcZBuffer = m_c3DSurface.m_pcZBuffer;
    DDBLTFX sBltFx;
    memset(&sBltFx, 0, sizeof(sBltFx));
    sBltFx.dwSize = sizeof(sBltFx);
    sBltFx.dwFillDepth = FARTHEST_DEPTH;
    hr = pcZBuffer->GetSurface(ACTIVE_SURFACE)
             .piDxSurface->Blt(NULL, NULL, NULL, DDBLT_DEPTHFILL, &sBltFx);
    if (hr)
#line LINE_IN(2417, 2417, 2465)
      DxReportError(hr, "(Background) Unable to clear texture Z-buffer",
                    __FILE__, __LINE__);
  } else if (hr)
    DxReportError(hr, "No Bk Clear", NULL, -1);
}

// FUNCTION: AOA_2_8_0 0x43FC00
// ?DrawBackground@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawBackground(bool bScene) {
  if (!m_bActive) return;
  IDirect3DDevice7* piDev = m_c3DSurface.m_piDevice;
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
#line LINE_IN(2443, 2443, 2491)
  AOA_ASSERT(piDev);
  rcRenderStates.Set(D3DRENDERSTATE_SHADEMODE, D3DSHADE_FLAT);
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
  piDev->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
  D3DMATRIX sWorld;
  sWorld = TranslateMatrix(m_vCamPos.x, m_vCamPos.y, m_vCamPos.z);
  piDev->SetTransform(D3DTRANSFORMSTATE_WORLD, &sWorld);
  CDxObj* pcDxObj = GetObjMgr()->Find("DxSpaceBkgd");
#line LINE_IN(2454, 2454, 2502)
  AOA_ASSERT(pcDxObj);
  pcDxObj->m_bCheckDrawn = false;
  pcDxObj->m_bUseMatrix = false;
  pcDxObj->m_bHideMeshes = false;
  if (bScene) piDev->BeginScene();
  pcDxObj->Draw(piDev, NULL, 0u);
  if (bScene) piDev->EndScene();
  rcRenderStates.Set(D3DRENDERSTATE_SHADEMODE, D3DSHADE_GOURAUD);
}

#if AOA_VERSION >= AOA_2_9_2
// Takes another model for the background.
// FUNCTION: AOA_2_9_2 0x43C820
// ?SwitchToNewNebulae@CAOAGfx@@QAEXPBD@Z
void CAOAGfx::SwitchToNewNebulae(const char* pcName) {
  g_cLog.Printf("CAOAGfx::SwitchToNewNebulae new Nebulae [%s]", pcName);
  CGfxObj* pcGfxObj = (CGfxObj*)g_cResMgr.FindGfxObj(pcName);
  if (pcGfxObj == NULL) {
    g_cLog.Printf("CAOAGfx::SwitchToNewNebulae new Nebulae not found [%s]",
                  pcName);
    return;
  }
  CDxObj* pcDxObj = GetObjMgr()->Find("DxSpaceBkgd");
  if (pcDxObj) GetObjMgr()->Remove(pcDxObj);
  pcDxObj = GetObjMgr()->Add("DxSpaceBkgd");
  if (pcDxObj == NULL) {
    g_cLog.Printf("CAOAGfx::SwitchToNewNebulae could not create obj");
    return;
  }
  pcDxObj->SetGfxObj(pcGfxObj);
  pcDxObj->Show(false);
  pcDxObj->m_bCheckDrawn = false;
}
#endif

// Draws the space dust near the camera, which gets darker with the distance,
// and the map of stars behind it.
// FUNCTION: AOA_2_8_0 0x43FDB0
// ?DrawStars@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawStars(bool bScene) {
  CVector vCenter;
  unsigned int uPoints = 0u;
  m_cUnusedList.Empty();
  float fViewDist = m_c3DSurface.GetViewDist();
  m_cDustView.SetViewDist(fViewDist);
  s_cSpaceDust.HideAll();
  if (m_bShowGrid && m_cDustView.m_cPoints.m_uCount > 0u) {
    CVector* pacPoint = m_cDustView.FindPoints();
#line LINE_IN(2493, 2493, 2573)
    AOA_ASSERT(pacPoint);
    uPoints = m_cDustView.m_uPoints;
    int iHalf = (int)(sqrt((double)(DWORD)(m_cDustView.m_lSize *
                                           m_cDustView.m_lSize * 2)) +
                      0.5) >>
                1;
    int iFar = (int)(iHalf * DUST_FAR_PART);
    for (unsigned int i = 0u; i < uPoints; i++) {
      int iDist = (int)pacPoint[i].z;
      if (iDist > iFar) iDist = iFar;
      int iColor = COLOR_MAX - iDist * COLOR_MAX / iFar;
      vCenter.Set(pacPoint[i].x, pacPoint[i].y, fViewDist);
      s_cSpaceDust.Show(i + 1u);
      s_cSpaceDust.Set3DRect(i + 1u, &vCenter, &m_sMarkSides.m_avRight[iColor],
                             &m_sMarkSides.m_avUp[iColor]);
      s_cSpaceDust.SetColor(i + 1u, m_cMarkColors[iColor]);
    }
  }

  m_pcImageMgr->UnbindAll();
  D3DMATRIX sIdentity = IdentityMatrix();
  IDirect3DDevice7* piDevice = m_c3DSurface.m_piDevice;
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
  CMatrix cWorld;
  cWorld.PutPos(m_vCamPos);
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)&cWorld);
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
  if (bScene) piDevice->BeginScene();
  CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
  rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
#line LINE_IN(2546, 2546, 2626)
  AOA_ASSERT(m_pcDxStarmap);
  if (m_bShowStars) m_pcDxStarmap->Draw(piDevice);
  rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, FALSE);
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &sIdentity);
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sIdentity);
  m_pcImageMgr->SetCurrentTexture(m_dwStarTexture, NULL, 0);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  rcStageStates.SetModulate(0u);
  if (uPoints > 0u) s_cSpaceDust.Draw(piDevice);
  if (bScene) piDevice->EndScene();
  rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
}

// Draws the arena over the stars: first everything with depth, then what is
// transparent, then the marks, texts and shots.
// FUNCTION: AOA_2_8_0 0x440110
// ?DrawSceneObjects@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawSceneObjects(bool bScene) {
  if (!m_bActive) return;
  m_pcObjMgr->RemoveUnused();
  D3DMATRIX sIdentity = IdentityMatrix();
  CGfxObj* pcGfxObj = g_pcWorld->GetSelf()->m_pcGfxObj;
  if (!pcGfxObj) return;

  // the light that the own ship carries
  CDxLight* pcLight = m_pcLightMgr->Find(m_dwSpotLight);
#line LINE_IN(2596, 2596, 2676)
  AOA_ASSERT(pcLight);
  CFrame* pcFrame = pcGfxObj->m_cNode.GetMatrix();
  CVector vDir(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z);
  CVector vPos;
  vPos.SetDiff((const CVector&)pcGfxObj->m_cNode.m_cFrame.m_vPos,
               vDir * SPOT_BACK);
  pcLight->SetPos(&vPos);
  pcLight->m_sData.m_vTarget = vDir;
  pcLight->Apply();

  IDirect3DDevice7* piDevice = m_c3DSurface.m_piDevice;
  CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
  if (bScene) piDevice->BeginScene();
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
  rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
  // what is far away, without the depth buffer
  if (m_byBillboarding) {
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sIdentity);
    m_pcBillboardMgr->Draw(piDevice);
  }
  // the objects
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, TRUE);
  m_c3DSurface.SetClip(m_afDepthRange[DEPTH_NEAREST],
                       m_afDepthRange[DEPTH_FARTHEST]);
  m_pcMeshMgr->Draw(piDevice);
#if AOA_VERSION >= AOA_2_9_2
  m_cQuadBlocks->UpdateAndRender(piDevice);
#else
  m_cQuadBlocks.UpdateAndRender(piDevice);
#endif
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sIdentity);
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
  rcStageStates.Reset(0u);
  rcStageStates.Reset(1u);
  rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
  // what one can see through: zones, smoke, trails
  DrawZones();
  rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
  m_pcSfxMgr->Draw(piDevice, false);
  m_c3DSurface.SetClip(VIEW_NEAREST, TRAILS_FARTHEST);
  m_pcTrails->Draw(piDevice);
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &sIdentity);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
  rcStageStates.Set(0u, D3DTSS_ADDRESS, D3DTADDRESS_CLAMP);
  // marks and texts, hits and shots
  if (m_bShowTgtIcon) m_pcTgtIcon->Draw(piDevice);
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &m_sViewMatrix);
  if (m_bShowTexts) m_pcTextMgr->Draw(piDevice);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  m_pcImageMgr->SetCurrentTexture(m_uIconsTextureID, NULL, 0);
  m_cMarkBlock.Draw(piDevice);
  m_pcShotHits->Draw(piDevice);
  m_pcGunshots->Draw(piDevice);
  // back to what the others expect
  rcStageStates.Set(0u, D3DTSS_ADDRESS, D3DTADDRESS_WRAP);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
  if (bScene) piDevice->EndScene();
}

// The z of a mark, which FindShipAt and GetPickedShip subtract from itself.
static inline float MarkDepth(const CVector& rv) { return rv.z; }

// The ship whose mark lies nearest to a point of the screen, NULL if none is
// near enough.
// FUNCTION: AOA_2_8_0 0x440470
// ?FindShipAt@CAOAGfx@@QAEPAVCGameShip@@HH@Z
CGameShip* CAOAGfx::FindShipAt(int iX, int iY) {
  CGameShip* pcBest = NULL;
  float fBest = FAR_AWAY;
  float fPenalty = 0.0f;
  for (CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode =
           m_cShipMarks.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CGfxLinkItem* pcItem = pcNode->m_pcItem;
    if (pcItem->m_bInView) {
      CGameShip* pcShip = pcItem->m_pcShip;
      float fRadius = m_c3DSurface.GetViewDist() *
                      pcShip->m_pcGfxObj->m_fRadius /
                      (pcShip->m_pcGfxObj->m_fDist + PICK_DIST_LEAST);
      if (fRadius < PICK_LEAST_RADIUS) fRadius = PICK_LEAST_RADIUS;
      const CVector& rvPoint = m_cMarkPoints.m_pacList[pcItem->m_iPoint];
      CVector vDiff;
      vDiff.x = rvPoint.x - iX;
      vDiff.y = rvPoint.y - iY;
      vDiff.z = rvPoint.z - MarkDepth(m_cMarkPoints[pcItem->m_iPoint]);
      float fDist = vDiff.GetLength();
      if (fDist + fPenalty < fBest && fDist < fRadius) {
        pcBest = pcShip;
        fBest = fDist;
        fPenalty += 1.0f;
      }
    }
  }
  return pcBest;
}

// A ship's system that is near the middle of the picture.
struct SSystemHit {
  CGameShip* m_pcShip;      // +0x00
  CShipSystem* m_pcSystem;  // +0x04
  float m_fDist;            // +0x08 in pixels
};

// Finds the ship nearest to the middle of the screen. The guns of a capital
// ship count one by one, and if one of them is the nearest it becomes the
// system aimed at.
// FUNCTION: AOA_2_8_0 0x440570
// ?GetPickedShip@CAOAGfx@@QAEPAVCGameShip@@XZ
CGameShip* CAOAGfx::GetPickedShip() {
  CGameShip* pcBest = NULL;
  s_pcPicked = g_pcWorld->m_pcTargets->GetFocusShip();
  unsigned int uX = m_uWidth / 2u;
  float fCenterX = (float)uX;
  unsigned int uY = m_uHeight / 2u;
  float fCenterY = (float)uY;
  float fBest = FAR_AWAY;
  CSimpleVarArray<SSystemHit> cHits;
  cHits.m_uGrowBy = SYSTEM_HITS_GROW_BY;
  float fPenalty = 0.0f;
  for (CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode =
           m_cShipMarks.m_pcFirstNode;
       pcNode; pcNode = pcNode->m_pcNext) {
    CGfxLinkItem* pcItem = pcNode->m_pcItem;
    CGameShip* pcShip = pcItem->m_pcShip;
    if (!pcItem->m_bInView) continue;
    CSceneObj* pcSystems = pcShip->m_pcSceneObj;
    float fRadius = pcShip->m_pcGfxObj->m_fSize;
    // of a large ship, each gun near the middle
    if (pcSystems && pcSystems->m_iObjClass == OBJCLASS_CAPSHIP) {
      float fViewDist = m_c3DSurface.GetViewDist();
      for (CShipSystem* pcSystem = pcSystems->Get(ceSystemGun); pcSystem;
           pcSystem = pcSystems->GetNext()) {
        CGfxItemBase* pcGfx = GetGfxLink(pcSystem);
        if (pcGfx) {
          const CVector& rvWorld = *(CVector*)pcGfx->GetWorldPos();
          CVector vPos;
          vPos.x = rvWorld.x - m_cView.GetPos().x;
          vPos.y = rvWorld.y - m_cView.GetPos().y;
          vPos.z = rvWorld.z - m_cView.GetPos().z;
          m_cView.m_cFrame.TransformBack(&vPos, false);
          float fX = vPos.x;
          float fY = vPos.y;
          if (vPos.z > 0.0f) {
            float fScale = fViewDist / vPos.z;
            vPos.x = fX * fScale;
            vPos.y = fY * fScale;
            float fDist = (float)sqrt(vPos.x * vPos.x + vPos.y * vPos.y);
            if (fDist < PICK_SYSTEM_DIST) {
              SSystemHit& rsHit = cHits.AddNewItem(NULL);
              rsHit.m_fDist = fDist;
              rsHit.m_pcShip = pcShip;
              rsHit.m_pcSystem = pcSystem;
            }
          }
        }
      }
    } else {
      // any other ship as a whole: the nearest to the middle
      if (fRadius < PICK_NEXT_RADIUS) fRadius = PICK_NEXT_RADIUS;
#if AOA_VERSION >= AOA_2_9_2  // the same, worded otherwise
      const CVector& rvPoint = m_cMarkPoints[pcItem->m_iPoint];
#else
      const CVector& rvPoint = m_cMarkPoints.m_pacList[pcItem->m_iPoint];
#endif
      CVector vDiff;
      vDiff.x = rvPoint.x - fCenterX;
      vDiff.y = rvPoint.y - fCenterY;
      vDiff.z = rvPoint.z - MarkDepth(m_cMarkPoints[pcItem->m_iPoint]);
      float fLen = vDiff.GetLength();
      float fDist = fLen - fRadius;
      if (fDist + fPenalty < fBest && fLen < PICK_MOST_DIST) {
        pcBest = pcShip;
        fBest = fDist;
        fPenalty += 1.0f;
      }
    }
  }

  // is one of the guns nearer?
  CShipSystem* pcBestSystem = NULL;
  for (unsigned int i = 0u; i < cHits.GetCount(); i++) {
    float fLen = cHits[i].m_fDist;
    float fDist = fLen - PICK_NEXT_RADIUS;
    if (fDist + fPenalty < fBest && fLen < PICK_MOST_DIST) {
      fBest = fDist;
      pcBest = cHits[i].m_pcShip;
      pcBestSystem = cHits[i].m_pcSystem;
      fPenalty += 1.0f;
    }
  }
  if (pcBestSystem)
    g_pcWorld->m_pcTargets->GetWindow(g_pcWorld->m_pcTargets->GetCurWindow())
        ->Select(pcBestSystem);
  s_pcPicked = pcBest;
  return pcBest;
}

// Draws what lies flat on the screen: the bar of the shields, the sight, the
// heat of the guns and the windows.
// FUNCTION: AOA_2_8_0 0x440930
// ?DrawHud@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawHud(bool bScene) {
  if (!m_bShowHud) return;
#if AOA_VERSION >= AOA_2_9_2
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
  CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
  IDirect3DDevice7* piDevice = m_c3DSurface.m_piDevice;
  if (bScene) piDevice->BeginScene();
#endif

  // the bar of the shields
  CPlayer* pcSelf = g_pcWorld->GetSelf();
  CShipSystem* pcShield = pcSelf->m_pcSceneObj->FindByName("Shield");
  float fMax = pcShield ? pcShield->m_fMax : NO_SHIELD_MAX;
  SRect rc;
  rc.SetPosSize(m_uWidth / 2u, m_uHeight - SHIELD_BAR_HEIGHT, SHIELD_BAR_WIDTH,
                SHIELD_BAR_HEIGHT);
  rc.Offset(-(rc.GetWidth() / 2), 0);
  rc.Inflate(SHIELD_BAR_FRAME);
  int iRight = rc.right;
  int iWidth = pcSelf->GetShields() * (iRight - rc.left + 1) / (int)fMax;
  rc.right += iWidth - (iRight - rc.left + 1);
  m_cShieldBar.SetPosition(0, &rc, 0.0f, 1.0f);
  m_cShieldBar.SetAllColors(m_sShieldColor);

#if AOA_VERSION < AOA_2_9_2
  IDirect3DDevice7* piDevice = m_c3DSurface.m_piDevice;
#endif
  D3DMATRIX sIdentity = IdentityMatrix();
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &sIdentity);
  piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &sIdentity);
#if AOA_VERSION < AOA_2_9_2
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
#endif
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_ZWRITEENABLE, FALSE);
#if AOA_VERSION < AOA_2_9_2
  CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
  if (bScene) piDevice->BeginScene();
#endif
  rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
  rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
  rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  rcStageStates.Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
  rcStageStates.Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  m_cShieldBar.Draw(piDevice, 0u);

  if (m_bShowReticle) {
    if (m_dwReticle == RETICLE_DOT) {
      if (s_bCenterDot) {
        rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
        rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
        rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
        rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
        rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
        rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
        m_pcImageMgr->UnbindAll();
        m_cSight.Draw(piDevice, 0u);
      }
      if (!g_pcWorld->GetSelf()->m_bChaseTarget &&
          g_pcWorld->GetSelf()->m_bEnabled)
        m_pcWarning->Draw(piDevice);
    } else if (m_dwReticle == RETICLE_CROSSHAIR) {
      rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_NONE);
      rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
      rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
      rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
      rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE2X);
      rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
      rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
      rcStageStates.Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
      rcStageStates.Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
      m_pcImageMgr->UnbindAll();
      m_cCrossHair.Draw(piDevice, (DWORD)-1);
      rcRenderStates.Set(D3DRENDERSTATE_CULLMODE, D3DCULL_CCW);
    }
  }
#if AOA_VERSION >= AOA_2_9_2
  DrawPreRendered(false);
#endif
  if (m_bShowHud) m_pcGunHeatDisplay->DrawGauges(piDevice);
  m_cWinMgr.Update();
  m_cWinMgr.Draw();
#if AOA_VERSION >= AOA_2_9_2
  // the picture turns red for a moment when the shields have lost something
  float fShield;
  pcSelf->m_pcSceneObj->GetLevelPercent(&fShield, 0);
  if (s_iLastShield > fShield) s_iHitTime = HIT_FLASH_TIME;
  if (s_iHitTime > 0) {
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
    rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_DISABLE);
    m_pcImageMgr->UnbindAll();
    s_cScreenFlash.SetAllColors(
        SGfxColor(255u, 0u, 0u, s_iHitTime * HIT_FLASH_ALPHA / HIT_FLASH_TIME));
    s_cScreenFlash.Draw(piDevice, (DWORD)-1);
    s_iHitTime -= m_cView.m_dwElapsed;
  }
  s_iLastShield = (int)fShield;
#endif
  if (bScene) piDevice->EndScene();
}

// Draws the ships in the target windows' 3D views, from 2.9.2 on straight into
// their place on the screen, before that they stand ready in a texture that is
// put there.
// FUNCTION: AOA_2_8_0 0x440C60
// ?DrawPreRendered@CAOAGfx@@QAEX_N@Z
void CAOAGfx::DrawPreRendered(bool bScene) {
  if (m_cPreRenderItems.GetCount() == 0u) return;
#if AOA_VERSION >= AOA_2_9_2
  IDirect3DDevice7* piDevice = m_c3DSurface.m_piDevice;
  if (bScene) piDevice->BeginScene();
  // what has to be put back at the end
  CDx3DSurface& rc3DSurface = m_c3DSurface;
  float fFov = m_c3DSurface.m_fFov;
  float fNear = m_c3DSurface.m_fNear;
  float fFar = rc3DSurface.m_fFar;
  D3DVIEWPORT7 sOldView;
  memset(&sOldView, 0, sizeof(sOldView));
  piDevice->GetViewport(&sOldView);
  D3DVIEWPORT7 sView;
  sView.dwX = 0u;
  sView.dwY = 0u;
  sView.dvMinZ = 0.0f;
  sView.dvMaxZ = 1.0f;
  // a square that clears an item's place
  CGfxList cQuad;
  cQuad.Setup(VERTEX_SCREEN_COLOR);
  cQuad.AddRect(false);
  cQuad.SetAllColors(SGfxColor(0u, 0u, 0u, 0u));
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
  CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
  rc3DSurface.SetProjection(MATRIX_PI / PICTURE_VIEW_PART, PICTURE_NEAREST,
                            PICTURE_FARTHEST, false);
  rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, FALSE);
  for (unsigned int i = 0u; i < m_cPreRenderItems.GetCount(); i++) {
    SPlacedImage* psItem = &m_cPreRenderItems[i];
    CGfxItemBase* pcItem = psItem->m_pcItem;
    if (pcItem) {
      int iWidth = psItem->m_rcPlace.GetWidth();
      int iHeight = psItem->m_rcPlace.GetHeight();
      sView.dwX = psItem->m_rcPlace.left;
      sView.dwY = psItem->m_rcPlace.top;
      sView.dwWidth = iWidth;
      sView.dwHeight = iHeight;
      piDevice->SetViewport(&sView);
      rc3DSurface.SetSize(iWidth, iHeight, true);
      SRect rcClear = psItem->m_rcPlace;
      rcRenderStates.Set(D3DRENDERSTATE_ALPHATESTENABLE, FALSE);
      rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
      rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
      rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
      cQuad.SetPosition(0, &rcClear, ALMOST_FARTHEST, 1.0f);
      rcRenderStates.Set(D3DRENDERSTATE_ZFUNC, D3DCMP_ALWAYS);
      rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_DISABLE);
      cQuad.Draw(piDevice, 0u);
      rcRenderStates.Set(D3DRENDERSTATE_ZFUNC, D3DCMP_LESSEQUAL);
      rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
      // draw the item with all its meshes
      piDevice->SetTransform(D3DTRANSFORMSTATE_VIEW, &psItem->m_sMatrix);
      CDxObj* pcDxObj =
          (CDxObj*)pcItem->GetLinkByData(CGfxItemBase::ceLinkDxMesh);
      if (pcDxObj) {
        bool bCheckDrawn = pcDxObj->m_bCheckDrawn;
        bool bHideMeshes = HidesMeshes(pcDxObj);
        SetHideMeshes(pcDxObj, false);
        pcDxObj->SetCheckDrawn(false);
        pcDxObj->Draw(piDevice, (CGfxObj*)pcItem, 0u);
        pcDxObj->SetCheckDrawn(bCheckDrawn);
        SetHideMeshes(pcDxObj, bHideMeshes);
      } else
        g_cLog.Printf(
            "Error (Texture Render) Unable to find DxObj for (%s:%d).",
            pcItem->m_cName.Str(), pcItem->m_cLinks.GetCount());
    }
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
  }
  piDevice->SetViewport(&sOldView);
  rc3DSurface.SetSize(rc3DSurface.m_pcTarget->m_dwSurfWidth,
                      rc3DSurface.m_pcTarget->m_dwSurfHeight, false);
  rc3DSurface.SetProjection(fFov, fNear, fFar, false);
  if (bScene) piDevice->EndScene();
#else
  IDirect3DDevice7* piDevice = m_c3DSurface.m_piDevice;
  if (bScene) piDevice->BeginScene();
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  if (m_c3DSurface.m_sCaps.dpcTriCaps.dwDestBlendCaps &
      D3DPBLENDCAPS_INVSRCCOLOR)
    rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCCOLOR);
  else
    rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
  rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
  rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  rcStageStates.Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG2);
  rcStageStates.Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
  m_pcImageMgr->SetCurrentTexture(m_dwPreRenderTexture, NULL, 0);
  for (unsigned int i = 0u; i < m_cPreRenderItems.GetCount(); i++) {
    if (m_cPreRenderItems[i].m_pcItem) m_acLists[i].Draw(piDevice, 0u);
  }
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
  if (bScene) piDevice->EndScene();
#endif
}

// Draws the mouse pointer, larger on screens wider than PICTURE_LAYOUT_WIDTH.
// At the right and lower edge of the screen it is not drawn.
// FUNCTION: AOA_2_8_0 0x440D90
// ?DrawCursor@CAOAGfx@@QAEXHH_N@Z
void CAOAGfx::DrawCursor(int x, int y, bool bScene) {
  x--;
  y--;
  SRect rc = m_rcCursor;
  rc.Offset(x, y);
  if ((int)m_uWidth > PICTURE_LAYOUT_WIDTH) {
    int iGrow = (rc.GetWidth() * (int)m_uWidth + PICTURE_LAYOUT_WIDTH / 2) /
                    PICTURE_LAYOUT_WIDTH -
                rc.GetWidth();
    rc.right += iGrow;
    rc.bottom += iGrow;
  }
  if (rc.right > m_rcClip.right || rc.bottom > m_rcClip.bottom) return;
  CDxTex* psFrame = GetImageMgr()->GetTexture(m_dwCursorTexture, NULL);
  if (!psFrame) return;
  CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
  CDxRenderStates& rcRenderStates = m_c3DSurface.m_cRenderStates;
  IDirect3DDevice7* piDevice = m_c3DSurface.m_piDevice;
  rcRenderStates.Set(D3DRENDERSTATE_COLORKEYENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, FALSE);
  rcStageStates.Set(0u, D3DTSS_MINFILTER, D3DTFN_LINEAR);
  rcStageStates.Set(0u, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
  rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
  rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  rcStageStates.Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
  rcStageStates.Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  if (bScene) piDevice->BeginScene();
  psFrame->Select(0u);
  m_cCursorQuad.SetPosition(0, &rc, 0.0f, 1.0f);
  m_cCursorQuad.Draw(piDevice, 0u);
  if (bScene) piDevice->EndScene();
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_COLORKEYENABLE, FALSE);
  rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, D3DZB_TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
}

// FUNCTION: AOA_2_8_0 0x440F60
// ?ShowFps@CAOAGfx@@QAEXKKH@Z
void CAOAGfx::ShowFps(DWORD dwPlayTime, DWORD dwFrames, int iFps) {
  static int s_iLast = 0;  // 0x5E2F74
  if (!m_bActive || s_iLast == iFps) return;
  s_iLast = iFps;
  POINT pt;
  pt.y = m_uHeight - FPS_UP;
  pt.x = FPS_LABEL_X;
  m_pcTextMgr->PlaceNumber(0, m_cHudTexts[HUDTEXT_FPS], iFps, FPS_COLOR,
                           TEXT_SIZE_UNUSED, &pt, false, DXTEXT_CENTER);
}

// FUNCTION: AOA_2_8_0 0x440FD0
// ?AddShipGfxObj@CAOAGfx@@QAEXPAVCSceneObj@@PAVCGfxObj@@@Z
void CAOAGfx::AddShipGfxObj(CSceneObj* pcSystems, CGfxObj* pcGfxObj) {
  if (pcGfxObj->m_fRadius > BILLBOARD_RADIUS) m_pcBillboardMgr->Add(pcGfxObj);
  if (pcSystems->m_iObjClass == OBJCLASS_CAPSHIP) {
    CDxCapShipMesh* pcMesh = new CDxCapShipMesh;
    m_pcObjMgr->Add(pcMesh);
    pcMesh->SetShip(pcSystems, pcGfxObj);
  } else
    m_pcObjMgr->AddRef(pcGfxObj, false);
  m_pcMeshMgr->SortByTexture();
}

// Adds a safe zone, unless there is one with the same box.
// FUNCTION: AOA_2_8_0 0x441090
// ?AddZone@CAOAGfx@@QAEXPBVCGfxBox@@@Z
void CAOAGfx::AddZone(const CGfxBox* pcBox) {
  if (!m_bActive) return;
  for (unsigned int i = 0u; i < m_aZones.GetCount(); i++) {
    const CVector& rvMin = m_aZones[i].m_cBox.m_vMin;
    const CVector& rvMax = m_aZones[i].m_cBox.m_vMax;
    if (rvMin.x == pcBox->m_vMin.x && rvMin.y == pcBox->m_vMin.y &&
        rvMin.z == pcBox->m_vMin.z && rvMax.x == pcBox->m_vMax.x &&
        rvMax.y == pcBox->m_vMax.y && rvMax.z == pcBox->m_vMax.z)
      return;
  }

  CGfxZone& rcZone = m_aZones[m_aZones.AddNew(1u)];
  rcZone.m_cBox = *pcBox;
  rcZone.m_bInUse = true;
  if ((BYTE)g_cLoginInfo.m_sFlags.m_bSimpleSafeZone) {
    rcZone.m_bFrame = true;
    rcZone.m_cFrame.SetBox(&rcZone.m_cBox, SAFE_ZONE_COLOR);
    rcZone.m_cCube.InitSimple(&rcZone.m_cBox);
    rcZone.m_cCube.LoadTexture();
  } else {
    rcZone.m_bFrame = false;
    rcZone.m_cCube.InitWavy(&rcZone.m_cBox);
    rcZone.m_cCube.LoadTexture();
  }
  m_bZones = true;
}

// Draws the safe zones, as wavy cubes or as plain frames.
// FUNCTION: AOA_2_8_0 0x4411F0
// ?DrawZones@CAOAGfx@@QAEXXZ
void CAOAGfx::DrawZones() {
  if (!m_bZones || !m_bShowZones) return;

  m_pcImageMgr->UnbindAll();
  IDirect3DDevice7* piDevice = m_c3DSurface.m_piDevice;
  piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &IdentityMatrix());
  CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
  if ((BYTE)g_cLoginInfo.m_sFlags.m_bSimpleSafeZone) {
    rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  } else {
    rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
    rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  }
  rcStageStates.Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
  rcStageStates.Set(0u, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
  for (unsigned int i = 0u; i < m_aZones.GetCount(); i++) {
    m_pcImageMgr->UnbindAll();
    CGfxZone& rcZone = m_aZones[i];
    if (rcZone.m_bInUse) {
      if (rcZone.m_bFrame)
        rcZone.m_cFrame.Draw(piDevice, false);
      else
        rcZone.m_cCube.Draw(piDevice);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x441A90
// ?GetMeshMgr@CDx7Api@@QAEPAVCDxMeshMgr@@XZ

#define TGA_TOP_ROW_FIRST 0x20u  // m_byFlags
#define RGB555_RED_GREEN 0x7FE0u
#define RGB555_BLUE 0x1Fu
#define TGA_TRUE_COLOR 2u  // SShotTgaHeader::m_byImageType

// The start of the TGA file that a screenshot becomes. Not TgaReader.hpp's
// STgaHeader: the map fields are cut differently, and the function stores its
// own size in one of them.
struct SShotTgaHeader  // 0x12 bytes
{
  BYTE m_byIdLength;   // +0x00
  BYTE m_byColorMap;   // +0x01
  BYTE m_byImageType;  // +0x02 TGA_TRUE_COLOR
  WORD m_wMapStart;    // +0x04
  BYTE m_byMapLength;  // +0x06
  BYTE m_byMapBits;    // +0x07
  WORD m_wX;           // +0x08
  WORD m_wY;           // +0x0A
  WORD m_wWidth;       // +0x0C
  WORD m_wHeight;      // +0x0E
  BYTE m_byBits;       // +0x10
  BYTE m_byFlags;      // +0x11 0x20: from the top
};

// a 5-6-5 pixel as 5-5-5
inline WORD To555(WORD wPixel) {
  return ((wPixel >> 1) & RGB555_RED_GREEN) | (wPixel & RGB555_BLUE);
}

// Writes the screen to a TGA file. The copy made for it goes the wrong
// way, see below.
// FUNCTION: AOA_2_8_0 0x441300
// ?CaptureScreenImage@CAOAGfx@@QAEXPBD@Z
void CAOAGfx::CaptureScreenImage(const char* pcFile) {
  CDxSurface* pcScreen = &m_cPrimary;
  CDxSurface cImage;
  DWORD dwHeight = pcScreen->m_dwSurfHeight;
  DWORD dwWidth = pcScreen->m_dwSurfWidth;
  IDirectDrawSurface7* piLike =
      pcScreen->GetSurface(ACTIVE_SURFACE).piDxSurface;
  if (!cImage.CreateLike(piLike, dwWidth, dwHeight, false, true)) {
    g_cLog.Printf(
        "(Error::CaptureScreenImage) unable to create screen compatible "
        "surface.");
    return;
  }
  // (this copies the new, empty surface onto the screen, not the other way)
  DDBLTFX sBltFx;
  memset(&sBltFx, 0, sizeof(sBltFx));
  sBltFx.dwSize = sizeof(sBltFx);
  IDirectDrawSurface7* piImage = cImage.m_cSurfaceList[0u].piDxSurface;
  IDirectDrawSurface7* piScreen = pcScreen->m_cSurfaceList[0u].piDxSurface;
  HRESULT hr = piScreen->Blt(NULL, piImage, NULL, 0u, &sBltFx);
  if (FAILED(hr)) {
    g_cLog.Printf(
        "(Error::CaptureScreenImage) unable to blt screen contents HRESULT(%s)",
        DxErrorString(hr));
    return;
  }

  // a TGA file: the header, then the pixels as they are in memory
  SShotTgaHeader sHeader;
  sHeader.m_byIdLength = 0u;
  sHeader.m_byColorMap = 0u;
  sHeader.m_byImageType = TGA_TRUE_COLOR;
  sHeader.m_wMapStart = sizeof(sHeader);
  sHeader.m_byMapLength = 0u;
  sHeader.m_byMapBits = 0u;
  sHeader.m_wX = 0u;
  sHeader.m_wY = 0u;
  sHeader.m_wWidth = (WORD)pcScreen->GetSurfWidth();
  sHeader.m_wHeight = (WORD)pcScreen->GetSurfHeight();
  unsigned int uBits = m_sRows.m_uBitCount;
  sHeader.m_byBits = (BYTE)uBits;
  sHeader.m_byFlags = TGA_TOP_ROW_FIRST;
  CDataFile cFile(pcFile, FILE_BINARY | FILE_WRITE);
  if (!cFile.m_bLoaded) {
    g_cLog.Printf(
        "(Error::CaptureScreenImage) unable to create output file(%s).",
        pcFile);
    return;
  }
  char* pcPixels = (char*)pcScreen->Lock(true, -1, NULL);
  if (!pcPixels) {
    g_cLog.Printf("(Error::CaptureScreenImage) unable to lock surface.");
    return;
  }
  long lPitch = pcScreen->GetSurface(ACTIVE_SURFACE).sDDSD.lPitch;
  if (lPitch != sHeader.m_wWidth * (sHeader.m_byBits / BITS_PER_BYTE)) {
    // row by row
    cFile.Write((const char*)&sHeader, sizeof(sHeader));
    if (pcScreen->GetSurface(ACTIVE_SURFACE).m_dwBitCounts == BITCOUNTS_565) {
      int iRow = sHeader.m_wWidth * (sHeader.m_byBits / BITS_PER_BYTE);
      int iSkip = (pcScreen->GetSurface(ACTIVE_SURFACE).sDDSD.lPitch - iRow) /
                  sizeof(WORD);
      std::vector<WORD> cRow(sHeader.m_wWidth);
      WORD* pwPixels = (WORD*)pcPixels;
      for (unsigned int y = 0u; y < sHeader.m_wHeight; y++) {
        for (unsigned int x = 0u; x < sHeader.m_wWidth; x++)
          cRow[x] = To555(*pwPixels++);
        pwPixels += iSkip;
        cFile.Write((const char*)&cRow[0u], iRow);
      }
    } else {
      int iRow = sHeader.m_wWidth * (sHeader.m_byBits / BITS_PER_BYTE);
      const char* pcRow = pcPixels;
      for (unsigned int y = 0u; y < sHeader.m_wHeight; y++) {
        cFile.Write(pcRow, iRow);
        pcRow += pcScreen->GetSurface(ACTIVE_SURFACE).sDDSD.lPitch;
      }
    }
  } else {
    cFile.Write((const char*)&sHeader, sizeof(sHeader));
    // the rows stand without gaps: all at once
    unsigned int uFormat = pcScreen->GetBitCounts();
    unsigned int uBytes = pcScreen->m_uBytesPerPixel;
    if (uFormat == BITCOUNTS_565) {
      WORD* pwPixels = (WORD*)pcPixels;
      unsigned int uPixels =
          sHeader.m_wHeight * sHeader.m_wWidth * uBytes / sizeof(WORD);
      std::vector<WORD> cPixels(uPixels);
#if AOA_VERSION >= AOA_2_8_2
      pwPixels = (WORD*)pcPixels;
      for (unsigned int i = 0u; i < uPixels; i++)
        cPixels[i] = To555(*pwPixels++);
#else
      // (every pixel gets the first one's color)
      for (unsigned int i = 0u; i < uPixels; i++) cPixels[i] = To555(*pwPixels);
#endif
      cFile.Write((const char*)&cPixels[0u], uPixels * sizeof(WORD));
    } else
      cFile.Write(pcPixels, sHeader.m_wHeight * sHeader.m_wWidth * uBytes);
  }
  cFile.Close();
  pcScreen->Unlock(-1, NULL);
}
// SYNTHETIC: AOA_2_8_0 0x4170B0
// ??_ECMeshStageStates@@QAEPAXI@Z

// only in 2.9.2 at a place of their own
// TEMPLATE: AOA_2_9_2 0x43EE80
// ?Remove@?$CVarArray@VCGfxZone@@@@QAEXJJ@Z
// FUNCTION: AOA_2_9_2 0x4405B0
// ??1CDxRoundBox@@QAE@XZ
// TEMPLATE: AOA_2_9_2 0x440610
// ??4?$CVarArray@H@@QAEAAV0@ABV0@@Z
