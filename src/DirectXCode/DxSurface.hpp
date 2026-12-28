// DirectDraw surface wrapper (DirectXCode\DxSurface.cpp, 0x548660-0x54E3B0,
// vtable 0x59F574, 0x168 bytes).
#ifndef DXSURFACE_HPP
#define DXSURFACE_HPP

#include <ddraw.h>
#include "GfxColor.hpp"
#include "Rect.hpp"
#include "Str.hpp"
#include "VarArray.hpp"
#include "WinTypes.hpp"

#define PIXEL_MASK_BITS 32u  // of a DWORD whose bits stand for those of a pixel

const char* DxErrorString(HRESULT hr);  // 0x564800

// How one 8-bit color channel packs into a pixel: keep the top uBits bits
// and shift them up by uShift.
struct SDxChannel {
  DWORD m_dwMask;         // +0x00
  unsigned int m_uBits;   // +0x04
  unsigned int m_uShift;  // +0x08
};

// Sets uShift to the lowest set bit of dwMask and uBits to the run of set bits
// from there (both 0 for an empty mask).
inline void CalcShiftBits(DWORD dwMask, unsigned int& uBits,
                          unsigned int& uShift) {
  if (!dwMask) {
    uBits = 0u;
    uShift = 0u;
  } else {
    DWORD dwBit = 1u;
    uShift = 0u;
    while (!(dwMask & dwBit)) {
      dwBit <<= 1;
      uShift++;
    }
    uBits = 0u;
    while (dwMask & dwBit) {
      dwBit <<= 1;
      uBits++;
    }
  }
}

// SDxSurfaceBuffer::m_dwBitCounts of 16 bit surfaces: alpha, red, green, blue
#define BITCOUNTS_565 0x565u
#define BITCOUNTS_1555 0x1555u
#define BITCOUNTS_4444 0x4444u

// One DirectDraw surface of a CDxSurface (0xC4 bytes; the front buffer is
// entry 0).
struct SDxSurfaceBuffer {
  DDSURFACEDESC2 sDDSD;    // +0x00
  DDCOLORKEY m_sColorKey;  // +0x7C source color key (SetTransparencyColor)
  bool m_bColorKey;        // +0x84 m_sColorKey is set
  bool m_bLocked;          // +0x85
  IDirectDrawSurface7* piDxSurface;  // +0x88 (name from an assert)
  // +0x8C system-memory copy used to restore it
  IDirectDrawSurface7* piDxSurfaceBkp;
  SDxChannel m_sRed;    // +0x90
  SDxChannel m_sGreen;  // +0x9C
  SDxChannel m_sBlue;   // +0xA8
  SDxChannel m_sAlpha;  // +0xB4
  // +0xC0 bit counts, 4 bits each: alpha, red, green, blue
  DWORD m_dwBitCounts;
};

// as the index: the one that m_uActiveSurfaceIndex names
#define ACTIVE_SURFACE (-1)

// VTABLE: AOA_2_8_0 0x59F574
class CDxSurface {
 public:
  CDxSurface();           // 0x548660
  virtual ~CDxSurface();  // 0x548740, vtable slot 0
  virtual void Free();    // 0x54A6E0, vtable slot 1
  void SetName(const char* pcName) { m_cName = pcName; }
  bool HasName(const char* pcName) { return m_cName.Compare(pcName, false); }
  DWORD GetSurfWidth() const { return m_dwSurfWidth; }
  unsigned int GetPixelBits() const { return m_uBitCount; }
  unsigned int GetPixelBytes() const { return m_uBytesPerPixel; }
  DWORD GetSurfHeight() const { return m_dwSurfHeight; }
  CSize GetSize() { return CSize(m_dwSurfWidth, m_dwSurfHeight); }  // 0x53E580

