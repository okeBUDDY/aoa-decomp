// The user list of the flight view (original: D:\dv\aoa\src\AoAClientCode\
// UserListDx.cpp, 0x47d6e0-0x483414): a table of the players that is drawn with
// textured rectangles. AoASceneParts.h has an older view of the window for the
// files that only see the scene. Placeholder names, except those in the log and
// assert texts.
#ifndef USERLISTDX_HPP
#define USERLISTDX_HPP

#include "../UtilCode/Str.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/LinkList.hpp"
#include "../GfxCode/GfxWin.hpp"
#include "../DirectXCode/Dx7Api.hpp"
#include "../DirectXCode/DxFVF.hpp"

class CGameShip;
class CGfxChatWin;

// The columns, from left to right; the header button of each is the panel with
// the same number.
enum
{
    USERCOL_NAME,
    USERCOL_KILLS,                   // kills/deaths
    USERCOL_DISPOSITION,
    USERCOL_TEAM,
    USERCOL_PING,
    USERCOL_FPS,                     // these two only for those who may see them
    USERCOL_SHIELDS,
    USERCOL_SQUAD,
    USERCOL_SCORE,
    USERCOL_COUNT
};

// The panels behind the header buttons.
enum
{
    USERPANEL_CLOSE  = 9,
    USERPANEL_SLIDER = 10,
    USERPANEL_FIRST_COLUMN = 11,     // the buttons that show and hide columns 1 to 8
    USERPANEL_LAST_COLUMN = 18,
    USERPANEL_SIZEBAR = 19,
    USERPANEL_COUNT  = 20
};

// The tags of the parts: the kind, and a number in the low byte.
#define USERTAG_KIND        0xffffff00
#define USERTAG_INDEX       0x000000ff
#define USERTAG_HEADER      0xabcd0f00
#define USERTAG_CLOSE       0xc702ff00
#define USERTAG_SIZEBAR     0xb7060f00
#define USERTAG_SLIDER      0x67890f00
#define USERTAG_CELL        0xc7050f00
#define USERTAG_COLUMN      0x6b780f00
#define USERTAG_HOVER       0xff00ff00

#define USERLIST_TEX_SIZE   256
#define USERLIST_SEG_SIZE   128      // each body texture has two halves

// One player.
struct SUserEntry                                   // 0x60 bytes
{
    SUserEntry();                                   // 0x47d6e0
    // new texts for the ship's data; whether the one of column uColumn changed
    bool Update(unsigned int uColumn);              // 0x47d820

    CGameShip* GetShip() const { return m_pcShip; }
    int GetShields() const;                         // inline in UserListDx.cpp

    CGameShip*        m_pcShip;      // +0x00
    bool              m_bIsSelf;     // +0x04
    int               m_iLine;       // +0x08 in its body texture, -1 when it isn't in one
    int               m_iSegment;    // +0x0c that texture
    CVarArray<CStr>   m_cTexts;      // +0x10 one for each column, like the rest
    CVarArray<bool>  m_cChanged;    // +0x24
    CVarArray<SRect> m_cRects;      // +0x38 in the texture
    CVarArray<DWORD> m_cSegments;   // +0x4c
};

// The vertices of a column (placeholder name): copied with Assign.
class CUserVertexList : public CVarArray<unsigned int>
{
public:
    CUserVertexList& operator=(const CUserVertexList& rcOther)
    {
        m_bSimpleCopy = rcOther.m_bSimpleCopy;
        Assign(rcOther.m_uCount, rcOther.m_pacList);
        return *this;
    }
};

// One column.
struct SUserColumn                                  // 0x34 bytes
{
    unsigned int m_uId;              // +0x00
    int          m_iWidth;           // +0x04
    CUserVertexList m_cVertices;     // +0x08 its first vertex in each body texture
    int          lFVFSegCount;       // +0x1c rectangles in each (original name)
    SRect        m_sTex;             // +0x20 of the first line
    bool         m_bAscending;       // +0x30
    bool         m_bShown;           // +0x31
};

// A textured part of the frame.
struct SUserFramePart                               // 0x14 bytes
{
    SRect m_sTex;                    // +0x00
    int   m_iVertex;                 // +0x10
};

