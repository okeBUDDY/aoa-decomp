// The in-game chat windows with one player or a group (original:
// D:\dv\aoa\src\AoAClientCode\GroupCommWin.cpp, 0x426430-0x4284d0, vtable
// 0x594748). m_pcImgFrame, "Squad Table" and "GroupCommEditWin" are the
// original's names, the others are placeholders.
#ifndef GROUPCOMMWIN_HPP
#define GROUPCOMMWIN_HPP

#include "VarArray.hpp"
#include "GfxColor.hpp"
#include "GfxWinBtn.hpp"
#include "GfxWinTable.hpp"
#include "GfxTxtWin.hpp"
#include "GdiFont.hpp"
#include "DxSurface.hpp"
#include "TargetFilter.hpp"

class CPrivateChatWin;

// Told what a chat window's user does.
// VTABLE: AOA_2_8_0 0x59470c
class IGroupCommNotify
{
public:
    virtual void OnSend(CTargetFilter* pcTarget, CStr* pcText) {}
    virtual void OnFocus(CPrivateChatWin* pcWin, bool bFocused) {}
};

// One line of chat with its sender (0x24 bytes).
struct SChatLine
{
    SChatLine()
    {
        m_dwMode = 0;
        m_dwFrom = 0;
    }

    CStr      m_cName;                  // +0x00
    CStr      m_cMode;                  // +0x0c the letter of a disposition, or a team
    SGfxColor m_sColor;                 // +0x18
    DWORD     m_dwMode;                 // +0x1c its disposition, 0 without one
    DWORD     m_dwFrom;                 // +0x20 the sender's net ID, 0 for the game's own lines
};

// VTABLE: AOA_2_8_0 0x594718 IGfxTxtNotify
// VTABLE: AOA_2_8_0 0x59471c IGfxTableNotify
// VTABLE: AOA_2_8_0 0x594738 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x594748 CGfxWinBase
class CPrivateChatWin : public CGfxWinBase, public IGfxBtnListener, public IGfxTableNotify,
                        public IGfxTxtNotify    // 0x1034 bytes
{
public:
    // the table's columns
    enum
    {
        ceName,
        ceDisposition,
        ceType,
        ceMessage
    };
    enum
    {
        ceBtnSend,
        ceBtnList,
        ceBtnClose,
        ceNumBtns
    };
    // which cells of a row open a window of their own when double-clicked
    enum
    {
        ceRowType = 4,
        ceRowName = 8
    };

    SGfxTableCol* AddCol(const CStr& rcName, int iChars)
    {
        int iWidth = GetFont()->m_iWidth;
        return m_cTable.AddColumn(rcName, iWidth * iChars);
    }
    CPrivateChatWin();                                          // 0x426430
    virtual ~CPrivateChatWin();                               // 0x426a10
    virtual void SetText(const char* pcText);                   // slot 2 0x426b40
    virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);                  // slot 3 0x426eb0
    virtual bool DrawBackground();                              // slot 4 0x427a60 draws the frame
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x427780
    virtual void Focus();                                       // slot 24 0x427a30
    virtual void Unfocus(bool bChildOnly);                      // slot 25 0x427090
    virtual void ScrollUp();                                    // slot 28 0x427970
    virtual void ScrollDown();                                  // slot 29 0x4279a0
    virtual void ScrollToTop();                                 // slot 30 0x4279d0
    virtual void ScrollToEnd();                                 // slot 31 0x427a00
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x4271b0
    virtual void SetSurface(unsigned long dwArg);               // slot 33 0x4270d0

    // IGfxBtnListener
    virtual void OnPress(unsigned long dwTag);                  // 0x428120
    virtual void OnRelease(unsigned long dwTag);                // 0x428190
    // IGfxTableNotify
    virtual void OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse);     // 0x4281f0
    // IGfxTxtNotify
    virtual void OnLine(unsigned long dwTag, CStr* pcText);     // 0x426fe0

    bool IsListShown();                                         // 0x426dd0
    void ShowList(bool bShow);                                  // 0x426de0
    void SetSending(bool bSend);                                 // 0x426e20
    void SetNotify(IGroupCommNotify* pcNotify);                 // 0x426e50
    void Clear();                                               // 0x426e60
    void AddLine(SChatLine* psLine, const char* pcText);        // 0x426f10
    void SetKeepFocus(bool bKeep);                              // 0x427070
    void UpdateMinSize();                                       // 0x4276a0

    // how much longer the title is than the room the picture has for it
    int GetTitleExtra()
    {
        int iExtra = m_rcTitle.right - m_iTitleWidth - m_rcTitle.left + 1;
        return iExtra;
    }
    void DrawPart(CDxSurface* pcSurface, int iX, int iY, SRect& rrcPart)
    {
        POINT pt;
        pt.x = iX;
        pt.y = iY;
        m_pcImgFrame->Blit(pcSurface, &pt, &rrcPart);
    }

    CGfxWinTable        m_cTable;       // +0x138 "Squad Table"
    CGfxTxtWin          m_cEdit;        // +0x950 "GroupCommEditWin"
    void Place(class CGameWndMgr* pcMouse);
    int                 m_iOpenedBy;    // +0xac4 1: the menu, 2: ReplyToLast, else 0
    CVarArray<CGfxWinBtn> m_cBtns;      // +0xac8
    CTargetFilter       m_cTarget;      // +0xadc whom the lines go to
    IGroupCommNotify*   m_pcNotify;     // +0xb3c
    int                 m_iColsWidth;   // +0xb40 width of the columns before the message
    // parts of the picture
    SRect               m_rcTopLeft;    // +0xb44
    SRect               m_rcTopRight;   // +0xb54
    SRect               m_rcBottomLeft; // +0xb64
    SRect               m_rcBottomRight;    // +0xb74
    SRect               m_rcGround;     // +0xb84
    SRect               m_rcTable;      // +0xb94
    SRect               m_rcTitle;      // +0xba4
    SRect               m_rcBar;        // +0xbb4 the scroll bar's frame in the picture
    SRect               m_rcBarPlace;   // +0xbc4 and in the window
    SRect               m_rcSlider;     // +0xbd4
    int                 m_iTitleWidth;  // +0xbe4 width of the title in the picture
    CGdiFont          m_cTitleFont;   // +0xbe8
    SGfxPackedColor     m_sGroundColor; // +0x1024
    bool                m_bReady;       // +0x102c SetGfxEngine is done
    bool                m_bKeepFocus;   // +0x102d a typed line leaves the focus where it is
    CDxSurface*         m_pcImgFrame;   // +0x1030
};

#endif
