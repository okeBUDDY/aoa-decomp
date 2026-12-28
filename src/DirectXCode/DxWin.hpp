// The Direct3D versions of the 2D windows in GfxCode/GfxWin.hpp: the window
// code keeps the state, and each class here draws it with a CDxFVFBlock and a
// text block. The code is in the DirectXCode files. The original's names here:
// CDxFVFBlock (DxFVFBlock.cpp in its asserts), and the edit box, button and
// drop list, which set them as window names.
#ifndef DXWIN_HPP
#define DXWIN_HPP

#include "DxFVF.hpp"
#include "DxTextInfo.hpp"
#include "IndexList.hpp"
#include "LinkList.hpp"
#include "WinDropList.hpp"

class CDx7Api;
class CDx3DSurface;
struct CDxTex;
class CDxTextMgr;
struct SDxFrameUse;
class CDxImageMgr;

// How many rectangles a frame has, for CDxFVFBlock::AddFrame
#define FRAME_PARTS_ALL 8u    // the corners and the sides
#define FRAME_PARTS_SIDES 4u  // top, bottom, left and right
#define FRAME_PARTS_BAR 3u    // the middle and both ends

// Rectangles drawn from one vertex list (DxFVFBlock.cpp).
class CDxFVFBlock  // 0xA8 bytes
{
 public:
  enum EType { ceRHWRectangle, ceRHWFrame, ce3DRectangle };

  // some rectangles with a place, texture part and color of their own
  struct SBlock  // 0x2C bytes
  {
    EType eType;                     // +0x00
    unsigned int uRectCount;         // +0x04 of a frame
    unsigned short m_usFirstVertex;  // +0x08
    unsigned short m_usFirstIndex;   // +0x0A
    unsigned int m_uNumber;          // +0x0C its place in m_cBlocks
    unsigned short m_usVertices;     // +0x10
    unsigned short m_usIndices;      // +0x12
    bool m_bShown;                   // +0x14
    int m_iId;                       // +0x18 the owner's
    SRect m_sRect;                   // +0x1C
  };

  CDxFVFBlock(int iUnused = 0);  // 0x52C7C0
#if AOA_VERSION >= AOA_2_9_2
  void Clear();  // 0x55F280 no blocks any more
  // makes new blocks and returns the first of them
  SBlock* AddBlocks(int iCount);  // 0x55ECD0
#endif
  // implicit dtor (0x43A120)
  void Setup(bool bRHW, bool bDiffuse, bool bNormal,
             unsigned int uTexCount);  // 0x52C8B0
  int AddRects(int iRects, int iId);   // 0x52C980 returns the block
  int AddFrame(int iRects, int iId);   // 0x52CB20 iRects: FRAME_PARTS_..
  int Add3DRects(int iRects);          // 0x52CC70
  void Remove(int iBlock);             // 0x52CE10
  float* GetVertices(int iBlock,
                     int* piStride);  // 0x52D010 piStride: in floats
  int FindId(int iId);                // 0x52D060 0 if there is none
  void Set3DRect(int iBlock, const CVector* pvCenter, const CVector* pvRight,
                 const CVector* pvUp);            // 0x52D0E0
  void SetRect(int iBlock, const SRect* psRect);  // 0x52D200
  void SetFrame(int iBlock, const SRect* psRect,
                const SWinPoint* psWidth);  // 0x52D280
  // the corners and sides of a frame of eight
  void SetFrameTex(int iBlock, const SRect* psTopLeft,
                   const SRect* psBottomLeft, const SRect* psTopRight,
                   const SRect* psBottomRight, const SRect* psTop,
                   const SRect* psBottom, const SRect* psLeft,
                   const SRect* psRight, int iTexWidth,
                   int iTexHeight);  // 0x52D7C0
  void SetFrameTex(int iBlock, const SRect* psMiddle, const SRect* psLeft,
                   const SRect* psRight, int iTexWidth,
                   int iTexHeight);  // 0x52DA50 a frame of three
  unsigned long GetImage() const { return m_dwImage; }
  // all the blocks, also the hidden ones
  void DrawAll(IDirect3DDevice7* piDevice) { m_cVertices.Draw(piDevice, 0u); }
  void SetImage(unsigned long dwImage) { m_dwImage = dwImage; }
  void ResetCounts() {
    m_usIndices = 0u;
    m_usVertices = 0u;
  }
  void HideAll();                 // 0x52DEF0
  void BringToFront(int iBlock);  // 0x52DF60
  // the sides of a frame of four
  void SetFrameTex(int iBlock, const SRect* psTop, const SRect* psBottom,
                   const SRect* psLeft, const SRect* psRight, int iTexWidth,
                   int iTexHeight);                     // 0x52D940
  void SetColor(int iBlock, const SWinColor* psColor);  // 0x52DB50
  void SetColor(int iBlock, unsigned long dwColor);     // 0x52DBB0
  void SetTex(int iBlock, const SRect* psPart, int iTexWidth,
              int iTexHeight);                                      // 0x52DBF0
  void SetTex(int iBlock, const float* pfMin, const float* pfMax);  // 0x52DC40
  bool Hide(int iBlock);                                            // 0x52DC80
  bool Show(int iBlock);                                            // 0x52DDB0
  void Draw(IDirect3DDevice7* piDevice);                            // 0x52E0F0

