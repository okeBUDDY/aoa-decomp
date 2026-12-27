// CCipher (0x56d250-0x56d5f0) and small helpers for texts and files. Original file name unknown (UtilCode). In the exe
// the key stands behind the texts of CCompress::DoDecompress; VC6 puts a table in front of a file's own texts, so this
// was another file than Compress.cpp. Whether the helpers were in a third one is not known.
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "Comm.hpp"
#include "Random.hpp"

// The key that Encrypt and Decrypt take when they get none.
BYTE g_abCipherKey[256] =       // 0x5e1548
{
    0x2a, 0x40, 0x28, 0x1c, 0xf9, 0x26, 0x3a, 0x9e, 0xf3, 0xc4, 0xa6, 0xc6, 0xf1, 0x53, 0x6f, 0xa1,
    0x1b, 0x3c, 0xa8, 0x94, 0x1e, 0x30, 0xd0, 0x12, 0x29, 0xec, 0xbb, 0xb9, 0x5c, 0x7f, 0x0d, 0xde,
    0xb4, 0x3e, 0x68, 0x24, 0x16, 0x70, 0x39, 0xe8, 0xb0, 0xdf, 0xc9, 0x74, 0x6c, 0xe7, 0xfe, 0x6e,
    0xce, 0x4b, 0xb5, 0x03, 0x2b, 0xd5, 0x62, 0x6d, 0x5d, 0x88, 0x64, 0x13, 0xc5, 0x84, 0x09, 0x89,
    0x95, 0xf0, 0x31, 0x69, 0x57, 0xa5, 0xb1, 0x46, 0x5b, 0x3d, 0xaa, 0xd7, 0xef, 0x2d, 0xae, 0x22,
    0x5a, 0x91, 0x4c, 0xdd, 0x14, 0x48, 0xc3, 0xf4, 0x9d, 0xcd, 0xf8, 0x17, 0x38, 0x5f, 0x18, 0xc2,
    0x65, 0xe5, 0x96, 0x19, 0x78, 0x23, 0x44, 0x7c, 0x15, 0x8d, 0x4e, 0x20, 0x21, 0xb2, 0x4f, 0x8f,
    0xe1, 0xbc, 0x81, 0x25, 0x5e, 0x7b, 0xe0, 0x72, 0x52, 0x1f, 0x00, 0x50, 0xd1, 0x0f, 0x43, 0x92,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

// FUNCTION: 0x56d250 ?Init@CCipher@@QAEXPBE@Z
void CCipher::Init(const BYTE* pbKey)
{
    if (pbKey == NULL)
    {
        // every value once, shuffled
        CRandom cRandom;
        int i;
        for (i = 0; i < 256; i++)
            m_abState[i] = i;
        for (i = 0; i < 256; i++)
        {
            BYTE bOther = cRandom.RandRange(i, 255);
            BYTE bSave = m_abState[i];
            m_abState[i] = m_abState[bOther];
            m_abState[bOther] = bSave;
        }
    }
    else
        memcpy(m_abState, pbKey, sizeof(m_abState));
}

// FUNCTION: 0x56d400 ?Encrypt@CCipher@@QAEXPAEIPBE@Z
void CCipher::Encrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey)
{
    if (uLen < 2)
        return;
    const BYTE* pbK = m_abState;
    if (pbKey != NULL)
        pbK = pbKey;
    uLen--;
    BYTE bA, bOld;
    unsigned int i = 0;
    do
    {
        bA = pbK[(BYTE)(i + 3)] + pbData[i];
        bOld = bA;
        bA ^= (pbK[(BYTE)(i + 4)] + pbData[i + 1]) ^ pbK[(BYTE)i];
        pbData[i + 1] = bA;
        pbData[i] = pbK[(BYTE)(i + 1)] ^ bOld ^ bA;
        i++;
    } while (i < uLen);
    int j = uLen - 1;
    do
    {
        bA = pbData[j];
        bOld = bA;
        bA ^= pbK[(BYTE)(j + 2)] ^ pbData[j + 1];
        pbData[j + 1] = bA;
        pbData[j] = pbK[(BYTE)(j + 3)] ^ bOld ^ bA;
        j--;
    } while (j != 0);
}

// FUNCTION: 0x56d4f0 ?Decrypt@CCipher@@QAEXPAEIPBE@Z
void CCipher::Decrypt(BYTE* pbData, unsigned int uLen, const BYTE* pbKey)
{
    if (uLen < 2)
        return;
    uLen--;
    const BYTE* pbK = m_abState;
    if (pbKey != NULL)
        pbK = pbKey;
    BYTE bA, bOld;
    unsigned int i = 1;
    do
    {
        bA = pbData[i + 1];
        bOld = bA;
        bA ^= pbData[i] ^ pbK[(BYTE)(i + 3)];
        pbData[i] = bA;
        pbData[i + 1] = pbK[(BYTE)(i + 2)] ^ bOld ^ bA;
        i++;
    } while (uLen - 1 >= i);
    i = uLen - 1;
    do
    {
        bA = pbData[i + 1];
        bOld = bA;
        bA ^= pbData[i] ^ pbK[(BYTE)(i + 1)];
        pbData[i] = bA - pbK[(BYTE)(i + 3)];
        pbData[i + 1] = (pbK[(BYTE)i] ^ bOld ^ bA) - pbK[(BYTE)(i + 4)];
        i--;
    } while (i != -1);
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
