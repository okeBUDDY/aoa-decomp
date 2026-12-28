// The windows of the targets in the flight view: name, distance, speed and lock
// of a ship, a picture of it and a graph of its shields and damage (original:
// D:\dv\aoa\src\DirectXCode\DxTgtWin.cpp, 0x559240-0x55DE0E). The same window
// without Direct3D is CAoATgtWin (AoA_TgtWin.hpp). CDxTgtWin,
// ms_psSkinTextureBlock, m_pcGraphBlock and psTexBlock are the original's
// names.
#ifndef DXTGTWIN_HPP
#define DXTGTWIN_HPP

#include "Dx7Api.hpp"
#include "DxSurface.hpp"
#include "DxWin.hpp"
#include "GfxMatrix.hpp"
#include "GfxWin.hpp"
#include "WinMgr.hpp"

class CGameShip;
class CStrParser;

// One of the texts, with its own part of the texture.
struct STgtText  // 0x34 bytes
{
  STgtText()  // 0x55DDF0
  {
    m_iAlign = DXTEXT_LEFT;
    m_iFont = DXFONT_BANK_GOTHIC;
    m_iBlock = 0;
    psTexBlock = NULL;
    m_dwInset = 0u;
    m_bDirty = false;
  }
  void SetText(const CStr& rcText) {
    if (!(m_cText == rcText)) {
      m_cText = rcText;
      m_bDirty = true;
    }
  }
  void Empty() {
    m_cText.Empty();
    m_bDirty = true;
  }

  CStr m_cText;             // +0x00
  SRect m_sRect;            // +0x0C in the window
  unsigned long m_dwInset;  // +0x1C
  bool m_bDirty;            // +0x20
  SDxFrameUse* psTexBlock;  // +0x24 its part of the texture
  int m_iBlock;             // +0x28 in the window's FVF block
  int m_iFont;              // +0x2C
  int m_iAlign;             // +0x30 DXTEXT_..
};

