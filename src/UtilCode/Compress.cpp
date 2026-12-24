// Original file name unknown (UtilCode). No __FILE__ string survives for it, but
// its data (the DoDecompress messages, then the cipher key g_abCipherKey) and
// code run on unbroken: CCompress, then CCipher (0x56d250-0x56d5f0), then small
// helpers (StrUpper 0x56d610, GetFileLength 0x56d650, CalcCrc16 0x56d850).
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "Compress.hpp"
#include "Comm.hpp"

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

// FUNCTION: 0x56d5d0 ?Encrypt@CCipher@@QAEXPAEI@Z
void CCipher::Encrypt(BYTE* pbData, unsigned int uLen)
{
    Encrypt(pbData, uLen, g_abCipherKey);
}

// FUNCTION: 0x56d5f0 ?Decrypt@CCipher@@QAEXPAEI@Z
void CCipher::Decrypt(BYTE* pbData, unsigned int uLen)
{
    Decrypt(pbData, uLen, g_abCipherKey);
}

// FUNCTION: 0x56d610
void StrUpper(char* pcStr)
{
    unsigned int uLen = strlen(pcStr);
    for (unsigned int i = 0; i < uLen; i++)
        pcStr[i] = toupper(pcStr[i]);
}

// FUNCTION: 0x56d650
long GetFileLength(FILE* pf)
{
    fpos_t posOld;
    fpos_t posEnd;
    fgetpos(pf, &posOld);
    fseek(pf, 0, SEEK_END);
    fgetpos(pf, &posEnd);
    fsetpos(pf, &posOld);
    return (long)posEnd;
}

static char s_acWord[0x400];        // 0x608ff4 the word found last

// Finds word iWord of pcLine (words are split at white space; one in quotes may
// hold some) and copies it to pcWord too when given. Placeholder name.
// FUNCTION: 0x56d690 ?GetWord@@YAPADHPBDPADI@Z
char* GetWord(int iWord, const char* pcLine, char* pcWord, unsigned int uMax)
{
    int iPos = 0;
    if ((int)uMax > 0x3ff)
        uMax = 0x3ff;
    else if ((int)uMax <= 0)
    {
        if (pcWord)
            *pcWord = '\0';
        s_acWord[0] = '\0';
        return s_acWord;
    }

    while (pcLine[iPos] && isspace(pcLine[iPos]))
        iPos++;
    for (unsigned int i = 0; i < (unsigned int)iWord; i++)
    {
        while (pcLine[iPos] && isspace(pcLine[iPos]))
            iPos++;
        if (pcLine[iPos] == '"')
        {
            iPos++;
            while (pcLine[iPos] && pcLine[iPos] != '"')
                iPos++;
            iPos++;
            while (pcLine[iPos] && isspace(pcLine[iPos]))
                iPos++;
        }
        else
        {
            while (pcLine[iPos] && !isspace(pcLine[iPos]))
                iPos++;
        }
        while (pcLine[iPos] && isspace(pcLine[iPos]))
            iPos++;
    }

    int iEnd;
    if (pcLine[iPos] == '"')
    {
        iPos++;
        iEnd = iPos;
        while (pcLine[iEnd] && pcLine[iEnd] != '"')
            iEnd++;
    }
    else
    {
        iEnd = iPos;
        while (pcLine[iEnd] && !isspace(pcLine[iEnd]))
            iEnd++;
    }
    unsigned int uLen = iEnd - iPos;
    if (uLen < uMax)
    {
        strncpy(s_acWord, &pcLine[iPos], uLen);
        s_acWord[uLen] = '\0';
        if (pcWord)
            strncpy(pcWord, s_acWord, uLen + 1);
    }
    else
    {
        s_acWord[0] = '\0';
        if (pcWord)
            *pcWord = '\0';
    }
    return s_acWord;
}

// FUNCTION: 0x56d400 ?Encrypt@CCipher@@QAEXPAEIPBE@Z
// Near-miss: same structure; the original keeps bA on the stack and the index in eax.
void CCipher::Encrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey)
{
    if (uLen < 2)
        return;
    const BYTE* pbK = m_abState;
    if (pbKey != NULL)
        pbK = pbKey;
    uLen--;
    unsigned int i = 0;
    do
    {
        BYTE bA = pbK[(BYTE)(i + 3)] + pbData[i];
        BYTE bB = bA ^ (BYTE)(pbK[(BYTE)(i + 4)] + pbData[i + 1]) ^ pbK[(BYTE)i];
        pbData[i + 1] = bB;
        pbData[i] = pbK[(BYTE)(i + 1)] ^ bA ^ bB;
        i++;
    } while (i < uLen);
    int j = uLen - 1;
    do
    {
        BYTE bC = pbData[j] ^ pbK[(BYTE)(j + 2)] ^ pbData[j + 1];
        pbData[j + 1] = bC;
        pbData[j] = pbK[(BYTE)(j + 3)] ^ pbData[j] ^ bC;
        j--;
    } while (j != 0);
}

// FUNCTION: 0x56d4f0 ?Decrypt@CCipher@@QAEXPAEIPBE@Z
// Near-miss like Encrypt: the original keeps uLen in edx and the index in ecx, spilling uLen.
void CCipher::Decrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey)
{
    if (uLen < 2)
        return;
    uLen--;
    const BYTE* pbK = m_abState;
    if (pbKey != NULL)
        pbK = pbKey;
    uLen--;
    unsigned int i = 1;
    do
    {
        BYTE bD = pbData[i + 1];
        BYTE bE = pbData[i];
        BYTE bA = bE ^ bD ^ pbK[(BYTE)(i + 3)];
        pbData[i] = bA;
        pbData[i + 1] = pbK[(BYTE)(i + 2)] ^ bD ^ bA;
        i++;
    } while (i <= uLen);
    unsigned int j = uLen;
    do
    {
        BYTE bE = pbData[j];
        BYTE bD = pbData[j + 1];
        BYTE bC = bD ^ (pbK[(BYTE)(j + 1)] ^ bE);
        pbData[j] = bC - pbK[(BYTE)(j + 3)];
        pbData[j + 1] = (pbK[(BYTE)j] ^ bD ^ bC) - pbK[(BYTE)(j + 4)];
        j--;
    } while (j != (unsigned int)-1);
}
