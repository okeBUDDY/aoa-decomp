// D:\dv\aoa\src\AoAClientCode\AoA_Gfx.cpp (0x43a0e0-0x43d240). Only the
// constructor and destructor are here so far.
#include "StdAfx.h"
#include "AoAScene.h"
#include "../UtilCode/AoAAssert.hpp"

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
    m_bUnk26ee = true;
    m_afUnk2b2c[0] = 1.0f;
    m_afUnk2b2c[1] = 100.0f;
    m_afUnk2b2c[2] = 0.0f;
    m_dwUnk2844 = 0;
    m_dwUnk2b38 = 1;
    m_dwUnk45ac = 0;
    m_dwUnk4690 = 0;
    m_a2cd8.SetSize(2);
    m_a2cec.SetSize(2);
    m_p2c9c = new CGfx52fd60;
    m_a2cb8.m_uGrowBy = 32;
    m_a2af0.m_uGrowBy = 3;
    m_pWarning = new CWarningIndicator;
    m_p2c88 = new CGfx51ca50;
    m_p2c88->Init(this);
    m_p2c8c = new CGfx5561e0;
    m_p2c90 = new CGfx531700;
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
