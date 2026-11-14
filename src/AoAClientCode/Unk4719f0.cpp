// The obj that starts at 0x471990, before the transaction / OCHangerDlg code.
// Its original name is not known; it starts with the global below.
#include "StdAfx.h"

// The 0xc-byte object the global owns (ctor 0x475270, dtor 0x475280). Placeholder.
class CUnk475270
{
public:
    CUnk475270();
    ~CUnk475270();

    DWORD m_adwUnrecovered[3];
};

// A listener-style object (vtable 0x5959c8, all stub slots so far). Placeholder.
class CUnk4719f0
{
public:
    CUnk4719f0();
    ~CUnk4719f0()
    {
        m_dwUnk04 = 0;
        if (m_pcOwned)
        {
            delete m_pcOwned;
            m_pcOwned = NULL;
        }
    }
    virtual void Unknown0();

    DWORD       m_dwUnk04;      // +0x04
    DWORD       m_dwUnk08;      // +0x08
    CUnk475270* m_pcOwned;      // +0x0c
};

// FUNCTION: 0x471990
// FUNCTION: 0x4719b0
CUnk4719f0 g_cUnk4719f0;        // 0x5e3820

// FUNCTION: 0x4719f0
CUnk4719f0::CUnk4719f0()
{
    m_dwUnk04 = 0;
    m_pcOwned = new CUnk475270;
}
