// GDI font and text helper (original: D:\dv\aoa\src\GfxCode\GdiFont.cpp).
#include "../AoAClientCode/StdAfx.h"
#include "../UtilCode/AoAAssert.hpp"
#include "../DirectXCode/DxSurface.hpp"
#include "GdiFont.hpp"

// FUNCTION: 0x410300 ??4CStr@@QAEXABV0@@Z
// (inline in Str.hpp)

// FUNCTION: 0x50a250 ??0CGfx50a250@@QAE@XZ
CGfx50a250::CGfx50a250()
{
    CStr cUnused; // the exe has an exception frame with nothing in it
    m_hFont = NULL;
    m_pcSurface = NULL;
    m_bRecreate = true;
    m_bBold = 0;
    m_bItalic = 0;
    m_bUnderline = 0;
    m_bStrikeOut = 0;
    m_bColorSet = 0;
    m_sColor.Set(0xa0, 0xa0, 0xf0, 0);
    m_dwColor = m_sColor.GetRef();
    m_iHeight = 0;
    m_iWidth = 0;
    m_iSize = 0;
    m_iPixels = 0;
    m_iSpacing = 0;
}

// FUNCTION: 0x50a300 ??0CGfx50a250@@QAE@PBDHH@Z
CGfx50a250::CGfx50a250(const char* pcName, int iSize, int iWidth)
{
    m_hFont = NULL;
    m_pcSurface = NULL;
    m_bRecreate = true;
    m_bBold = 0;
    m_bItalic = 0;
    m_bUnderline = 0;
    m_bStrikeOut = 0;
    m_bColorSet = 0;
    m_iSpacing = 0;
    m_sColor.Set(0xa0, 0xa0, 0xf0, 0);
    m_dwColor = m_sColor.GetRef();
    Create(CStr(pcName), iSize, iWidth);
}

// FUNCTION: 0x50a400 ??1CGfx50a250@@QAE@XZ
CGfx50a250::~CGfx50a250()
{
    if (m_hFont)
        DeleteObject(m_hFont);
    m_hFont = NULL;
}

// FUNCTION: 0x50a430
void CGfx50a250::SetSurface(CDxSurface* pcSurface)
{
#line 53
    AOA_ASSERT(pcSurface);
    m_pcSurface = pcSurface;
    if (!m_hFont && !m_cName.IsEmpty())
        Create(m_cName, m_iSize, m_iWidth);
}

// FUNCTION: 0x50a490 ?Free@CGfx50a250@@QAEXXZ
void CGfx50a250::Free()
{
    if (m_hFont)
        DeleteObject(m_hFont);
    m_hFont = NULL;
}

// FUNCTION: 0x50a4b0 ?Create@CGfx50a250@@QAEXABVCStr@@HH@Z
// Near miss: 2 bytes, base and index registers swapped where the surface's vtable of GetDC/ReleaseDC is indexed.
void CGfx50a250::Create(const CStr& rcName, int iSize, int iWidth)
{
    Free();
    m_cName = rcName;
    m_iWidth = iWidth;
    m_iSize = iSize;
    m_iHeight = iSize + 3;
    m_iPixels = MulDiv(iSize, 96, 72);
    memset(m_aiCharWidth, 0, sizeof(m_aiCharWidth));
    if (m_pcSurface)
    {
        HDC hDC = m_pcSurface->GetDC();
        if (hDC)
        {
            m_hFont = CreateFont(m_iPixels, m_iWidth, 0, 0, m_bBold ? FW_BOLD : FW_DONTCARE, m_bItalic, m_bUnderline,
                m_bStrikeOut, 0, 0, 0, 0, 0, m_cName.Str());
#line 96
            AOA_ASSERT(m_hFont != NULL);
            HGDIOBJ hOldFont = GetCurrentObject(hDC, OBJ_FONT);
            SelectObject(hDC, m_hFont);
            if (!GetCharWidth(hDC, 0, 255, m_aiCharWidth))
            {
                char* pcMsg;
                FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL, GetLastError(),
                    MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (char*)&pcMsg, 0, NULL);
                g_cLog.Printf("ERROR: %s", pcMsg);
                LocalFree(pcMsg);
#line 116
                AOA_ASSERT(false);
            }
            TEXTMETRIC tm;
            GetTextMetrics(hDC, &tm);
            m_iWidth = tm.tmAveCharWidth;
            m_iPixels = tm.tmHeight;
            m_iHeight = tm.tmHeight + tm.tmInternalLeading;
            SelectObject(hDC, hOldFont);
            m_pcSurface->ReleaseDC(hDC);
            m_bRecreate = false;
        }
    }
}

// FUNCTION: 0x50a7f0 ??0CGdiText@@QAE@XZ
CGdiText::CGdiText()
{
    m_hDC = NULL;
    m_dwColor = 0;
    m_hFont = NULL;
    m_bUnk448 = false;
    m_bChanged = false;
    m_pcDefFont = NULL;
}

// FUNCTION: 0x50a820 ?SetColor@CGdiText@@QAEXK@Z
void CGdiText::SetColor(unsigned long dwColor)
{
    dwColor &= 0xffffff;
    if (dwColor != m_dwColor)
    {
        m_dwColor = dwColor;
        SetTextColor(m_hDC, dwColor);
    }
}

// FUNCTION: 0x50ab70 ?GetHandle@CGfx50a250@@QAEPAUHFONT__@@XZ
// Near miss: not emitted, SetFont expands it.
// FUNCTION: 0x50abb0 ??4CGfx50a250@@QAEAAV0@ABV0@@Z
inline CGfx50a250& CGfx50a250::operator=(const CGfx50a250& rcFont)
{
    Free();
    m_iHeight = rcFont.m_iHeight;
    m_bBold = rcFont.m_bBold;
    m_bItalic = rcFont.m_bItalic;
    m_bUnderline = rcFont.m_bUnderline;
    m_bStrikeOut = rcFont.m_bStrikeOut;
    m_bColorSet = rcFont.m_bColorSet;
    m_iSpacing = rcFont.m_iSpacing;
    m_sColor = rcFont.m_sColor;
    m_dwColor = rcFont.m_dwColor;
    m_pcSurface = rcFont.m_pcSurface;
    m_cName = rcFont.m_cName;
    m_iSize = rcFont.m_iSize;
    m_iWidth = rcFont.m_iWidth;
    m_bRecreate = true;
    return *this;
}

// FUNCTION: 0x50a840 ?SetFont@CGdiText@@QAEXPAVCGfx50a250@@@Z
// Near miss: the exe expands the first GetHandle in full and calls the second; we expand both around a called Update.
void CGdiText::SetFont(CGfx50a250* pcFont)
{
    if (pcFont->m_bColorSet)
        SetColor(pcFont->m_dwColor);
    if (m_pcDefFont && (pcFont->m_cName.IsEmpty() || *m_pcDefFont == *pcFont))
    {
        if (!pcFont->m_bColorSet)
            SetColor(m_pcDefFont->m_dwColor);
        if (!m_pcDefFont || m_pcDefFont->m_cName.IsEmpty())
            return;
        if (*m_pcDefFont == m_cFont && !m_bChanged)
            return;
        m_cFont = *m_pcDefFont;
        m_hFont = m_pcDefFont->GetHandle();
    }
    else
    {
        if (m_cFont == *pcFont && !m_bChanged)
            return;
        m_cFont = *pcFont;
        m_hFont = pcFont->GetHandle();
    }
    SelectObject(m_hDC, m_hFont);
    SetTextCharacterExtra(m_hDC, m_cFont.m_iSpacing);
    m_bChanged = false;
}
