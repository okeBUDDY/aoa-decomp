// Direct3D 7 wrapper (DirectXCode\Dx7Api.cpp, 0x519000-0x51C000).
#ifndef DX7API_HPP
#define DX7API_HPP

#include "Dx3DSurface.hpp"
#include "DxFVF.hpp"
#include "DxSurface.hpp"
#include "DxTextInfo.hpp"
#include "GfxMatrix.hpp"
#include "IndexList.hpp"
#include "LinkList.hpp"
#include "PtrDList.hpp"
#if AOA_VERSION >= AOA_2_9_2
#include "RefPtr.hpp"
#endif
#include "Str.hpp"
#include "VarArray.hpp"

#define TEXT_SIZE_UNUSED 0x10u  // an argument PlaceText does not look at
#define FONT_GLYPHS 255u
#define SAFE_ALPHA_BITS 8u  // until the device was asked
#define SAFE_MAX_TEXTURE 512, 512
#define MAX_DRIVERS 8
#define MAX_MODES 50
#define MAX_DEVICES 5

class CDxImageMgr;  // DxImageMgr.cpp
// iFlags of CDxImageMgr::Alloc and CDxTexView::Resize
#define ALLOC_NEW_TEXTURE 1u  // a texture of its own, not room in another

struct SDxFVFLook;  // these three: DxFVFGroupMgr.hpp
struct SDxFVFItem;
class IDxFVFSource;  // DxQuad.hpp
class CMatrix;

// The vertex lists that many small sources share (DxFVFGroupMgr.cpp).
class CDxFVFGroupMgr  // 0x98 bytes
#if AOA_VERSION >= AOA_2_9_2
    : public CRefCounted  // 0xA0 there
#endif
{
 public:
  CDxFVFGroupMgr();  // 0x52E290
#if AOA_VERSION >= AOA_2_9_2
  virtual ~CDxFVFGroupMgr();  // 0x56F150
#else
  ~CDxFVFGroupMgr();  // 0x52E3A0
#endif
  // makes room for pcSource and returns the number of its block
  unsigned int Add(const SDxFVFLook& rsLook, int iUnused,
                   IDxFVFSource* pcSource);  // 0x52E550
  // frees block uBlock, if it is pcSource's or pcSource is NULL
  void Remove(unsigned int uBlock, IDxFVFSource* pcSource);  // 0x52E8F0
  // groups of blocks that are drawn with the same frame
  unsigned int AddGroup();                                     // 0x52EAB0
  void RemoveGroup(unsigned int uGroup);                       // 0x52EAD0
  void SetGroupFrame(unsigned int uGroup, CMatrix* pcMatrix);  // 0x52EBF0
  void UpdateAndRender(IDirect3DDevice7* piDevice);            // 0x52EC20

 private:
#if AOA_VERSION >= AOA_2_9_2
  // bAdd is always true and never read
  SDxFVFLook* GetLook(const SDxFVFLook& rsLook, bool bAdd);  // 2.9.2: 0x56F300
  unsigned int GetItem(DWORD dwFVF, bool bAdd);              // 2.9.2: 0x56F530
#else
  SDxFVFLook* GetLook(const SDxFVFLook& rsLook);
  unsigned int GetItem(DWORD dwFVF);
#endif
  void Draw(unsigned int uLook, SDxFVFItem* psItem, WORD wFirstVertex,
            WORD wVertices, WORD wFirstIndex, WORD wIndices);  // 0x52EED0

  DWORD m_dwUnused;                 // +0x00
  CIndexList<SDxFVFItem> m_cItems;  // +0x04 one for each vertex format
  CIndexList<SDxFVFLook> m_cLooks;  // +0x34
  CIndexList<CMatrix> m_cGroups;    // +0x64 the frames
  int m_iGroup;                     // +0x94 whose frame is set
};
#if AOA_VERSION >= AOA_2_9_2
typedef CRefPtr<CDxFVFGroupMgr> CDxFVFGroupMgrPtr;
#endif
struct CDxTex;
class CDxTextMgr;  // DxTextMgr.cpp

class CDataHandler;
struct SDxImageInfo;

// Loads images and keeps the textures and surfaces made of them (original:
// D:\dv\aoa\src\DirectXCode\DxImageMgr.cpp). The function names in the log
// texts and asserts are the original's.
// VTABLE: AOA_2_8_0 0x59F3B0
class CDxImageMgr  // 0x88 bytes
{
 public:
  CDxImageMgr();           // 0x533080
  virtual ~CDxImageMgr();  // 0x5331B0
  // makes a texture the current one of stage 0, by handle or else by name;
  // the third argument is unused
  virtual bool SetCurrentTexture(DWORD dwHandle, const char* pcName,
                                 int iUnused);  // slot 1 0x534940
  // loads a picture into a surface like piLike; returns its number, also
  // when it was there already unless bReload
  virtual DWORD LoadPlainImage(
      const char* pcFile, bool bReload,
      IDirectDrawSurface7* piCompatibleSurface);  // slot 2 0x5347D0
  virtual DWORD LoadPicture(const char* pcFile, bool bReload, bool bSystem,
                            bool b3DDevice);  // slot 3 0x534700 its number
  // loads a picture as a texture and returns its handle
  virtual DWORD Load(const char* pcFile, bool bReload, bool bSystem,
                     bool b3DDevice);  // slot 4 0x5345B0
  virtual CDxSurface* GetTextureSurface(DWORD dwHandle,
                                        const char* pcName);  // slot 5 0x5349A0
#if AOA_VERSION >= AOA_2_9_2
  virtual int MustNotCall(DWORD, const char*);
#else
  virtual int MustNotCall();  // slot 6 0x5349C0 not to be called
#endif
  virtual void ForgetCurrent();  // slot 7 0x5349F0

