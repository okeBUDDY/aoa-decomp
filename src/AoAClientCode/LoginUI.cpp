// Font and scaling shared by the lobby dialogs (0x407740-0x4079F4). The
// original file name is unknown.

// the headers below need these first
#include "StdAfx.h"

#include "LoginDlg.h"

// Size of the dialog template's own font, which the controls were laid out for.
#define TEMPLATE_CHAR_WIDTH 14.0f
#define TEMPLATE_CHAR_ASCENT 13.0f
#define LOGIN_FONT_POINTS 8
#define POINTS_PER_INCH 72

// FUNCTION: AOA_2_8_0 0x407750
CLoginUI::~CLoginUI() { ::DeleteObject(m_hFont); }

void CLoginUI::CreateFont(CWnd* pcParent) {
  LOGFONT sFont;
  CDC* pcDC = pcParent->GetDC();
  sFont.lfHeight =
      -MulDiv(LOGIN_FONT_POINTS, ::GetDeviceCaps(pcDC->m_hDC, LOGPIXELSY),
              POINTS_PER_INCH);
  sFont.lfWidth = 0;
  sFont.lfCharSet = ANSI_CHARSET;
  sFont.lfClipPrecision = CLIP_DEFAULT_PRECIS;
  sFont.lfEscapement = 0;
  strcpy(sFont.lfFaceName, "Arial");
  sFont.lfItalic = 0u;
  sFont.lfStrikeOut = 0u;
  sFont.lfUnderline = 0u;
  sFont.lfOrientation = 0;
  sFont.lfOutPrecision = OUT_DEFAULT_PRECIS;
  sFont.lfPitchAndFamily = DEFAULT_PITCH;
  sFont.lfQuality = DEFAULT_QUALITY;
  sFont.lfWeight = FW_NORMAL;
  m_hFont = ::CreateFontIndirect(&sFont);
}

// Scales the controls of a dialog to the size of its font, so that it looks as
// in the template also with other system fonts.
// FUNCTION: AOA_2_8_0 0x407760
void CLoginUI::Create(int iWidth, CWnd* pcParent) {
  CreateFont(pcParent);

  CWnd* pcWnd = pcParent->GetWindow(GW_CHILD);
  TEXTMETRIC sMetric;
  pcWnd->GetDC()->GetTextMetrics(&sMetric);
  m_fScaleX = TEMPLATE_CHAR_WIDTH / sMetric.tmMaxCharWidth;
  float fScaleY = TEMPLATE_CHAR_ASCENT / sMetric.tmAscent;

  WINDOWPLACEMENT sPlace;
  pcWnd->GetWindowPlacement(&sPlace);
  CRect rcWnd;
  pcWnd->GetWindowRect(&rcWnd);
  POINT sPos;
  sPos.x = (int)(sPlace.rcNormalPosition.left * m_fScaleX);
  sPos.y = (int)(sPlace.rcNormalPosition.top * fScaleY);
  pcWnd->SetWindowPos(NULL, sPos.x, sPos.y, (int)(rcWnd.Width() * m_fScaleX),
                      (int)(rcWnd.Height() * fScaleY), SWP_NOZORDER);
  pcWnd->SendMessage(WM_SETFONT, (WPARAM)m_hFont, TRUE);

  while (pcWnd->GetNextWindow() != NULL) {
    pcWnd = pcWnd->GetNextWindow();
    pcWnd->GetWindowRect(&rcWnd);
    int iW = (int)(rcWnd.Width() * m_fScaleX);
    int iH = (int)(rcWnd.Height() * fScaleY);
    WINDOWPLACEMENT sNext;
    pcWnd->GetWindowPlacement(&sNext);
    POINT sNew;
    sNew.x = (int)(sNext.rcNormalPosition.left * m_fScaleX);
    sNew.y = (int)(sNext.rcNormalPosition.top * fScaleY);
    pcWnd->SetWindowPos(NULL, sNew.x, sNew.y, iW, iH, SWP_NOZORDER);
    pcWnd->SendMessage(WM_SETFONT, (WPARAM)m_hFont, TRUE);
  }
}

// Folded with 0x4C99B0 in the exe.
CLoginUI::CLoginUI() {
  m_hFont = NULL;
  m_fScaleX = 0;
}