  // frees the surface and sets it up as the primary 3D surface
  void SetPrimary();  // 0x5487E0
  // restores lost surfaces; with bRestore (or when one was lost) reloads
  // video-memory surfaces from their backups. *phr gets the last blt result
  bool Reset(bool bRestore, HRESULT* phr);  // 0x54A7D0
  // copies video-memory surface iIndex (or all, when negative) into its
  // backup, which Reset blts back after a restore
  void Backup(int iIndex);  // 0x54A900
  // flips the front buffer; bWait waits for vsync
  HRESULT Flip(bool bWait);  // 0x54AA00
  // from now on the description asks for system memory
  void SetSystemMemory() {
    m_ddsd.ddsCaps.dwCaps &= ~DDSCAPS_VIDEOMEMORY;
    m_ddsd.ddsCaps.dwCaps &= ~DDSCAPS_LOCALVIDMEM;
    m_ddsd.ddsCaps.dwCaps |= DDSCAPS_SYSTEMMEMORY;
  }
  // makes the surface a bump map (du/dv, 8 bits each)
  void SetBumpMap(DWORD dwWidth, DWORD dwHeight);  // 0x548B10
  // describe the surface to create: the size and the pixel format nearest to
  // that bit count, or one with that many alpha bits; return the
  // format
  DDPIXELFORMAT* SetFormat(int iWidth, int iHeight, int iBits,
                           bool b3DDevice);  // 0x548810
  DDPIXELFORMAT* SetAlphaFormat(int iWidth, int iHeight, int iAlphaBits,
                                bool b3DDevice);  // 0x5489A0
  // a surface that is no texture; returns its bits per pixel, which are
  // iBits when there is such a format
  int SetPlain(int iWidth, int iHeight, int iBits, bool b3DDevice);  // 0x548B90
  void SetZBuffer(int iWidth, int iHeight, int iBits);               // 0x548D70
  // creates the surfaces from the description; with bBackup those in video
  // memory get a copy in system memory
  bool Allocate(unsigned int uSurfaceCount, bool bSystem,
                bool bBackup);  // 0x548F10
  // describes and creates the surface, then fills it with a picture
  bool CreateFrom(const char* pcPixels, int iWidth, int iHeight, int iBits,
                  bool bSystem, bool b3DDevice);                    // 0x54A250
  bool LoadFile(const char* pcFile, bool bSystem, bool b3DDevice);  // 0x54A3B0
  // fills the bump map surface iIndex from a 24 bit picture
  void FillBumpMap(const char* pcPixels, int iWidth, int iHeight,
                   int iIndex);  // 0x54DC80
  // makes surface uIndex current and points m_pbBits at m_rcArea in it
  void SetCurrent(unsigned int uIndex);  // 0x54AA60
  // sets m_rcArea; once Allocate has run, points m_pbBits there
  void SetArea(const SRect* prc);               // 0x54AB00
  HRESULT Fill(SRect* prc, int iColor);         // 0x54AF80, a packed color
  HRESULT FillRGBA(SRect* prc, DWORD dwColor);  // 0x54AD90
  // blts surface iIndex's prcSrc (relative to m_rcArea, all of it when
  // NULL) onto piDest at prcDest; both rects are inclusive
  HRESULT BltTo(IDirectDrawSurface7* piDest, SRect* prcDest, int iIndex,
                SRect* prcSrc);                              // 0x54B2D0
  HRESULT Blit(CDxSurface* pcDest, POINT* ppt, SRect* prc);  // 0x54B150
  // unlocks surface iIndex (current when negative); with m_bUseBackup a
  // video-memory surface's backup copy is the one unlocked
  void Unlock(int iIndex, SRect* prc);  // 0x54ACE0
  // the current surface's device context, shared by nested calls
  HDC GetDC() {
    IDirectDrawSurface7* piSurface =
        m_cSurfaceList[m_uActiveSurfaceIndex].piDxSurface;
    // AOA_ASSERT(m_cSurfaceList[m_uActiveSurfaceIndex].piDxSurface), but with
    // the pointer that was just read (0x42FA60)
    if (!piSurface) {
#line 534
      g_cLog.Printf("[ASSERT ERROR] Msg[%s] %s:%d - SHUTTING DOWN",
                    "m_cSurfaceList[m_uActiveSurfaceIndex].piDxSurface",
                    __FILE__, __LINE__);
      _exit(2);
    }
    if (!m_hCurDC) {
      HRESULT ret = piSurface->GetDC(&m_hCurDC);
      if (ret != DD_OK)
        g_cLog.Printf("Surface[0x%X] GetDC() failed: %s",
                      m_cSurfaceList[m_uActiveSurfaceIndex].piDxSurface,
                      DxErrorString(ret));
#line 543
      AOA_ASSERT(ret == DD_OK);
    }
    m_iDCCount++;
    return m_hCurDC;
  }
  void ReleaseDC(HDC hDC) {
#line 522
    AOA_ASSERT(m_cSurfaceList[m_uActiveSurfaceIndex].piDxSurface);
    AOA_ASSERT(hDC == m_hCurDC);
    if (--m_iDCCount <= 0) {
      m_cSurfaceList[m_uActiveSurfaceIndex].piDxSurface->ReleaseDC(hDC);
      m_hCurDC = NULL;
    }
  }
  void FillArea(int iColor) { Fill(&m_rcArea, iColor); }
  // sets the source color key (dwLow..dwColor, just dwColor when dwLow is 0)
  // of surface iIndex (current when negative) and of its backup
  void SetTransparencyColor(DWORD dwColor, DWORD dwLow,
                            int iIndex);  // 0x54B3C0
  // reads surface iIndex's pixel format and splits its channel masks
  void InitPixelMaskInfo(int iIndex);  // 0x54B460
  // locks surface iIndex (current when negative); returns its pixels
  void* Lock(bool bWait, int iIndex, SRect* prc);  // 0x54AB60
  // copies prcSrc (inclusive) of a 32-bit image iSrcPitch pixels wide to
  // *pptDest on the current surface
  void CopyImage32(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch,
                   POINT* pptDest);  // 0x54D570
  // the same for a 16-bit image, a pixel at a time
  void CopyImage16(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch,
                   POINT* pptDest);  // 0x54CDD0
  // convert a 24- or 32-bit image into the current format, a pixel at a time
  void SetImage_16From24(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch,
                         POINT* pptDest);  // 0x54CFB0
  void SetImage32To24(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch,
                      POINT* pptDest);  // 0x54D2B0
  void SetImage24To32(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch,
                      POINT* pptDest);  // 0x54D6D0
  // converts a 32-bit ARGB image into the current 16-bit format; formats
  // without alpha go through SetImage_32to4444
  void SetImage32To16(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch,
                      POINT* pptDest);  // 0x54D990
  void SetImage_32to4444(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch,
                         POINT* pptDest);  // 0x54DED0
  // packs an 8-bit-per-channel ARGB color into the current surface's format
  DWORD PackColor(DWORD dwColor) {
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
    return ((((dwColor >> RED_SHIFT) & COLOR_BYTE_MASK) >>
             (BITS_PER_COLOR - rcSurf.m_sRed.m_uBits))
            << rcSurf.m_sRed.m_uShift) |
           ((((dwColor >> GREEN_SHIFT) & COLOR_BYTE_MASK) >>
             (BITS_PER_COLOR - rcSurf.m_sGreen.m_uBits))
            << rcSurf.m_sGreen.m_uShift) |
           (((dwColor & COLOR_BYTE_MASK) >>
             (BITS_PER_COLOR - rcSurf.m_sBlue.m_uBits))
            << rcSurf.m_sBlue.m_uShift) |
           (((dwColor >> ALPHA_SHIFT) >>
             (BITS_PER_COLOR - rcSurf.m_sAlpha.m_uBits))
            << rcSurf.m_sAlpha.m_uShift);
  }
  DWORD PackColor(DWORD dwRed, DWORD dwGreen, DWORD dwBlue, DWORD dwAlpha) {
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
    dwRed = (dwRed >> (BITS_PER_COLOR - rcSurf.m_sRed.m_uBits))
            << rcSurf.m_sRed.m_uShift;
    dwGreen = (dwGreen >> (BITS_PER_COLOR - rcSurf.m_sGreen.m_uBits))
              << rcSurf.m_sGreen.m_uShift;
    dwBlue = (dwBlue >> (BITS_PER_COLOR - rcSurf.m_sBlue.m_uBits))
             << rcSurf.m_sBlue.m_uShift;
    dwAlpha = (dwAlpha >> (BITS_PER_COLOR - rcSurf.m_sAlpha.m_uBits))
              << rcSurf.m_sAlpha.m_uShift;
    return dwRed | dwGreen | dwBlue | dwAlpha;
  }
  // the same for a color that keeps its packed value beside it (0x41DEF0)
  DWORD PackColor(SGfxPackedColor* psColor) {
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
    psColor->m_dwPacked =
        (psColor->m_sColor.m_ucRed >> (BITS_PER_COLOR - rcSurf.m_sRed.m_uBits))
        << rcSurf.m_sRed.m_uShift;
    psColor->m_dwPacked |= (psColor->m_sColor.m_ucGreen >>
                            (BITS_PER_COLOR - rcSurf.m_sGreen.m_uBits))
                           << rcSurf.m_sGreen.m_uShift;
    psColor->m_dwPacked |= (psColor->m_sColor.m_ucBlue >>
                            (BITS_PER_COLOR - rcSurf.m_sBlue.m_uBits))
                           << rcSurf.m_sBlue.m_uShift;
    psColor->m_dwPacked |= (psColor->m_sColor.m_ucAlpha >>
                            (BITS_PER_COLOR - rcSurf.m_sAlpha.m_uBits))
                           << rcSurf.m_sAlpha.m_uShift;
    return psColor->m_dwPacked;
  }
  // makes the surface with the format of piDDSurface
  bool CreateLike(IDirectDrawSurface7* piDDSurface, int cx, int cy,
                  bool bTexture, bool bSystem);  // 0x54A0D0
  // makes the surface and fills it with a picture
  bool Load(int iWidth, int iHeight, int iBits, const char* pubRGBData,
            bool bSystem, bool b3DDevice);  // 0x54A540
  // copies pixels from pSrcBuf with the routine for its bits per pixel
  void CopyFromBuffer(const void* pSrcBuf, int iBits, SRect* prcSrc,
                      int iSrcPitch, POINT* pptDest);  // 0x54DE40

