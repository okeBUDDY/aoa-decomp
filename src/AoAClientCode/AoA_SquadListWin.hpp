// The in-game list of squads and the small window a double click on a squad
// opens (original: D:\dv\aoa\src\AoAClientCode\AoA_SquadListWin.cpp,
// 0x417110-0x41a2ef). m_pcImgFrame is the original's name, the others are
// placeholders.
#ifndef AOA_SQUADLISTWIN_HPP
#define AOA_SQUADLISTWIN_HPP

#include "VarArray.hpp"
#include "Point.hpp"
#include "GfxColor.hpp"
#include "WinMgr.hpp"
#include "GfxWinTable.hpp"
#include "AOAStationDlg.h"
#include "SquadMgr.hpp"

class CDxImageMgr;

// VTABLE: AOA_2_8_0 0x59407c CSquadDataView
// VTABLE: AOA_2_8_0 0x5940a4 ISquadListener
// VTABLE: AOA_2_8_0 0x594104 IGfxTableNotify
// VTABLE: AOA_2_8_0 0x594120 IGfxBtnDrawNotify
// VTABLE: AOA_2_8_0 0x594130 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x594140 CGfxWinBase
class CSquadListWin : public CGfxWinBase, public IGfxBtnListener, public IGfxBtnDrawNotify,
    public IGfxTableNotify, public ISquadListener, public CSquadDataView     // 0xe98 bytes
{
public:
    // the table's columns
    enum
    {
        ceIcon,
        ceSquad,
        ceDisposition,
        ceScore,
        ceOnline,
        ceNumColumns
    };
    // the buttons that show and hide columns
    enum
    {
        ceBtnIcon,
        ceBtnDisposition,
        ceBtnScore,
        ceBtnOnline,
        ceNumBtns
    };

    SGfxTableCol* AddCol(const CStr& rcName, int iChars)
    {
        int iWidth = GetFont()->m_iWidth;
        return m_cTable.AddColumn(rcName, iWidth * iChars);
    }
    CSquadListWin();                                            // 0x417110
    virtual ~CSquadListWin();                                 // 0x4177c0
    virtual bool DrawBackground();                              // slot 4 0x418280 draws the frame
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x4180c0
    virtual void ScrollUp();                                    // slot 28 0x40d480
    virtual void ScrollDown();                                  // slot 29 0x40d4b0
    virtual void ScrollToTop();                                 // slot 30 0x40d4e0
    virtual void ScrollToEnd();                                 // slot 31 0x418250
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x4179a0
    virtual void SetSurface(unsigned long dwArg);               // slot 33 0x4178d0

    // IGfxBtnListener
    virtual void OnPress(unsigned long dwTag);                  // 0x418620
    virtual void OnRelease(unsigned long dwTag);                // 0x4186c0
    // IGfxTableNotify
    virtual void OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse);     // 0x418760
    virtual void OnDrawCell(unsigned long dwTag, int iColumn, int iRow, SRect* prcCell, CGfxWinSurface* pcSurface);    // 0x418890
    // CSquadDataView, nothing to do (folded with other empty functions)
    virtual void OnData(SSquadData* pcSquad, int iArg);
    virtual void OnRemoved(SSquadData* pcSquad);
    virtual void OnChanged(SSquadData* pcSquad);
    virtual void Unknown9(SSquadData* pcSquad, int iArg);
    // ISquadListener: a squad to add to the list
    virtual void OnSquadAdded(struct SSquadData* psSquad);                       // 0x418600

    void UpdateMinSize();                                       // 0x417f70
    void AdjustWindowSize(bool bAutoVertical);                  // 0x418030
    void ShowColumn(int iColumn)
    {
        m_cTable.ShowColumn(iColumn);
        AdjustWindowSize(false);
    }
    void HideColumn(int iColumn)
    {
        m_cTable.HideColumn(iColumn);
        AdjustWindowSize(false);
    }
    void SetColumnVisible(int iColumn, bool bShow)
    {
        if (bShow)
            m_cTable.ShowColumn(iColumn);
        else
            m_cTable.HideColumn(iColumn);
        AdjustWindowSize(false);
    }
    // a part of the picture at a place on pcSurface
    void DrawPart(CDxSurface* pcSurface, int iX, int iY, SRect& rrcPart)
    {
        POINT pt;
        pt.x = iX;
        pt.y = iY;
        m_pcImgFrame->Blit(pcSurface, &pt, &rrcPart);
    }

    CGfxWinTable            m_cTable;           // +0x14c
    CVarArray<CGfxWinBtn>   m_cBtns;            // +0x964
    CVarArray<CGfxWinBtn>   m_cDetailBtns;      // +0x978 along the bottom
    int                     m_iColsWidth;       // +0x98c of all but the squad's name
    // parts of the picture
    SRect                   m_rcTopLeft;        // +0x990
    SRect                   m_rcTopRight;       // +0x9a0
    SRect                   m_rcBottomLeft;     // +0x9b0
    SRect                   m_rcBottomRight;    // +0x9c0
    SRect                   m_rcGround;         // +0x9d0 on the window: behind the table
    SRect                   m_rcTitle;          // +0x9e0
    SRect                   m_rcTable;          // +0x9f0 on the window
    SRect                   m_rcScroll;         // +0xa00 on the window
    SRect                   m_rcDetails;        // +0xa10
    SRect                   m_rcSide;           // +0xa20
    CGdiFont              m_cSmallFont;       // +0xa30
    CPoint                  m_ptDetails;        // +0xe6c on the window
    SIZE                    m_sBtnSize;         // +0xe74
    CPoint                  m_ptTitle;          // +0xe7c on the window
    SGfxPackedColor         m_sGroundColor;     // +0xe84
    bool                    m_bReady;           // +0xe8c
    bool                    m_bAdjust;          // +0xe8d fit the window before it is drawn
    CDxSurface*             m_pcImgFrame;       // +0xe90 the picture
    CDxImageMgr*            m_pcImageMgr;       // +0xe94
};

