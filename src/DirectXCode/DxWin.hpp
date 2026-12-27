// The Direct3D versions of the 2D windows in GfxCode/GfxWin.hpp: the window code
// keeps the state, and each class here draws it with a CDxFVFBlock and a text
// block. Only the layouts and declarations their owners need; the code is in the
// DirectXCode files. Names are placeholders except CDxFVFBlock (DxFVFBlock.cpp in
// its asserts), and the edit box, button and drop list, which set them as window
// names.
#ifndef DXWIN_HPP
#define DXWIN_HPP

#include "WinDropList.hpp"
#include "LinkList.hpp"
#include "IndexList.hpp"
#include "DxFVF.hpp"
#include "DxTextInfo.hpp"

class CDx7Api;
class CDx3DSurface;
struct SDxTexFrame;
class CDxTextMgr;
struct SDxFrameUse;
class CDxImageMgr;

// Rectangles drawn from one vertex list (DxFVFBlock.cpp).
class CDxFVFBlock                                   // 0xa8 bytes
{
public:
    enum EType { ceRHWRectangle, ceRHWFrame, ce3DRectangle };

    // some rectangles with a place, texture part and colour of their own
    struct SBlock                                   // 0x2c bytes
    {
        EType          eType;           // +0x00
        unsigned int   uRectCount;      // +0x04 of a frame
        unsigned short m_uFirstVertex;  // +0x08
        unsigned short m_uFirstIndex;   // +0x0a
        unsigned int   m_uNumber;       // +0x0c its place in m_cBlocks
        unsigned short m_uVertices;     // +0x10
        unsigned short m_uIndices;      // +0x12
        bool           m_bShown;        // +0x14
        int            m_iId;           // +0x18 the owner's
        SRect          m_sRect;         // +0x1c
    };

    CDxFVFBlock(int iArg = 0);                      // 0x52c7c0
    // implicit dtor (0x43a120)
    void Setup(bool bRHW, bool bDiffuse, bool bNormal, unsigned int uTexCount);  // 0x52c8b0
    int  AddRects(int iRects, int iId);             // 0x52c980 returns the block
    int  AddFrame(int iRects, int iId);             // 0x52cb20 the four sides of a frame
    int  Add3DRects(int iRects);                    // 0x52cc70
    void Remove(int iBlock);                        // 0x52ce10
    float* GetVertices(int iBlock, int* piStride);  // 0x52d010 piStride: in floats
    int  FindId(int iId);                           // 0x52d060 0 if there is none
    void Set3DRect(int iBlock, const CVector* pvCenter, const CVector* pvRight, const CVector* pvUp);  // 0x52d0e0
    void SetRect(int iBlock, const SRect* psRect);  // 0x52d200
    void SetFrame(int iBlock, const SRect* psRect, const SWinPoint* psWidth);   // 0x52d280
    // the corners and sides of a frame of eight
    void SetFrameTex(int iBlock, const SRect* psTopLeft, const SRect* psBottomLeft,
        const SRect* psTopRight, const SRect* psBottomRight, const SRect* psTop,
        const SRect* psBottom, const SRect* psLeft, const SRect* psRight,
        int iTexWidth, int iTexHeight);             // 0x52d7c0
    void SetFrameTex(int iBlock, const SRect* psMiddle, const SRect* psLeft, const SRect* psRight,
        int iTexWidth, int iTexHeight);             // 0x52da50 a frame of three
    unsigned long GetImage() const { return m_dwUnk08; }
    // all the blocks, also the hidden ones
    void DrawAll(IDirect3DDevice7* piDevice) { m_cVertices.Draw(piDevice, 0); }
    void SetImage(unsigned long dwImage) { m_dwUnk08 = dwImage; }
    void ResetCounts() { m_uIndices = 0; m_uVertices = 0; }
    void HideAll();                                 // 0x52def0
    void BringToFront(int iBlock);                  // 0x52df60
    void SetFrameTex(int iBlock, const SRect* psLeft, const SRect* psTop, const SRect* psRight,
        const SRect* psBottom, int iTexWidth, int iTexHeight);  // 0x52d940
    void SetColor(int iBlock, const SWinColor* psColor);        // 0x52db50
    void SetColor(int iBlock, unsigned long dwColor);           // 0x52dbb0
    void SetTex(int iBlock, const SRect* psPart, int iTexWidth, int iTexHeight);    // 0x52dbf0
    void SetTex(int iBlock, const float* pfMin, const float* pfMax);    // 0x52dc40
    bool Hide(int iBlock);                          // 0x52dc80
    bool Show(int iBlock);                          // 0x52ddb0
    void Draw(IDirect3DDevice7* piDevice);          // 0x52e0f0