  DWORD GetBitCounts() {
    return m_cSurfaceList[m_uActiveSurfaceIndex].m_dwBitCounts;
  }

  // the surface at uIndex, or the current one when uIndex is negative
  SDxSurfaceBuffer& GetSurface(int iIndex) {
    if (iIndex < 0) iIndex = m_uActiveSurfaceIndex;
    return m_cSurfaceList[iIndex];
  }
  // bits set in the current surface's alpha mask, 0 without a surface
  unsigned int GetAlphaBits() {
    if (!m_pcCurrent) return 0u;
    unsigned int uBits = 0u;
    for (unsigned int i = 0u; i < PIXEL_MASK_BITS; i++)
      if (m_pcCurrent->m_sAlpha.m_dwMask & (1u << i)) uBits++;
    return uBits;
  }
  bool IsVideoMemory(int iIndex) {
    return (GetSurface(iIndex).sDDSD.ddsCaps.dwCaps & DDSCAPS_VIDEOMEMORY) !=
           0u;
  }

  // The routines of the pixel table. DxSurface.cpp takes their addresses. In
  // 2.8.x other files see no bodies: with them two reloads swap in 12
  // functions.
#if AOA_VERSION >= AOA_2_9_2 || defined(PIXEL_ROUTINES)
  // stands for a copy that the current format can't do
  void Unsupported(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch,
                   POINT* pptDest) {
#line 432 "D:\\dv\\aoa\\Src\\DirectXCode\\DxSurface.hpp"
#if AOA_VERSION >= AOA_2_9_2
#line 432 "..\\..\\Src\\DirectXCode\\DxSurface.hpp"
#endif
#line 432
    AOA_ASSERT(false);
  }

