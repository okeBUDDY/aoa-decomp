#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxCenterAim.cpp"
// The sight in the middle of the screen (DirectXCode\DxCenterAim.cpp).
#include "DxCenterAim.hpp"
#include "AoAAssert.hpp"
#include "AoAGame.h"
#include "GfxObj.hpp"
#include "Str.hpp"
#include "Timer.hpp"
#include "WinTypes.hpp"

#define AIM_SIZE \
  128  // of a texture; in the picture the lit parts lie that far to the right
#define AIM_WIDTH 128
#define AIM_HEIGHT 80
#define LOCK_TOP \
  128  // where the 16 rows of the missile lock begin in the picture
#define LOCK_WIDTH 50
#define LOCK_HEIGHT 8
#define PICTURE_SCREEN 800  // the pictures are made for a screen of this width
#define NEAR_MISSILE 8000
#define FAR_MISSILE 25000

extern CTimer* g_pcTime;  // 0x5E350C
// GLOBAL: AOA_2_8_0 0x6077CC
int g_iMissileLock = 0;  // how far the missile lock is, 0 to 15

// GLOBAL: AOA_2_8_0 0x5DD5A0
static int s_iLockShown = -1;

static inline int Width(const SRect& rc) { return rc.right - rc.left + 1; }
static inline int Height(const SRect& rc) { return rc.bottom - rc.top + 1; }

// FUNCTION: AOA_2_8_0 0x522B70
// ??0CDxCenterAim@@QAE@XZ
CDxCenterAim::CDxCenterAim() { m_pc3D = NULL; }

// SYNTHETIC: AOA_2_8_0 0x522C50
// ??_GCDxCenterAim@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x522C70
// ??1CDxCenterAim@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x522E00
// ?Setup@CDxCenterAim@@QAEXPAVCDx3DSurface@@@Z
void CDxCenterAim::Setup(CDx3DSurface* pc3D) {
  m_pc3D = pc3D;

  g_cLog.Printf("(CDxCenterAim) creating texture...");
  SetFormat(32, 8);
  g_pcGfx->GetImageMgr()->AddTex(this, AIM_SIZE, AIM_SIZE, 32, true);
  CDxSurface* pcTextureSurface = GetFrame(0)->m_pcSurface;
#line 43
  AOA_ASSERT(pcTextureSurface);

  IDirectDrawSurface7* piSurface = pcTextureSurface->GetSurface(0).piDxSurface;
  m_dwImage =
      g_pcGfx->GetImageMgr()->LoadPlainImage("CenterAim.tga", 0, piSurface);
  CDxSurface* pcImageSurface =
      g_pcGfx->GetImageMgr()->GetSurface(m_dwImage, NULL);
#line 49
  AOA_ASSERT(pcImageSurface);

  SRect rcImage(0, 0, AIM_WIDTH - 1, AIM_HEIGHT - 1);
  SRect rcBlock = *GetFrameRect(0);
  g_cLog.Printf(
      "(CDxCenterAim) TextureID(%s:%d) BlockID(%d) BlockRect(%d %d %d %d) "
      "ExtentSize(%d %d)",
      GetTexName(), GetTexID(), GetBlockID(), rcBlock.left, rcBlock.top,
      rcBlock.right, rcBlock.bottom, Width(*GetTextureRect(0)),
      Height(*GetTextureRect(0)));
  rcBlock.right = rcBlock.left + (AIM_WIDTH - 1);
  rcBlock.bottom = rcBlock.top + (AIM_HEIGHT - 1);

  g_cLog.Printf("(CDxCenterAim) initializing texture...");
  pcImageSurface->Blit(pcTextureSurface, &CPoint(rcBlock.left, rcBlock.top),
                       &rcImage);

  int iScreenWidth = pc3D->m_pTarget->m_dwSurfWidth;
  int iScreenHeight = pc3D->m_pTarget->m_dwSurfHeight;
  int iWidth = rcBlock.GetWidth() * iScreenWidth / PICTURE_SCREEN;
  int iHeight = rcBlock.GetHeight() * iScreenWidth / PICTURE_SCREEN;
  SRect rcScreen;
  rcScreen.SetPosSize((iScreenWidth - iWidth) >> 1,
                      (iScreenHeight - iHeight) >> 1, iWidth, iHeight);
  m_cAimMesh.Setup(true, true, false, 1);
  m_cAimMesh.Enable(true);
  m_cAimMesh.SetPosition(0, &rcScreen, 0.0f, 1.0f);
  const SRect& rcArea = pcTextureSurface->m_rcArea;
  m_cAimMesh.SetTexRect(0, 0, &rcBlock, (float)rcArea.GetWidth(),
                        (float)rcArea.GetHeight());
  m_cAimMesh.SetColor(0, 4, 0xFFFFFFFF);

  m_asMissiles[0].m_rcLit.SetPosSize(0, 8, 34, 42);
  m_asMissiles[1].m_rcLit.SetPosSize(94, 8, 34, 42);
  m_asMissiles[2].m_rcLit.SetPosSize(72, 51, 47, 29);
  m_asMissiles[3].m_rcLit.SetPosSize(9, 51, 47, 29);
  m_asShips[0].m_rcLit.SetPosSize(43, 26, 14, 14);
  m_asShips[1].m_rcLit.SetPosSize(71, 26, 14, 14);
  m_asShips[2].m_rcLit.SetPosSize(43, 40, 14, 14);
  m_asShips[3].m_rcLit.SetPosSize(71, 40, 14, 14);
  for (int i = 0; i < MAX_WARNINGS; i++) {
    SetPoint(m_asMissiles[i].m_ptDest,
             m_asMissiles[i].m_rcLit.left + rcBlock.left,
             m_asMissiles[i].m_rcLit.top + rcBlock.top);
    SetPoint(m_asShips[i].m_ptDest, m_asShips[i].m_rcLit.left + rcBlock.left,
             m_asShips[i].m_rcLit.top + rcBlock.top);
    m_asMissiles[i].m_rcLit.Offset(AIM_SIZE, 0);
    m_asShips[i].m_rcLit.Offset(AIM_SIZE, 0);
  }

  g_cLog.Printf("(CDxCenterAim) initializing missile lock texture...");
  m_cLockTexView.SetFormat(32, 8);
  g_pcGfx->GetImageMgr()->AddTex(&m_cLockTexView, AIM_SIZE, AIM_SIZE, 32, true);
#line 110
  AOA_ASSERT(m_cLockTexView.GetTexRef());
  pcTextureSurface = m_cLockTexView.GetFrame(0)->m_pcSurface;
  AOA_ASSERT(pcTextureSurface);
  rcBlock = *m_cLockTexView.GetFrameRect(0);
  g_cLog.Printf(
      "(CDxCenterAim) TextureID(%d) BlockID(%d) BlockRect(%d %d %d %d) "
      "ExtentSize(%d %d)",
      m_cLockTexView.GetTexID(), m_cLockTexView.GetBlockID(), rcBlock.left,
      rcBlock.top, rcBlock.right, rcBlock.bottom,
      Width(*m_cLockTexView.GetTextureRect(0)),
      Height(*m_cLockTexView.GetTextureRect(0)));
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
  m_cLockMesh.Setup(true, true, false, 1);
  int iVertex = m_cLockMesh.Enable(true);
  int iBelow = (iHeight >> 1) - 5;
  iWidth = rcBlock.GetWidth() * iScreenWidth / PICTURE_SCREEN;
  iHeight = rcBlock.GetHeight() * iScreenWidth / PICTURE_SCREEN;
  rcScreen.SetPosSize((iScreenWidth - iWidth) >> 1,
                      ((iScreenHeight - iHeight) >> 1) + iBelow, iWidth,
                      iHeight);
  m_cLockMesh.SetPosition(iVertex, &rcScreen, 0.0f, 1.0f);
  m_cLockMesh.SetTexRect(0, 0, &rcBlock, (float)rcArea.GetWidth(),
                         (float)rcArea.GetHeight());
  m_cLockMesh.SetColor(iVertex, 4, 0xFFFF0000);
  g_cLog.Printf("(CDxCenterAim) done...");
}

