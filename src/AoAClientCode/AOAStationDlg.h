// The station (lobby) window's state, the counterpart of CAOALoginDlg. Not an
// MFC class: CStationDlg (StationDlg.h) forwards its messages to
// StationDlgProc, which works on the global g_cAOAStationDlg. The class name
// comes from the log string "CAOAStationDlg::SetSquadMgrActive ...".
// It has four polymorphic bases (vptrs at +0x0, +0x4, +0x8, +0xc); only the
// second one's role is known so far.
#ifndef AOASTATIONDLG_H
#define AOASTATIONDLG_H

#include "../UtilCode/Str.hpp"
#include "../UtilCode/VarArray.hpp"
#include "ChatListener.h"
#include "../AoAIncludeCode/AoA_Notify.hpp"

struct SStationText;

// Listener interface registered with the client comm object. Its only slot
// receives station text messages. CAOAStationDlg's override (0x4577d0) is
// entered with `this` pointing at this base (+0x4).
class ICommListener
{
public:
    virtual void OnStationText(SStationText* pMsg, int iUnused);
};

// The other three bases; roles unknown. The first one's constructor stores no
// vptr in CAOAStationDlg's constructor, so it is declared novtable.
// The first is CSquadMgr's listener; slot 0 adds one player to the list view (index -1 appends).
typedef ISquadNotify IStationBase0;   // AoA_Notify.hpp
// The game listener list's interface (24 slots). Placeholder names; the
// comments give the argument bytes of the base's empty default bodies.
class IStationBase2
{
public:
    virtual void SquadEvent0(int iArg);         // 4
    virtual void OnSquadNameTaken();            // slot 1
    virtual void OnAlreadyLeader();             // slot 2
    virtual void OnSquadDlgDone();              // slot 3
    virtual void SquadEvent4();
    virtual void SquadEvent5();
    virtual void SquadEvent6();
    virtual void SquadEvent7();
    virtual void SquadEvent8();
    virtual void SquadEvent9();
    virtual void SquadEvent10();
    virtual void SquadEvent11();
    virtual void SquadEvent12();
    virtual void SquadEvent13();
    virtual void SquadEvent14(int iArg);        // 4
    virtual void SquadEvent15();
    virtual void SquadEvent16(int iArg);        // 4
    // Treaty state changes; bNotify shows a message box.
    virtual void OnTreatyProposed(int iArg, bool bNotify);  // 8
    virtual void OnTreatyAccepted(int iArg, bool bNotify);  // 8
    virtual void OnTreatyCanceled(int iArg, bool bNotify);  // 8
    // The three treaty lists changed (from SetTreatiesTo/From/With).
    virtual void OnTreatiesTo(CVarArray<struct STreaty>* pcList);      // slot 20
    virtual void OnTreatiesFrom(CVarArray<struct STreaty>* pcList);    // slot 21
    virtual void OnTreatiesWith(CVarArray<struct STreaty>* pcList);    // slot 22
    virtual void SquadEvent23(int iArg1, int iArg2, int iArg3);    // 0xc
};

class CSkinWnd                          // placeholder for the object at +0xe0
{
public:
    CSkinWnd();                         // 0x5664a0 (0xc bytes)
    void Create(HWND hParent);          // 0x5664c0
    void Destroy();                     // 0x566600
    void Move(int iX, int iY, int iWidth, int iHeight);         // 0x566620
    void AddText(const char* pcText, int iArg1, int iArg2);    // 0x566650
    void AddLink(const char* pcText);   // 0x5667f0 (placeholder name)
    // copy the characters [iMin, iMax) of the rich-edit text into *pcOut
    void GetTextRange(CStr* pcOut, int iMin, int iMax);     // 0x566cf0

    HWND m_hWnd;                        // +0x00
    BYTE m_abUnrecovered[0x8];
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

// Common base of the two owned panels; Show is shared.
class CStationPanel
{
public:
    void Show();                        // 0x47ab80
};

// Owned helper objects (+0x10, +0x14); roles unknown.
class CStationHelper10 : public CStationPanel
{
public:
    void Open(const char* pcName, int iArg1, int iArg2);    // 0x47a7d0
    CStationHelper10();                 // 0x47a3e0
    ~CStationHelper10();                // 0x47a4d0
    BYTE m_abUnrecovered[0x28];
};
class CStationHelper14 : public CStationPanel
{
public:
    void AddPage(const char* pcName, int iArg1, int iArg2); // 0x471790
    void Select();                      // 0x471770
    void Reset();                       // 0x4715c0
    CStationHelper14();                 // 0x4711c0
    ~CStationHelper14();                // 0x471200
    BYTE m_abUnrecovered[0x18];
};

// Element of the list at +0x5c: three strings and two words (0x2c bytes).
// Its destructor is the COMDAT at 0x403630.
// What a request list entry (SStationEntry::m_dwUnk28) asks for.
enum ERequestKind
{
    REQUEST_NOTE,                       // a note: only to be removed
    REQUEST_INVITATION,                 // a squad invites the own player
    REQUEST_SOLICITATION                // a player asks to join the own squad
};

struct SStationEntry
{
    CStr  m_cStr0;                      // +0x00
    CStr  m_cStr0c;                     // +0x0c
    CStr  m_cStr18;                     // +0x18
    DWORD m_dwUnk24;                    // +0x24
    DWORD m_dwUnk28;                    // +0x28 kind (ERequestKind)
    const char* GetFrom() { return m_cStr0c.m_pcStr; }
    const char* GetSquad() { return m_cStr18.m_pcStr; }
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

#include "../AoAIncludeCode/SquadMgr.hpp"

int CALLBACK ComparePlayers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);   // 0x458ea0

class CAOAStationDlg : public IStationBase0, public ICommListener,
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
    virtual void OnStationText(SStationText* pMsg, int iUnused);   // 0x4577d0 (ICommListener)
    virtual void StationMessageBox(const char* pcText);             // 0x45f120 (IChatListener)
    void Close();                       // 0x457e00
    bool LoginArena(bool bFullScreen);  // 0x458150
    void SetListMode(int iMode);        // 0x458cc0 which players the list view shows
    void FillListFromStation();         // 0x458d40
    void FillListFromSquadMgr();        // 0x458e40
    void Resize();                      // 0x458970 (WM_SIZE)
    void InitControls(HWND hDlg);       // 0x457810
    void FillDisplayCombos();           // 0x457e80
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
    virtual void RemoveItem(SSquadItem* pcItem);    // 0x459860
    virtual void OnArenaUpdate(struct SArenaInfo* pcArena, int iArg);   // 0x459600
    virtual void RefreshSquadCombos();  // 0x45b970
    virtual void OnSquadListChanged();  // 0x45c1c0
    virtual void OnDataReceived(int iArg, const void* pvData, unsigned int uSize, int iType);   // 0x459900
    // IStationBase2 overrides (entered with `this` at that base, +0x8)
    virtual void OnSquadNameTaken();    // 0x45da30
    virtual void OnAlreadyLeader();     // 0x45da00
    virtual void OnSquadDlgDone();      // 0x45d9d0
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