  void SetPixel16(unsigned int x, unsigned int y, DWORD dwColor) {
    ((WORD*)m_pbBits)[m_uPitchPixels * y + x] = (WORD)dwColor;
  }

  void SetPixelRGBA16(int x, int y, DWORD dwColor) {
    SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
    ((WORD*)m_pbBits)[m_uPitchPixels * y + x] =
        (WORD)(((((dwColor >> RED_SHIFT) & COLOR_BYTE_MASK) >>
                 (BITS_PER_COLOR - rcSurf.m_sRed.m_uBits))
                << rcSurf.m_sRed.m_uShift) |
               ((((dwColor >> GREEN_SHIFT) & COLOR_BYTE_MASK) >>
                 (BITS_PER_COLOR - rcSurf.m_sGreen.m_uBits))
                << rcSurf.m_sGreen.m_uShift) |
               (((dwColor & COLOR_BYTE_MASK) >>
                 (BITS_PER_COLOR - rcSurf.m_sBlue.m_uBits))
                << rcSurf.m_sBlue.m_uShift) |
               (((dwColor >> ALPHA_SHIFT) >>
                 (BITS_PER_COLOR - rcSurf.m_sAlpha.m_uBits))
                << rcSurf.m_sAlpha.m_uShift));
  }

  void SetPixel24(unsigned int x, unsigned int y, DWORD dwColor) {
    *(DWORD*)(m_pbBits + y * m_lPitch + x * RGB_BYTES) = dwColor;
  }

