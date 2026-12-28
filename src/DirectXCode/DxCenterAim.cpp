#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxCenterAim.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\DirectXCode\\DxCenterAim.cpp"
#endif
// The sight in the middle of the screen (DirectXCode\DxCenterAim.cpp).
#include "DxCenterAim.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"

// of a texture; in the picture the lit parts lie that far to the right
#define AIM_SIZE 128
#define AIM_WIDTH 128
#define AIM_HEIGHT 80
// where the 16 rows of the missile lock begin in the picture
#define LOCK_TOP 128
#define LOCK_WIDTH 50
#define LOCK_HEIGHT 8
#define PICTURE_SCREEN 800  // the pictures are made for a screen of this width
#define NEAR_MISSILE 8000u
#define FAR_MISSILE 25000u
// left, top, width and height of the lights in the picture, two in front and
// two behind
#define MISSILE_LEFT_RECT 0, 8, 34, 42
#define MISSILE_RIGHT_RECT 94, 8, 34, 42
#define MISSILE_BACK_RIGHT_RECT 72, 51, 47, 29
#define MISSILE_BACK_LEFT_RECT 9, 51, 47, 29
#define SHIP_TOP_LEFT_RECT 43, 26, 14, 14
#define SHIP_TOP_RIGHT_RECT 71, 26, 14, 14
#define SHIP_BOTTOM_LEFT_RECT 43, 40, 14, 14
#define SHIP_BOTTOM_RIGHT_RECT 71, 40, 14, 14
#define LOCK_TEXT_COLOR 0xFFFF0000u
#define LOCK_RISE 5  // of the lock's text over the aim's lower edge
#define LOCK_STEPS_MASK 15
#define SLOW_BLINK 3u  // for far missiles
#define BLINK_SHIFT 7  // a light's time runs in steps of 128 ms

// GLOBAL: AOA_2_8_0 0x6077CC
int g_iMissileLock = 0;  // how far the missile lock is, 0 to 15

// GLOBAL: AOA_2_8_0 0x5DD5A0
static int s_iLockShown = -1;

// a rectangle's width, with both edges
static inline int Width(const SRect& rc) { return rc.right - rc.left + 1; }
// and its height
static inline int Height(const SRect& rc) { return rc.bottom - rc.top + 1; }

// FUNCTION: AOA_2_8_0 0x522B70
// ??0CDxCenterAim@@QAE@XZ
CDxCenterAim::CDxCenterAim() { m_pc3D = NULL; }

// SYNTHETIC: AOA_2_8_0 0x522C50
// ??_GCDxCenterAim@@UAEPAXI@Z