// What the user list draws for a panel.
struct SUserPanelQuad                               // 0x8 bytes
{
    int   m_iVertex;                 // +0x00 its first one
    DWORD m_dwFadeStart;             // +0x04 0 = not started
};

// A header button or one of the other parts that can be pressed.
class CUserPanel : public CWinBtn                   // 0x164 bytes, vtable 0x595e08
{
public:
    CUserPanel() : CWinBtn(NULL)                    // 0x47da90
    {
        m_sQuad.m_iVertex = 0;
        m_sQuad.m_dwFadeStart = 0;
        m_bFading = false;
        m_bFadeOut = TRUE;
    }
    SRect& GetTex() { return m_sTex; }
    int GetVertex() { return m_sQuad.m_iVertex; }
    void SetVertex(int iVertex) { m_sQuad.m_iVertex = iVertex; }
    // makes the window as large as its image
    void FitTex() { SetSize(m_sTex.GetWidth(), m_sTex.GetHeight()); }

    SRect m_sUnk134;                 // +0x134
    SRect m_sTex;                    // +0x144
    SUserPanelQuad m_sQuad;          // +0x154
    bool  m_bFading;                 // +0x15c
    BOOL  m_bFadeOut;                // +0x160
};

// A width and a height that are set together (placeholder name).
struct SUserSize
{
    void Set(int iWidth, int iHeight) { m_iWidth = iWidth; m_iHeight = iHeight; }
    int GetWidth() { return m_iWidth; }
    int GetHeight() { return m_iHeight; }

    int m_iWidth;
    int m_iHeight;
};

// A window without a drawing of its own.
class CUserListDx : public CGfxWin, public IWinNotify, public IWinBtnNotify     // 0x4f4 bytes
{
public:
    CUserListDx();                                  // 0x47dad0
    virtual ~CUserListDx();                         // 0x47de40
    virtual void Write(CDataStream* pcStream);      // 0x47ed10
    virtual bool Read(CDataStream* pcStream, bool bSize);   // 0x47efb0
    virtual CGfxWin* OnMouse(CGameWndMgr* pcMouse); // 0x47f2c0

    // IWinNotify
    virtual void OnWinMoved(SWinRef* pcRef, SRect* psWindow);                   // 0x482760
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);  // 0x482790
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);             // 0x482590
    virtual void OnWinShown(SWinRef* pcRef, bool bOn);                          // 0x482d20
    virtual void OnWinHover(SWinRef* pcRef, bool bOn);                          // 0x482aa0
    // IWinBtnNotify
    virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);             // 0x482f20

    void Setup();                                   // 0x47e040
    void SetChatWin(CGfxChatWin* p) { m_pcChatWin = p; }
    void SetSurface(CDx3DSurface* pc3D);            // 0x480b50
    void Restore();                                 // 0x480eb0
    void Update(DWORD dwNow);                       // 0x47f750
    void Draw(IDirect3DDevice7* piDevice);          // 0x483280
    void AddPlayer(CGameShip* pShip, bool bIsSelf); // 0x47f790
    void RemovePlayer(CGameShip* pShip);            // 0x47fa00
    void Refresh(CGameShip* pShip);                 // 0x47fbe0
    // the columns only some may see
    void ShowDetails(bool bOn);                     // 0x47f6a0

    // One of the textures with the lines of the table.
    struct SBodySeg                                 // 0x74 bytes
    {
        DWORD    m_dwTexture;        // +0x00
        CGfxList m_cList;            // +0x04
        int      m_iVertices;        // +0x6c
        bool     m_bShown;           // +0x70
    };

