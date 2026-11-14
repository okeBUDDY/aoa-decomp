// Dynamic string class used everywhere in the client.
// The original file/class names are unknown; CStr is a placeholder.
#ifndef STR_HPP
#define STR_HPP

#include <string.h>

class CStr
{
public:
    CStr() { m_pcStr = 0; m_uLength = 0; m_uAlloc = 0; }
    CStr(const char* pcStr) { m_pcStr = 0; m_uAlloc = 0; Set(pcStr); }
    CStr(const CStr& rcStr) { m_pcStr = 0; m_uAlloc = 0; if (this != &rcStr) Set(rcStr.m_pcStr); }
    // preallocated empty string; Reserve stays out of line here (nested inline)
    CStr(unsigned int uReserve) { m_pcStr = 0; Reserve(uReserve); }
    // empty string with room for uLen chars, allocated directly (no Reserve);
    // the original's distinguishing parameter is unknown
    CStr(unsigned int uLen, bool)
    {
        m_uAlloc = uLen;
        m_uLength = 0;
        m_pcStr = new char[uLen + 1];
        m_pcStr[0] = '\0';
    }
    ~CStr() { if (m_pcStr != 0) delete [] m_pcStr; }

    void Set(const char* pcStr);
    bool Compare(const char* pcStr, bool bCaseSensitive);
    bool CompareWild(const char* pcStr, bool bCaseSensitive);
    int  Find(const char* pcStr);
    const char* Format(const char* pcFormat, ...);

    // the early return is what makes VC6 materialize the second test with sete
    // make the string empty without freeing the buffer
    void Empty()
    {
        m_uLength = 0;
        if (m_pcStr != 0)
            m_pcStr[0] = '\0';
    }
    // free the buffer (out-of-line copy at 0x4dcf50)
    void Free()
    {
        m_uLength = 0;
        m_uAlloc = 0;
        if (m_pcStr != 0)
            delete m_pcStr;
        m_pcStr = 0;
    }
    bool IsEmpty() const
    {
        if (m_pcStr == NULL)
            return true;
        return m_pcStr[0] == '\0';
    }
    const char* AppendFormat(const char* pcFormat, ...);
    void Append(const char* pcStr)
    {
        if (m_uAlloc - m_uLength <= strlen(pcStr))
            Format("%s%s", Str(), pcStr);
        else
        {
            strcpy(m_pcStr + m_uLength, pcStr);
            UpdateLength();
        }
    }
    void Write(class CDataStream& rcStream);
    void Read(class CDataStream& rcStream);
    void Truncate(int iPos);
    bool StripFromLast(char c);

    // allocate room for uLen chars and make the string empty
    void Reserve(unsigned int uLen)
    {
        if (m_pcStr != 0)
            delete [] m_pcStr;
        m_uAlloc = uLen;
        m_uLength = 0;
        m_pcStr = new char[uLen + 1];
        m_pcStr[0] = '\0';
    }
    // recompute m_uLength after editing the buffer in place
    void UpdateLength()
    {
        if (m_pcStr == 0)
            m_uLength = 0;
        else
            m_uLength = strlen(m_pcStr);
    }

    CStr& operator=(const char* pcStr) { Set(pcStr); return *this; }
    CStr& operator=(const CStr& rcStr) { if (this != &rcStr) Set(rcStr.m_pcStr); return *this; }
    operator const char*() const { return m_pcStr; }
    // never NULL: "" for an unset string
    const char* Str() const { return m_pcStr != 0 ? m_pcStr : ""; }
    unsigned int GetLength() const { return m_uLength; }
    bool operator==(const char* pcStr) const
    {
        if (pcStr == 0)
            pcStr = "";
        return strcmp(Str(), pcStr) == 0;
    }

    char*        m_pcStr;    // +0x00
    unsigned int m_uLength;  // +0x04
    unsigned int m_uAlloc;   // +0x08 (capacity, excluding the terminator)
};

CStr operator+(const CStr& rcLeft, const char* pcRight);   // 0x528160 (COMDAT, not inlined)

bool SplitPath(const CStr& rcPath, CStr* pcDir, CStr* pcFile);

#endif
