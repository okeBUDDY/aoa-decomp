// Serialization buffer (original: ..\..\Src\UtilCode\DataStream.hpp)
// Assert text and line numbers come from the exe; #line pins each assert to its
// original line.
#ifndef DATASTREAM_HPP
#define DATASTREAM_HPP

#include <stdio.h>
#include <string.h>
#include "AoAAssert.hpp"
#include "GfxColor.hpp"
#include "Rect.hpp"
#include "Str.hpp"
#include "VarArray.hpp"
#include "XYZ.hpp"

#define STREAM_LISTS_STEP 10u  // how the lists of a stream grow

typedef unsigned int uint32;
typedef int int32;

// A reserved cell of the stream (BeginBlock/EndBlock); the names are the
// original's (assert text).
struct SDataMark {
  uint32 uSize;
  uint32 uOff;
};

class CDataStream {
 public:
  // take back the last lByteCount bytes written
  void RewindWrite(long lByteCount) {
#line LINE_IN(80, 80, 83)
    AOA_ASSERT((m_szWritePtr - lByteCount) >= m_szDataBuf);
    m_szWritePtr -= lByteCount;
  }
  void Rewind(long lByteCount) {
#line LINE_IN(90, 90, 93)
    AOA_ASSERT((m_szReadPtr - lByteCount) >= m_szDataBuf);
    m_szReadPtr -= lByteCount;
  }
  void Skip(long lByteCount) {
#line LINE_IN(98, 98, 101)
    AOA_ASSERT((m_szReadPtr + lByteCount) < (m_szDataBuf + m_uBufSize));
    m_szReadPtr += lByteCount;
  }
  // skip a block whose size field comes next (always inlined)
  void SkipBlock() {
    uint32 uSkip;
    Read(uSkip);
    Skip(uSkip);
  }
  char* GetBuffer(long lStartIndex = 0) {
#line LINE_IN(136, 136, 139)
    AOA_ASSERT((uint32)lStartIndex < m_uBufSize);
    return m_szDataBuf + lStartIndex;
  }
  // the data at lOffset from the read position, or lStartIndex bytes in
  // (an out-of-line copy of the first is at 0x449800)
  char* GetReadPtr(long lOffset) {
    // clang-format off: the text is compiled
#line LINE_IN(144, 144, 147)
    AOA_ASSERT((uint32)(m_szReadPtr + lOffset) < (uint32)( m_szDataBuf + m_uBufSize));
    // clang-format on
    return m_szReadPtr + lOffset;
  }
  void AdvanceWrite(uint32 uBytes) { m_szWritePtr += uBytes; }
  uint32 GetWritten() const { return m_szWritePtr - m_szDataBuf; }
  // bytes left to read
  uint32 GetReadLeft() const {
    return (uint32)(m_szDataBuf + m_uBufSize - m_szReadPtr);
  }
  void WriteData(const void* pData, uint32 uDataSize) {
#line LINE_IN(174, 174, 177)
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line LINE_IN(175, 175, 178)
    AOA_ASSERT((uint32)(m_szWritePtr + uDataSize - m_szDataBuf ) <= m_uBufSize);
    // clang-format on
    memcpy(m_szWritePtr, pData, uDataSize);
    m_szWritePtr += uDataSize;
  }
  // the characters of a string and its terminator, without its length
  void WriteString(const char* pcStr) {
    uint32 uLen = strlen(pcStr) + 1u;
#line LINE_IN(184, 184, 187)
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line LINE_IN(185, 185, 188)
    AOA_ASSERT((uint32)(m_szWritePtr + uLen - m_szDataBuf ) <= m_uBufSize);
    // clang-format on
    memcpy(m_szWritePtr, pcStr, uLen);
    m_szWritePtr += uLen;
  }
  void ReadData(void* pData, uint32 uDataSize) {
#line LINE_IN(195, 195, 198)
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line LINE_IN(196, 196, 199)
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= uDataSize);
    // clang-format on
    memcpy(pData, m_szReadPtr, uDataSize);
    m_szReadPtr += uDataSize;
  }
  // the string at the read position, in place
  const char* ReadString() {
#line LINE_IN(204, 204, 207)
    AOA_ASSERT(m_szReadPtr);
    const char* pcStr = m_szReadPtr;
    uint32 uLen = strlen(pcStr) + 1u;
    m_szReadPtr += uLen;
    return pcStr;
  }
  void Write(uint32 uInt) {
#line LINE_IN(215, 215, 218)
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line LINE_IN(216, 216, 219)
    AOA_ASSERT((uint32)(m_szWritePtr + sizeof( uInt ) - m_szDataBuf ) < m_uBufSize);
    // clang-format on
    memcpy(m_szWritePtr, &uInt, sizeof(uInt));
    m_szWritePtr += sizeof(uInt);
  }
  void Read(uint32& ruInt) {
#line LINE_IN(225, 225, 228)
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line LINE_IN(226, 226, 229)
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( ruInt ));
    // clang-format on
