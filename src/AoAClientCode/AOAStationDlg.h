// The station (lobby) window's state, the counterpart of CAOALoginDlg. Not an
// MFC class: CStationDlg (StationDlg.h) forwards its messages to
// StationDlgProc, which works on the global g_cAOAStationDlg. The class name
// comes from the log string "CAOAStationDlg::SetSquadMgrActive ...".
// It has four polymorphic bases (vptrs at +0x0, +0x4, +0x8, +0xc); only the
// second one's role is known so far.
#ifndef AOASTATIONDLG_H
#define AOASTATIONDLG_H

#include <commctrl.h>

#include "Str.hpp"
#include "VarArray.hpp"
#include "ChatListener.h"
#include "RichTextWnd.hpp"
#include "AoA_Notify.hpp"
#include "RemoteXmitHdlr.hpp"

// The other three bases; roles unknown. The first one's constructor stores no
// vptr in CAOAStationDlg's constructor, so it is declared novtable.
// The first is CSquadMgr's listener; slot 0 adds one player to the list view (index -1 appends).
typedef ISquadNotify IStationBase0;   // AoA_Notify.hpp
// The game listener list's interface (24 slots). Placeholder names; the
// comments give the argument bytes of the base's empty default bodies.
// VTABLE: AOA_2_8_0 0x592ab0
class IStationBase2
{
public:
    virtual void SquadEvent0(int iArg) {}         // 4
    virtual void OnSquadNameTaken() {}            // slot 1
    virtual void OnAlreadyLeader() {}             // slot 2
    virtual void OnSquadDlgDone() {}              // slot 3
    virtual void SquadEvent4() {}
    virtual void SquadEvent5() {}
    virtual void SquadEvent6() {}
    virtual void SquadEvent7() {}
    virtual void SquadEvent8() {}
    virtual void SquadEvent9() {}
    virtual void SquadEvent10() {}
    virtual void SquadEvent11() {}
    virtual void SquadEvent12() {}
    virtual void SquadEvent13() {}
    virtual void SquadEvent14(int iArg) {}        // 4
    virtual void SquadEvent15() {}
    virtual void SquadEvent16(int iArg) {}        // 4
    // Treaty state changes; bNotify shows a message box.
    virtual void OnTreatyProposed(int iArg, bool bNotify) {}  // 8
    virtual void OnTreatyAccepted(int iArg, bool bNotify) {}  // 8
    virtual void OnTreatyCanceled(int iArg, bool bNotify) {}  // 8
    // The three treaty lists changed (from SetTreatiesTo/From/With).
    virtual void OnTreatiesTo(CVarArray<struct STreaty>* pcList) {}      // slot 20
    virtual void OnTreatiesFrom(CVarArray<struct STreaty>* pcList) {}    // slot 21
    virtual void OnTreatiesWith(CVarArray<struct STreaty>* pcList) {}    // slot 22
    virtual void SquadEvent23(int iArg1, int iArg2, int iArg3) {}    // 0xc
};

// A message from the station server carrying text (packed: the type is at +2).
#define MAX_STATION_TEXT 0x1f0
#pragma pack(push, 1)
struct SStationText
{
    short m_sValid;                         // +0x0
    int   m_iType;                          // +0x2 (3 = text for the station window)
    char  m_acText[MAX_STATION_TEXT + 1];   // +0x6
};
#pragma pack(pop)

class COuterchangeDlg;                  // OuterchangeDlg.hpp
class CMotdDlg;                         // MotdDlg.hpp

// Element of the list at +0x5c: three strings and two words (0x2c bytes).
// Its destructor is the COMDAT at 0x403630.
// What a request list entry (SStationEntry::m_dwUnk28) asks for.
enum ERequestKind
{
    REQUEST_NOTE,                       // a note: only to be removed
    REQUEST_INVITATION,                 // a squad invites the own player
    REQUEST_SOLICITATION                // a player asks to join the own squad
};

// The squad of a request: a struct of its own around the name, which the copy
// loop in MoveItem (0x4c7090) shows.
struct SRequestSquad
{
    CStr m_cName;                       // +0x00
};

// The number and the kind of a request, also a struct of their own: only so does
// CVarArray::Assign expand in GetRequestList (0x407470).
struct SRequestId
{
    DWORD m_dwUnk24;                    // +0x00
    DWORD m_dwUnk28;                    // +0x04 kind (ERequestKind)
};

struct SStationEntry
{
    CStr  m_cStr0;                      // +0x00
    CStr  m_cStr0c;                     // +0x0c
    SRequestSquad m_sSquad;             // +0x18
    SRequestId m_sId;                   // +0x24
    const char* GetFrom() { return m_cStr0c.m_pcStr; }
    const char* GetSquad() { return m_sSquad.m_cName.m_pcStr; }
};

