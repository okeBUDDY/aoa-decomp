// Reads the AI scripts and runs the AIs (0x4e1920-0x4e3ad1, original
// directory D:\dv\aoa\src\AoAAICode).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <ctype.h>
#include "LogFile.hpp"
#include "AoA_Notify.hpp"
#include "AIScript.hpp"

void StrUpper(char* pcStr);             // 0x56d610
long GetFileLength(FILE* pf);           // 0x56d650

// The keywords of each kind of block; "~" ends a table.
enum { EVENT_TIME = 0 };
// GLOBAL: AOA_2_8_0 0x5dae18
static char* s_apcEvents[] = { "TIME", "DAMAGE", "~" };

enum { ACTION_EMIT, ACTION_GUESS, ACTION_ACQUIRE, ACTION_INTERCEPT };
// GLOBAL: AOA_2_8_0 0x5dae24
static char* s_apcActions[] = { "EMITTEXT", "GUESSTARGETPOSITION", "ACQUIREHOSTILE", "INTERCEPT", "~" };

enum
{
    PARAM_MAX_RANGE, PARAM_ATTACK_THREAT, PARAM_HIGH_THREAT, PARAM_OPEN_FIRE,
    PARAM_DODGE, PARAM_JINK, PARAM_PROXIMITY, PARAM_REACQUIRE, PARAM_MODE,
    PARAM_WAYPOINT_SPEED, PARAM_TARGET_SPEED, PARAM_RETURN_FIRE
};
// GLOBAL: AOA_2_8_0 0x5dae38
static char* s_apcParams[] =
{
    "MAXAQUIRERANGE", "ATTACKIFTHREATLEVELISLESSTHAN", "PREDICTORSITEDISTTOHIGHTHREAT",
    "PREDICTORSITEDISTANCETOOPENFIRE", "MILLISECONDSTODODGE", "MILLISECONDSTONEXTJINK",
    "PROXIMITYTOTARGETBEFOREDODGING", "MILLISECONDSTOREAQUIRE", "INITIALMODE",
    "SPEEDTOAPPROACHWAYPOINTS", "SPEEDTOAPPROACHTARGETS", "MILLISECONDSTORETURNFIRE", "~"
};

enum
{
    ELEMENT_STARTX, ELEMENT_STARTY, ELEMENT_STARTZ, ELEMENT_VELX, ELEMENT_VELY, ELEMENT_VELZ,
    ELEMENT_ORIENT, ELEMENT_TEAM, ELEMENT_ODBFILE, ELEMENT_RECORDNAME, ELEMENT_AIRECORD,
    ELEMENT_AIFILE, ELEMENT_NUMBER, ELEMENT_NAME
};
// GLOBAL: AOA_2_8_0 0x5dae6c
static char* s_apcElement[] =
{
    "STARTX", "STARTY", "STARTZ", "VELX", "VELY", "VELZ", "ORIENT", "TEAM", "ODBFILE",
    "RECORDNAME", "AIRECORD", "AIFILE", "NUMBER", "NAME", "~"
};

// FUNCTION: AOA_2_8_0 0x4e1920
// ??0CAIScriptHdlr@@QAE@XZ
CAIScriptHdlr::CAIScriptHdlr()
{
    m_pcFirstAI = NULL;
    m_pcLastAI = NULL;
    m_pcText = NULL;
    m_uTextSize = 0;
    m_pcCurrentScript = NULL;
    m_iUnk08 = 1;
    m_iError = SCRIPT_OK;
    for (int i = 0; i < EVENT_TYPES; i++)
        m_apsSubscribers[i] = NULL;
}