  // the surface with that number, or else with that name
  CLinkIDNode<CDxSurface, unsigned int>* FindSurface(
      DWORD dwId, const char* pcName);  // 0x410A90
  CDxSurface* GetSurface(DWORD dwId, const char* pcName) {
    CLinkIDNode<CDxSurface, unsigned int>* pcNode = FindSurface(dwId, pcName);
    return pcNode ? pcNode->GetItem() : NULL;
  }
  // room for a texture of that size and depth
  struct SDxFrameUse* AddTex(class CDxTexView* pcTexView, int cx, int cy,
                             int iBits, bool bNew);  // 0x5333F0
  // a new texture like a surface
  CDxTex* AllocCompatibleTexture(int cx, int cy,
                                 IDirectDrawSurface7* piLike);  // 0x533740
  // the same like the surface of the texts
  CDxTex* AllocTextCompatibleTexture(int cx, int cy);  // 0x533790
  // the texture with that name, made of the picture at pcData if there is one
  CDxTex* LoadTexture(const char* pcName, const char* pcData, bool bSystem,
                      bool b3DDevice);     // 0x533880
  CDxTex* AddTexture();                    // 0x533A60 with a name of its own
  CDxTex* AddTexture(const char* szName);  // 0x533AF0
  // finds or makes room for pcView at the given size; iFlags: ALLOC_..
  struct SDxFrameUse* Alloc(class CDxTexView* pcView, int cx, int cy,
                            int iFlags);  // 0x533CF0
  void RemoveTexture(CDxTex* pcTex);      // 0x533DB0
  void RemoveTextures();                  // all of them
  void Select(const char* szFilename);    // 0x533F00 opens an image archive
  // the picture pcName, read from an archive if needed; NULL without one
  SDxImageInfo* GetImageInfo(const char* pcName);  // 0x5340D0
  // makes pcFrame the texture of stage dwStage
  void Bind(CDxTex* pcFrame, DWORD dwStage);  // 0x534230
  void UnbindAll();  // 0x534390 no texture any more; before the windows draw
  void Restore();    // 0x534520
  void SetTextSurface(DWORD dwNumber) { m_dwTextSurface = dwNumber; }
  void ClearStages() { m_cStages.Fill(0u); }
  void Unbind(CDxTex* pcTex);  // 0x534580 pcTex is going away
  // the texture with that handle, or else with that name (original: GetTexture)
  CDxTex* GetTexture(DWORD dwHandle, const char* pcName);  // 0x534A10

  static unsigned int s_uNextTexture;  // 0x607840 for names

  CVarArray<CDxTex*> m_cTexList;  // +0x04 by handle, 0 is none (original name)
  CVarArray<unsigned int> m_cFreeTextures;            // +0x18 handles
  CLinkIDList<CDxSurface, unsigned int> m_cSurfaces;  // +0x2C
  CLinkIDList<CDataHandler, CStr> m_cArchives;        // +0x3C
  CLinkIDList<SDxImageInfo, CStr> m_cImages;          // +0x4C
  CLinkIDNode<CDxSurface, unsigned int>*
      m_pcCurSurface;            // +0x5C the last one used
  CVarArray<CDxTex*> m_cStages;  // +0x60 the texture of each stage
  bool m_bBound;          // +0x74 a texture was set, and the states below
  DWORD m_dwColorOp;      // +0x78
  DWORD m_dwColorArg1;    // +0x7C
  DWORD m_dwColorArg2;    // +0x80
  DWORD m_dwTextSurface;  // +0x84 number of the surface of the texts
};

// One glyph of a font (0x18 bytes).
class CDxTexView;

// A size or position in cells (the block names come from DxTex.cpp's asserts).
struct SDxCells {
  int cx;
  int cy;
  void Set(int iX, int iY) {
    cx = iX;
    cy = iY;
  }
  bool operator<=(const SDxCells& r) const { return cx <= r.cx && cy <= r.cy; }
};

struct SDxGlyph {
  SRect m_rc;        // +0x00 its place in the font's picture
  SDxCells m_sSize;  // +0x10
};

// The largest texture the device can do.
struct SDxTexSize {
  long lx;
  long ly;
  void Set(long lX, long lY) {
    lx = lX;
    ly = lY;
  }
  bool IsSmaller(DWORD dwSize) const {
    return (DWORD)lx < dwSize || (DWORD)ly < dwSize;
  }
};

// A block of a frame's image (CDxTex::m_cUses and m_cFree): a cell
// rectangle, and once used, the texture using it. Field names from the asserts
// where known.
struct SDxFrameUse {
#if AOA_VERSION >= AOA_2_9_2
  SDxFrameUse(unsigned int uNewId) : uId(uNewId), pcFrame(NULL) {
#else
  SDxFrameUse(unsigned int uNewId) : uId(uNewId) {
#endif
    pcTex = NULL;
    iCellSize = 0;
    iRefs = 1;
  }
  unsigned int GetId() const { return uId; }
  int GetRefs() const { return iRefs; }
  const SRect& GetArea() const { return rcArea; }

  unsigned int uId;  // +0x00 frame ID
#if AOA_VERSION >= AOA_2_9_2
  CStr cOwnerName;  // 2.9.2: +0x04 for whom the block was taken
#endif
  SDxCells cBlockPos;   // +0x04
  SDxCells cBlockSize;  // +0x0C
  SDxCells cPixelSize;  // +0x14 the requested size in pixels
  CDxTexView* pcTex;    // +0x1C the texture using the block
#if AOA_VERSION >= AOA_2_9_2
  CDxTex* pcFrame;  // 2.9.2: +0x2C the one that the block is in
#endif
  int iCellSize;  // +0x20 pixels per cell
  CStr cName;     // +0x24 the texture's name
  SRect rcArea;   // +0x30 pixels used
  int iRefs;      // +0x40 uses left
};

// A request for a block (CDxTex::AllocBlock).
struct SDxBlockReq {
  unsigned int uId;     // +0x00 the free block to take it from
  float fFit;           // +0x04 fFitX * fFitY
  float fFitX;          // +0x08 block width / requested width
  float fFitY;          // +0x0C
  SDxCells cBlockSize;  // +0x10
  SDxCells cPixelSize;  // +0x18

  SDxBlockReq() { Reset(); }
  void Reset() {
    uId = 0u;
    fFit = 0;
    fFitX = 0;
    fFitY = 0;
  }
};

// Only the kind is known.
#define TEX_KIND_BUMP_MAP 1  // du/dv
struct SDxTexKind {
  DWORD m_adwUnused[3];  // +0x00
  int m_iKind;           // +0x0C TEX_KIND_..
};

// A texture's entry for one frame (the item of CDxTexView::m_cFrames).
struct SDxTexFrameRef {
  SDxTexFrameRef() {
    m_pcFrame = NULL;
    m_uId = 0u;
  }

