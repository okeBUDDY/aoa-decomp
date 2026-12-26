// Direct3D 7 wrapper (DirectXCode\Dx7Api.cpp, 0x519000-0x51c000). Only what
// callers need so far; names are placeholders.
#ifndef DX7API_HPP
#define DX7API_HPP

#include "Dx3DSurface.hpp"
#include "DxSurface.hpp"
#include "../UtilCode/Str.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/IndexList.hpp"
#include "../UtilCode/PtrDList.hpp"
#include "../UtilCode/LinkList.hpp"
#include "DxFVF.hpp"
#include "DxTextInfo.hpp"
#include "../GfxCode/GfxMatrix.hpp"

class CDxImageMgr;                       // DxImageMgr.cpp

struct SDxFVFLook;                       // these three: DxFVFGroupMgr.hpp
struct SDxFVFItem;
struct SDxDrawStats;
class IDxFVFSource;                      // DxQuad.hpp
class CMatrix;

// The vertex lists that many small sources share (DxFVFGroupMgr.cpp).
class CDxFVFGroupMgr                                 // 0x98 bytes
{
public:
    CDxFVFGroupMgr();                                           // 0x52e290
    ~CDxFVFGroupMgr();                                          // 0x52e3a0
    // makes room for pcSource and returns the number of its block
    unsigned int Add(const SDxFVFLook& rsLook, int iArg, IDxFVFSource* pcSource);    // 0x52e550
    // frees block uBlock, if it is pcSource's or pcSource is NULL
    void Remove(unsigned int uBlock, IDxFVFSource* pcSource);   // 0x52e8f0
    // groups of blocks that are drawn with the same frame
    unsigned int AddGroup();                                    // 0x52eab0
    void RemoveGroup(unsigned int uGroup);                      // 0x52ead0
    void SetGroupFrame(unsigned int uGroup, CMatrix* pcMatrix); // 0x52ebf0
    void UpdateAndRender(IDirect3DDevice7* piDevice);           // 0x52ec20

private:
    SDxFVFLook* GetLook(const SDxFVFLook& rsLook);
    unsigned int GetItem(DWORD dwFVF);
    void Draw(unsigned int uLook, SDxFVFItem* psItem, WORD wFirstVertex, WORD wVertices,
              WORD wFirstIndex, WORD wIndices);                 // 0x52eed0

    static CVarArray<SDxDrawStats> s_cStats;    // 0x607828 the calls of this frame

    DWORD                  m_dwUnk00;       // +0x00
    CIndexList<SDxFVFItem> m_cItems;        // +0x04 one for each vertex format
    CIndexList<SDxFVFLook> m_cLooks;        // +0x34
    CIndexList<CMatrix>    m_cGroups;       // +0x64 the frames
    int                    m_iGroup;        // +0x94 whose frame is set
};
struct SDxTexFrame;
class CDxTextMgr;                        // DxTextMgr.cpp

class CDataHdlr;
struct SDxImageInfo;

// Loads images and keeps the textures and surfaces made of them (original:
// D:\dv\aoa\src\DirectXCode\DxImageMgr.cpp). Function names are placeholders
// apart from those in the log texts and asserts.
class CDxImageMgr                                        // 0x88 bytes
{
public:
    CDxImageMgr();                       // 0x533080
    virtual ~CDxImageMgr();              // 0x5331b0
    // makes a texture the current one of stage 0, by handle or else by name;
    // the third argument is unused
    virtual bool SetTexture(DWORD dwHandle, const char* pcName, int iUnused);   // slot 1 0x534940 (original: SetCurrentTexture)
    // loads a picture into a surface like piLike; returns its number, also
    // when it was there already unless bReload
    virtual DWORD LoadSurface(const char* pcFile, bool bReload, IDirectDrawSurface7* piLike);  // slot 2 0x5347d0 (original: LoadPlainImage)
    virtual DWORD LoadPicture(const char* pcFile, bool bReload, bool bSystem, bool b3DDevice); // slot 3 0x534700 its number
    // loads a picture as a texture and returns its handle
    virtual DWORD Load(const char* pcFile, bool bReload, bool bSystem, bool b3DDevice);    // slot 4 0x5345b0
    virtual CDxSurface* GetTextureSurface(DWORD dwHandle, const char* pcName);     // slot 5 0x5349a0
    virtual int Unknown6();              // slot 6 0x5349c0 not to be called
    virtual void ForgetCurrent();        // slot 7 0x5349f0

