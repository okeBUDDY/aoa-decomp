#line 2 "D:\\dv\\aoa\\Src\\GfxCode\\TgaReader.cpp"
// Reads uncompressed true-colour Targa images (original:
// D:\dv\aoa\Src\GfxCode\TgaReader.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "TgaReader.hpp"

// FUNCTION: AOA_2_8_0 0x50e8c0
// ??0CTgaInfo@@QAE@XZ
CTgaInfo::CTgaInfo()
{
    m_iWidth = 0;
    m_iHeight = 0;
    m_iBits = 0;
    m_iBytes = 0;
    m_iPitch = 0;
    m_iSize = 0;
    m_iType = 0;
    m_iDescriptor = 0;
    m_bHdrOk = false;
}

// 0x448020 (empty, folded)
CTgaInfo::~CTgaInfo()
{
}

// FUNCTION: AOA_2_8_0 0x50e8e0
// ?Reset@CTgaInfo@@QAEXXZ
void CTgaInfo::Reset()
{
    m_iWidth = 0;
    m_iHeight = 0;
    m_iBits = 0;
    m_iBytes = 0;
    m_iPitch = 0;
    m_iSize = 0;
    m_iType = 0;
    m_iDescriptor = 0;
    m_bHdrOk = false;
}

// FUNCTION: AOA_2_8_0 0x50e900
// ?CopyPixels@CTgaInfo@@QAEXPADPBD@Z
void CTgaInfo::CopyPixels(char* pcDest, const char* pcPixels)
{
#line 61
    AOA_ASSERT(m_bHdrOk == true);
    switch (m_iDescriptor)
    {
    case 0x20:
        memcpy(pcDest, pcPixels, m_iSize);
        break;
    case 0:
        {
            const char* pcRow = pcPixels + (m_iSize - m_iPitch);
            for (int y = 0; y < m_iHeight; y++)
            {
                memcpy(pcDest + m_iPitch * y, pcRow, m_iPitch);
                pcRow -= m_iPitch;
            }
        }
        break;
    case 8:
        {
            const char* pcRow = pcPixels + (m_iSize - m_iPitch);
            for (int y = 0; y < m_iHeight; y++)
            {
                memcpy(pcDest + m_iPitch * y, pcRow, m_iPitch);
                pcRow -= m_iPitch;
            }
        }
        break;
    case 1:
        // the rows are mirrored too
        if (m_iBits == 16)
        {
            const char* pcRow = pcPixels + (m_iSize - m_iPitch);
            for (int y = 0; y < m_iHeight; y++)
            {
                for (int x = 0; x < m_iWidth; x++)
                    ((unsigned short*)(pcDest + m_iPitch * y))[x] = ((unsigned short*)pcRow)[m_iWidth - x - 1];
                pcRow -= m_iPitch;
            }
        }
        else if (m_iBits == 24)
        {
            const char* pcRow = pcPixels + (m_iSize - m_iPitch);
            for (int y = 0; y < m_iHeight; y++)
            {
                for (int x = 0; x < m_iWidth; x++)
                {
                    const char* pcFrom = pcRow + (m_iWidth - x - 1) * 3;
                    char* pcTo = pcDest + m_iPitch * y + x * 3;
                    pcTo[0] = pcFrom[0];
                    pcTo[1] = pcFrom[1];
                    pcTo[2] = pcFrom[2];
                }
                pcRow -= m_iPitch;
            }
        }
        else if (m_iBits == 32)
        {
            const char* pcRow = pcPixels + (m_iSize - m_iPitch);
            for (int y = 0; y < m_iHeight; y++)
            {
                for (int x = 0; x < m_iWidth; x++)
                    ((unsigned long*)(pcDest + m_iPitch * y))[x] = ((unsigned long*)pcRow)[m_iWidth - x - 1];
                pcRow -= m_iPitch;
            }
        }
        else
        {
#line 139
            AOA_ASSERT(false);
        }
        break;
    case 0x21:
#line 144
        AOA_ASSERT(0);
        break;
    default:
        g_cLog.Printf("Tga Descriptor [0x%.2x]", m_iDescriptor);
#line 148
        AOA_ASSERT(0);
    }
}

// FUNCTION: AOA_2_8_0 0x50ec00
// ?Load@CTgaInfo@@QAEHAAPADPBD@Z
int CTgaInfo::Load(char*& rszTgaBuf, const char* pcFile)
{
    const char* pcPixels = pcFile + ReadHeader(pcFile);
#line 161
    AOA_ASSERT(m_bHdrOk == true);
    if (!rszTgaBuf)
        rszTgaBuf = new char[m_iSize];
#line 168
    AOA_ASSERT(rszTgaBuf);
    CopyPixels(rszTgaBuf, pcPixels);
    return m_iSize;
}

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x448020
// ??1CTgaInfo@@QAE@XZ