  CDxTex* m_pcFrame;   // +0x00
  unsigned int m_uId;  // +0x04
  SRect m_rc;          // +0x08 source rectangle in the frame
};

// A texture with frames (DxTex.cpp, ctor 0x54E3F0, 0x58 bytes).
// VTABLE: AOA_2_8_0 0x59F57C
class CDxTexView {
 public:
  CDxTexView();  // 0x54E3F0
  virtual ~CDxTexView();
  // the current frame got block psUse of pcFrame
  virtual void OnFrameAlloc(CDxTex* pcFrame, SDxFrameUse* psUse) {}  // slot 1
  virtual void OnFrameMade(CDxTex* pcFrame) {}                       // slot 2
  virtual void OnRestore() {}  // slot 3 0x403850
  // makes the picture pcFile the texture; its block, or NULL
  virtual SDxFrameUse* SetTexture(const char* pcFile,
                                  bool bTiled);  // slot 4 0x54E9C0

  // frame by ID, 0 = the current one
  CDxTex* GetFrame(unsigned int uId);  // 0x54E800
  CDxTex* GetTexRef() { return GetFrame(0u); }
  DWORD GetTexID();
  const char* GetTexName();
  DWORD GetBlockID() { return m_dwCurFrame; }
  // source rectangle of frame dwId, 0 = the current one
  SRect* GetFrameRect(DWORD dwId);  // 0x54ECE0
  // makes frame dwId (0 = the current one) the stage 0 texture and binds
  // the handles in m_cHandles to stages 1 and up; always true
  bool Select(DWORD dwId);  // 0x54E6F0
  // resizes the texture area to cx by cy (iFlags: ALLOC_..); the block it got,
  // if any
  SDxFrameUse* Resize(int cx, int cy, int iFlags);  // 0x54EEB0
  // whole-texture rectangle of frame dwId, 0 = the current one
  SRect* GetTextureRect(DWORD dwId);  // 0x54ED40

  void SetSize(DWORD dwWidth, DWORD dwHeight) {
    m_cSize.Set(dwWidth, dwHeight);
  }
  void SetBits(unsigned int uBitCount, unsigned int uAlphaBits) {
    m_uBitCount = uBitCount;
    m_uAlphaBits = uAlphaBits;
  }
  // sets the pixel format: uBitCount 0 takes the primary surface's while the
  // API is active; 32-bit formats always get 8 alpha bits
  void SetFormat(unsigned int uBitCount, unsigned int uAlphaBits);  // 0x54E840
  // draws on pcSurface and takes its pixel format
  void SetSurface(CDxSurface* pcSurface);  // 0x54E880
  // whether pcSurface has this texture's format, size and kind
  bool IsCompatible(CDxSurface* pcSurface);  // 0x54E8D0

  // deletes the frames with handle dwHandle (0: all), detaching them from
  // their frame first when bDetach; clears slot 0
#if AOA_VERSION >= AOA_2_9_2
  // adds the IDs of its blocks to rcIds
  void GetFrameIds(CVarArray<unsigned int>& rcIds);  // 2.9.2: 0x562DC0
#endif
  void RemoveFrames(DWORD dwHandle, bool bDetach);  // 0x54EE40
  // adds frame psDesc->m_dwId of pFrame unless it is there
  void AddFrame(CDxTex* pFrame, SDxFrameUse* psDesc);  // 0x54EDA0
  // stores dwHandle in m_cHandles if there is such a slot
  void SetSlot(unsigned int uSlot, DWORD dwHandle);  // 0x54E6D0

  unsigned int m_uBitCount;     // +0x04 bits per pixel
  unsigned int m_uAlphaBits;    // +0x08 alpha bits per pixel
  bool m_b3DDevice;             // +0x0C wants a DDSCAPS_3DDEVICE surface
  SDxTexSize m_cSize;           // +0x10 0 = any
  CDxSurface* m_pcSurface;      // +0x18 surface the texture draws on
  CStr m_cName;                 // +0x1C
  DWORD m_dwKind;               // +0x28 DXPAGE_..
  CVarArray<DWORD> m_cHandles;  // +0x2C simple copy, sized to 4 and zeroed
  CLinkIDList<SDxTexFrameRef> m_cFrames;  // +0x40 frames by ID
  DWORD m_dwCurFrame;                     // +0x50 ID of the current frame
  CDxImageMgr* m_pcMgr;  // +0x54 loads the frames of m_cHandles
};

// A frame of a texture (DxTex.cpp).
struct CDxTex {
  CDxTex();   // 0x54EF80
  ~CDxTex();  // 0x54EFC0
  // a surface for it with that format
  bool AllocTexture(int lWidth, int lHeight, int iBits, int iAlphaBits,
                    bool bSystem, bool b3DDevice, bool bBackup);  // 0x54FB20
  // a surface for it like piLike
  bool AllocCompatibleTexture(int lWidth, int lHeight,
                              IDirectDrawSurface7* piLike,
                              int iUnused);  // 0x54FF70
  // fills it with a picture
  SDxFrameUse* CreateContentFromRawData(const char* szRawData, int iWidth,
                                        int iHeight, int iBits, bool bSystem,
                                        bool b3DDevice,
                                        CDxTexView* pcTex);  // 0x550300
  // makes the surface a du/dv bump map of the picture, or the picture again
  void SetBumpMap(bool bBumpMap);  // 0x550780
  void Restore();                  // 0x550F20
  bool HasName(const char* pcName) { return m_cName.Compare(pcName, false); }
  const char* GetName() const { return m_cName.Str(); }
  DWORD GetTextureID() const { return m_dwHandle; }
  // binds this frame to texture stage dwStage (DxTex.cpp)
  void Select(DWORD dwStage);
#if AOA_VERSION < AOA_2_9_2
  bool IsUsedBy(const unsigned int& ruId) { return m_cUses.Find(ruId) != NULL; }
#endif
  // drops texture dwId's use of this frame
  // false when texture dwId does not use the frame; frees the frame on its
  // last use, removing it from the texture first when bRemove
  bool Release(DWORD dwId, bool bRemove);  // 0x54F640
  void Free();                      // 0x54F1E0 its uses, blocks and surface
  void FindFreeBlocks();            // 0x550950
  void SetMgr(CDxImageMgr* pcMgr);  // 0x54F3B0 once only
  // names the frame; its surface gets "Texture_<name>"
  void SetName(const char* pcName);  // 0x54F420
  // texture pcTex stopped using this frame
  void Detach(class CDxTexView* pcTex, DWORD dwHandle,
              bool bRemove);  // 0x54F4C0

#if AOA_VERSION >= AOA_2_9_2
  // the block with that number, in use or free
  SDxFrameUse* GetBlock(DWORD dwId) {
    CLinkIDNode<SDxFrameUse, unsigned int>* pcNode = m_cUses.Find(dwId);
    if (pcNode && pcNode->m_pcItem) return pcNode->m_pcItem;
    pcNode = m_cFree.Find(dwId);
    if (pcNode) return pcNode->m_pcItem;
    return NULL;
  }
#endif
  // whether a w by h pixel request fits block dwId (in use or free) with at
  // most iSlack cells to spare each way
  bool Fits(DWORD dwId, int iWidth, int iHeight, int iSlack);  // 0x54F990
  // the first free block an iWidth by iHeight pixel image fits in
  bool FindBlock(int iWidth, int iHeight,
                 SDxBlockReq* psReq);  // 0x54F880
  // takes a block of free block sReqBlock.uId for pcTex
#if AOA_VERSION >= AOA_2_9_2
  SDxFrameUse* AllocBlock(CDxTexView* pcTex, const SDxBlockReq& sReqBlock,
                          const char* pcOwnerName = NULL);  // 2.9.2: 0x563290
#else
  SDxFrameUse* AllocBlock(CDxTexView* pcTex,
                          const SDxBlockReq& sReqBlock);  // 0x54F710
#endif
  // the block in use by the texture named rcName
  SDxFrameUse* FindUse(const CStr& rcName);  // 0x550F60
  // texture pcTex takes another use of block dwId; the new use count
  int AddUse(class CDxTexView* pcTex, DWORD dwId);  // 0x54F830
  // a block for an iWidth by iHeight image, not tied to a texture; the
  // third argument is unused
#if AOA_VERSION >= AOA_2_9_2
  SDxFrameUse* Alloc(int iWidth, int iHeight, int iUnused,
                     const char* pcOwnerName = NULL);  // 2.9.2: 0x563570
#else
  SDxFrameUse* Alloc(int iWidth, int iHeight, int iUnused);  // 0x54FA50
#endif
#if AOA_VERSION >= AOA_2_9_2
  // loads a picture into a block of its own (original name); without
  // pcOwnerName the block gets the picture's name
  SDxFrameUse* LoadSubImage(const char* pcFile,
                            const char* pcOwnerName);  // 2.9.2: 0x563C10
#endif
  // deletes block dwId whatever its use count
  void FreeUse(DWORD dwId);  // 0x54FAB0
  // block dwId in use, or NULL
  SDxFrameUse* GetUse(DWORD dwId);  // 0x54FAF0