    // the surface with that number, or else with that name
    CLinkIDNode<CDxSurface, unsigned int>* FindSurface(DWORD dwId, const char* pcName);     // 0x410a90
    CDxSurface* GetSurface(DWORD dwId, const char* pcName)
    {
        CLinkIDNode<CDxSurface, unsigned int>* pcNode = FindSurface(dwId, pcName);
        return pcNode ? pcNode->GetItem() : NULL;
    }
    // room for a texture of that size and depth
    struct SDxFrameUse* AddTex(class CDxTex* pcTexView, int cx, int cy, int iBits, bool bNew);  // 0x5333f0
    // a new texture like a surface
    SDxTexFrame* AllocCompatibleTexture(int cx, int cy, IDirectDrawSurface7* piLike);   // 0x533740
    // the same like the surface of the texts
    SDxTexFrame* NewFrame(int cx, int cy);  // 0x533790 (original: AllocTextCompatibleTexture)
    // the texture with that name, made of the picture at pcData if there is one
    SDxTexFrame* LoadTexture(const char* pcName, const char* pcData, bool bSystem, bool b3DDevice);   // 0x533880
    SDxTexFrame* AddTexture();                      // 0x533a60 with a name of its own
    SDxTexFrame* AddTexture(const char* szName);    // 0x533af0
    // finds or makes room for pcTex at the given size
    struct SDxFrameUse* Alloc(class CDxTex* pcTex, int cx, int cy, int iArg);   // 0x533cf0
    void RemoveTexture(SDxTexFrame* pcTex);         // 0x533db0
    void RemoveTextures();               // all of them
    void Select(const char* szFilename);     // 0x533f00 opens an image archive
    // the picture pcName, read from an archive if needed; NULL without one. It
    // begins with its size.
    SDxImageInfo* FindSize(const char* pcName);  // 0x5340d0
    // makes pcFrame the texture of stage dwStage
    void Bind(SDxTexFrame* pcFrame, DWORD dwStage); // 0x534230
    void Unknown534390();                // 0x534390 no texture any more; before the windows draw
    void Restore();                      // 0x534520
    void SetTextSurface(DWORD dwNumber) { m_dwTextSurface = dwNumber; }
    void ClearStages() { m_cStages.Fill(0); }
    void Unbind(SDxTexFrame* pcTex);     // 0x534580 pcTex is going away
    // the texture with that handle, or else with that name (original: GetTexture)
    SDxTexFrame* Find(DWORD dwHandle, const char* pcName);    // 0x534a10

    static unsigned int s_uNextTexture;     // 0x607840 for names

    CVarArray<SDxTexFrame*>               m_cTexList;       // +0x04 by handle, 0 is none (original name)
    CVarArray<unsigned int>               m_cFreeTextures;  // +0x18 handles
    CLinkIDList<CDxSurface, unsigned int> m_cSurfaces;      // +0x2c
    CLinkIDList<CDataHdlr, CStr>          m_cArchives;      // +0x3c
    CLinkIDList<SDxImageInfo, CStr>       m_cImages;        // +0x4c
    CLinkIDNode<CDxSurface, unsigned int>* m_pcCurSurface;  // +0x5c the last one used
    CVarArray<SDxTexFrame*>               m_cStages;        // +0x60 the texture of each stage
    bool                                  m_bBound;         // +0x74 a texture was set, and the states below
    DWORD                                 m_dwColorOp;      // +0x78
    DWORD                                 m_dwColorArg1;    // +0x7c
    DWORD                                 m_dwColorArg2;    // +0x80
    DWORD                                 m_dwTextSurface;  // +0x84 number of the surface of the texts
};

typedef char CDxImageMgrSizeCheck[sizeof(CDxImageMgr) == 0x88 ? 1 : -1];

// One glyph of a font (0x18 bytes).
struct SDxGlyph
{
    SRect m_rc;                          // +0x00 its place in the font's picture
    int  m_iWidth;                       // +0x10
    int  m_iHeight;                      // +0x14
};

class CDxTex;

// A size or position in cells (the block names come from DxTex.cpp's asserts).
struct SDxCells
{
    int cx;
    int cy;
    void Set(int iX, int iY) { cx = iX; cy = iY; }
    bool operator<=(const SDxCells& r) const { return cx <= r.cx && cy <= r.cy; }
};

// The largest texture the device can do.
struct SDxTexSize
{
    long lx;
    long ly;
    void Set(long lX, long lY) { lx = lX; ly = lY; }
    bool IsSmaller(DWORD dwSize) const { return (DWORD)lx < dwSize || (DWORD)ly < dwSize; }
};
extern SDxTexSize g_sMaxTexSize;        // 0x6077c4

// A block of a frame's image (SDxTexFrame::m_cUses and m_cFree): a cell
// rectangle, and once used, the texture using it. Field names from the
// asserts where known, placeholders otherwise.
struct SDxFrameUse
{
    SDxFrameUse(unsigned int uNewId) : uId(uNewId)
    {
        pcTex = NULL;
        iCellSize = 0;
        iRefs = 1;
    }
    unsigned int GetId() const { return uId; }
    int GetRefs() const { return iRefs; }
    const SRect& GetArea() const { return rcArea; }

    unsigned int uId;                    // +0x00 frame ID
    SDxCells cBlockPos;                  // +0x04
    SDxCells cBlockSize;                 // +0x0c
    SDxCells cPixelSize;                 // +0x14 the requested size in pixels
    CDxTex*  pcTex;                      // +0x1c the texture using the block
    int      iCellSize;                  // +0x20 pixels per cell
    CStr     cName;                      // +0x24 the texture's name
    SRect    rcArea;                     // +0x30 pixels used
    int      iRefs;                      // +0x40 uses left
};

// A request for a block (SDxTexFrame::AllocBlock). Placeholder layout.
struct SDxBlockReq
{
    unsigned int uId;                    // +0x00 the free block to take it from
    float    fFit;                       // +0x04 fFitX * fFitY (placeholder names)
    float    fFitX;                      // +0x08 block width / requested width
    float    fFitY;                      // +0x0c
    SDxCells cBlockSize;                 // +0x10
    SDxCells cPixelSize;                 // +0x18