    void SetBlocks(const CIndexList<SBlock>& rcBlocks) { m_cBlocks = rcBlocks; }
    void SetVertices(const CGfxList& rcVertices) { m_cVertices = rcVertices; }
    void operator=(const CDxFVFBlock& rcOther)
    {
        m_bUnk00 = rcOther.m_bUnk00;
        m_uIndices = rcOther.m_uIndices;
        m_uVertices = rcOther.m_uVertices;
        m_dwUnk08 = rcOther.m_dwUnk08;
        m_iUnk0c = rcOther.m_iUnk0c;
        SetBlocks(rcOther.m_cBlocks);
        SetVertices(rcOther.m_cVertices);
    }

    bool               m_bUnk00;        // +0x00 hiding moves the vertices too
    unsigned short     m_uIndices;      // +0x02 of the blocks that are shown
    unsigned short     m_uVertices;     // +0x04
    unsigned long      m_dwUnk08;       // +0x08
    int                m_iUnk0c;        // +0x0c
    CIndexList<SBlock> m_cBlocks;       // +0x10
    CGfxList           m_cVertices;     // +0x40
};

// The text of a window, one FVF block for each font image.
class CDxTextBlock                                  // 0x38 bytes
{
public:
    // each word is a picture of its own
    struct SWord                                    // 0x34 bytes
    {
        CStr          m_cText;          // +0x00
        unsigned long m_dwTextId;       // +0x0c in the text manager
        int           m_iRect;          // +0x10 in its FVF block
        unsigned int  m_uBlock;         // +0x14 in m_cBlocks
        SDxTextInfo   m_sInfo;          // +0x18
    };
    struct SLine                                    // 0x40 bytes
    {
        int           m_iLine;          // +0x00
        SRect         m_sRect;          // +0x04
        SWinColor     m_sColor;         // +0x14
        SWinPoint     m_sSize;          // +0x18
        unsigned long m_dwId;           // +0x20 the owner's, 0 for none
        unsigned long m_dwUnk24;        // +0x24
        int           m_iFont;          // +0x28
        CVarArray<SWord> m_cWords;      // +0x2c
    };

