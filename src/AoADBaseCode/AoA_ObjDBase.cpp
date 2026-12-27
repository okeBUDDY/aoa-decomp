// The object database (D:\dv\aoa\Src\AoADBaseCode\AoA_ObjDBase.cpp): named objects,
// ship types, ship systems and missions, loaded from data files when they are
// first asked for. The class name is a placeholder.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "ResMgr.hpp"
#include "AoAGame.h"
#include "GfxObj.hpp"
#include "AoA_ShipSystem.hpp"
#include "AoA_MissionData.hpp"
#include "AoA_Notify.hpp"

// SYNTHETIC: AOA_2_8_0 0x4cde40
// $E
// SYNTHETIC: AOA_2_8_0 0x4cde60
// $E
// GLOBAL: AOA_2_8_0 0x5e4200
CResMgr g_cResMgr;

// GLOBAL: AOA_2_8_0 0x5da2a0
static unsigned int s_uNextId = 1;

// FUNCTION: AOA_2_8_0 0x4cde70
// ??1SOdbRecord@@QAE@XZ
SOdbRecord::~SOdbRecord()
{
    Clear();
}

// FUNCTION: AOA_2_8_0 0x4cdee0
// ?Clear@SOdbRecord@@QAEXXZ
void SOdbRecord::Clear()
{
    switch (m_iType)
    {
    case ODBTYPE_SCENEOBJ:
        if (m_pcSceneObj)
        {
            delete m_pcSceneObj;
            m_pcSceneObj = NULL;
        }
        break;
    case ODBTYPE_GFXOBJ:
        if (m_pcGfxObj)
        {
            delete m_pcGfxObj;
            m_pcGfxObj = NULL;
        }
        break;
    case ODBTYPE_SHIPSYSTEM:
        if (m_pcSystem)
        {
            delete m_pcSystem;
            m_pcSystem = NULL;
        }
        break;
    case ODBTYPE_MISSION:
        if (m_pcMission)
        {
            delete m_pcMission;
            m_pcMission = NULL;
        }
    default:
#line 82 "D:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ObjDBase.cpp"
        AOA_ASSERT(pcVoidUnionPtr == NULL);
    }
    m_iType = 0;
}

// The counterpart of Read. The linker dropped it since nothing calls it; only its
// texts are left in the exe, in front of those of Read. The type's name is written in
// one place behind the four texts, the rest is taken from Read.
void SOdbRecord::Write(CDataStream& rcStream)
{
    const char* pcType;

    switch (m_iType)
    {
    case ODBTYPE_SCENEOBJ:   pcType = "Sco"; break;
    case ODBTYPE_GFXOBJ:     pcType = "Gob"; break;
    case ODBTYPE_SHIPSYSTEM: pcType = "Shs"; break;
    case ODBTYPE_MISSION:    pcType = "Msn"; break;
    default:                 return;
    }
    rcStream.WriteString(pcType);
    switch (m_iType)
    {
    case ODBTYPE_SCENEOBJ:
        m_pcSceneObj->Write(rcStream);
        break;
    case ODBTYPE_GFXOBJ:
        m_pcGfxObj->Write(rcStream);
        break;
    case ODBTYPE_SHIPSYSTEM:
        rcStream.Write((uint32)m_pcSystem->m_iType);
        m_pcSystem->Write(&rcStream);
        break;
    case ODBTYPE_MISSION:
        m_pcMission->Write(rcStream);
        break;
    }
}

// FUNCTION: AOA_2_8_0 0x4cdf80
// ?Read@SOdbRecord@@QAEXAAVCDataStream@@@Z
void SOdbRecord::Read(CDataStream& rcStream)
{
    CStr cType(rcStream.ReadString());
    if (cType == "Sco")
    {
        m_iType = ODBTYPE_SCENEOBJ;
        if (!m_pcSceneObj)
            m_pcSceneObj = new CSceneObj(NULL);
        m_pcSceneObj->Read(rcStream);
        m_cName = m_pcSceneObj->m_cTypeName;
    }
    else if (cType == "Gob")
    {
        m_iType = ODBTYPE_GFXOBJ;
        if (!m_pcGfxObj)
            m_pcGfxObj = new CGfxObj;
        m_pcGfxObj->Read(rcStream);
        m_cName = m_pcGfxObj->m_cName;
    }
    else if (cType == "Shs")
    {
        m_iType = ODBTYPE_SHIPSYSTEM;
        uint32 uSysType;
        rcStream.Read(uSysType);
        if (m_pcSystem)
        {
            delete m_pcSystem;
            m_pcSystem = NULL;
        }
        m_pcSystem = CShipSystem::Create("", uSysType);
        m_pcSystem->Read(&rcStream);
        m_cName = m_pcSystem->m_cName;
    }
    else if (cType == "Msn")
    {
        m_iType = ODBTYPE_MISSION;
        if (!m_pcMission)
            m_pcMission = new CMission(NULL);
        m_pcMission->Read(rcStream);
        m_cName = m_pcMission->m_cName;
    }
    else
        g_cLog.Printf("WARNING [SOdbRecord::Read]: Reading unkown record type.");
}

