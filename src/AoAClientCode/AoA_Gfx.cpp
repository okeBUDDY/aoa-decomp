// D:\dv\aoa\src\AoAClientCode\AoA_Gfx.cpp (0x43a0e0-0x43d240). Only the
// constructor and destructor are here so far.
#include "StdAfx.h"
#include "../UtilCode/NoThrowDelete.hpp"
// Not used here: the number of declarations decides the order of two reloads in 0x441fb0.
#include "../UtilCode/Timer.hpp"      // unused
#include "AoAScene.h"
#include "../UtilCode/AoAAssert.hpp"
#include "AoAGame.h"
#include "../DirectXCode/DxGunHeatDisplay.hpp"
#include "../DirectXCode/DxGunshot.hpp"
#include "../DirectXCode/DxShotHit.hpp"
#include "../DirectXCode/DxStarBkg.hpp"
#include "../DirectXCode/DxTgtIcon.hpp"
#include "../DirectXCode/DxBillboard.hpp"
#include "../DirectXCode/DxTrails.hpp"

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
    m_pcProjector = new CPointProjector;
    m_pcAppFont = new CGfx50a250;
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
    m_p2c88 = new CDxBillboardMgr;
    m_p2c88->Init(this);
    m_p2c8c = new CDxTgtIcon;
    m_p2c90 = new CDxGunshot;
    m_p2c94 = new CDxShotHit;
    m_bZones = false;
    m_bShowZones = true;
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
    m_p45b0 = new CDxTrails;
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
    SAFE_DELETE(m_pcAppFont);
    SAFE_DELETE(m_pcProjector);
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
// FUNCTION: 0x4417f0 ??1?$CVarArray@VCGfxZone@@@@QAE@XZ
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
    m_pcProjector->m_fViewDist = pcSurface->GetViewDist();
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

// The flight input flags (0x5e3904).
struct SFlightInput
{
    DWORD m_dwUnk0 : 10;
    DWORD m_bSimpleZones : 1;       // bit 10 draw the zones as frames
};
extern SFlightInput g_sFlightInput;  // 0x5e3904

D3DMATRIX IdentityMatrix();                                             // 0x518260

// FUNCTION: 0x441090 ?AddZone@CAoAGfx@@QAEXPBVCGfxBox@@@Z
void CAoAGfx::AddZone(const CGfxBox* pcBox)
{
    if (!m_bActive)
        return;
    for (unsigned int i = 0; i < m_aZones.GetCount(); i++)
    {
        const CVector& rvMin = m_aZones[i].m_cBox.m_vMin;
        const CVector& rvMax = m_aZones[i].m_cBox.m_vMax;
        if (rvMin.x == pcBox->m_vMin.x && rvMin.y == pcBox->m_vMin.y && rvMin.z == pcBox->m_vMin.z
            && rvMax.x == pcBox->m_vMax.x && rvMax.y == pcBox->m_vMax.y && rvMax.z == pcBox->m_vMax.z)
            return;
    }

    CGfxZone& rcZone = m_aZones[m_aZones.AddNew(1)];
    rcZone.m_cBox = *pcBox;
    rcZone.m_bInUse = true;
    if ((BYTE)g_sFlightInput.m_bSimpleZones)
    {
        rcZone.m_bFrame = true;
        rcZone.m_cFrame.SetBox(&rcZone.m_cBox, 0xff0000ff);
        rcZone.m_cCube.InitSimple(&rcZone.m_cBox);
        rcZone.m_cCube.LoadTexture();
    }
    else
    {
        rcZone.m_bFrame = false;
        rcZone.m_cCube.InitWavy(&rcZone.m_cBox);
        rcZone.m_cCube.LoadTexture();
    }
    m_bZones = true;
}

// FUNCTION: 0x4411f0 ?DrawZones@CAoAGfx@@QAEXXZ
// Near miss: 191 bytes, only which registers hold this, the device and the loop's values.
void CAoAGfx::DrawZones()
{
    if (!m_bZones || !m_bShowZones)
        return;

    m_pImageMgr->Unknown534390();
    IDirect3DDevice7* piDevice = m_c3DSurface.m_pDevice;
    piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, &IdentityMatrix());
    CDxStageStates& rcStageStates = m_c3DSurface.m_cStageStates;
    if ((BYTE)g_sFlightInput.m_bSimpleZones)
        rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_SELECTARG2);
    else
    {
        rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
        rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    }
    rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    rcStageStates.Set(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    rcStageStates.Set(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    for (unsigned int i = 0; i < m_aZones.GetCount(); i++)
    {
        m_pImageMgr->Unknown534390();
        CGfxZone& rcZone = m_aZones[i];
        if (rcZone.m_bInUse)
        {
            if (rcZone.m_bFrame)
                rcZone.m_cFrame.Draw(piDevice, false);
            else
                rcZone.m_cCube.Draw(piDevice);
        }
    }
}

// Out-of-line copies of inline and template code that the linker kept
// from this obj (or from an earlier obj with the same code):
// FUNCTION: 0x441fb0 ?Add@?$CVarArray@VCGfxZone@@@@QAEIIPBVCGfxZone@@@Z
// FUNCTION: 0x442490 ??4CGfxBox@@QAEAAV0@ABV0@@Z
// FUNCTION: 0x443950 ??4CDxRoundBox@@QAEAAV0@ABV0@@Z
// FUNCTION: 0x4433c0 ??0CGfxZone@@QAE@XZ
// FUNCTION: 0x443420 ??1CGfxZone@@QAE@XZ
// FUNCTION: 0x443360 ??_ECGfxZone@@QAEPAXI@Z
// FUNCTION: 0x443830 ??1SGfxPoly@@QAE@XZ
// FUNCTION: 0x443860 ??_ECGfxList@@QAEPAXI@Z
// FUNCTION: 0x4439b0 ?Add@?$CVarArray@USGfxElem441ce0@@@@QAEIIPBUSGfxElem441ce0@@@Z
// FUNCTION: 0x465d00 ?Remove@?$CVarArray@USGfxElem465d00@@@@QAEXJJ@Z