// FUNCTION: AOA_2_8_0 0x4e1970
// ??1CAIScriptHdlr@@QAE@XZ
CAIScriptHdlr::~CAIScriptHdlr()
{
    if (m_pcText)
    {
        delete m_pcText;
        m_pcText = NULL;
    }
    m_pcLastAI = NULL;
    while (m_pcFirstAI)
    {
        CObjectAI* pcNext = m_pcFirstAI->m_pcNext;
        delete m_pcFirstAI;
        m_pcFirstAI = pcNext;
    }
    for (int i = 0; i < EVENT_TYPES; i++)
    {
        while (m_apsSubscribers[i])
        {
            SEventSubscriber* psNext = m_apsSubscribers[i]->m_psNext;
            delete m_apsSubscribers[i];
            m_apsSubscribers[i] = psNext;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4e1a30
// ?Update@CAIScriptHdlr@@QAEXH@Z
void CAIScriptHdlr::Update(int iArg)
{
    for (CObjectAI* pcAI = m_pcFirstAI; pcAI; pcAI = pcAI->m_pcNext)
        pcAI->DoTick();
    DeleteRemoved();
}

// FUNCTION: AOA_2_8_0 0x4e1a60
// ?DeleteRemoved@CAIScriptHdlr@@QAEXXZ
void CAIScriptHdlr::DeleteRemoved()
{
    bool bDeleted;
    do
    {
        bDeleted = false;
        CObjectAI* pcPrev = NULL;
        CObjectAI* pcAI = m_pcFirstAI;
        while (pcAI != NULL)
        {
            if (pcAI->m_bRemove != false)
            {
                if (pcAI == m_pcLastAI)
                {
                    m_pcLastAI = NULL;
                }
                if (pcPrev != NULL)
                {
                    pcPrev->m_pcNext = pcAI->m_pcNext;
                }
                else
                {
                    m_pcFirstAI = pcAI->m_pcNext;
                }
                delete pcAI;
                bDeleted = true;
                break;
            }
            pcPrev = pcAI;
            pcAI = pcAI->m_pcNext;
        }
    } while (bDeleted);
}

// FUNCTION: AOA_2_8_0 0x4e1ab0
// ?FindAI@CAIScriptHdlr@@QAEPAVCObjectAI@@PAVCGameShip@@@Z
CObjectAI* CAIScriptHdlr::FindAI(CGameShip* pcShip)
{
    for (CObjectAI* pcAI = m_pcFirstAI; pcAI; pcAI = pcAI->m_pcNext)
    {
        if (pcAI->m_pcObjControlling == pcShip)
            return pcAI;
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4e1ad0
// ?FindParams@CAIScriptHdlr@@QAEPAUSAIParams@@PAVCGameShip@@@Z
SAIParams* CAIScriptHdlr::FindParams(CGameShip* pcShip)
{
    for (CObjectAI* pcAI = m_pcFirstAI; pcAI; pcAI = pcAI->m_pcNext)
    {
        if (pcAI->m_pcObjControlling == pcShip)
            return &pcAI->m_sParams;
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4e1b00
// ?RemoveObject@CAIScriptHdlr@@QAEXPAVCGameShip@@@Z
void CAIScriptHdlr::RemoveObject(CGameShip* pcShip)
{
    for (CObjectAI* pcAI = m_pcFirstAI; pcAI; pcAI = pcAI->m_pcNext)
    {
        if (pcAI->m_pcObjControlling == pcShip)
        {
            if (pcAI == m_pcLastAI)
                m_pcLastAI = NULL;
            pcAI->m_bRemove = true;
            for (int i = 0; i < EVENT_TYPES; i++)
            {
                for (SEventSubscriber* psSub = m_apsSubscribers[i]; psSub; psSub = psSub->m_psNext)
                {
                    if (psSub->pcObject == pcAI)
                        psSub->m_bDone = true;
                }
                DeleteDone(i);
            }
            pcAI->SetObjectControlling(NULL);
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4e1bc0
// ?ObjectToAI@CAIScriptHdlr@@QAEPAVCObjectAI@@PAVCGameShip@@PAVCShipSystem@@PAV2@PBD3@Z
CObjectAI* CAIScriptHdlr::ObjectToAI(CGameShip* pcShip, CShipSystem* pcSystem, CObjectAI* pcAI,
                                     const char* pcScript, const char* pcDatabase)
{
    CAIScript* pcNew = NewAIScript(pcScript, pcDatabase, &pcAI->m_sParams);
    if (!pcNew)
    {
        g_cLog.Printf("ERROR ::ObjectToAI NULL from NewAIScrip ; error %d on line %ld", m_iError, GetLine());
        return NULL;
    }
    if (m_iError != SCRIPT_OK)
    {
        g_cLog.Printf("ERROR ::ObjectToAI error %d on line %ld", m_iError, GetLine());
        delete pcNew;
        return NULL;
    }
    pcAI->m_pcScript = pcNew;
    pcAI->SetObjectControlling(pcShip);
    pcAI->SetName(pcShip->m_szName);
    pcAI->m_pcSystem = pcSystem;
    pcNew->m_pcAI = pcAI;
    pcNew->Subscribe(this, pcAI);
    if (FindParams(pcShip) && !pcSystem && pcShip->m_pcAI)
    {
        g_cLog.Printf("WARNING ::ObjectToAI tried to attach a second AI to an object");
        delete pcNew;
        return NULL;
    }
    pcAI->m_pcNext = m_pcFirstAI;
    m_pcFirstAI = pcAI;
    if (!pcSystem)
        pcShip->m_pcAI = pcAI;
    return pcAI;
}

// A name that begins with '~' ends the list of events.
inline int CAIScriptHdlr::CheckEvent(int iEvent)
{
    if (*s_apcEvents[iEvent] == '~')
        return Fail(SCRIPT_UNKNOWN_EVENT);
    return SCRIPT_OK;
}

inline int CAIScriptHdlr::ParseEvent()
{
    int iError;

    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    int iEvent = FindKeyword(s_apcEvents);
    if ((iError = CheckEvent(iEvent)) == SCRIPT_OK)
    {
        if (iEvent == EVENT_TIME)
            return ParseTimeEvent();
        else
        {
            g_cLog.Printf("::ParseEvent unhandled %s", m_szWord);
            return Fail(SCRIPT_UNHANDLED_EVENT);
        }
    }
    return iError;
}

inline int CAIScriptHdlr::ParseTerrain()
{
    int iError;

    if (!m_pcCurrentScript)
    {
        g_cLog.Printf("PANIC ::ParseTerrain CurrentScript is NULL");
        return SCRIPT_NULL;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    m_pcCurrentScript->SetTerrain(m_szRawWord);
    return SCRIPT_OK;
}

// FUNCTION: AOA_2_8_0 0x4e1d40
// ?NewAIScript@CAIScriptHdlr@@QAEPAVCAIScript@@PBD0PAUSAIParams@@@Z
CAIScript* CAIScriptHdlr::NewAIScript(const char* pcScript, const char* pcDatabase, SAIParams* psParams)
{
    if (m_pcText)
    {
        delete m_pcText;
        m_pcText = NULL;
    }

    FILE* pf = fopen(pcScript, "r");
    if (pf)
    {
        m_uTextSize = GetFileLength(pf);
        m_pcText = new char[m_uTextSize + 1];
        memset(m_pcText, 0, m_uTextSize + 1);
        fread(m_pcText, m_uTextSize, 1, pf);
        fclose(pf);
    }
    if (!m_pcText)
    {
        if (!pcDatabase)
        {
            g_cLog.Printf("PANIC ::NewAIScript [%s] not valid scenario, and datafile null", pcDatabase);
            return NULL;
        }
        CDataHandler cData(pcDatabase, 0);
        if (!cData.m_bOpen)
        {
            g_cLog.Printf("PANIC ::NewAIScript [%s] not valid datafile", pcDatabase);
            return NULL;
        }
        m_pcText = cData.GetEntry(pcScript, &m_uTextSize);
        if (!m_pcText)
        {
            g_cLog.Printf("PANIC ::NewAIScript [%s] not found in [%s]", pcScript, pcDatabase);
            return NULL;
        }
    }

    m_iError = SCRIPT_OK;
    m_pcCurrentScript = new CAIScript;
    m_uTextPos = 0;
    psParams->Reset();
    m_bEnd = false;
    int iError;
    while (m_uTextPos < m_uTextSize)
    {
        if ((iError = NextWord()) != SCRIPT_OK)
            return Abort(iError);
        if (m_bEnd)
            break;
        if (m_cWord.Compare("IF", false))
        {
            if ((iError = ParseEvent()) != SCRIPT_OK)
                return Abort(iError);
        }
        else if (m_cWord.Compare("PARAMS", false))
        {
            if ((iError = ParseParams(psParams)) != SCRIPT_OK)
                return Abort(iError);
        }
        else if (m_cWord.Compare("ELEMENT", false))
        {
            if ((iError = ParseElement()) != SCRIPT_OK)
                return Abort(iError);
        }
        else if (m_cWord.Compare("TERRAIN", false))
        {
            if ((iError = ParseTerrain()) != SCRIPT_OK)
                return Abort(iError);
        }
        else if (m_cWord.Compare("WAYPOINT", false))
        {
            if ((iError = ParseWaypoint()) != SCRIPT_OK)
                return Abort(iError);
        }
        else
            m_iError = SCRIPT_UNKNOWN_KEYWORD;
        if (m_iError != SCRIPT_OK)
            return Abort(m_iError);
    }
    return m_pcCurrentScript;

}

// FUNCTION: AOA_2_8_0 0x4e21b0
// ?ProcessEvent@CAIScriptHdlr@@QAEXPAUSAlliesTick@@@Z
void CAIScriptHdlr::ProcessEvent(SAlliesTick* psEvent)
{
    if (!psEvent)
        return;
    bool bAnyDone = false;
    for (SEventSubscriber* psSub = m_apsSubscribers[psEvent->m_dwUnk00]; psSub; psSub = psSub->m_psNext)
    {
        if (!psSub->pcObject)
            g_cLog.Printf("CAIScriptHdlr::ProcessEvent null I->pcObject");
        else if (psSub->pcObject->ProcessEvent(psEvent))
        {
            bAnyDone = true;
            psSub->m_bDone = true;
        }
    }
    if (bAnyDone)
        DeleteDone(psEvent->m_dwUnk00);
}

// FUNCTION: AOA_2_8_0 0x4e2260
// ?Subscribe@CAIScriptHdlr@@QAEXPAVCObjectAI@@H@Z
void CAIScriptHdlr::Subscribe(CObjectAI* pcAI, int iType)
{
    for (SEventSubscriber* psSub = m_apsSubscribers[iType]; psSub; psSub = psSub->m_psNext)
    {
        if (psSub->pcObject == pcAI)
            return;
    }
    SEventSubscriber* psNew = new SEventSubscriber;
    psNew->pcObject = pcAI;
    psNew->m_psNext = m_apsSubscribers[iType];
    m_apsSubscribers[iType] = psNew;
}

// FUNCTION: AOA_2_8_0 0x4e22d0
// ?NextWord@CAIScriptHdlr@@QAEHXZ
int CAIScriptHdlr::NextWord()
{
    m_szWord[0] = '\0';
    do
    {
        while (isspace(m_pcText[m_uTextPos]) && m_pcText[m_uTextPos])
            m_uTextPos++;
        if (!m_pcText[m_uTextPos])
            return SCRIPT_END;
        sscanf(&m_pcText[m_uTextPos], "%s", m_szWord);
        if (m_szWord[0] == '~' && m_szWord[1] == '~')
        {
            m_bEnd = true;
            break;
        }
        if (m_szWord[0] == '#')
        {
            while (m_pcText[m_uTextPos] != '\n' && m_pcText[m_uTextPos])
                m_uTextPos++;
            m_uTextPos++;
            if (!m_pcText[m_uTextPos])
                return SCRIPT_END;
            m_szWord[0] = '\0';
        }
    } while (!m_szWord[0]);
    m_cWord.Set(m_szWord);
    strcpy(m_szRawWord, m_szWord);
    StrUpper(m_szWord);
    m_uTextPos += strlen(m_szWord);
    return SCRIPT_OK;
}

// FUNCTION: AOA_2_8_0 0x4e2420
// ?ParseTimeEvent@CAIScriptHdlr@@QAEHXZ
int CAIScriptHdlr::ParseTimeEvent()
{
    bool bMission;
    int iHours, iMinutes, iSeconds;
    int iError;

    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    if (m_cWord.Compare("mission", false))
        bMission = true;
    else if (m_cWord.Compare("real", false))
        bMission = false;
    else
    {
        g_cLog.Printf("::ParseTimeEvent bad time type [%s]", m_cWord.Str());
        return SCRIPT_BAD_TIME_TYPE;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    sscanf(m_szWord, "%d:%d:%d", &iHours, &iMinutes, &iSeconds);
    if (!m_pcCurrentScript)
    {
        g_cLog.Printf("PANIC ::ParseTimeEvent CurrentScript is NULL");
        return SCRIPT_NULL;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    DWORD dwRepeat = (DWORD)(atof(m_szWord) * 1000.0);
    CTimeEvent* pcEvent = m_pcCurrentScript->AddTimeEvent();
    pcEvent->m_dwRepeat = dwRepeat;
    pcEvent->SetTime(iHours, iMinutes, iSeconds, bMission);
    if ((iError = ParseActions(pcEvent)) != SCRIPT_OK)
    {
        m_pcCurrentScript->RemoveEvent(pcEvent);
        return iError;
    }
    return SCRIPT_OK;
}

// FUNCTION: AOA_2_8_0 0x4e2590
// ?ParseActions@CAIScriptHdlr@@QAEHPAVCTimeEvent@@@Z
int CAIScriptHdlr::ParseActions(CTimeEvent* pcEvent)
{
    int iError;

    while (1)
    {
        if ((iError = NextWord()) != SCRIPT_OK)
            return Fail(iError);
        if (strcmp(m_szWord, "FI") == 0)
            return SCRIPT_OK;
        int iAction = FindKeyword(s_apcActions);
        if (*s_apcActions[iAction] == '~')
        {
            g_cLog.Printf("::ParseActions unrecognized %s", m_szWord);
            return SCRIPT_UNKNOWN_ACTION;
        }
        switch (iAction)
        {
        case ACTION_EMIT:
            iError = ParseEmitAction(pcEvent);
            break;
        case ACTION_GUESS:
            iError = ParseGuessTargetPositionAction(pcEvent);
            break;
        case ACTION_ACQUIRE:
            iError = ParseAcquireHostileAction(pcEvent);
            break;
        case ACTION_INTERCEPT:
            iError = ParseInterceptAction(pcEvent);
            break;
        default:
            g_cLog.Printf("::ParseActions unhandled %s", m_szWord);
            return SCRIPT_UNHANDLED_ACTION;
        }
        if (iError != SCRIPT_OK)
            return iError;
    }
}

// FUNCTION: AOA_2_8_0 0x4e2750
// ?ParseParams@CAIScriptHdlr@@QAEHPAUSAIParams@@@Z
int CAIScriptHdlr::ParseParams(SAIParams* psParams)
{
    int iError = SCRIPT_OK;

    if (!psParams)
    {
        g_cLog.Printf("PANIC ::ParseParams NULL psParams");
        return SCRIPT_NULL;
    }
    while (iError == SCRIPT_OK)
    {
        if ((iError = NextWord()) != SCRIPT_OK)
        {
            Fail(iError);
            continue;
        }
        if (strcmp(m_szWord, "PARAMEND") == 0)
            return SCRIPT_OK;
        int iParam = FindKeyword(s_apcParams);
        if (*s_apcParams[iParam] == '~')
        {
            g_cLog.Printf("::ParseParams unrecognized %s", m_szWord);
            return SCRIPT_UNKNOWN_PARAM;
        }
        if ((iError = NextWord()) != SCRIPT_OK)
        {
            Fail(iError);
            continue;
        }
        int iValue = (int)atof(m_szWord);
        float fValue = (float)atof(m_szWord);
        switch (iParam)
        {
        case PARAM_MAX_RANGE:
            if (fValue < 0.0f)
                return SCRIPT_BAD_PARAM;
            fValue *= 10.0f;
            psParams->m_fMaxAcquireRange2 = fValue * fValue;
            break;
        case PARAM_ATTACK_THREAT:
            if (iValue < 0 || iValue > 100)
                return SCRIPT_BAD_PARAM;
            psParams->m_iAttackThreat = iValue;
            break;
        case PARAM_HIGH_THREAT:
            if (fValue < 0.0f)
                return SCRIPT_BAD_PARAM;
            psParams->m_fPredictorHighThreat = fValue;
            break;
        case PARAM_OPEN_FIRE:
            if (fValue < 0.0f)
                return SCRIPT_BAD_PARAM;
            psParams->m_fPredictorOpenFire = fValue;
            break;
        case PARAM_DODGE:
            if (iValue < 0)
                return SCRIPT_BAD_PARAM;
            psParams->m_iMsToDodge = iValue;
            break;
        case PARAM_JINK:
            if (iValue < 0)
                return SCRIPT_BAD_PARAM;
            psParams->m_iMsToNextJink = iValue;
            break;
        case PARAM_PROXIMITY:
            if (iValue < 0)
                return SCRIPT_BAD_PARAM;
            psParams->m_iDodgeProximity = iValue * 10;
            break;
        case PARAM_REACQUIRE:
            if (iValue < 0)
                return SCRIPT_BAD_PARAM;
            psParams->m_iMsToReacquire = iValue;
            break;
        case PARAM_MODE:
            if (iValue < 0 || iValue >= 15)
                return SCRIPT_BAD_PARAM;
            psParams->m_cInitialMode = (char)iValue;
            break;
        case PARAM_WAYPOINT_SPEED:
            if (fValue < 0.0f)
                return SCRIPT_BAD_PARAM;
            psParams->m_fWaypointSpeed = fValue;
            break;
        case PARAM_TARGET_SPEED:
            if (fValue < 0.0f)
                return SCRIPT_BAD_PARAM;
            psParams->m_fTargetSpeed = fValue;
            break;
        case PARAM_RETURN_FIRE:
            if (iValue < 0)
                return SCRIPT_BAD_PARAM;
            psParams->m_iMsToReturnFire = iValue;
            break;
        default:
            g_cLog.Printf("::ParseActions unhandled %s", m_szWord);
            return SCRIPT_UNHANDLED_PARAM;
        }
    }
    return m_iError;
}

// FUNCTION: AOA_2_8_0 0x4e2ae0
// ?ParseElement@CAIScriptHdlr@@QAEHXZ
int CAIScriptHdlr::ParseElement()
{
    int iError;

    if (!m_pcCurrentScript)
    {
        g_cLog.Printf("PANIC ::ParseElement CurrentScript is NULL");
        return SCRIPT_NULL;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    if (strcmp(m_szWord, "USES") != 0)
        return SCRIPT_NO_USES;
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    m_pcCurrentScript->FindElement(m_szWord);
    SScriptElement* psElement = m_pcCurrentScript->AddElement();
    while (1)
    {
        if ((iError = NextWord()) != SCRIPT_OK)
            return Fail(iError);
        if (strcmp(m_szWord, "ELEMENTEND") == 0)
            return SCRIPT_OK;
        int iKeyword = FindKeyword(s_apcElement);
        if (*s_apcElement[iKeyword] == '~')
        {
            g_cLog.Printf("::ParseElement unrecognized %s", m_szWord);
            return SCRIPT_UNKNOWN_PARAM;
        }
        if ((iError = NextWord()) != SCRIPT_OK)
            return Fail(iError);
        int iValue = (int)atof(m_szWord);
        float fValue = (float)atof(m_szWord);
        switch (iKeyword)
        {
        case ELEMENT_STARTX:
            psElement->m_vStart.x = fValue;
            break;
        case ELEMENT_STARTY:
            psElement->m_vStart.y = fValue;
            break;
        case ELEMENT_STARTZ:
            psElement->m_vStart.z = fValue;
            break;
        case ELEMENT_VELX:
            psElement->m_vVelocity.x = fValue;
            break;
        case ELEMENT_VELY:
            psElement->m_vVelocity.y = fValue;
            break;
        case ELEMENT_VELZ:
            psElement->m_vVelocity.z = fValue;
            break;
        case ELEMENT_ORIENT:
            psElement->m_aafOrient[0][0] = fValue;
            if ((iError = NextWord()) != SCRIPT_OK)
                return Fail(iError);
            fValue = (float)atof(m_szWord);
            psElement->m_aafOrient[0][1] = fValue;
            if ((iError = NextWord()) != SCRIPT_OK)
                return Fail(iError);
            fValue = (float)atof(m_szWord);
            psElement->m_aafOrient[0][2] = fValue;
            if ((iError = NextWord()) != SCRIPT_OK)
                return Fail(iError);
            fValue = (float)atof(m_szWord);
            psElement->m_aafOrient[1][0] = fValue;
            if ((iError = NextWord()) != SCRIPT_OK)
                return Fail(iError);
            fValue = (float)atof(m_szWord);
            psElement->m_aafOrient[1][1] = fValue;
            if ((iError = NextWord()) != SCRIPT_OK)
                return Fail(iError);
            fValue = (float)atof(m_szWord);
            psElement->m_aafOrient[1][2] = fValue;
            if ((iError = NextWord()) != SCRIPT_OK)
                return Fail(iError);
            fValue = (float)atof(m_szWord);
            psElement->m_aafOrient[2][0] = fValue;
            if ((iError = NextWord()) != SCRIPT_OK)
                return Fail(iError);
            fValue = (float)atof(m_szWord);
            psElement->m_aafOrient[2][1] = fValue;
            if ((iError = NextWord()) != SCRIPT_OK)
                return Fail(iError);
            fValue = (float)atof(m_szWord);
            psElement->m_aafOrient[2][2] = fValue;
            break;
        case ELEMENT_TEAM:
            psElement->m_dwTeam = iValue;
            break;
        case ELEMENT_ODBFILE:
            strcpy(psElement->m_szOdbFile, GetRestOfLine());
            break;
        case ELEMENT_RECORDNAME:
            strcpy(psElement->m_szRecord, GetRestOfLine());
            break;
        case ELEMENT_AIRECORD:
            strcpy(psElement->m_szAIRecord, GetRestOfLine());
            break;
        case ELEMENT_AIFILE:
            strcpy(psElement->m_szAIFile, GetRestOfLine());
            break;
        case ELEMENT_NUMBER:
            psElement->m_iNumber = iValue;
            break;
        case ELEMENT_NAME:
            strcpy(psElement->m_szName, GetRestOfLine());
            break;
        default:
            g_cLog.Printf("::ParseActions unhandled %s", m_szWord);
            return SCRIPT_UNHANDLED_PARAM;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4e30f0
// ?ParseWaypoint@CAIScriptHdlr@@QAEHXZ
int CAIScriptHdlr::ParseWaypoint()
{
    int iError;

    if (!m_pcCurrentScript)
    {
        g_cLog.Printf("PANIC ::ParseTerrain CurrentScript is NULL");
        return SCRIPT_NULL;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    CStr cName(m_cWord.Str());
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    float fX = (float)atof(m_szWord);
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    float fY = (float)atof(m_szWord);
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    float fZ = (float)atof(m_szWord);
    SScriptWaypoint* psWaypoint = m_pcCurrentScript->AddWaypoint();
    if (!psWaypoint)
        return SCRIPT_NULL;
    psWaypoint->m_fX = fX;
    psWaypoint->m_fY = fY;
    psWaypoint->m_fZ = fZ;
    psWaypoint->m_cName = cName;
    return SCRIPT_OK;
}

// FUNCTION: AOA_2_8_0 0x4e3320
// ?ParseEmitAction@CAIScriptHdlr@@QAEHPAVCTimeEvent@@@Z
int CAIScriptHdlr::ParseEmitAction(CTimeEvent* pcEvent)
{
    int iError;
    int iType;

    if (!pcEvent)
    {
        g_cLog.Printf("::ParseEmitAction pcEvent NULL");
        return SCRIPT_NULL;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    if (m_cWord.CompareWild("Hostiles", false))
        iType = CActionEmit::EMIT_HOSTILE;
    else if (m_cWord.CompareWild("Friend", false))
        iType = CActionEmit::EMIT_FRIEND;
    else if (m_cWord.CompareWild("Unfriendl", false))
        iType = CActionEmit::EMIT_UNFRIENDLY;
    else if (m_cWord.CompareWild("Allied", false))
        iType = CActionEmit::EMIT_ALLIED;
    else if (m_cWord.CompareWild("Neutral", false))
        iType = CActionEmit::EMIT_NEUTRAL;
    else if (m_cWord.CompareWild("Team", false))
        iType = CActionEmit::EMIT_TEAM;
    else if (m_cWord.CompareWild("NotTeam", false))
        iType = CActionEmit::EMIT_NOT_TEAM;
    else if (m_cWord.CompareWild("Arena", false))
        iType = CActionEmit::EMIT_ARENA;
    else if (m_cWord.CompareWild("LastAttacked", false))
        iType = CActionEmit::EMIT_LAST_ATTACKED;
    else
        return SCRIPT_BAD_EMIT_TYPE;

    unsigned int uStart = m_uTextPos;
    while (m_pcText[m_uTextPos] != '"' && m_pcText[m_uTextPos])
        m_uTextPos++;
    if (!m_pcText[m_uTextPos])
    {
        m_uTextPos = uStart;
        return SCRIPT_NO_OPEN_QUOTE;
    }
    m_uTextPos++;

    char szText[0x1000];
    memset(szText, 0, sizeof(szText));
    int iOut = 0;
    while (m_pcText[m_uTextPos] != '"' && m_pcText[m_uTextPos])
        szText[iOut++] = m_pcText[m_uTextPos++];
    if (!m_pcText[m_uTextPos])
    {
        m_uTextPos = uStart;
        return SCRIPT_NO_CLOSE_QUOTE;
    }
    m_uTextPos++;

    CActionEmit* pcAction = new CActionEmit;
    pcAction->SetStringToEmit(szText);
    pcAction->m_iEmitType = iType;
    g_cLog.Printf("::ParseEmitAction will emit [%s] to [%d]", pcAction->m_pcString, iType);
    pcEvent->AddAction(pcAction);
    return SCRIPT_OK;
}

// FUNCTION: AOA_2_8_0 0x4e35c0
// ?ParseGuessTargetPositionAction@CAIScriptHdlr@@QAEHPAVCTimeEvent@@@Z
int CAIScriptHdlr::ParseGuessTargetPositionAction(CTimeEvent* pcEvent)
{
    int iError;
    int iAccuracy;

    if (!pcEvent)
    {
        g_cLog.Printf("::ParseGuessTargetPositionAction pcEvent NULL");
        return SCRIPT_NULL;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    if (m_cWord.Compare("ECM", false))
        iAccuracy = CActionGuessTargetPosition::ACCURACY_ECM;
    else if (m_cWord.Compare("RANDOM", false))
        iAccuracy = CActionGuessTargetPosition::ACCURACY_RANDOM;
    else
    {
        g_cLog.Printf("WARNING ::ParseGuessTargetPositionAction bad guess target %s", m_cWord.Str());
        return SCRIPT_BAD_GUESS_TARGET;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    int iTarget = atoi(m_cWord.Str());
    if (iTarget < 0 || iTarget > 100)
    {
        g_cLog.Printf("WARNING ::ParseGuessTargetPositionAction bad guess accuracy %d", iTarget);
        return SCRIPT_BAD_GUESS_ACCURACY;
    }
    CActionGuessTargetPosition* pcAction = new CActionGuessTargetPosition;
    pcAction->m_iAccuracy = iAccuracy;
    pcAction->m_iTarget = iTarget;
    pcEvent->AddAction(pcAction);
    return SCRIPT_OK;
}

// FUNCTION: AOA_2_8_0 0x4e3720
// ?ParseAcquireHostileAction@CAIScriptHdlr@@QAEHPAVCTimeEvent@@@Z
int CAIScriptHdlr::ParseAcquireHostileAction(CTimeEvent* pcEvent)
{
    int iError;

    if (!pcEvent)
    {
        g_cLog.Printf("CAIScriptHdlr::ParseAcquireHostileAction pcEvent NULL");
        return SCRIPT_NULL;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    float fRange = (float)atof(m_cWord.Str()) / 10.0f;
    if (fRange == 0.0f)
        return SCRIPT_BAD_RANGE;
    CActionAcquireHostile* pcAction = new CActionAcquireHostile;
    if (!pcAction)
        return SCRIPT_NULL;
    pcAction->m_fRange2 = fRange;
    pcEvent->AddAction(pcAction);
    return SCRIPT_OK;
}

// Aim at the waypoint, or at one that only has the name (placeholder name).
inline void SetPoint(CActionIntercept* pcAction, SScriptWaypoint* psWaypoint, const CStr& cName)
{
    if (psWaypoint)
        pcAction->SetWaypoint(*psWaypoint);
    else
    {
        SAIWaypoint sWaypoint;
        sWaypoint.m_cName.Set(cName);
        pcAction->SetWaypoint(sWaypoint);
    }
}
// FUNCTION: AOA_2_8_0 0x4e3ae0
// ??4SAIWaypoint@@QAEAAU0@ABU0@@Z
// FUNCTION: AOA_2_8_0 0x4e3870
// ?ParseInterceptAction@CAIScriptHdlr@@QAEHPAVCTimeEvent@@@Z
int CAIScriptHdlr::ParseInterceptAction(CTimeEvent* pcEvent)
{
    int iError;

    if (!pcEvent)
    {
        g_cLog.Printf("CAIScriptHdlr::ParseInterceptAction pcEvent NULL");
        return SCRIPT_NULL;
    }
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    CStr cName(m_cWord);
    SScriptWaypoint* psWaypoint = m_pcCurrentScript->FindWaypoint(cName.Str());
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    float fSpeed = (float)atof(m_szWord);
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    float fDelay = (float)atof(m_szWord);
    if ((iError = NextWord()) != SCRIPT_OK)
        return Fail(iError);
    float fUnk10 = (float)atof(m_szWord);
    CActionIntercept* pcAction = new CActionIntercept;
    if (!pcAction)
        return SCRIPT_NULL;
    SetPoint(pcAction, psWaypoint, cName);
    pcAction->SetTimes(fSpeed, fDelay, fUnk10);
    pcEvent->AddAction(pcAction);
    return SCRIPT_OK;
}