// FUNCTION: AOA_2_8_0 0x4ce340
// ??0CResMgr@@QAE@XZ
CResMgr::CResMgr() : m_cListeners(true)
{
    m_dwUnk54 = 0;
    m_iUnk58 = -1;
    m_bClosing = false;
    m_psIndex = NULL;
}

// SYNTHETIC: AOA_2_8_0 0x4ce3c0
// ??_GCResMgr@@UAEPAXI@Z

// FUNCTION: AOA_2_8_0 0x4ce3e0
// ??1CResMgr@@UAE@XZ
CResMgr::~CResMgr()
{
    m_bClosing = true;
    RemoveRecords();
    m_bClosing = false;
    Notify(0, ODBLINK_CHANGED, 0);
    for (unsigned int i = 0; i < m_cListeners.m_uCount; i++)
        m_cListeners[i]->OnClose();
    if (m_psIndex)
    {
        delete m_psIndex;
        m_psIndex = NULL;
    }
}

// FUNCTION: AOA_2_8_0 0x4ce660
// ?AddRecord@CResMgr@@QAEPAUSOdbRecord@@_NHIPBD@Z
SOdbRecord* CResMgr::AddRecord(bool bCreate, int iType, unsigned int uSysType, const char* pcName)
{
    SOdbRecord* psRecord = pcName ? FindRecord(iType, pcName) : NULL;
    if (!psRecord)
    {
        unsigned int uId = s_uNextId++;
        psRecord = NewRecord(uId);
#line 357 "D:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ObjDBase.cpp"
        AOA_ASSERT(psRecord);
        psRecord->m_iType = iType;
        if (pcName)
            psRecord->m_cName = pcName;
    }
    if (bCreate && !psRecord->pcVoidUnionPtr)
    {
        switch (iType)
        {
        case ODBTYPE_SCENEOBJ:
            psRecord->m_pcSceneObj = new CSceneObj(NULL);
            psRecord->m_pcSceneObj->m_cTypeName = psRecord->m_cName;
            break;
        case ODBTYPE_GFXOBJ:
            psRecord->m_pcGfxObj = new CGfxObj;
            psRecord->m_pcGfxObj->m_cName = psRecord->m_cName;
            break;
        case ODBTYPE_SHIPSYSTEM:
            psRecord->m_pcSystem = CShipSystem::Create(psRecord->m_cName, uSysType);
            break;
        case ODBTYPE_MISSION:
            psRecord->m_pcMission = new CMission(NULL);
            psRecord->m_pcMission->m_cName.Set(psRecord->m_cName);
            break;
        default:
#line 387
            AOA_ASSERT(false);
        }
    }
    if (!m_bClosing)
    {
        Notify(0, ODBLINK_CHANGED, 0);
        for (unsigned int i = 0; i < m_cListeners.m_uCount; i++)
            m_cListeners[i]->OnRecord(iType, psRecord->m_cName, psRecord->pcVoidUnionPtr);
    }
    return psRecord;
}

// FUNCTION: AOA_2_8_0 0x4ce8e0
// ?GetType@CResMgr@@QAEHAAVCStr@@@Z
int CResMgr::GetType(CStr& rcName)
{
    const char* pcStart = rcName.Str();
    const char* pcDot = pcStart + rcName.GetLength() - 1;
    while (pcDot != pcStart && *pcDot != '.')
        pcDot--;
    if (pcDot == pcStart)
        return 0;
    int iType = 0;
    if (pcDot)
    {
        CStr cExt(pcDot + 1);
        if (cExt == "Sco")
            iType = ODBTYPE_SCENEOBJ;
        else if (cExt == "Gob")
            iType = ODBTYPE_GFXOBJ;
        else if (cExt == "Shs")
            iType = ODBTYPE_SHIPSYSTEM;
        else if (cExt == "Msn")
            iType = ODBTYPE_MISSION;
        if (iType)
            rcName.Truncate(pcDot - pcStart);
    }
    return iType;
}

// Gives rcName the extension szExt.
void CResMgr::SetExt(CStr& rcName, const char* szExt)
{
#line 460
    AOA_ASSERT(szExt);
    GetType(rcName);
    AddExt(rcName, szExt);
}

