// The Direct3D versions of the 2D windows in GfxCode/GfxWin.hpp: the window code
// keeps the state, and each class here draws it with a CDxFVFBlock and a text
// block. Only the layouts and declarations their owners need; the code is in the
// DirectXCode files. Names are placeholders except CDxFVFBlock (DxFVFBlock.cpp in
// its asserts), and the edit box, button and drop list, which set them as window
// names.
#ifndef DXWIN_HPP
#define DXWIN_HPP

#include "../GfxCode/WinDropList.hpp"
#include "../UtilCode/LinkList.hpp"
#include "DxFVF.hpp"

class CDx7Api;
class CDx3DSurface;
struct SDxTexFrame;

// Pointers by index, owned; freed places are used again
// (..\..\Src\UtilCode\IndexList.hpp in the asserts).
template <class T>
class CIndexList                                    // 0x30 bytes
{
public:
    ~CIndexList()                                   // 0x441f50
    {
        for (unsigned int i = 0; i < m_cPtrList.m_uCount; i++)
            if (m_cPtrList.m_pacList[i])
                delete m_cPtrList.m_pacList[i];
    }

    CVarArray<T*>            m_cPtrList;    // +0x00 (name from an assert)
    CVarArray<unsigned long> m_cFree;       // +0x14
    int                      m_iLast;       // +0x28
    bool                     m_bUnk2c;      // +0x2c the first place stays empty
};

// Rectangles drawn from one vertex list (DxFVFBlock.cpp).
class CDxFVFBlock                                   // 0xa8 bytes
{
public:
    // some rectangles with a place, texture part and colour of their own
    struct SBlock
    {
        int            m_iType;         // +0x00 eType in the asserts
        unsigned int   m_uRectCount;    // +0x04
        unsigned short m_uFirstVertex;  // +0x08
    };

    CDxFVFBlock(int iArg);                          // 0x52c7c0
    // implicit dtor (0x43a120)
    void Setup(int iArg1, int iArg2, int iArg3, int iArg4);     // 0x52c8b0
    int  AddRects(int iRects, int iArg);            // 0x52c980 returns the block
    int  AddFrame(int iRects, int iArg);            // 0x52cb20 the four sides of a frame
    void Remove(int iBlock);                        // 0x52ce10
    void SetRect(int iBlock, const SRect* psRect);  // 0x52d200
    void SetFrame(int iBlock, const SRect* psRect, const SWinPoint* psWidth);   // 0x52d280
    // the corners and sides of a frame of eight
    void SetFrameTex(int iBlock, const SRect* psTopLeft, const SRect* psBottomLeft,
        const SRect* psTopRight, const SRect* psBottomRight, const SRect* psTop,
        const SRect* psBottom, const SRect* psLeft, const SRect* psRight,
        int iTexWidth, int iTexHeight);             // 0x52d7c0
    void SetFrameTex(int iBlock, const SRect* psMiddle, const SRect* psLeft, const SRect* psRight,
        int iTexWidth, int iTexHeight);             // 0x52da50 a frame of three
    void HideAll();                                 // 0x52def0
    void BringToFront(int iBlock);                  // 0x52df60
    void SetFrameTex(int iBlock, const SRect* psLeft, const SRect* psTop, const SRect* psRight,
        const SRect* psBottom, int iTexWidth, int iTexHeight);  // 0x52d940
    void SetColor(int iBlock, const SWinColor* psColor);        // 0x52db50
    void SetTex(int iBlock, const SRect* psPart, int iTexWidth, int iTexHeight);    // 0x52dbf0
    void Hide(int iBlock);                          // 0x52dc80
    void Show(int iBlock);                          // 0x52ddb0
    void Draw(IDirect3DDevice7* piDevice);          // 0x52e0f0

    bool               m_bUnk00;        // +0x00
    unsigned short     m_uUnk02;        // +0x02
    unsigned short     m_uUnk04;        // +0x04
    unsigned long      m_dwUnk08;       // +0x08
    int                m_iUnk0c;        // +0x0c
    CIndexList<SBlock> m_cBlocks;       // +0x10
    CGfxList           m_cVertices;     // +0x40
};

// The text of a window, one FVF block for each font image.
class CDxTextBlock                                  // 0x38 bytes
{
public:
    struct SLine
    {
        int           m_iLine;          // +0x00
        SRect         m_sRect;          // +0x04
        SWinColor     m_sColor;         // +0x14
        SWinPoint     m_sSize;          // +0x18
        unsigned long m_dwId;           // +0x20 the owner's, 0 for none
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

    unsigned long          m_adwUnk00[3];   // +0x00
    CLinkIDList<SLine>     m_cLines;        // +0x0c
    CVarArray<CDxFVFBlock> m_cBlocks;       // +0x1c
    SWinColor              m_sColor;        // +0x30
    int                    m_iUnk34;        // +0x34 5
};

// A window that shows one text.
class CDxWinText : public CGfxWin, public IWinNotify            // 0x144 bytes
{
public:
    CDxWinText();                                   // 0x5529e0
    virtual ~CDxWinText();                          // 0x552b00

