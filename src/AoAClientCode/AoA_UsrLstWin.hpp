// The in-game list of the players (original:
// D:\dv\aoa\src\AoAClientCode\AoA_UsrLstWin.cpp, 0x41eb10-0x42086f, vtable
// 0x5944c4). m_pcImgFrame and "UserListTable" are the original's names, the
// others are placeholders.
#ifndef AOA_USRLSTWIN_HPP
#define AOA_USRLSTWIN_HPP

#include "VarArray.hpp"
#include "PtrDList.hpp"
#include "GfxColor.hpp"
#include "WinMgr.hpp"
#include "GfxWinBtn.hpp"
#include "GfxWinTable.hpp"
#include "DxSurface.hpp"

class CGameSelf;

// The smallest size of the window.
struct SMinSize
{
    void Set(unsigned int uNewWidth, unsigned int uNewHeight) { uWidth = uNewWidth; uHeight = uNewHeight; }
    unsigned int uWidth;
    unsigned int uHeight;
};

// VTABLE: AOA_2_8_0 0x594498 IGfxTableNotify
// VTABLE: AOA_2_8_0 0x5944b4 IGfxBtnListener
// VTABLE: AOA_2_8_0 0x5944c4 CGfxWinBase
class CUserListWin : public CGfxWinBase, public IGfxBtnListener, public IGfxTableNotify     // 0xa1c bytes
{
public:
    // the table's columns
    enum
    {
        ceName,
        ceRating,
        ceWinLoss,
        ceDisposition,
        ceTeam,
        ceShield,
        cePing,
        ceFps,
        ceShip,
        ceNumColumns
    };
    // the buttons that show and hide columns
    enum
    {
        ceBtnShip,
        ceBtnPing,
        ceBtnScore,
        ceNumBtns
    };

    SGfxTableCol* AddCol(const CStr& rcName, int iChars)
    {
        int iWidth = GetFont()->m_iWidth;
        return m_cTable.AddColumn(rcName, iWidth * iChars);
    }
    CUserListWin();                                             // 0x41eb10
    virtual ~CUserListWin();                                  // 0x41f160
    virtual bool Unknown4();                                    // slot 4 0x41ff40 draws the frame
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x41f910
    virtual void Unknown28();                                   // slot 28 0x41fa60
    virtual void Unknown29();                                   // slot 29 0x41fa90
    virtual void Unknown30();                                   // slot 30 0x41fac0
    virtual void Unknown31();                                   // slot 31 0x41faf0
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x41fb20
    virtual void Unknown33(unsigned long dwArg);                // slot 33 0x41f2b0

    // IGfxBtnListener
    virtual void OnPress(unsigned long dwTag);                  // 0x420260
    virtual void OnRelease(unsigned long dwTag);                // 0x4202c0
    // IGfxTableNotify
    virtual void OnClick(unsigned long dwTag, int iColumn, int iRow, CGameWndMgr* pcMouse);     // 0x420320

    void AddPlayer(CGameSelf* pcPlayer);                        // 0x41f370
    void ShowDetails(CGameSelf* pcSelf);                        // 0x41f670 the columns only some players see
    void UpdateMinSize();                                       // 0x41f860
    void AdjustWindowSize()
    {
        if (m_bReady)
        {
            UpdateMinSize();
            SGfxTableCol* psColumn = m_cTable.GetColumn(ceName);
            int iHeight = m_rcWin.GetHeight();
            SetSize(m_sMinSize.uWidth + psColumn->m_iWidth - 65, iHeight, true);
        }
    }
    void ShowColumn(int iColumn)
    {
        m_cTable.ShowColumn(iColumn);
        AdjustWindowSize();
    }
    void HideColumn(int iColumn)
    {
        m_cTable.HideColumn(iColumn);
        AdjustWindowSize();
    }
    void SetColumnVisible(int iColumn, bool bShow)
    {
        if (bShow)
            m_cTable.ShowColumn(iColumn);
        else
            m_cTable.HideColumn(iColumn);
        AdjustWindowSize();
    }
    unsigned int GetRow() { return m_uRow; }
    // a part of the picture at a place on pcSurface
    void DrawPart(CDxSurface* pcSurface, int iX, int iY, SRect& rrcPart)
    {
        POINT pt;
        pt.x = iX;
        pt.y = iY;
        m_pcImgFrame->Blit(pcSurface, &pt, &rrcPart);
    }

    CGfxWinTable            m_cTable;           // +0x134 "UserListTable"
    CPtrDataList<CGameSelf> m_cPlayers;         // +0x94c by net ID
    CVarArray<CGfxWinBtn>   m_cBtns;            // +0x95c
    unsigned int            m_uRow;             // +0x970 the next row to fill
    DWORD                   m_dwUnk974;         // +0x974
    DWORD                   m_dwUnk978;         // +0x978
    BYTE                    m_abUnk97c[3];
    bool                    m_bDetails;         // +0x97f the shield and FPS columns show
    int                     m_iColsWidth;       // +0x980 of all but the name
    // parts of the picture
    SRect                   m_rcTopLeft;        // +0x984
    SRect                   m_rcTopRight;       // +0x994
    SRect                   m_rcBottomLeft;     // +0x9a4
    SRect                   m_rcBottomRight;    // +0x9b4
    SRect                   m_rcGround;         // +0x9c4 on the window: behind the table
    SRect                   m_rcTable;          // +0x9d4 on the window
    SRect                   m_rcScroll;         // +0x9e4 on the window
    SRect                   m_rcSide;           // +0x9f4
    SMinSize                m_sMinSize;         // +0xa04
    bool                    m_bReady;           // +0xa0c
    SGfxPackedColor         m_sGroundColor;     // +0xa0d
    CDxSurface*             m_pcImgFrame;       // +0xa18 the picture
};

typedef char CUserListWinSizeCheck[sizeof(CUserListWin) == 0xa1c ? 1 : -1];

#endif