  DWORD m_dwHandle;                  // +0x00
  CStr m_cName;                      // +0x04
  int m_iCellSize;                   // +0x10 pixels per cell
  CLinkIDList<SDxFrameUse> m_cUses;  // +0x14 by texture ID
  CLinkIDList<SDxFrameUse> m_cFree;  // +0x24 unused blocks
  CDxImageMgr* m_pcMgr;              // +0x34 the manager that loaded it
  SDxTexKind* m_psKind;              // +0x38
  CDxSurface* m_pcSurface;           // +0x3C the frame's surface
  bool m_bBumpMap;                   // +0x40 the surface is a du/dv bump map

  // two levels: the exe calls CDxSurface::GetSize from AddDummy
  CSize GetSurfSize() {
    return m_pcSurface != NULL ? m_pcSurface->GetSize() : CSize(0, 0);
  }
  CSize GetSize() { return GetSurfSize(); }
};

inline DWORD CDxTexView::GetTexID() { return GetFrame(0u)->m_dwHandle; }
inline const char* CDxTexView::GetTexName() {
  return GetFrame(0u)->m_cName.Str();
}

// A text string the manager keeps on a surface.
// VTABLE: AOA_2_8_0 0x59F614
class CDxTextItem : public CDxTexView {
 public:
  CDxTextItem();  // 0x5530B0
  virtual void OnFrameMade(
      CDxTex* pcFrame);  // slot 2 0x5531D0 clears the frame

