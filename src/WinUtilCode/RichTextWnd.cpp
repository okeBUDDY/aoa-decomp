// The station's text window: a rich edit control that takes marked text.
#include "Str.hpp"
#include "WinTypes.hpp"
#include <richedit.h>
#include "RichTextWnd.hpp"

#define ID_RICH_TEXT        0x12345
#define RICH_TEXT_END       0x1000      // past the last character
#define RICH_TEXT_HEIGHT    158         // twips

inline void CopyText(char* pcTo, const char* pcFrom)
{
    if (pcTo)
    {
        if (pcFrom)
            strcpy(pcTo, pcFrom);
        else
            *pcTo = '\0';
    }
}

// FUNCTION: AOA_2_8_0 0x5664a0
// ??0CRichTextWnd@@QAE@XZ
CRichTextWnd::CRichTextWnd()
{
    m_hWnd = NULL;
    m_hParent = NULL;
    m_iMaxText = 490;
}

// FUNCTION: AOA_2_8_0 0x5664c0
// ?Create@CRichTextWnd@@QAEXPAUHWND__@@@Z
void CRichTextWnd::Create(HWND hParent)
{
    if (m_hWnd)
    {
        DestroyWindow(m_hWnd);
        m_hWnd = NULL;
    }
    m_hParent = hParent;
    m_hWnd = CreateWindowEx(WS_EX_STATICEDGE, "RichEdit20A", NULL,
                            WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_READONLY | ES_AUTOVSCROLL | ES_MULTILINE,
                            0, 0, 30, 30, m_hParent, (HMENU)ID_RICH_TEXT,
                            (HINSTANCE)GetWindowLong(hParent, GWL_HINSTANCE), NULL);
    SendMessage(m_hWnd, EM_EXLIMITTEXT, 0, m_iMaxText);
    SendMessage(m_hWnd, EM_AUTOURLDETECT, TRUE, 0);
    SendMessage(m_hWnd, EM_SETEVENTMASK, 0, ENM_LINK);

    CStr cFont("Verdana");
    if (cFont.GetLength() + 1 < LF_FACESIZE)
    {
        Select(0, -1);
        CHARFORMAT2 sFormat;
        sFormat.cbSize = sizeof(sFormat);
        sFormat.dwMask = CFM_SIZE | CFM_FACE;
        sFormat.dwEffects = 0;
        sFormat.yHeight = RICH_TEXT_HEIGHT;
        CopyText(sFormat.szFaceName, cFont);
        SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_ALL, (LPARAM)&sFormat);
    }
}

// FUNCTION: AOA_2_8_0 0x566600
// ?Destroy@CRichTextWnd@@QAEXXZ
void CRichTextWnd::Destroy()
{
    if (m_hWnd)
    {
        DestroyWindow(m_hWnd);
        m_hWnd = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x566620
// ?Move@CRichTextWnd@@QAEXHHHH@Z
void CRichTextWnd::Move(int iX, int iY, int iWidth, int iHeight)
{
    if (m_hWnd)
        SetWindowPos(m_hWnd, NULL, iX, iY, iWidth, iHeight, SWP_NOZORDER | SWP_NOACTIVATE);
}

// FUNCTION: AOA_2_8_0 0x566650
// ?AddText@CRichTextWnd@@QAEXPBDHH@Z
void CRichTextWnd::AddText(const char* pcText, int iArg1, int iArg2)
{
    CStr cText;
    CHARFORMAT2 sFormat;
    bool bMarked = ParseMarks(pcText, &cText, &sFormat);

    DWORD dwStart, dwEnd;
    Select(RICH_TEXT_END, RICH_TEXT_END);
    SendMessage(m_hWnd, EM_GETSEL, (WPARAM)&dwStart, (LPARAM)&dwEnd);
    SendMessage(m_hWnd, EM_REPLACESEL, FALSE, (LPARAM)cText.Str());
    if (bMarked)
    {
        Select(0, RICH_TEXT_END);
        SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION | SCF_WORD, (LPARAM)&sFormat);
        Select(RICH_TEXT_END, RICH_TEXT_END);
    }
    else
    {
        Select(0, cText.GetLength());
        sFormat.dwEffects = CFE_AUTOCOLOR;
        sFormat.dwMask = CFM_SIZE | CFM_FACE | CFM_COLOR;
        sFormat.yHeight = RICH_TEXT_HEIGHT;
        strcpy(sFormat.szFaceName, "verdana");
        SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION | SCF_WORD, (LPARAM)&sFormat);
        Select(RICH_TEXT_END, RICH_TEXT_END);
    }
    SendMessage(m_hWnd, EM_LINESCROLL, 0, 1);
}

