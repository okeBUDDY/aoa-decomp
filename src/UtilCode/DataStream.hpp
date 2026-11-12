// Serialization buffer (original: ..\..\Src\UtilCode\DataStream.hpp)
// Assert text and line numbers come from the exe; the rest of the file is not recovered yet,
// so #line pins each assert to its original line.
#ifndef DATASTREAM_HPP
#define DATASTREAM_HPP

#include <string.h>
#include "AoAAssert.hpp"
#include "Str.hpp"

typedef unsigned int uint32;

class CDataStream
{
public:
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
};

#endif