    SDxBlockReq() { Reset(); }
    void Reset()
    {
        uId = 0;
        fFit = 0;
        fFitX = 0;
        fFitY = 0;
    }
};

// Placeholder: only the kind is known.
struct SDxTexKind
{
    DWORD m_adwUnk00[3];                 // +0x00
    int   m_iKind;                       // +0x0c 1 = du/dv bump map
};

// A frame of a texture (DxTex.cpp).
struct SDxTexFrame
{
    SDxTexFrame();                       // 0x54ef80
    ~SDxTexFrame();                      // 0x54efc0
    // a surface for it with that format (placeholder name)
    bool Create(int lWidth, int lHeight, int iBits, int iAlphaBits, bool bSystem, bool b3DDevice, bool bArg7);   // 0x54fb20
    // a surface for it like piLike (placeholder name)
    bool CreateLike(int lWidth, int lHeight, IDirectDrawSurface7* piLike, int iArg4);   // 0x54ff70
    // fills it with a picture (placeholder name)
    SDxFrameUse* SetImage(const char* szRawData, int iWidth, int iHeight, int iBits, bool bSystem, bool b3DDevice, CDxTex* pcTex);   // 0x550300
    // makes the surface a du/dv bump map of the picture, or the picture again
    // (placeholder name)
    void SetBumpMap(bool bBumpMap);      // 0x550780
    void Restore();                      // 0x550f20
    bool HasName(const char* pcName) { return m_cName.Compare(pcName, false); }
    const char* GetName() const { return m_cName.Str(); }
    DWORD GetTextureID() const { return m_dwHandle; }
    // binds this frame to texture stage dwStage (DxTex.cpp)
    void Select(DWORD dwStage);
    // drops texture dwId's use of this frame (placeholder name)
    // false when texture dwId does not use the frame; frees the frame on its
    // last use, removing it from the texture first when bRemove
    bool IsUsedBy(const unsigned int& ruId) { return m_cUses.Find(ruId) != NULL; }
    bool Release(DWORD dwId, bool bRemove);  // 0x54f640
    void Free();                         // 0x54f1e0 its uses, blocks and surface
    void Free550950();                   // 0x550950 (placeholder name)
    void SetMgr(CDxImageMgr* pcMgr);     // 0x54f3b0 once only
    // names the frame; its surface gets "Texture_<name>" (placeholder name)
    void SetName(const char* pcName);    // 0x54f420
    // texture pcTex stopped using this frame (placeholder name)
    void Detach(class CDxTex* pcTex, DWORD dwHandle, bool bRemove);   // 0x54f4c0

    // whether a w by h pixel request fits block dwId (in use or free) with at
    // most iSlack cells to spare each way (placeholder name)
    bool Fits(DWORD dwId, int iWidth, int iHeight, int iSlack);   // 0x54f990
    // the first free block an iWidth by iHeight pixel image fits in
    bool FindBlock(int iWidth, int iHeight, SDxBlockReq* psReq);  // 0x54f880 (placeholder name)
    // takes a block of free block sReqBlock.uId for pcTex (placeholder name)
    SDxFrameUse* AllocBlock(CDxTex* pcTex, const SDxBlockReq& sReqBlock);  // 0x54f710
    // the block in use by the texture named rcName (placeholder name)
    SDxFrameUse* FindUse(const CStr& rcName);   // 0x550f60
    // texture pcTex takes another use of block dwId; the new use count
    // (placeholder name)
    int AddUse(class CDxTex* pcTex, DWORD dwId);   // 0x54f830
    // a block for an iWidth by iHeight image, not tied to a texture; the
    // third argument is unused (placeholder name)
    SDxFrameUse* Alloc(int iWidth, int iHeight, int iUnused);   // 0x54fa50
    // deletes block dwId whatever its use count (placeholder name)
    void FreeUse(DWORD dwId);            // 0x54fab0
    // block dwId in use, or NULL (placeholder name)
    SDxFrameUse* GetUse(DWORD dwId);     // 0x54faf0

    DWORD m_dwHandle;                    // +0x00
    CStr  m_cName;                       // +0x04
    int   m_iCellSize;                   // +0x10 pixels per cell
    CLinkIDList<SDxFrameUse> m_cUses;    // +0x14 by texture ID (placeholder name)
    CLinkIDList<SDxFrameUse> m_cFree;    // +0x24 unused blocks
    CDxImageMgr* m_pcMgr;                // +0x34 the manager that loaded it
    SDxTexKind* m_psKind;                // +0x38
    CDxSurface* m_pcSurface;             // +0x3c the frame's surface
    bool m_bBumpMap;                     // +0x40 the surface is a du/dv bump map

    // two levels: the exe calls CDxSurface::GetSize from AddDummy
    CSize GetSurfSize() { return m_pcSurface != NULL ? m_pcSurface->GetSize() : CSize(0, 0); }
    CSize GetSize() { return GetSurfSize(); }
};

