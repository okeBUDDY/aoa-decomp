// Serialization buffer (original: ..\..\Src\UtilCode\DataStream.hpp)
// Assert text and line numbers come from the exe; the rest of the file is not recovered yet,
// so #line pins each assert to its original line.
#ifndef DATASTREAM_HPP
#define DATASTREAM_HPP

#include <stdio.h>
#include <string.h>
#include "AoAAssert.hpp"
#include "Str.hpp"
#include "VarArray.hpp"
#include "XYZ.hpp"
#include "Rect.hpp"
#include "../GfxCode/GfxColor.hpp"

typedef unsigned int uint32;
typedef int int32;

// A reserved cell of the stream (BeginBlock/EndBlock); the names are the
// original's (assert text).
struct SDataMark
{
    uint32 uSize;
    uint32 uOff;
};

class CDataStream
{
public:
    // uSize > 0 allocates the buffer for writing
    CDataStream(uint32 uSize = 0)
    {
        m_szDataBuf = NULL;
        m_szWritePtr = NULL;
        m_szReadPtr = NULL;
        m_uBufSize = 0;
        m_cResCellArray.SetSimpleCopy(true);
        m_cResCellArray.SetGrowBy(10);
        m_cOffsets.SetSimpleCopy(true);
        m_cOffsets.SetGrowBy(10);
        if (uSize)
            Alloc(uSize);
    }
    ~CDataStream()
    {
        Free();
    }
    // Take ownership of a heap buffer of uSize bytes, for reading or writing.
    void Attach(char* szBuf, uint32 uSize)
    {
        Clear();
        m_szDataBuf = szBuf;
        m_szWritePtr = szBuf;
        m_szReadPtr = szBuf;
        m_uBufSize = uSize;
    }
    // give up the old buffer for szBuf (placeholder name; always inlined)
    void Replace(char* szBuf, uint32 uSize)
    {
        Free();
        m_szDataBuf = szBuf;
        m_szWritePtr = szBuf;
        m_szReadPtr = szBuf;
        m_uBufSize = uSize;
    }
    // the same as Attach with a check of the buffer
    void SetBuffer(char* szBuffer, uint32 uSize)
    {
#line 565
        AOA_ASSERT(szBuffer);
        Attach(szBuffer, uSize);
    }
    // the same, giving up the old buffer (placeholder name)
    void ReplaceBuffer(char* szBuffer, uint32 uSize)
    {
#line 565
        AOA_ASSERT(szBuffer);
        Free();
        m_szDataBuf = szBuffer;
        m_szWritePtr = szBuffer;
        m_szReadPtr = szBuffer;
        m_uBufSize = uSize;
    }
    void Clear()
    {
        m_szWritePtr = NULL;
        m_szReadPtr = NULL;
        m_uBufSize = 0;
        m_cResCellArray.Remove(-1, -1);
        m_cOffsets.Remove(-1, -1);
    }
    void Free()
    {
        if (m_szDataBuf)
        {
            delete m_szDataBuf;
            m_szDataBuf = NULL;
        }
#ifndef DATASTREAM_FLAT_FREE
        Clear();
#else                                 // written out, for a file that needs this form (AoA_SceneSetup.cpp)
        m_szWritePtr = NULL;
        m_szReadPtr = NULL;
        m_uBufSize = 0;
        m_cResCellArray.Remove(-1, -1);
        m_cOffsets.Remove(-1, -1);
#endif
    }
    // take back the last lByteCount bytes written
    void RewindWrite(long lByteCount)
    {
#line 80
        AOA_ASSERT((m_szWritePtr - lByteCount) >= m_szDataBuf);
        m_szWritePtr -= lByteCount;
    }
    void Rewind(long lByteCount)
    {
#line 90
        AOA_ASSERT((m_szReadPtr - lByteCount) >= m_szDataBuf);
        m_szReadPtr -= lByteCount;
    }
    void Skip(long lByteCount)
    {
#line 98
        AOA_ASSERT((m_szReadPtr + lByteCount) < (m_szDataBuf + m_uBufSize));
        m_szReadPtr += lByteCount;
    }
    // skip a block whose size field comes next (placeholder name; always inlined)
    void SkipBlock()
    {
        uint32 uSkip;
        Read(uSkip);
        Skip(uSkip);
    }
    // the data at lOffset from the read position, or lStartIndex bytes in
    // (placeholder names; an out-of-line copy of the first is at 0x449800)
    char* GetReadPtr(long lOffset)
    {
#line 144
        AOA_ASSERT((uint32)(m_szReadPtr + lOffset) < (uint32)( m_szDataBuf + m_uBufSize));
        return m_szReadPtr + lOffset;
    }
    char* GetBuffer(long lStartIndex = 0)
    {
#line 136
        AOA_ASSERT((uint32)lStartIndex < m_uBufSize);
        return m_szDataBuf + lStartIndex;
    }
    void AdvanceWrite(uint32 uBytes) { m_szWritePtr += uBytes; }
    // the whole of an open file, uSize bytes, with a '\0' behind it (placeholder name)
    void ReadFile(FILE*& rpFile, uint32 uSize)
    {
        Alloc(uSize + 1);
        FILE* pFile = rpFile;
        AdvanceWrite(fread(m_szWritePtr, 1, uSize, pFile));
        char cEnd = '\0';
        WriteData(&cEnd, sizeof(cEnd));
    }
    uint32 GetWritten() const { return m_szWritePtr - m_szDataBuf; }
    // back to the start for reading, and for writing too if bWrite (0x449990)
    void Reset(bool bWrite)
    {
        m_szReadPtr = m_szDataBuf;
        if (bWrite)
        {
            m_szWritePtr = m_szDataBuf;
            m_cResCellArray.Remove(-1, -1);
            m_cOffsets.Remove(-1, -1);
        }
    }
    // a new buffer of uSize bytes (0x4498f0)
    void Alloc(uint32 uSize)
    {
        Free();
        m_szDataBuf = new char[uSize];
#line 581
        AOA_ASSERT(m_szDataBuf);
        m_uBufSize = uSize;
        m_szWritePtr = m_szDataBuf;
        m_szReadPtr = m_szDataBuf;
    }
    // bytes left to read (placeholder name)
    uint32 GetReadLeft() const { return (uint32)(m_szDataBuf + m_uBufSize - m_szReadPtr); }