  void SetPixel32(unsigned int x, unsigned int y, DWORD dwColor) {
    ((DWORD*)(m_pbBits + y * m_lPitch))[x] = dwColor;
  }

  void SetPixel16(unsigned int i, DWORD dwColor) {
    if (m_uWidth == m_uPitchPixels)
      ((WORD*)m_pbBits)[i] = (WORD)dwColor;
    else
      ((WORD*)m_pbBits)[(i / m_uWidth) * m_uPitchPixels + i % m_uWidth] =
          (WORD)dwColor;
  }

  void SetPixelRGBA16(unsigned int i, DWORD dwColor) {
    if (m_uWidth == m_uPitchPixels) {
      SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
      ((WORD*)m_pbBits)[i] =
          (WORD)(((((dwColor >> RED_SHIFT) & COLOR_BYTE_MASK) >>
                   (BITS_PER_COLOR - rcSurf.m_sRed.m_uBits))
                  << rcSurf.m_sRed.m_uShift) |
                 ((((dwColor >> GREEN_SHIFT) & COLOR_BYTE_MASK) >>
                   (BITS_PER_COLOR - rcSurf.m_sGreen.m_uBits))
                  << rcSurf.m_sGreen.m_uShift) |
                 (((dwColor & COLOR_BYTE_MASK) >>
                   (BITS_PER_COLOR - rcSurf.m_sBlue.m_uBits))
                  << rcSurf.m_sBlue.m_uShift) |
                 (((dwColor >> ALPHA_SHIFT) >>
                   (BITS_PER_COLOR - rcSurf.m_sAlpha.m_uBits))
                  << rcSurf.m_sAlpha.m_uShift));
    } else {
      SDxSurfaceBuffer& rcSurf = m_cSurfaceList[m_uActiveSurfaceIndex];
      ((WORD*)m_pbBits)[(i / m_uWidth) * m_uPitchPixels + i % m_uWidth] =
          (WORD)(((((dwColor >> RED_SHIFT) & COLOR_BYTE_MASK) >>
                   (BITS_PER_COLOR - rcSurf.m_sRed.m_uBits))
                  << rcSurf.m_sRed.m_uShift) |
                 ((((dwColor >> GREEN_SHIFT) & COLOR_BYTE_MASK) >>
                   (BITS_PER_COLOR - rcSurf.m_sGreen.m_uBits))
                  << rcSurf.m_sGreen.m_uShift) |
                 (((dwColor & COLOR_BYTE_MASK) >>
                   (BITS_PER_COLOR - rcSurf.m_sBlue.m_uBits))
                  << rcSurf.m_sBlue.m_uShift) |
                 (((dwColor >> ALPHA_SHIFT) >>
                   (BITS_PER_COLOR - rcSurf.m_sAlpha.m_uBits))
                  << rcSurf.m_sAlpha.m_uShift));
    }
  }