// FUNCTION: AOA_2_8_0 0x523570
// ?OnRestore@CDxCenterAim@@UAEXXZ
void CDxCenterAim::OnRestore() {
  CDxSurface* pcTextureSurface = GetFrame(0)->m_pcSurface;
#line 146
  AOA_ASSERT(pcTextureSurface);
  CDxSurface* pcImageSurface =
      g_pcGfx->GetImageMgr()->GetSurface(m_dwImage, NULL);
  AOA_ASSERT(pcImageSurface);

  SRect rcImage;
  rcImage.Set(0, 0, AIM_WIDTH - 1, AIM_HEIGHT - 1);
  SRect rcBlock = *GetFrameRect(0);
  pcImageSurface->Blit(pcTextureSurface, &CPoint(rcBlock.left, rcBlock.top),
                       &rcImage);
}

// FUNCTION: AOA_2_8_0 0x523660
// ?Update@CDxCenterAim@@QAEXXZ
void CDxCenterAim::Update() {
  DWORD dwNow = g_pcTime->GetNow();
  CDxSurface* pcImageSurface =
      g_pcGfx->GetImageMgr()->GetSurface(m_dwImage, NULL);
  AOA_ASSERT(pcImageSurface);
  CDxSurface* pcTextureSurface = GetFrame(0)->m_pcSurface;

  unsigned int uTime = dwNow >> 7;

  for (int i = 0; i < MAX_WARNINGS; i++) {
    SWarning& rsWarning = m_asMissiles[i];
    if (rsWarning.m_pcShip == NULL) continue;
    bool bLit = uTime % (1 << rsWarning.m_uBlink) < rsWarning.m_uBlink;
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
      // it is lit longer the farther away the missile is
      unsigned int uDist =
          (unsigned int)rsWarning.m_pcShip->m_pcGfxObj->m_fDist;
      if (uDist < NEAR_MISSILE)
        rsWarning.m_uBlink = 1;
      else if (uDist > FAR_MISSILE)
        rsWarning.m_uBlink = 3;
      else
        rsWarning.m_uBlink =
            (uDist - NEAR_MISSILE) * 2 / (FAR_MISSILE - NEAR_MISSILE) + 1;
    }
  }

  for (int j = 0; j < MAX_WARNINGS; j++) {
    SWarning& rsWarning = m_asShips[j];
    if (rsWarning.m_pcShip == NULL) continue;
    if (uTime & 1) {
      pcImageSurface->Blit(pcTextureSurface, &rsWarning.m_ptDest,
                           &rsWarning.m_rcLit);
      rsWarning.m_bLit = true;
    } else if (rsWarning.m_bLit) {
      rsWarning.m_pcShip = NULL;
      rsWarning.m_dwTime = 0;
      rsWarning.m_uBlink = 0;
      rsWarning.m_bLit = false;
      SRect rcOff;
      rsWarning.GetOffRect(&rcOff);
      pcImageSurface->Blit(pcTextureSurface, &rsWarning.m_ptDest, &rcOff);
    }
  }

  if (s_iLockShown != g_iMissileLock) {
    CDxSurface* pcLockSurface = m_cLockTexView.GetFrame(0)->m_pcSurface;
    int iRow = (g_iMissileLock & 15) * LOCK_HEIGHT;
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
  Select(0);
  CDxStageStates& rcStageStates = m_pc3D->m_cStageStates;
  CDxRenderStates& rcRenderStates = g_pcGfx->m_c3DSurface.m_cRenderStates;
  rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
  rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  rcStageStates.Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
  rcStageStates.Set(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_ONE);
  m_cAimMesh.Draw(piDevice, 0);
  m_cLockTexView.Select(0);
  m_cLockMesh.Draw(piDevice, 0);
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
}