// A texture's entry for one frame (the item of CDxTex::m_cFrames).
struct SDxTexFrameRef
{
    SDxTexFrameRef() { m_pFrame = NULL; m_uId = 0; }

    SDxTexFrame* m_pFrame;               // +0x00
    unsigned int m_uId;                  // +0x04
    SRect m_rc;                          // +0x08 source rectangle in the frame
};

// A texture with frames (DxTex.cpp, ctor 0x54e3f0, 0x58 bytes, vtable 0x59f57c).
class CDxTex
{
public:
    CDxTex();                            // 0x54e3f0
    virtual ~CDxTex();
    // the current frame got block psUse of pcFrame (placeholder name)
    virtual void OnFrameAlloc(SDxTexFrame* pcFrame, SDxFrameUse* psUse);   // slot 1
    virtual void Unknown2(SDxTexFrame* pcFrame) {}                                  // slot 2
    virtual void Unknown3() {}                                             // slot 3 0x403850
    // makes the picture pcFile the texture; its block, or NULL (placeholder name)
    virtual SDxFrameUse* Load(const char* pcFile, bool bTiled);                    // slot 4 0x54e9c0

    // frame by ID, 0 = the current one
    SDxTexFrame* GetFrame(unsigned int uId);   // 0x54e800
    SDxTexFrame* GetTexRef() { return GetFrame(0); }
    DWORD GetTexID() { return GetFrame(0)->m_dwHandle; }
    const char* GetTexName() { return GetFrame(0)->m_cName.Str(); }
    DWORD GetBlockID() { return m_dwCurFrame; }
    // source rectangle of frame dwId, 0 = the current one
    RECT* GetFrameRect(DWORD dwId);      // 0x54ece0
    // makes frame dwId (0 = the current one) the stage 0 texture and binds
    // the handles in m_cUnk2c to stages 1 and up; always true
    bool Select(DWORD dwId);             // 0x54e6f0
    // resizes the texture area to cx by cy; the block it got, if any
    SDxFrameUse* Resize(int cx, int cy, int iArg);   // 0x54eeb0
    // whole-texture rectangle of frame dwId, 0 = the current one
    RECT* GetTextureRect(DWORD dwId);    // 0x54ed40

    void SetSize(DWORD dwWidth, DWORD dwHeight) { m_cSize.Set(dwWidth, dwHeight); }
    void SetBits(unsigned int uBitCount, unsigned int uAlphaBits) { m_uBitCount = uBitCount; m_uAlphaBits = uAlphaBits; }
    // sets the pixel format: uBitCount 0 takes the primary surface's while the
    // API is active; 32-bit formats always get 8 alpha bits
    void SetFormat(unsigned int uBitCount, unsigned int uAlphaBits);   // 0x54e840
    // draws on pcSurface and takes its pixel format
    void SetSurface(CDxSurface* pcSurface);   // 0x54e880
    // whether pcSurface has this texture's format, size and kind
    bool IsCompatible(CDxSurface* pcSurface); // 0x54e8d0

    // deletes the frames with handle dwHandle (0: all), detaching them from
    // their frame first when bDetach; clears slot 0 (placeholder name)
    void RemoveFrames(DWORD dwHandle, bool bDetach);   // 0x54ee40
    // adds frame psDesc->m_dwId of pFrame unless it is there (placeholder name)
    void AddFrame(SDxTexFrame* pFrame, SDxFrameUse* psDesc);  // 0x54eda0
    void DoRemoveFrames(DWORD dwHandle, bool bDetach); // its body (DxTex.cpp)
    // stores val at index idx of m_cUnk2c when idx is in range
    void SetSlot(unsigned int idx, DWORD val);   // 0x54e6d0

    unsigned int m_uBitCount;            // +0x04 bits per pixel
    unsigned int m_uAlphaBits;           // +0x08 alpha bits per pixel
    bool  m_b3DDevice;                   // +0x0c wants a DDSCAPS_3DDEVICE surface
    SDxTexSize m_cSize;                  // +0x10 0 = any
    CDxSurface* m_pcSurface;             // +0x18 surface the texture draws on
    CStr  m_cName;                       // +0x1c (placeholder name)
    DWORD m_dwUnk28;                     // +0x28
    CVarArray<DWORD> m_cUnk2c;           // +0x2c simple copy, sized to 4 and zeroed
    CLinkIDList<SDxTexFrameRef> m_cFrames; // +0x40 frames by ID
    DWORD m_dwCurFrame;                  // +0x50 ID of the current frame
    CDxImageMgr* m_pcMgr;                // +0x54 loads the frames of m_cUnk2c
};

// A text string the manager keeps on a surface. Placeholder layout.
class CDxTextItem : public CDxTex
{
public:
    CDxTextItem();                       // 0x5530b0
    virtual void Unknown2(SDxTexFrame* pcFrame);   // slot 2 0x5531d0 clears the frame

    CStr  m_cText;                       // +0x58 the string shown
    CSize m_size;                        // +0x64 measured size of m_cText, returned by CDxTextMgr::GetInfo
    int   m_iFont;                       // +0x6c index into CDxTextMgr::m_cFonts
    SFVFUV m_sMinUV;                     // +0x70 its corners in the texture
    SFVFUV m_sMaxUV;                     // +0x78
    unsigned int m_dwId;                 // +0x80
    int   m_iNumber;                     // +0x84 the value shown by SetNumber
    BYTE  m_bUnk88;                      // +0x88
    bool  m_bLayered;                    // +0x89 drawn from the layer lists, not batched at once
    BYTE  m_abPad8a[2];
    int   m_iRefs;                       // +0x8c
};

