// Shares out work over the frames (original: ..\..\Src\UtilCode\UpdateCounter.hpp).
// Each user has a place in the counter; every frame it is the turn of the next
// few. Placeholder names, except the file's.
#ifndef UPDATECOUNTER_HPP
#define UPDATECOUNTER_HPP

#include "IndexList.hpp"
#include "AoAAssert.hpp"

class CUpdateUser;

class CUpdateCounter
{
public:
    // What the counter keeps of a user.
    struct SToken
    {
        void SetUser(CUpdateUser* pcUser) { m_pcUser = pcUser; }

        CUpdateUser* m_pcUser;          // +0x00
    };

    CUpdateCounter(unsigned int uPerFrame)          // 0x4e6dd0
    {
        m_uPerFrame = uPerFrame;
        m_uFirst = 0;
        m_uEnd = 0;
        m_dwNow = 0;
        m_uUpdated = 0;
    }

    unsigned int Add(CUpdateUser* pcUser);          // 0x4e7580
    void Remove(CUpdateUser* pcUser);               // 0x4e8120
    bool IsTurn(CUpdateUser* pcUser, DWORD dwNow);  // 0x4e8240

    CIndexList<SToken>      m_cTokens;      // +0x00
    unsigned int            m_uPerFrame;    // +0x30
    unsigned int            m_uFirst;       // +0x34 the places whose turn it is
    unsigned int            m_uEnd;         // +0x38
    DWORD                   m_dwNow;        // +0x3c
    unsigned int            m_uUpdated;     // +0x40 how many took it

private:
    void FreeToken(unsigned int uIndex) { m_cTokens.Delete(uIndex); }
};

// A user of a counter.
class CUpdateUser
{
public:
    CUpdateUser(CUpdateCounter* pcCounter)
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
    CUpdateCounter* m_pcCounter;                // +0x08
};

inline unsigned int CUpdateCounter::Add(CUpdateUser* pcUser)
{
    for (SToken* pToken = m_cTokens.GetFirst(); pToken; pToken = m_cTokens.GetNext())
        if (pcUser == pToken->m_pcUser)
            return m_cTokens.m_uCurrent;
    unsigned int uIndex = 0;
    SToken* pNewToken = m_cTokens.AddNew(&uIndex);
#line 155
    AOA_ASSERT(pNewToken);
    pNewToken->SetUser(pcUser);
    return uIndex;
}

inline void CUpdateCounter::Remove(CUpdateUser* pcUser)
{
    unsigned int uIndex = pcUser->m_uIndex;
    if (m_cTokens.IsUsed(uIndex))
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

inline bool CUpdateCounter::IsTurn(CUpdateUser* pcUser, DWORD dwNow)
{
    if (dwNow != m_dwNow)
    {
        unsigned int uCount = m_cTokens.m_cPtrList.GetCount();
        m_dwNow = dwNow;
        m_uUpdated = 0;
        for (m_uFirst = m_uEnd; m_uFirst < uCount; m_uFirst++)
            if (m_cTokens[m_uFirst])
                break;
        if (m_uFirst >= uCount)
            m_uFirst = 0;
        unsigned int uFound = 0;
        for (unsigned int i = m_uFirst; i < uCount && uFound < m_uPerFrame; i++)
            if (m_cTokens.m_cPtrList.GetList()[i])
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

#endif
