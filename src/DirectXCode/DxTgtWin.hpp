// The windows of the targets in the flight view: name, distance, speed and lock of
// a ship, a picture of it and a graph of its shields and damage (original:
// D:\dv\aoa\src\DirectXCode\DxTgtWin.cpp, 0x559240-0x55de0e). The same window
// without Direct3D is CAoATgtWin (AoA_TgtWin.hpp). CDxTgtWin,
// ms_psSkinTextureBlock, m_pcGraphBlock and psTexBlock are the original's names,
// the others are placeholders.
#ifndef DXTGTWIN_HPP
#define DXTGTWIN_HPP

#include "Dx7Api.hpp"
#include "DxWin.hpp"
#include "DxSurface.hpp"
#include "GfxMatrix.hpp"
#include "GfxWin.hpp"
#include "WinMgr.hpp"

class CGameShip;
class CStrParser;

// One of the texts, with its own part of the texture.
struct STgtText                                     // 0x34 bytes
{
    STgtText()                                      // 0x55ddf0
    {
        m_iAlign = 0;
        m_iFont = 0;
        m_iBlock = 0;
        psTexBlock = NULL;
        m_dwUnk1c = 0;
        m_bDirty = false;
    }
    void SetText(const CStr& rcText)
    {
        if (!(m_cText == rcText))
        {
            m_cText = rcText;
            m_bDirty = true;
        }
    }
    void Empty()
    {
        m_cText.Empty();
        m_bDirty = true;
    }

    CStr          m_cText;              // +0x00
    SRect         m_sRect;              // +0x0c in the window
    unsigned long m_dwUnk1c;            // +0x1c
    bool          m_bDirty;             // +0x20
    SDxFrameUse*  psTexBlock;           // +0x24 its part of the texture
    int           m_iBlock;             // +0x28 in the window's FVF block
    int           m_iFont;              // +0x2c
    int           m_iAlign;             // +0x30 1 = right, 2 = centred
};

// VTABLE: AOA_2_8_0 0x59f6d8 IWinDropNotify
// VTABLE: AOA_2_8_0 0x59f6dc IWinNotify
// VTABLE: AOA_2_8_0 0x59f720 CGfxWin
class CDxTgtWin : public CGfxWin, public IWinNotify, public IWinDropNotify  // 0xb98 bytes
{
public:
    enum EText
    {
        ceTextName, ceTextSystem, ceTextTime, ceTextClosing, ceTextSpeed, ceTextDistance,
        ceTextLock, ceTextDamage, ceTextBounty, ceTextKey, ceTextCount
    };

    CDxTgtWin();                                    // 0x559570
    virtual ~CDxTgtWin();                           // 0x559890
    virtual void Write(CDataStream* pcStream);      // slot 1 0x559b20
    virtual bool Read(CDataStream* pcStream, bool bSize);   // slot 2 0x559ca0
    virtual void Update();                          // slot 4 0x559e30
    virtual void Draw();                            // slot 5 0x559f10