// FUNCTION: AOA_2_8_0 0x5667f0
// ?AddLink@CRichTextWnd@@QAEXPBD@Z
void CRichTextWnd::AddLink(const char* pcText)
{
    CStr cText;
    CHARFORMAT2 sFormat;
    bool bMarked = ParseMarks(pcText, &cText, &sFormat);
    sFormat.dwMask |= CFM_LINK;
    sFormat.dwEffects |= CFE_LINK;

    DWORD dwStart, dwEnd;
    Select(RICH_TEXT_END, RICH_TEXT_END);
    SendMessage(m_hWnd, EM_GETSEL, (WPARAM)&dwStart, (LPARAM)&dwEnd);
    SendMessage(m_hWnd, EM_REPLACESEL, FALSE, (LPARAM)cText.Str());
    if (bMarked)
    {
        SendMessage(m_hWnd, EM_SETSEL, dwStart, dwStart + cText.GetLength());
        SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION | SCF_WORD, (LPARAM)&sFormat);
        Select(RICH_TEXT_END, RICH_TEXT_END);
    }
    else
    {
        Select(dwStart, RICH_TEXT_END);
        sFormat.dwMask |= CFM_SIZE | CFM_FACE;
        sFormat.dwEffects |= CFE_AUTOCOLOR;
        sFormat.yHeight = RICH_TEXT_HEIGHT;
        sFormat.dwMask |= CFM_COLOR;
        strcpy(sFormat.szFaceName, "verdana");
        SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION | SCF_WORD, (LPARAM)&sFormat);
        Select(RICH_TEXT_END, RICH_TEXT_END);
    }
    SendMessage(m_hWnd, EM_LINESCROLL, 0, 1);
}

// FUNCTION: AOA_2_8_0 0x5669c0
// ?ParseMarks@CRichTextWnd@@QAE_NPBDPAVCStr@@PAUCHARFORMAT2A@@@Z
bool CRichTextWnd::ParseMarks(const char* pcText, CStr* pcOut, CHARFORMAT2A* psFormat)
{
    pcOut->Reserve(strlen(pcText + 1));
    pcOut->Empty();
    memset(psFormat, 0, sizeof(*psFormat));
    psFormat->cbSize = sizeof(*psFormat);
    bool bMarked = false;
    while (pcText && *pcText)
    {
        if (*pcText == '<')
        {
            if (memcmp(pcText + 1, "clr", 3) == 0)
            {
                const char* pc = pcText + 4;
                while (*pc < '0' || *pc > '9')
                    pc++;
                int iRed = atoi(pc);
                while (*pc >= '0' && *pc <= '9')
                    pc++;
                while (*pc < '0' || *pc > '9')
                    pc++;
                int iGreen = atoi(pc);
                while (*pc >= '0' && *pc <= '9')
                    pc++;
                while (*pc < '0' || *pc > '9')
                    pc++;
                int iBlue = atoi(pc);
                while (*pc >= '0' && *pc <= '9')
                    pc++;
                while (*pc == ' ')
                    pc++;
                if (*pc == '>')
                {
                    bMarked = true;
                    psFormat->dwMask |= CFM_COLOR;
                    psFormat->crTextColor = RGB(iRed, iGreen, iBlue);
                }
                while (*pc && pc[1] == ' ')
                    pc++;
                pcText = pc;
            }
            else if (memcmp(pcText + 1, "font", 4) == 0)
            {
                const char* pc = pcText + 5;
                while (*pc == ' ')
                    pc++;
                int iLen = 0;
                while (*pc && pc[iLen] != '>')
                    iLen++;
                if (!*pc || iLen >= LF_FACESIZE)
                    return false;
                bMarked = true;
                psFormat->dwMask |= CFM_FACE;
                memcpy(psFormat->szFaceName, pc, iLen);
                psFormat->szFaceName[iLen + 1] = '\0';
                pc += iLen;
                while (*pc && pc[1] == ' ')
                    pc++;
                pcText = pc;
            }
            else if (memcmp(pcText + 1, "size", 4) == 0)
            {
                const char* pc = pcText + 5;
                while (*pc == ' ')
                    pc++;
                int iSize = atoi(pc);
                while (*pc >= '0' && *pc <= '9')
                    pc++;
                while (*pc && *pc != '>')
                    pc++;
                bMarked = true;
                psFormat->dwMask |= CFM_SIZE;
                psFormat->yHeight = iSize * 1400 / 100;
                while (*pc && pc[1] == ' ')
                    pc++;
                pcText = pc;
            }
        }
        else
            *pcOut += *pcText;
        pcText++;
    }
    return bMarked;
}

// FUNCTION: AOA_2_8_0 0x566cf0
// ?GetTextRange@CRichTextWnd@@QAEXPAVCStr@@HH@Z
void CRichTextWnd::GetTextRange(CStr* pcOut, int iMin, int iMax)
{
    if (pcOut->m_pcStr)
        delete [] pcOut->m_pcStr;
    pcOut->m_uLength = 0;
    pcOut->m_uAlloc = iMax - iMin + 2;
    pcOut->m_pcStr = new char[pcOut->m_uAlloc + 1];
    pcOut->m_pcStr[0] = '\0';
    TEXTRANGE sRange;
    sRange.chrg.cpMin = iMin;
    sRange.chrg.cpMax = iMax;
    sRange.lpstrText = pcOut->GetBuffer();
    SendMessage(m_hWnd, EM_GETTEXTRANGE, 0, (LPARAM)&sRange);
    pcOut->UpdateLength();
}