// One string placed on a layer for drawing (placeholder name and layout).
struct SDxTextDraw
{
    DWORD     m_dwTextId;                // +0x00 the CDxTextItem's m_dwId
    DWORD     m_dwColor;                 // +0x04
    SRect     m_rc;                      // +0x08 screen rectangle
    int       m_iFilter;                 // +0x18 0 = point sampled, 1 = linear
};

// What CDxTextMgr draws onto (SetTargets' first argument). Placeholder.
struct SDxTextTarget
{
    BYTE           m_abUnrecovered[0x188];
    CDxStageStates m_cStageStates;       // +0x188
};

typedef CLinkIDNode<CDxTextItem, unsigned int> CDxTextNode;

// A font (0x48 bytes): glyph metrics and the strings drawn with it. The
// member layout follows its destructor (0x556090): two CStrs, a glyph array
// (CVarArray Remove 0x555f70) and a CLinkIDList (LinkList.hpp asserts).
struct SDxFont
{
    SDxFont()                            // 0x555ec0
    {
        m_dwSurface = 0;
        m_cGlyphs.SetSimpleCopy(true);
        m_cGlyphs.SetSize(255);
        m_iSpacing = 0;
        m_dwUnk20 = 0;
    }
    ~SDxFont();                          // 0x556090 (empty, kept out of line)
    CStr      m_cFile;                   // +0x00 its picture
    CStr      m_cName;                   // +0x0c
    DWORD     m_dwSurface;               // +0x18 number of the picture's surface
    int       m_iSpacing;                // +0x1c gap between glyphs
    DWORD     m_dwUnk20;                 // +0x20
    CVarArray<SDxGlyph> m_cGlyphs;       // +0x24 255 glyphs
    CLinkIDList<CDxTextItem> m_cItems;   // +0x38
};

class CDxTextMgr
{
public:
    CDxTextMgr();                        // 0x5531f0
    ~CDxTextMgr();                       // 0x5533f0 (empty, kept out of line)
    void SetTargets(SDxTextTarget* pTarget, CDxImageMgr* pImageMgr);   // 0x5535f0
    void Restore();                      // 0x553c10
    void RenderText(CDxTextItem* pcItem, bool bArg);   // 0x554540
    void RemoveText(DWORD dwId);         // 0x5543e0
    void SetLayer(int iLayer);           // 0x5534a0
    int  AddLayer();                     // 0x5534c0 returns its number
    void ClearTextSurface(CDxSurface* pcSurface, RECT* prc);   // 0x554680
    void Draw(IDirect3DDevice7* piDevice);   // 0x554b50
    // Places pcItem at *ppt (iAlign 1 = right-aligned, 2 = centred): queued on
    // layer iLayer if the item is layered, else batched straight away.
    void PlaceText(int iLayer, CDxTextItem* pcItem, DWORD dwColor, DWORD dwUnused,
                   POINT* ppt, bool bLinear, int iAlign);   // 0x5541e0
    DWORD CreateText(const char* pcText, int iFont, bool bLayered, int iWidth);   // 0x553e20
    // ID of the text item for pcText, made if there is none (placeholder name)
    DWORD FindText(const char* pcText, int iFont);   // 0x553c90
    // changes the string of item dwId and re-renders it
    void SetText(DWORD dwId, const char* pcText);   // 0x553f60
    // the part of prcCell that has ink; always from its top to its bottom
    void TrimGlyph(CDxSurface* pcSurface, RECT* prcCell, RECT* prcGlyph);   // 0x5549f0
    // shows iValue ("%d") in item dwId, then places it as PlaceText does
    void PlaceNumber(int iLayer, DWORD dwId, int iValue, DWORD dwColor, DWORD dwUnused,
                     POINT* ppt, bool bLinear, int iAlign);   // 0x554030
    // changes the string of item dwId (if pcText is given), then places it
    void PlaceText(int iLayer, DWORD dwId, const char* pcText, DWORD dwColor, DWORD dwUnused,
                   POINT* ppt, bool bLinear, int iAlign);   // 0x5540e0
    // draws pcText into rc on pcSurface (iAlign 1 = right, 2 = centred)
    void DrawAligned(CStr* pcText, CDxSurface* pcSurface, RECT rc, int iFont, bool bClear,
                     int iAlign);       // 0x5546c0
    // the same into *prc from the left; "." ends a text that is too long
    void DrawString(CStr* pcText, CDxSurface* pcSurface, RECT* prc, int iFont, bool bClear);   // 0x554780
    DWORD* GetInfo(DWORD dwId);          // 0x5534d0
    bool GetTextInfo(DWORD dwId, SDxTextInfo* psRetInfo);   // 0x553530
    void Measure(const char* pcText, int iFont, SIZE* pSize);   // 0x554480
    void Measure(const char* pcText, SDxFont* psFont, SIZE* pSize);   // 0x5544a0