  void SetPixel24(unsigned int i, DWORD dwColor) {
    *(DWORD*)(m_pbBits + (i / m_uWidth) * m_lPitch +
              (i % m_uWidth) * RGB_BYTES) = dwColor;
  }

  void SetPixel32(unsigned int i, DWORD dwColor) {
    ((DWORD*)(m_pbBits + (i / m_uWidth) * m_lPitch))[i % m_uWidth] = dwColor;
  }

  DWORD GetPixel16(int x, int y) {
    return *(DWORD*)(m_pbBits + y * m_lPitch + x * sizeof(WORD));
  }

  DWORD GetPixel24(int x, int y) {
    return *(DWORD*)(m_pbBits + y * m_lPitch + x * RGB_BYTES);
  }

  DWORD GetPixel32(int x, int y) {
    return ((DWORD*)(m_pbBits + y * m_lPitch))[x];
  }
#else
  // packs an 8-bit-per-channel ARGB color into the current surface's format
  void SetPixelRGBA16(int x, int y, DWORD dwColor);    // 0x549D50
  void SetPixelRGBA16(unsigned int i, DWORD dwColor);  // 0x549E90
  // Unsupported (0x549D00) is not declared here: its four arguments would swap
  // reloads in seven functions of other files.

  // pixel access on the locked surface, by column and row
  void SetPixel16(unsigned int x, unsigned int y, DWORD dwColor);  // 0x549D30
  void SetPixel24(unsigned int x, unsigned int y, DWORD dwColor);  // 0x549E00
  void SetPixel32(unsigned int x, unsigned int y, DWORD dwColor);  // 0x549E20
  DWORD GetPixel16(int x, int y);                                  // 0x54A070
  DWORD GetPixel24(int x, int y);                                  // 0x54A090
  DWORD GetPixel32(int x, int y);                                  // 0x54A0B0
  // pixel access by index (row-major, m_uWidth pixels a row)
  void SetPixel16(unsigned int i, DWORD dwColor);  // 0x549E40
  void SetPixel24(unsigned int i, DWORD dwColor);  // 0x54A000
  void SetPixel32(unsigned int i, DWORD dwColor);  // 0x54A040
#endif

