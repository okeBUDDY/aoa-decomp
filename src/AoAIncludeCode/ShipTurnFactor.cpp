// How loaded missiles slow a ship's turning (0x4c1100-0x4c11f0; the original's
// file and names are unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAGame.h"

// Not used by anything (placeholder name).
// SYNTHETIC: AOA_2_8_0 0x4c10c0
// $E
SShipUnk144 g_sTurnFactor;                      // 0x5e3da8

// FUNCTION: AOA_2_8_0 0x4c1100
// ??0SShipUnk144@@QAE@XZ
SShipUnk144::SShipUnk144()
{
    m_f00 = 1.0f;
    m_f04 = 1.0f;
    m_fMax = 1.0f;
    m_fMax04 = 1.0f;
    m_fMin = 0.0f;
    m_fMin04 = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x4c1120
// ?Reset@SShipUnk144@@QAEXXZ
void SShipUnk144::Reset()
{
    m_f00 = 1.0f;
    m_f04 = 1.0f;
    m_fMax = 1.0f;
    m_fMax04 = 1.0f;
    m_fMin = 0.0f;
    m_fMin04 = 0.0f;
}

// FUNCTION: AOA_2_8_0 0x4c1140
// ?Set@SShipUnk144@@QAEXM@Z
void SShipUnk144::Set(float fArg)
{
    if (fArg >= m_fMin04 && fArg <= m_fMax04)
        m_f04 = fArg;
}

// FUNCTION: AOA_2_8_0 0x4c1170
// ?Add@SShipUnk144@@QAEMHHM@Z
float SShipUnk144::Add(int iCount, int iArg, float fArg)
{
    m_f00 = m_fMax;
    for (unsigned int i = 0; i < (unsigned int)iCount; i++)
    {
        float fPart;
        if (i < (unsigned int)iArg)
            fPart = (iArg - i) * fArg;
        else
            fPart = fArg;
        m_f00 *= 1.0f - fPart;
    }
    if (m_f00 < m_fMin)
        m_f00 = m_fMin;
    else if (m_f00 > m_fMax)
        m_f00 = m_fMax;
    return m_f00;
}
