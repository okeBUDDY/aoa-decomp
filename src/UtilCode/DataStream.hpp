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
    CDataStream()
    {
        m_szDataBuf = NULL;
        m_cResCellArray.SetGrowBy(10);
        m_cResCellArray.SetSimpleCopy(true);
        m_cOffsets.SetGrowBy(10);
        m_cOffsets.SetSimpleCopy(true);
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
        *(uint32*)m_szWritePtr = uInt;
        m_szWritePtr += sizeof(uInt);
    }

    void Read(uint32& ruInt)
    {
#line 225
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( ruInt ));
        ruInt = *(uint32*)m_szReadPtr;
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
        m_szWritePtr += uSize;
        sMark.uSize = uSize;
        return m_cResCellArray.Add(1, &sMark);
    }
    uint32 EndBlock(uint32 uCellID);    // 0x4d2280 (defined in AoA_ShipSystem.cpp)

    void RemoveCell(uint32 uCellID)
    {
#line 618
        AOA_ASSERT(uCellID < m_cResCellArray.GetCount());
        m_cResCellArray.Remove(uCellID, uCellID);
    }
    void WriteCell(SDataMark* psCell, const void* pData, uint32 uSize)
    {
#line 629
        AOA_ASSERT((psCell->uOff + uSize) <= m_uBufSize);
        memcpy(m_szDataBuf + psCell->uOff, pData, uSize);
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