  // for the routines a format has not got
  void NoGradient(SRect* prc, DWORD dwLeft, DWORD dwRight,
                  SRect* prcAll);  // 0x402060 (folded)
  void NoFade(SRect* prc, DWORD dwLeft, DWORD dwRight,
              SRect* prcAll);  // 0x402060 (folded)
  void NoCopy(const void* pSrcBuf, SRect* prcSrc, int iSrcPitch,
              POINT* pptDest);  // 0x402060 (folded)
  // fills prc with its part of a horizontal run of colors over prcAll
  void Gradient16(SRect* prc, DWORD dwLeft, DWORD dwRight,
                  SRect* prcAll);  // 0x54CA30
  // line routines by bits per pixel (see DxSurface.cpp)
  void Line16(int x1, int y1, int x2, int y2, DWORD dwColor);      // 0x54B980
  void LineRGBA16(int x1, int y1, int x2, int y2, DWORD dwColor);  // 0x54BB70
  void Line24(int x1, int y1, int x2, int y2, DWORD dwColor);      // 0x54BE50
  void Line32(int x1, int y1, int x2, int y2, DWORD dwColor);      // 0x54C000
  void HLine16(int x, int y, int iLen, DWORD dwColor);             // 0x54C1E0
  void HLineRGBA16(int x, int y, int iLen, DWORD dwColor);         // 0x54C2C0
  void HLine24(int x, int y, int iLen, DWORD dwColor);             // 0x54C430
  void HLine32(int x, int y, int iLen, DWORD dwColor);             // 0x54C510
  void VLine16(int x, int y, int iLen, DWORD dwColor);             // 0x54C5F0
  void VLineRGBA16(int x, int y, int iLen, DWORD dwColor);         // 0x54C6E0
  void VLine24(int x, int y, int iLen, DWORD dwColor);             // 0x54C860
  void VLine32(int x, int y, int iLen, DWORD dwColor);             // 0x54C940

  CStr m_cName;                                // +0x04
  DWORD m_dwId;                                // +0x10 from a running counter
  DWORD m_dwKind;                              // +0x14 DXPAGE_..
  CVarArray<SDxSurfaceBuffer> m_cSurfaceList;  // +0x18
  CVarArray<DWORD>
      m_cRowStarts;  // +0x2C bytes from the first row to each, grows by 1
  unsigned int m_uActiveSurfaceIndex;  // +0x40 index of the current surface
  DWORD m_dwBackBuffer;                // +0x44 toggled by Flip
  SDxSurfaceBuffer* m_pcCurrent;       // +0x48 the current surface
  LONG m_lPitch;                       // +0x4C bytes per row when locked
  unsigned int m_uPitchPixels;         // +0x50 pixels per row when locked
  BYTE* m_pbBits;                      // +0x54 locked pixels
  DWORD m_dwSurfWidth;                 // +0x58
  DWORD m_dwSurfHeight;                // +0x5C
  unsigned int m_uBitCount;            // +0x60 bits per pixel
  unsigned int m_uBytesPerPixel;       // +0x64
  unsigned int m_uWidth;               // +0x68 pixels per row
  unsigned int m_uHeight;              // +0x6C
  DWORD m_dwUnused;                    // +0x70
  SRect m_rcArea;                      // +0x74 the part that is drawn on
  SRect m_rcSurface;                   // +0x84 whole surface
  bool m_bUseBackup;                   // +0x94
  // +0x95 Blit leaves out the pixels of the transparency color; not set
  // while a window on it has a back color
  bool m_bTransparent;
  bool m_bConfigInit;     // +0x96
  bool m_bAllocated;      // +0x97 set by Allocate, cleared by Free
  DDSURFACEDESC2 m_ddsd;  // +0x98 description to create from
  HDC m_hCurDC;           // +0x114 (name from an assert)
  int m_iDCCount;         // +0x118 GetDC calls still open
  DWORD m_adwUnused[3];   // +0x11C
  // Pixel routines for the current format, picked when the surface is
  // created (0x548F10). Called through these members, e.g. DrawHLine.
  void (CDxSurface::*m_pfnSetPixel)(unsigned int x, unsigned int y,
                                    DWORD dwColor);                    // +0x128
  void (CDxSurface::*m_pfnSetPixelRGBA)(int x, int y, DWORD dwColor);  // +0x12C
  void (CDxSurface::*m_pfnSetPixelAt)(unsigned int i, DWORD dwColor);  // +0x130
  void (CDxSurface::*m_pfnSetPixelRGBAAt)(unsigned int i,
                                          DWORD dwColor);  // +0x134
  DWORD (CDxSurface::*m_pfnGetPixel)(int x, int y);        // +0x138
  void (CDxSurface::*m_pfnLine)(int x1, int y1, int x2, int y2,
                                DWORD dwColor);  // +0x13C
  void (CDxSurface::*m_pfnLineRGBA)(int x1, int y1, int x2, int y2,
                                    DWORD dwColor);  // +0x140
  void (CDxSurface::*m_pfnHLine)(int x, int y, int iLen,
                                 DWORD dwColor);  // +0x144
  void (CDxSurface::*m_pfnHLineRGBA)(int x, int y, int iLen,
                                     DWORD dwColor);  // +0x148
  void (CDxSurface::*m_pfnVLine)(int x, int y, int iLen,
                                 DWORD dwColor);  // +0x14C
  void (CDxSurface::*m_pfnVLineRGBA)(int x, int y, int iLen,
                                     DWORD dwColor);  // +0x150
  // fills prc with the part it covers of a horizontal run of colors over
  // prcAll
  void (CDxSurface::*m_pfnGradient)(SRect* prc, DWORD dwLeft, DWORD dwRight,
                                    SRect* prcAll);  // +0x154
  void (CDxSurface::*m_pfnUnusedFade)(SRect* prc, DWORD dwLeft, DWORD dwRight,
                                      SRect* prcAll);  // +0x158 never drawn
  // CopyFromBuffer's routines for 16, 24 and 32 bit sources
  typedef void (CDxSurface::*PFN_COPY)(const void* pSrcBuf, SRect*, int,
                                       POINT*);
  PFN_COPY m_pfnCopy16;  // +0x15C
  PFN_COPY m_pfnCopy24;  // +0x160
  PFN_COPY m_pfnCopy32;  // +0x164

