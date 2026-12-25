// Splits a text into words (0x569b00-0x56a140). The original file and class
// names are unknown.
#ifndef STRPARSER_HPP
#define STRPARSER_HPP

#include "Str.hpp"
#include "VarArray.hpp"

class CStrParser                                    // 0x48 bytes
{
public:
    CStrParser();                                   // 0x569b00
    CStrParser(const char* pcText);                 // 0x569bc0
    void SetText(const char* pcText);               // 0x569cd0 tabs become spaces
    void Parse();                                   // 0x569d40
    void SetSeparators(const char* pcChars);        // 0x569ee0
    // copies a word; nothing if there is no such word
    CStr& GetWord(CStr& rcWord, unsigned int uWord);        // 0x569f00
    // where a word starts, or NULL; it goes on to the end of the text
    const char* GetWordStart(unsigned int uWord);   // 0x569fe0
    // compares a word from iFrom on, whatever the case
    bool CompareWord(unsigned int uWord, int iFrom, const char* pcStr);     // 0x56a000
    int  GetWordPos(unsigned int uWord);            // 0x56a100 in the text, or -1
    unsigned int GetWordCount() const { return m_cWords.GetCount(); }

    struct SWord
    {
        char* m_pcStart;            // +0x00
        int   m_iLength;            // +0x04
        bool  m_bNewLine;           // +0x08 the first of its line
    };

    CStr             m_cText;       // +0x00
    CStr             m_cSeparators; // +0x0c
    bool             m_bChanged;    // +0x18
    char             m_cFirst;      // +0x19 '!' and '~', not used here
    char             m_cLast;       // +0x1a
    char             m_cOpen;       // +0x1b quotes around a word with separators in it
    char             m_cClose;      // +0x1c
    CSimpleVarArray<SWord> m_cWords;    // +0x20
    CSimpleVarArray<bool>  m_cUnk34;    // +0x34

private:
    void Clear()
    {
        m_cText.Free();
        m_cWords.RemoveAll();
    }
    void SetQuotes(char cOpen, char cClose)
    {
        m_cOpen = cOpen;
        m_cClose = cClose;
    }
    void ReplaceTabs()
    {
        for (char* pc = m_cText.GetBuffer(); *pc; pc++)
        {
            if (*pc == '\t')
                *pc = ' ';
        }
    }
    void Init()
    {
        Clear();
        m_bChanged = false;
        m_cFirst = '!';
        m_cLast = '~';
        m_cSeparators.Set(" .,\n");
        m_bChanged = true;
        SetQuotes('"', '"');
    }
    void PutText(const char* pcText)
    {
        Clear();
        m_cText = pcText;
        ReplaceTabs();
        m_bChanged = true;
        Parse();
    }
    char* SkipSeparators(char* pc)
    {
        while (*pc && IsSeparator(*pc))
            pc++;
        return pc;
    }
    bool IsSeparator(char c) { return strchr(m_cSeparators.Str(), c) != NULL; }
};

#endif
