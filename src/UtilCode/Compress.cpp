// Original file name unknown (UtilCode).
// FLAGS: /ML /W3 /GX /O2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <stdlib.h>
#include <string.h>
#include "Compress.hpp"

#define COMP_WORK_SIZE 0x10000

// FUNCTION: 0x56c680
CCompress::CCompress()
{
    memset(this, 0, sizeof(*this));
    m_pbWork = new BYTE[COMP_WORK_SIZE];
    m_pbUnk00 = new BYTE[1];
}

// FUNCTION: 0x56c6b0
CCompress::~CCompress()
{
    if (m_pbWork != NULL)
    {
        delete [] m_pbWork;
        m_pbWork = NULL;
    }
    if (m_pbUnk00 != NULL)
    {
        delete [] m_pbUnk00;
        m_pbUnk00 = NULL;
    }
}

// FUNCTION: 0x56c6f0
BYTE* CCompress::Compress(BYTE* pbSrc, unsigned int* puLen, bool bFlag, bool bCrc, bool bMultiPass)
{
    unsigned int uLen = *puLen;
    if (uLen == 0)
        return pbSrc;

    m_bPasses = 0;
    m_bRatio = 1;
    m_bCrc = true;
    if (bCrc)
        m_wCrc = CalcCrc16(pbSrc, uLen, 0);

    unsigned int uPrev = uLen;
    BYTE* pbCur = Pass(pbSrc, &uLen, bFlag, 0);

    if (uPrev < uLen - 1)
    {
        // compressing made it bigger: store the data as is
        uLen = uPrev;
        if (bCrc)
        {
            delete [] pbCur;
            BYTE* pbOut = new BYTE[uLen + 3];
            memcpy(pbOut, pbSrc, uLen);
            delete [] pbSrc;
            *(WORD*)&pbOut[uLen] = m_wCrc;
            pbOut[uLen + 2] = (bFlag ? COMP_FLAG : 0) + COMP_STORED + COMP_HAS_CRC;
            *puLen = uLen + 3;
            return pbOut;
        }
        delete [] pbCur;
        BYTE* pbOut = new BYTE[uLen + 1];
        memcpy(pbOut, pbSrc, uLen);
        delete [] pbSrc;
        pbOut[uLen] = (bFlag ? COMP_FLAG : 0) + COMP_STORED;
        *puLen = uLen + 1;
        return pbOut;
    }

    delete [] pbSrc;
    m_bRatio = __max(uPrev / uLen + 1, m_bRatio);
    if (!bMultiPass)
    {
        m_bPasses++;
    }
    else
    {
        for (;;)
        {
            uPrev = uLen;
            BYTE* pbNext = Pass(pbCur, &uLen, bFlag, 0);
            m_bRatio = __max(uPrev / uLen + 1, m_bRatio);
            m_bPasses++;
            if (uPrev <= uLen || m_bPasses >= 3)
            {
                uLen = uPrev;
                delete [] pbNext;
                break;
            }
            delete [] pbCur;
            pbCur = pbNext;
        }
    }

    BYTE* pbOut;
    if (bCrc)
    {
        pbOut = new BYTE[uLen + 3];
        memcpy(pbOut, pbCur, uLen);
        pbOut[uLen + 2] = (m_bRatio << 4) + m_bPasses | COMP_HAS_CRC;
        if (bFlag)
            pbOut[uLen + 2] |= COMP_FLAG;
        *(WORD*)&pbOut[uLen] = m_wCrc;
        uLen += 3;
    }
    else
    {
        pbOut = new BYTE[uLen + 1];
        memcpy(pbOut, pbCur, uLen);
        pbOut[uLen] = (m_bRatio << 4) + m_bPasses;
        if (bFlag)
            pbOut[uLen] |= COMP_FLAG;
        uLen++;
    }
    delete [] pbCur;
    *puLen = uLen;
    return pbOut;
}

// FUNCTION: 0x56c9c0
void CCompress::CompressInPlace(BYTE* pbBuf, unsigned int* puLen, bool bFlag, bool bCrc, bool bMultiPass)
{
    unsigned int uLen = *puLen;
    m_bPasses = 0;
    m_bRatio = 1;
    if (bCrc)
    {
        m_bCrc = true;
        m_wCrc = CalcCrc16(pbBuf, uLen, 0);
    }
    else
    {
        m_bCrc = false;
    }

    unsigned int uPrev = uLen;
    BYTE* pbCur = Pass(pbBuf, &uLen, bFlag, 0);
    if (pbCur == NULL)
        return;

    if (uPrev < uLen - 1)
    {
        // compressing made it bigger: leave the data as is
        uLen = uPrev;
        delete [] pbCur;
        if (bCrc)
        {
            *(WORD*)&pbBuf[uLen] = m_wCrc;
            pbBuf[uLen + 2] = (BYTE)(bFlag ? COMP_FLAG : 0) + COMP_STORED + COMP_HAS_CRC;
            *puLen = uLen + 3;
            return;
        }
        pbBuf[uLen] = (BYTE)(bFlag ? COMP_FLAG : 0) + COMP_STORED;
        *puLen = uLen + 1;
        return;
    }

    m_bRatio = __max(uPrev / uLen + 1, m_bRatio);
    if (!bMultiPass)
    {
        m_bPasses++;
    }
    else
    {
        for (;;)
        {
            uPrev = uLen;
            BYTE* pbNext = Pass(pbCur, &uLen, bFlag, 0);
            m_bRatio = __max(uPrev / uLen + 1, m_bRatio);
            m_bPasses++;
            if (uPrev <= uLen || m_bPasses >= 3)
            {
                uLen = uPrev;
                delete [] pbNext;
                break;
            }
            delete [] pbCur;
            pbCur = pbNext;
        }
    }

    if (bCrc)
    {
        memcpy(pbBuf, pbCur, uLen);
        pbBuf[uLen + 2] = (m_bRatio << 4) + m_bPasses | COMP_HAS_CRC;
        if (bFlag)
            pbBuf[uLen + 2] |= COMP_FLAG;
        *(WORD*)&pbBuf[uLen] = m_wCrc;
        uLen += 3;
    }
    else
    {
        memcpy(pbBuf, pbCur, uLen);
        pbBuf[uLen] = (m_bRatio << 4) + m_bPasses;
        if (bFlag)
            pbBuf[uLen] |= COMP_FLAG;
        uLen++;
    }
    delete [] pbCur;
    *puLen = uLen;
}
