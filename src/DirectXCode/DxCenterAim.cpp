// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// The sight in the middle of the screen (DirectXCode\DxCenterAim.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
#include "DxCenterAim.hpp"
#include "../AoAClientCode/AoAGame.h"
#include "../UtilCode/Timer.hpp"

extern CTimer* g_pTimer;                // 0x5e350c
extern int g_iMissileLock;              // 0x6077cc how far the missile lock is, 0 to 15

static int s_iLockShown = -1;           // 0x5dd5a0

static inline int Width(const RECT& rc) { return rc.right - rc.left + 1; }
static inline int Height(const RECT& rc) { return rc.bottom - rc.top + 1; }
static inline int Width(const SRect& rc) { return rc.right - rc.left + 1; }
static inline int Height(const SRect& rc) { return rc.bottom - rc.top + 1; }

// FUNCTION: 0x522b70 ??0CDxCenterAim@@QAE@XZ
// Near miss: 10 bytes, the exe clears m_pcShip before m_bLit.
CDxCenterAim::CDxCenterAim()
{
    m_pc3D = NULL;
}

// FUNCTION: 0x522c50 ??_GCDxCenterAim@@UAEPAXI@Z

// FUNCTION: 0x522c70 ??1CDxCenterAim@@UAE@XZ
// Near miss: the exe calls Remove for the first list's data, ours expands it.
// FUNCTION: 0x522e00 ?Setup@CDxCenterAim@@QAEXPAVCDx3DSurface@@@Z
// Near miss: register allocation; the code is right.
void CDxCenterAim::Setup(CDx3DSurface* pc3D)
{
    m_pc3D = pc3D;

    g_cLog.Printf("(CDxCenterAim) creating texture...");
    SetFormat(32, 8);
    g_pDx7Api->GetImageMgr()->AddTex(this, 128, 128, 32, true);
    CDxSurface* pcTextureSurface = GetFrame(0)->m_pcSurface;
#line 43 "D:\\dv\\aoa\\src\\DirectXCode\\DxCenterAim.cpp"
    AOA_ASSERT(pcTextureSurface);

    m_dwImage = g_pDx7Api->GetImageMgr()->LoadSurface("CenterAim.tga", 0,
        pcTextureSurface->GetSurface(0).piDxSurface);
    CDxSurface* pcImageSurface = g_pDx7Api->GetImageMgr()->GetSurface(m_dwImage, NULL);
#line 49
    AOA_ASSERT(pcImageSurface);

    SRect rcImage(0, 0, 127, 79);
    SRect rcBlock = *(SRect*)GetFrameRect(0);
    g_cLog.Printf("(CDxCenterAim) TextureID(%s:%d) BlockID(%d) BlockRect(%d %d %d %d) ExtentSize(%d %d)",
        GetTexName(), GetTexID(), GetBlockID(),
        rcBlock.left, rcBlock.top, rcBlock.right, rcBlock.bottom,
        Width(*GetTextureRect(0)), Height(*GetTextureRect(0)));
    rcBlock.right = rcBlock.left + 127;
    rcBlock.bottom = rcBlock.top + 79;

    g_cLog.Printf("(CDxCenterAim) initializing texture...");
    POINT ptDest;
    ptDest.x = rcBlock.left;
    ptDest.y = rcBlock.top;
    pcImageSurface->Blit((DWORD)pcTextureSurface, &ptDest, (RECT*)&rcImage);

    // the pictures are made for a screen 800 wide
    int iScreenWidth = pc3D->m_pTarget->m_dwSurfWidth;
    int iScreenHeight = pc3D->m_pTarget->m_dwSurfHeight;
    int iWidth = rcBlock.GetWidth() * iScreenWidth / 800;
    int iHeight = rcBlock.GetHeight() * iScreenWidth / 800;
    SRect rcScreen;
    rcScreen.left = (iScreenWidth - iWidth) >> 1;
    rcScreen.top = (iScreenHeight - iHeight) >> 1;
    rcScreen.SetSize(iWidth, iHeight);
    m_cAimMesh.Setup(true, true, false, 1);
    m_cAimMesh.Enable(true);
    m_cAimMesh.SetPosition(0, &rcScreen, 0.0f, 1.0f);
    m_cAimMesh.SetTexRect(0, 0, &rcBlock, (float)Width(pcTextureSurface->m_rcArea),
        (float)Height(pcTextureSurface->m_rcArea));
    m_cAimMesh.SetColor(0, 4, 0xffffffff);

    m_asMissiles[0].m_rcLit.Set(0, 8, 33, 49);
    m_asMissiles[1].m_rcLit.Set(94, 8, 127, 49);
    m_asMissiles[2].m_rcLit.Set(72, 51, 118, 79);
    m_asMissiles[3].m_rcLit.Set(9, 51, 55, 79);
    m_asShips[0].m_rcLit.Set(43, 26, 56, 39);
    m_asShips[1].m_rcLit.Set(71, 26, 84, 39);
    m_asShips[2].m_rcLit.Set(43, 40, 56, 53);
    m_asShips[3].m_rcLit.Set(71, 40, 84, 53);
    for (int i = 0; i < MAX_WARNINGS; i++)
    {
        m_asMissiles[i].m_ptDest.x = m_asMissiles[i].m_rcLit.left + rcBlock.left;
        m_asMissiles[i].m_ptDest.y = m_asMissiles[i].m_rcLit.top + rcBlock.top;
        m_asShips[i].m_ptDest.x = m_asShips[i].m_rcLit.left + rcBlock.left;
        m_asShips[i].m_ptDest.y = m_asShips[i].m_rcLit.top + rcBlock.top;
        m_asMissiles[i].m_rcLit.left += 128;
        m_asMissiles[i].m_rcLit.right += 128;
        m_asShips[i].m_rcLit.left += 128;
        m_asShips[i].m_rcLit.right += 128;
    }

    g_cLog.Printf("(CDxCenterAim) initializing missile lock texture...");
    m_cLockTexView.SetFormat(32, 8);
    g_pDx7Api->GetImageMgr()->AddTex(&m_cLockTexView, 128, 128, 32, true);
#line 110
    AOA_ASSERT(m_cLockTexView.GetTexRef());
    {
        CDxSurface* pcTextureSurface = m_cLockTexView.GetFrame(0)->m_pcSurface;
#line 112
        AOA_ASSERT(pcTextureSurface);
        rcBlock = *(SRect*)m_cLockTexView.GetFrameRect(0);
        g_cLog.Printf("(CDxCenterAim) TextureID(%d) BlockID(%d) BlockRect(%d %d %d %d) ExtentSize(%d %d)",
            m_cLockTexView.GetTexID(), m_cLockTexView.GetBlockID(),
            rcBlock.left, rcBlock.top, rcBlock.right, rcBlock.bottom,
            Width(*m_cLockTexView.GetTextureRect(0)), Height(*m_cLockTexView.GetTextureRect(0)));
        rcBlock.right = rcBlock.left + 49;
        rcBlock.bottom = rcBlock.top + 7;
        m_ptLock.x = rcBlock.left;
        m_ptLock.y = rcBlock.top;
        m_rcLock.left = 0;
        m_rcLock.top = 128;
        m_rcLock.right = rcBlock.right - rcBlock.left;
        m_rcLock.bottom = rcBlock.bottom - rcBlock.top + 128;
        pcImageSurface->Blit((DWORD)pcTextureSurface, &m_ptLock, (RECT*)&m_rcLock);
    }

    g_cLog.Printf("(CDxCenterAim) initializing missile lock mesh...");
    m_cLockMesh.Setup(true, true, false, 1);
    int iVertex = m_cLockMesh.Enable(true);
    int iBelow = (iHeight >> 1) - 5;
    iWidth = rcBlock.GetWidth() * iScreenWidth / 800;
    iHeight = rcBlock.GetHeight() * iScreenWidth / 800;
    rcScreen.left = (iScreenWidth - iWidth) >> 1;
    rcScreen.top = ((iScreenHeight - iHeight) >> 1) + iBelow;
    rcScreen.SetSize(iWidth, iHeight);
    m_cLockMesh.SetPosition(iVertex, &rcScreen, 0.0f, 1.0f);
    m_cLockMesh.SetTexRect(0, 0, &rcBlock, (float)Width(pcTextureSurface->m_rcArea),
        (float)Height(pcTextureSurface->m_rcArea));
    m_cLockMesh.SetColor(iVertex, 4, 0xffff0000);
    g_cLog.Printf("(CDxCenterAim) done...");
}