  void SetBlocks(const CIndexList<SBlock>& rcBlocks) { m_cBlocks = rcBlocks; }
  void SetVertices(const CGfxList& rcVertices) { m_cVertices = rcVertices; }
  void operator=(const CDxFVFBlock& rcOther) {
    m_bPacked = rcOther.m_bPacked;
    m_usIndices = rcOther.m_usIndices;
    m_usVertices = rcOther.m_usVertices;
    m_dwImage = rcOther.m_dwImage;
    m_iUnused = rcOther.m_iUnused;
    SetBlocks(rcOther.m_cBlocks);
    SetVertices(rcOther.m_cVertices);
  }

  bool m_bPacked;                // +0x00 hiding moves the vertices too
  unsigned short m_usIndices;    // +0x02 of the blocks that are shown
  unsigned short m_usVertices;   // +0x04
  unsigned long m_dwImage;       // +0x08
  int m_iUnused;                 // +0x0C
  CIndexList<SBlock> m_cBlocks;  // +0x10
  CGfxList m_cVertices;          // +0x40
};

// The text of a window, one FVF block for each font image.
class CDxTextBlock  // 0x38 bytes
{
 public:
  // each word is a picture of its own
  struct SWord  // 0x34 bytes
  {
    CStr m_cText;              // +0x00
    unsigned long m_dwTextId;  // +0x0C in the text manager
    int m_iRect;               // +0x10 in its FVF block
    unsigned int m_uBlock;     // +0x14 in m_cBlocks
    SDxTextInfo m_sInfo;       // +0x18
  };
  struct SLine  // 0x40 bytes
  {
    int m_iLine;                // +0x00
    SRect m_sRect;              // +0x04
    SWinColor m_sColor;         // +0x14
    SWinPoint m_sSize;          // +0x18
    unsigned long m_dwId;       // +0x20 the owner's, 0 for none
    unsigned long m_dwUnused;   // +0x24
    int m_iFont;                // +0x28
    CVarArray<SWord> m_cWords;  // +0x2C
  };

