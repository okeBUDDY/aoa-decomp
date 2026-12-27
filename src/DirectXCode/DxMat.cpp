#line 2 "D:\\dv\\aoa\\Src\\DirectXCode\\DxMat.cpp"
#include "Str.hpp"
#include "WinTypes.hpp"
#include "Dx7Api.hpp"
#include "DxMat.hpp"

// GLOBAL: AOA_2_8_0 0x607844
unsigned int CDxMatMgr::s_uNextID = 0;
// GLOBAL: AOA_2_8_0 0x607848
static CDxMat* g_pcUsedMat = NULL;          // the device's material

// FUNCTION: AOA_2_8_0 0x535ae0
// ?SetColor@CDxMat@@UAEXPBUSGfxColor@@K@Z
void CDxMat::SetColor(const SGfxColor* psColor, DWORD dwWhich)
{
    switch (dwWhich)
    {
    case CGfxMat::ceColor16:
        SetDiffuse(*psColor);
        break;
    case CGfxMat::ceColor12:
        SetAmbient(*psColor);
        break;
    case CGfxMat::ceColor1a:
        SetSpecular(*psColor);
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x535ca0
// ?SetAmount@CDxMat@@UAEXGK@Z
void CDxMat::SetAmount(WORD wAmount, DWORD dwWhich)
{
    switch (dwWhich)
    {
    case CGfxMat::ceAmount0c:
        m_bChanged = true;
        m_sMat.power = wAmount / 100.0f;
        break;
    case CGfxMat::ceAmount10:
        {
            D3DMATERIAL7* psMat = &m_sMat;
            float fAmount = wAmount / 100.0f;
            psMat->emissive.r = fAmount * psMat->diffuse.r;
            psMat->emissive.g = fAmount * psMat->diffuse.g;
            psMat->emissive.b = fAmount * psMat->diffuse.b;
            psMat->emissive.a = fAmount * psMat->diffuse.a;
            m_bChanged = true;
        }
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x535d10
// ??1CDxMat@@QAE@XZ
CDxMat::~CDxMat()
{
#line 41
    AOA_ASSERT(m_pcMgr == NULL);
}

void CDxMat::SetMgr(CDxMatMgr* pcMgr)
{
#line 50
    AOA_ASSERT(pcMgr);
    AOA_ASSERT(m_pcMgr == NULL);
    m_pcMgr = pcMgr;
}

void CDxMat::ClearMgr(CDxMatMgr* pcMgr)
{
#line 60
    AOA_ASSERT(m_pcMgr == pcMgr);
    m_pcMgr = NULL;
}

// FUNCTION: AOA_2_8_0 0x535d90
// ?SetDiffuse@CDxMat@@QAEXABUSGfxColor@@@Z
void CDxMat::SetDiffuse(const SGfxColor& rsColor)
{
    m_sMat.diffuse = SDxColorValue(rsColor);
    m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x535e20
// ?SetAmbient@CDxMat@@QAEXABUSGfxColor@@@Z
void CDxMat::SetAmbient(const SGfxColor& rsColor)
{
    m_sMat.ambient = SDxColorValue(rsColor);
    m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x535eb0
// ?Use@CDxMat@@QAEX_N@Z
void CDxMat::Use(bool bForce)
{
    if (m_bChanged || bForce || g_pcUsedMat != this)
    {
        if (g_pcGfx && g_pcGfx->m_c3DSurface.m_pDevice)
        {
            m_bChanged = false;
            g_pcUsedMat = this;
            g_pcGfx->m_c3DSurface.m_pDevice->SetMaterial(&m_sMat);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x535f00
// ??0CDxMatMgr@@QAE@XZ
CDxMatMgr::CDxMatMgr()
{
    m_pcCurrent = NULL;
    s_uNextID = 0;
}

// FUNCTION: AOA_2_8_0 0x535f20
// ??1CDxMatMgr@@QAE@XZ
CDxMatMgr::~CDxMatMgr()
{
    for (CDxMatNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        pcNode->m_pcItem->ClearMgr(this);
}

// FUNCTION: AOA_2_8_0 0x536050
// ?Add@CDxMatMgr@@QAEPAVCDxMat@@ABVCStr@@@Z
CDxMat* CDxMatMgr::Add(const CStr& rcName)
{
    CDxMatNode* pcNode = AddNode();
#line 133
    AOA_ASSERT(pcNode);
    pcNode->SetNodeID(s_uNextID++);
    CDxMat* pcMat = pcNode->m_pcItem;
    pcMat->m_cName.Set(rcName.Str());
    pcMat->SetMgr(this);
    return pcMat;
}

// FUNCTION: AOA_2_8_0 0x536130
// ?Remove@CDxMatMgr@@QAEXPAVCDxMat@@@Z
void CDxMatMgr::Remove(CDxMat* pcMat)
{
    for (CDxMatNode* pcNode = m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_pcItem == pcMat)
            break;
    }
    if (pcNode)
    {
        if (pcNode == m_pcCurrent)
            m_pcCurrent = NULL;
        pcNode->m_pcItem->ClearMgr(this);
        pcNode->DeleteNode();
    }
}

// TEMPLATE: AOA_2_8_0 0x5361a0
// ?AddNode@?$CLinkIDList@VCDxMat@@I@@QAEPAV?$CLinkIDNode@VCDxMat@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x536320
// ??_G?$CLinkIDNode@VCDxMat@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f41c
// class CLinkIDNode<CDxMat, unsigned int>