    // a new item with a number of its own
    CDxTextItem* NewItem(int iFont)
    {
        CDxTextItem* pcItem = m_cFonts[iFont].m_cItems.AddNode()->GetItem();
        pcItem->m_dwId = s_dwNextId;
        s_dwNextId++;
        pcItem->SetFormat(32, 8);
        return pcItem;
    }
    // the item with ID dwId, or with the text pcText
    CDxTextNode* Find(DWORD dwId, const char* pcText = NULL)
    {
        for (unsigned int i = 0; i < m_cFonts.m_uCount; i++)
        {
            for (CDxTextNode* pcNode = m_cFonts[i].m_cItems.m_pcFirstNode;
                 pcNode != NULL; pcNode = pcNode->m_pcNext)
            {
                CDxTextItem* pcItem = pcNode->m_pcItem;
                if (dwId != 0 && pcItem->m_dwId == dwId)
                    return pcNode;
                if (pcText && pcItem->m_cText == pcText)
                    return pcNode;
            }
        }
        return NULL;
    }

    DWORD GetFontSurface(int iFont) { return m_cFonts[iFont].m_dwSurface; }

    static DWORD         s_dwNextId;     // 0x5df19c

    CLinkIDList<CGfxList> m_acBatches[2];   // +0x00 vertex batches by texture, one list per filter
    DWORD                m_dwUnk20;      // +0x20
    DWORD                m_dwUnk24;      // +0x24
    DWORD                m_dwUnk28;      // +0x28 a colour
    DWORD                m_dwUnk2c;      // +0x2c a colour
    CVarArray< CLinkIDList<SDxTextDraw> > m_cLayers;   // +0x30
    int                  m_iLayer;       // +0x44
    SDxTextTarget*       m_pTarget;      // +0x48
    CDxImageMgr*         m_pImageMgr;    // +0x4c
    CVarArray<SDxFont>   m_cFonts;       // +0x50
};

// DirectX error reporter, cdecl (between DxTrails.cpp and MyDialog.cpp).
void DxReportError(HRESULT hr, const char* pcMsg, const char* pcFile, int iLine);   // 0x565330
// Name of a DirectDraw/Direct3D error code, cdecl.
const char* DxErrorString(HRESULT hr);   // 0x564800

class CLogFile;

typedef HRESULT (WINAPI* PFN_DDENUMERATEEX)(LPDDENUMCALLBACKEXA, LPVOID, DWORD);
typedef HRESULT (WINAPI* PFN_DDCREATE)(GUID*, LPDIRECTDRAW*, IUnknown*);
typedef HRESULT (WINAPI* PFN_DDCREATEEX)(GUID*, LPVOID*, REFIID, IUnknown*);

// Late-bound ddraw.dll / dinput.dll entry points (0x5197b0-0x519a40 area).
class CDxDll
{
public:
    CDxDll()
    {
        m_bLoaded = false;
        m_pfnEnumerateEx = NULL;
        m_pfnCreate = NULL;
        m_pfnCreateEx = NULL;
        m_pfnInputCreate = NULL;
        m_iVersionMinor = 0;
        m_iVersionMajor = 0;
        m_hDDraw = LoadLibrary("ddraw.dll");
        m_hDInput = LoadLibrary("dinput.dll");
        Load();
    }
    ~CDxDll()
    {
        if (m_hDInput)
            FreeLibrary(m_hDInput);
        if (m_hDDraw)
            FreeLibrary(m_hDDraw);
    }
    bool Load();                             // 0x5197b0
    bool DetectVersion();                    // 0x519830

    PFN_DDENUMERATEEX m_pfnEnumerateEx;      // +0x00 DirectDrawEnumerateExA
    PFN_DDCREATE      m_pfnCreate;           // +0x04 DirectDrawCreate
    PFN_DDCREATEEX    m_pfnCreateEx;         // +0x08 DirectDrawCreateEx
    FARPROC           m_pfnInputCreate;      // +0x0c DirectInputCreateA
    bool              m_bLoaded;             // +0x10
    HMODULE           m_hDDraw;              // +0x14
    HMODULE           m_hDInput;             // +0x18
    int               m_iVersionMinor;       // +0x1c
    int               m_iVersionMajor;       // +0x20
};

// DirectDraw drivers found by DirectDrawEnumerateEx (callback 0x51bac0).
// Its compiler-generated destructor is 0x51a070.
struct CDxDriverList
{
    unsigned int m_uCount;                   // +0x000
    GUID         m_aGuids[8];                // +0x004 (zero GUID = primary driver)
    CStr         m_acNames[8];               // +0x084
    CStr         m_acDescs[8];               // +0x0e4
};

// Display modes found by EnumDisplayModes (callback 0x51bb50).
struct CDxModeList
{
    unsigned int   m_uCount;                 // +0x0000
    DDSURFACEDESC2 m_aModes[50];             // +0x0004
    void SetMax(int iWidth, int iHeight)
    {
        SIZE& rsMax = m_sMax;
        rsMax.cx = iWidth;
        rsMax.cy = iHeight;
    }
    SIZE           m_sMax;                   // +0x183c the largest mode taken
    DWORD          m_dwFlags;                // +0x1844 the depths the device draws in (DDBD_)
    DWORD          m_dwZDepths;              // +0x1848 and those of its Z-buffers
};

