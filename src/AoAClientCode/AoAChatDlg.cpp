#line 2 "D:\\dv\\aoa\\src\\AoAClientCode\\AoAChatDlg.cpp"
#if AOA_VERSION >= AOA_2_9_2
#line 2 "C:\\dv\\aoa\\src\\AoAClientCode\\AoAChatDlg.cpp"
#endif
// The NOGFX_DIALOG chat window: D:\dv\aoa\src\AoAClientCode\AoAChatDlg.cpp.
// It stands in for the game's own chat window when there are no graphics.

// the headers below need these first
#include "LogFile.hpp"
#include "Str.hpp"
#include "WinTypes.hpp"

#include <windowsx.h>
#include "AOAStationDlg.h"
#include "AoAAssert.hpp"
#include "AoAClient.h"
#include "AoAGfxChatWin.hpp"
#include "AoAScene.h"
#include "ChatMsg.h"
#include "PlayerLoginInfo.hpp"
#include "TerrainNames.hpp"

#define IDC_CHAT_QUIT 0x3F5
#define IDC_CHAT_ACTIVATE 0x3F6  // check box: give the game window the focus
#define IDC_CHAT_LINE 0x40F
#define IDC_CHAT_MESSAGES 0x43B
// the columns of the list
#define CHATCOL_FROM 0
#define CHATCOL_TYPE 1
#define CHATCOL_MESSAGE 2
#define FROM_COLUMN_WIDTH 75
#define TYPE_COLUMN_WIDTH 40
#define LIST_FRAME_WIDTH 8  // the columns leave that much free

BOOL CALLBACK ChatDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);

CAOAChatDlg::~CAOAChatDlg() { Close(); }

// Its static init (inlined ctor + atexit) and the atexit thunk with the dtor
// inlined.
// SYNTHETIC: AOA_2_8_0 0x4615E0
// $E
// SYNTHETIC: AOA_2_8_0 0x461610
// $E
// GLOBAL: AOA_2_8_0 0x5E3808
CAOAChatDlg g_cAOAChatDlg;

// FUNCTION: AOA_2_8_0 0x461640
// ?Close@CAOAChatDlg@@QAEXXZ
void CAOAChatDlg::Close() {
  if (m_hWnd) ::DestroyWindow(m_hWnd);
  m_hWnd = NULL;
}

// FUNCTION: AOA_2_8_0 0x461660
// ?Open@CAOAChatDlg@@QAEXPAUHWND__@@@Z
void CAOAChatDlg::Open(HWND hParent) {
  if (m_hWnd) EndDialog(m_hWnd, 0);
  m_hWnd = CreateDialog(GetWindowInstance(hParent), "NOGFX_DIALOG", hParent,
                        ChatDlgProc);
  if (m_hWnd) {
    m_hListWnd = GetDlgItem(m_hWnd, IDC_CHAT_MESSAGES);
#line 59
    AOA_ASSERT(m_hListWnd);
    RECT rc;
    GetWindowRect(m_hListWnd, &rc);
    int iWidth = rc.right - rc.left;
    LVCOLUMN sCol;
    sCol.mask = LVCF_TEXT | LVCF_WIDTH;
    sCol.pszText = "From";
    sCol.cx = FROM_COLUMN_WIDTH;
    iWidth -= sCol.cx;
    ListView_InsertColumn(m_hListWnd, CHATCOL_FROM, &sCol);
    sCol.pszText = "Type";
    sCol.cx = TYPE_COLUMN_WIDTH;
    iWidth -= sCol.cx;
    ListView_InsertColumn(m_hListWnd, CHATCOL_TYPE, &sCol);
    sCol.pszText = "Message";
    sCol.cx = iWidth - LIST_FRAME_WIDTH;
    ListView_InsertColumn(m_hListWnd, CHATCOL_MESSAGE, &sCol);
    SendMessage(m_hWnd, WM_COMMAND, IDC_CHAT_ACTIVATE, 0);
  }
}

