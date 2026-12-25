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
    // the same, but leaving m_uLength unset: the caller fills the buffer and
    // sets the length itself (the report box at 0x45b4c0 needs this form)
    enum ERawBuffer { RAW_BUFFER };
    CStr(unsigned int uLen, ERawBuffer)
    {
        m_uAlloc = uLen;
        m_pcStr = new char[uLen + 1];
        m_pcStr[0] = '\0';
    }
    // and with m_pcStr cleared first (the object database at 0x4cf160)
    enum EClearBuffer { CLEAR_BUFFER };
    CStr(unsigned int uLen, EClearBuffer)
    {
        m_pcStr = 0;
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
    // all letters small (placeholder name)
    void MakeLower()
    {
        if (m_pcStr != 0)
            _strlwr(m_pcStr);
    }
    bool IsEmpty() const
    {
        if (m_pcStr == NULL)
            return true;
        return m_pcStr[0] == '\0';
    }
    bool IsBlank() const { return m_pcStr == NULL || m_pcStr[0] == '\0'; }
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
    CStr& operator+=(const char* pcStr)
    {
        unsigned int uLen = strlen(pcStr);
        if (m_uAlloc - GetLength() > uLen)
        {
            strcpy(m_pcStr + m_uLength, pcStr);
            UpdateLength();
        }
        else
        {
            Format("%s%s", Str(), pcStr);
        }
        return *this;
    }
    CStr& operator+=(const CStr& rcStr)     // 0x4bd060
    {
        if (m_uAlloc - m_uLength > rcStr.GetLength())
        {
            strcpy(m_pcStr + m_uLength, rcStr.Str());
            UpdateLength();
        }
        else
            Format("%s%s", (m_pcStr != 0 ? m_pcStr : ""), rcStr.Str());
        return *this;
    }
    void Append(char c)
    {
        if (m_uLength + 2 <= m_uAlloc)
        {
            *(m_pcStr + m_uLength) = c;
            *(m_pcStr + m_uLength + 1) = '\0';
            UpdateLength();
        }
        else
            Format("%s%c", Str(), c);
    }
    CStr& operator+=(char c)        // 0x4cee50
    {
        if (m_uLength + 2 <= m_uAlloc)
        {
            m_pcStr[m_uLength] = c;
            m_pcStr[m_uLength + 1] = '\0';
            UpdateLength();
        }
        else
            Format("%s%c", Str(), c);
        return *this;
    }
    void Write(class CDataStream& rcStream);
    void Read(class CDataStream& rcStream);
    void Truncate(int iPos);
    bool StripFromLast(char c);

    // allocate room for uLen chars and make the string empty
    void Reserve(unsigned int uLen)
    {
        if (m_pcStr != 0)
        {
            delete [] m_pcStr;
        }
        m_uAlloc = uLen;
        m_uLength = 0;
        m_pcStr = new char[uLen + 1];
        m_pcStr[0] = '\0';
    }
    // the length of the text in the buffer (placeholder name)
    void CountLength() { m_uLength = strlen(m_pcStr); }
    // recompute m_uLength after editing the buffer in place; VC6 expands it only where there is
    // room for one more inline level, so CountLength has to stay a function of its own
    void UpdateLength()
    {
        if (!m_pcStr)
            m_uLength = 0;
        else
            CountLength();
    }

    // the first uLen characters of pcStr (placeholder)
    void Set(const char* pcStr, unsigned int uLen)
    {
        Reserve(uLen + 1);
        memcpy(m_pcStr, pcStr, uLen);
        m_pcStr[uLen] = '\0';
        UpdateLength();
    }

    CStr& operator=(const char* pcStr) { Set(pcStr); return *this; }
    void operator=(const CStr& rcStr)                                                 // 0x410300
    {
        if (this == &rcStr)
            return;
        Set(rcStr.m_pcStr);
    }
    operator const char*() const { return m_pcStr; }
    // never NULL: "" for an unset string
    const char* Str() const { return m_pcStr != 0 ? m_pcStr : ""; }
    char* GetBuffer() { return m_pcStr; }
    unsigned int GetLength() const { return m_uLength; }
    unsigned int GetSize() const { return m_uAlloc; }
    // the length with the terminator (the name is from assert texts)
    unsigned int GetASCIILength() const { return m_uLength + 1; }
    // a copy in pcText, which has to be long enough (placeholder name)
    void GetASCII(char* pcText) const
    {
        if (pcText)
        {
            if (m_pcStr)
                strcpy(pcText, m_pcStr);
            else
                pcText[0] = '\0';
        }
    }
    bool operator==(const CStr& rcStr) const { return strcmp(Str(), rcStr.Str()) == 0; }
    // Not seen in use. OCStoreDlg.cpp's schedules depend on how many functions
    // come before them, and these bring the number back.
    bool operator!=(const char* pcStr) const;
    char operator[](int i) const { return m_pcStr[i]; }

    char*        m_pcStr;    // +0x00
    unsigned int m_uLength;  // +0x04
    unsigned int m_uAlloc;   // +0x08 (capacity, excluding the terminator)
};

inline bool operator==(const CStr& rcLeft, const char* pcRight)     // 0x4c7870
{
    if (pcRight == 0)
        pcRight = "";
    return strcmp(rcLeft.Str(), pcRight) == 0;
}

inline bool CStr::operator!=(const char* pcStr) const { return !(*this == pcStr); }

// IsEmpty as a free function (placeholder name): it takes one inline level less than the member,
// which CheckLoginName and SaveLoginInfo of the scene need.
inline bool IsStrEmpty(const CStr& rcStr)
{
    if (rcStr.m_pcStr)
        return rcStr.m_pcStr[0] == '\0';
    return true;
}

CStr operator+(const CStr& rcLeft, const char* pcRight);   // 0x528160 (COMDAT, not inlined)

bool SplitPath(const CStr& rcPath, CStr* pcDir, CStr* pcFile);

#endif