    void WriteData(const void* pData, uint32 uDataSize)
    {
#line 174
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + uDataSize - m_szDataBuf ) <= m_uBufSize);
        memcpy(m_szWritePtr, pData, uDataSize);
        m_szWritePtr += uDataSize;
    }

    // the characters of a string and its terminator, without its length
    // (placeholder name)
    void WriteString(const char* pcStr)
    {
        uint32 uLen = strlen(pcStr) + 1;
#line 184
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + uLen - m_szDataBuf ) <= m_uBufSize);
        memcpy(m_szWritePtr, pcStr, uLen);
        m_szWritePtr += uLen;
    }

    void ReadData(void* pData, uint32 uDataSize)
    {
#line 195
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= uDataSize);
        memcpy(pData, m_szReadPtr, uDataSize);
        m_szReadPtr += uDataSize;
    }

    void Write(uint32 uInt)
    {
#line 215
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( uInt ) - m_szDataBuf ) < m_uBufSize);
        memcpy(m_szWritePtr, &uInt, sizeof(uInt));
        m_szWritePtr += sizeof(uInt);
    }

    void Read(uint32& ruInt)
    {
#line 225
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( ruInt ));
        memcpy(&ruInt, m_szReadPtr, sizeof(ruInt));
        m_szReadPtr += sizeof(ruInt);
    }

    // the string at the read position, in place (placeholder name)
    const char* ReadString()
    {
#line 204
        AOA_ASSERT(m_szReadPtr);
        const char* pcStr = m_szReadPtr;
        uint32 uLen = strlen(pcStr) + 1;
        m_szReadPtr += uLen;
        return pcStr;
    }

    // Probably overloads of Write and Read for unsigned long and short; they have names of
    // their own here so that DWORD arguments elsewhere keep going to the uint32 ones.
    void WriteULong(unsigned long uInt)
    {
#line 235
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( uInt ) - m_szDataBuf ) < m_uBufSize);
        memcpy(m_szWritePtr, &uInt, sizeof(uInt));
        m_szWritePtr += sizeof(uInt);
    }

    void ReadULong(unsigned long& ruInt)
    {
#line 245
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( ruInt ));
        memcpy(&ruInt, m_szReadPtr, sizeof(ruInt));
        m_szReadPtr += sizeof(ruInt);
    }

    void WriteShort(short iInt)
    {
#line 255
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((int32)(m_szWritePtr + sizeof( iInt ) - m_szDataBuf ) < (int32)m_uBufSize);
        memcpy(m_szWritePtr, &iInt, sizeof(iInt));
        m_szWritePtr += sizeof(iInt);
    }

    void ReadShort(short& iInt)
    {
#line 265
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( iInt ));
        memcpy(&iInt, m_szReadPtr, sizeof(iInt));
        m_szReadPtr += sizeof(iInt);
    }

    // the same for a byte
    void WriteByte(unsigned char ubVal)
    {
#line 295
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( ubVal ) - m_szDataBuf ) < m_uBufSize);
        *m_szWritePtr = ubVal;
        m_szWritePtr += sizeof(ubVal);
    }

    void ReadByte(unsigned char& ubVal)
    {
#line 305
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( ubVal ));
        ubVal = *m_szReadPtr;
        m_szReadPtr += sizeof(ubVal);
    }

    void Write(float fNum)
    {
#line 315
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( fNum ) - m_szDataBuf ) < m_uBufSize);
        *(float*)m_szWritePtr = fNum;
        m_szWritePtr += sizeof(fNum);
    }

    void Write(CStr& rcStr)
    {
#line 474
        AOA_ASSERT(m_szWritePtr);
        rcStr.Write(*this);
    }

    void Write(const SRect& rsRect)
    {
#line 393
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( SRect ) - m_szDataBuf ) < m_uBufSize);
        *(SRect*)m_szWritePtr = rsRect;
        m_szWritePtr += sizeof(SRect);
    }

    void Read(SRect& rsRect)
    {
#line 404
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( SRect ));
        rsRect = *(SRect*)m_szReadPtr;
        m_szReadPtr += sizeof(SRect);
    }

    void Write(const CXYZ_f& rcXYZ)
    {
#line 335
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( CXYZ_f ) - m_szDataBuf ) < m_uBufSize);
        *(CXYZ_f*)m_szWritePtr = rcXYZ;
        m_szWritePtr += sizeof(CXYZ_f);
    }

    // Reserve a uSize-byte size field and remember where it is; EndBlock
    // fills it in. Out-of-line copy at 0x4499e0.
    // Written with a few named locals: VC6 weighs the source, and a shorter body is expanded
    // in places where the original calls it.
    uint32 BeginBlock(uint32 uSize)
    {
        SDataMark sMark;
        uint32 uOff = m_szWritePtr - m_szDataBuf;
        sMark.uOff = uOff;
        sMark.uSize = uSize;
        char* szNext = m_szWritePtr;
        szNext = szNext + uSize;
        m_szWritePtr = szNext;
        uint32 uCellID = m_cResCellArray.Add(1, &sMark);
        return uCellID;
    }
    // the usual 4-byte size field (placeholder name). The extra level is what keeps
    // BeginBlock itself out of line in the systems' Write functions.
    uint32 BeginBlock() { return BeginBlock(sizeof(uint32)); }

    void RemoveCell(uint32 uCellID)
    {
#line 618
        AOA_ASSERT(uCellID < m_cResCellArray.GetCount());
        m_cResCellArray.Remove(uCellID, uCellID);
    }
    void WriteCell(uint32 uCellID, const void* pData, uint32 uSize)
    {
#line 626
        AOA_ASSERT(uCellID < m_cResCellArray.GetCount());
        SDataMark* psCell = &m_cResCellArray[uCellID];
#line 629
        AOA_ASSERT((psCell->uOff + uSize) <= m_uBufSize);
        memcpy(m_szDataBuf + psCell->uOff, pData, uSize);
    }

    // Fill in the size field BeginBlock reserved with the bytes written since,
    // and drop the cell (a copy is at 0x4d2280).
    uint32 EndBlock(uint32 uCellID)
    {
#line 671
        AOA_ASSERT(uCellID < m_cResCellArray.GetCount());
        SDataMark* psCell = &m_cResCellArray[uCellID];
        uint32 uSize = m_szWritePtr - psCell->uOff - psCell->uSize - m_szDataBuf;
        WriteCell(uCellID, &uSize, sizeof(uSize));
        RemoveCell(uCellID);
        return uSize;
    }

    void Read(float& rfNum)
    {
#line 325
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rfNum ));
        rfNum = *(float*)m_szReadPtr;
        m_szReadPtr += sizeof(rfNum);
    }

    void Read(CXYZ_f& rcXYZ)
    {
#line 345
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( CXYZ_f ));
        rcXYZ = *(CXYZ_f*)m_szReadPtr;
        m_szReadPtr += sizeof(CXYZ_f);
    }
    // a pair of floats (likewise)
    void ReadPair(SFloatPair& rcObj)
    {
#line 364
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rcObj ));
        rcObj = *(SFloatPair*)m_szReadPtr;
        m_szReadPtr += sizeof(rcObj);
    }
    // a direction (an overload of Read for a class of its own in the original)
    void ReadDir(CXYZ_f& rcObj)
    {
#line 383
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rcObj ));
        rcObj = *(CXYZ_f*)m_szReadPtr;
        m_szReadPtr += sizeof(rcObj);
    }

    void Read(CStr& rcStr)
    {
#line 482
        AOA_ASSERT(m_szReadPtr);
        rcStr.Read(*this);
    }

    void Write(const CRGB_f& rcRGB)
    {
#line 413
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( CRGB_f ) - m_szDataBuf ) < m_uBufSize);
        *(CRGB_f*)m_szWritePtr = rcRGB;
        m_szWritePtr += sizeof(CRGB_f);
    }
    void Read(CRGB_f& rcRGB)
    {
#line 423
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( CRGB_f ));
        rcRGB = *(CRGB_f*)m_szReadPtr;
        m_szReadPtr += sizeof(CRGB_f);
    }

    void Write(const SGfxColor& sObj)
    {
#line 432
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( sObj ) - m_szDataBuf ) < m_uBufSize);
        *(SGfxColor*)m_szWritePtr = sObj;
        m_szWritePtr += sizeof(sObj);
    }
    void Read(SGfxColor& rsRGB)
    {
#line 442
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( SRGB ));
        rsRGB = *(SGfxColor*)m_szReadPtr;
        m_szReadPtr += sizeof(SGfxColor);
    }

    // any other structure (0x4fb5b0 and 0x4fbb30 for a matrix)
    template <class T> void WriteObj(const T& cObj)
    {
#line 453
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( cObj ) - m_szDataBuf ) < m_uBufSize);
        *(T*)m_szWritePtr = cObj;
        m_szWritePtr += sizeof(cObj);
    }
    template <class T> void ReadObj(T& rcObj)
    {
#line 462
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rcObj ));
        rcObj = *(T*)m_szReadPtr;
        m_szReadPtr += sizeof(rcObj);
    }

    char*  m_szDataBuf;   // +0x00
    char*  m_szWritePtr;  // +0x04
    char*  m_szReadPtr;   // +0x08
    uint32 m_uBufSize;    // +0x0c
    CVarArray<SDataMark> m_cResCellArray;      // +0x10 (roles unknown)
    CVarArray<uint32>    m_cOffsets;    // +0x24
};

#endif