    CDxTextBlock();                                 // 0x551a20
    // implicit dtor (0x44a5d0)
    void Setup(CDx7Api* pcApi);                     // 0x551a70
    // a new text; returns its line
    int  Add(const char* pcText, unsigned long dwId, int iFont, const SRect* psRect,
        const SWinColor* psColor);                  // 0x551a90
    void RemoveId(unsigned long dwId);              // 0x551dc0
    void Remove(int iLine);                         // 0x551e00
    void SetRect(int iLine, const SRect* psRect);   // 0x551f50
    void SetColor(int iLine, const SWinColor* psColor);     // 0x551fa0
    void SetColor(const SWinColor* psColor) { m_sColor = *psColor; }
    bool IsInit() const { return m_pcTextMgr != NULL; }
    void PlaceWords(SLine* psLine);                 // 0x551ea0 side by side
    void Draw(IDirect3DDevice7* piDevice);          // 0x552020
    SWinPoint* GetSize(int iLine);                  // 0x552070 NULL if there is no such line
    // the line with an ID, or 0
    int  FindId(unsigned long dwId)
    {
        for (CLinkIDNode<SLine, unsigned int>* pcNode = m_cLines.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem->m_dwId == dwId)
                return pcNode->m_pcItem->m_iLine;
        return 0;
    }
    // the line with a number, or NULL
    SLine* FindLine(int iLine)
    {
        for (CLinkIDNode<SLine, unsigned int>* pcNode = m_cLines.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
            if (pcNode->m_pcItem->m_iLine == iLine)
                return pcNode->m_pcItem;
        return NULL;
    }
    SLine* AddLine() { return m_cLines.AddNode()->m_pcItem; }
    unsigned int GetBlock(unsigned long dwFrame);   // the block for a font image, made if there is none

    CDxTextMgr*            m_pcTextMgr;     // +0x00
    CDxImageMgr*           m_pcImageMgr;    // +0x04
    CDx7Api*               m_pcApi;         // +0x08
    CLinkIDList<SLine>     m_cLines;        // +0x0c
    CVarArray<CDxFVFBlock> m_cBlocks;       // +0x1c
    SWinColor              m_sColor;        // +0x30
    int                    m_iGap;          // +0x34 between two words

    static int s_iNextLine;                 // 0x5df124
};

enum { DXTEXT_CENTER = 2 };             // CDxWinText::SetAlign

// A window that shows one text.
// VTABLE: AOA_2_8_0 0x59f5a8 IWinNotify
// VTABLE: AOA_2_8_0 0x59f5ec CGfxWin
class CDxWinText : public CGfxWin, public IWinNotify            // 0x144 bytes
{
public:
    CDxWinText();                                   // 0x5529e0
    virtual ~CDxWinText();                          // 0x552b00
    virtual void Update();                          // slot 4 0x552d50 draws the text into the frame

    // IWinNotify, for the window itself
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);   // 0x552ff0
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x552fe0
    virtual void OnWinShown(SWinRef* pcRef, bool bOn);                           // 0x553000

    // the block that draws it and the frame that holds its picture
    void SetBlock(CDxFVFBlock* pcBlock, SDxTexFrame* pcFrame);   // 0x552ba0
    void SetText(const char* pcText);               // 0x552c30
    void SetColor(const SWinColor* psColor);        // 0x552ce0
    void SetFont(int iFont);                        // 0x552d10
    void SetAlign(int iAlign);                      // 0x552d30
    void PlaceBlock();                              // 0x552f00
    // whether the text still fits in its place in the frame, which is freed if not
    bool CheckTexBlock();
    // like CStr::IsEmpty, but with the tests the other way round
    static bool IsNoText(const CStr& rcText)
    {
        if (rcText.m_pcStr)
            return rcText.m_pcStr[0] == '\0';
        return true;
    }
    void AddBlock()
    {
        m_iBlock = m_pcBlock->AddRects(1, 0);
        m_pcBlock->SetColor(m_iBlock, &m_sTextColor);
    }

    CStr           m_cText;             // +0x110
    SWinPoint      m_sTextSize;         // +0x11c
    SWinColor      m_sTextColor;        // +0x124
    int            m_iFont;             // +0x128 2
    int            m_iAlign;            // +0x12c DXTEXT_CENTER
    bool           m_bRedraw;           // +0x130
    CDxFVFBlock*   m_pcBlock;           // +0x134
    SDxTexFrame*   m_pcFrame;           // +0x138
    SDxFrameUse*   m_psTexBlock;        // +0x13c its place in the frame
    int            m_iBlock;            // +0x140
};

// A colour that is copied as one number (placeholder names).
struct SDxBtnColor : public SWinColor
{
    unsigned long GetValue() const { return *(const unsigned long*)this; }
    SDxBtnColor& operator=(const SDxBtnColor& rs)
    {
        *(unsigned long*)this = rs.GetValue();
        return *this;
    }
};

