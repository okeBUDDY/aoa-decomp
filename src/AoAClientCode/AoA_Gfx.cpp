// D:\dv\aoa\src\AoAClientCode\AoA_Gfx.cpp (0x43a0e0-0x43d240). Only the
// constructor and destructor are here so far.
#include "StdAfx.h"
#include "../UtilCode/NoThrowDelete.hpp"
#include "AoAScene.h"
#include "../UtilCode/AoAAssert.hpp"
#include "AoAGame.h"
#include "../DirectXCode/DxGunHeatDisplay.hpp"
#include "../DirectXCode/DxGunshot.hpp"

// FUNCTION: 0x43a1f0 ??0SGfxElem4424e0@@QAE@XZ
SGfxElem4424e0::SGfxElem4424e0()
{
    memset(this, 0, sizeof(*this));
    for (int i = 0; i < 4; i++)
        m_sMatrix.m[i][i] = 1.0f;
}

// FUNCTION: 0x43a220 ??1SGfxElem4424e0@@QAE@XZ
SGfxElem4424e0::~SGfxElem4424e0()
{
    if (m_dwUseId && g_pDx7Api)
    {
        CDxImageMgr* pcImageMgr = g_pDx7Api->m_pImageMgr;
        SDxTexFrame* psFrame = pcImageMgr->Find(m_dwTexture, 0);
        if (psFrame)
            psFrame->FreeUse(m_dwUseId);
    }
    m_dwTexture = 0;
    m_dwUseId = 0;
}

// FUNCTION: 0x43a260 ?MoveTo@SGfxElem4424e0@@QAEXHH@Z
void SGfxElem4424e0::MoveTo(int iLeft, int iTop)
{
    m_rcPlace.SetPos(iLeft, iTop);
}

// FUNCTION: 0x43a2a0
CAoAGfx::CAoAGfx()
    : m_c2d00(0)
{
    m_bUnk26ef = true;
    float afScale[3] = { 1.0f, 0.0f, 0.0f };
    m_afUnk26b8[0] = afScale[0];
    m_bUnk26f0 = true;
    m_bUnk26f1 = true;
    m_afUnk26b8[1] = afScale[1];
    m_bUnk26f2 = true;
    m_bUnk26f3 = true;
    m_afUnk26b8[2] = afScale[2];
    m_dwUnk2ccc = 0;
    m_dwUnk2cd0 = 0;
    m_dwUnk2cd4 = 0;
    m_p45d8 = new CGfx47c2f0;
    m_p45d4 = new CGfx50a250;
    m_bUnk24c0 = true;
    m_bUnk26e8 = true;
    m_bUnk26ea = true;
    m_bUnk26e9 = true;
    m_bUnk26eb = true;
    m_byOption4 = true;
    m_afUnk2b2c[0] = 1.0f;
    m_afUnk2b2c[1] = 100.0f;
    m_afUnk2b2c[2] = 0.0f;
    m_dwUnk2844 = 0;
    m_dwUnk2b38 = 1;
    m_dwUnk45ac = 0;
    m_dwUnk4690 = 0;
    m_a2cd8.SetSize(2);
    m_a2cec.SetSize(2);
    m_p2c9c = new CDxGunHeatDisplay;
    m_a2cb8.m_uGrowBy = 32;
    m_a2af0.m_uGrowBy = 3;
    m_pWarning = new CDxCenterAim;
    m_p2c88 = new CGfx51ca50;
    m_p2c88->Init(this);
    m_p2c8c = new CGfx5561e0;
    m_p2c90 = new CDxGunshot;
    m_p2c94 = new CGfx53f800;
    m_bUnk26ec = false;
    m_bUnk26ed = true;
    SelectImage("hud.aoa");
    SelectImage("textures.aoa");
    SelectImage("terrain.aoa");
    SelectImage("data.aoa");
    m_pcStarMap = new CStarMap;
#line 217
    AOA_ASSERT(m_pcStarMap);
    m_pcDxStarmap = new CDxStarmap;
#line 220
    AOA_ASSERT(m_pcDxStarmap);
    m_p45b0 = new CGfx55de10;
    for (int i = 0; i < 3; i++)
    {
        m_acLists[i].Setup(1, 1, 0, 1);
        m_acLists[i].Enable(1);
        m_acLists[i].SetColor(0, 4, 0xd2ffffff);
    }
    m_cList2b40.Setup(1, 1, 0, 0);
    m_cList2b40.Enable(1);
    m_a2b04.m_uGrowBy = 5;
    m_a2b18.m_uGrowBy = 5;
}