private:
    void Sort(unsigned int uColumn, bool bAscending);       // 0x47fc70
    SUserColumn* AddColumn(unsigned int uId);       // 0x480130
    SUserColumn* FindColumn(const unsigned int& ruId) { return m_cColumns.GetItem(ruId); }
    SUserColumn* GetColumn(unsigned int uId) { return m_cColumns.GetItem(uId); }
    int  AddTableBodySeg();                         // 0x480220 (original name)
    CUserPanel& GetPanel(int iPanel)
    {
        unsigned int uPanel = iPanel;
        return m_cPanels[uPanel];
    }
    void ShowColumn(int iColumn, bool bOn);         // 0x480630
    void Layout();                                  // 0x481000 places the texts
    void AdjustBodySize();                          // 0x4812e0 (original name)
    void DrawTexts();                               // 0x4813d0 into the textures
    void ClearHidden();                             // 0x481550
    void DrawEntry(unsigned int uSegment, CDxSurface* pcTexture, SUserEntry* psEntry, int iLine);   // 0x4816a0
    // the entry and column at a point on the screen, and where the cell is in
    // the window (psCell can be NULL)
    bool GetCell(int iX, int iY, CLinkIDNode<SUserEntry, unsigned int>** ppcNode, unsigned int* puColumn, SRect* psCell);  // 0x481860
    void LayoutBars(SRect* psWindow);               // 0x4819f0
    void LayoutFrame(SRect* psScreen);              // 0x481ad0
    void LayoutSlider(SRect* psScreen);             // 0x481df0
    // the part of the texture on a panel (placeholder name)
    void SetPanelTex(CUserPanel* pcPanel, SRect sTex)
    {
        m_cPanelList.SetTexRect(pcPanel->m_sQuad.m_iVertex, 0, &sTex, USERLIST_TEX_SIZE, USERLIST_TEX_SIZE);
    }
    // puts a part of the frame at a place (placeholder name)
    void SetPartPosition(int iVertex, SRect sRect)
    {
        m_cBackground.SetPosition(iVertex, &sRect, 0, 1.0f);
    }
    void FadeColumns(DWORD dwNow);                  // 0x481ee0
    void FadeClose(DWORD dwNow);                    // 0x482300
    void UpdateSlider();                            // 0x4823f0
    void ScrollTo(SRect* psSlider);                 // 0x4824e0

    CDx3DSurface* m_pc3D;            // +0x114
    CGfxChatWin*  m_pcChatWin;       // +0x118
    CVarArray<SBodySeg> m_cBody;     // +0x11c
    CGfxList      m_cBackground;     // +0x130 the frame
    CGfxList      m_cPanelList;      // +0x198 the panels
    unsigned int  m_uSortColumn;     // +0x200
    CUserPanel    m_cHoverCell;      // +0x204 lights up the cell under the cursor
    int           m_iHoverSeg;       // +0x368 its body texture, -1 for none
    CGfxList      m_cBackFrame;      // +0x36c what is behind it all
    int           m_iBackFrame;      // +0x3d4 its first vertex
    CDxTex        m_cTexture;        // +0x3d8
    DWORD         m_uSourceSurfaceID;    // +0x430 (original name)
    bool          m_bDetails;        // +0x434
    SUserSize     m_sCorner;         // +0x438
    int           m_iBorder;         // +0x440
    int           m_iMarginRight;    // +0x444
    int           m_iMarginBottom;   // +0x448
    int           m_iLineHeight;     // +0x44c
    int           m_iSliderEnd;      // +0x450 height of the ends of the slider
    int           m_iSliderMiddle;   // +0x454 and of its middle
    int           m_iHeaderHeight;   // +0x458
    int           m_lBodyHeight;     // +0x45c (original name)
    int           m_iTrackTop;       // +0x460
    int           m_iTrackBottom;    // +0x464
    int           m_iTrackLength;    // +0x468
    int           m_iSliderLength;   // +0x46c
    int           m_iTopLine;        // +0x470 the first line in view
    SUserSize     m_sColumns;        // +0x474 of the buttons that show columns
    int           m_iColumnsLeft;    // +0x47c
    bool          m_bShowFps;        // +0x480 once m_bDetails is set
    bool          m_bShowShields;    // +0x481
    CVarArray<CUserPanel>     m_cPanels;     // +0x484
    CVarArray<CGfxWin>       m_cBars;       // +0x498 where the hidden parts come out
    CVarArray<SUserFramePart> m_cFrameParts; // +0x4ac
    CLinkIDList<SUserEntry>   m_cEntries;    // +0x4c0
    CVarArray<SUserColumn>    m_cUnk4d0;     // +0x4d0
    CLinkIDList<SUserColumn>  m_cColumns;    // +0x4e4
};
typedef char CheckUserPanel[sizeof(CUserPanel) == 0x164 ? 1 : -1];
typedef char CheckUserEntry[sizeof(SUserEntry) == 0x60 ? 1 : -1];
typedef char CheckUserListDx[sizeof(CUserListDx) == 0x4f4 ? 1 : -1];

#endif
