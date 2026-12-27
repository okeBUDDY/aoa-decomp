// FLAGS: /MD /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_AFXDLL /D_MBCS
// The gamma ramp of the screen (0x52fa30-0x52fd5a; the original file name is
// unknown).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "DxGamma.hpp"

#define RAMP_SIZE 256

// a ramp value for 0 to 1 (a macro, as the code shows: x is worked out each time)
#define ToRamp(x) ((int)((x) * 65535.0f >= 0.0f ? (x) * 65535.0f + 0.5 : (x) * 65535.0f - 0.5))

// FUNCTION: AOA_2_8_0 0x52fa30
// ??0CDxGamma@@QAE@XZ
CDxGamma::CDxGamma()
{
    m_dwUnk00 = 0;
    m_dwUnk04 = 0;
    m_piControl = NULL;
    m_bActive = false;
    memset(&m_sRamp, 0, sizeof(m_sRamp));
    m_sRed.m_fMin = m_sGreen.m_fMin = m_sBlue.m_fMin = 0.0f;
    m_sRed.m_fMax = m_sGreen.m_fMax = m_sBlue.m_fMax = 1.0f;
    m_sRampRed.m_iMin = m_sRampGreen.m_iMin = m_sRampBlue.m_iMin = 0;
    m_sRampRed.m_iMax = m_sRampGreen.m_iMax = m_sRampBlue.m_iMax = 0xffff;
}

// FUNCTION: AOA_2_8_0 0x52fa90
// ??1CDxGamma@@QAE@XZ
CDxGamma::~CDxGamma()
{
    if (m_piControl)
    {
        m_piControl->Release();
        m_piControl = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x52fab0
// ?SetRamp@CDxGamma@@QAEXMMMMMM@Z
void CDxGamma::SetRamp(float fRedStart, float fRedEnd, float fGreenStart, float fGreenEnd,
                       float fBlueStart, float fBlueEnd)
{
    if (!m_bActive)
        return;
    fRedStart = (m_sRed.m_fMax - m_sRed.m_fMin) * fRedStart + m_sRed.m_fMin;
    fGreenStart = (m_sGreen.m_fMax - m_sGreen.m_fMin) * fGreenStart + m_sGreen.m_fMin;
    fBlueStart = (m_sBlue.m_fMax - m_sBlue.m_fMin) * fBlueStart + m_sBlue.m_fMin;
    int iRed = ToRamp(fRedStart);
    int iGreen = ToRamp(fGreenStart);
    int iBlue = ToRamp(fBlueStart);
    int iRedEnd = ToRamp(fRedEnd);
    int iGreenEnd = ToRamp(fGreenEnd);
    int iBlueEnd = ToRamp(fBlueEnd);
    for (unsigned int i = 0; i < RAMP_SIZE; i++)
    {
        m_sRamp.red[i] = (WORD)(((iRed * 256) + (iRedEnd - iRed) * i) / RAMP_SIZE);
        m_sRamp.green[i] = (WORD)(((iGreen * 256) + (iGreenEnd - iGreen) * i) / RAMP_SIZE);
        m_sRamp.blue[i] = (WORD)(((iBlue * 256) + (iBlueEnd - iBlue) * i) / RAMP_SIZE);
    }
    m_piControl->SetGammaRamp(0, &m_sRamp);
}

// FUNCTION: AOA_2_8_0 0x52fc80
// ?SetBrightness@CDxGamma@@QAEXM@Z
void CDxGamma::SetBrightness(float fBrightness)
{
    if (fBrightness >= 0.5f)
    {
        fBrightness = (fBrightness - 0.5f) * 2.0f;
        m_sRed.m_fMax = m_sGreen.m_fMax = m_sBlue.m_fMax = 1.0f;
        m_sRed.m_fMin = m_sGreen.m_fMin = m_sBlue.m_fMin = fBrightness;
        g_cLog.Printf("(Gamma) Increasing Brightness (%.2f)", fBrightness);
        SetRamp(fBrightness, 1.0f, fBrightness, 1.0f, fBrightness, 1.0f);
    }
    else
    {
        fBrightness *= 2.0f;
        m_sRed.m_fMin = m_sGreen.m_fMin = m_sBlue.m_fMin = 0.0f;
        m_sRed.m_fMax = m_sGreen.m_fMax = m_sBlue.m_fMax = fBrightness;
        g_cLog.Printf("(Gamma) Decreasing Brightness (%.2f)", fBrightness);
    }
    SetRamp(0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f);
}