#define SAFE_DELETE(p) { if (p) { delete (p); (p) = NULL; } }

// FUNCTION: 0x43aa10
CAoAGfx::~CAoAGfx()
{
    m_c28b0.Release();
    SAFE_DELETE(m_p45b0);
    SAFE_DELETE(m_p45d4);
    SAFE_DELETE(m_p45d8);
    SAFE_DELETE(m_pcDxStarmap);
    SAFE_DELETE(m_pcStarMap);
    SAFE_DELETE(m_p2c94);
    SAFE_DELETE(m_p2c90);
    SAFE_DELETE(m_p2c8c);
    SAFE_DELETE(m_p2c88);
    SAFE_DELETE(m_pWarning);
    SAFE_DELETE(m_p2c9c);
}

// Template instantiations emitted in this obj:
// FUNCTION: 0x443080 ?Add@?$CVarArray@VCGfxList@@@@QAEIIPBVCGfxList@@@Z
// CVarArray<4-byte POD>::Remove. The linker folds every such instance into this one.
// FUNCTION: 0x41ea50 ?Remove@?$CVarArray@USGfxElem41ea50@@@@QAEXJJ@Z
// CLinkIDList::RemoveAll (the same code for every item type, so the linker folds them all here).
// FUNCTION: 0x5293c0 ?RemoveAll@?$CLinkIDList@VCGfxLinkItem@@I@@QAEXXZ

// FUNCTION: 0x43e240
void CAoAGfx::SetUnk26eb(bool bOn)
{
    m_bUnk26eb = bOn;
}

// FUNCTION: 0x43e250
void CAoAGfx::SetOption4(bool bOn)
{
    if (m_byOption4 != bOn)
        m_byOption4 = (BYTE)(g_cDxSettings.m_dwFlags >> 1) & bOn & 1;
}

// FUNCTION: 0x43ae80
void CAoAGfx::ResetSurfaces()
{
    CDx7Api::ResetSurfaces();
    if (m_bActive)
    {
        m_c28b0.Reset(0, 0);
        m_p2c88->Restore();
    }
}

// FUNCTION: 0x43b350
void CAoAGfx::SetShipFlag(CGameShip* pcShip, bool bOn)
{
    unsigned int uId = pcShip->m_dwNetId;
    CLinkIDNode<CGfxLinkItem, unsigned int>* pcNode;
    for (pcNode = m_c45dc.m_pcFirstNode; pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_cID == uId)
            break;
    }
    if (pcNode && pcNode->m_pcItem)
        pcNode->m_pcItem->m_bUnk10 = bOn;
}

// FUNCTION: 0x43cbe0
void CAoAGfx::ExtendRange(float fNear, float fFar)
{
    if (fNear == 0.0f && fFar == 0.0f)
        return;
    if (m_afUnk2b2c[0] > fNear)
        m_afUnk2b2c[0] = fNear;
    if (m_afUnk2b2c[1] < fFar)
        m_afUnk2b2c[1] = fFar;
    if (m_afUnk2b2c[0] <= 0.0f || m_afUnk2b2c[0] >= 100000000.0f)
        m_afUnk2b2c[0] = 10.0f;
    if (m_afUnk2b2c[1] < 10010.0f)
        m_afUnk2b2c[1] = 10010.0f;
}

// FUNCTION: 0x440f60
void CAoAGfx::ShowCounter(DWORD dwUnused1, DWORD dwUnused2, int iValue)
{
    static int s_iLast;     // 0x5e2f74
    if (!m_bActive || s_iLast == iValue)
        return;
    s_iLast = iValue;
    POINT pt;
    pt.y = m_uHeight - 0x1c;
    pt.x = 0x16;
    m_pTextMgr->PlaceNumber(0, m_a2ca4[0].m_dw, iValue, 0xff637de7, 0x10, &pt, false, 2);
}