// FUNCTION: AOA_2_8_0 0x461790
// ?IncomingMessage@CAOAChatDlg@@UAEXPAUSChatSender@@PBD@Z
void CAOAChatDlg::IncomingMessage(SChatSender* pSender, const char* pcText) {
  if (m_hListWnd) {
    g_cLog.Printf("CAOAChatDlg::IncomingMessage [%s]", pcText);
    LVITEM sItem;
    memset(&sItem, 0, sizeof(sItem));
    sItem.mask = LVIF_TEXT;
    sItem.iItem = ListView_GetItemCount(m_hListWnd);
    sItem.iSubItem = CHATCOL_FROM;
    CStr cText(pSender->m_cFrom);
    sItem.pszText = cText.m_pcStr;
    sItem.iItem = ListView_InsertItem(m_hListWnd, &sItem);
    ListView_EnsureVisible(m_hListWnd, sItem.iItem, FALSE);
    cText = pSender->m_cType;
    sItem.pszText = cText.m_pcStr;
    sItem.iSubItem = CHATCOL_TYPE;
    ListView_SetItem(m_hListWnd, &sItem);
    cText = pcText;
    sItem.pszText = cText.m_pcStr;
    sItem.iSubItem = CHATCOL_MESSAGE;
    ListView_SetItem(m_hListWnd, &sItem);
  }
}

// The chat dialog, a window beside the game: Enter in its edit box sends the
// line, its check box brings the game to the front, and closing it ends the
// program.
// FUNCTION: AOA_2_8_0 0x4618F0
// ?ChatDlgProc@@YGHPAUHWND__@@IIJ@Z
BOOL CALLBACK ChatDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
  switch (uMsg) {
    case WM_INITDIALOG:
      if (g_pcScene) {
        CStr cTitle(OBJECT_NAME_LEN);
        GetWindowText(hDlg, cTitle.GetBuffer(), cTitle.m_uAlloc);
        cTitle.Format("[%s] %s", g_cLoginInfo.m_cName.Str(), cTitle.Str());
        SetWindowText(hDlg, cTitle.GetBuffer());
      }
      CheckDlgButton(hDlg, IDC_CHAT_ACTIVATE, BST_CHECKED);
      SetFocus(GetDlgItem(hDlg, IDC_CHAT_QUIT));
      return FALSE;
    case WM_MOUSEACTIVATE:
      CheckDlgButton(hDlg, IDC_CHAT_ACTIVATE, BST_UNCHECKED);
      break;
    case WM_COMMAND:
      switch (LOWORD(wParam)) {
        case IDC_CHAT_QUIT:
          g_bQuit = true;
          EndDialog(hDlg, 1);
          break;
        case IDC_CHAT_ACTIVATE:
          if (IsDlgButtonChecked(hDlg, IDC_CHAT_ACTIVATE))
            SetActiveWindow(g_hMain);
          break;
        case IDC_CHAT_LINE: {
          // Enter in the edit box: send its first line
          HWND hEdit = (HWND)lParam;
          if (Edit_GetLineCount(hEdit) > 1 && g_pcScene &&
              g_pcScene->m_pcChatWin) {
            int iLine = Edit_GetFirstVisibleLine(hEdit);
            CStr cLine(TEXT_LEN);
            *(WORD*)cLine.Str() = (WORD)cLine.m_uAlloc;
            int iLength = ::SendMessage(hEdit, EM_GETLINE, iLine,
                                        (LPARAM)cLine.GetBuffer());
            cLine.GetBuffer()[iLength] = 0;
            cLine.UpdateLength();
            SetDlgItemText(hDlg, IDC_CHAT_LINE, "");
            SChatMsg sMsg;
            g_pcScene->GetChatWin()->SendText(&sMsg, cLine.GetBuffer());
          }
          break;
        }
        default:
          return FALSE;
      }
      break;
    case WM_SYSCOMMAND:
      if (wParam == SC_CLOSE) {
        EndDialog(hDlg, 1);
        g_bQuit = true;
      }
      return FALSE;
    case WM_DESTROY:
      g_bQuit = true;
      break;
    case WM_CLOSE:
      return FALSE;
    default:
      return FALSE;
  }
  return TRUE;
}
