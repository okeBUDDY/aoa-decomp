// Login dialog. The original file name is unknown.

// the headers below need these first
#include "StdAfx.h"

#include "ActiveSkin.h"
#include "AoAClient.h"
#include "ClientComm.h"
#include "LoginDlg.h"

// Buttons behind the skin's named objects (see LoginDlgProc, LoginProc.cpp).
#define IDC_PLAY_ONLINE 0x3F4     // "PlayOnlineButton"
#define IDC_PLAY_OFFLINE 0x3F6    // "PlayOfflineButton"
#define IDC_TUTORIAL_MODE 0x3F7   // "TutorialModeButton"
#define IDC_SEND_PASSWORD 0x3F8   // "SendPasswordButton"
#define IDC_CREATE_ACCOUNT 0x43E  // "CreateAccountButton"

#define DISPID_SKIN_CLICK 5  // _ISkinFormEvents::Click

#define VERSION_TEXT_LEN 0x20

#define LOGIN_WIDTH 290
#define LOGIN_HEIGHT 260

// FUNCTION: AOA_2_8_0 0x403900
CLoginDlg::CLoginDlg(UINT nIDTemplate, CWnd* pParentWnd)
    : CMyDialog(nIDTemplate, pParentWnd) {}

// SYNTHETIC: AOA_2_8_0 0x403960
// ??_GCLoginDlg@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x403980
// ??1CLoginDlg@@UAE@XZ
// Compiler-generated. The null-checked address of the CLoginUI subobject
// (this ? this+0xD4 : 0) comes from it being a second base class.

// FUNCTION: AOA_2_8_0 0x4039E0
// ?DoDataExchange@CLoginDlg@@UAEXPAVCDataExchange@@@Z
void CLoginDlg::DoDataExchange(CDataExchange* pDX) {
  CMyDialog::DoDataExchange(pDX);
}

// FUNCTION: AOA_2_9_2 0x404450
// ?_GetBaseMessageMap@CLoginDlg@@KGPBUAFX_MSGMAP@@XZ
// FUNCTION: AOA_2_8_0 0x4039F0
// ?GetMessageMap@CLoginDlg@@MBEPBUAFX_MSGMAP@@XZ
BEGIN_MESSAGE_MAP(CLoginDlg, CMyDialog)
ON_WM_CLOSE()
END_MESSAGE_MAP()

// FUNCTION: AOA_2_8_0 0x403A00
// ?DefWindowProcA@CLoginDlg@@UAEJIIJ@Z
LRESULT CLoginDlg::DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam) {
  LRESULT lResult = LoginDlgProc(m_hWnd, message, wParam, lParam);
  if (lResult == LOGINPROC_GO_ON)
    lResult = CMyDialog::DefWindowProc(message, wParam, lParam);
  if (lResult == LOGINPROC_CONNECTED) EndDialog(IDOK);
  return lResult;
}

// FUNCTION: AOA_2_8_0 0x403A50
// ?OnInitDialog@CLoginDlg@@UAEHXZ
BOOL CLoginDlg::OnInitDialog() {
  CMyDialog::OnInitDialog();
  SetWindowPos(NULL, 0, 0, LOGIN_WIDTH, LOGIN_HEIGHT,
               SWP_NOMOVE | SWP_NOZORDER);
  CLoginUI::Create(LOGIN_WIDTH, this);
#if AOA_VERSION >= AOA_2_8_2
  ISkinFormPtr pForm = GetDlgItem(IDC_LOGIN_SKIN)->GetControlUnknown();
  ISkinObjectDisp* pReleaseInfo;
  pForm->get_SkinObject(&pReleaseInfo);
  pReleaseInfo->raw_FindObject(L"ReleaseInfo", &pReleaseInfo);

  CStr cVersion;
  cVersion.Format("v%d.%d.%d Beta", g_iVersionMajor, g_iVersionMinor,
                  g_iVersionBuild);
  WCHAR awcText[VERSION_TEXT_LEN];
  memset(awcText, 0, sizeof(awcText));
  for (unsigned int i = 0u; i < cVersion.GetLength() + 1u; i++)
    awcText[i] = cVersion[i];
  pReleaseInfo->put_Text(awcText);
#endif
  return TRUE;
}