    CStr           m_cText;             // +0x110
    int            m_iUnk11c;           // +0x11c
    int            m_iUnk120;           // +0x120
    unsigned long  m_dwColor;           // +0x124
    int            m_iUnk128;           // +0x128 2
    int            m_iUnk12c;           // +0x12c
    bool           m_bUnk130;           // +0x130
    CDxFVFBlock*   m_pcBlock;           // +0x134
    SDxTexFrame*   m_pcFrame;           // +0x138
    unsigned long* m_pdwFrameUse;       // +0x13c
    int            m_iBlock;            // +0x140
};

// How a button looks in one of its states (DXBTN_*).
struct SDxBtnState                                  // 0x1c bytes
{
    SWinColor     m_sColor;             // +0x00
    unsigned long m_dwTextColor;        // +0x04
    SRect         m_sTex;               // +0x08
    bool          m_bUnk18;             // +0x18
    bool          m_bUnk19;             // +0x19
};

enum { DXBTN_UP, DXBTN_HOVER, DXBTN_DOWN, DXBTN_STATES };

class CDxWinBtn : public CWinBtn, public IWinNotify             // 0x2ec bytes
{
public:
    CDxWinBtn();                                    // 0x561bc0
    virtual ~CDxWinBtn();                           // 0x561d00

    void SetBlock(CDxFVFBlock* pcBlock, SDxTexFrame* pcFrame, const SWinPoint* psTexSize);  // 0x561db0
    void SetState(int iState, const SWinColor* psColor, const SRect* psTex, int iArg);      // 0x561f40

    bool         m_bUnk138;             // +0x138
    SRect        m_sTexSize;            // +0x13c width and height last
    SDxBtnState  m_asStates[DXBTN_STATES];  // +0x14c
    CDxFVFBlock* m_pcBlock;             // +0x1a0
    int          m_iBlock;              // +0x1a4
    CDxWinText   m_cText;               // +0x1a8
};

class CDxWinTable : public CWinTable, public ITableDrawNotify   // 0x290 bytes
{
public:
    struct SImage { unsigned long m_dwUnk00; };

    CDxWinTable();                                  // 0x562320
    virtual void Unknown11(int iArg);               // slot 11
    virtual void OnDrawCell(int iId, SWinTableDraw* psDraw);    // 0x562570
    virtual void OnDrawn(int iId, int iLines);      // 0x565840

    void Setup(CDx3DSurface* pc3D);                 // 0x562430 (the argument isn't used)
    void Draw(IDirect3DDevice7* piDevice);          // 0x5627c0

    CDxTextBlock        m_cText;        // +0x184
    CDxFVFBlock         m_cBlock;       // +0x1bc
    BYTE                m_abUnk264[0x10];
    CLinkIDList<SImage> m_cImages;      // +0x274
    unsigned long       m_dwUnk284;     // +0x284
    unsigned long       m_dwUnk288;     // +0x288
    unsigned long       m_dwTexture;    // +0x28c
};

class CDxEditBox : public CWinTextBox, public IWinNotify        // 0x22c bytes
{
public:
    CDxEditBox();                                   // 0x526f80

    void Setup(CDx7Api* pcApi, unsigned long dwTexture, const SRect* psTex, const SWinPoint* psTexSize);   // 0x527090
    void SetColors(const SWinColor* psTextColor, const SWinColor* psColor);    // 0x527100
    void SetFont(int iFont);                        // 0x527130 (placeholder name)
    void ShowBack(bool bShow);                      // 0x527140
    void Draw(IDirect3DDevice7* piDevice);          // 0x5272f0

    CDxTextBlock  m_cTextBlock;         // +0x138
    CDxFVFBlock   m_cBlock;             // +0x170
    bool          m_bUnk218;            // +0x218
    bool          m_bBack;              // +0x219
    int           m_iFont;              // +0x21c 5
    int           m_iBlock;             // +0x220
    unsigned long m_dwUnk224;           // +0x224
    unsigned long m_dwTexture;          // +0x228
};

class CDxDropList : public CWinDropList, public IWinDropNotify  // 0x6ec bytes
{
public:
    CDxDropList();                                  // 0x523ed0
    virtual void OnSelect(int iId, SWinDropItem* pcItem);       // 0x524340

    void Setup(CDx7Api* pcApi, unsigned long dwTexture, const SRect* psTex, const SWinPoint* psTexSize);   // 0x524100
    void SetFont(int iFont);                        // 0x524290 (placeholder name)
    void Draw(IDirect3DDevice7* piDevice);          // 0x524440

    unsigned long m_dwUnk170;           // +0x170
    CDxFVFBlock   m_cBlock;             // +0x174
    CDxWinTable   m_cTable;             // +0x21c "DropTable"
    CDxEditBox    m_cEdit;              // +0x4ac "DropEdit"
    int           m_iFont;              // +0x6d8
    unsigned long m_dwTexture;          // +0x6dc
    BYTE          m_abUnk6e0[8];
    int           m_iBlock;             // +0x6e8
};

#endif