// Puts the sight in the middle of the screen, and finds the places of the
// lights that warn of missiles and of ships in range.
// FUNCTION: AOA_2_8_0 0x522C70
// ??1CDxCenterAim@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x522E00
// ?Setup@CDxCenterAim@@QAEXPAVCDx3DSurface@@@Z
void CDxCenterAim::Setup(CDx3DSurface* pc3D) {
  m_pc3D = pc3D;

  // a texture to draw on, and the picture that its parts come from
  g_cLog.Printf("(CDxCenterAim) creating texture...");
  SetFormat(ALPHA_COLOR_BITS, FULL_ALPHA_BITS);
  g_pcGfx->GetImageMgr()->AddTex(this, AIM_SIZE, AIM_SIZE, ALPHA_COLOR_BITS,
                                 true);
  CDxSurface* pcTextureSurface = GetFrame(0u)->m_pcSurface;
#line 43
  AOA_ASSERT(pcTextureSurface);

  IDirectDrawSurface7* piSurface = pcTextureSurface->GetSurface(0).piDxSurface;
  m_dwImage =
      g_pcGfx->GetImageMgr()->LoadPlainImage("CenterAim.tga", false, piSurface);
  CDxSurface* pcImageSurface =
      g_pcGfx->GetImageMgr()->GetSurface(m_dwImage, NULL);
#line 49
  AOA_ASSERT(pcImageSurface);

  SRect rcImage(0, 0, AIM_WIDTH - 1, AIM_HEIGHT - 1);
  SRect rcBlock = *GetFrameRect(0u);
  g_cLog.Printf(
      "(CDxCenterAim) TextureID(%s:%d) BlockID(%d) BlockRect(%d %d %d %d) "
      "ExtentSize(%d %d)",
      GetTexName(), GetTexID(), GetBlockID(), rcBlock.left, rcBlock.top,
      rcBlock.right, rcBlock.bottom, Width(*GetTextureRect(0u)),
      Height(*GetTextureRect(0u)));
  rcBlock.right = rcBlock.left + (AIM_WIDTH - 1);
  rcBlock.bottom = rcBlock.top + (AIM_HEIGHT - 1);

  g_cLog.Printf("(CDxCenterAim) initializing texture...");
  pcImageSurface->Blit(pcTextureSurface, &CPoint(rcBlock.left, rcBlock.top),
                       &rcImage);

  // in the middle of the screen, as large as the screen allows
  int iScreenWidth = pc3D->m_pcTarget->m_dwSurfWidth;
  int iScreenHeight = pc3D->m_pcTarget->m_dwSurfHeight;
  int iWidth = rcBlock.GetWidth() * iScreenWidth / PICTURE_SCREEN;
  int iHeight = rcBlock.GetHeight() * iScreenWidth / PICTURE_SCREEN;
  SRect rcScreen;
  rcScreen.SetPosSize((iScreenWidth - iWidth) >> 1,
                      (iScreenHeight - iHeight) >> 1, iWidth, iHeight);
  m_cAimMesh.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_cAimMesh.AddRect(true);
  m_cAimMesh.SetPosition(0, &rcScreen, 0.0f, 1.0f);
  const SRect& rcArea = pcTextureSurface->m_rcArea;
  m_cAimMesh.SetTexRect(0, 0, &rcBlock, (float)rcArea.GetWidth(),
                        (float)rcArea.GetHeight());
  m_cAimMesh.SetColor(0, RECT_CORNERS, COLOR_WHITE);

  // the parts that light up: where in the picture, and where they go
  m_asMissiles[0].m_rcLit.SetPosSize(MISSILE_LEFT_RECT);
  m_asMissiles[1].m_rcLit.SetPosSize(MISSILE_RIGHT_RECT);
  m_asMissiles[2].m_rcLit.SetPosSize(MISSILE_BACK_RIGHT_RECT);
  m_asMissiles[3].m_rcLit.SetPosSize(MISSILE_BACK_LEFT_RECT);
  m_asShips[0].m_rcLit.SetPosSize(SHIP_TOP_LEFT_RECT);
  m_asShips[1].m_rcLit.SetPosSize(SHIP_TOP_RIGHT_RECT);
  m_asShips[2].m_rcLit.SetPosSize(SHIP_BOTTOM_LEFT_RECT);
  m_asShips[3].m_rcLit.SetPosSize(SHIP_BOTTOM_RIGHT_RECT);
  for (int i = 0; i < MAX_WARNINGS; i++) {
    SetPoint(m_asMissiles[i].m_ptDest,
             m_asMissiles[i].m_rcLit.left + rcBlock.left,
             m_asMissiles[i].m_rcLit.top + rcBlock.top);
    SetPoint(m_asShips[i].m_ptDest, m_asShips[i].m_rcLit.left + rcBlock.left,
             m_asShips[i].m_rcLit.top + rcBlock.top);
    m_asMissiles[i].m_rcLit.Offset(AIM_SIZE, 0);
    m_asShips[i].m_rcLit.Offset(AIM_SIZE, 0);
  }

  // the same for the warning that a missile has locked on, below it
  g_cLog.Printf("(CDxCenterAim) initializing missile lock texture...");
  m_cLockTexView.SetFormat(ALPHA_COLOR_BITS, FULL_ALPHA_BITS);
  g_pcGfx->GetImageMgr()->AddTex(&m_cLockTexView, AIM_SIZE, AIM_SIZE,
                                 ALPHA_COLOR_BITS, true);
#line 110
  AOA_ASSERT(m_cLockTexView.GetTexRef());
  pcTextureSurface = m_cLockTexView.GetFrame(0u)->m_pcSurface;
  AOA_ASSERT(pcTextureSurface);
  rcBlock = *m_cLockTexView.GetFrameRect(0u);
  g_cLog.Printf(
      "(CDxCenterAim) TextureID(%d) BlockID(%d) BlockRect(%d %d %d %d) "
      "ExtentSize(%d %d)",
      m_cLockTexView.GetTexID(), m_cLockTexView.GetBlockID(), rcBlock.left,
      rcBlock.top, rcBlock.right, rcBlock.bottom,
      Width(*m_cLockTexView.GetTextureRect(0u)),
      Height(*m_cLockTexView.GetTextureRect(0u)));
  rcBlock.right = rcBlock.left + (LOCK_WIDTH - 1);
  rcBlock.bottom = rcBlock.top + (LOCK_HEIGHT - 1);
  POINT& rptLock = m_ptLock;
  rptLock.x = rcBlock.left;
  rptLock.y = rcBlock.top;
  SRect& rrcLock = m_rcLock;
  rrcLock.left = 0;
  rrcLock.top = LOCK_TOP;
  rrcLock.right = rcBlock.right - rcBlock.left;
  rrcLock.bottom = rcBlock.bottom - rcBlock.top + LOCK_TOP;
  pcImageSurface->Blit(pcTextureSurface, &rptLock, &rrcLock);

  g_cLog.Printf("(CDxCenterAim) initializing missile lock mesh...");
  m_cLockMesh.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  int iVertex = m_cLockMesh.AddRect(true);
  int iBelow = (iHeight >> 1) - LOCK_RISE;
  iWidth = rcBlock.GetWidth() * iScreenWidth / PICTURE_SCREEN;
  iHeight = rcBlock.GetHeight() * iScreenWidth / PICTURE_SCREEN;
  rcScreen.SetPosSize((iScreenWidth - iWidth) >> 1,
                      ((iScreenHeight - iHeight) >> 1) + iBelow, iWidth,
                      iHeight);
  m_cLockMesh.SetPosition(iVertex, &rcScreen, 0.0f, 1.0f);
  m_cLockMesh.SetTexRect(0, 0, &rcBlock, (float)rcArea.GetWidth(),
                         (float)rcArea.GetHeight());
  m_cLockMesh.SetColor(iVertex, RECT_CORNERS, LOCK_TEXT_COLOR);
  g_cLog.Printf("(CDxCenterAim) done...");
}

