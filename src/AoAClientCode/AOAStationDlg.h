// The station (lobby) window's state, the counterpart of CAOALoginDlg. Not an
// MFC class: CStationDlg (StationDlg.h) forwards its messages to
// StationDlgProc, which works on the global g_cAOAStationDlg. The class name
// comes from the log string "CAOAStationDlg::SetSquadMgrActive ...".
// Its four polymorphic bases (vptrs at +0x0, +0x4, +0x8, +0xC) are the
// listeners of the notify list, the remote transmissions, the squad manager and
// the chat.
#ifndef AOASTATIONDLG_H
#define AOASTATIONDLG_H

#include <commctrl.h>

#include "AoA_Notify.hpp"
#include "ChatListener.h"
#include "RemoteXmitHdlr.hpp"
#include "RichTextWnd.hpp"
#include "Str.hpp"
#include "TextLengths.hpp"
#include "VarArray.hpp"

// What CSquadMgr tells its listeners. Slots without a real name are never
// called.
// VTABLE: AOA_2_8_0 0x592AB0
class ISquadListener {
 public:
  virtual void OnSquadAdded(class CSquadInfo* psSquad) {}
  virtual void OnSquadNameTaken() {}  // slot 1
  virtual void OnAlreadyLeader() {}   // slot 2
  virtual void OnSquadDlgDone() {}    // slot 3
  virtual void OnSquadLeft() {}
  virtual void OnSquadDisbanded() {}
  virtual void OnPlayersFound() {}
  virtual void OnSquadsFound() {}
  virtual void OnInviteSent() {}
  virtual void OnUnusedSquadEvent9() {}
  virtual void OnUnusedSquadEvent10() {}
  virtual void OnUnusedSquadEvent11() {}
  virtual void OnOwnSquadChanged() {}  // called up to 2.7.1
  virtual void OnRequestsChanged() {}
#if AOA_VERSION >= AOA_2_8_2
  // What the station sent over TCP: the own squads, one squad's roster, the
  // squad messages.
  virtual void OnSelfSquadListArrival(unsigned int uCount,
                                      struct SSquadListRecord* psSquads) {}
  virtual void DoSquadRosterReturned(struct SSquadRosterHeader* psSquad,
                                     struct SSquadRosterRecord* psMembers,
                                     unsigned int uCount) {}
  virtual void OnSquadMessagesArrival(unsigned int uCount,
                                      struct SSquadMessageRecord* psMessages) {}
#else
  virtual void OnActiveSquad(int iSquadId) {}
#endif
  virtual void OnLeaderChanged() {}
  virtual void OnSquadChanged(class CSquadInfo* psSquad) {}
  // Treaty state changes; bNotify shows a message box.
  virtual void OnTreatyProposed(CVarArray<struct STreaty>* pcList,
                                bool bNotify) {}
  virtual void OnTreatyAccepted(CVarArray<struct STreaty>* pcList,
                                bool bNotify) {}
  virtual void OnTreatyCanceled(CVarArray<struct STreaty>* pcList,
                                bool bNotify) {}
  // The three treaty lists changed (from SetTreatiesTo/From/With).
  virtual void OnTreatiesTo(CVarArray<struct STreaty>* pcList) {}    // slot 20
  virtual void OnTreatiesFrom(CVarArray<struct STreaty>* pcList) {}  // slot 21
  virtual void OnTreatiesWith(CVarArray<struct STreaty>* pcList) {}  // slot 22
  virtual void OnRankChanged(const char* pcHandle, const char* pcSquad,
                             DWORD dwRank) {}
#if AOA_VERSION >= AOA_2_8_2
  virtual void OnInviteAccepted() {}
  virtual void OnSolicitationAccepted() {}
#endif
};

// A message from the station server carrying text (packed: the type is at +2).
#define MAX_STATION_TEXT 0x1F0
#pragma pack(push, 1)
struct SStationText {
  short m_sValid;                       // +0x0
  int m_iType;                          // +0x2 REPORT_*
  char m_acText[MAX_STATION_TEXT + 1];  // +0x6
};
#pragma pack(pop)