    CStationHelper10* m_pHelper10;      // +0x10
    CStationHelper14* m_pHelper14;      // +0x14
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
    CSkinWnd* m_pSkinWnd;               // +0xe0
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

    HWND m_hWnd;                        // +0x04 (AoAClient.cpp reads it as g_hChatDlg)
    HWND m_hListWnd;                    // +0x08 the message list view
};
extern CAOAChatDlg g_cAOAChatDlg;       // 0x5e3808


// A game-server/arena entry from the squad manager.
struct SArenaInfo
{
    // Only destroys the strings; defined out of line in AoA_Client_Comm.cpp,
    // where the original's copy (0x436160) sits.
    ~SArenaInfo();

    DWORD m_dwId;                       // +0x00 (0: the totals record)
    DWORD m_dwUnk04;                    // +0x04
    int  m_iPlayers;                    // +0x08 players in the arena
    CStr m_cName;                       // +0x0c
    CStr m_cStr18;                      // +0x18
    CStr m_cBackground;                 // +0x24
    CStr m_cTerrain;                    // +0x30
    int  m_iMinLevel;                   // +0x3c lowest player level allowed in
};

#include "../AoAIncludeCode/SoundNames.hpp"

class CSound                                        // derives from XaudioPlayer
{
public:
    CSound(HINSTANCE hInstance);        // 0x492b30
    virtual ~CSound();
    void Init();                        // 0x493610
    // Placeholder names: whether sound iSound at pTo is heard from pFrom, and play it.
    bool IsAudible(int iSound, struct SShipState* pFrom, struct SShipState* pTo);   // 0x494440
    void Play(int iSound, int iArg1, int iArg2);    // 0x493fe0
    void Fn4937e0(int iSound, int iArg);            // 0x4937e0
    // A sound streamed from a file (placeholder names but the first).
    void CreateStreamBuffer(int iSound, struct SWaveHeader* psHeader, int iBytes);  // 0x493740
    int  GetWritePos(int iSound);                   // 0x494800
    int  GetPlayPos(int iSound);                    // 0x494870
    void FillStream(int iSound, FILE* pFile, int iBytes, int iPos);     // 0x4948e0
    void SetVolume(int iSound, int iVolume);        // 0x494290 (placeholder name)
    void Stop(int iSound);                          // 0x493f30 (placeholder name)
    void SetPan(int iSound, int iPan);              // 0x494370 (placeholder name)

    // Check the list of unpacked sounds; false when some are missing or out of
    // date, and then TranslateSounds unpacks them (placeholder names).
    bool CheckSounds(const char* pcList);           // 0x492cf0
    void TranslateSounds(const char* pcList);       // 0x492f80
    int  GetSoundCount() { return m_iSoundCount; }
    int  GetSoundsDone() { return m_iSoundsDone; }
    int  GetPercent() { return m_iPercent; }

    BYTE m_abUnk04[0x20];
    class CSoundNames* m_pcNames;                   // +0x24
    BYTE m_abUnk28[0x240 - 0x28];
    int  m_iSoundCount;                             // +0x240 sounds to unpack
    int  m_iSoundsDone;                             // +0x244
    int  m_iPercent;                                // +0x248 of the current sound
    BYTE m_abUnk24c[8];
    char m_acSoundFile[0x40];                       // +0x254 name of the current sound
    int  m_iUnk294;                                 // +0x294 -1 at first
    DWORD m_dwUnk298;                               // +0x298
};
extern CSound* g_pSound;                // 0x5e34f0

// Dialog procedure of IDD_LOGIN_ERR; lParam is the error code.
BOOL CALLBACK LoginErrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);  // 0x447900

// Set to `this` by the CAOAStationDlg constructor (0x4572a0).
extern CAOAStationDlg* g_pAOAStationDlg;    // 0x5e36e4

#define IDC_BTN_SQUADMGR 0x464

// Controls MeasureLayout anchors to the bottom-right corner. IDs 0x48e and
// 0x48f are not in dialog 0x80's own template; their role is unknown.
#define IDC_ST_ANCHOR1          0x48e
#define IDC_ST_ANCHOR2          0x48f
#define IDC_ST_LIST1            1000    // SysListView32 "List1"

#endif
