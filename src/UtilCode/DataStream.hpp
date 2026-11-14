// Serialization buffer (original: ..\..\Src\UtilCode\DataStream.hpp)
// Assert text and line numbers come from the exe; the rest of the file is not recovered yet,
// so #line pins each assert to its original line.
#ifndef DATASTREAM_HPP
#define DATASTREAM_HPP

#include <string.h>
#include "AoAAssert.hpp"
#include "Str.hpp"
#include "VarArray.hpp"

typedef unsigned int uint32;

struct SDataMark                    // 8-byte element of CDataStream's first array; fields unknown
{
    uint32 m_uUnk00;
    uint32 m_uUnk04;
};

class CDataStream
{
public:
    CDataStream()
    {
        m_szDataBuf = NULL;
        m_cMarks.SetGrowBy(10);
        m_cMarks.SetSimpleCopy(true);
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
        m_cMarks.Remove(-1, -1);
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

    void Read(float& rfFloat)
    {
#line 325
        AOA_ASSERT(m_szReadPtr);
        AOA_ASSERT((uint32)( m_szDataBuf + m_uBufSize - m_szReadPtr ) >= sizeof( rfFloat ));
        rfFloat = *(float*)m_szReadPtr;
        m_szReadPtr += sizeof(rfFloat);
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
    CVarArray<SDataMark> m_cMarks;      // +0x10 (roles unknown)
    CVarArray<uint32>    m_cOffsets;    // +0x24
};

#endif