#ifdef AOA_GFX_LIBRARY
    ruInt = *(uint32*)m_szReadPtr;
#else
    memcpy(&ruInt, m_szReadPtr, sizeof(ruInt));
#endif
    m_szReadPtr += sizeof(ruInt);
  }
  // Probably overloads of Write and Read for unsigned long and short; they have
  // names of their own here so that DWORD arguments elsewhere keep going to the
  // uint32 ones.
  void WriteULong(unsigned long uInt) {
#line 235
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line 236
    AOA_ASSERT((uint32)(m_szWritePtr + sizeof( uInt ) - m_szDataBuf ) < m_uBufSize);
    // clang-format on
    memcpy(m_szWritePtr, &uInt, sizeof(uInt));
    m_szWritePtr += sizeof(uInt);
  }
  void ReadULong(unsigned long& ruInt) {
#line LINE_IN(245, 245, 248)
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line LINE_IN(246, 246, 249)
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( ruInt ));
    // clang-format on
    memcpy(&ruInt, m_szReadPtr, sizeof(ruInt));
    m_szReadPtr += sizeof(ruInt);
  }
  void WriteShort(short iInt) {
#line 255
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line 256
    AOA_ASSERT((int32)(m_szWritePtr + sizeof( iInt ) - m_szDataBuf ) < (int32)m_uBufSize);
    // clang-format on
    memcpy(m_szWritePtr, &iInt, sizeof(iInt));
    m_szWritePtr += sizeof(iInt);
  }
  void ReadShort(short& iInt) {
#line LINE_IN(265, 265, 268)
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line LINE_IN(266, 266, 269)
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( iInt ));
    // clang-format on
    memcpy(&iInt, m_szReadPtr, sizeof(iInt));
    m_szReadPtr += sizeof(iInt);
  }
  // the same for a byte
  void WriteByte(unsigned char ubVal) {
#line LINE_IN(295, 295, 298)
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line LINE_IN(296, 296, 299)
    AOA_ASSERT((uint32)(m_szWritePtr + sizeof( ubVal ) - m_szDataBuf ) < m_uBufSize);
    // clang-format on
    *m_szWritePtr = ubVal;
    m_szWritePtr += sizeof(ubVal);
  }
  void ReadByte(unsigned char& ubVal) {
#line LINE_IN(305, 305, 308)
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line LINE_IN(306, 306, 309)
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( ubVal ));
    // clang-format on
    ubVal = *m_szReadPtr;
    m_szReadPtr += sizeof(ubVal);
  }
  void Write(float fNum) {
#line LINE_IN(315, 315, 318)
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line LINE_IN(316, 316, 319)
    AOA_ASSERT((uint32)(m_szWritePtr + sizeof( fNum ) - m_szDataBuf ) < m_uBufSize);
    // clang-format on
    *(float*)m_szWritePtr = fNum;
    m_szWritePtr += sizeof(fNum);
  }
  void Read(float& rfNum) {
#line LINE_IN(325, 325, 328)
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line LINE_IN(326, 326, 329)
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rfNum ));
    // clang-format on
    rfNum = *(float*)m_szReadPtr;
    m_szReadPtr += sizeof(rfNum);
  }
  void Write(const CXYZ_f& rcXYZ) {
#line LINE_IN(335, 335, 338)
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line LINE_IN(336, 336, 339)
    AOA_ASSERT((uint32)(m_szWritePtr + sizeof( CXYZ_f ) - m_szDataBuf ) < m_uBufSize);
    // clang-format on
    *(CXYZ_f*)m_szWritePtr = rcXYZ;
    m_szWritePtr += sizeof(CXYZ_f);
  }
  void Read(CXYZ_f& rcXYZ) {
#line LINE_IN(345, 345, 348)
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line LINE_IN(346, 346, 349)
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( CXYZ_f ));
    // clang-format on
    rcXYZ = *(CXYZ_f*)m_szReadPtr;
    m_szReadPtr += sizeof(CXYZ_f);
  }
  // a pair of floats (an overload of Read in the original)
  void ReadPair(SFloatPair& rcObj) {
#line 364
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line 365
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rcObj ));
    // clang-format on
    rcObj = *(SFloatPair*)m_szReadPtr;
    m_szReadPtr += sizeof(rcObj);
  }
  // a direction (an overload of Read for a class of its own in the original)
  void ReadDir(CXYZ_f& rcObj) {
#line 383
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line 384
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rcObj ));
    // clang-format on
    rcObj = *(CXYZ_f*)m_szReadPtr;
    m_szReadPtr += sizeof(rcObj);
  }
  void Write(const SRect& rsRect) {
#line LINE_IN(393, 393, 396)
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line LINE_IN(394, 394, 397)
    AOA_ASSERT((uint32)(m_szWritePtr + sizeof( SRect ) - m_szDataBuf ) < m_uBufSize);
    // clang-format on
    *(SRect*)m_szWritePtr = rsRect;
    m_szWritePtr += sizeof(SRect);
  }
  void Read(SRect& rsRect) {
#line LINE_IN(404, 404, 407)
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line LINE_IN(405, 405, 408)
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( SRect ));
    // clang-format on
    rsRect = *(SRect*)m_szReadPtr;
    m_szReadPtr += sizeof(SRect);
  }
  void Write(const CRGB_f& rcRGB) {
#line 413
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line 414
    AOA_ASSERT((uint32)(m_szWritePtr + sizeof( CRGB_f ) - m_szDataBuf ) < m_uBufSize);
    // clang-format on
    *(CRGB_f*)m_szWritePtr = rcRGB;
    m_szWritePtr += sizeof(CRGB_f);
  }
  void Read(CRGB_f& rcRGB) {
#line 423
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line 424
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( CRGB_f ));
    // clang-format on
    rcRGB = *(CRGB_f*)m_szReadPtr;
    m_szReadPtr += sizeof(CRGB_f);
  }
  void Write(const SGfxColor& sObj) {
#line 432
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line 433
    AOA_ASSERT((uint32)(m_szWritePtr + sizeof( sObj ) - m_szDataBuf ) < m_uBufSize);
    // clang-format on
    *(SGfxColor*)m_szWritePtr = sObj;
    m_szWritePtr += sizeof(sObj);
  }
  void Read(SGfxColor& rsRGB) {
#line 442
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line 443
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( SRGB ));
    // clang-format on
    rsRGB = *(SGfxColor*)m_szReadPtr;
    m_szReadPtr += sizeof(SGfxColor);
  }

  void Write(const CMatrix_f& cObj)  // 0x4FB5B0
  {
#line 453
    AOA_ASSERT(m_szWritePtr);
    // clang-format off: the text is compiled
#line 454
    AOA_ASSERT((uint32)(m_szWritePtr + sizeof( cObj ) - m_szDataBuf ) < m_uBufSize);
    // clang-format on
    *(CMatrix_f*)m_szWritePtr = cObj;
    m_szWritePtr += sizeof(cObj);
  }
  void Read(CMatrix_f& rcObj)  // 0x4FBB30
  {
#line 462
    AOA_ASSERT(m_szReadPtr);
    // clang-format off: the text is compiled
#line 463
    AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rcObj ));
    // clang-format on
    rcObj = *(CMatrix_f*)m_szReadPtr;
    m_szReadPtr += sizeof(rcObj);
  }
  void Write(CStr& rcStr) {
#line LINE_IN(474, 474, 477)
    AOA_ASSERT(m_szWritePtr);
    rcStr.Write(*this);
  }
  void Read(CStr& rcStr) {
#line LINE_IN(482, 482, 485)
    AOA_ASSERT(m_szReadPtr);
    rcStr.Read(*this);
  }
  // uSize > 0 allocates the buffer for writing
  CDataStream(uint32 uSize = 0u) {
    m_szDataBuf = NULL;
    m_szWritePtr = NULL;
    m_szReadPtr = NULL;
    m_uBufSize = 0u;
    m_cResCellArray.SetSimpleCopy(true);
    m_cResCellArray.SetGrowBy(STREAM_LISTS_STEP);
    m_cOffsets.SetSimpleCopy(true);
    m_cOffsets.SetGrowBy(STREAM_LISTS_STEP);
    if (uSize) Alloc(uSize);
  }
  ~CDataStream() { Free(); }
  void Free() {
    if (m_szDataBuf) {
      delete m_szDataBuf;
      m_szDataBuf = NULL;
    }
    m_szWritePtr = NULL;
    m_szReadPtr = NULL;
    m_uBufSize = 0u;
    m_cResCellArray.Remove(-1, -1);
    m_cOffsets.Remove(-1, -1);
  }
  // Take ownership of a heap buffer of uSize bytes, for reading or writing.
  void Attach(char* szBuf, uint32 uSize) {
    Free();
    m_szDataBuf = szBuf;
    m_szWritePtr = szBuf;
    m_szReadPtr = szBuf;
    m_uBufSize = uSize;
  }
  // the same as Attach with a check of the buffer
  void SetBuffer(char* szBuffer, uint32 uSize) {
#line LINE_IN(565, 565, 575)
    AOA_ASSERT(szBuffer);
    Free();
    m_szDataBuf = szBuffer;
    m_szWritePtr = szBuffer;
    m_szReadPtr = szBuffer;
    m_uBufSize = uSize;
  }
  // the whole of an open file, uSize bytes, with a '\0' behind it
  void ReadFile(FILE*& rpFile, uint32 uSize) {
    Alloc(uSize + 1u);
    FILE* pFile = rpFile;
    AdvanceWrite(fread(m_szWritePtr, 1u, uSize, pFile));
    char cEnd = '\0';
    WriteData(&cEnd, sizeof(cEnd));
  }
  // a new buffer of uSize bytes (0x4498F0)
  void Alloc(uint32 uSize) {
    Free();
    m_szDataBuf = new char[uSize];
#line LINE_IN(581, 581, 591)
    AOA_ASSERT(m_szDataBuf);
    m_uBufSize = uSize;
    m_szWritePtr = m_szDataBuf;
    m_szReadPtr = m_szDataBuf;
  }
  // back to the start for reading, and for writing too if bWrite (0x449990)
  void Reset(bool bWrite) {
    m_szReadPtr = m_szDataBuf;
    if (bWrite) {
      m_szWritePtr = m_szDataBuf;
      m_cResCellArray.Remove(-1, -1);
      m_cOffsets.Remove(-1, -1);
    }
  }
  // Reserve a uSize-byte size field and remember where it is; EndBlock
  // fills it in. Out-of-line copy at 0x4499E0.
  // Written with a few named locals: VC6 weighs the source, and a shorter body
  // is expanded in places where the original calls it.
  uint32 BeginBlock(uint32 uSize) {
    SDataMark sMark;
    uint32 uOff = m_szWritePtr - m_szDataBuf;
    sMark.uOff = uOff;
    sMark.uSize = uSize;
    char* szNext = m_szWritePtr;
    szNext = szNext + uSize;
    m_szWritePtr = szNext;
    uint32 uCellID = m_cResCellArray.Add(1u, &sMark);
    return uCellID;
  }
  // the usual 4-byte size field. The extra level is what
  // keeps BeginBlock itself out of line in the systems' Write functions.
  uint32 BeginBlock() { return BeginBlock(sizeof(uint32)); }
  void RemoveCell(uint32 uCellID) {
#line LINE_IN(618, 618, 628)
    AOA_ASSERT(uCellID < m_cResCellArray.GetCount());
    m_cResCellArray.Remove(uCellID, uCellID);
  }
  void WriteCell(uint32 uCellID, const void* pData, uint32 uSize) {
#line LINE_IN(626, 626, 636)
    AOA_ASSERT(uCellID < m_cResCellArray.GetCount());
    SDataMark* psCell = &m_cResCellArray[uCellID];
#line LINE_IN(629, 629, 639)
    AOA_ASSERT((psCell->uOff + uSize) <= m_uBufSize);
    memcpy(m_szDataBuf + psCell->uOff, pData, uSize);
  }
  // Fill in the size field BeginBlock reserved with the bytes written since,
  // and drop the cell (a copy is at 0x4D2280).
  uint32 EndBlock(uint32 uCellID) {
#line LINE_IN(671, 671, 681)
    AOA_ASSERT(uCellID < m_cResCellArray.GetCount());
    SDataMark* psCell = &m_cResCellArray[uCellID];
    uint32 uSize = m_szWritePtr - psCell->uOff - psCell->uSize - m_szDataBuf;
    WriteCell(uCellID, &uSize, sizeof(uSize));
    RemoveCell(uCellID);
    return uSize;
  }

  char* m_szDataBuf;                     // +0x00
  char* m_szWritePtr;                    // +0x04
  char* m_szReadPtr;                     // +0x08
  uint32 m_uBufSize;                     // +0x0C
  CVarArray<SDataMark> m_cResCellArray;  // +0x10 the open blocks
  CVarArray<uint32> m_cOffsets;          // +0x24 nothing is ever put in
};

#endif