// FUNCTION: AOA_2_8_0 0x523570
// ?OnRestore@CDxCenterAim@@UAEXXZ
void CDxCenterAim::OnRestore() {
  CDxSurface* pcTextureSurface = GetFrame(0u)->m_pcSurface;
#line 146
  AOA_ASSERT(pcTextureSurface);
  CDxSurface* pcImageSurface =
      g_pcGfx->GetImageMgr()->GetSurface(m_dwImage, NULL);
  AOA_ASSERT(pcImageSurface);

  SRect rcImage;
  rcImage.Set(0, 0, AIM_WIDTH - 1, AIM_HEIGHT - 1);
  SRect rcBlock = *GetFrameRect(0u);
  pcImageSurface->Blit(pcTextureSurface, &CPoint(rcBlock.left, rcBlock.top),
                       &rcImage);
}

// Lets the warning lights blink: for missiles the slower the farther they are;
// one for a ship in range goes out after it was lit.
// FUNCTION: AOA_2_8_0 0x523660
// ?Update@CDxCenterAim@@QAEXXZ
void CDxCenterAim::Update() {
  DWORD dwNow = g_pcTime->GetNow();
  CDxSurface* pcImageSurface =
      g_pcGfx->GetImageMgr()->GetSurface(m_dwImage, NULL);
#line 164
  AOA_ASSERT(pcImageSurface);
  CDxSurface* pcTextureSurface = GetFrame(0u)->m_pcSurface;

  unsigned int uTime = dwNow >> BLINK_SHIFT;

  for (int i = 0; i < MAX_WARNINGS; i++) {
    SWarning& rsWarning = m_asMissiles[i];
    if (rsWarning.m_pcShip == NULL) continue;
    bool bLit = uTime % (1u << rsWarning.m_uBlink) < rsWarning.m_uBlink;
    if (rsWarning.m_bLit == bLit) continue;
    if (bLit) {
      pcImageSurface->Blit(pcTextureSurface, &rsWarning.m_ptDest,
                           &rsWarning.m_rcLit);
      rsWarning.m_bLit = true;
    } else {
      SRect rcOff;
      rsWarning.GetOffRect(&rcOff);
      pcImageSurface->Blit(pcTextureSurface, &rsWarning.m_ptDest, &rcOff);
      rsWarning.m_bLit = false;
      // it blinks slower the farther away the missile is
      unsigned int uDist =
          (unsigned int)rsWarning.m_pcShip->m_pcGfxObj->m_fDist;
      if (uDist < NEAR_MISSILE)
        rsWarning.m_uBlink = 1u;
      else if (uDist > FAR_MISSILE)
        rsWarning.m_uBlink = SLOW_BLINK;
      else
        rsWarning.m_uBlink =
            (uDist - NEAR_MISSILE) * 2u / (FAR_MISSILE - NEAR_MISSILE) + 1u;
    }
  }

  for (int j = 0; j < MAX_WARNINGS; j++) {
    SWarning& rsWarning = m_asShips[j];
    if (rsWarning.m_pcShip == NULL) continue;
    if (uTime & 1u) {
      pcImageSurface->Blit(pcTextureSurface, &rsWarning.m_ptDest,
                           &rsWarning.m_rcLit);
      rsWarning.m_bLit = true;
    } else if (rsWarning.m_bLit) {
      rsWarning.m_pcShip = NULL;
      rsWarning.m_dwTime = 0u;
      rsWarning.m_uBlink = 0u;
      rsWarning.m_bLit = false;
      SRect rcOff;
      rsWarning.GetOffRect(&rcOff);
      pcImageSurface->Blit(pcTextureSurface, &rsWarning.m_ptDest, &rcOff);
    }
  }

  if (s_iLockShown != g_iMissileLock) {
    CDxSurface* pcLockSurface = m_cLockTexView.GetFrame(0u)->m_pcSurface;
    int iRow = (g_iMissileLock & LOCK_STEPS_MASK) * LOCK_HEIGHT;
    SRect rcImage = m_rcLock;
    rcImage.top += iRow;
    rcImage.bottom += iRow;
    pcImageSurface->Blit(pcLockSurface, &m_ptLock, &rcImage);
    s_iLockShown = g_iMissileLock;
  }
}