class COuterchangeDlg;  // OuterchangeDlg.hpp
class CMotdDlg;         // MotdDlg.hpp

// What a request list entry (SRequestId::m_dwKind) asks for.
enum ERequestKind {
  REQUEST_NOTE,         // a note: only to be removed
  REQUEST_INVITATION,   // a squad invites the own player
  REQUEST_SOLICITATION  // a player asks to join the own squad
};

#if AOA_VERSION >= AOA_2_9_2
// A squad's name, a class of its own as CActionName is: only so does
// GetRequestList of 2.9.2 (0x45C800) call the array's clean-up.
class CSquadName : public CStr {
 public:
  void operator=(const CSquadName& rcName) {
    const CStr& rcFrom = rcName;
    CStr& rcTo = *this;
    rcTo = rcFrom;
  }
};
#endif

// The squad of a request: a struct of its own around the name, which the copy
// loop in CSquadMgr::AddMessage (0x4C7090) shows.
struct SRequestSquad {
#if AOA_VERSION >= AOA_2_9_2
  CSquadName m_cName;  // +0x00
#else
  CStr m_cName;  // +0x00
#endif
};

// The number and the kind of a request, also a struct of their own: only so
// does CVarArray::Assign expand in GetRequestList (0x407470).
struct SRequestId {
  DWORD m_dwId;    // +0x00
  DWORD m_dwKind;  // +0x04 kind (ERequestKind)
};

// An entry of the list of requests (its destructor is 0x403630).
struct SSquadRequestEntry {
  CStr m_cText;            // +0x00
  CStr m_cFrom;            // +0x0C
  SRequestSquad m_sSquad;  // +0x18
  SRequestId m_sId;        // +0x24
  const char* GetFrom() { return m_cFrom.m_pcStr; }
  const char* GetSquad() { return m_sSquad.m_cName.m_pcStr; }
};

// How a column of a list is sorted (SListColumn::m_dwSort).
#define SORT_UP 0u
#define SORT_DOWN 1u
#define SORT_BY_ID 2u  // the first column only: newest player first

// The columns of the player list.
#define PLAYERCOL_HANDLE 0u
#define PLAYERCOL_SQUAD 1u
#define PLAYERCOL_LOCATION 2u
#define PLAYERCOL_ONLINE 3u  // minutes online

// The columns of the server list.
#define SERVERCOL_NAME 0
#define SERVERCOL_PLAYERS 1
#define SERVERCOL_IP 2

// The flight controls to choose from.
#define FLIGHT_JOYSTICK 0
#define FLIGHT_MOUSE 1
#define FLIGHT_KEYBOARD 2

// The two boxes with squads: in the squad pane and in the station window.
#define SQUADCOMBO_PANE 1
#define SQUADCOMBO_MAIN 2

// A column of the player list; ComparePlayers gets the one to sort by.
struct SListColumn {
  DWORD m_dwColumn;                      // PLAYERCOL_*
  DWORD m_dwSort;                        // SORT_*
  void NextSortState(bool bThreeState);  // 0x457260
};

class CAOAWorld;
// A squad name and id, as the treaty page's squad list shows them (0x10 bytes).
struct SSquadListEntry {
  CStr m_cName;  // +0x00
  DWORD m_dwId;  // +0x0C

  const char* GetName() { return m_cName.m_pcStr; }
};

#include "SquadMgr.hpp"

int CALLBACK ComparePlayers(LPARAM lParam1, LPARAM lParam2,
                            LPARAM lParamSort);  // 0x458EA0

// which players the station lists (named after the dialog's buttons)
#define PLAYERLIST_ALL 0  // "Show All (online/offline)"
// "Show Online (selected)": on the server picked in the other list
#define PLAYERLIST_SELECTED 1
#define PLAYERLIST_ONLINE 2   // "Show Online (all servers)"
#define PLAYERLIST_STATION 3  // "Show Online (station)"

