// Small helpers for texts and files (0x56d610-0x56d690). The file name is a placeholder. They were not in Cipher.cpp: the
// seed counter of Random.hpp in that file has a start value, so VC6 would have put it behind s_acWord. The exe has nothing
// behind s_acWord and four unused bytes in front of it, so s_acWord belongs to a file that was linked after Cipher.cpp.
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <string.h>
#include <stdio.h>
#include <ctype.h>

// FUNCTION: AOA_2_8_0 0x56d610
void StrUpper(char* pcStr)
{
    unsigned int uLen = strlen(pcStr);
    for (unsigned int i = 0; i < uLen; i++)
        pcStr[i] = toupper(pcStr[i]);
}

// FUNCTION: AOA_2_8_0 0x56d650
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

// GLOBAL: AOA_2_8_0 0x608ff4
static char s_acWord[0x400];        // the word found last

// Finds word iWord of pcLine (words are split at white space; one in quotes may
// hold some) and copies it to pcWord too when given. Placeholder name.
// FUNCTION: AOA_2_8_0 0x56d690
// ?GetWord@@YAPADHPBDPADI@Z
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
