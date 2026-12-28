// Splits a text into words (0x569B00-0x56A140). The original file and class
// names are unknown.
#ifndef STRPARSER_HPP
#define STRPARSER_HPP

#include "Str.hpp"
#include "VarArray.hpp"

class CStrParser  // 0x48 bytes
{
 public:
  CStrParser();                             // 0x569B00
  CStrParser(const char* pcText);           // 0x569BC0
  void SetText(const char* pcText);         // 0x569CD0 tabs become spaces
  void Parse();                             // 0x569D40
  void SetSeparators(const char* pcChars);  // 0x569EE0
  // copies a word; nothing if there is no such word
  CStr& GetWord(CStr& rcWord, unsigned int uWord);  // 0x569F00
  // where a word starts, or NULL; it goes on to the end of the text
  const char* GetWordStart(unsigned int uWord);  // 0x569FE0
  // compares a word from iFrom on, whatever the case
  bool CompareWord(unsigned int uWord, int iFrom,
                   const char* pcStr);  // 0x56A000
  int GetWordPos(unsigned int uWord);   // 0x56A100 in the text, or -1
  unsigned int GetWordCount() const { return m_cWords.GetCount(); }

  struct SWord {
    char* m_pcStart;  // +0x00
    int m_iLength;    // +0x04
    bool m_bNewLine;  // +0x08 the first of its line
  };

  CStr m_cText;        // +0x00
  CStr m_cSeparators;  // +0x0C
  bool m_bChanged;     // +0x18
  char m_cFirst;       // +0x19 '!' and '~', not used here
  char m_cLast;        // +0x1A
  char m_cOpen;        // +0x1B quotes around a word with separators in it
  char m_cClose;       // +0x1C
  CSimpleVarArray<SWord> m_cWords;  // +0x20
  // no bools: the exe keeps CVarArray<bool>::Remove (0x4852D0) from UserListDx,
  // so no file linked before it had one
  CVarArray<char> m_cUnusedChars;  // +0x34

 private:
  void Clear() {
    m_cText.Free();
    m_cWords.RemoveAll();
  }
  void SetQuotes(char cOpen, char cClose) {
    m_cOpen = cOpen;
    m_cClose = cClose;
  }
  void ReplaceTabs() {
    char* pc = m_cText.GetBuffer();
#if AOA_VERSION >= AOA_2_8_2
    if (IsSeparator('\t')) return;
#endif
    for (; *pc; pc++) {
      if (*pc == '\t') *pc = ' ';
    }
  }
  void Init() {
    Clear();
    m_bChanged = false;
    m_cFirst = '!';
    m_cLast = '~';
    m_cSeparators.Set(" .,\n");
    m_bChanged = true;
    SetQuotes('"', '"');
  }
  void PutText(const char* pcText) {
    Clear();
    m_cText = pcText;
    ReplaceTabs();
    m_bChanged = true;
    Parse();
  }
  char* SkipSeparators(char* pc) {
    while (*pc && IsSeparator(*pc)) pc++;
    return pc;
  }
  bool IsSeparator(char c) { return strchr(m_cSeparators.Str(), c) != NULL; }
};

#endif
