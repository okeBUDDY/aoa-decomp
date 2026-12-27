// A ship that only does what its script says, and an ELEMENT block of an AI script (0x4e3b10-0x4e3b20, original directory
// D:\dv\aoa\src\AoAAICode; the file name is a guess).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AIScript.hpp"
#include "ObjectAI.hpp"

// FUNCTION: AOA_2_8_0 0x4e3b10
// ?DoTick@CScriptedAI@@UAEXXZ
void CScriptedAI::DoTick()
{
    CObjectAI::DoTick();
}

// FUNCTION: AOA_2_8_0 0x4e3b20
// ??0SScriptElement@@QAE@XZ
SScriptElement::SScriptElement()
{
    m_psNext = NULL;
    m_iNumber = 0;
    m_dwTeam = 0;
    m_vStart.x = 0.0f;
    m_vStart.y = 0.0f;
    m_vStart.z = 0.0f;
    m_vVelocity.x = 0.0f;
    m_vVelocity.y = 0.0f;
    m_vVelocity.z = 0.0f;
    m_aafOrient[0][0] = 1.0f;
    m_aafOrient[0][1] = 0.0f;
    m_aafOrient[0][2] = 0.0f;
    m_aafOrient[1][0] = 0.0f;
    m_aafOrient[1][1] = 1.0f;
    m_aafOrient[1][2] = 0.0f;
    m_aafOrient[2][0] = 0.0f;
    m_aafOrient[2][1] = 0.0f;
    m_aafOrient[2][2] = 1.0f;
    strcpy(m_szOdbFile, "AoAObjects.odb");
    strcpy(m_szRecord, "---");
    strcpy(m_szAIFile, "Scripts.aoa");
    strcpy(m_szAIRecord, "---");
    strcpy(m_szName, "---");
    strcpy(m_szUnk144, "---");
}

// Folded with 0x448020 in the exe.
SScriptElement::~SScriptElement()
{
}