// How a button looks in one of its states (DXBTN_*).
struct SDxBtnState                                  // 0x1c bytes
{
    SDxBtnColor   m_sColor;             // +0x00
    SDxBtnColor   m_sTextColor;         // +0x04
    SRect         m_sTex;               // +0x08
    bool          m_bTex;               // +0x18 m_sTex is set
    bool          m_bColor;             // +0x19 m_sColor is set
};

enum { DXBTN_HOVER, DXBTN_DOWN, DXBTN_UP, DXBTN_STATES };

// VTABLE: AOA_2_8_0 0x59f768 IWinNotify
// VTABLE: AOA_2_8_0 0x59f7ac CWinBtn
class CDxWinBtn : public CWinBtn, public IWinNotify             // 0x2ec bytes
{
public:
    CDxWinBtn();                                    // 0x561bc0
    virtual ~CDxWinBtn();                           // 0x561d00
    virtual void OnPress(bool bDown, bool bInside); // slot 10 0x562090

    // IWinNotify, for the button itself
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);   // 0x562160
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x5621e0
    virtual void OnWinShown(SWinRef* pcRef, bool bOn);                           // 0x562230
    virtual void OnWinHover(SWinRef* pcRef, bool bOn);                           // 0x562270

    // pcFrame, for a button with a text, or else psTexSize gives the texture's size
    void SetBlock(CDxFVFBlock* pcBlock, SDxTexFrame* pcFrame, const SWinPoint* psTexSize);  // 0x561db0
    // any of the three can be NULL
    void SetState(int iState, const SWinColor* psColor, const SRect* psTex, const SWinColor* psTextColor);  // 0x561f40
    int  GetState() const { return m_bPressed ? DXBTN_DOWN : DXBTN_UP; }

    bool         m_bFrame;              // +0x138 drawn as a frame
    SWinPoint    m_sFrameWidth;         // +0x13c
    int          m_iTexWidth;           // +0x144
    int          m_iTexHeight;          // +0x148
    SDxBtnState  m_asStates[DXBTN_STATES];  // +0x14c
    CDxFVFBlock* m_pcBlock;             // +0x1a0
    int          m_iBlock;              // +0x1a4
    CDxWinText   m_cText;               // +0x1a8
};

// VTABLE: AOA_2_8_0 0x59f7d8
// VTABLE: AOA_2_8_0 0x59f7e0 IWinNotify
// VTABLE: AOA_2_8_0 0x59f824 ISliderNotify
// VTABLE: AOA_2_8_0 0x59f828 CGfxWin
class CDxWinTable : public CWinTable, public ITableDrawNotify   // 0x290 bytes
{
public:
    enum { BACK_NONE, BACK_RECT };      // how m_iBack is drawn (placeholder names)

    CDxWinTable();                                  // 0x562320
    virtual void OnDrawCell(int iId, SWinTableDraw* psDraw);    // 0x562570
    virtual void OnDrawn(int iId, int iLines);      // 0x565840

    // IWinNotify, for the table itself
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);   // 0x562500
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x562530

    void Setup(CDx3DSurface* pc3D);                 // 0x562430 (the argument isn't used)
    // the picture behind the cells, and their colour (placeholder name)
    void SetBack(unsigned long dwTexture, const SRect* psTex, const SWinPoint* psTexSize, const SWinColor* psColor);   // 0x562450
    void Draw(IDirect3DDevice7* piDevice);          // 0x5627c0
    // the block for the pictures of one texture, made if there is none
    CDxFVFBlock* GetImageBlock(const unsigned int& ruImage)
    {
        CDxFVFBlock* pcBlock = m_cImages.GetItem(ruImage);
        if (!pcBlock)
        {
            pcBlock = m_cImages.AddNode(ruImage)->m_pcItem;
            pcBlock->Setup(true, true, false, 1);
        }
        return pcBlock;
    }

    CDxTextBlock        m_cText;        // +0x184
    CDxFVFBlock         m_cBlock;       // +0x1bc
    BYTE                m_abUnk264[0x10];
    CLinkIDList<CDxFVFBlock> m_cImages; // +0x274 the pictures in the cells, by texture
    int                 m_iBack;        // +0x284 the block behind the cells
    int                 m_iBackKind;    // +0x288 BACK_*
    unsigned long       m_dwTexture;    // +0x28c
};

