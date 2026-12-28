// Splits a text into words. Original file name unknown (UtilCode, linked just
// after LogFile.cpp).
// clang-format off: tools/check.py reads the row whole
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
// clang-format on
#if AOA_VERSION >= AOA_2_9_2
#include <new>  // 2.9.2 has a header of the C++ library here
#endif
#include <string.h>
#include "StrParser.hpp"

// FUNCTION: AOA_2_8_0 0x569B00
// ??0CStrParser@@QAE@XZ
CStrParser::CStrParser() : m_cUnusedChars(true) { Init(); }

// FUNCTION: AOA_2_8_0 0x569BC0
// ??0CStrParser@@QAE@PBD@Z
CStrParser::CStrParser(const char* pcText) : m_cUnusedChars(true) {
  Init();
  PutText(pcText);
}

// FUNCTION: AOA_2_8_0 0x569CD0
// ?SetText@CStrParser@@QAEXPBD@Z
void CStrParser::SetText(const char* pcText) { PutText(pcText); }

// Splits the text into words. A group in brackets is one word, without its
// outer brackets and with its separators.
// FUNCTION: AOA_2_8_0 0x569D40
// ?Parse@CStrParser@@QAEXXZ
void CStrParser::Parse() {
  if (!m_bChanged) return;
  m_cWords.Remove(-1, -1);
  if (m_cText.IsEmpty()) return;

  char* pcPos = m_cText.GetBuffer();
  bool bNewLine = true;
  while (*pcPos) {
    char* pcWord = SkipSeparators(pcPos);
    while (*pcWord == '\r' || *pcWord == '\n') {
      bNewLine = true;
      pcWord++;
    }
    if (bNewLine) {
      pcWord = SkipSeparators(pcWord);
    }

    char* pcEnd;
    char cOpen = m_cOpen;
    if (*pcWord == cOpen) {
      pcWord++;
      pcEnd = pcWord;
      bool bGroup = *pcEnd && *pcEnd != m_cClose;
      if (bGroup) {
        int iLevel = 1;
        do {
          if (*pcEnd == m_cOpen) iLevel++;
          pcEnd++;
          if (*pcEnd == m_cClose) iLevel--;
        } while (*pcEnd != '\n' && *pcEnd != '\r' && *pcEnd && iLevel > 0);
      }
    } else if (*pcWord) {
      char* pcFound = strpbrk(pcWord, m_cSeparators.Str());
      if (pcFound)
        pcEnd = pcFound;
      else
        pcEnd = pcWord + strlen(pcWord);
    } else
      pcEnd = pcWord;

    if (*pcWord) {
      unsigned int uWord = m_cWords.AddNew(1u);
      m_cWords[uWord].m_iLength = pcEnd - pcWord;
      m_cWords[uWord].m_pcStart = pcWord;
      m_cWords[uWord].m_bNewLine = bNewLine;
    }
    bNewLine = false;
    pcPos = pcEnd;
    if (*pcEnd == m_cClose) pcPos = pcEnd + 1;
  }
#if AOA_VERSION >= AOA_2_9_2
  m_bChanged = false;
#endif
}

// FUNCTION: AOA_2_8_0 0x569EE0
// ?SetSeparators@CStrParser@@QAEXPBD@Z
void CStrParser::SetSeparators(const char* pcChars) {
  m_cSeparators.Set(pcChars);
  m_bChanged = true;
}

// FUNCTION: AOA_2_8_0 0x569F00
// ?GetWord@CStrParser@@QAEAAVCStr@@AAV2@I@Z
CStr& CStrParser::GetWord(CStr& rcWord, unsigned int uWord) {
  Parse();
  if (uWord >= m_cWords.GetCount()) {
    rcWord.Empty();
    return rcWord;
  }
  if (rcWord.GetSize() < m_cWords[uWord].m_iLength + 1)
    rcWord.Reserve(m_cWords[uWord].m_iLength + 1);
  memcpy(rcWord.GetBuffer(), m_cWords[uWord].m_pcStart,
         m_cWords[uWord].m_iLength);
  rcWord.GetBuffer()[m_cWords[uWord].m_iLength] = '\0';
  rcWord.UpdateLength();
  return rcWord;
}

// FUNCTION: AOA_2_8_0 0x569FE0
// ?GetWordStart@CStrParser@@QAEPBDI@Z
const char* CStrParser::GetWordStart(unsigned int uWord) {
  if (uWord >= m_cWords.GetCount()) return NULL;
  return m_cWords[uWord].m_pcStart;
}

// FUNCTION: AOA_2_8_0 0x56A000
// ?CompareWord@CStrParser@@QAE_NIHPBD@Z
bool CStrParser::CompareWord(unsigned int uWord, int iFrom, const char* pcStr) {
  if (uWord >= m_cWords.GetCount()) return false;
  CStr cWord(m_cWords[uWord].m_iLength + 1, CStr::CLEAR_BUFFER);
  int iLength = m_cWords[uWord].m_iLength - iFrom;
  memcpy(cWord.GetBuffer(), m_cWords[uWord].m_pcStart + iFrom, iLength);
  cWord.GetBuffer()[iLength] = '\0';
  cWord.UpdateLength();
  return cWord.Compare(pcStr, false);
}

// FUNCTION: AOA_2_8_0 0x56A100
// ?GetWordPos@CStrParser@@QAEHI@Z
int CStrParser::GetWordPos(unsigned int uWord) {
  Parse();
  if (uWord >= m_cWords.GetCount()) return -1;
  return m_cWords[uWord].m_pcStart - m_cText.Str();
}

// TEMPLATE: AOA_2_8_0 0x56A140
// ?Add@?$CVarArray@USWord@CStrParser@@@@QAEIIPBUSWord@CStrParser@@@Z