  CDxTextBlock();  // 0x551A20
  // implicit dtor (0x44A5D0)
  void Setup(CDx7Api* pcApi);  // 0x551A70
  // a new text; returns its line
  int Add(const char* pcText, unsigned long dwId, int iFont,
          const SRect* psRect,
          const SWinColor* psColor);                   // 0x551A90
  void RemoveId(unsigned long dwId);                   // 0x551DC0
  void Remove(int iLine);                              // 0x551E00
  void SetRect(int iLine, const SRect* psRect);        // 0x551F50
  void SetColor(int iLine, const SWinColor* psColor);  // 0x551FA0
  void SetColor(const SWinColor* psColor) { m_sColor = *psColor; }
  bool IsInit() const { return m_pcTextMgr != NULL; }
  void PlaceWords(SLine* psLine);         // 0x551EA0 side by side
  void Draw(IDirect3DDevice7* piDevice);  // 0x552020
  SWinPoint* GetSize(int iLine);  // 0x552070 NULL if there is no such line
  // the line with an ID, or 0
  int FindId(unsigned long dwId) {
    for (CLinkIDNode<SLine, unsigned int>* pcNode = m_cLines.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext)
      if (pcNode->m_pcItem->m_dwId == dwId) return pcNode->m_pcItem->m_iLine;
    return 0;
  }
  // the line with a number, or NULL
  SLine* FindLine(int iLine) {
    for (CLinkIDNode<SLine, unsigned int>* pcNode = m_cLines.m_pcFirstNode;
         pcNode; pcNode = pcNode->m_pcNext)
      if (pcNode->m_pcItem->m_iLine == iLine) return pcNode->m_pcItem;
    return NULL;
  }
#if AOA_VERSION >= AOA_2_9_2
  SLine* AddLine() { return m_cLines.AddItem(); }
#else
  SLine* AddLine() { return m_cLines.AddNode()->m_pcItem; }
#endif
  unsigned int GetBlock(unsigned long dwFrame);  // the block for a font image,
                                                 // made if there is none

  CDxTextMgr* m_pcTextMgr;           // +0x00
  CDxImageMgr* m_pcImageMgr;         // +0x04
  CDx7Api* m_pcApi;                  // +0x08
  CLinkIDList<SLine> m_cLines;       // +0x0C
  CVarArray<CDxFVFBlock> m_cBlocks;  // +0x1C
  SWinColor m_sColor;                // +0x30
  int m_iGap;                        // +0x34 between two words

  static int s_iNextLine;  // 0x5DF124
};

// A window that shows one text.
// VTABLE: AOA_2_8_0 0x59F5A8 IWinNotify
// VTABLE: AOA_2_8_0 0x59F5EC CGfxWin
class CDxWinText : public CGfxWin,
                   public IWinNotify  // 0x144 bytes
{
 public:
  CDxWinText();           // 0x5529E0
  virtual ~CDxWinText();  // 0x552B00
  virtual void Update();  // slot 4 0x552D50 draws the text into the frame

  // IWinNotify, for the window itself
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x552FF0
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x552FE0
  virtual void WinChangedVisibile(SWinRef* pcRef, bool bOn);       // 0x553000

  // the block that draws it and the frame that holds its picture
  void SetBlock(CDxFVFBlock* pcBlock, CDxTex* pcFrame);  // 0x552BA0
  void SetText(const char* pcText);                      // 0x552C30
  void SetColor(const SWinColor* psColor);               // 0x552CE0
  void SetFont(int iFont);                               // 0x552D10
  void SetAlign(int iAlign);                             // 0x552D30
  void PlaceBlock();                                     // 0x552F00
  // whether the text still fits in its place in the frame, which is freed if
  // not
  bool CheckTexBlock();
  void AddBlock() {
    m_iBlock = m_pcBlock->AddRects(1, 0);
    m_pcBlock->SetColor(m_iBlock, &m_sTextColor);
  }

  CStr m_cText;               // +0x110
  SWinPoint m_sTextSize;      // +0x11C
  SWinColor m_sTextColor;     // +0x124
  int m_iFont;                // +0x128 DXFONT_*
  int m_iAlign;               // +0x12C DXTEXT_..
  bool m_bRedraw;             // +0x130
  CDxFVFBlock* m_pcBlock;     // +0x134
  CDxTex* m_pcFrame;          // +0x138
  SDxFrameUse* m_psTexBlock;  // +0x13C its place in the frame
  int m_iBlock;               // +0x140
};

// A color that is copied as one number.
struct SDxBtnColor : public SWinColor {
  unsigned long GetValue() const { return *(const unsigned long*)this; }
  SDxBtnColor& operator=(const SDxBtnColor& rs) {
    *(unsigned long*)this = rs.GetValue();
    return *this;
  }
};

