// The manager of the .sfx effects (DirectXCode, 0x527340-0x52a5ef; no assert
// names the file, which lies between DxEditBox.cpp and DxFVF.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include <d3d.h>
#include "AoA_Notify.hpp"
#include "DxSmokeEmitter.hpp"

// GLOBAL: 0x607818
// GLOBAL: AOA_2_8_0 0x607818
CGfxSfxMgr* CGfxSfxMgr::s_pcLast;
// GLOBAL: 0x5dd8c8
// GLOBAL: AOA_2_8_0 0x5dd8c8
unsigned int CGfxSfxMgr::s_uNextGroup = 1;
// GLOBAL: 0x5dd8cc
// GLOBAL: AOA_2_8_0 0x5dd8cc
unsigned int CGfxSfxMgr::s_uNextEmitter = 1;

// FUNCTION: AOA_2_8_0 0x527340
// ??0CGfxSfxMgr@@QAE@XZ
CGfxSfxMgr::CGfxSfxMgr()
{
    srand(GetTickCount());
    m_fFade = 1.0f;
    m_bUnk44 = true;
    m_bThermal = false;
    m_pcCurEmitter = NULL;
    m_pcCurGroup = NULL;
    m_fScale = 10.0f;
    m_iKind = 0;
    s_pcLast = this;
    m_cFiles.SetGrowBy(100);
    m_cUnk78.SetGrowBy(100);
}

// FUNCTION: AOA_2_8_0 0x527430
// ?MoveSphere@CFxSphereHdlr@@UAEXKKMMM@Z

// FUNCTION: AOA_2_8_0 0x527440
// ??1CGfxSfxMgr@@QAE@XZ
CGfxSfxMgr::~CGfxSfxMgr()
{
}

// FUNCTION: AOA_2_8_0 0x527740
// ?AddEmitter@CGfxSfxMgr@@QAEPAVCDxSmokeEmitter@@I@Z
CDxSmokeEmitter* CGfxSfxMgr::AddEmitter(unsigned int uGroup)
{
    CDxSmokeEmitter* pcEmitter = m_cEmitters.Add(new CDxSmokeEmitter(m_iKind), true)->GetItem();
    pcEmitter->SetId(s_uNextEmitter++);
    CStr cName;
    cName.Format("Emitter-%d", pcEmitter->GetId());
    pcEmitter->SetName(cName);
    pcEmitter->SetMgr(this);
    if (uGroup)
    {
        CGfxSfx* pcGroup = FindGroup(uGroup);
        if (!pcGroup)
        {
            cName.Format("Group-%d", uGroup);
            pcGroup = AddGroup(cName, uGroup);
        }
        if (pcGroup)
            pcGroup->AddEmitter(pcEmitter);
    }
    pcEmitter->Restart();
    return pcEmitter;
}

// FUNCTION: AOA_2_8_0 0x5279a0
// ?RemoveEmitter@CGfxSfxMgr@@QAEXPBDI@Z
void CGfxSfxMgr::RemoveEmitter(const char* pcName, unsigned int uId)
{
    CPtrDNode<CDxSmokeEmitter>* pcNode = NULL;
    if (pcName)
        pcNode = FindEmitterNode(pcName);
    else if (uId)
        pcNode = FindEmitterNode(uId);
    if (pcNode)
        delete pcNode;
}