  CStr m_cText;         // +0x58 the string shown
  CSize m_size;         // +0x64 measured size of m_cText, returned by
                        // CDxTextMgr::GetTextSize
  int m_iFont;          // +0x6C index into CDxTextMgr::m_cFonts
  SFVFUV m_sMinUV;      // +0x70 its corners in the texture
  SFVFUV m_sMaxUV;      // +0x78
  unsigned int m_dwId;  // +0x80
  int m_iNumber;        // +0x84 the value shown by PlaceNumber
  // +0x88 made by CreateText for one user, who may change it; FindText hands
  // out the others to all who ask for the same text
  BYTE m_bPrivate;
  bool m_bLayered;  // +0x89 drawn from the layer lists, not batched at once
  BYTE m_abPadding[2];
  int m_iRefs;  // +0x8C
};

// How a text is drawn, and the index of its list of batches.
#define TEXT_FILTER_POINT 0
#define TEXT_FILTER_LINEAR 1
#define TEXT_FILTERS 2

// One string placed on a layer for drawing.
struct SDxTextDraw {
  DWORD m_dwTextId;  // +0x00 the CDxTextItem's m_dwId
  DWORD m_dwColor;   // +0x04
  SRect m_rc;        // +0x08 screen rectangle
  int m_iFilter;     // +0x18 one of TEXT_FILTER_..
};

typedef CLinkIDNode<CDxTextItem, unsigned int> CDxTextNode;

// The fonts of CDxTextMgr, by the names that it gives them
#define DXFONT_BANK_GOTHIC 0
#define DXFONT_LCD 1
#define DXFONT_SMALL 2
#define DXFONT_SMALLEST 3
#define DXFONT_LARGE_SANS 4
#define DXFONT_MEDIUM_SANS 5
#define DXFONT_RUSSELL_SQUARE 6
#define DXFONT_LUCINDA 7

// iCoopLevel of CDx7Api::InitDevice; the names are those of the log's lines
#define GFXMODE_NONE 0
#define GFXMODE_NORMAL 1     // in a window
#define GFXMODE_EXCLUSIVE 2  // the whole screen

// What a texture page holds; pictures share only pages of their own kind (no
// name in the exe)
#define DXPAGE_PICTURE 0u  // whole pictures and the rest
#define DXPAGE_TEXT 1u
#define DXPAGE_SMALL_SKIN 3u   // of models, below SMALL_SKIN_SIZE
#define DXPAGE_MEDIUM_SKIN 4u  // below MEDIUM_SKIN_SIZE

// Where a text lies: iAlign of CDxTextMgr::PlaceText, CDxWinText::SetAlign
#define DXTEXT_LEFT 0   // it begins at the point
#define DXTEXT_RIGHT 1  // it ends there
#define DXTEXT_CENTER 2

// A font (0x48 bytes): glyph metrics and the strings drawn with it. The
// member layout follows its destructor (0x556090): two CStrs, a glyph array
// (CVarArray Remove 0x555F70) and a CLinkIDList (LinkList.hpp asserts).
struct SDxFont {
  SDxFont()  // 0x555EC0
  {
    m_dwSurface = 0u;
    m_cGlyphs.SetSimpleCopy(true);
    m_cGlyphs.SetSize(FONT_GLYPHS);
#if AOA_VERSION >= AOA_2_8_2
    SetSpacing(0);
  }
  void SetSpacing(int iSpacing) {
    m_iSpacing = iSpacing;
#else
    m_iSpacing = 0;
#endif
    m_dwUnusedSpacing = 0u;
  }
  CStr m_cFile;                       // +0x00 its picture
  CStr m_cName;                       // +0x0C
  DWORD m_dwSurface;                  // +0x18 number of the picture's surface
  int m_iSpacing;                     // +0x1C gap between glyphs
  DWORD m_dwUnusedSpacing;            // +0x20
  CVarArray<SDxGlyph> m_cGlyphs;      // +0x24 255 glyphs
  CLinkIDList<CDxTextItem> m_cItems;  // +0x38
};

class CDxTextMgr {
 public:
  CDxTextMgr();   // 0x5531F0
  ~CDxTextMgr();  // 0x5533F0 (empty, kept out of line)
  void SetTargets(CDx3DSurface* pTarget, CDxImageMgr* pImageMgr);  // 0x5535F0
  void RestoreSurfaces();                                          // 0x553C10
  void RenderText(CDxTextItem* pcItem, bool bResize);              // 0x554540
  void RemoveText(DWORD dwId);                                     // 0x5543E0
  void SetLayer(int iLayer);                                       // 0x5534A0
  int AddLayer();  // 0x5534C0 returns its number
  void ClearTextSurface(CDxSurface* pcSurface, SRect* prc);  // 0x554680
  void Draw(IDirect3DDevice7* piDevice);                     // 0x554B50
  // Places pcItem at *ppt (iAlign: DXTEXT_..): queued on
  // layer iLayer if the item is layered, else batched straight away.
  void PlaceText(int iLayer, CDxTextItem* pcItem, DWORD dwColor, DWORD dwUnused,
                 POINT* ppt, bool bLinear, int iAlign);  // 0x5541E0
  DWORD CreateText(const char* pcText, int iFont, bool bLayered,
                   int iWidth);  // 0x553E20
  // ID of the text item for pcText, made if there is none
  DWORD FindText(const char* pcText, int iFont);  // 0x553C90
  // changes the string of item dwId and re-renders it
  void SetText(DWORD dwId, const char* pcText);  // 0x553F60
  // the part of prcCell that has ink; always from its top to its bottom
  void TrimGlyph(CDxSurface* pcSurface, SRect* prcCell,
                 SRect* prcGlyph);  // 0x5549F0
  // shows iValue ("%d") in item dwId, then places it as PlaceText does
  void PlaceNumber(int iLayer, DWORD dwId, int iValue, DWORD dwColor,
                   DWORD dwUnused, POINT* ppt, bool bLinear,
                   int iAlign);  // 0x554030
  // changes the string of item dwId (if pcText is given), then places it
  void PlaceText(int iLayer, DWORD dwId, const char* pcText, DWORD dwColor,
                 DWORD dwUnused, POINT* ppt, bool bLinear,
                 int iAlign);  // 0x5540E0
  // draws pcText into rc on pcSurface (iAlign: DXTEXT_..)
  void DrawAligned(CStr* pcText, CDxSurface* pcSurface, SRect rc, int iFont,
                   bool bClear,
                   int iAlign);  // 0x5546C0
  // the same into *prc from the left; "." ends a text that is too long
  void ComposeTextTexture(CStr* pcText, CDxSurface* pcSurface, SRect* prc,
                          int iFont, bool bClear);                 // 0x554780
  SIZE* GetTextSize(DWORD dwId);                                   // 0x5534D0
  bool GetTextInfo(DWORD dwId, SDxTextInfo* psRetInfo);            // 0x553530
  void Measure(const char* pcText, int iFont, SIZE* pSize);        // 0x554480
  void Measure(const char* pcText, SDxFont* psFont, SIZE* pSize);  // 0x5544A0

  // a new item with a number of its own
  CDxTextItem* NewItem(int iFont) {
    CDxTextItem* pcItem = m_cFonts[iFont].m_cItems.AddItem();
    pcItem->m_dwId = s_dwNextId;
    s_dwNextId++;
    pcItem->SetFormat(ALPHA_COLOR_BITS, FULL_ALPHA_BITS);
    return pcItem;
  }
  // the item with ID dwId, or with the text pcText
  CDxTextNode* Find(DWORD dwId, const char* pcText = NULL) {
    for (unsigned int i = 0u; i < m_cFonts.m_uCount; i++) {
      for (CDxTextNode* pcNode = m_cFonts[i].m_cItems.m_pcFirstNode;
           pcNode != NULL; pcNode = pcNode->m_pcNext) {
        CDxTextItem* pcItem = pcNode->m_pcItem;
        if (dwId != 0u && pcItem->m_dwId == dwId) return pcNode;
        if (pcText && pcItem->m_cText == pcText) return pcNode;
      }
    }
    return NULL;
  }

  DWORD GetFontSurface(int iFont) { return m_cFonts[iFont].m_dwSurface; }

  static DWORD s_dwNextId;  // 0x5DF19C