// VTABLE: AOA_2_8_0 0x59f210 IWinNotify
// VTABLE: AOA_2_8_0 0x59f254 CWinTextBox
class CDxEditBox : public CWinTextBox, public IWinNotify        // 0x22c bytes
{
public:
    CDxEditBox();                                   // 0x526f80
    // implicit dtor (0x4622c0)
    virtual void OnCursor(int iPos);                // slot 10 0x4010f0 (folded)
    virtual void OnText(CStr* pcText);              // slot 11 0x527280
    virtual void OnEnter();                         // slot 12 0x448020 (folded)

    // IWinNotify, for the box itself
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);   // 0x527180
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x5271e0
    virtual void OnWinActivate(SWinRef* pcRef, bool bOn);                        // 0x527240

    void Setup(CDx7Api* pcApi, unsigned long dwTexture, const SRect* psTex, const SWinPoint* psTexSize);   // 0x527090
    void SetColors(const SWinColor* psTextColor, const SWinColor* psColor);    // 0x527100
    void SetFont(int iFont);                        // 0x527130 (placeholder name)
    void ShowBack(bool bShow);                      // 0x527140
    void Draw(IDirect3DDevice7* piDevice);          // 0x5272f0

    CDxTextBlock  m_cTextBlock;         // +0x138
    CDxFVFBlock   m_cBlock;             // +0x170
    bool          m_bUnk218;            // +0x218 it hides when it loses the keys
    bool          m_bBack;              // +0x219
    int           m_iFont;              // +0x21c 5
    int           m_iBlock;             // +0x220
    int           m_iLine;              // +0x224 the text's line in the text block
    unsigned long m_dwTexture;          // +0x228
};

// VTABLE: AOA_2_8_0 0x59f170
// VTABLE: AOA_2_8_0 0x59f174 IWinTextNotify
// VTABLE: AOA_2_8_0 0x59f17c IWinNotify
// VTABLE: AOA_2_8_0 0x59f1c0 ITableNotify
// VTABLE: AOA_2_8_0 0x59f1d4 CGfxWin
class CDxDropList : public CWinDropList, public IWinDropNotify  // 0x6ec bytes
{
public:
    CDxDropList();                                  // 0x523ed0
    // implicit dtor (0x449d80)
    virtual void SetColor(SWinColor* psColor);      // slot 10 0x524260

    // ITableNotify
    virtual void OnHover(int iId, int iRow, SWinTableCell* pcCell, bool bOn);    // 0x5242b0
    // IWinNotify
    virtual void OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen);   // 0x5243c0
    virtual void OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen);              // 0x524400
    virtual void OnWinMargins(SWinRef* pcRef, SRect* psMargins);                 // 0x524380
    // IWinDropNotify
    virtual void OnSelect(int iId, SWinDropItem* pcItem);       // 0x524340

    void Setup(CDx7Api* pcApi, unsigned long dwTexture, const SRect* psTex, const SWinPoint* psTexSize);   // 0x524100
    void SetFont(int iFont);                        // 0x524290 (placeholder name)
    void Draw(IDirect3DDevice7* piDevice);          // 0x524440

    bool          m_bHover;             // +0x170 a row is under the cursor
    CDxFVFBlock   m_cBlock;             // +0x174
    CDxWinTable   m_cTable;             // +0x21c "DropTable"
    CDxEditBox    m_cEdit;              // +0x4ac "DropEdit"
    int           m_iFont;              // +0x6d8
    unsigned long m_dwTexture;          // +0x6dc
    int           m_iHoverBlock;        // +0x6e0 the frame around that row
    int           m_iPictureBlock;      // +0x6e4 the chosen row's picture
    int           m_iBlock;             // +0x6e8 what is behind the open list
};

#endif
