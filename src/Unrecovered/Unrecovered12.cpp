// GUESS: a file of the original project that can't be recovered. Only a message
// map and an event sink map of a dialog are left of it in 2.9.2, and 8 bytes
// that nothing refers to; the linker dropped the rest. It was linked behind
// AoAMainWnd.cpp. All names here are ours. See docs/guesses.md.
#include "StdAfx.h"

// (the damage display behind it starts at a place that 8 divides)

// A dialog with ActiveX controls, like the pages of the character window.
class CUnrecoveredDlg : public CDialog {
 public:
  afx_msg void OnClose();

  DECLARE_MESSAGE_MAP()
  DECLARE_EVENTSINK_MAP()
};

BEGIN_MESSAGE_MAP(CUnrecoveredDlg, CDialog)
ON_WM_CLOSE()
END_MESSAGE_MAP()

BEGIN_EVENTSINK_MAP(CUnrecoveredDlg, CDialog)
END_EVENTSINK_MAP()

void CUnrecoveredDlg::OnClose() { CDialog::OnClose(); }