inline int CDxCenterAim::AddMissile(CGameShip* pcMissile, DWORD dwTime) {
  for (unsigned int i = 0; i < MAX_WARNINGS; i++) {
    if (m_asMissiles[i].m_pcShip == NULL) {
      SWarning* psWarning = &m_asMissiles[i];
      psWarning->m_pcShip = pcMissile;
      psWarning->m_dwTime = dwTime;
      psWarning->m_uBlink = 3;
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

// FUNCTION: AOA_2_8_0 0x523A30
// ?OnShipGone@CDxCenterAim@@UAEXPAVCGameShip@@@Z
void CDxCenterAim::OnShipGone(CGameShip* pcShip) {
  CPtrDNode<CGameShip>* pcNode = m_cWaiting.FindNode(pcShip);
  if (pcNode) delete pcNode;
  int iFree = -1;
  for (unsigned int i = 0; i < MAX_WARNINGS; i++) {
    if (m_asMissiles[i].m_pcShip == pcShip) {
      iFree = i;
      SWarning* psWarning = &m_asMissiles[i];
      psWarning->m_pcShip = NULL;
      psWarning->m_dwTime = 0;
      psWarning->m_uBlink = 0;
      psWarning->m_bLit = false;
      CDxSurface* pcImageSurface =
          g_pcGfx->GetImageMgr()->GetSurface(m_dwImage, NULL);
#line 355
      AOA_ASSERT(pcImageSurface);
      CDxSurface* pcTextureSurface = GetFrame(0)->m_pcSurface;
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

// FUNCTION: AOA_2_8_0 0x523B70
// ?OnShipInRange@CDxCenterAim@@UAEXPAVCGameShip@@@Z
void CDxCenterAim::OnShipInRange(CGameShip* pcShip) {
  // two lights for what is in front, two for what is behind
  unsigned int uFirst = 0;
  unsigned int uLast = 3;
  if (pcShip->m_pcGfxObj->m_bInView)
    uLast = 1;
  else
    uFirst = 2;
  int iFree = -1;
  for (unsigned int i = uFirst; i <= uLast; i++) {
    if (m_asShips[i].m_pcShip == pcShip) return;
    if (iFree < 0 && m_asShips[i].m_pcShip == NULL) iFree = i;
  }
  if (iFree >= 0) {
    SWarning* psWarning = &m_asShips[iFree];
    psWarning->m_pcShip = pcShip;
    psWarning->m_dwTime = g_pcTime->GetNow();
    psWarning->m_uBlink = 1;
    psWarning->m_bLit = false;
  }
}

// TEMPLATE: AOA_2_8_0 0x523C00
// ?Add@?$CPtrDataList@VCGameShip@@@@QAEPAV?$CPtrDNode@VCGameShip@@@@PAVCGameShip@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x523DA0
// ??_G?$CPtrDNode@VCGameShip@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59F168
// class CPtrDNode<CGameShip>