// FUNCTION: AOA_2_8_0 0x403A90
// ?GetEventSinkMap@CLoginDlg@@MBEPBUAFX_EVENTSINKMAP@@XZ
BEGIN_EVENTSINK_MAP(CLoginDlg, CMyDialog)
ON_EVENT(CLoginDlg, IDC_LOGIN_SKIN, DISPID_SKIN_CLICK, OnClickSkin,
         VTS_DISPATCH)
END_EVENTSINK_MAP()

// FUNCTION: AOA_2_8_0 0x403AA0
// ?OnClickSkin@CLoginDlg@@QAEXPAUIDispatch@@@Z
// A click on a skin object presses the dialog button it stands for.
void CLoginDlg::OnClickSkin(LPDISPATCH SkinObject) {
  ISkinFormPtr pForm = GetDlgItem(IDC_LOGIN_SKIN)->GetControlUnknown();

  ISkinObjectDisp* pCreateAccount;
  ISkinObjectDisp* pSendPassword;
  ISkinObjectDisp* pPlayOffline;
  ISkinObjectDisp* pPlayOnline;
  ISkinObjectDisp* pTutorialMode;

  pForm->get_SkinObject(&pCreateAccount);
  pCreateAccount->raw_FindObject(L"CreateAccountButton", &pCreateAccount);
  pForm->get_SkinObject(&pSendPassword);
  pSendPassword->raw_FindObject(L"SendPasswordButton", &pSendPassword);
  pForm->get_SkinObject(&pPlayOffline);
  pPlayOffline->raw_FindObject(L"PlayOfflineButton", &pPlayOffline);
  pForm->get_SkinObject(&pTutorialMode);
  pTutorialMode->raw_FindObject(L"TutorialModeButton", &pTutorialMode);
  pForm->get_SkinObject(&pPlayOnline);
  pPlayOnline->raw_FindObject(L"PlayOnlineButton", &pPlayOnline);

  if (SkinObject == pCreateAccount)
    SendDlgItemMessage(IDC_CREATE_ACCOUNT, BM_CLICK, 0u, 0);
  if (SkinObject == pSendPassword)
    SendDlgItemMessage(IDC_SEND_PASSWORD, BM_CLICK, 0u, 0);
  if (SkinObject == pPlayOffline)
    SendDlgItemMessage(IDC_PLAY_OFFLINE, BM_CLICK, 0u, 0);
  if (SkinObject == pPlayOnline)
    SendDlgItemMessage(IDC_PLAY_ONLINE, BM_CLICK, 0u, 0);
  if (SkinObject == pTutorialMode)
    SendDlgItemMessage(IDC_TUTORIAL_MODE, BM_CLICK, 0u, 0);
}

// FUNCTION: AOA_2_8_0 0x403D00
void CLoginDlg::OnClose() {
  g_pcComm->m_bResumeFlight = false;
  EndDialog(1);
  g_bQuit = true;
  CMyDialog::OnClose();
}

// TEMPLATE: AOA_2_8_0 0x403280
// ?_Release@?$_com_ptr_t@V?$_com_IIID@UISkinForm@@$1?_GUID_972de6c1_8b09_11d2_b652_a1fd6cc34260@@3U__s_GUID@@A@@@@AAEXXZ
// FUNCTION: AOA_2_9_2 0x404110
// ??1CStr@@QAE@XZ
// comip.h's _com_ptr_t::_Release, emitted here for ISkinFormPtr. The linker
// folds it with every other _com_ptr_t _Release/destructor (98 references).
