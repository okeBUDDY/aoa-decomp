#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_InfoWin.cpp"
// AoAClientCode\AoA_InfoWin.cpp: a window that shows a picture from hud.aoa.
// Placeholder names.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoA_InfoWin.hpp"
#include "AoA_Notify.hpp"

// SYNTHETIC: AOA_2_8_0 0x413b90
// $E
// SYNTHETIC: AOA_2_8_0 0x413bc0
// $E
// GLOBAL: AOA_2_8_0 0x5e2e48
static CStr s_acImageNames[CInfoWin::ceNumImages] = { "aoa.tga" };

// FUNCTION: AOA_2_8_0 0x413be0
// ??0CInfoWin@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x413cc0
// ??_GCInfoWin@@UAEPAXI@Z
CInfoWin::CInfoWin()
{
    m_apcImages.SetGrowBy(1);
    m_apcImages.SetSize(ceNumImages);
    int iCount = m_apcImages.GetCount();
    for (int i = 0; i < iCount; i++)
        m_apcImages[i] = new CDxSurface;
    SetTimed(true, 3000);
}

// FUNCTION: AOA_2_8_0 0x413ce0
// ??1CInfoWin@@UAE@XZ
CInfoWin::~CInfoWin()
{
    int iCount = m_apcImages.GetCount();
    for (int i = 0; i < iCount; i++)
    {
        if (m_apcImages[i])
        {
            delete m_apcImages[i];
            m_apcImages[i] = NULL;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x413d90
// ?DrawBackground@CInfoWin@@UAE_NXZ
bool CInfoWin::DrawBackground()
{
    m_pcSurface->FillArea(0);
    return true;
}

// FUNCTION: AOA_2_8_0 0x413db0
// ?ClearDirty@CInfoWin@@UAE_NXZ
bool CInfoWin::ClearDirty()
{
    if (m_bDirty)
    {
        CDxSurface* pcImage = m_apcImages[0];
        if (pcImage->m_bLocked)
        {
            POINT pt;
            pt.x = m_rcClient.left;
            pt.y = m_rcClient.top;
            pcImage->Blit(m_pcSurface, &pt, NULL);
        }
        m_bDirty = false;
    }
    return true;
}

// FUNCTION: AOA_2_8_0 0x413e10
// ?SetSize@CInfoWin@@UAE_NHH_N@Z
bool CInfoWin::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    CDxSurface* pcImage = m_apcImages[0];
    if (pcImage && pcImage->m_bLocked)
    {
        iWidth = pcImage->m_dwSurfWidth + m_sBorder.right + m_sBorder.left;
        iHeight = pcImage->m_dwSurfHeight + m_sBorder.bottom + m_sBorder.top;
    }
    return CGfxWinBase::SetSize(iWidth, iHeight, bRedraw);
}

// FUNCTION: AOA_2_8_0 0x413e80
// ?SetGfxEngine@CInfoWin@@UAEXPAX@Z
void CInfoWin::SetGfxEngine(void* pcGfxEngine)
{
    if (m_pcGfxEngine)
        return;
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    CStr cFile("hud.aoa");
    CDataHandler cData(cFile.m_pcStr, 0);
    if (!cData.IsValid())
    {
        g_cLog.Printf("ERROR[%s]: unable to locate <%s>", "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_InfoWin.cpp", cFile.Str());
        return;
    }
    char* pcData = cData.GetEntry(s_acImageNames[0].Str(), NULL);
    if (!pcData)
    {
        g_cLog.Printf("ERROR[%s]: unable to locate [%s] from [%s]", "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_InfoWin.cpp",
            s_acImageNames[0].Str(), cFile.Str());
        return;
    }
    CDxSurface* pcImage = m_apcImages[0];
    pcImage->SetName(s_acImageNames[0].Str());
    bool bLoaded = pcImage->LoadFile((const char*)pcData, true, false);
    delete pcData;
    if (!bLoaded)
    {
        g_cLog.Printf("ERROR[%s]: unable to create target win frame", "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_InfoWin.cpp");
        pcImage->Free();
        return;
    }
    SetSize(pcImage->m_dwSurfWidth, pcImage->m_dwSurfHeight, true);
    pcImage->SetTransparencyColor(0, 0, 0);
    pcImage->m_bOpaque = false;
}

void CInfoWin::SetSurface(unsigned long dwArg)
{
}