// FUNCTION: AOA_2_8_0 0x527a10
// ?Find@CGfxSfxMgr@@QAEPAVCGfxSfx@@PBDI@Z
CGfxSfx* CGfxSfxMgr::Find(const char* pcName, unsigned int uId)
{
    for (CLinkIDNode<CGfxSfx, unsigned int>* pcNode = m_cGroups.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
    {
        CGfxSfx* pcGroup = pcNode->m_pcItem;
        if (pcName)
        {
            if (pcGroup->m_cName.Compare(pcName, false))
                return pcNode->m_pcItem;
        }
        else if (pcGroup->m_uId == uId)
            return pcNode->m_pcItem;
    }
    return NULL;
}

static inline void LoadSmokeImage(const char* pcFile)
{
    if (g_pcGfx && g_pcGfx->m_bActive)
        g_pcGfx->m_pImageMgr->Load(pcFile, false, 0, 0);
}

static inline CDataStream* GetData(CDataFile& rcFile) { return &rcFile.m_cData; }
static inline void ClearFindData(WIN32_FIND_DATA& rsFind) { memset(&rsFind, 0, sizeof(rsFind)); }

// a new entry with a name; its index goes to *puIndex
static inline SFxFile* AddFile(CGfxSfxMgr* pcMgr, const char* pcName, unsigned int* puIndex)
{
    *puIndex = pcMgr->m_cFiles.Add(1, NULL);
    SFxFile* psFile = &pcMgr->m_cFiles[*puIndex];
    psFile->m_cName = pcName;
    return psFile;
}

static inline void RemoveFile(CGfxSfxMgr* pcMgr, unsigned int uIndex) { pcMgr->m_cFiles.Remove(uIndex, uIndex); }

// reads an entry of the archive; false if it is empty
static inline bool ReadEntry(CDataHdlr& rcArchive, SDataEntry* psEntry, unsigned int* puSize, char** ppcData)
{
    char* pcData = rcArchive.GetEntry(psEntry->m_acName, puSize);
    *ppcData = pcData;
    if (pcData == NULL)
        return false;
    return true;
}

// names a file after its entry in the archive
static inline void SetFileName(SFxFile* psFile, SDataEntry& rsEntry)
{
    const char* pcName = rsEntry.m_acName;
    CStr& rcName = psFile->m_cName;
    rcName = pcName;
}

// FUNCTION: AOA_2_8_0 0x527a60
// ?LoadArchive@CGfxSfxMgr@@QAE_NPBD@Z
bool CGfxSfxMgr::LoadArchive(const char* pcFile)
{
    CDataHdlr cArchive;
    if (!cArchive.Create(pcFile, 0))
        return false;
    const WORD& rusEntries = cArchive.m_usEntries;
    unsigned int uNum = rusEntries;
    for (unsigned int i = 0; i < uNum; i++)
    {
        SDataEntry sEntry;
        if (cArchive.GetEntryInfo(i, &sEntry))
        {
            unsigned int uSize;
            char* pcData;
            if (ReadEntry(cArchive, &sEntry, &uSize, &pcData))
            {
                CDataStream cData;
                cData.Attach(pcData, uSize);
                unsigned int uIndex;
                unsigned int* puIndex = &uIndex;
                SFxFile* psFile = FindFile(sEntry.m_acName, puIndex);
                if (!psFile)
                {
                    uIndex = m_cFiles.Add(1, NULL);
                    psFile = &m_cFiles[uIndex];
                    SetFileName(psFile, sEntry);
                }
                if (!Load(psFile, &cData, false))
                    RemoveFile(this, uIndex);
            }
        }
    }
    CStr cDir;
    {
        CStr cFile(pcFile);
        SplitPath(cFile, &cDir, NULL);
    }
    cDir += "fx\\";
    return LoadDir(cDir);
}

// FUNCTION: AOA_2_8_0 0x527e20
// ?LoadDir@CGfxSfxMgr@@QAE_NPBD@Z
bool CGfxSfxMgr::LoadDir(const char* pcDir)
{
    LoadSmokeImage("SmokeFx3b.tga");
    CStr cDir(pcDir);
    if (cDir.GetLength())
    {
        char cLast = cDir.Str()[cDir.GetLength() - 1];
        if (cLast != '\\' && cLast != '/')
            cDir += '\\';
    }
    WIN32_FIND_DATA sFind;
    ClearFindData(sFind);
    CDataFile cFile;
    HANDLE hFind = FindFirstFile(cDir + "*.sfx", &sFind);
    BOOL bMore = (bool)(hFind != INVALID_HANDLE_VALUE);
    while (bMore)
    {
        cFile.Open(cDir + sFind.cFileName, 5);
        if (cFile.IsLoaded())
        {
            unsigned int uIndex;
            SFxFile* psFile = FindFile(sFind.cFileName, &uIndex);
            if (!psFile)
                psFile = AddFile(this, sFind.cFileName, &uIndex);
            if (Load(psFile, GetData(cFile), false))
            {
                cFile.Open(cDir + "thermal\\" + sFind.cFileName, 5);
                if (cFile.IsLoaded())
                    Load(psFile, GetData(cFile), true);
            }
            else
                RemoveFile(this, uIndex);
        }
        bMore = FindNextFile(hFind, &sFind);
    }
    FindClose(hFind);
    return true;
}

// FUNCTION: AOA_2_8_0 0x528160
// ??H@YA?AVCStr@@ABV0@PBD@Z
CStr operator+(const CStr& rcLeft, const char* pcRight)
{
    unsigned int uLeft = rcLeft.m_uLength;
    unsigned int uRight = pcRight ? strlen(pcRight) : 0;
    CStr cResult(uLeft + uRight + 1, CStr::RAW_BUFFER);
    if (uLeft)
        memcpy(cResult.m_pcStr, rcLeft.Str(), uLeft);
    if (uRight)
        memcpy(cResult.m_pcStr + uLeft, pcRight, uRight + 1);
    cResult.m_uLength = cResult.m_pcStr == NULL ? 0 : strlen(cResult.m_pcStr);
    return cResult;
}

// FUNCTION: AOA_2_8_0 0x528280
// ?Load@CGfxSfxMgr@@QAE_NPAUSFxFile@@PAVCDataStream@@_N@Z
bool CGfxSfxMgr::Load(SFxFile* psFile, CDataStream* pcStream, bool bThermal)
{
    CGfxSfxMgr cMgr;
    psFile->m_cEmitters.Remove(-1, -1);
    unsigned int uCount = 0;
    if (cMgr.Read(pcStream))
    {
        uCount = cMgr.m_cEmitters.GetCount();
        if (uCount)
        {
            CVarArray<CDxSmokeEmitter>& rcList = psFile->m_cEmitters;
            unsigned int i = rcList.Add(uCount, NULL);
            for (CDxSmokeEmitter* pcEmitter = cMgr.GetFirstEmitter(); pcEmitter; pcEmitter = cMgr.GetNextEmitter(), i++)
            {
                CDxSmokeEmitter& rcEmitter = rcList[i];
                rcEmitter = *pcEmitter;
                if (bThermal)
                    rcEmitter.m_uThermal = 1;
                float fScale = m_fScale;
                if (fScale != 1.0f)
                    rcEmitter.Scale(fScale);
                if (IsStrEmpty(pcEmitter->m_cTexture))
                    g_cLog.Printf("Cache effect(%s) has no texture defined", psFile->m_cName.Str());
                if (!IsStrEmpty(pcEmitter->m_cTexture))
                {
                    if (!g_pcGfx->m_pImageMgr->Find(0, pcEmitter->m_cTexture.Str()))
                        g_pcGfx->m_pImageMgr->Load(pcEmitter->m_cTexture.Str(), false, 0, 0);
                }
            }
        }
    }
    return uCount != 0;
}

// Helpers of CGfxSfxMgr::Add (placeholder names).
static inline void SetAxesOf(CMatrix& rcMatrix, const CVector& rvRight, const D3DVECTOR& rvUp, const D3DVECTOR& rvDir)
{
    rcMatrix.m_vRight.x = rvRight.x;
    rcMatrix.m_vRight.y = rvRight.y;
    rcMatrix.m_vRight.z = rvRight.z;
    rcMatrix.m_vUp = rvUp;
    rcMatrix.m_vDir = rvDir;
}

static inline void CopyEmitter(CDxSmokeEmitter* pcEmitter, const CDxSmokeEmitter& rcFrom)
{
    *pcEmitter = rcFrom;
}

static inline void MoveEmitter(CDxSmokeEmitter* pcEmitter, const CVector& rvMove)
{
    pcEmitter->m_cShape.SetPos(rvMove + pcEmitter->m_cShape.GetPos());
}

static inline void TurnEmitter(CDxSmokeEmitter* pcEmitter, CMatrix& rcMatrix)
{
    pcEmitter->m_cShape.Turn(rcMatrix);
}

// FUNCTION: AOA_2_8_0 0x528590
// ?Add@CGfxSfxMgr@@QAEPAVCGfxSfx@@PBDPBVCVector@@I11@Z
CGfxSfx* CGfxSfxMgr::Add(const char* pcFile, const CVector* pvPos, unsigned int uId, const CVector* pvDir, const CVector* pvUp)
{
    CMatrix cMatrix;
    cMatrix.SetIdentity();
    if (pvDir && pvUp)
    {
        CVector vRight;
        vRight.Cross(*pvDir, *pvUp);
        vRight.Normalize();
        SetAxesOf(cMatrix, vRight, *pvDir, *pvUp);
    }
    SFxFile* psFile = FindFile(pcFile);
    if (!psFile)
        return NULL;
    CGfxSfx* pcGroup = NULL;
    if (uId)
    {
        pcGroup = FindGroup(uId);
        if (!pcGroup)
            pcGroup = AddGroup(pcFile, uId);
    }
    for (unsigned int i = 0; i < psFile->m_cEmitters.m_uCount; i++)
    {
        CDxSmokeEmitter* pcEmitter = AddEmitter(uId);
        CopyEmitter(pcEmitter, psFile->m_cEmitters[i]);
        MoveEmitter(pcEmitter, *pvPos);
        TurnEmitter(pcEmitter, cMatrix);
    }
    return pcGroup;
}

// FUNCTION: AOA_2_8_0 0x5287e0
// ?BindTexture@CGfxSfxMgr@@QAEXK@Z
void CGfxSfxMgr::BindTexture(DWORD dwHandle)
{
    g_pcGfx->m_pImageMgr->SetTexture(dwHandle, NULL, 0);
}

// FUNCTION: AOA_2_8_0 0x528800
// ?LoadTexture@CGfxSfxMgr@@QAEKPBD@Z
DWORD CGfxSfxMgr::LoadTexture(const char* pcFile)
{
    return g_pcGfx->m_pImageMgr->Load(pcFile, false, 0, 0);
}

// FUNCTION: AOA_2_8_0 0x528820
// ?SetMatrix@CGfxSfxMgr@@QAEXIPBVCMatrix@@@Z
void CGfxSfxMgr::SetMatrix(unsigned int uId, const CMatrix* pcMatrix)
{
    if (uId && pcMatrix)
    {
        CGfxSfx* pcGroup = FindGroup(uId);
        if (pcGroup)
            pcGroup->SetMatrix(pcMatrix);
    }
    else
    {
        for (CLinkIDNode<CGfxSfx, unsigned int>* pcNode = m_cGroups.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            CGfxSfx* pcGroup = pcNode->m_pcItem;
            CGfxItemBase* pcItem = (CGfxItemBase*)pcGroup->FindLink(CGfxItemBase::ceLinkGfxItemBase);
            if (pcItem)
                pcGroup->SetMatrix(pcItem->GetWorldMatrix());
        }
    }
}

// FUNCTION: AOA_2_8_0 0x5288c0
// ?Update@CGfxSfxMgr@@QAE_NPAUSView@CDx7Api@@_N@Z
bool CGfxSfxMgr::Update(CDx7Api::SView* psView, bool bRemove)
{
    bool bAny = false;
    // the nearer ones first
    CPtrDNode<CDxSmokeEmitter>* pcNode = m_cEmitters.m_pcFirstNode;
    while (pcNode)
    {
        CPtrDNode<CDxSmokeEmitter>* pcBefore = NULL;
        CPtrDNode<CDxSmokeEmitter>* pcPrev = pcNode->m_pcPrev;
        float fDist = pcNode->m_pcItem->m_cShape.m_vPos.GetDistance((const CVector&)psView->m_vPos);
        for (float fPrev = fDist + 1.0f; fPrev > fDist && pcPrev; pcPrev = pcPrev->m_pcPrev)
        {
            fPrev = pcPrev->m_pcItem->m_cShape.m_vPos.GetDistance((const CVector&)psView->m_vPos);
            if (fPrev > fDist)
                pcBefore = pcPrev;
        }
        CPtrDNode<CDxSmokeEmitter>* pcMove = pcNode;
        pcNode = pcNode->m_pcNext;
        if (pcBefore)
            pcMove->MoveBefore(pcBefore);
    }
    pcNode = m_cEmitters.m_pcFirstNode;
    while (pcNode)
    {
        bAny |= pcNode->m_pcItem->Update(psView);
        CPtrDNode<CDxSmokeEmitter>* pcDone = NULL;
        if (bRemove && pcNode->m_pcItem->IsDone())
            pcDone = pcNode;
        pcNode = pcNode->m_pcNext;
        pcDone->DeleteNode();
    }
    return bAny;
}

// FUNCTION: AOA_2_8_0 0x528b20
// ?Draw@CGfxSfxMgr@@QAEXPAUIDirect3DDevice7@@_N@Z
void CGfxSfxMgr::Draw(IDirect3DDevice7* piDevice, bool bScene)
{
    if (piDevice && m_cEmitters.m_uNodeCount)
    {
        if (bScene)
            piDevice->BeginScene();
        CMatrix cMatrix;
        piDevice->SetTransform(D3DTRANSFORMSTATE_WORLD, (D3DMATRIX*)&cMatrix);
        for (CPtrDNode<CDxSmokeEmitter>* pcNode = m_cEmitters.m_pcLastNode; pcNode; pcNode = pcNode->m_pcPrev)
        {
            CDxSmokeEmitter* pcEmitter = pcNode->m_pcItem;
            if ((m_bThermal && pcEmitter->m_uThermal == 1) || (!m_bThermal && pcEmitter->m_uThermal == 0))
                pcEmitter->Draw(piDevice);
        }
        if (bScene)
            piDevice->EndScene();
    }
}

// FUNCTION: AOA_2_8_0 0x528bb0
// ?GetFade@CGfxSfxMgr@@QAEMPBVCVector@@@Z
float CGfxSfxMgr::GetFade(const CVector* pvPos)
{
    float fFade = m_fFade;
    if (fFade < 1.0f)
    {
        for (CLinkIDNode<SFxSphere, unsigned int>* pcNode = m_cSpheres.m_pcFirstNode; pcNode; pcNode = pcNode->m_pcNext)
        {
            SFxSphere* psSphere = pcNode->m_pcItem;
            float fPart = (psSphere->m_fRadius - psSphere->m_vPos.GetDistance(*pvPos)) / psSphere->m_fRadius;
            if (fPart < 0.0f)
                fPart = 0.0f;
            fPart = fPart * psSphere->m_fStrength / psSphere->m_fRadius;
            if (fPart > 1.0f)
                fPart = 1.0f;
            fFade += 1.0f - fPart;
        }
    }
    if (fFade > 1.0f)
        fFade = 1.0f;
    return fFade;
}

// FUNCTION: AOA_2_8_0 0x528c60
// ?SetSphere@CGfxSfxMgr@@UAEXPBUSFxSphereInfo@@@Z
void CGfxSfxMgr::SetSphere(const SFxSphereInfo* psInfo)
{
    CLinkIDNode<SFxSphere, unsigned int>* pcNode = FindSphere(psInfo->m_dwOwner, psInfo->m_dwId);
    if (!pcNode)
        pcNode = m_cSpheres.AddNode();
    *(SFxSphereInfo*)pcNode->m_pcItem = *psInfo;
}

// FUNCTION: AOA_2_8_0 0x528cb0
// ?RemoveSphere@CGfxSfxMgr@@UAEXKK@Z
void CGfxSfxMgr::RemoveSphere(DWORD dwOwner, DWORD dwId)
{
    CLinkIDNode<SFxSphere, unsigned int>* pcNode = FindSphere(dwOwner, dwId);
    pcNode->DeleteNode();
}

// FUNCTION: AOA_2_8_0 0x528cf0
// ?MoveSphere@CGfxSfxMgr@@UAEXKKMMM@Z
void CGfxSfxMgr::MoveSphere(DWORD dwOwner, DWORD dwId, float fX, float fY, float fZ)
{
    CLinkIDNode<SFxSphere, unsigned int>* pcNode = FindSphere(dwOwner, dwId);
    if (pcNode)
        pcNode->m_pcItem->m_vPos.Set(fX, fY, fZ);
}

#define FX_FILE_MAGIC   0x8a56da7a
#define FX_VERSION_1    0x10001
#define FX_VERSION_2    0x20000

// FUNCTION: AOA_2_8_0 0x528d40
// ?Read@CGfxSfxMgr@@QAE_NPAVCDataStream@@@Z
bool CGfxSfxMgr::Read(CDataStream* pcStream)
{
    unsigned int uMagic;
    pcStream->Read(uMagic);
    if (uMagic != FX_FILE_MAGIC)
    {
        pcStream->Rewind(sizeof(uMagic));
        return false;
    }
    Clear();
    unsigned int uVersion;
    pcStream->Read(uVersion);
    if ((uVersion & 0xffff0000) != FX_VERSION_2)
        return ReadOld(pcStream, uVersion);
    unsigned int uSize;
    pcStream->Read(uSize);
    unsigned int uNum;
    pcStream->Read(uNum);
    unsigned int i;
    for (i = 0; i < uNum; i++)
    {
        CGfxSfx* pcGroup = AddGroup("");
        pcGroup->Read(pcStream);
    }
    unsigned int uEmitters;
    pcStream->Read(uEmitters);
    for (i = 0; i < uEmitters; i++)
    {
        CDxSmokeEmitter* pcEmitter = AddEmitter(0);
        pcEmitter->Read(pcStream);
        CGfxSfx* pcGroup = FindGroup(pcEmitter->GetGroupName());
        if (pcGroup)
            pcGroup->AddEmitter(pcEmitter);
    }
    unsigned int uShapes;
    pcStream->Read(uShapes);
    if (uShapes == 1)
        m_cShapes.Read(pcStream);
    return true;
}

// FUNCTION: AOA_2_8_0 0x529090
// ?ReadOld@CGfxSfxMgr@@QAE_NPAVCDataStream@@I@Z
bool CGfxSfxMgr::ReadOld(CDataStream* pcStream, unsigned int uVersion)
{
    unsigned int uSize;
    pcStream->Read(uSize);
    if (uVersion == FX_VERSION_1)
    {
        CStr cName;
        pcStream->Read(cName);
        m_cGroups.RemoveAll();
        AddGroup(cName);
        m_cEmitters.RemoveAll();
        unsigned int uNum;
        pcStream->Read(uNum);
        for (unsigned int i = 0; i < uNum; i++)
        {
            CDxSmokeEmitter* pcEmitter = AddEmitter(0);
            pcEmitter->Read(pcStream);
        }
        return true;
    }
    pcStream->Skip(uSize);
    return false;
}

// FUNCTION: AOA_2_8_0 0x527e00
// ??0CStr@@QAE@PBD@Z
// TEMPLATE: AOA_2_8_0 0x5295c0
// ??1?$CVarArray@USFxFile@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x529470
// ?AddNode@?$CLinkIDList@USFxSphere@@I@@QAEPAV?$CLinkIDNode@USFxSphere@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x529600
// ??_G?$CLinkIDNode@USFxSphere@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f2a0
// class CLinkIDNode<SFxSphere, unsigned int>
// TEMPLATE: AOA_2_8_0 0x529730
// ?AddNode@?$CLinkIDList@VCGfxSfx@@I@@QAEPAV?$CLinkIDNode@VCGfxSfx@@I@@XZ
// SYNTHETIC: AOA_2_8_0 0x529890
// ??_G?$CLinkIDNode@VCGfxSfx@@I@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f2a8
// class CLinkIDNode<CGfxSfx, unsigned int>
// TEMPLATE: AOA_2_8_0 0x5299c0
// ??0?$CPtrDNode@VCDxSmokeEmitter@@@@QAE@PAV?$CPtrDataList@VCDxSmokeEmitter@@@@PAVCDxSmokeEmitter@@PBK@Z
// SYNTHETIC: AOA_2_8_0 0x529a70
// ??_G?$CPtrDNode@VCDxSmokeEmitter@@@@UAEPAXI@Z
// VTABLE: AOA_2_8_0 0x59f2b0
// class CPtrDNode<CDxSmokeEmitter>
// TEMPLATE: AOA_2_8_0 0x529bb0
// ??0?$CLinkIDNode@VCGfxSfx@@I@@QAE@PAV?$CLinkIDList@VCGfxSfx@@I@@@Z
// TEMPLATE: AOA_2_8_0 0x529cd0
// ?Remove@?$CVarArray@VCDxSmokeEmitter@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x529e10
// ?Remove@?$CVarArray@USFxFile@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x529fb0
// ?Add@?$CVarArray@VCDxSmokeEmitter@@@@QAEIIPBVCDxSmokeEmitter@@@Z
// TEMPLATE: AOA_2_8_0 0x52a1a0
// ?Add@?$CVarArray@USFxFile@@@@QAEIIPBUSFxFile@@@Z
// SYNTHETIC: AOA_2_8_0 0x52a400
// ??_ECDxSmokeEmitter@@QAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x52a460
// ??_FCDxSmokeEmitter@@QAEXXZ
// SYNTHETIC: AOA_2_8_0 0x52a470
// ??_ESFxFile@@QAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x52a4d0
// ??4SFxFile@@QAEAAU0@ABU0@@Z
// FUNCTION: AOA_2_8_0 0x52a550
// ??0SFxFile@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x52a570
// ??1SFxFile@@QAE@XZ