// Compiler-generated members emitted in this obj:
// FUNCTION: 0x43a9c0 ??_GCAoAGfx@@UAEPAXI@Z
// FUNCTION: 0x43a9e0 ??1CAoAGfxBase@@UAE@XZ
// FUNCTION: 0x43a9f0 ??_GCAoAGfxBase@@UAEPAXI@Z
// FUNCTION: 0x43a960 ??1CGfxList@@QAE@XZ
// FUNCTION: 0x4417c0 ??1?$CVarArray@VCGfxElem26d4@@@@QAE@XZ
// FUNCTION: 0x4417f0 ??1?$CVarArray@VCGfxElem26f4@@@@QAE@XZ
// FUNCTION: 0x441840 ??1?$CSimpleVarArray@USGfxElem4424e0@@@@QAE@XZ
// FUNCTION: 0x441880 ??1?$CVarArray@USGfxPoly@@@@QAE@XZ
// FUNCTION: 0x4418c0 ??1?$CVarArray@VCGfxList@@@@QAE@XZ
// FUNCTION: 0x441c10 ?Remove@?$CVarArray@USGfxElem441c10@@@@QAEXJJ@Z
// FUNCTION: 0x441ce0 ?Remove@?$CVarArray@USGfxElem441ce0@@@@QAEXJJ@Z
// FUNCTION: 0x4424e0 ?Remove@?$CVarArray@USGfxElem4424e0@@@@QAEXJJ@Z
// FUNCTION: 0x442f70 ?Remove@?$CVarArray@VCGfxList@@@@QAEXJJ@Z

// FUNCTION: 0x43faa0 ??0CVector@@QAE@ABU_D3DVECTOR@@@Z
CVector::CVector(const D3DVECTOR& rvVec)
    : D3DVECTOR(rvVec)
{
}

// FUNCTION: 0x43e820
SGfxElem4424e0* CAoAGfx::GetUnk2af0(int iIndex)
{
    if (iIndex >= (int)m_a2af0.m_uCount)
        return NULL;
    return &m_a2af0.m_pacList[iIndex];
}

// FUNCTION: 0x43cc90
void CAoAGfx::ClearGunshotNotify()
{
    if (g_pcGunshots)
        g_pcGunshots->ClearNotify(m_p2c94);
}

// FUNCTION: 0x441a90
CDxMeshMgr* CAoAGfx::GetMeshMgr()
{
    return m_pcMeshMgr;
}

// FUNCTION: 0x43e280
void CAoAGfx::ResetProjection()
{
#line 1697
    AOA_ASSERT(IsActive());
    CDx3DSurface* pcSurface = &m_c3DSurface;
    pcSurface->SetProjection(g_fGfxFov, 10.0f, 65000.0f, false);
    m_c2c10.SetViewDist(pcSurface->GetViewDist());
    m_p45d8->m_fViewDist = pcSurface->GetViewDist();
    m_pcStarMap->m_fViewDist = pcSurface->GetViewDist();
}

// FUNCTION: 0x43b140
void CAoAGfx::UpdateShipName(CGameShip* pcShip)
{
    if (!m_bActive || pcShip == NULL)
        return;
    for (int i = 0; i < (int)m_a2cb8.m_uCount; i++)
    {
        SGfxElem465d00* pcTag = &m_a2cb8.m_pacList[i];
        if (pcTag->m_dwShipId == pcShip->m_dwNetId)
        {
            if (pcShip->Unknown3())
                pcTag->m_dwTextId = m_pTextMgr->FindText(pcShip->m_szName, 2);
            return;
        }
    }
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: 0x443360 ??_ECGfxElem26f4@@QAEPAXI@Z
// FUNCTION: 0x443830 ??1SGfxPoly@@QAE@XZ
// FUNCTION: 0x443860 ??_ECGfxList@@QAEPAXI@Z
// FUNCTION: 0x4439b0 ?Add@?$CVarArray@USGfxElem441ce0@@@@QAEIIPBUSGfxElem441ce0@@@Z
// FUNCTION: 0x456650 ?Remove@?$CVarArray@USGfxElem443260@@@@QAEXJJ@Z
// FUNCTION: 0x465d00 ?Remove@?$CVarArray@USGfxElem465d00@@@@QAEXJJ@Z