// VTABLE: AOA_2_8_0 0x5955A0 IChatListener
// VTABLE: AOA_2_8_0 0x5955C0 ISquadListener
// VTABLE: AOA_2_8_0 0x595620 CRemoteXmitHdlr
// VTABLE: AOA_2_8_0 0x595624 INotifyListener
class CAOAStationDlg : public INotifyListener,
                       public CRemoteXmitHdlr,
                       public ISquadListener,
                       public IChatListener {
 public:
  int GetPlayerId();  // 0x45FB50 (read from the game's player object)
  // from 2.8.2 on:
  const char* GetPlayerName();

  CSquadMgr* GetSquadMgr();                                   // 0x45FB70
  CAOAStationDlg();                                           // 0x4572A0
  ~CAOAStationDlg();                                          // 0x4574B0
  void DestroyWindows();                                      // 0x457610
  void SetSquadMgrActive(bool bActive);                       // 0x457680
  void Shutdown();                                            // 0x4576E0
  void Create(HINSTANCE hInstance, HWND hParent, int iShow);  // not called
  void Activate();                                            // 0x457770
  void Show();                                                // 0x4577B0
  virtual void ReceiveRemoteLogData(
      SStationText* pMsg, CGamePlayer* pcFrom);  // 0x4577D0 (CRemoteXmitHdlr)
  virtual void StationMessageBox(
      const char* pcText);            // 0x45F120 (IChatListener)
  void Close();                       // 0x457E00
  bool LoginArena(bool bFullScreen);  // 0x458150
  void SetListMode(int iMode);  // 0x458CC0 which players the list view shows
  void ListAllPlayers();        // 0x458D40
  void ListOnlinePlayers();     // 0x458E40
  void StoreDisplay();
  void Resize();                 // 0x458970 (WM_SIZE)
  void InitControls(HWND hDlg);  // 0x457810
  void FillDisplayCombos();      // 0x457E80
  void InitMessages(HWND hWnd);
  void MeasureLayout();  // 0x458AF0
  // Distance of a control's top-left from the client area's bottom-right
  // corner, and optionally its height (the WM_SIZE handler keeps it there).
  void MeasureAnchor(int iCtrl, POINT* pOffset, int* piHeight);  // 0x458C00
  void ShowSquadMgr();                                           // 0x45BB90
  void FillSquadCombo(HWND hCombo);                              // 0x45B990
  void ShowSquadNameDlg();                                       // 0x45DA60
  // Find dialog: register for the answer, then search by the typed name
  void FindSquadByName();    // 0x45CFF0
  void JoinFoundSquad();     // 0x45CC60
  void InviteFoundPlayer();  // 0x45CDE0
  void FindPlayerByName();   // 0x45D1A0
  // set up the find results list's one column and place the find pane
  void ShowFindPane();                   // 0x45D490
  void EnableInviteButton(HWND hPane);   // likewise
  void ShowFoundSquad();                 // likewise
  void InitFindPane(HWND hPane);         // expanded into its WM_INITDIALOG
  void FillRequestList();                // 0x45DCF0
  void InitSquadMgr(HWND hPane);         // 0x45BAE0
  void InitRosterPane(HWND hPane);       // 0x45C5F0
  void ShowRosterWindow(DWORD dwSquad);  // 0x45C720 (name from its log text)
  void HideRosterWindow();               // not called
  HBRUSH SetRosterColors(HDC hDC);       // not called
  void ExpelSelectedMember();            // 0x45C1D0
  void SetSelectedLeader();              // 0x45C3E0
  // The own player's squads (ids; bit 31 marks the active one).
  DWORD* GetEligibleSquadList(unsigned int* puEntries);  // 0x45FB80
  // INotifyListener overrides
  virtual void AddPlayer(SNotifyRecord* pPlayer,
                         int iWhat);      // 0x459080 iWhat: PLAYERCHANGE_*
  virtual void RemovePlayer(DWORD dwId);  // 0x459510
  virtual void ClearPlayers();            // 0x459060
  virtual void RemoveArena(struct SArenaInfo* pcArena);  // 0x459860
  virtual void OnArenaUpdate(struct SArenaInfo* pcArena,
                             bool bNew);  // 0x459600
  virtual void RefreshSquadCombos();      // 0x45B970
  virtual void OnSquadListChanged();      // 0x45C1C0
  virtual void OnDataReceived(int iUnused, const void* pvData,
                              unsigned int uSize,
                              int iType);  // 0x459900
  // ISquadListener overrides (entered with `this` at that base, +0x8)
  virtual void OnSquadNameTaken();  // 0x45DA30
  virtual void OnAlreadyLeader();   // 0x45DA00
  virtual void OnSquadDlgDone();    // 0x45D9D0
  virtual void OnTreatiesTo(
      CVarArray<struct STreaty>*
          pcList);  // 0x4010F0 (folded, also the next two)
  virtual void OnTreatiesFrom(CVarArray<struct STreaty>* pcList);
  virtual void OnTreatiesWith(CVarArray<struct STreaty>* pcList);
  virtual void OnSquadLeft();  // 0x45BAC0 (folded with OnSquadDisbanded)
  virtual void OnSquadDisbanded();
  virtual void OnOwnSquadChanged();  // 0x45B960 (folded with two others)
  virtual void OnRequestsChanged();
  virtual void OnLeaderChanged();
  void OnSquadPicked(int iCombo);  // 0x45B6F0
  // The find request's answers: fill the results list.
  virtual void OnPlayersFound();                        // 0x45D280 players
  virtual void OnSquadsFound();                         // 0x45D0D0 squads
  void FillFindList(CVarArray<SSquadListEntry> cList);  // 0x45D350
  // The request list's buttons.
  void AcceptRequest();          // 0x45DE60
  void DenyRequest();            // 0x45E000
  void DeleteRequests();         // 0x45E1C0
  void InitUserInfo(HWND hDlg);  // 0x45E310
  // IChatListener overrides
  virtual void OnPasswordChanged();                         // 0x45EAF0
  virtual void OnChatText();                                // 0x45EE90
  virtual void OnHandleList(char (*pacHandles)[NAME_LEN]);  // 0x45F000
  virtual void OnHandleMissing(const char* pcHandle,
                               const char* pcPassword);  // 0x45F150

  // Sort the player list by a column and remember it.
  void SortPlayers(int iColumn) {
    if (m_hNotifyListWnd) {
      SListColumn& rcColumn = m_cColumns[iColumn];
      rcColumn.m_dwColumn = iColumn;
      ListView_SortItems(m_hNotifyListWnd, ComparePlayers, &rcColumn);
      m_dwSortColumn = iColumn;
    }
  }

  void SetServer(int iServer) { m_iServer = iServer; }
  class CRichTextWnd* GetTextWnd() { return m_pcTextWnd; }

  // WM_SIZING: the window never gets smaller than it was made.
  void OnSizing(RECT* pRect) {
    if (pRect->right - pRect->left < m_sizeInit.cx)
      pRect->right = pRect->left + m_sizeInit.cx;
    if (pRect->bottom - pRect->top < m_sizeInit.cy)
      pRect->bottom = pRect->top + m_sizeInit.cy;
  }

  // A click on a column header: sort by it and turn its order round.
  void OnColumnClick(int iColumn) {
    if (m_hNotifyListWnd) {
      SListColumn& rcColumn = m_cColumns[iColumn];
      rcColumn.m_dwColumn = iColumn;
      ListView_SortItems(m_hNotifyListWnd, ComparePlayers, &rcColumn);
      rcColumn.NextSortState(false);
      m_dwSortColumn = iColumn;
    }
  }

  // Mark a player whose coming and going is announced, and give a sample of it.
  void SetPlayerNotify(int iId);

  // Select the first player whose name (column 0) begins with a text.
  void SelectPlayer(int iColumn, const char* pcText) {
    if (iColumn == 0) {
      ListView_SetItemState(m_hNotifyListWnd, -1, 0u,
                            LVIS_SELECTED | LVIS_FOCUSED);
      LVFINDINFO cFind;
      cFind.flags = LVFI_PARTIAL;
      cFind.psz = pcText;
      int iItem = ListView_FindItem(m_hNotifyListWnd, -1, &cFind);
      if (iItem >= 0) {
        ListView_SetItemState(m_hNotifyListWnd, iItem, -1,
                              LVIS_SELECTED | LVIS_FOCUSED);
        ListView_EnsureVisible(m_hNotifyListWnd, iItem, 0);
      }
    }
  }

  COuterchangeDlg* m_pcOuterchangeDlg;  // +0x10
  CMotdDlg* m_pcMotdDlg;                // +0x14
  bool m_bHasNotifyAlert;               // +0x18 NotifyAlert.wav is there
  bool m_bHasNotifySound;               // +0x19 NotifySound.wav is there
  HMODULE m_hSkinLib;                   // +0x1C
  HWND m_hWnd;                          // +0x20
  HWND m_hRosterWnd;                    // +0x24
  HWND m_hSquadMgrWnd;                  // +0x28
  HWND m_hDispositionWnd;               // +0x2C
  HWND m_hNewSquadWnd;                  // +0x30
  HWND m_hSearchWnd;                    // +0x34
  DWORD m_dwUnusedA;                    // +0x38
  HWND m_hNotifyListWnd;                // +0x3C the player list view
  HWND m_hRosterListWnd;                // +0x40 the squad roster list view
  HWND m_hSearchListWnd;   // +0x44 the find pane's results list view
  HWND m_hMOTDListWnd;     // +0x48 the list of requests (name from an assert)
  HWND m_ahSquadCombo[2];  // +0x4C combo boxes FillSquadCombo refills
  HWND m_hMessageList;     // +0x54 the lobby chat's list view
  HBRUSH m_hRosterBrush;   // +0x58
  CVarArray<SSquadRequestEntry> m_cRequests;  // +0x5C
  DWORD* m_pdwSquads;             // +0x70 own squad ids (FillSquadCombo)
  class CGamePlayer* m_psPlayer;  // +0x74 the local player (set at 0x45BAE0)
  DWORD m_dwUnusedB;              // +0x78 always 0, never read
  int m_iListMode;                // +0x7C PLAYERLIST_.., set by SetListMode
  int m_iServer;                  // +0x80 selected game server (-1 = none)
  // Layout measured by MeasureLayout on WM_INITDIALOG.
  RECT m_rcClient;            // +0x84
  SIZE m_sizeInit;            // +0x94 initial window size (WM_SIZING minimum)
  POINT m_ptChatGroup;        // +0x9C IDC_ST_CHAT_GROUP
  POINT m_ptMessages;         // +0xA4 IDC_ST_MESSAGE_LIST
  POINT m_ptChatEdit;         // +0xAC IDC_ST_CHAT_EDIT
  POINT m_ptChatEditPos;      // +0xB4 its client position
  POINT m_ptNotifyGroup;      // +0xBC IDC_ST_NOTIFY_GROUP
  POINT m_ptPlayerList;       // +0xC4 IDC_ST_PLAYER_LIST
  int m_iChatEditHeight;      // +0xCC
  int m_iPlayerListHeight;    // +0xD0
  int m_iNotifyGroupHeight;   // +0xD4
  SIZE m_sizeSkin;            // +0xD8 client size of the skin window
  CRichTextWnd* m_pcTextWnd;  // +0xE0
  CVarArray<SListColumn> m_cColumns;  // +0xE4
  DWORD m_dwSortColumn;               // +0xF8
  bool m_bInArena;      // +0xFC set by LoginArena 0x458150, cleared by Activate
  bool m_bFillingList;  // +0xFD
  bool m_bSquadMgrActive;  // +0xFE
};