// Element of the list at +0xe4 (8 bytes).
// One per list-view column: the column index handed to the sort callback
// and the column's sort state (0 none, 1 ascending, 2 descending).
struct SStationPair
{
    DWORD m_dwA;
    DWORD m_dwB;
    void NextSortState(bool bThreeState);   // 0x457260
};

// Object reached through CAoAGame (0x4b1c00) that keeps a list of
// IStationBase2 listeners. The game's assert calls it m_pcSquadMgr (0x130 bytes).
class CAoAGame;
// A squad name and id, as the treaty page's squad list shows them (0x10 bytes).
struct SSquadListEntry
{
    CStr  m_cName;                      // +0x00
    DWORD m_dwId;                       // +0x0c

    const char* GetName() { return m_cName.m_pcStr; }
};

#include "SquadMgr.hpp"

int CALLBACK ComparePlayers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);   // 0x458ea0

// VTABLE: AOA_2_8_0 0x5955a0 IChatListener
// VTABLE: AOA_2_8_0 0x5955c0 IStationBase2
// VTABLE: AOA_2_8_0 0x595620 CRemoteXmitHdlr
// VTABLE: AOA_2_8_0 0x595624 ISquadNotify
class CAOAStationDlg : public IStationBase0, public CRemoteXmitHdlr,
                       public IStationBase2, public IChatListener
{
public:
    int GetPlayerId();      // 0x45fb50 (read from the game's player object)
    CGameListenerList* GetSquadMgr();   // 0x45fb70
    CAOAStationDlg();                   // 0x4572a0
    ~CAOAStationDlg();                  // 0x4574b0
    void DestroyWindows();              // 0x457610
    void SetSquadMgrActive(bool bActive);   // 0x457680
    void Shutdown();                    // 0x4576e0
    void Activate();                    // 0x457770
    void Show();                        // 0x4577b0
    virtual void OnStationText(SStationText* pMsg, CGamePlayer* pcFrom);   // 0x4577d0 (CRemoteXmitHdlr)
    virtual void StationMessageBox(const char* pcText);             // 0x45f120 (IChatListener)
    void Close();                       // 0x457e00
    bool LoginArena(bool bFullScreen);  // 0x458150
    void SetListMode(int iMode);        // 0x458cc0 which players the list view shows
    void FillListFromStation();         // 0x458d40
    void FillListFromSquadMgr();        // 0x458e40
    void ListPlayers();                 // expanded in the two above and in the dialog procedure
    void ShowPlayers(int iMode);
    void StoreDisplay();
    void Resize();                      // 0x458970 (WM_SIZE)
    void InitControls(HWND hDlg);       // 0x457810
    void FillDisplayCombos();           // 0x457e80
    void InitMessages(HWND hWnd);
    void MeasureLayout();               // 0x458af0
    // Distance of a control's top-left from the client area's bottom-right
    // corner, and optionally its height (the WM_SIZE handler keeps it there).
    void MeasureAnchor(int iCtrl, POINT* pOffset, int* piHeight);  // 0x458c00
    void ShowSquadMgr();                // 0x45bb90
    void FillSquadCombo(HWND hCombo);   // 0x45b990
    void ShowSquadNameDlg();            // 0x45da60
    // Find dialog: register for the answer, then search by the typed name
    void FindSquadByName();             // 0x45cff0 (placeholder name)
    void JoinFoundSquad();              // 0x45cc60 (placeholder name)
    void InviteFoundPlayer();           // 0x45cde0 (placeholder name)
    void FindPlayerByName();            // 0x45d1a0 (placeholder name)
    // set up the find results list's one column and place the find pane (placeholder name)
    void ShowFindPane();                // 0x45d490
    void EnableInviteButton(HWND hPane);    // likewise (placeholder name)
    void ShowFoundSquad();              // likewise (placeholder name)
    void InitFindPane(HWND hPane);      // expanded into its WM_INITDIALOG (placeholder name)
    void UpdateSquadButtons();          // 0x45dcf0 (placeholder name)
    void InitMOTDPane(HWND hPane);      // 0x45bae0 (placeholder name)
    void InitRosterPane(HWND hPane);    // 0x45c5f0 (placeholder name)
    void FillSquadMembers(DWORD dwSquad);   // 0x45c720 (placeholder name)
    void OnRosterBtn444();              // 0x45c1d0 (placeholder name)
    void OnRosterBtn445();              // 0x45c3e0 (placeholder name)
    // The own player's squads (ids; bit 31 marks the active one).
    DWORD* GetEligibleSquadList(unsigned int* puEntries);   // 0x45fb80
    // ISquadNotify overrides
    virtual void AddPlayer(SNotifyRecord* pPlayer, int iWhat);     // 0x459080 iWhat: columns to update
    virtual void RemovePlayer(DWORD dwId);  // 0x459510
    virtual void ClearPlayers();        // 0x459060
    virtual void RemoveItem(struct SArenaInfo* pcItem);    // 0x459860
    virtual void OnArenaUpdate(struct SArenaInfo* pcArena, bool bNew);   // 0x459600
    virtual void RefreshSquadCombos();  // 0x45b970
    virtual void OnSquadListChanged();  // 0x45c1c0
    virtual void OnDataReceived(int iArg, const void* pvData, unsigned int uSize, int iType);   // 0x459900
    // IStationBase2 overrides (entered with `this` at that base, +0x8)
    virtual void OnSquadNameTaken();    // 0x45da30
    virtual void OnAlreadyLeader();     // 0x45da00
    virtual void OnSquadDlgDone();      // 0x45d9d0
    virtual void OnTreatiesTo(CVarArray<struct STreaty>* pcList);       // 0x4010f0 (folded, also the next two)
    virtual void OnTreatiesFrom(CVarArray<struct STreaty>* pcList);
    virtual void OnTreatiesWith(CVarArray<struct STreaty>* pcList);
    virtual void SquadEvent4();         // 0x45bac0 (folded with SquadEvent5)
    virtual void SquadEvent5();
    virtual void SquadEvent12();        // 0x45b960 (folded with 13 and 15)
    virtual void SquadEvent13();
    virtual void SquadEvent15();
    void OnServerList(int iArg);        // 0x45b6f0
    // The find request's answers: fill the results list.
    virtual void SquadEvent6();         // 0x45d280 players
    virtual void SquadEvent7();         // 0x45d0d0 squads
    void FillFindList(CVarArray<SSquadListEntry> cList);    // 0x45d350 (placeholder name)
    // The request list's buttons (placeholder names).
    void AcceptRequest();               // 0x45de60
    void DenyRequest();                 // 0x45e000
    void DeleteRequests();              // 0x45e1c0
    void InitUserInfo(HWND hDlg);       // 0x45e310 (placeholder name)
    // IChatListener overrides
    virtual void OnPasswordChanged();   // 0x45eaf0
    virtual void OnChatText();          // 0x45ee90
    virtual void OnHandleList(char (*pacHandles)[0x20]);    // 0x45f000
    virtual void OnHandleMissing(const char* pcHandle, const char* pcPassword); // 0x45f150

    // Sort the player list by a column and remember it.
    void SortPlayers(int iColumn)
    {
        if (m_hNotifyListWnd)
        {
            SStationPair& rcPair = m_cPairs[iColumn];
            rcPair.m_dwA = iColumn;
            ListView_SortItems(m_hNotifyListWnd, ComparePlayers, &rcPair);
            m_dwUnkf8 = iColumn;
        }
    }

    void SetServer(int iServer) { m_iServer = iServer; }
    class CRichTextWnd* GetTextWnd() { return m_pcTextWnd; }

    // WM_SIZING: the window never gets smaller than it was made.
    void OnSizing(RECT* pRect)
    {
        if (pRect->right - pRect->left < m_sizeInit.cx)
            pRect->right = pRect->left + m_sizeInit.cx;
        if (pRect->bottom - pRect->top < m_sizeInit.cy)
            pRect->bottom = pRect->top + m_sizeInit.cy;
    }

    // A click on a column header: sort by it and turn its order round.
    void OnColumnClick(int iColumn)
    {
        if (m_hNotifyListWnd)
        {
            SStationPair& rcPair = m_cPairs[iColumn];
            rcPair.m_dwA = iColumn;
            ListView_SortItems(m_hNotifyListWnd, ComparePlayers, &rcPair);
            rcPair.NextSortState(false);
            m_dwUnkf8 = iColumn;
        }
    }

    // Mark a player whose coming and going is announced, and give a sample of it.
    void SetPlayerNotify(int iId);

    // Select the first player whose name (column 0) begins with a text.
    void SelectPlayer(int iColumn, const char* pcText)
    {
        if (iColumn == 0)
        {
            ListView_SetItemState(m_hNotifyListWnd, -1, 0, LVIS_SELECTED | LVIS_FOCUSED);
            LVFINDINFO cFind;
            cFind.flags = LVFI_PARTIAL;
            cFind.psz = pcText;
            int iItem = ListView_FindItem(m_hNotifyListWnd, -1, &cFind);
            if (iItem >= 0)
            {
                ListView_SetItemState(m_hNotifyListWnd, iItem, -1, LVIS_SELECTED | LVIS_FOCUSED);
                ListView_EnsureVisible(m_hNotifyListWnd, iItem, 0);
            }
        }
    }

    COuterchangeDlg* m_pcOuterchangeDlg;    // +0x10
    CMotdDlg* m_pcMotdDlg;              // +0x14
    bool      m_bHasNotifyAlert;        // +0x18 NotifyAlert.wav is there
    bool      m_bHasNotifySound;        // +0x19 NotifySound.wav is there
    HMODULE   m_hSkinLib;               // +0x1c
    HWND      m_hWnd;                   // +0x20
    HWND      m_hWnd24;                 // +0x24
    HWND      m_hWnd28;                 // +0x28
    HWND      m_hWnd2c;                 // +0x2c
    HWND      m_hWnd30;                 // +0x30
    HWND      m_hWnd34;                 // +0x34
    DWORD     m_dwUnk38;                // +0x38
    HWND      m_hNotifyListWnd;            // +0x3c the player list view
    HWND      m_hRosterListWnd;         // +0x40 the squad roster list view
    HWND      m_hSearchListWnd;              // +0x44 the find pane's results list view
    HWND      m_hMOTDListWnd;           // +0x48 the squad message-of-the-day list view
    HWND      m_ahSquadCombo[2];        // +0x4c combo boxes FillSquadCombo refills
    HWND      m_hMessageList;           // +0x54 the lobby chat's list view
    HGDIOBJ   m_hFont;                  // +0x58
    CVarArray<SStationEntry> m_cEntries;    // +0x5c
    DWORD*    m_pdwSquads;              // +0x70 own squad ids (FillSquadCombo)
    class CGamePlayer* m_pPlayer;       // +0x74 the local player (set at 0x45bae0)
    DWORD     m_dwUnk78;                // +0x78
    int       m_iListMode;              // +0x7c set by SetListMode
    int       m_iServer;                // +0x80 selected game server (-1 = none)
    // Layout measured by MeasureLayout on WM_INITDIALOG.
    RECT      m_rcClient;               // +0x84
    SIZE      m_sizeInit;               // +0x94 initial window size (WM_SIZING minimum)
    POINT     m_ptAnchor1;              // +0x9c IDC_ST_ANCHOR1
    POINT     m_ptMessages;             // +0xa4 IDC_ST_MESSAGE_LIST
    POINT     m_ptChatEdit;             // +0xac IDC_ST_CHAT_EDIT
    POINT     m_ptChatEditPos;          // +0xb4 its client position
    POINT     m_ptAnchor2;              // +0xbc IDC_ST_ANCHOR2
    POINT     m_ptList1;                // +0xc4 IDC_ST_LIST1
    int       m_iChatEditHeight;        // +0xcc
    int       m_iList1Height;           // +0xd0
    int       m_iAnchor2Height;         // +0xd4
    SIZE      m_sizeSkin;               // +0xd8 client size of the skin window
    CRichTextWnd* m_pcTextWnd;               // +0xe0
    CVarArray<SStationPair> m_cPairs;   // +0xe4
    DWORD     m_dwUnkf8;                // +0xf8
    bool      m_bInArena;               // +0xfc set by LoginArena 0x458150, cleared by Activate
    bool      m_bUnkfd;                 // +0xfd
    bool      m_bSquadMgrActive;        // +0xfe
};

