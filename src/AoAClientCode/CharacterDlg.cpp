// The character window of 2.9.2 (IDD 0xC3). The original file name is unknown.
#include "StdAfx.h"

#include "ActiveSkin.h"
#include "CharacterDlg.h"
#include "ClientComm.h"
#include "StationDlg.h"

// ActiveSkin buttons (SkinButton controls)
#define IDC_CHARACTER_ATTRIBUTES 0x561
#define IDC_CHARACTER_SKILLS 0x562
#define IDC_CHARACTER_HISTORY 0x563
#define IDC_CHARACTER_DELETE 0x55F
#define IDC_CHARACTER_FRAME 0x56F  // where the pages sit

// GUESS: not in the exe, the linker dropped it. Known from: GetWindowRect
// stands in front of EnableWindow among the exe's imports, and that one is in
// the first inline function behind the constructor; nothing of MFC42.DLL came
// with it. Made up: the rest.
void GetPageRect(const CWnd* pcFrame, CRect& rcPage) {
  pcFrame->GetWindowRect(&rcPage);
}

// FUNCTION: AOA_2_9_2 0x401000
// ??0CAoA_Character_mfc@@QAE@PAVCWnd@@@Z
CAoA_Character_mfc::CAoA_Character_mfc(CWnd* pcParent)
    : CDialog(IDD_CHARACTER, pcParent),
      m_pcSkills(new CCharacterSkills(NULL)),
      m_pcAttributes(new CCharacterAttributes(NULL)),
      m_pcHistory(new CCharacterHistory(NULL)),
      m_pcStartPage(new CCharacterStartPage(NULL)) {}

// SYNTHETIC: AOA_2_9_2 0x401140
// ??_GCAoA_Character_mfc@@UAEPAXI@Z
// FUNCTION: AOA_2_9_2 0x401160
// ??1CAoA_Character_mfc@@UAE@XZ
CAoA_Character_mfc::~CAoA_Character_mfc() {
  g_pcComm->RemoveChatListener(this);
}

// (folded with the one of CSquadTreatyDlg)
void CAoA_Character_mfc::DoDataExchange(CDataExchange* pDX) {
  CDialog::DoDataExchange(pDX);
}

// FUNCTION: AOA_2_9_2 0x401240
// ?GetMessageMap@CAoA_Character_mfc@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CAoA_Character_mfc, CDialog)
ON_WM_CLOSE()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_9_2 0x401250
// ?GetEventSinkMap@CAoA_Character_mfc@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CAoA_Character_mfc, CDialog)
ON_EVENT(CAoA_Character_mfc, IDC_CHARACTER_ATTRIBUTES, DISPID_BUTTON_CLICK,
         OnShowAttributes, VTS_NONE)
ON_EVENT(CAoA_Character_mfc, IDC_CHARACTER_SKILLS, DISPID_BUTTON_CLICK,
         OnShowSkills, VTS_NONE)
ON_EVENT(CAoA_Character_mfc, IDC_CHARACTER_HISTORY, DISPID_BUTTON_CLICK,
         OnShowHistory, VTS_NONE)
ON_EVENT(CAoA_Character_mfc, IDC_CHARACTER_DELETE, DISPID_BUTTON_CLICK,
         OnDeleteCharacter, VTS_NONE)
END_EVENTSINK_MAP()

// Sends the character as it is now to the station.
// FUNCTION: AOA_2_9_2 0x401260
// ?OnClose@CAoA_Character_mfc@@QAEXXZ
void CAoA_Character_mfc::OnClose() {
  if (g_pcComm->GetCharacter())
    g_pcComm->SendRequestTCPData(NULL, NULL, JOB_NEW_CHARACTER, NULL,
                                 g_pcComm->GetCharacter(), sizeof(SCharacter));
  DestroyWindow();
  CDialog::OnClose();
}

