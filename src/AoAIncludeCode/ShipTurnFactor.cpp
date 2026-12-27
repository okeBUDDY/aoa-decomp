// How loaded missiles slow a ship's acceleration and turning (0x4c1100-0x4c11f0; the original's
// file and names are unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"

// Not used by anything (placeholder name).
// SYNTHETIC: AOA_2_8_0 0x4c10c0
// $E
// GLOBAL: AOA_2_8_0 0x5e3da8
SFlightScale g_sTurnFactor;

// FUNCTION: AOA_2_8_0 0x4c1100
// ??0SFlightScale@@QAE@XZ
SFlightScale::SFlightScale()
{
    m_fAccel = 1.0f;
    m_fTurn = 1.0f;
    m_fMaxAccel = 1.0f;
    m_fMaxTurn = 1.0f;
    m_fMinAccel = 0.0f;
    m_fMinTurn = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x4c1120
// ?Reset@SFlightScale@@QAEXXZ
void SFlightScale::Reset()
{
    m_fAccel = 1.0f;
    m_fTurn = 1.0f;
    m_fMaxAccel = 1.0f;
    m_fMaxTurn = 1.0f;
    m_fMinAccel = 0.0f;
    m_fMinTurn = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x4c1140
// ?Set@SFlightScale@@QAEXM@Z
void SFlightScale::Set(float fArg)
{
    if (fArg >= m_fMinTurn && fArg <= m_fMaxTurn)
        m_fTurn = fArg;
}

// FUNCTION: AOA_2_8_0 0x4c1170
// ?Add@SFlightScale@@QAEMHHM@Z
float SFlightScale::Add(int iCount, int iArg, float fArg)
{
    m_fAccel = m_fMaxAccel;
    for (unsigned int i = 0; i < (unsigned int)iCount; i++)
    {
        float fPart;
        if (i < (unsigned int)iArg)
            fPart = (iArg - i) * fArg;
        else
            fPart = fArg;
        m_fAccel *= 1.0f - fPart;
    }
    if (m_fAccel < m_fMinAccel)
        m_fAccel = m_fMinAccel;
    else if (m_fAccel > m_fMaxAccel)
        m_fAccel = m_fMaxAccel;
    return m_fAccel;
}