  void DrawPixel(unsigned int x, unsigned int y, DWORD dwColor) {
    (this->*m_pfnSetPixel)(x, y, dwColor);
  }
  DWORD GetPixel(int x, int y) { return (this->*m_pfnGetPixel)(x, y); }
  void DrawLine(int x1, int y1, int x2, int y2, DWORD dwColor) {
    (this->*m_pfnLine)(x1, y1, x2, y2, dwColor);
  }
  void DrawPixelRGBA(int x, int y, DWORD dwColor) {
    (this->*m_pfnSetPixelRGBA)(x, y, dwColor);
  }
  void DrawHLineRGBA(int x, int y, int iLen, DWORD dwColor) {
    (this->*m_pfnHLineRGBA)(x, y, iLen, dwColor);
  }
  void DrawVLineRGBA(int x, int y, int iLen, DWORD dwColor) {
    (this->*m_pfnVLineRGBA)(x, y, iLen, dwColor);
  }
  void DrawGradient(SRect* prc, const SGfxColor& rsLeft,
                    const SGfxColor& rsRight, SRect* prcAll) {
    (this->*m_pfnGradient)(prc, rsLeft.GetARGB(), rsRight.GetARGB(), prcAll);
  }
  void DrawHLine(int x, int y, int iLen, DWORD dwColor) {
    (this->*m_pfnHLine)(x, y, iLen, dwColor);
  }
  void DrawVLine(int x, int y, int iLen, DWORD dwColor) {
    (this->*m_pfnVLine)(x, y, iLen, dwColor);
  }
};

// A part of a window's picture at a place on pcDest. The windows'
// DrawBackground functions read the pointer again for each part, hence the
// reference.
inline void DrawPart(CDxSurface* const& rpcPicture, CDxSurface* pcDest, int iX,
                     int iY, SRect& rrcPart) {
  POINT pt;
  pt.x = iX;
  pt.y = iY;
  rpcPicture->Blit(pcDest, &pt, &rrcPart);
}

#endif