extern CAOAStationDlg g_cAOAStationDlg;     // 0x5e36f0

// The NOGFX_DIALOG chat window (vtable 0x595654). AoAChatDlg.cpp.
// Who a line comes from and what kind it is, as the chat list shows them.
struct SChatSender
{
    CStr m_cFrom;                       // +0x00
    CStr m_cType;                       // +0x0c
};

class CAOAChatDlg
{
public:
    CAOAChatDlg() { m_hWnd = NULL; m_hListWnd = NULL; }
    ~CAOAChatDlg();                     // inlined into its atexit thunk 0x461610
    virtual void IncomingMessage(struct SChatSender* pSender, const char* pcText);   // 0x461790
    void Close();                       // 0x461640
    void Open(HWND hParent);            // 0x461660

    HWND m_hWnd;                        // +0x04
    HWND m_hListWnd;                    // +0x08 the message list view
};
extern CAOAChatDlg g_cAOAChatDlg;       // 0x5e3808


#include "SoundNames.hpp"
#include "aoa_sound.hpp"

// Dialog procedure of IDD_LOGIN_ERR; lParam is the error code.
BOOL CALLBACK LoginErrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);  // 0x447900

// Set to `this` by the CAOAStationDlg constructor (0x4572a0).
extern CAOAStationDlg* g_pcAOAStationDlg;    // 0x5e36e4

#define IDC_BTN_SQUADMGR 0x464

// Controls MeasureLayout anchors to the bottom-right corner. IDs 0x48e and
// 0x48f are not in dialog 0x80's own template; their role is unknown.
#define IDC_ST_ANCHOR1          0x48e
#define IDC_ST_ANCHOR2          0x48f
#define IDC_ST_LIST1            1000    // SysListView32 "List1"

#endif
