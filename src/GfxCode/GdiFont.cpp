// GDI font and text helper (original: D:\dv\aoa\src\GfxCode\GdiFont.cpp).

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "AoAAssert.hpp"
#include "DxSurface.hpp"
#include "GdiFont.hpp"
#line 11 "D:\\dv\\aoa\\src\\GfxCode\\GdiFont.cpp"

#define DEFAULT_FONT_COLOR 0xA0u, 0xA0u, 0xF0u, 0u
#define LINE_GAP 3
#define SCREEN_DPI 96
#define POINTS_PER_INCH 72
#define LAST_CHAR 255u

// FUNCTION: AOA_2_8_0 0x410300
// ?Copy@CStr@@QAEXABV1@@Z
// (inline in Str.hpp)

// FUNCTION: AOA_2_8_0 0x50A250
// ??0CGdiFont@@QAE@XZ
CGdiFont::CGdiFont() {
  m_hFont = NULL;
#if AOA_VERSION < AOA_2_9_2
  m_pcSurface = NULL;
#endif
  m_bRecreate = true;
  m_bBold = false;
  m_bItalic = false;
  m_bUnderline = false;
  m_bStrikeOut = false;
  m_bColorSet = false;
  m_sColor.Set(DEFAULT_FONT_COLOR);
  m_dwColor = m_sColor.GetRef();
  m_iHeight = 0;
  m_iWidth = 0;
  m_iSize = 0;
  m_iPixels = 0;
  m_iSpacing = 0;
#if AOA_VERSION >= AOA_2_9_2
  m_bUnused2D = false;
#endif
}

// FUNCTION: AOA_2_8_0 0x50A300
// ??0CGdiFont@@QAE@PBDHH@Z
CGdiFont::CGdiFont(const char* pcName, int iSize, int iWidth) {
  m_hFont = NULL;
#if AOA_VERSION < AOA_2_9_2
  m_pcSurface = NULL;
#endif
  m_bRecreate = true;
  m_bBold = false;
  m_bItalic = false;
  m_bUnderline = false;
  m_bStrikeOut = false;
  m_bColorSet = false;
  m_iSpacing = 0;
  m_sColor.Set(DEFAULT_FONT_COLOR);
  m_dwColor = m_sColor.GetRef();
#if AOA_VERSION >= AOA_2_9_2
  m_bUnused2D = false;
#endif
  Create(CStr(pcName), iSize, iWidth);
}

// FUNCTION: AOA_2_8_0 0x50A400
// ??1CGdiFont@@QAE@XZ
CGdiFont::~CGdiFont() {
#if AOA_VERSION >= AOA_2_9_2
  Free();
#else
  if (m_hFont) DeleteObject(m_hFont);
  m_hFont = NULL;
#endif
}

#if AOA_VERSION < AOA_2_9_2
// FUNCTION: AOA_2_8_0 0x50A430
// ?SetSurface@CGdiFont@@QAEXPAVCDxSurface@@@Z
void CGdiFont::SetSurface(CDxSurface* pcSurface) {
#line 53
  AOA_ASSERT(pcSurface);
  m_pcSurface = pcSurface;
  if (!m_hFont && !m_cName.IsEmpty()) Create(m_cName, m_iSize, m_iWidth);
}
#endif

// FUNCTION: AOA_2_8_0 0x50A490
// ?Free@CGdiFont@@QAEXXZ
void CGdiFont::Free() {
  if (m_hFont) DeleteObject(m_hFont);
  m_hFont = NULL;
}

#if AOA_VERSION >= AOA_2_9_2
// GUESS: not in the exe, the linker dropped it. Known from: LocalFree stands
// among the exe's imports between those of the Xaudio library and of
// Dx7Api.cpp, and by the order of its import table one more of GDI32.dll,
// GetCharWidthA, was dropped. Up to 2.8.2 Create has these lines. Made up: that
// they became a function of their own.
void CountCharWidths(HDC hDC, HFONT hFont, int* paiWidths) {
  HGDIOBJ hOldFont = SelectObject(hDC, hFont);
  if (!GetCharWidth(hDC, 0u, LAST_CHAR, paiWidths)) {
    char* pcMsg;
    FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM,
                  NULL, GetLastError(),
                  MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (char*)&pcMsg, 0u,
                  NULL);
    g_cLog.Printf("ERROR: %s", pcMsg);
    LocalFree(pcMsg);
  }
  SelectObject(hDC, hOldFont);
}
#endif