// FUNCTION: 0x523570 ?Unknown3@CDxCenterAim@@UAEXXZ
// Near miss: the exe has rcBlock below rcImage on the stack.
void CDxCenterAim::Unknown3()
{
    CDxSurface* pcTextureSurface = GetFrame(0)->m_pcSurface;
#line 146
    AOA_ASSERT(pcTextureSurface);
    CDxSurface* pcImageSurface = g_pDx7Api->GetImageMgr()->GetSurface(m_dwImage, NULL);
#line 149
    AOA_ASSERT(pcImageSurface);

    SRect rcImage(0, 0, 127, 79);
    SRect rcBlock = *(SRect*)GetFrameRect(0);
    pcImageSurface->Blit((DWORD)pcTextureSurface, (POINT*)&rcBlock, (RECT*)&rcImage);
}

// FUNCTION: 0x523660 ?Update@CDxCenterAim@@QAEXXZ
void CDxCenterAim::Update()
{
    DWORD dwNow = g_pTimer->GetNow();
    CDxSurface* pcImageSurface = g_pDx7Api->GetImageMgr()->GetSurface(m_dwImage, NULL);
#line 164
    AOA_ASSERT(pcImageSurface);
    CDxSurface* pcTextureSurface = GetFrame(0)->m_pcSurface;

    unsigned int uTime = dwNow >> 7;

    for (int i = 0; i < MAX_WARNINGS; i++)
    {
        SWarning& rsWarning = m_asMissiles[i];
        if (rsWarning.m_pcShip == NULL)
            continue;
        bool bLit = uTime % (1 << rsWarning.m_uBlink) < rsWarning.m_uBlink;
        if (rsWarning.m_bLit == bLit)
            continue;
        if (bLit)
        {
            pcImageSurface->Blit((DWORD)pcTextureSurface, &rsWarning.m_ptDest, (RECT*)&rsWarning.m_rcLit);
            rsWarning.m_bLit = true;
        }
        else
        {
            SRect rcOff;
            rsWarning.GetOffRect(&rcOff);
            pcImageSurface->Blit((DWORD)pcTextureSurface, &rsWarning.m_ptDest, (RECT*)&rcOff);
            rsWarning.m_bLit = false;
            // it is lit longer the farther away the missile is
            unsigned int uDist = (unsigned int)rsWarning.m_pcShip->m_pLabel->m_fUnk168;
            if (uDist < 8000)
                rsWarning.m_uBlink = 1;
            else if (uDist > 25000)
                rsWarning.m_uBlink = 3;
            else
                rsWarning.m_uBlink = (uDist - 8000) * 2 / 17000 + 1;
        }
    }

    for (int j = 0; j < MAX_WARNINGS; j++)
    {
        SWarning& rsWarning = m_asShips[j];
        if (rsWarning.m_pcShip == NULL)
            continue;
        if (uTime & 1)
        {
            pcImageSurface->Blit((DWORD)pcTextureSurface, &rsWarning.m_ptDest, (RECT*)&rsWarning.m_rcLit);
            rsWarning.m_bLit = true;
        }
        else if (rsWarning.m_bLit)
        {
            rsWarning.m_pcShip = NULL;
            rsWarning.m_dwTime = 0;
            rsWarning.m_uBlink = 0;
            rsWarning.m_bLit = false;
            SRect rcOff;
            rsWarning.GetOffRect(&rcOff);
            pcImageSurface->Blit((DWORD)pcTextureSurface, &rsWarning.m_ptDest, (RECT*)&rcOff);
        }
    }

    if (s_iLockShown != g_iMissileLock)
    {
        CDxSurface* pcLockSurface = m_cLockTexView.GetFrame(0)->m_pcSurface;
        int iRow = (g_iMissileLock & 15) * 8;
        SRect rcImage = m_rcLock;
        rcImage.top += iRow;
        rcImage.bottom += iRow;
        pcImageSurface->Blit((DWORD)pcLockSurface, &m_ptLock, (RECT*)&rcImage);
        s_iLockShown = g_iMissileLock;
    }
}