// A squad's own window.
// VTABLE: AOA_2_8_0 0x594208 CSquadDataView
// VTABLE: AOA_2_8_0 0x594230 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x594240 IGfxTableNotify
// VTABLE: AOA_2_8_0 0x59425c CGfxWinBase
class CSquadPopupWin : public CGfxWinBase, public IGfxTableNotify, public IGfxBtnListener,
    public CSquadDataView                                       // 0xfb0 bytes
{
public:
    CSquadPopupWin(CDxSurface* pcImageSurface);                 // 0x4188a0
    virtual ~CSquadPopupWin();                                // 0x418c10
    virtual void SetText(const char* pcText);                   // slot 2 0x418d40 the squad's name
    virtual bool DrawBackground();                              // slot 4 0x419720 draws the frame
    virtual CGfxWinBase* MouseHit(CGameWndMgr* pcMouse);        // slot 6 0x4194d0
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x4195f0
    virtual void ScrollUp();                                    // slot 28 0x419d20
    virtual void ScrollDown();                                  // slot 29 0x419d50
    virtual void ScrollToTop();                                 // slot 30 0x419d80
    virtual void ScrollToEnd();                                 // slot 31 0x419db0
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x419010
    virtual void SetSurface(unsigned long dwArg);               // slot 33 0x4193f0

    // IGfxTableNotify
    virtual void OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse);     // 0x402060 (folded)
    virtual void OnDrawCell(unsigned long dwTag, int iColumn, int iRow, SRect* prcCell, CGfxWinSurface* pcSurface);    // 0x418890 (folded)
    // CSquadDataView, nothing to do (folded with other empty functions)
    virtual void OnData(SSquadData* pcSquad, int iArg);
    virtual void OnRemoved(SSquadData* pcSquad);
    virtual void OnChanged(SSquadData* pcSquad);
    virtual void Unknown9(SSquadData* pcSquad, int iArg);
    // IGfxBtnListener
    virtual void OnRelease(unsigned long dwTag);                // 0x419de0

    // how much wider the name is than the picture has room for
    int GetExtraWidth() { return m_rcName.GetWidth() - m_iNameRoom; }
    void UpdateMinSize();                                       // 0x419e00
    void AdjustWindowSize()
    {
        if (!m_bReady)
            return;
        UpdateMinSize();
        m_cTable.GetColumn(0);
        int iRows = m_cTable.m_iRowsHeight;
        int iHeight = GetHeight() - m_rcTable.GetHeight() + iRows + 5;
        SetSize(m_sMinSize.cx, iHeight, true);
    }
    void DrawPart(CDxSurface* pcSurface, int iX, int iY, SRect& rrcPart)
    {
        POINT pt;
        pt.x = iX;
        pt.y = iY;
        m_pcImgFrame->Blit(pcSurface, &pt, &rrcPart);
    }

    CGfxWinTable            m_cTable;           // +0x144
    int                     m_iColsWidth;       // +0x95c 0
    // parts of the picture
    SRect                   m_rcTopLeft;        // +0x960
    SRect                   m_rcTopRight;       // +0x970
    SRect                   m_rcBottomLeft;     // +0x980
    SRect                   m_rcBottomRight;    // +0x990
    SRect                   m_rcGround;         // +0x9a0 on the window
    SRect                   m_rcName;           // +0x9b0 on the window
    SRect                   m_rcTable;          // +0x9c0 on the window
    SRect                   m_rcClose;          // +0x9d0
    int                     m_iNameRoom;        // +0x9e0 the width the picture has for the name
    CGdiFont              m_cNameFont;        // +0x9e4
    CGfxWinBtn              m_cCloseBtn;        // +0xe20
    SGfxPackedColor         m_sGroundColor;     // +0xfa0
    bool                    m_bReady;           // +0xfa8
    bool                    m_bAdjust;          // +0xfa9
    CDxSurface*             m_pcImgFrame;       // +0xfac the list window's picture
};

typedef char CSquadListWinSizeCheck[sizeof(CSquadListWin) == 0xe98 ? 1 : -1];
typedef char CSquadPopupWinSizeCheck[sizeof(CSquadPopupWin) == 0xfb0 ? 1 : -1];

#endif
