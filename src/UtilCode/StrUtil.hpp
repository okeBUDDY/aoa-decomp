// Small helpers for texts and files (StrUtil.cpp).
#ifndef STR_UTIL_HPP
#define STR_UTIL_HPP

#include <stdio.h>

void StrUpper(char* pcStr);    // 0x56D610
long GetFileLength(FILE* pf);  // 0x56D650
// Word iWord of a line. It goes to pcWord, or to a static text without one.
char* GetWord(int iWord, const char* pcLine, char* pcWord,
              unsigned int uMax);  // 0x56D690

#endif