extern CAOAStationDlg g_cAOAStationDlg;  // 0x5E36F0

// The NOGFX_DIALOG chat window (vtable 0x595654). AoAChatDlg.cpp.
// Who a line comes from and what kind it is, as the chat list shows them.
struct SChatSender {
  CStr m_cFrom;  // +0x00
  CStr m_cType;  // +0x0C
};

// VTABLE: AOA_2_8_0 0x595654
class CAOAChatDlg {
 public:
  CAOAChatDlg() {
    m_hWnd = NULL;
    m_hListWnd = NULL;
  }
  ~CAOAChatDlg();  // inlined into its atexit thunk 0x461610
  virtual void IncomingMessage(struct SChatSender* pSender,
                               const char* pcText);  // 0x461790
  void Close();                                      // 0x461640
  void Open(HWND hParent);                           // 0x461660

  HWND m_hWnd;      // +0x04
  HWND m_hListWnd;  // +0x08 the message list view
};
extern CAOAChatDlg g_cAOAChatDlg;  // 0x5E3808

#include "SoundNames.hpp"
#include "aoa_sound.hpp"

// Dialog procedure of IDD_LOGIN_ERR; lParam is the error code.
BOOL CALLBACK LoginErrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam,
                              LPARAM lParam);  // 0x447900