// The Direct3D devices of the driver. Placeholder layout.
class CDx3DDeviceList
{
public:
    D3DDEVICEDESC7* GetCurrent() { return &m_asDevices[m_iCurrent]; }

    unsigned int   m_uCount;             // +0x00
    int            m_iCurrent;           // +0x04 the last one with hardware behind it
    D3DDEVICEDESC7 m_asDevices[5];       // +0x08
};

// Bytes of one kind of video memory.
struct SDxMemory
{
    DWORD m_dwTotal;
    DWORD m_dwFree;
};

class CDx7Api
{
public:
    CDx7Api();                           // 0x519b20
    virtual ~CDx7Api();                  // 0x51a0e0 (deleting dtor 0x51a050)
    virtual void Shutdown();             // 0x51a370
    virtual void DestroySurfaces();      // 0x51a3e0
    virtual void ResetSurfaces();        // 0x51a3f0
    virtual void Init();                 // 0x51c010

    bool Setup(int* piMajor, int* piMinor);   // 0x51a440

    // load the DirectX DLLs on first use; a missing DLL or entry point is fatal
    bool CheckDll()
    {
        if (!m_pDll->m_bLoaded)
        {
            m_pDll->Load();
            if (!m_pDll->m_hDDraw)
            {
                ::MessageBox(NULL, "Unable to load DirectX DLL [ddraw.dll]", "Fatal Error", MB_OK);
                return false;
            }
            if (!m_pDll->m_bLoaded)
            {
                ::MessageBox(NULL, "Unable to locate valid Entry Points in [ddraw.dll]", "Fatal Error", MB_OK);
                return false;
            }
        }
        return true;
    }
    void EnumDrivers();
    void EnumModes();                    // 0x51a7e0
    void FillDeviceCombo(HWND hCombo, int iSel);        // 0x51a640
    void FillModeCombo(HWND hCombo, CStr* pcSel);       // 0x51a830
    void ReadMemory();                   // 0x51b810
    void TestCaps(IDirect3DDevice7* piDevice);   // 0x51bbd0 sets g_cDxSettings
    bool InitDevice(HWND hWnd, int iDevice, int iCoopLevel); // 0x51a9f0 (1 normal, 2 exclusive)
    void SetMode(int iMode);             // 0x51b790
    void SetDisplayMode(DDSURFACEDESC2* pMode);   // 0x51b400
    int  PageFlip(bool bWait);           // 0x51ba30
    void Clear();                        // 0x51c180
    void SelectImage(const char* pcFile);  // 0x51c1c0
    void SetCamera(class CFrame* pcFrame, DWORD dwTime);   // 0x51c1e0
    bool IsActive() { return m_bActive; }
    unsigned int GetWidth() { return m_uWidth; }
    int GetDriverCount() { return m_cDrivers.m_uCount; }
    const char* GetDriverName() { return m_cDrivers.m_acNames[m_iDriver].Str(); }
    const char* GetDriverDesc() { return m_cDrivers.m_acDescs[m_iDriver].Str(); }
    unsigned int GetHeight() { return m_uHeight; }
    float GetViewDist() { return m_c3DSurface.m_fViewDist; }
    bool IsInit() { return m_piDD != NULL; }     // (original name)
    IDirectDraw7* GetDD() { return m_piDD; }
    IDirect3D7* GetD3D() { return m_c3DSurface.m_piD3D; }
    IDirect3DDevice7* GetDev() { return m_c3DSurface.m_pDevice; }
    CDxSurface* GetTarget() { return m_c3DSurface.m_pTarget; }
    CDxTextMgr* GetTextMgr() { return m_pTextMgr; }

    HWND           m_hWnd;                   // +0x004
    CLogFile*      m_pLog;                   // +0x008
    IDirectDraw7*  m_piDD;                   // +0x00c
    CDxSurface     m_cPrimary;               // +0x010
    CDx3DSurface   m_c3DSurface;             // +0x178 (0x1e0 bytes)
    CDxDriverList  m_cDrivers;               // +0x358
    CDxModeList    m_cModes;                 // +0x49c filled by EnumModes
    CDx3DDeviceList m_c3DDevices;            // +0x1ce8
    SRect          m_rcClip;                 // +0x218c cursor clip in exclusive mode
    int            m_iDriver;                // +0x219c index into m_cDrivers
    int            m_iModeSel;               // +0x21a0 the mode's line in the combo box
    DDCAPS         m_sHalCaps;               // +0x21a4
    DDCAPS         m_sHelCaps;               // +0x2320
    bool           m_b3DCaps;                // +0x249c the driver can do 3D
    SDxMemory      m_sTexMemory;             // +0x24a0 as it was after start
    SDxMemory      m_sZMemory;               // +0x24a8
    SDxMemory      m_sVideoMemory;           // +0x24b0
    SDxMemory      m_sAlphaMemory;           // +0x24b8
    bool           m_bUnk24c0;               // +0x24c0
    WORD           m_wOldFpuControl;         // +0x24c2 put back at the end
    bool           m_bFpuSet;                // +0x24c4
    bool           m_bActive;                // +0x24c5
    unsigned int   m_uWidth;                 // +0x24c8 display width
    unsigned int   m_uHeight;                // +0x24cc display height
    DWORD          m_dwPitch;                // +0x24d0 bytes per row
    unsigned int   m_uBitCount;              // +0x24d4 display bits per pixel
    DWORD          m_uBytesPerPixel;         // +0x24d8
    POINT          m_ptCenter;               // +0x24dc the middle of the picture
    bool           m_bCenter;                // +0x24e4 it was set, and nothing is made yet
    // +0x24e8: the part the game hands out as its view (the scene's
    // GetViewTarget returns its address). Placeholder.
    struct SView
    {
        SView()
        {
            m_dwTime = 0;
            m_bUnkB0 = true;
            m_bUnkB1 = true;
        }
        CMatrix* GetMatrix() { return m_cFrame.GetMatrix(); }
        void SetViewDist(float fDist) { m_fUnk98 = fDist; }
        void SetNearZ(float fNear) { m_fNearZ = fNear; }
        void SetCenter(int iX, int iY)
        {
            m_iCenterX = iX;
            m_iCenterY = iY;
        }
        void SetTime(DWORD dwTime)
        {
            if (m_dwTime)
            {
                DWORD dwLast = m_dwTime;
                m_dwTime = dwTime;
                m_dwElapsed = dwTime - dwLast;
            }
            else
            {
                m_dwElapsed = 0;
                m_dwTime = dwTime;
            }
        }