// Gives the buttons their skin and lays the pages of the character (attributes,
// skills, history) over the frame.
// FUNCTION: AOA_2_9_2 0x4012B0
// ?OnInitDialog@CAoA_Character_mfc@@UAEHXZ
BOOL CAoA_Character_mfc::OnInitDialog() {
  CDialog::OnInitDialog();
  if (!g_pcAOAStationDlg) return FALSE;
  if (!g_pcComm) return FALSE;
  g_pcComm->AddChatListener(this);

  ISkinFormPtr pForm = GetDlgItem(IDC_CHARACTER_SKIN)->GetControlUnknown();
  ISkinButtonPtr pAttributes =
      GetDlgItem(IDC_CHARACTER_ATTRIBUTES)->GetControlUnknown();
  pAttributes->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pSkills =
      GetDlgItem(IDC_CHARACTER_SKILLS)->GetControlUnknown();
  pSkills->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pHistory =
      GetDlgItem(IDC_CHARACTER_HISTORY)->GetControlUnknown();
  pHistory->raw_ApplySkin(pForm, NULL);
  ISkinButtonPtr pDelete =
      GetDlgItem(IDC_CHARACTER_DELETE)->GetControlUnknown();
  pDelete->raw_ApplySkin(pForm, NULL);

  m_pcSkills->Create(IDD_CHARACTER_SKILLS, this);
  m_pcAttributes->Create(IDD_CHARACTER_ATTRIBUTES, this);
  m_pcHistory->Create(IDD_CHARACTER_HISTORY, this);
  m_pcStartPage->Create(IDD_CHARACTER_START, this);

  CRect rcPage;
  GetDlgItem(IDC_CHARACTER_FRAME)->GetWindowRect(&rcPage);
  ScreenToClient(&rcPage);
  m_pcSkills->SetWindowPos(NULL, rcPage.left, rcPage.top,
                           rcPage.right - rcPage.left,
                           rcPage.bottom - rcPage.top, SWP_NOZORDER);
  m_pcAttributes->SetWindowPos(NULL, rcPage.left, rcPage.top,
                               rcPage.right - rcPage.left,
                               rcPage.bottom - rcPage.top, SWP_NOZORDER);
  m_pcHistory->SetWindowPos(NULL, rcPage.left, rcPage.top,
                            rcPage.right - rcPage.left,
                            rcPage.bottom - rcPage.top, SWP_NOZORDER);
  m_pcStartPage->ShowWindow(SW_HIDE);
  m_pcSkills->ShowWindow(SW_HIDE);
  m_pcAttributes->ShowWindow(SW_SHOW);
  m_pcHistory->ShowWindow(SW_HIDE);
  m_pcStartPage->ShowWindow(SW_SHOW);
  return TRUE;
}

// FUNCTION: AOA_2_9_2 0x401670
// ?OnCharacterListReturned@CAoA_Character_mfc@@UAEXPAUSCharacterEntry@@I@Z
void CAoA_Character_mfc::OnCharacterListReturned(SCharacterEntry* psEntries,
                                                 unsigned int uCount) {
  g_cLog.Printf("CAoA_Character_mfc::OnCharacterListReturned DEFUNCT");
}

void CAoA_Character_mfc::OnUnusedEventB(DWORD dwUnused) {}

// FUNCTION: AOA_2_9_2 0x401690
// ?OnShowAttributes@CAoA_Character_mfc@@QAEXXZ
void CAoA_Character_mfc::OnShowAttributes() {
  if (!g_pcComm->GetCharacter()) {
    CNewCharacterDlg cDlg(NULL);
    cDlg.DoModal();
  }
  if (g_pcComm->GetCharacter()) {
    m_pcSkills->ShowWindow(SW_HIDE);
    m_pcAttributes->ShowWindow(SW_SHOW);
    m_pcAttributes->ShowPoints();
    m_pcHistory->ShowWindow(SW_HIDE);
  }
}

// FUNCTION: AOA_2_9_2 0x401730
// ?OnShowSkills@CAoA_Character_mfc@@QAEXXZ
void CAoA_Character_mfc::OnShowSkills() {
  if (!g_pcComm->GetCharacter()) {
    CNewCharacterDlg cDlg(NULL);
    cDlg.DoModal();
  }
  if (g_pcComm->GetCharacter()) {
    m_pcSkills->ShowWindow(SW_SHOW);
    m_pcSkills->ShowPoints();
    m_pcAttributes->ShowWindow(SW_HIDE);
    m_pcHistory->ShowWindow(SW_HIDE);
  }
}

// FUNCTION: AOA_2_9_2 0x4017D0
// ?OnShowHistory@CAoA_Character_mfc@@QAEXXZ
void CAoA_Character_mfc::OnShowHistory() {
  if (!g_pcComm->GetCharacter()) {
    CNewCharacterDlg cDlg(NULL);
    cDlg.DoModal();
  }
  if (g_pcComm->GetCharacter()) {
    m_pcSkills->ShowWindow(SW_HIDE);
    m_pcAttributes->ShowWindow(SW_HIDE);
    m_pcHistory->ShowWindow(SW_SHOW);
  }
}

// FUNCTION: AOA_2_9_2 0x401870
// ?OnDeleteCharacter@CAoA_Character_mfc@@QAEXXZ
void CAoA_Character_mfc::OnDeleteCharacter() {
  if (!g_pcComm->GetCharacter()) return;
  CWarningDlg cDlg("Delete character?", NULL);
  if (cDlg.DoModal()) {
    if (g_pcComm->GetCharacter())
      g_pcComm->SendRequestTCPData(g_pcComm->GetCharacter()->m_acName, NULL,
                                   JOB_DELETE_CHARACTER, NULL);
    m_pcSkills->ShowWindow(SW_HIDE);
    m_pcAttributes->ShowWindow(SW_HIDE);
    m_pcHistory->ShowWindow(SW_HIDE);
    g_pcComm->SetCharacter(NULL);
  }
}