    // IWinNotify
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);   // 0x559f90
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x559f60
    virtual void OnWinActivate(SWinRef* pcRef, bool bOn);                        // 0x559fc0
    // IWinDropNotify
    virtual void OnSelect(int iId, SWinDropItem* pcItem);                        // 0x55a020

    void SetView(bool bView);                       // 0x559b00 with or without the picture of the ship
    void Place(SRect* psScreen);                    // 0x55a050 the parts, for a place of the window
    void Setup(CDx7Api* pcGfx);                     // 0x55a1f0
    void LoadConfig(const char* pcFile);            // 0x55a800 where the parts are, and their colours
    void LoadSkin(const char* pcFile);              // 0x55c380
    void UpdateView();                              // 0x55c540
    void UpdateGraph();                             // 0x55ca70
    void SetLockPercent(int iPercent);              // 0x55cda0
    void SetCurrent(bool bCurrent);                 // 0x55ce90
    void SetTarget(CGameShip* pcTarget, bool bCurrent);     // 0x55cfb0
    CModelFrame* GetView() { return &m_cView; }
    SRect* GetViewRect();                           // 0x55d980

    CDxFVFBlock      m_cBlock;                      // +0x114
    CModelFrame      m_cView;                       // +0x1bc the picture is drawn from here
    CGameShip*       m_pcTarget;                    // +0x240
    int              m_iWindow;                     // +0x244
    int              m_iLockPercent;                // +0x248
    bool             m_bCurrent;                    // +0x24c the target window that is in use
    int              m_iDisposition;                // +0x250 the ship's m_iWindowMode
    int              m_iShape;                      // +0x254 the ship's m_iUnk1b4
    CDxDropList      m_cShapeList;                  // +0x258
    SRect            m_rcIcon;                      // +0x944
    SRect            m_rcGraph;                     // +0x954
    SRect            m_rcView;                      // +0x964
    SRect            m_rcTitle;                     // +0x974 behind the name
    SRect            m_rcBlank;                     // +0x984 in the texture
    SRect            m_rcSelected;                  // +0x994 in the texture
    bool             m_bDirty;                      // +0x9a4
    bool             m_bShapeDirty;                 // +0x9a5
    bool             m_bView;                       // +0x9a6 with the picture of the ship
    bool             m_bViewDirty;                  // +0x9a7
    DWORD            m_dwViewCount;                 // +0x9a8
    CVarArray<STgtText> m_cTexts;                   // +0x9ac
    SGfxPackedColor  m_sTextColor;                  // +0x9c0
    SGfxPackedColor  m_sGridColor;                  // +0x9c8
    SGfxPackedColor  m_sLineColor;                  // +0x9d0 of the graph
    SGfxPackedColor  m_sDamageColor;                // +0x9d8
    SGfxPackedColor  m_sSelBackColor;               // +0x9e0
    SGfxPackedColor  m_sTitleColor;                 // +0x9e8
    int              m_iTitleBlock;                 // +0x9f0 in m_cBlock
    CDxSurface       m_cGraph;                      // +0x9f4
    int              m_iSkinBlock;                  // +0xb5c
    int              m_iGraphBlock;                 // +0xb60
    SDxFrameUse*     m_pcGraphBlock;                // +0xb64 its part of the texture
    CVarArray<int>   m_aiShields;                   // +0xb68 two graph widths of heights
    CVarArray<int>   m_aiDamage;                    // +0xb7c
    int              m_iGraphPos;                   // +0xb90
    DWORD            m_dwGraphTime;                 // +0xb94 of the next point

    static SDxFrameUse* ms_psSkinTextureBlock;      // 0x607c38
    static SDxFrameUse* ms_psIconBlock;             // 0x607c3c
    static SDxFrameUse* ms_psBlankBlock;            // 0x607c40
    static SDxFrameUse* ms_psSelectedBlock;         // 0x607c44
    static SDxTexFrame* ms_pcTexture;               // 0x607c48 for the texts and pictures of all windows
};

typedef char CDxTgtWinSizeCheck[sizeof(CDxTgtWin) == 0xb98 ? 1 : -1];

// The three of them.
// VTABLE: AOA_2_8_0 0x595428
class CDxTgtWinSet : public CWinMgr                 // 0x22e8 bytes
{
public:
    enum { WIN_COUNT = 3 };

    virtual ~CDxTgtWinSet();                        // slot 17 0x559240
    virtual void Setup();                           // slot 18 0x5592c0
    virtual void Update();                          // slot 19 0x5593b0
    virtual void Draw();                            // slot 20 0x559420

    void RemoveShip(CGameShip* pcShip);             // 0x559500
    void UpdateShip(CGameShip* pcShip);             // 0x559540

    CDxTgtWin* GetWin(int iIndex) { return &m_acWins[iIndex]; }

    CDxTgtWin m_acWins[WIN_COUNT];                  // +0x20
};

#endif
