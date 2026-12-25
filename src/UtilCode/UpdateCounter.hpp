// Shares out work over the frames (original: ..\..\Src\UtilCode\UpdateCounter.hpp).
// Each user has a place in the counter; every frame it is the turn of the next
// few. Placeholder names, except the file's.
#ifndef UPDATECOUNTER_HPP
#define UPDATECOUNTER_HPP

#include "VarArray.hpp"
#include "AoAAssert.hpp"

template <class T>
class CUpdateCounter
{
public:
    // What the counter keeps of a user.
    struct SToken
    {
        T* m_pcUser;          // +0x00
    };

    CUpdateCounter(unsigned int uPerFrame)          // 0x4e6dd0
        : m_cTokens(true), m_cFree(true)
    {
        m_cTokens.SetGrowBy(32);
        m_cFree.SetGrowBy(32);
        m_iCurrent = -1;
        m_uPerFrame = uPerFrame;
        m_uFirst = 0;
        m_uEnd = 0;
        m_dwNow = 0;
        m_uUpdated = 0;
    }
    ~CUpdateCounter()                               // 0x4e6e40
    {
        for (unsigned int i = 0; i < m_cTokens.GetCount(); i++)
            if (m_cTokens[i])
                delete m_cTokens[i];
    }

    unsigned int Add(T* pcUser);          // 0x4e7580
    void Remove(T* pcUser);               // 0x4e8120
    bool IsTurn(T* pcUser, DWORD dwNow);  // 0x4e8240

    CVarArray<SToken*>      m_cTokens;      // +0x00
    CVarArray<DWORD>        m_cFree;        // +0x14 places without a token
    int                     m_iCurrent;     // +0x28 of GetFirst and GetNext
    DWORD                   m_dwUnk2c;      // +0x2c
    unsigned int            m_uPerFrame;    // +0x30
    unsigned int            m_uFirst;       // +0x34 the places whose turn it is
    unsigned int            m_uEnd;         // +0x38
    DWORD                   m_dwNow;        // +0x3c
    unsigned int            m_uUpdated;     // +0x40 how many took it

private:
    bool HasToken(unsigned int uIndex)              // 0x422470 (folded)
    {
        return uIndex < m_cTokens.GetCount() && m_cTokens[uIndex];
    }
    SToken* GetNext()
    {
        for (unsigned int i = m_iCurrent + 1; i < m_cTokens.GetCount(); i++)
        {
            if (m_cTokens[i])
            {
                m_iCurrent = i;
                return m_cTokens[i];
            }
        }
        return NULL;
    }
    SToken* GetFirst()
    {
        m_iCurrent = -1;
        return GetNext();
    }
    unsigned int PopFree()
    {
        unsigned int uLast = m_cFree.GetCount() - 1;
        unsigned int uIndex = m_cFree[uLast];
        m_cFree.Remove(uLast, uLast);
        return uIndex;
    }
    SToken* NewToken(unsigned int* puIndex)
    {
        unsigned int uIndex;
        if (m_cFree.GetCount())
            uIndex = PopFree();
        else
            uIndex = m_cTokens.Add(NULL);
        m_cTokens[uIndex] = new SToken;
        if (puIndex)
            *puIndex = uIndex;
        return m_cTokens[uIndex];
    }
    void FreeToken(unsigned int uIndex)             // 0x4e9180
    {
        if (HasToken(uIndex))
        {
            delete m_cTokens[uIndex];
            m_cTokens[uIndex] = NULL;
            m_cFree.Add(uIndex);
        }
    }
};

template <class T>
unsigned int CUpdateCounter<T>::Add(T* pcUser)
{
    for (SToken* pToken = GetFirst(); pToken; pToken = GetNext())
        if (pcUser == pToken->m_pcUser)
            return m_iCurrent;
    unsigned int uIndex = 0;
    SToken* pNewToken = NewToken(&uIndex);
#line 155
    AOA_ASSERT(pNewToken);
    pNewToken->m_pcUser = pcUser;
    return uIndex;
}

template <class T>
void CUpdateCounter<T>::Remove(T* pcUser)
{
    unsigned int uIndex = pcUser->m_uIndex;
    if (HasToken(uIndex))
    {
        SToken* pToken = m_cTokens[uIndex];
        if (pcUser == pToken->m_pcUser)
        {
            if (m_uFirst >= uIndex)
                m_uFirst = uIndex + 1;
            FreeToken(uIndex);
        }
    }
}

template <class T>
bool CUpdateCounter<T>::IsTurn(T* pcUser, DWORD dwNow)
{
    if (dwNow != m_dwNow)
    {
        unsigned int uCount = m_cTokens.GetCount();
        m_dwNow = dwNow;
        m_uUpdated = 0;
        for (m_uFirst = m_uEnd; m_uFirst < uCount; m_uFirst++)
            if (m_cTokens[m_uFirst])
                break;
        if (m_uFirst >= uCount)
            m_uFirst = 0;
        unsigned int uFound = 0;
        for (unsigned int i = m_uFirst; i < uCount && uFound < m_uPerFrame; i++)
            if (m_cTokens.GetList()[i])
                uFound++;
        m_uEnd = i;
    }
    if (pcUser->m_bNew)
    {
        pcUser->m_bNew = false;
        return true;
    }
    if (pcUser->m_uIndex >= m_uFirst && pcUser->m_uIndex < m_uEnd && pcUser->m_bOn)
    {
        m_uUpdated++;
        return true;
    }
    return false;
}

// A user of a counter.
class CUpdateUser
{
public:
    CUpdateUser(CUpdateCounter<CUpdateUser>* pcCounter)
        : m_pcCounter(pcCounter)
    {
        m_bNew = true;
        m_bOn = true;
        if (pcCounter)
            Attach();
        else
            m_uIndex = 0;
    }
    ~CUpdateUser()                                  // 0x4e7450
    {
        if (m_pcCounter)
            m_pcCounter->Remove(this);
    }
    // off: gives its place up
    void SetOn(bool bOn)
    {
        if (m_bOn != bOn)
        {
            if (m_pcCounter)
            {
                if (bOn)
                    m_uIndex = m_pcCounter->Add(this);
                else
                    Detach();
            }
            m_bOn = bOn;
        }
    }
    void Attach() { m_uIndex = m_pcCounter->Add(this); }
    void Detach()
    {
        m_pcCounter->Remove(this);
        m_uIndex = 0;
    }
    bool IsTurn(DWORD dwNow)
    {
        if (!m_pcCounter)
            return false;
        return m_pcCounter->IsTurn(this, dwNow);
    }

    unsigned int    m_uIndex;           // +0x00 its place
    bool            m_bNew;             // +0x04 it need not wait for the first turn
    bool            m_bOn;              // +0x05
    CUpdateCounter<CUpdateUser>* m_pcCounter;   // +0x08
};

#endif