// VTABLE: AOA_2_8_0 0x59F6D8 IWinDropNotify
// VTABLE: AOA_2_8_0 0x59F6DC IWinNotify
// VTABLE: AOA_2_8_0 0x59F720 CGfxWin
class CDxTgtWin : public CGfxWin,
                  public IWinNotify,
                  public IWinDropNotify  // 0xB98 bytes
{
 public:
  enum EText {
    ceTextName,
    ceTextSystem,
    ceTextTime,
    ceTextClosing,
    ceTextSpeed,
    ceTextDistance,
    ceTextLock,
    ceTextDamage,
    ceTextBounty,
    ceTextKey,
    ceTextCount
  };

  CDxTgtWin();                                           // 0x559570
  virtual ~CDxTgtWin();                                  // 0x559890
  virtual void Write(CDataStream* pcStream);             // slot 1 0x559B20
  virtual bool Read(CDataStream* pcStream, bool bSize);  // slot 2 0x559CA0
  virtual void Update();                                 // slot 4 0x559E30
  virtual void Draw();                                   // slot 5 0x559F10

  // IWinNotify
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x559F90
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x559F60
  virtual void OnWinActivate(SWinRef* pcRef, bool bOn);            // 0x559FC0
  // IWinDropNotify
  virtual void OnSelect(int iId, SWinDropItem* pcItem);  // 0x55A020

  void SetView(bool bView);  // 0x559B00 with or without the picture of the ship
  void Place(SRect* psScreen);  // 0x55A050 the parts, for a place of the window
  void Setup(CDx7Api* pcGfx);   // 0x55A1F0
  void LoadConfig(
      const char* pcFile);  // 0x55A800 where the parts are, and their colors
  void LoadSkin(const char* pcFile);                   // 0x55C380
  void UpdateView();                                   // 0x55C540
  void UpdateGraph();                                  // 0x55CA70
  void SetLockPercent(int iPercent);                   // 0x55CDA0
  void SetCurrent(bool bCurrent);                      // 0x55CE90
  void SetTarget(CGameShip* pcTarget, bool bCurrent);  // 0x55CFB0
  CModelFrame* GetView() { return &m_cView; }
  SRect* GetViewRect();  // 0x55D980

  CDxFVFBlock m_cBlock;             // +0x114
  CModelFrame m_cView;              // +0x1BC the picture is drawn from here
  CGameShip* m_pcTarget;            // +0x240
  int m_iWindow;                    // +0x244
  int m_iLockPercent;               // +0x248
  bool m_bCurrent;                  // +0x24C the target window that is in use
  int m_iDisposition;               // +0x250 the ship's m_iDisposition
  int m_iShape;                     // +0x254 the ship's m_iBlipType
  CDxDropList m_cShapeList;         // +0x258
  SRect m_rcIcon;                   // +0x944
  SRect m_rcGraph;                  // +0x954
  SRect m_rcView;                   // +0x964
  SRect m_rcTitle;                  // +0x974 behind the name
  SRect m_rcBlank;                  // +0x984 in the texture
  SRect m_rcSelected;               // +0x994 in the texture
  bool m_bDirty;                    // +0x9A4
  bool m_bShapeDirty;               // +0x9A5
  bool m_bView;                     // +0x9A6 with the picture of the ship
  bool m_bViewDirty;                // +0x9A7
  DWORD m_dwViewCount;              // +0x9A8
  CVarArray<STgtText> m_cTexts;     // +0x9AC
  SGfxPackedColor m_sTextColor;     // +0x9C0
  SGfxPackedColor m_sGridColor;     // +0x9C8
  SGfxPackedColor m_sLineColor;     // +0x9D0 of the graph
  SGfxPackedColor m_sDamageColor;   // +0x9D8
  SGfxPackedColor m_sSelBackColor;  // +0x9E0
  SGfxPackedColor m_sTitleColor;    // +0x9E8
  int m_iTitleBlock;                // +0x9F0 in m_cBlock
  CDxSurface m_cGraph;              // +0x9F4
  int m_iSkinBlock;                 // +0xB5C
  int m_iGraphBlock;                // +0xB60
  SDxFrameUse* m_pcGraphBlock;      // +0xB64 its part of the texture
  CVarArray<int> m_aiShields;       // +0xB68 two graph widths of heights
  CVarArray<int> m_aiDamage;        // +0xB7C
  int m_iGraphPos;                  // +0xB90
  DWORD m_dwGraphTime;              // +0xB94 of the next point

  static SDxFrameUse* ms_psSkinTextureBlock;  // 0x607C38
  static SDxFrameUse* ms_psIconBlock;         // 0x607C3C
  static SDxFrameUse* ms_psBlankBlock;        // 0x607C40
  static SDxFrameUse* ms_psSelectedBlock;     // 0x607C44
  // 0x607C48 for the texts and pictures of all windows
  static CDxTex* ms_pcTexture;
};

#if AOA_VERSION < AOA_2_9_2  // the sizes there are not all known yet
typedef char CDxTgtWinSizeCheck[sizeof(CDxTgtWin) == 0xB98u ? 1 : -1];
#endif

// The three of them.
// VTABLE: AOA_2_8_0 0x595428
class CDxTgtWinSet : public CWinMgr  // 0x22E8 bytes
{
 public:
  enum { WIN_COUNT = 3 };

  virtual ~CDxTgtWinSet();  // slot 17 0x559240
  virtual void Setup();     // slot 18 0x5592C0
  virtual void Update();    // slot 19 0x5593B0
  virtual void Draw();      // slot 20 0x559420

  void RemoveShip(CGameShip* pcShip);  // 0x559500
  void UpdateShip(CGameShip* pcShip);  // 0x559540

  CDxTgtWin* GetWin(int iIndex) { return &m_acWins[iIndex]; }
#if AOA_VERSION >= AOA_2_9_2
  CDxTgtWin* GetIndexedWin(unsigned int uIndex);  // NULL if there is none
#endif

  CDxTgtWin m_acWins[WIN_COUNT];  // +0x20
};

#endif
