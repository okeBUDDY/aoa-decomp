// A read-only rich edit window that takes text with colour, font and size
// marks (0x5664a0-0x566d80). The class and file names are placeholders.
#ifndef RICHTEXTWND_HPP
#define RICHTEXTWND_HPP

#include "../UtilCode/Str.hpp"

struct CHARFORMAT2A;

class CRichTextWnd
{
public:
    CRichTextWnd();                     // 0x5664a0
    void Create(HWND hParent);          // 0x5664c0
    void Destroy();                     // 0x566600
    void Move(int iX, int iY, int iWidth, int iHeight);         // 0x566620
    // add a line at the end; the last two arguments are not used
    void AddText(const char* pcText, int iArg1, int iArg2);     // 0x566650
    // the same, shown as a link
    void AddLink(const char* pcText);   // 0x5667f0 (placeholder name)
    // Take the marks <clr r g b>, <font name> and <size points> out of pcText.
    // The rest goes to pcOut and the format to psFormat; true when there was one.
    bool ParseMarks(const char* pcText, CStr* pcOut, CHARFORMAT2A* psFormat);   // 0x5669c0
    // copy the characters [iMin, iMax) of the text into *pcOut
    void GetTextRange(CStr* pcOut, int iMin, int iMax);         // 0x566cf0
    void Select(int iMin, int iMax) { SendMessage(m_hWnd, EM_SETSEL, iMin, iMax); }

    HWND m_hWnd;                        // +0x00
    HWND m_hParent;                     // +0x04
    int  m_iMaxText;                    // +0x08
};
#endif