// FUNCTION: 0x5238e0 ?Draw@CDxCenterAim@@QAEXPAUIDirect3DDevice7@@@Z
void CDxCenterAim::Draw(IDirect3DDevice7* piDevice)
{
    Select(0);
    CDxStageStates& rcStageStates = m_pc3D->m_cStageStates;
    CDxRenderStates& rcRenderStates = g_pDx7Api->m_c3DSurface.m_cRenderStates;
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

inline int CDxCenterAim::AddMissile(CGameShip* pcMissile, DWORD dwTime)
{
    for (unsigned int i = 0; i < MAX_WARNINGS; i++)
    {
        if (m_asMissiles[i].m_pcShip == NULL)
        {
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

// FUNCTION: 0x5239a0 ?OnMissile@CDxCenterAim@@UAEXPAVCGameShip@@K@Z
void CDxCenterAim::OnMissile(CGameShip* pcMissile, DWORD dwTime)
{
    CPtrDNode<CGameShip>* pcNode = m_cWaiting.FindNode(pcMissile);
    if (pcNode)
        delete pcNode;
    if (AddMissile(pcMissile, dwTime) < 0)
        m_cWaiting.Add(pcMissile, false)->SetNodeID(dwTime);
}

// FUNCTION: 0x523a30 ?OnShipGone@CDxCenterAim@@UAEXPAVCGameShip@@@Z
void CDxCenterAim::OnShipGone(CGameShip* pcShip)
{
    CPtrDNode<CGameShip>* pcNode = m_cWaiting.FindNode(pcShip);
    if (pcNode)
        delete pcNode;
    int iFree = -1;
    for (unsigned int i = 0; i < MAX_WARNINGS; i++)
    {
        if (m_asMissiles[i].m_pcShip == pcShip)
        {
            iFree = i;
            SWarning* psWarning = &m_asMissiles[i];
            psWarning->m_pcShip = NULL;
            psWarning->m_dwTime = 0;
            psWarning->m_uBlink = 0;
            psWarning->m_bLit = false;
            CDxSurface* pcImageSurface = g_pDx7Api->GetImageMgr()->GetSurface(m_dwImage, NULL);
#line 355
            AOA_ASSERT(pcImageSurface);
            CDxSurface* pcTextureSurface = GetFrame(0)->m_pcSurface;
            SRect rcOff;
            psWarning->GetOffRect(&rcOff);
            pcImageSurface->Blit((DWORD)pcTextureSurface, &psWarning->m_ptDest, (RECT*)&rcOff);
            psWarning->m_bLit = false;
            break;
        }
    }
    pcNode = m_cWaiting.GetFirstNode();
    if (iFree >= 0 && pcNode)
        OnMissile(pcNode->GetItem(), pcNode->GetNodeID());
}

// FUNCTION: 0x523b70 ?OnShipInRange@CDxCenterAim@@UAEXPAVCGameShip@@@Z
void CDxCenterAim::OnShipInRange(CGameShip* pcShip)
{
    // two lights for what is in front, two for what is behind
    unsigned int uFirst = 0;
    unsigned int uLast = 3;
    if (pcShip->m_pLabel->m_bInView)
        uLast = 1;
    else
        uFirst = 2;
    int iFree = -1;
    for (unsigned int i = uFirst; i <= uLast; i++)
    {
        if (m_asShips[i].m_pcShip == pcShip)
            return;
        if (iFree < 0 && m_asShips[i].m_pcShip == NULL)
            iFree = i;
    }
    if (iFree >= 0)
    {
        SWarning* psWarning = &m_asShips[iFree];
        psWarning->m_pcShip = pcShip;
        psWarning->m_dwTime = g_pTimer->GetNow();
        psWarning->m_uBlink = 1;
        psWarning->m_bLit = false;
    }
}

// FUNCTION: 0x523c00 ?Add@?$CPtrDataList@VCGameShip@@@@QAEPAV?$CPtrDNode@VCGameShip@@@@PAVCGameShip@@_N@Z
// FUNCTION: 0x523da0 ??_G?$CPtrDNode@VCGameShip@@@@UAEPAXI@Z