// Set to `this` by the CAOAStationDlg constructor (0x4572A0). Up to 2.7.1 it
// was called gs_pcStationDlg; by the place in .bss it had another name
// in 2.8.0.
extern CAOAStationDlg* g_pcAOAStationDlg;  // 0x5E36E4

// StationDlgProc: the message is left to the class of the window
#define STATION_DEFAULT -1

// lParam of the row "No Matches" in a list of players or squads found; the
// other rows have the id of the player or squad there.
#define NO_MATCHES_ID -1

#define IDC_BTN_SQUADMGR 0x464

// Controls that MeasureLayout anchors to the bottom-right corner. The two group
// boxes, "Chat" and "AoA Notify", are gone from the dialog since 2.7.1.
#define IDD_STATION 0x80
#define IDC_ST_CHAT_GROUP 0x48E
#define IDC_ST_NOTIFY_GROUP 0x48F
#define IDC_ST_PLAYER_LIST 0x3E8

// Controls of the station window (dialog 0x80), which both AoA_StationDlg.cpp
// and StationDlg.cpp use: buttons
#define IDC_ST_PLAY 0x3F4
#define IDC_ST_BUG_REPORT 0x3F5
#define IDC_ST_ADD_HANDLE 0x3F6
#define IDC_ST_QUIT 0x432
#define IDC_ST_MESSAGES 0x443
#define IDC_ST_COMMIT 0x47E  // the new password
#define IDC_ST_CHANGE_PASSWORD 0x481
#define IDC_ST_OUTERCHANGE 0x49A