// FUNCTION: AOA_2_8_0 0x5238E0
// ?Draw@CDxCenterAim@@QAEXPAUIDirect3DDevice7@@@Z
void CDxCenterAim::Draw(IDirect3DDevice7* piDevice) {
  Select(0u);
  CDxStageStates& rcStageStates = m_pc3D->m_cStageStates;
  CDxRenderStates& rcRenderStates = g_pcGfx->m_c3DSurface.m_cRenderStates;
  rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
  rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  rcStageStates.Set(0u, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
  rcStageStates.Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  m_cAimMesh.Draw(piDevice, 0u);
  m_cLockTexView.Select(0u);
  m_cLockMesh.Draw(piDevice, 0u);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
}

inline int CDxCenterAim::AddMissile(CGameShip* pcMissile, DWORD dwTime) {
  for (unsigned int i = 0u; i < MAX_WARNINGS; i++) {
    if (m_asMissiles[i].m_pcShip == NULL) {
      SWarning* psWarning = &m_asMissiles[i];
      psWarning->m_pcShip = pcMissile;
      psWarning->m_dwTime = dwTime;
      psWarning->m_uBlink = SLOW_BLINK;
      psWarning->m_bLit = false;
      return i;
    }
  }
  return -1;
}

// FUNCTION: AOA_2_8_0 0x5239A0
// ?OnMissile@CDxCenterAim@@UAEXPAVCGameShip@@K@Z
void CDxCenterAim::OnMissile(CGameShip* pcMissile, DWORD dwTime) {
  CPtrDNode<CGameShip>* pcNode = m_cWaiting.FindNode(pcMissile);
  if (pcNode) delete pcNode;
  if (AddMissile(pcMissile, dwTime) < 0)
    m_cWaiting.Add(pcMissile, false)->SetNodeID(dwTime);
}

// Frees the light of a missile that is gone for one that still waits for a
// light.
// FUNCTION: AOA_2_8_0 0x523A30
// ?OnShipGone@CDxCenterAim@@UAEXPAVCGameShip@@@Z
void CDxCenterAim::OnShipGone(CGameShip* pcShip) {
  CPtrDNode<CGameShip>* pcNode = m_cWaiting.FindNode(pcShip);
  if (pcNode) delete pcNode;
  int iFree = -1;
  for (unsigned int i = 0u; i < MAX_WARNINGS; i++) {
    if (m_asMissiles[i].m_pcShip == pcShip) {
      iFree = i;
      SWarning* psWarning = &m_asMissiles[i];
      psWarning->m_pcShip = NULL;
      psWarning->m_dwTime = 0u;
      psWarning->m_uBlink = 0u;
      psWarning->m_bLit = false;
      CDxSurface* pcImageSurface =
          g_pcGfx->GetImageMgr()->GetSurface(m_dwImage, NULL);
#line 355
      AOA_ASSERT(pcImageSurface);
      CDxSurface* pcTextureSurface = GetFrame(0u)->m_pcSurface;
      SRect rcOff;
      psWarning->GetOffRect(&rcOff);
      pcImageSurface->Blit(pcTextureSurface, &psWarning->m_ptDest, &rcOff);
      psWarning->m_bLit = false;
      break;
    }
  }
  pcNode = m_cWaiting.GetFirstNode();
  if (iFree >= 0 && pcNode) OnMissile(pcNode->GetItem(), pcNode->GetNodeID());
}

// Lights a warning for a ship in range, unless it has one or none is free.
// FUNCTION: AOA_2_8_0 0x523B70
// ?OnShipInRange@CDxCenterAim@@UAEXPAVCGameShip@@@Z
void CDxCenterAim::OnShipInRange(CGameShip* pcShip) {
  // two lights for what is in front, two for what is behind
  unsigned int uFirst = 0u;
  unsigned int uLast = MAX_WARNINGS - 1;
  if (pcShip->m_pcGfxObj->m_bInView)
    uLast = 1u;
  else
    uFirst = 2u;
  int iFree = -1;
  for (unsigned int i = uFirst; i <= uLast; i++) {
    if (m_asShips[i].m_pcShip == pcShip) return;
    if (iFree < 0 && m_asShips[i].m_pcShip == NULL) iFree = i;
  }
  if (iFree >= 0) {
    SWarning* psWarning = &m_asShips[iFree];
    psWarning->m_pcShip = pcShip;
    psWarning->m_dwTime = g_pcTime->GetNow();
    psWarning->m_uBlink = 1u;
    psWarning->m_bLit = false;
  }
}

// TEMPLATE: AOA_2_8_0 0x523C00
// ?Add@?$CPtrDataList@VCGameShip@@@@QAEPAV?$CPtrDNode@VCGameShip@@@@PAVCGameShip@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x523DA0
// ??_G?$CPtrDNode@VCGameShip@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F168
// class CPtrDNode<CGameShip>
