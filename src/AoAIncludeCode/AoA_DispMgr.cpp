// The disposition manager (original: D:\dv\aoa\Src\AoAIncludeCode\AoA_DispMgr.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "DataStream.hpp"
#include "DxSurface.hpp"
#include "AoA_DispMgr.hpp"
#pragma hdrstop
#line 10 "D:\\dv\\aoa\\Src\\AoAIncludeCode\\AoA_DispMgr.cpp"

#define DISPMGR_FILE "D:\\dv\\aoa\\Src\\AoAIncludeCode\\AoA_DispMgr.cpp"
#define DISPMGR_ASSERT(e, line) \
    if (!(e)) { g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN", #e, DISPMGR_FILE, line); _exit(2); }

// what the saved data starts with (names from the assert texts)
const uint32 DISPINFODATA_ID  = 0xd12917f0;
const uint32 DISPINFODATA_VER = 0x10001;
const uint32 DISPMGRDATA_ID   = 0xd1298680;
const uint32 DISPMGRDATA_VER  = 0x10001;

// SYNTHETIC: AOA_2_8_0 0x49b140
// $E
// SYNTHETIC: AOA_2_8_0 0x49b160
// $E
// GLOBAL: AOA_2_8_0 0x5d16dc
int g_iVersionMajor = 2;
// GLOBAL: AOA_2_8_0 0x5d16e0
int g_iVersionMinor = 8;
// GLOBAL: AOA_2_8_0 0x5e3b40
int g_iVersionBuild;
// GLOBAL: AOA_2_8_0 0x5e3b48
CDispMgr g_cDispMgr;

// FUNCTION: AOA_2_8_0 0x49b170
// ??1CDispMgr@@QAE@XZ

void SDispInfo::Write(CDataStream& rcStream)
{
    rcStream.Write(DISPINFODATA_ID);
    rcStream.Write(DISPINFODATA_VER);
    rcStream.Write((uint32)m_bShown);
}

void SDispInfo::Read(CDataStream& rcStream)
{
    uint32 uID;
    rcStream.Read(uID);
    DISPMGR_ASSERT(uID == DISPINFODATA_ID, 38);
    uint32 uVer;
    rcStream.Read(uVer);
    DISPMGR_ASSERT(uVer == DISPINFODATA_VER, 42);
    uint32 uShown;
    rcStream.Read(uShown);
    m_bShown = uShown != 0;
}

// FUNCTION: AOA_2_8_0 0x49b1b0
// ??0CDispMgr@@QAE@XZ
CDispMgr::CDispMgr()
{
    m_cInfos.SetGrowBy(1);
    m_cInfos.SetSize(DISP_COUNT);
    for (unsigned int i = 0; i < m_cInfos.GetCount(); i++)
        Show(i, true);
    Show(DISP_NONE, false);
    m_cInfos[DISP_FRIENDLY].SetColor(0, 127, 255);
    m_cInfos[DISP_UNFRIENDLY].SetColor(255, 255, 0);
    m_cInfos[DISP_NEUTRAL].SetColor(255, 255, 255);
    m_cInfos[DISP_HOSTILE].SetColor(255, 0, 0);
    m_cInfos[DISP_ALLIED].SetColor(0, 255, 0);
    m_cInfos[DISP_USER1].SetColor(112, 255, 253);
    m_cInfos[DISP_USER2].SetColor(234, 112, 255);
    m_cInfos[DISP_USER3].SetColor(254, 112, 124);
    m_cInfos[DISP_USER4].SetColor(255, 191, 112);
    m_cInfos[DISP_USER5].SetColor(110, 173, 255);
    m_cInfos[DISP_NONE].SetColor(255, 0, 255);
    SetName(DISP_FRIENDLY, 'F', "Friendly");
    SetName(DISP_UNFRIENDLY, 'U', "Unfriendly");
    SetName(DISP_NEUTRAL, 'N', "Neutral");
    SetName(DISP_HOSTILE, 'H', "Hostile");
    SetName(DISP_ALLIED, 'A', "Allied");
    SetName(DISP_USER1, '1', "User1");
    SetName(DISP_USER2, '2', "User2");
    SetName(DISP_USER3, '3', "User3");
    SetName(DISP_USER4, '4', "User4");
    SetName(DISP_USER5, '5', "User5");
    SetName(DISP_USER5, '5', "User5");
    SetName(DISP_NONE, 'X', "None");
}

// FUNCTION: AOA_2_8_0 0x49b5e0
// ?Write@CDispMgr@@QAEXAAVCDataStream@@@Z
void CDispMgr::Write(CDataStream& rcStream)
{
    rcStream.Write(DISPMGRDATA_ID);
    rcStream.Write(DISPMGRDATA_VER);
    rcStream.Write((uint32)m_cInfos.GetCount());
    for (unsigned int i = 0; i < m_cInfos.GetCount(); i++)
        m_cInfos[i].Write(rcStream);
}

// FUNCTION: AOA_2_8_0 0x49b8f0
// ?Read@CDispMgr@@QAEXAAVCDataStream@@@Z
void CDispMgr::Read(CDataStream& rcStream)
{
    uint32 uID;
    rcStream.Read(uID);
    DISPMGR_ASSERT(uID == DISPMGRDATA_ID, 131);
    uint32 uVer;
    rcStream.Read(uVer);
    DISPMGR_ASSERT(uVer == DISPMGRDATA_VER, 135);
    uint32 uCount;
    rcStream.Read(uCount);
    if (m_cInfos.GetCount() < uCount)
        m_cInfos.Add(uCount - m_cInfos.GetCount(), NULL);
    for (unsigned int i = 0; i < uCount; i++)
        m_cInfos[i].Read(rcStream);
}

// FUNCTION: AOA_2_8_0 0x49bcc0
// ?SetName@CDispMgr@@QAEXHDPBD@Z
void CDispMgr::SetName(int iDisp, char cKey, const char* pcName)
{
    if (cKey >= 'a' && cKey <= 'z')
        cKey += 'A' - 'a';
    m_cInfos[iDisp].m_acKey[0] = cKey;
    m_cInfos[iDisp].m_cName = pcName;
}

// FUNCTION: AOA_2_8_0 0x49bd00
// ?Find@CDispMgr@@QAEID@Z
unsigned int CDispMgr::Find(char cKey)
{
    if (cKey >= 'a' && cKey <= 'z')
        cKey += 'A' - 'a';
    for (unsigned int i = 0; i < m_cInfos.GetCount(); i++)
        if (m_cInfos[i].m_acKey[0] == cKey)
            return i;
    return DISP_NONE;
}

// The lines of kinds 1 and 4 are placed by their end and their length: with plain iX - 1 and iX - 2 VC6 keeps those values for
// the pixels, where the exe works them out again.
// FUNCTION: AOA_2_8_0 0x49bd40
// ?DrawMark@CDispMgr@@QAEXHHPAVCDxSurface@@HH@Z
void CDispMgr::DrawMark(int iKind, int iDisposition, CDxSurface* pcSurface, int iX, int iY)
{
    DWORD dwColor = m_cInfos[iDisposition].m_asColors[0].m_dwPacked;
    DWORD dwDark = m_cInfos[iDisposition].m_asColors[1].m_dwPacked;
    switch (iKind)
    {
    case 10:
        pcSurface->DrawVLine(iX, iY - 1, 3, dwColor);
        pcSurface->DrawHLine(iX - 1, iY, 3, dwColor);
        break;
    case 11:
        pcSurface->DrawPixel(iX, iY, dwColor);
        break;
    case 1:
    {
        int iLen = 3;
        pcSurface->DrawVLine(iX, iY + 2 - iLen, iLen, dwColor);
        pcSurface->DrawHLine(iX + 2 - iLen, iY, iLen, dwColor);
        pcSurface->DrawPixel(iX - 1, iY - 1, dwDark);
        pcSurface->DrawPixel(iX + 1, iY - 1, dwDark);
        pcSurface->DrawPixel(iX - 1, iY + 1, dwDark);
        pcSurface->DrawPixel(iX + 1, iY + 1, dwDark);
        break;
    }
    case 8:
        pcSurface->DrawPixel(iX, iY, dwColor);
        pcSurface->DrawPixel(iX, iY - 1, dwColor);
        pcSurface->DrawPixel(iX, iY - 2, dwColor);
        pcSurface->DrawPixel(iX - 1, iY + 1, dwColor);
        pcSurface->DrawPixel(iX - 2, iY + 2, dwColor);
        pcSurface->DrawPixel(iX + 1, iY + 1, dwColor);
        pcSurface->DrawPixel(iX + 2, iY + 2, dwColor);
        break;
    case 9:
        pcSurface->DrawHLine(iX - 2, iY - 1, 5, dwColor);
        pcSurface->DrawHLine(iX - 1, iY, 3, dwColor);
        pcSurface->DrawPixel(iX, iY + 1, dwColor);
        break;
    case 3:
        pcSurface->DrawPixel(iX - 2, iY, dwColor);
        pcSurface->DrawPixel(iX + 2, iY, dwColor);
        pcSurface->DrawPixel(iX - 1, iY - 1, dwColor);
        pcSurface->DrawPixel(iX + 1, iY - 1, dwColor);
        pcSurface->DrawPixel(iX - 1, iY + 1, dwColor);
        pcSurface->DrawPixel(iX + 1, iY + 1, dwColor);
        pcSurface->DrawPixel(iX, iY - 2, dwColor);
        pcSurface->DrawPixel(iX, iY + 2, dwColor);
        break;
    case 7:
        pcSurface->DrawPixel(iX - 2, iY - 2, dwColor);
        pcSurface->DrawPixel(iX + 2, iY - 2, dwColor);
        pcSurface->DrawPixel(iX - 1, iY - 1, dwColor);
        pcSurface->DrawPixel(iX + 1, iY - 1, dwColor);
        pcSurface->DrawPixel(iX, iY, dwColor);
        pcSurface->DrawPixel(iX - 1, iY + 1, dwColor);
        pcSurface->DrawPixel(iX + 1, iY + 1, dwColor);
        pcSurface->DrawPixel(iX - 2, iY + 2, dwColor);
        pcSurface->DrawPixel(iX + 2, iY + 2, dwColor);
        break;
    case 2:
        pcSurface->DrawVLine(iX, iY - 2, 5, dwColor);
        pcSurface->DrawHLine(iX - 2, iY, 5, dwColor);
        break;
    case 4:
    {
        int iLen = 5;
        pcSurface->DrawPixel(iX - 1, iY - 1, dwColor);
        pcSurface->DrawPixel(iX + 1, iY - 1, dwColor);
        pcSurface->DrawPixel(iX, iY - 2, dwColor);
        pcSurface->DrawVLine(iX + 3 - iLen, iY, 2, dwColor);
        pcSurface->DrawVLine(iX + 2, iY, 2, dwColor);
        pcSurface->DrawHLine(iX + 3 - iLen, iY + 2, iLen, dwColor);
        break;
    }
    case 5:
        pcSurface->DrawVLine(iX - 2, iY - 1, 3, dwColor);
        pcSurface->DrawVLine(iX + 2, iY - 1, 3, dwColor);
        pcSurface->DrawHLine(iX - 1, iY, 3, dwColor);
        pcSurface->DrawVLine(iX, iY - 2, 5, dwColor);
        break;
    case 6:
        pcSurface->DrawHLine(iX - 1, iY - 2, 3, dwColor);
        pcSurface->DrawHLine(iX - 1, iY + 2, 3, dwColor);
        pcSurface->DrawVLine(iX - 2, iY - 1, 3, dwColor);
        pcSurface->DrawVLine(iX + 2, iY - 1, 3, dwColor);
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x49c1e0
// ?PackColors@CDispMgr@@QAEXPAVCDxSurface@@@Z
void CDispMgr::PackColors(CDxSurface* pcSurface)
{
    for (unsigned int i = 0; i < m_cInfos.GetCount(); i++)
    {
        SDispInfo* psInfo = &m_cInfos[i];
        pcSurface->PackColor(&psInfo->m_asColors[0]);
        pcSurface->PackColor(&psInfo->m_asColors[1]);
    }
}

// TEMPLATE: AOA_2_8_0 0x49c350
// ?Remove@?$CVarArray@USDispInfo@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x49c4d0
// ?Add@?$CVarArray@USDispInfo@@@@QAEIIPBUSDispInfo@@@Z
// FUNCTION: AOA_2_8_0 0x49c760
// ??1SDispInfo@@QAE@XZ

// FUNCTION: AOA_2_8_0 0x49c790
// ?Scale@SGfxColor@@QAEAAU1@M@Z
SGfxColor& SGfxColor::Scale(float fScale)
{
    float fUsed = fScale > 1.0f ? 1.0f : fScale;
    m_ucRed = (BYTE)(m_ucRed * fUsed + 0.5f);
    m_ucGreen = (BYTE)(m_ucGreen * fUsed + 0.5f);
    m_ucBlue = (BYTE)(m_ucBlue * fUsed + 0.5f);
    m_ucAlpha = (BYTE)(m_ucAlpha * fUsed + 0.5f);
    return *this;
}

// FUNCTION: AOA_2_8_0 0x49c830
// ??0SDispInfo@@QAE@XZ