// FUNCTION: AOA_2_8_0 0x50A4B0
// ?Create@CGdiFont@@QAEXABVCStr@@HH@Z
void CGdiFont::Create(const CStr& rcName, int iSize, int iWidth) {
  Free();
#if AOA_VERSION >= AOA_2_9_2
  m_cName = rcName.Str();
#else
  m_cName = rcName;
#endif
  m_iWidth = iWidth;
  m_iSize = iSize;
  m_iHeight = m_iSize + LINE_GAP;
  m_iPixels = MulDiv(iSize, SCREEN_DPI, POINTS_PER_INCH);
  memset(m_aiCharWidth, 0, sizeof(m_aiCharWidth));
#if AOA_VERSION >= AOA_2_9_2
  m_hFont = CreateFont(m_iPixels, m_iWidth, 0, 0,
                       m_bBold ? FW_BOLD : FW_DONTCARE, m_bItalic, m_bUnderline,
                       m_bStrikeOut, 0u, 0u, 0u, 0u, 0u, m_cName.Str());
  m_bRecreate = false;
#else
  if (m_pcSurface) {
    HDC hDC = m_pcSurface->GetDC();
    if (hDC) {
      m_hFont = CreateFont(
          m_iPixels, m_iWidth, 0, 0, m_bBold ? FW_BOLD : FW_DONTCARE, m_bItalic,
          m_bUnderline, m_bStrikeOut, 0u, 0u, 0u, 0u, 0u, m_cName.Str());
#line 96
      AOA_ASSERT(m_hFont != NULL);
      HGDIOBJ hOldFont = GetCurrentObject(hDC, OBJ_FONT);
      SelectObject(hDC, m_hFont);
      if (!GetCharWidth(hDC, 0u, LAST_CHAR, m_aiCharWidth)) {
        char* pcMsg;
        FormatMessage(
            FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM, NULL,
            GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            (char*)&pcMsg, 0u, NULL);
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
#endif
}

// FUNCTION: AOA_2_8_0 0x50A7F0
// ??0CGdiText@@QAE@XZ
CGdiText::CGdiText() {
  m_hDC = NULL;
  m_dwColor = 0u;
  m_hFont = NULL;
  m_bUnused = false;
  m_bChanged = false;
  m_pcDefFont = NULL;
}

// FUNCTION: AOA_2_8_0 0x50A820
// ?SetColor@CGdiText@@QAEXK@Z
void CGdiText::SetColor(unsigned long dwColor) {
  dwColor &= COLOR_RGB_MASK;
  if (dwColor != m_dwColor) {
    m_dwColor = dwColor;
    SetTextColor(m_hDC, dwColor);
  }
}

// FUNCTION: AOA_2_8_0 0x50AB70
// ?GetHandle@CGdiFont@@QAEPAUHFONT__@@XZ
// FUNCTION: AOA_2_8_0 0x50ABB0
// ??4CGdiFont@@QAEAAV0@ABV0@@Z
inline CGdiFont& CGdiFont::operator=(const CGdiFont& rcFont) {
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
#if AOA_VERSION < AOA_2_9_2
  m_pcSurface = rcFont.m_pcSurface;
#endif
#if AOA_VERSION >= AOA_2_9_2
  m_cName = rcFont.m_cName.Str();
#else
  m_cName = rcFont.m_cName;
#endif
  m_iSize = rcFont.m_iSize;
  m_iWidth = rcFont.m_iWidth;
  m_bRecreate = true;
  return *this;
}

// FUNCTION: AOA_2_8_0 0x50A840
// ?SetFont@CGdiText@@QAEXPAVCGdiFont@@@Z
void CGdiText::SetFont(CGdiFont* pcFont) {
  if (pcFont->m_bColorSet) SetColor(pcFont->m_dwColor);
  if (m_pcDefFont && (IsStrEmpty(pcFont->m_cName) || *m_pcDefFont == *pcFont)) {
    if (!pcFont->m_bColorSet) SetColor(m_pcDefFont->m_dwColor);
    if (!m_pcDefFont || IsStrEmpty(m_pcDefFont->m_cName)) return;
    if (*m_pcDefFont == m_cFont && !m_bChanged) return;
    m_cFont = *m_pcDefFont;
    m_hFont = m_pcDefFont->GetHandle();
  } else {
    if (m_cFont == *pcFont && !m_bChanged) return;
    m_cFont = *pcFont;
    m_hFont = pcFont->GetHandle();
  }
#if AOA_VERSION >= AOA_2_9_2
  SelectObject(m_hDC, m_hFont);
#else
  SelectObject(m_hDC, GetFontHandle());
#endif
  SetTextCharacterExtra(m_hDC, m_cFont.GetSpacing());
  m_bChanged = false;
}