  CLinkIDList<CGfxList>
      m_acBatches[TEXT_FILTERS];  // +0x00 vertex batches by texture, one list
                                  // per filter
  DWORD m_dwUnused;               // +0x20
  DWORD m_dwUnused2;              // +0x24
  DWORD m_dwUnusedYellow;         // +0x28 a color
  DWORD m_dwUnusedOrange;         // +0x2C a color
  // the strings placed on one layer
  struct SLayer {
    CLinkIDList<SDxTextDraw> m_cDraws;
  };
  CVarArray<SLayer> m_cLayers;  // +0x30
  int m_iLayer;                 // +0x44
  CDx3DSurface* m_pcTarget;     // +0x48
  CDxImageMgr* m_pcImageMgr;    // +0x4C
  CVarArray<SDxFont> m_cFonts;  // +0x50
};

// DirectX error reporter, cdecl (between DxTrails.cpp and MyDialog.cpp).
void DxReportError(HRESULT hr, const char* pcMsg, const char* pcFile,
                   int iLine);  // 0x565330
// Name of a DirectDraw/Direct3D error code, cdecl.
const char* DxErrorString(HRESULT hr);  // 0x564800

class CLogFile;

typedef HRESULT(WINAPI* PFN_DDENUMERATEEX)(LPDDENUMCALLBACKEXA, LPVOID, DWORD);
typedef HRESULT(WINAPI* PFN_DDCREATE)(GUID*, LPDIRECTDRAW*, IUnknown*);
typedef HRESULT(WINAPI* PFN_DDCREATEEX)(GUID*, LPVOID*, REFIID, IUnknown*);

// Late-bound ddraw.dll / dinput.dll entry points (0x5197B0-0x519A40 area).
class CDxDll {
 public:
  CDxDll() {
    m_bLoaded = false;
    m_pfnEnumerateEx = NULL;
    m_pfnCreate = NULL;
    pfDirectDrawCreateEx = NULL;
    m_pfnInputCreate = NULL;
    m_iVersionMinor = 0;
    m_iVersionMajor = 0;
    m_hDDraw = LoadLibrary("ddraw.dll");
    m_hDInput = LoadLibrary("dinput.dll");
    Load();
  }
  ~CDxDll() {
    if (m_hDInput) FreeLibrary(m_hDInput);
    if (m_hDDraw) FreeLibrary(m_hDDraw);
  }
  bool Load();           // 0x5197B0
  bool DetectVersion();  // 0x519830

  PFN_DDENUMERATEEX m_pfnEnumerateEx;   // +0x00 DirectDrawEnumerateExA
  PFN_DDCREATE m_pfnCreate;             // +0x04 DirectDrawCreate
  PFN_DDCREATEEX pfDirectDrawCreateEx;  // +0x08 DirectDrawCreateEx
  FARPROC m_pfnInputCreate;             // +0x0C DirectInputCreateA
  bool m_bLoaded;                       // +0x10
  HMODULE m_hDDraw;                     // +0x14
  HMODULE m_hDInput;                    // +0x18
  int m_iVersionMinor;                  // +0x1C
  int m_iVersionMajor;                  // +0x20
};

// DirectDraw drivers found by DirectDrawEnumerateEx (callback 0x51BAC0).
// Its compiler-generated destructor is 0x51A070.
struct CDxDriverList {
  unsigned int m_uCount;        // +0x000
  GUID m_aGuids[MAX_DRIVERS];   // +0x004 (zero GUID = primary driver)
  CStr m_acNames[MAX_DRIVERS];  // +0x084
  CStr m_acDescs[MAX_DRIVERS];  // +0x0E4
};

// Display modes found by EnumDisplayModes (callback 0x51BB50).
struct CDxModeList {
  unsigned int m_uCount;               // +0x0000
  DDSURFACEDESC2 m_aModes[MAX_MODES];  // +0x0004
  void SetMax(int iWidth, int iHeight) {
    SIZE& rsMax = m_sMax;
    rsMax.cx = iWidth;
    rsMax.cy = iHeight;
  }
  SIZE m_sMax;        // +0x183C the largest mode taken
  DWORD m_dwDepths;   // +0x1844 the depths the device draws in (DDBD_)
  DWORD m_dwZDepths;  // +0x1848 and those of its Z-buffers
};

// The Direct3D devices of the driver.
class CDx3DDeviceList {
 public:
  D3DDEVICEDESC7* GetCurrent() { return &m_asDevices[m_iCurrent]; }

  unsigned int uCount;  // +0x00
  int m_iCurrent;       // +0x04 the last one with hardware behind it
  D3DDEVICEDESC7 m_asDevices[MAX_DEVICES];  // +0x08
};

// Bytes of one kind of video memory.
struct SDxMemory {
  DWORD m_dwTotal;
  DWORD m_dwFree;
};

// what DirectDraw and Direct3D call for each mode and device
HRESULT WINAPI EnumModesCallback(LPDDSURFACEDESC2 pDesc, LPVOID pContext);
HRESULT CALLBACK EnumDevicesCallback(LPSTR pcDesc, LPSTR pcName,
                                     LPD3DDEVICEDESC7 psDesc, LPVOID pContext);

#if AOA_VERSION >= AOA_2_9_2
extern class CDx7Api* g_pcGfx;
#endif

#if AOA_VERSION >= AOA_2_9_2
// not used here, it only sets the number of declarations (docs/pch.md):
// SRowFormat below counts for nine, and with 55 more VC6 is where it was
#include <mgmtapi.h>
#endif

// VTABLE: AOA_2_8_0 0x59F0BC
class CDx7Api {
 public:
  CDx7Api();                          // 0x519B20
  virtual ~CDx7Api();                 // 0x51A0E0 (deleting dtor 0x51A050)
  virtual void Shutdown();            // 0x51A370
  virtual void DestroySurfaces();     // 0x51A3E0
  virtual void ResetSurfaces();       // 0x51A3F0
  virtual void On3dGfxInitialized();  // 0x51C010

  bool Setup(int* piMajor, int* piMinor);  // 0x51A440

