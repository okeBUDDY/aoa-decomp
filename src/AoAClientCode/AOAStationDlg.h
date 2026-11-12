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

// Listener interface registered with the client comm object.
class ICommListener
{
public:
    virtual void OnCommEvent();
};

// The other three bases; roles unknown. The first one's constructor stores no
// vptr in CAOAStationDlg's constructor, so it is declared novtable.
class __declspec(novtable) IStationBase0 { public: virtual void Unknown0(); };
class IStationBase2 { public: virtual void Unknown0(); };
class IStationBase3 { public: virtual void Unknown0(); };

class CSkinWnd                          // placeholder for the objects at +0xdc/+0xe0
{
public:
    CSkinWnd();                         // 0x5664a0 (0xc bytes)
    void Destroy();                     // 0x566600
    void AddText(const char* pcText, int iArg1, int iArg2);    // 0x566650

    BYTE m_abUnrecovered[0xc];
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

// Owned helper objects (+0x10, +0x14); roles unknown.
class CStationHelper10
{
public:
    CStationHelper10();                 // 0x47a3e0
    ~CStationHelper10();                // 0x47a4d0
    BYTE m_abUnrecovered[0x28];
};
class CStationHelper14
{
public:
    CStationHelper14();                 // 0x4711c0
    ~CStationHelper14();                // 0x471200
    BYTE m_abUnrecovered[0x18];
};

// Element of the list at +0x5c: three strings and two words (0x2c bytes).
// Its destructor is the COMDAT at 0x403630.
struct SStationEntry
{
    CStr  m_cStr0;                      // +0x00
    CStr  m_cStr0c;                     // +0x0c
    CStr  m_cStr18;                     // +0x18
    DWORD m_dwUnk24;                    // +0x24
    DWORD m_dwUnk28;                    // +0x28
};

// Element of the list at +0xe4 (8 bytes).
struct SStationPair
{
    DWORD m_dwA;
    DWORD m_dwB;
};

// Object reached through CAoAGame (0x4b1c00) that keeps a list of
// IStationBase2 listeners.
class CGameListenerList
{
public:
    void RemoveListener(IStationBase2* pListener);  // 0x4c6760
};

class CAOAStationDlg : public IStationBase0, public ICommListener,
                       public IStationBase2, public IStationBase3
{
public:
    int GetPlayerId();      // 0x45fb50 (read from the game's player object)
    CAOAStationDlg();                   // 0x4572a0
    ~CAOAStationDlg();                  // 0x4574b0
    void DestroyWindows();              // 0x457610
    void SetSquadMgrActive(bool bActive);   // 0x457680
    void Shutdown();                    // 0x4576e0
    void Activate();                    // 0x457770
    void Show();                        // 0x4577b0
    void OnStationText(SStationText* pMsg, int iUnused);   // 0x4577d0
    void Close();                       // 0x457e00
    bool LoginArena(bool bFullScreen);  // 0x458150

    CStationHelper10* m_pHelper10;      // +0x10
    CStationHelper14* m_pHelper14;      // +0x14
    bool      m_bUnk18;                 // +0x18
    bool      m_bUnk19;                 // +0x19
    HMODULE   m_hSkinLib;               // +0x1c
    HWND      m_hWnd;                   // +0x20
    HWND      m_hWnd24;                 // +0x24
    HWND      m_hWnd28;                 // +0x28
    HWND      m_hWnd2c;                 // +0x2c
    HWND      m_hWnd30;                 // +0x30
    HWND      m_hWnd34;                 // +0x34
    DWORD     m_dwUnk38;                // +0x38
    DWORD     m_dwUnk3c;                // +0x3c
    DWORD     m_dwUnk40;                // +0x40
    DWORD     m_dwUnk44;                // +0x44
    DWORD     m_dwUnk48;                // +0x48
    DWORD     m_adwUnk4c[2];            // +0x4c
    DWORD     m_dwUnk54;                // +0x54
    HGDIOBJ   m_hFont;                  // +0x58
    CVarArray<SStationEntry> m_cEntries;    // +0x5c
    DWORD     m_dwUnk70;                // +0x70
    DWORD     m_dwUnk74;                // +0x74
    DWORD     m_dwUnk78;                // +0x78
    int       m_iUnk7c;                 // +0x7c
    int       m_iServer;                // +0x80 selected game server (-1 = none)
    DWORD     m_adwUnk84[4];            // +0x84
    DWORD     m_adwUnk94[14];           // +0x94
    DWORD     m_dwUnkcc;                // +0xcc
    DWORD     m_dwUnkd0;                // +0xd0
    DWORD     m_dwUnkd4;                // +0xd4
    DWORD     m_dwUnkd8;                // +0xd8
    CSkinWnd* m_pTextWnd;               // +0xdc
    CSkinWnd* m_pSkinWnd;               // +0xe0
    CVarArray<SStationPair> m_cPairs;   // +0xe4
    DWORD     m_dwUnkf8;                // +0xf8
    bool      m_bInArena;               // +0xfc set by LoginArena 0x458150, cleared by Activate
    bool      m_bUnkfd;                 // +0xfd
    bool      m_bSquadMgrActive;        // +0xfe
};

extern CAOAStationDlg g_cAOAStationDlg;     // 0x5e36f0

// The chat window object (AoAChatDlg.cpp). Placeholder.
class CAoAChatDlg
{
public:
    void Close();                       // 0x461640
    void Open(HWND hParent);            // 0x461660
};
extern CAoAChatDlg g_cAoAChatDlg;       // 0x5e3808

class CSquadMgr
{
public:
    void RemoveListener(class CAOAStationDlg* pDlg);    // 0x4a0b60
    struct SArenaInfo* FindArena(int iId);              // 0x4a1470
};

// A game-server/arena entry from the squad manager.
struct SArenaInfo
{
    BYTE m_abUnrecovered[0x24];         // +0x00
    CStr m_cBackground;                 // +0x24
    CStr m_cTerrain;                    // +0x30
};

class CSound
{
public:
    void Init();                        // 0x493610
};
extern CSound* g_pSound;                // 0x5e34f0

// Dialog procedure of IDD_LOGIN_ERR; lParam is the error code.
BOOL CALLBACK LoginErrDlgProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam);  // 0x447900

// Set to `this` by the CAOAStationDlg constructor (0x4572a0).
extern CAOAStationDlg* g_pAOAStationDlg;    // 0x5e36e4

#define IDC_BTN_SQUADMGR 0x464

#endif
