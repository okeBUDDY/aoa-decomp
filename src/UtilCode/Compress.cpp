// Original file name unknown (UtilCode). No __FILE__ string survives for it.
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "Compress.hpp"
#include "Comm.hpp"
#include "LogFile.hpp"

#define COMP_WORK_SIZE 0x10000

// FUNCTION: AOA_2_8_0 0x56c680
CCompress::CCompress()
{
    memset(this, 0, sizeof(*this));
    m_pbWork = new BYTE[COMP_WORK_SIZE];
    m_pbUnk00 = new BYTE[1];
}

// FUNCTION: AOA_2_8_0 0x56c6b0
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

// FUNCTION: AOA_2_8_0 0x56c6f0
BYTE* CCompress::Compress(BYTE* pbSrc, unsigned int* puLen, bool bFlag, bool bCrc, bool bMultiPass)
{
    unsigned int uPrev = *puLen;
    unsigned int uLen = uPrev;
    if (uPrev == 0)
        return pbSrc;

    m_bPasses = 0;
    m_bRatio = 1;
    m_bCrc = true;
    if (bCrc)
    {
        m_wCrc = CalcCrc16(pbSrc, uLen, 0);
        uPrev = uLen;
    }

    BYTE* pbCur = Pass(pbSrc, &uLen, bFlag, false);

    if (uPrev < uLen - 1)
    {
        uLen = uPrev;
        if (bCrc)
        {
            delete [] pbCur;
            pbCur = new BYTE[uLen + 3];
            memcpy(pbCur, pbSrc, uLen);
            delete [] pbSrc;
            *(WORD*)&pbCur[uLen] = m_wCrc;
            pbCur[uLen + 2] = bFlag ? COMP_FLAG + COMP_STORED + COMP_HAS_CRC : COMP_STORED + COMP_HAS_CRC;
            uLen += 3;
        }
        else
        {
            delete [] pbCur;
            pbCur = new BYTE[uLen + 1];
            memcpy(pbCur, pbSrc, uLen);
            delete [] pbSrc;
            pbCur[uLen] = bFlag ? COMP_FLAG + COMP_STORED : COMP_STORED;
            uLen++;
        }
        *puLen = uLen;
        return pbCur;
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
            BYTE* pbNext = Pass(pbCur, &uLen, bFlag, false);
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

// FUNCTION: AOA_2_8_0 0x56c9c0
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
    BYTE* pbCur = Pass(pbBuf, &uLen, bFlag, false);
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
            pbBuf[uLen + 2] = bFlag ? COMP_FLAG + COMP_STORED + COMP_HAS_CRC : COMP_STORED + COMP_HAS_CRC;
            uLen += 3;
        }
        else
        {
        pbBuf[uLen] = bFlag ? COMP_FLAG + COMP_STORED : COMP_STORED;
        uLen++;
        }
        *puLen = uLen;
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
            BYTE* pbNext = Pass(pbCur, &uLen, bFlag, false);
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

// FUNCTION: AOA_2_8_0 0x56cc00
char* CCompress::Expand(char* pcBuf, unsigned int* puLen)
{
    unsigned int uLen = *puLen;
    SCompTrailer* psTrailer = (SCompTrailer*)&pcBuf[uLen - 1];
    m_bRatio = psTrailer->uRatio;
    m_bPasses = psTrailer->uPasses;
    m_bFlag = psTrailer->bFlag;
    m_bCrc = psTrailer->bCrc;
    uLen--;
    if (m_bCrc)
    {
        m_wCrc = ((WORD*)psTrailer)[-1];
        uLen -= 2;
    }
    if (m_bPasses)
    {
        BYTE* pbData = DoDecompress((BYTE*)pcBuf, &uLen, m_bFlag, m_bRatio, true);
        for (BYTE i = 1; i < m_bPasses; i++)
            pbData = DoDecompress(pbData, &uLen, m_bFlag, m_bRatio, true);
        pcBuf = new char[uLen];
        memcpy(pcBuf, pbData, uLen);
        delete [] pbData;
    }
    if (m_bCrc && CalcCrc16((BYTE*)pcBuf, uLen, 0) != m_wCrc)
    {
        m_bCrc = false;
        *puLen = uLen;
        return pcBuf;
    }
    *puLen = uLen;
    return pcBuf;
}

// FUNCTION: AOA_2_8_0 0x56cd30
void CCompress::Decompress(BYTE* pbBuf, unsigned int* puLen, unsigned int uMax)
{
    unsigned int uLen = *puLen;
    SCompTrailer* psTrailer = (SCompTrailer*)&pbBuf[uLen - 1];
    m_bRatio = psTrailer->uRatio;
    m_bPasses = psTrailer->uPasses;
    m_bFlag = psTrailer->bFlag;
    m_bCrc = psTrailer->bCrc;
    uLen--;
    if (m_bCrc)
    {
        m_wCrc = ((WORD*)psTrailer)[-1];
        uLen -= 2;
    }
    BYTE* pbData = new BYTE[uLen + 1];
    memcpy(pbData, pbBuf, uLen);
    if (m_bPasses)
    {
        pbData = DoDecompress(pbData, &uLen, m_bFlag, m_bRatio, true);
        if (uLen >= uMax)
        {
            delete [] pbData;
            m_bCrc = false;
            return;
        }
        for (BYTE i = 1; i < m_bPasses; i++)
        {
            pbData = DoDecompress(pbData, &uLen, m_bFlag, m_bRatio, true);
            if (uLen >= uMax)
                break;
        }
    }
    if (uLen >= uMax)
    {
        delete [] pbData;
        m_bCrc = false;
        return;
    }
    memcpy(pbBuf, pbData, uLen);
    if (m_bCrc && CalcCrc16(pbData, uLen, 0) != m_wCrc)
        m_bCrc = false;
    delete [] pbData;
    *puLen = uLen;
}

// The Predictor scheme of RFC 1978: a table remembers which byte came last after
// the bytes before it; a flag bit says that it was right again.
// FUNCTION: AOA_2_8_0 0x56cea0
BYTE* CCompress::Pass(BYTE* pbSrc, unsigned int* puLen, bool bFlag, bool bFree)
{
    BYTE* pbOut = new BYTE[*puLen + (*puLen + 7) / 8];
    BYTE* pbDest = pbOut;
    BYTE* pbIn = pbSrc;
    if (bFlag)
    {
        memset(m_pbWork, 0, 0x100);
        m_wHash = 0;
        while (*puLen)
        {
            BYTE* pbFlags = pbOut++;
            int iFlags = 0;
            int iMask = 1;
            for (unsigned int i = 0; i < 8; i++, iMask <<= 1)
            {
                if (*puLen == 0)
                    break;
                if (m_pbWork[m_wHash] == *pbIn)
                    iFlags |= iMask;
                else
                {
                    m_pbWork[m_wHash] = *pbIn;
                    *pbOut++ = *pbIn;
                }
                m_wHash = (BYTE)((m_wHash << 2) ^ *pbIn);
                pbIn++;
                (*puLen)--;
            }
            *pbFlags = iFlags;
        }
    }
    else
    {
        memset(m_pbWork, 0, COMP_WORK_SIZE);
        m_wHash = 0;
        while (*puLen)
        {
            BYTE* pbFlags = pbOut++;
            int iFlags = 0;
            int iMask = 1;
            for (unsigned int i = 0; i < 8; i++, iMask <<= 1)
            {
                if (*puLen == 0)
                    break;
                if (m_pbWork[m_wHash] == *pbIn)
                    iFlags |= iMask;
                else
                {
                    m_pbWork[m_wHash] = *pbIn;
                    *pbOut++ = *pbIn;
                }
                m_wHash = (m_wHash << 4) ^ *pbIn;
                pbIn++;
                (*puLen)--;
            }
            *pbFlags = iFlags;
        }
    }
    *puLen = pbOut - pbDest;
    if (bFree)
        delete [] pbSrc;
    return pbDest;
}

// FUNCTION: AOA_2_8_0 0x56d030
BYTE* CCompress::DoDecompress(BYTE* pbSrc, unsigned int* puLen, bool bFlag, BYTE bRatio, bool bFree)
{
    int iFlags;
    BYTE* pbIn = pbSrc;
    int iMax = (bRatio + 1) * *puLen + 1;
    BYTE* pbOut = new BYTE[iMax];
    BYTE* pbDest = pbOut;
    m_wHash = 0;
    if (bFlag)
    {
        memset(m_pbWork, 0, 0x100);
        for (;;)
        {
            iFlags = *pbIn++;
            int iMask = 1;
            for (unsigned int i = 0; i < 8; i++, iMask <<= 1)
            {
                if (iFlags & iMask)
                    *pbOut = m_pbWork[m_wHash];
                else
                {
                    if (--*puLen == 0)
                    {
                        *puLen = pbOut - pbDest;
                        if (bFree)
                            delete [] pbSrc;
                        return pbDest;
                    }
                    m_pbWork[m_wHash] = *pbIn++;
                    *pbOut = pbIn[-1];
                }
                m_wHash = (BYTE)((m_wHash << 2) ^ *pbOut);
                pbOut++;
                if (pbOut - pbDest >= iMax)
                {
                    g_cLog.Printf("PANIC!!! CCompress::DoDecompress Trying to overflow! <1>");
                    *puLen = pbOut - pbDest;
                    if (bFree)
                        delete [] pbSrc;
                    return pbDest;
                }
            }
            if (--*puLen == 0)
            {
                *puLen = pbOut - pbDest;
                if (bFree)
                    delete [] pbSrc;
                return pbDest;
            }
        }
    }
    else
    {
        memset(m_pbWork, 0, COMP_WORK_SIZE);
        for (;;)
        {
            iFlags = *pbIn++;
            int iMask = 1;
            for (unsigned int i = 0; i < 8; i++, iMask <<= 1)
            {
                if (iFlags & iMask)
                    *pbOut = m_pbWork[m_wHash];
                else
                {
                    if (--*puLen == 0)
                    {
                        *puLen = pbOut - pbDest;
                        if (bFree)
                            delete [] pbSrc;
                        return pbDest;
                    }
                    m_pbWork[m_wHash] = *pbIn++;
                    *pbOut = pbIn[-1];
                }
                m_wHash = (m_wHash << 4) ^ *pbOut;
                pbOut++;
                if (pbOut - pbDest >= iMax)
                {
                    g_cLog.Printf("PANIC!!! CCompress::DoDecompress Trying to overflow! <2>");
                    *puLen = pbOut - pbDest;
                    if (bFree)
                        delete [] pbSrc;
                    return pbDest;
                }
            }
            if (--*puLen == 0)
            {
                *puLen = pbOut - pbDest;
                if (bFree)
                    delete [] pbSrc;
                return pbDest;
            }
        }
    }
}
