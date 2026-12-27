// The bases of the script's actions and events (0x4e0d70-0x4e0e7f, original
// directory D:\dv\aoa\src\AoAAICode). A file of its own: the derived classes
// call these constructors and destructors without expanding them.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AIActions.hpp"

// FUNCTION: 0x4e0d70 ??0CAIAction@@QAE@XZ
CAIAction::CAIAction()
{
    m_pcNext = NULL;
}

// FUNCTION: 0x4e0da0 ??1CAIAction@@UAE@XZ
CAIAction::~CAIAction()
{
}

// FUNCTION: 0x4e0db0 ??0CAIEvent@@QAE@H@Z
CAIEvent::CAIEvent(int iType)
{
    m_pcActions = NULL;
    m_pcNext = NULL;
    m_iType = iType;
}

// FUNCTION: 0x4e0dd0 ?PerformActions@CAIEvent@@UAE_NPAUSAlliesTick@@PAVCObjectAI@@@Z
bool CAIEvent::PerformActions(SAlliesTick* psEvent, CObjectAI* pcObjAI)
{
    return true;
}

// FUNCTION: 0x4e0e30 ??1CAIEvent@@UAE@XZ
CAIEvent::~CAIEvent()
{
    while (m_pcActions)
    {
        CAIAction* pcNext = m_pcActions->m_pcNext;
        if (m_pcActions)
        {
            delete m_pcActions;
            m_pcActions = NULL;
        }
        m_pcActions = pcNext;
    }
}

// FUNCTION: 0x4e0e70 ?AddAction@CAIEvent@@QAEXPAVCAIAction@@@Z
void CAIEvent::AddAction(CAIAction* pcAction)
{
    pcAction->m_pcNext = m_pcActions;
    m_pcActions = pcAction;
}

// Compiled from the headers.
// FUNCTION: 0x4e0d80 ??_GCAIAction@@UAEPAXI@Z
// FUNCTION: 0x4e0de0 ??_GCAIEvent@@UAEPAXI@Z