        DWORD m_dwTime;                 // +0x00 of the frame
        DWORD m_dwElapsed;              // +0x04 since the one before
        D3DVECTOR m_vPos;               // +0x08 of the camera
        CModelFrame m_cFrame;           // +0x14 its axes
        float m_fUnk98;                 // +0x98 0 while there is nothing to draw
        float m_fMinCos;                // +0x9c of the widest angle that can be seen
        float m_fNearZ;                 // +0xa0 nothing nearer is drawn
        BYTE  m_abUnkA4[4];
        int   m_iCenterX;               // +0xa8 the middle of the picture
        int   m_iCenterY;               // +0xac
        bool  m_bUnkB0;
        bool  m_bUnkB1;
    } m_cView;                          // +0x24e8
    SView* GetView() { return &m_cView; }
    int            m_iMode;                  // +0x259c (2 = fullscreen?)
    CDxDll*        m_pDll;                   // +0x25a0
    class CDxObjMgr* GetObjMgr() { return m_pcObjMgr; }
    class CDxObjMgr* m_pcObjMgr;             // +0x25a4 handed to the explosion handler (+0x20)
    class CDxMeshMgr* GetMeshMgr() { return m_pcMeshMgr; }
    class CDxMeshMgr* m_pcMeshMgr;           // +0x25a8
    class CDxLightMgr* m_pcLightMgr;         // +0x25ac
    class CDxMatMgr* m_pcMatMgr;             // +0x25b0
    class CDxCamMgr* m_pcCamMgr;             // +0x25b4
    CDxImageMgr* GetImageMgr() { return m_pImageMgr; }
    CDxImageMgr*   m_pImageMgr;              // +0x25b8
    CDxTextMgr*    m_pTextMgr;               // +0x25bc
    CDxFVFGroupMgr m_cQuadBlocks;            // +0x25c0
    class CGfxSfxMgr* m_pcSfxMgr;            // +0x2658 handed to the explosion handler
    class CDxGamma* m_pcGamma;               // +0x265c
};

// Logs a formatted line through pApi's logger as "Log: %s" (0x51ba70).
void DxLog(CDx7Api* pApi, const char* pcFormat, ...);

extern CDx7Api* g_pDx7Api;               // 0x6077b0
// Global display settings (placeholder names). The flag bits are set from the
// device caps at 0x51bf28; only bit 1 (allows option 4) has a known use.
struct SDxSettings
{
    SDxSettings()
    {
        memset(this, 0, sizeof(*this));
        SetDefaults();
    }
    void SetDefaults()
    {
        m_dwUnk08 = 0;
        m_bFlag2 = 0;
        m_bFlag3 = 1;
        m_uMaxAlphaBits = 8;
        m_dwTexWidth = 512;
        m_dwTexHeight = 512;
        m_bFlag6 = 1;
        m_bFlag8 = 1;
    }

    union
    {
        DWORD m_dwFlags;                 // +0x00
        struct
        {
            DWORD m_bFlag0 : 1;
            DWORD m_bOption4 : 1;        // allows CAoAGfx option 4
            DWORD m_bFlag2 : 1;
            DWORD m_bFlag3 : 1;
            DWORD m_bFlag4 : 1;
            DWORD m_bFlag5 : 1;
            DWORD m_bFlag6 : 1;
            DWORD m_bFlag7 : 1;
            DWORD m_bFlag8 : 1;
        };
    };
    unsigned int m_uMaxAlphaBits;        // +0x04 most alpha bits a texture format may have
    DWORD m_dwUnk08;                     // +0x08
    DWORD m_dwTexWidth;                  // +0x0c default texture size
    DWORD m_dwTexHeight;                 // +0x10
};

// at 0x6077b8; static init 0x519760 (no atexit dtor)
extern SDxSettings g_cDxSettings;

#endif