// its page of servers
#define IDC_SRV_SHOW_SELECTED 0x427  // players of the chosen server
#define IDC_SRV_SHOW_ONLINE 0x42A    // players of all servers
#define IDC_SRV_SHOW_STATION 0x42C   // players in the station
#define IDC_SRV_LIST 0x42B
#define IDC_SRV_TOTAL_PLAYERS 0x429
#define IDC_SRV_TOTAL_PLAYERS2 0x42D
#define IDC_SRV_ARENA_PLAYERS 0x42E

// its page of options, and the options dialog
#define IDC_OPT_BILLBOARDING 0x3FA
#define IDC_OPT_NEBULAE 0x3FB
#define IDC_OPT_SIMPLE_SAFE_ZONE 0x3FC
#define IDC_OPT_SOUND 0x3FF
#define IDC_OPT_MUSIC 0x400
#define IDC_OPT_DEVICE 0x401        // combo box of the display devices
#define IDC_OPT_MODE 0x402          // combo box of the display modes
#define IDC_OPT_DETECT 0x406        // "<-": detect the display hardware
#define IDC_OPT_GAMMA_NORMAL 0x41F  // "Normal"
#define IDC_OPT_GAMMA_P1 0x420      // "+1"
#define IDC_OPT_GAMMA_P2 0x421      // "+2"
#define IDC_OPT_GAMMA_M1 0x422      // "-1"
#define IDC_OPT_GAMMA_M2 0x423      // "-2"
#define IDC_OPT_INVERT_Y 0x48A
#define IDC_OPT_FLIGHT_CONTROL 0x48B
#define IDC_OPT_THROTTLE_TRIM 0x48C

// its page of the player's profile
#define IDC_PRF_SQUAD 0x441
#define IDC_PRF_HANDLE 0x442
#define IDC_PRF_NEW_PASSWORD 0x474
#define IDC_PRF_CONFIRM_PASSWORD 0x475
#define IDC_PRF_OLD_PASSWORD 0x489

#endif
