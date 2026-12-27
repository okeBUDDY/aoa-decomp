// The window that shows and changes what the keys and the joystick do
// (CtrlCfgWin.cpp). Placeholder names.
#ifndef CTRLCFGWIN_HPP
#define CTRLCFGWIN_HPP

#include "WinDropList.hpp"
#include "AoA_ShipSystem.hpp"
#include "AoAGame.h"
#include "KeyMgr.hpp"
#include "GameView.hpp"
#include "DxWin.hpp"
#include "Dx7Api.hpp"

// The tags of the buttons: the high word says which kind, the low word which one.
enum
{
    CTRLBTN_KIND   = 0xffff0000,
    CTRLBTN_GROUP  = 0xffaa0000,
    CTRLBTN_ACTION = 0xb7810000,

    CTRLACTION_SAVE = 0,
    CTRLACTION_DEFAULTS,
    CTRLACTION_COUNT,

    CTRLROW_UNMAP = 0,
    CTRLROW_DEFAULT,
    CTRLROW_DELETE,
    CTRLROW_DUPLICATE,
    CTRLROW_COUNT,

    // the texts of the key table: this, the row in the high word and the column
    CTRLTEXT_KEY   = 0xfa00
};

// A button with a frame and a text for one of the groups above the table.
struct SCtrlGroupBtn                                // 0x14 bytes
{
    int      m_iBlock;                  // +0x00
    int      m_iLine;                   // +0x04
    int      m_iGroup;                  // +0x08 the key manager's
    int      m_iWidth;                  // +0x0c
    CWinBtn* m_pcBtn;                   // +0x10
};

// A button in the row under the mouse.
struct SCtrlRowBtn                                  // 0x10 bytes
{
    // the first of its two rectangles in the block; the icon is the second
    void SetRects(int iFirst)
    {
        m_iBack = iFirst;
        m_iIcon = iFirst + 1;
    }

    int      m_iBack;                   // +0x00
    int      m_iIcon;                   // +0x04
    int      m_iIndex;                  // +0x08 CTRLROW_*
    CWinBtn* m_pcBtn;                   // +0x0c
};

// The same for the two actions below it. A type of its own: the exe has the
// functions of its list behind those of SCtrlRowBtn's.
struct SCtrlActionBtn                               // 0x14 bytes
{
    int      m_iBlock;                  // +0x00
    int      m_iLine;                   // +0x04
    int      m_iUnk08;                  // +0x08 not used
    int      m_iWidth;                  // +0x0c
    CWinBtn* m_pcBtn;                   // +0x10
};

