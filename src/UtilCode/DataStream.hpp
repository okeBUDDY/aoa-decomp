// Serialization buffer (original: ..\..\Src\UtilCode\DataStream.hpp)
// Assert text and line numbers come from the exe; the rest of the file is not recovered yet,
// so #line pins each assert to its original line.
#ifndef DATASTREAM_HPP
#define DATASTREAM_HPP

#include <string.h>
#include "AoAAssert.hpp"
#include "Str.hpp"
#include "VarArray.hpp"
#include "XYZ.hpp"
#include "Rect.hpp"

typedef unsigned int uint32;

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
        {
            m_szDataBuf = new char[uSize];
            m_uBufSize = uSize;
        }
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
    // the same with a check of the buffer
    void SetBuffer(char* szBuffer, uint32 uSize)
    {
#line 565
        AOA_ASSERT(szBuffer);
        Attach(szBuffer, uSize);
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
        Clear();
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

    void Write(float fFloat)
    {
#line 315
        AOA_ASSERT(m_szWritePtr);
        AOA_ASSERT((uint32)(m_szWritePtr + sizeof( fFloat ) - m_szDataBuf ) < m_uBufSize);
        *(float*)m_szWritePtr = fFloat;
        m_szWritePtr += sizeof(fFloat);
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
    uint32 BeginBlock(uint32 uSize)
    {
        SDataMark sMark;
        sMark.uOff = m_szWritePtr - m_szDataBuf;
        sMark.uSize = uSize;
        m_szWritePtr += uSize;
        return m_cResCellArray.Add(sMark);
    }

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

    void Read(float& rfFloat)
    {
#line 325
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rfFloat ));
        rfFloat = *(float*)m_szReadPtr;
        m_szReadPtr += sizeof(rfFloat);
    }

    void Read(CXYZ_f& rcXYZ)
    {
#line 345
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( CXYZ_f ));
        rcXYZ = *(CXYZ_f*)m_szReadPtr;
        m_szReadPtr += sizeof(CXYZ_f);
    }

    void Read(CStr& rcStr)
    {
#line 482
        AOA_ASSERT(m_szReadPtr);
        rcStr.Read(*this);
    }

    char*  m_szDataBuf;   // +0x00
    char*  m_szWritePtr;  // +0x04
    char*  m_szReadPtr;   // +0x08
    uint32 m_uBufSize;    // +0x0c
    CVarArray<SDataMark> m_cResCellArray;      // +0x10 (roles unknown)
    CVarArray<uint32>    m_cOffsets;    // +0x24
};

#endif