// How a button looks in one of its states (DXBTN_*).
struct SDxBtnState  // 0x1C bytes
{
  SDxBtnColor m_sColor;      // +0x00
  SDxBtnColor m_sTextColor;  // +0x04
  SRect m_sTex;              // +0x08
  bool m_bTex;               // +0x18 m_sTex is set
  bool m_bColor;             // +0x19 m_sColor is set
};

enum { DXBTN_HOVER, DXBTN_DOWN, DXBTN_UP, DXBTN_STATES };

// VTABLE: AOA_2_8_0 0x59F768 IWinNotify
// VTABLE: AOA_2_8_0 0x59F7AC CWinBtn
class CDxWinBtn : public CWinBtn,
                  public IWinNotify  // 0x2EC bytes
{
 public:
  CDxWinBtn();                                     // 0x561BC0
  virtual ~CDxWinBtn();                            // 0x561D00
  virtual void OnPress(bool bDown, bool bInside);  // slot 10 0x562090

  // IWinNotify, for the button itself
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x562160
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x5621E0
  virtual void WinChangedVisibile(SWinRef* pcRef, bool bOn);       // 0x562230
  virtual void OnWinHover(SWinRef* pcRef, bool bOn);               // 0x562270

  // pcFrame, for a button with a text, or else psTexSize gives the texture's
  // size
  void SetBlock(CDxFVFBlock* pcBlock, CDxTex* pcFrame,
                const SWinPoint* psTexSize);  // 0x561DB0
  // any of the three can be NULL
  void SetState(int iState, const SWinColor* psColor, const SRect* psTex,
                const SWinColor* psTextColor);  // 0x561F40
  int GetState() const { return m_bPressed ? DXBTN_DOWN : DXBTN_UP; }

  bool m_bFrame;                         // +0x138 drawn as a frame
  SWinPoint m_sFrameWidth;               // +0x13C
  int m_iTexWidth;                       // +0x144
  int m_iTexHeight;                      // +0x148
  SDxBtnState m_asStates[DXBTN_STATES];  // +0x14C
  CDxFVFBlock* m_pcBlock;                // +0x1A0
  int m_iBlock;                          // +0x1A4
  CDxWinText m_cText;                    // +0x1A8
};

// VTABLE: AOA_2_8_0 0x59F7D8
// VTABLE: AOA_2_8_0 0x59F7E0 IWinNotify
// VTABLE: AOA_2_8_0 0x59F824 ISliderNotify
// VTABLE: AOA_2_8_0 0x59F828 CGfxWin
class CDxWinTable : public CWinTable,
                    public ITableDrawNotify  // 0x290 bytes
{
 public:
  enum { BACK_NONE, BACK_RECT };  // how m_iBack is drawn

  CDxWinTable();                                            // 0x562320
  virtual void OnDrawCell(int iId, SWinTableDraw* psDraw);  // 0x562570
  virtual void OnDrawn(int iId, int iLines);                // 0x565840

  // IWinNotify, for the table itself
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x562500
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x562530

  void Setup(CDx3DSurface* pc3D);  // 0x562430 (the argument isn't used)
  // the picture behind the cells, and their color
  void SetBack(unsigned long dwTexture, const SRect* psTex,
               const SWinPoint* psTexSize,
               const SWinColor* psColor);  // 0x562450
  void Draw(IDirect3DDevice7* piDevice);   // 0x5627C0
  // the block for the pictures of one texture, made if there is none
  CDxFVFBlock* GetImageBlock(const unsigned int& ruImage) {
    CDxFVFBlock* pcBlock = m_cImages.GetItem(ruImage);
    if (!pcBlock) {
      pcBlock = m_cImages.AddNode(ruImage)->m_pcItem;
      pcBlock->Setup(VERTEX_SCREEN_COLOR_PICTURE);
    }
    return pcBlock;
  }

  CDxTextBlock m_cText;  // +0x184
  CDxFVFBlock m_cBlock;  // +0x1BC
  BYTE m_abPadding[0x10];
  CLinkIDList<CDxFVFBlock>
      m_cImages;              // +0x274 the pictures in the cells, by texture
  int m_iBack;                // +0x284 the block behind the cells
  int m_iBackKind;            // +0x288 BACK_*
  unsigned long m_dwTexture;  // +0x28C
};