// FUNCTION: AOA_2_8_0 0x4ceb20
// ?GetDataHdlr@CResMgr@@QAEPAVCDataHandler@@VCStr@@@Z
CDataHandler* CResMgr::GetDataHdlr(CStr cFile)
{
    CPtrIDNode<CDataHandler, CStr>* pcNode;
    for (pcNode = m_cHandlers.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        if (cFile.Compare(pcNode->GetItem()->m_acFile, false))
            break;
    if (pcNode)
        return pcNode->m_pcItem;
    CDataHandler* pcDataHdlr = new CDataHandler(NULL, 0);
#line 491 "D:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ObjDBase.cpp"
    AOA_ASSERT(pcDataHdlr);
    pcDataHdlr->m_bCaseSensitive = false;
    pcDataHdlr->m_bWild = true;
    bool bOk = pcDataHdlr->ReadIn(cFile, 0);
    if (!bOk)
    {
        g_cLog.Printf("[GetDataHdlr] unable to find data file [%s]", cFile.Str());
        return NULL;
    }
#line 500
    AOA_ASSERT(pcDataHdlr->IsValid());
    AddDataHdlr(pcDataHdlr, cFile);
    CStr cName(0x40u);
    SDataEntry sEntry;
    for (unsigned int i = 0; pcDataHdlr->GetEntryInfo(i, &sEntry); i++)
    {
        if (strcmp(sEntry.m_acName, "DataBaseIndex") == 0)
        {
            if (m_psIndex)
            {
                delete m_psIndex;
                m_psIndex = NULL;
            }
            unsigned int uSize;
            m_psIndex = (SOdbIndexEntry*)pcDataHdlr->GetEntry(i, &uSize);
            m_uIndexCount = uSize / sizeof(SOdbIndexEntry);
        }
        else
        {
            cName.Set(sEntry.m_acName);
            int iType = GetType(cName);
            if (iType)
            {
                SOdbRecord* psRecord = AddRecord(false, iType, 0, cName);
                psRecord->m_cFile = cFile;
            }
        }
    }
    return pcDataHdlr;
}

// FUNCTION: AOA_2_8_0 0x4cee20
// ?GetDataHdlr@CResMgr@@QAEPAVCDataHandler@@PBD@Z
CDataHandler* CResMgr::GetDataHdlr(const char* pcFile)
{
    return GetDataHdlr(CStr(pcFile));
}

// FUNCTION: AOA_2_8_0 0x4cee50
// ??YCStr@@QAEAAV0@D@Z

// FUNCTION: AOA_2_8_0 0x4ceec0
// ?GetNames@CResMgr@@QAEXPAV?$CVarArray@VCStr@@@@PBD@Z
void CResMgr::GetNames(CVarArray<CStr>* pcNames, const char* pcDataBase)
{
    CDataHandler* pcDataHdlr = GetDataHdlr(CStr(pcDataBase));
    CStr cName(0x40u);
    SDataEntry sEntry;
    for (unsigned int i = 0; pcDataHdlr->GetEntryInfo(i, &sEntry); i++)
    {
        cName.Set(sEntry.m_acName);
        if (GetType(cName) == ODBTYPE_SCENEOBJ)
        {
            SOdbRecord* psRecord = FindRecord(ODBTYPE_SCENEOBJ, cName);
            if (!psRecord || !psRecord->pcVoidUnionPtr)
            {
                unsigned int uSize = 0;
                char* pcData = pcDataHdlr->GetEntry(i, &uSize);
                CDataStream cStream;
                cStream.SetBuffer(pcData, uSize);
                psRecord = AddRecord(false, ODBTYPE_SCENEOBJ, 0, cName);
                psRecord->Read(cStream);
            }
            CSceneObj* pcSceneObj = psRecord->GetSceneObj();
            if (!pcSceneObj)
                return;
            if (pcSceneObj->GetRole() == 2)
                pcNames->Add(1, pcSceneObj->GetTypeNamePtr());
        }
    }
}

// FUNCTION: AOA_2_8_0 0x4cf160
// ?FindObjType@CResMgr@@QAEPAVCSceneObj@@PBD@Z
CSceneObj* CResMgr::FindObjType(const char* pcName)
{
    SOdbRecord* psRecord = FindRecordWild(ODBTYPE_SCENEOBJ, pcName);
    if (psRecord)
    {
        if (!psRecord->pcVoidUnionPtr && !psRecord->m_cFile.IsEmpty())
        {
            CDataHandler* pcDataHdlr = GetDataHdlr(psRecord->m_cFile);
#line 804 "D:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ObjDBase.cpp"
            AOA_ASSERT(pcDataHdlr);
            CStr cName(0x40, CStr::CLEAR_BUFFER);
            cName = psRecord->m_cName;
            SetExt(cName, "Sco");
            unsigned int uSize = 0;
            char* pcData = pcDataHdlr->GetEntry(cName, &uSize);
            if (pcData)
            {
                CDataStream cStream;
                cStream.SetBuffer(pcData, uSize);
                psRecord->Read(cStream);
            }
        }
        return psRecord->GetSceneObj();
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4cf3c0
// ?FindObjType@CResMgr@@QAEPAVCSceneObj@@I@Z
CSceneObj* CResMgr::FindObjType(unsigned int uId)
{
    if (m_psIndex && (uId & 0x4000))
    {
        for (unsigned int i = 0; i < m_uIndexCount; i++)
        {
            if (uId == m_psIndex[i].m_uId)
                return FindObjType(m_psIndex[i].m_acName);
        }
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4cf410
// ?Load@CResMgr@@QAEPAXPBD@Z
void* CResMgr::Load(const char* pcName)
{
    SOdbRecord* psRecord = FindRecordWild(ODBTYPE_GFXOBJ, pcName);
    if (psRecord)
    {
        if (!psRecord->pcVoidUnionPtr && !psRecord->m_cFile.IsEmpty())
        {
            CDataHandler* pcDataHdlr = GetDataHdlr(psRecord->m_cFile);
#line 885 "D:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ObjDBase.cpp"
            AOA_ASSERT(pcDataHdlr);
            CStr cName(0x40, CStr::CLEAR_BUFFER);
            cName = psRecord->m_cName;
            SetExt(cName, "Gob");
            unsigned int uSize = 0;
            char* pcData = pcDataHdlr->GetEntry(cName, &uSize);
            if (pcData)
            {
                CDataStream cStream;
                cStream.SetBuffer(pcData, uSize);
                psRecord->Read(cStream);
            }
        }
        return psRecord->GetGfxObj();
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4cf670
// ?FindSystem@CResMgr@@QAEPAVCShipSystem@@PBD@Z
CShipSystem* CResMgr::FindSystem(const char* pcName)
{
    SOdbRecord* psRecord = FindRecordWild(ODBTYPE_SHIPSYSTEM, pcName);
    if (psRecord)
    {
        if (!psRecord->pcVoidUnionPtr && !psRecord->m_cFile.IsEmpty())
        {
            CDataHandler* pcDataHdlr = GetDataHdlr(psRecord->m_cFile);
#line 1102 "D:\\dv\\aoa\\Src\\AoADBaseCode\\AoA_ObjDBase.cpp"
            AOA_ASSERT(pcDataHdlr);
            CStr cName(0x40, CStr::CLEAR_BUFFER);
            cName = psRecord->m_cName;
            SetExt(cName, "Shs");
            unsigned int uSize = 0;
            char* pcData = pcDataHdlr->GetEntry(cName, &uSize);
            if (pcData)
            {
                CDataStream cStream;
                cStream.SetBuffer(pcData, uSize);
                psRecord->Read(cStream);
            }
        }
        return psRecord->GetSystem();
    }
    return NULL;
}

// FUNCTION: AOA_2_8_0 0x4cf8d0
// ?FindSystem@CResMgr@@QAEPAVCShipSystem@@I@Z
CShipSystem* CResMgr::FindSystem(unsigned int uId)
{
    if (m_psIndex && (uId & 0x8000))
    {
        for (unsigned int i = 0; i < m_uIndexCount; i++)
        {
            if (uId == m_psIndex[i].m_uId)
                return FindSystem(m_psIndex[i].m_acName);
        }
    }
    return NULL;
}

// TEMPLATE: AOA_2_8_0 0x4cf920
// ?AddNode@?$CLinkIDList@USOdbRecord@@I@@QAEPAV?$CLinkIDNode@USOdbRecord@@I@@ABI@Z
// SYNTHETIC: AOA_2_8_0 0x4cfac0
// ??_G?$CLinkIDNode@USOdbRecord@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59df3c
// class CLinkIDNode<SOdbRecord, unsigned int>
// TEMPLATE: AOA_2_8_0 0x4cfbf0
// ?Add@?$CPtrIDList@VCDataHandler@@VCStr@@@@QAEPAV?$CPtrIDNode@VCDataHandler@@VCStr@@@@PAVCDataHandler@@ABVCStr@@_N@Z
// SYNTHETIC: AOA_2_8_0 0x4cfe80
// ??_G?$CPtrIDNode@VCDataHandler@@VCStr@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59df44
// class CPtrIDNode<CDataHandler, class CStr>
// TEMPLATE: AOA_2_8_0 0x4cfea0
// ??1?$CPtrIDNode@VCDataHandler@@VCStr@@@@UAE@XZ