// VTABLE: AOA_2_8_0 0x59565c IWinNotify
// VTABLE: AOA_2_8_0 0x5956a0 IWinBtnNotify
// VTABLE: AOA_2_8_0 0x5956a4 ISliderNotify
// VTABLE: AOA_2_8_0 0x5956a8 ITableNotify
// VTABLE: AOA_2_8_0 0x5956bc ITableDrawNotify
// VTABLE: AOA_2_8_0 0x5956c4 IWinTextNotify
// VTABLE: AOA_2_8_0 0x5956cc CGfxWin
// VTABLE: AOA_2_8_0 0x5956f4 CKeyView
class CCtrlCfgWin : public CGfxWin, public IWinTextNotify, public ITableDrawNotify, public ITableNotify,
    public CKeyView, public ISliderNotify, public IWinBtnNotify, public IWinNotify      // 0xaf4 bytes
{
public:
    CCtrlCfgWin();                                  // 0x461cd0
    virtual ~CCtrlCfgWin();                         // 0x462490
    virtual bool OnKey(CKeyMgr* pcKeyMgr);          // 0x463370

    // IWinTextNotify
    virtual void OnEnter(int iId, CStr* pcText);    // 0x463420
    // ITableDrawNotify
    virtual void OnDrawCell(int iId, SWinTableDraw* psDraw);    // 0x465590
    virtual void OnDrawn(int iId, int iLines);      // 0x565840
    // ITableNotify
    virtual void OnLinesChanged(int iId, int iLines, int iOldLines);    // 0x465710
    virtual void OnHover(int iId, int iRow, SWinTableCell* pcCell, bool bOn);   // 0x4636a0
    virtual void OnClick(int iId, int iRow, SWinTableCell* pcCell, CGameWndMgr* pcMouse);   // 0x463840
    // CKeyView
    virtual void OnKeyAdded(CKeyInfo* pcKey, int iArg);         // 0x465790
    virtual void OnKeyChanged(CKeyInfo* pcKey, int iArg);       // 0x465900
    virtual void OnKeyRemoved(CKeyInfo* pcKey);     // 0x465880
    virtual void OnGroup(int iGroup);               // 0x4659c0
    // ISliderNotify
    virtual void OnSlide(int iId, int iPos, SRect* psThumb);    // 0x4632e0
    // IWinBtnNotify
    virtual void OnPress(CWinBtn* pcBtn, bool bDown, bool bInside);             // 0x462b80
    // IWinNotify
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);  // 0x4631b0
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);             // 0x4632a0
    virtual void WinChangedVisibile(SWinRef* pcRef, bool bOn);  // 0x462b20
    virtual void OnWinHover(SWinRef* pcRef, bool bOn);          // 0x462810

    void Setup(CDx3DSurface* pc3D);                 // 0x4639a0
    void AddGroup(const char* pcText, int iGroup);  // 0x4648e0
    void PlaceRowButtons(int iRow);                 // 0x464c40
    void DuplicateKey(int iRow);                    // 0x464d80
    void DeleteKey(int iRow);                       // 0x464f20
    void UnmapKey(int iRow);                        // 0x4650b0
    void RestoreKey(int iRow);                      // 0x465200
    void Layout();                                  // 0x4653a0
    void UpdateTables(CDx7Api::SView* pView);       // 0x465560
    void Draw(IDirect3DDevice7* piDevice, bool bScene);         // 0x465a10
    void Unknown465b80(int iArg) {}                 // 0x465b80

    void HideRowButtons()
    {
        for (unsigned int i = 0; i < m_cRowBtns.GetCount(); i++)
            m_cRowBtns[i].m_pcBtn->Show(false);
        m_cBtnBlock.HideAll();
    }

    CDx3DSurface* m_pc3D;               // +0x134
    CKeyMgr*      m_pcKeyMgr;           // +0x138
    unsigned long m_uTextureID;         // +0x13c ctrlcfg1.tga (name from an assert)
    CWinTable     m_cKeys;              // +0x140 "Key Table": the actions and their keys
    CWinTable     m_cStatus;            // +0x2c0 "Status Table"
    CWinSlider    m_cSlider;            // +0x440
    CDxTextBlock  m_cText;              // +0x6c8
    CDxFVFBlock   m_cBlock;             // +0x700
    int           m_iFrame;             // +0x7a8 blocks in m_cBlock: around the keys
    int           m_iRowBacks;          // +0x7ac three for each row in view
    unsigned int  m_uRows;              // +0x7b0
    int           m_iTrack;             // +0x7b4
    int           m_iThumb;             // +0x7b8
    CDxEditBox    m_cEdit;              // +0x7bc over the key being changed
    SWinColor     m_sTextColor;         // +0x9e8
    SWinColor     m_sDimColor;          // +0x9ec
    SWinColor     m_sListColor;         // +0x9f0
    SWinColor     m_sOnColor;           // +0x9f4 a button under the mouse
    SWinColor     m_sHintColor;         // +0x9f8 also the group on show
    SWinColor     m_sOffColor;          // +0x9fc
    SWinColor     m_sWarnColor;         // +0xa00
    bool          m_bShowHint;          // +0xa04
    int           m_iHintRow;           // +0xa08 the last row of m_cStatus
    CVarArray<SCtrlGroupBtn>  m_cGroups;    // +0xa0c
    int           m_iGroup;             // +0xa20 the one on show
    CVarArray<SCtrlRowBtn>    m_cRowBtns;   // +0xa24
    CDxFVFBlock   m_cBtnBlock;          // +0xa38
    CVarArray<SCtrlActionBtn> m_cActions;   // +0xae0
};

#endif