// VTABLE: AOA_2_8_0 0x59F210 IWinNotify
// VTABLE: AOA_2_8_0 0x59F254 CWinTextBox
class CDxEditBox : public CWinTextBox,
                   public IWinNotify  // 0x22C bytes
{
 public:
  CDxEditBox();  // 0x526F80
  // implicit dtor (0x4622C0)
  virtual void OnCursor(int iPos);    // slot 10 0x4010F0 (folded)
  virtual void OnText(CStr* pcText);  // slot 11 0x527280
  virtual void OnEnter();             // slot 12 0x448020 (folded)

  // IWinNotify, for the box itself
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x527180
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x5271E0
  virtual void OnWinActivate(SWinRef* pcRef, bool bOn);            // 0x527240

  void Setup(CDx7Api* pcApi, unsigned long dwTexture, const SRect* psTex,
             const SWinPoint* psTexSize);  // 0x527090
  void SetColors(const SWinColor* psTextColor,
                 const SWinColor* psColor);  // 0x527100
  void SetFont(int iFont);                   // 0x527130
  void ShowBack(bool bShow);                 // 0x527140
  void Draw(IDirect3DDevice7* piDevice);     // 0x5272F0

  CDxTextBlock m_cTextBlock;  // +0x138
  CDxFVFBlock m_cBlock;       // +0x170
  bool m_bHidesUnfocused;     // +0x218 it hides when it loses the keys
  bool m_bBack;               // +0x219
  int m_iFont;                // +0x21C DXFONT_*
  int m_iBlock;               // +0x220
  int m_iLine;                // +0x224 the text's line in the text block
  unsigned long m_dwTexture;  // +0x228
};

// VTABLE: AOA_2_8_0 0x59F170
// VTABLE: AOA_2_8_0 0x59F174 IWinTextNotify
// VTABLE: AOA_2_8_0 0x59F17C IWinNotify
// VTABLE: AOA_2_8_0 0x59F1C0 ITableNotify
// VTABLE: AOA_2_8_0 0x59F1D4 CGfxWin
class CDxDropList : public CWinDropList,
                    public IWinDropNotify  // 0x6EC bytes
{
 public:
  CDxDropList();  // 0x523ED0
  // implicit dtor (0x449D80)
  virtual void SetColor(SWinColor* psColor);  // slot 10 0x524260

  // ITableNotify
  virtual void OnHover(int iId, int iRow, SWinTableCell* pcCell,
                       bool bOn);  // 0x5242B0
  // IWinNotify
  virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow,
                          SRect* psScreen);                        // 0x5243C0
  virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);  // 0x524400
  virtual void OnWinMargins(SWinRef* pcRef, SRect* psMargins);     // 0x524380
  // IWinDropNotify
  virtual void OnSelect(int iId, SWinDropItem* pcItem);  // 0x524340

#if AOA_VERSION >= AOA_2_9_2
  void Setup(unsigned long dwTexture, const SRect* psTex,
             const SWinPoint* psTexSize);
#else
  void Setup(CDx7Api* pcApi, unsigned long dwTexture, const SRect* psTex,
             const SWinPoint* psTexSize);  // 0x524100
#endif
  void SetFont(int iFont);                // 0x524290
  void Draw(IDirect3DDevice7* piDevice);  // 0x524440

  bool m_bHover;              // +0x170 a row is under the cursor
  CDxFVFBlock m_cBlock;       // +0x174
  CDxWinTable m_cTable;       // +0x21C "DropTable"
  CDxEditBox m_cEdit;         // +0x4AC "DropEdit"
  int m_iFont;                // +0x6D8
  unsigned long m_dwTexture;  // +0x6DC
  int m_iHoverBlock;          // +0x6E0 the frame around that row
  int m_iPictureBlock;        // +0x6E4 the chosen row's picture
  int m_iBlock;               // +0x6E8 what is behind the open list
};

#endif