  // load the DirectX DLLs on first use; a missing DLL or entry point is fatal
  bool CheckDll();
  void EnumDrivers();
  void EnumModes();                                 // 0x51A7E0
  void FillDeviceCombo(HWND hListHwnd, int iSel);   // 0x51A640
  void FillModeCombo(HWND hListHwnd, CStr* pcSel);  // 0x51A830
  void ReadMemory();                                // 0x51B810
  void TestCaps(IDirect3DDevice7* piDevice);  // 0x51BBD0 sets g_cDxSettings
  bool InitDevice(HWND hWnd, int iDevice, int iCoopLevel);  // 0x51A9F0
  void SetMode(int iMode);                                  // 0x51B790
  void SetDisplayMode(DDSURFACEDESC2* psDDSD);              // 0x51B400
#if AOA_VERSION >= AOA_2_9_2
  bool SetFpuControl();  // 0x551DB0 false if nothing had to be changed
  // single precision, or back to what it was
  void SetFastFpu(bool bOn);  // 0x5522B0
#endif
  int PageFlip(bool bWait);                             // 0x51BA30
  void Clear();                                         // 0x51C180
  void SelectImage(const char* pcFile);                 // 0x51C1C0
  void SetCamera(class CFrame* pcFrame, DWORD dwTime);  // 0x51C1E0
  bool IsActive() { return m_bActive; }
#if AOA_VERSION >= AOA_2_9_2
  // is there a screen to draw on? (our name)
  static bool IsReady() { return g_pcGfx ? g_pcGfx->IsActive() : false; }
#endif
  unsigned int GetWidth() { return m_uWidth; }
  int GetDriverCount() { return m_cDrivers.m_uCount; }
  const char* GetDriverName() { return m_cDrivers.m_acNames[m_iDriver].Str(); }
  const char* GetDriverDesc() { return m_cDrivers.m_acDescs[m_iDriver].Str(); }
  unsigned int GetHeight() { return m_uHeight; }
  float GetViewDist() { return m_c3DSurface.m_fViewDist; }
  bool IsInit() { return m_piDD != NULL; }  // (original name)
  IDirectDraw7* GetDD() { return m_piDD; }
  IDirect3D7* GetD3D() { return m_c3DSurface.m_piD3D; }
  IDirect3DDevice7* GetDev() { return m_c3DSurface.m_piDevice; }
  CDxSurface* GetTarget() { return m_c3DSurface.m_pcTarget; }
  CDxTextMgr* GetTextMgr() { return m_pcTextMgr; }

  HWND m_hWnd;                    // +0x004
  CLogFile* m_pcLog;              // +0x008
  IDirectDraw7* m_piDD;           // +0x00C
  CDxSurface m_cPrimary;          // +0x010
  CDx3DSurface m_c3DSurface;      // +0x178 (0x1E0 bytes)
  CDxDriverList m_cDrivers;       // +0x358
  CDxModeList m_cModes;           // +0x49C filled by EnumModes
  CDx3DDeviceList m_sDeviceEnum;  // +0x1CE8
  SRect m_rcClip;                 // +0x218C cursor clip in exclusive mode
  int m_iDriver;                  // +0x219C index into m_cDrivers
  int m_iModeSel;                 // +0x21A0 the mode's line in the combo box
  DDCAPS m_sHalCaps;              // +0x21A4
  DDCAPS m_sHelCaps;              // +0x2320
  bool m_b3DCaps;                 // +0x249C the driver can do 3D
  SDxMemory m_sTexMemory;         // +0x24A0 as it was after start
  SDxMemory m_sZMemory;           // +0x24A8
  SDxMemory m_sVideoMemory;       // +0x24B0
  SDxMemory m_sAlphaMemory;       // +0x24B8
  bool m_bAllowNebulae;           // +0x24C0
  WORD m_wOldFpuControl;          // +0x24C2 put back at the end
  bool m_bFpuSet;                 // +0x24C4
  bool m_bActive;                 // +0x24C5
  unsigned int m_uWidth;          // +0x24C8 display width
  unsigned int m_uHeight;         // +0x24CC display height
#if AOA_VERSION >= AOA_2_9_2
  // +0x24D0: how the display's rows are stored (our name)
  struct SRowFormat {
    DWORD m_dwPitch;           // +0x00 bytes per row
    unsigned int m_uBitCount;  // +0x04 bits per pixel
    DWORD m_uBytesPerPixel;    // +0x08
  } m_sRows;
#else
  DWORD m_dwPitch;           // +0x24D0 bytes per row
  unsigned int m_uBitCount;  // +0x24D4 display bits per pixel
  DWORD m_uBytesPerPixel;    // +0x24D8
#endif
  POINT m_ptCenter;  // +0x24DC the middle of the picture
  bool m_bCenter;    // +0x24E4 it was set, and nothing is made yet
  // +0x24E8: the part the game hands out as its view (the scene's
  // GetViewTarget returns its address).
  struct SView {
    SView() {
      m_dwTime = 0u;
      m_bUnusedA = true;
      m_bUnusedB = true;
#if AOA_VERSION >= AOA_2_9_2
      SetAxisMode(AXES_Y_UP);
#endif
    }
#if AOA_VERSION >= AOA_2_9_2
    // the camera's axes
    const CVector& GetRight() { return (const CVector&)m_cFrame.m_vRight; }
    const CVector& GetUp() { return (const CVector&)m_cFrame.m_vUp; }
    const CVector& GetDir() { return (const CVector&)m_cFrame.m_vDir; }
    void SetRight(const CVector& rvRight) { m_cFrame.m_vRight = rvRight; }
    void SetUp(const CVector& rvUp) { m_cFrame.m_vUp = rvUp; }
    void SetDir(const CVector& rvDir) { m_cFrame.m_vDir = rvDir; }
    // which axis of the camera's frame the functions below take for up
    enum { AXES_Y_UP = 0, AXES_Y_UP_TOO = 1, AXES_Z_UP = 2 };
    void SetAxisMode(int iMode) {
      switch (iMode) {
        case AXES_Y_UP:
        case AXES_Y_UP_TOO:
          m_pfnGetDir = &SView::GetDir;
          m_pfnGetRight = &SView::GetRight;
          m_pfnGetUp = &SView::GetUp;
          m_pfnSetDir = &SView::SetDir;
          m_pfnSetRight = &SView::SetRight;
          m_pfnSetUp = &SView::SetUp;
          break;
        case AXES_Z_UP:
          m_pfnGetDir = &SView::GetUp;
          m_pfnGetRight = &SView::GetRight;
          m_pfnGetUp = &SView::GetDir;
          m_pfnSetDir = &SView::SetUp;
          m_pfnSetRight = &SView::SetRight;
          m_pfnSetUp = &SView::SetDir;
          break;
        default:
#line 108 "..\\..\\src\\gfxapi\\GfxViewInfo.h"
          AOA_ASSERT(false);
      }
    }
    // the same through the pointers below
    const CVector& GetDirAxis() { return (this->*m_pfnGetDir)(); }
    const CVector& GetRightAxis() { return (this->*m_pfnGetRight)(); }
    const CVector& GetUpAxis() { return (this->*m_pfnGetUp)(); }
#endif
    // where the camera is
    const CVector& GetPos() const {
#if AOA_VERSION >= AOA_2_9_2
      return (const CVector&)m_cFrame.m_vPos;
#else
      return (const CVector&)m_vPos;
#endif
    }
    CMatrix* GetMatrix() { return m_cFrame.GetMatrix(); }
    void SetViewDist(float fDist) { m_fViewDist = fDist; }
    void SetCenter(int iX, int iY) {
      m_iCenterX = iX;
      m_iCenterY = iY;
    }
    void SetTime(DWORD dwTime) {
      if (m_dwTime) {
        DWORD dwLast = m_dwTime;
        m_dwTime = dwTime;
        m_dwElapsed = dwTime - dwLast;
      } else {
        m_dwElapsed = 0u;
        m_dwTime = dwTime;
      }
    }

    DWORD m_dwTime;     // +0x00 of the frame
    DWORD m_dwElapsed;  // +0x04 since the one before
#if AOA_VERSION < AOA_2_9_2
    D3DVECTOR m_vPos;      // +0x08 of the camera
    CModelFrame m_cFrame;  // +0x14 its axes
#endif
    float m_fViewDist;  // +0x98 0 while there is nothing to draw
    float m_fMinCos;    // +0x9C of the widest angle that can be seen
    float m_fNearZ;     // +0xA0 nothing nearer is drawn
#if AOA_VERSION >= AOA_2_9_2
    float m_fFarZ;  // +0x14 and nothing farther
#else
    BYTE m_abPadding[4];
#endif
    int m_iCenterX;  // +0xA8 the middle of the picture
    int m_iCenterY;  // +0xAC
    bool m_bUnusedA;
    bool m_bUnusedB;
#if AOA_VERSION >= AOA_2_9_2
    CModelFrame m_cFrame;  // +0x24 the camera's place and axes
    DWORD m_dwUnused;
    // the six functions above; other files call them through these
    typedef const CVector& (SView::*PFN_GETAXIS)();
    typedef void (SView::*PFN_SETAXIS)(const CVector& rvAxis);
    PFN_GETAXIS m_pfnGetDir;  // +0xAC
    PFN_GETAXIS m_pfnGetRight;
    PFN_GETAXIS m_pfnGetUp;
    PFN_SETAXIS m_pfnSetDir;
    PFN_SETAXIS m_pfnSetRight;
    PFN_SETAXIS m_pfnSetUp;
#endif
  } m_cView;  // +0x24E8
  SView* GetView() { return &m_cView; }
  int m_iCoopLevel;  // +0x259C GFXMODE_..
  CDxDll* m_pcDLL;   // +0x25A0
  class CDxObjMgr* GetObjMgr() { return m_pcObjMgr; }
  // +0x25A4 handed to the explosion handler (+0x20)
  class CDxObjMgr* m_pcObjMgr;
  class CDxMeshMgr* GetMeshMgr() { return m_pcMeshMgr; }
  class CDxMeshMgr* m_pcMeshMgr;    // +0x25A8
  class CDxLightMgr* m_pcLightMgr;  // +0x25AC
  class CDxMatMgr* m_pcMatMgr;      // +0x25B0
  class CDxCamMgr* m_pcCamMgr;      // +0x25B4
  CDxImageMgr* GetImageMgr() { return m_pcImageMgr; }
  CDxImageMgr* m_pcImageMgr;  // +0x25B8
  CDxTextMgr* m_pcTextMgr;    // +0x25BC
#if AOA_VERSION >= AOA_2_9_2
  const CDxFVFGroupMgrPtr& GetVertexLists() { return m_cQuadBlocks; }
  CDxFVFGroupMgrPtr m_cQuadBlocks;  // +0x25D0
#else
  CDxFVFGroupMgr m_cQuadBlocks;  // +0x25C0
#endif
#if AOA_VERSION >= AOA_2_9_2
  class CGfxSfxMgr* GetSfxMgr() { return m_pcSfxMgr; }
#endif
  class CGfxSfxMgr* m_pcSfxMgr;  // +0x2658 handed to the explosion handler
  class CDxGamma* m_pcGamma;     // +0x265C
};

// Logs a formatted line through pApi's logger as "Log: %s" (0x51BA70).
void DxLog(CDx7Api* pApi, const char* pcFormat, ...);

extern CDx7Api* g_pcGfx;  // 0x6077B0
// What the display can do. CDx7Api::TestCaps finds out most
// of it.
struct SDxSettings {
#if AOA_VERSION >= AOA_2_9_2
  SDxSettings();  // 0x551210
#else
  SDxSettings() {
    memset(this, 0, sizeof(*this));
    SetDefaults();
  }
#endif
  void SetDefaults() {
    m_dwUnused = 0u;
#if AOA_VERSION >= AOA_2_9_2
    m_uMaxAlphaBits = SAFE_ALPHA_BITS;
    m_sMaxTexSize.Set(SAFE_MAX_TEXTURE);
    m_bNeed3DDeviceCaps = false;
    m_bVideoMemFill = true;
#else
    m_bNeed3DDeviceCaps = false;
    m_bVideoMemFill = true;
    m_uMaxAlphaBits = SAFE_ALPHA_BITS;
    m_sMaxTexSize.Set(SAFE_MAX_TEXTURE);
#endif
    m_bVidMemTextures = true;
    m_bRenderTextureFill = true;
  }

  union {
    DWORD m_dwFlags;  // +0x00
    struct {
      DWORD m_bBumpMapping
          : 1;  // cleared even where the display can do it, so never on
      DWORD m_bBillboarding : 1;  // allows CAOAGfx option 4
      DWORD m_bNeed3DDeviceCaps
          : 1;  // textures in video memory have to be the 3D device's too
      DWORD m_bVideoMemFill : 1;    // Blt can fill a texture in video memory
      DWORD m_bAgpTextures : 1;     // textures may lie in AGP memory
      DWORD m_bSysMemTextures : 1;  // .. in system memory
      DWORD m_bVidMemTextures : 1;  // .. in video memory
      DWORD m_bUnused7 : 1;
      DWORD m_bRenderTextureFill
          : 1;  // Blt can fill a texture that is a render target
    };
  };
  // +0x04 most alpha bits a texture format may have
  unsigned int m_uMaxAlphaBits;
  DWORD m_dwUnused;          // +0x08
  SDxTexSize m_sMaxTexSize;  // +0x0C
};

// at 0x6077B8; static init 0x519760 (no atexit dtor)
extern SDxSettings g_cDxSettings;

#endif
