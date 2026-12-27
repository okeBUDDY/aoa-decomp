#line 2 "D:\\dv\\aoa\\Src\\GfxCode\\GfxKtx.cpp"
// The node of a model (original: D:\dv\aoa\Src\GfxCode\GfxKtx.cpp).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "GfxKtx.hpp"
#include "DataStream.hpp"

// The first long of a node in a file; the low word of the second is the
// version. Files older than version 1 have KTXOBJ_DATAID_OLD and no version.
#define KTXOBJ_DATAID      0x8237
#define KTXOBJ_DATAID_OLD  0x8236
#define KTXOBJ_VERSION     0x10003

// FUNCTION: AOA_2_8_0 0x4fae70
// ??0CGfxKtx@@QAE@W4EType@0@@Z
CGfxKtx::CGfxKtx(EType eType) : m_eNodeType(eType)
{
    m_dwUnk38 = 0;
    m_dwUnk3c = 0;
    m_uUnk1c = 0;
    m_dwUnk34 = 30;
    m_uId = KTX_NO_NODE;
    m_uParentId = KTX_NO_NODE;
    m_eParentType = ceNodeNone;
    m_pcParent = NULL;
    m_vPivot.Clear();
    m_cFrame.SetIdentity();
    m_vVelocity.Clear();
    m_cKeys.SetSimpleCopy(true);
}

// SYNTHETIC: AOA_2_8_0 0x4faf20
// ??_GCGfxKtx@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x4faf40
// ??1CGfxKtx@@UAE@XZ
CGfxKtx::~CGfxKtx()
{
}

// FUNCTION: AOA_2_8_0 0x4faf70
// ?SetTime@CGfxKtx@@UAE_NK@Z
bool CGfxKtx::SetTime(DWORD dwTime)
{
    if (dwTime == m_dwTime)
        return false;
    m_cFrame.Update(dwTime);
    m_dwTime = dwTime;
    return true;
}

// FUNCTION: AOA_2_8_0 0x4fafa0
// ?SetPos@CGfxKtx@@QAEXMMM@Z
void CGfxKtx::SetPos(float fX, float fY, float fZ)
{
    m_cFrame.m_vPos.x = fX;
    m_cFrame.m_vPos.y = fY;
    m_cFrame.m_vPos.z = fZ;
}

// FUNCTION: AOA_2_8_0 0x4fafd0
// ?SetMatrix@CGfxKtx@@QAEXPAVCMatrix@@_N@Z
void CGfxKtx::SetMatrix(CMatrix* pcMatrix, bool bPos)
{
    m_cFrame.CopyAxes(*pcMatrix);
    if (bPos)
        SetPos(pcMatrix->m_vPos.x, pcMatrix->m_vPos.y, pcMatrix->m_vPos.z);
}

// FUNCTION: AOA_2_8_0 0x4fb010
// ?SetParent@CGfxKtx@@QAEXPAV1@@Z
void CGfxKtx::SetParent(CGfxKtx* pcNode)
{
#line 132
    AOA_ASSERT(pcNode);
    m_pcParent = pcNode;
    m_uParentId = pcNode->m_uId;
    m_eParentType = pcNode->m_eNodeType;
}

// FUNCTION: AOA_2_8_0 0x4fb060
// ?Copy@CGfxKtx@@QAEXABV1@@Z
void CGfxKtx::Copy(const CGfxKtx& rcOther)
{
    m_eNodeType = rcOther.m_eNodeType;
    m_uId = rcOther.m_uId;
    m_uParentId = rcOther.m_uParentId;
    m_eParentType = rcOther.m_eParentType;
    m_uUnk1c = rcOther.m_uUnk1c;
    m_vPivot = rcOther.m_vPivot;
    m_cKeys = rcOther.m_cKeys;
    m_dwUnk34 = rcOther.m_dwUnk34;
    m_cFrame = rcOther.m_cFrame;
    m_vVelocity = rcOther.m_vVelocity;
}

// FUNCTION: AOA_2_8_0 0x4fb190
// ?Write@CGfxKtx@@QAEXAAVCDataStream@@@Z
void CGfxKtx::Write(CDataStream& rcStream)
{
    rcStream.Write((uint32)KTXOBJ_DATAID);
    rcStream.Write((uint32)KTXOBJ_VERSION);
    rcStream.Write((uint32)m_eNodeType);
    if (m_pcParent)
    {
        rcStream.Write(m_pcParent->m_uId);
        rcStream.Write((uint32)m_pcParent->m_eNodeType);
    }
    else
    {
        rcStream.Write(m_uParentId);
        rcStream.Write((uint32)m_eParentType);
    }
    rcStream.Write(m_uUnk1c);
    rcStream.Write((const CXYZ_f&)m_vPivot);
    rcStream.Write(m_cKeys.m_uCount);
    if (m_cKeys.m_uCount)
        rcStream.WriteData(m_cKeys.m_pacList, m_cKeys.m_uCount * sizeof(SGfxKey));
    rcStream.Write(m_uId);
    rcStream.Write((const CMatrix_f&)(const CMatrix&)m_cFrame);
}

// FUNCTION: AOA_2_8_0 0x4fb520
// ?Write@CDataStream@@QAEXABUCXYZ_f@@@Z
// FUNCTION: AOA_2_8_0 0x4fb5b0
// ?Write@CDataStream@@QAEXABUCMatrix_f@@@Z

// FUNCTION: AOA_2_8_0 0x4fb640
// ?Read@CGfxKtx@@QAEXAAVCDataStream@@@Z
void CGfxKtx::Read(CDataStream& rcStream)
{
    uint32 uTemp;
    rcStream.Read(uTemp);
    if (uTemp == KTXOBJ_DATAID_OLD)
    {
        ReadOld(rcStream, 0);
        return;
    }
#line 358
    AOA_ASSERT(uTemp == KTXOBJ_DATAID);
    uint32 uVersion;
    rcStream.Read(uVersion);
    if ((uVersion & 0xffff0000) != 0x10000)
    {
        ReadOld(rcStream, uVersion);
        return;
    }
    rcStream.Read(uTemp);
#line 373
    AOA_ASSERT(m_eNodeType == (EType)uTemp);
    rcStream.Read(m_uParentId);
    rcStream.Read(uTemp);
    m_eParentType = (EType)uTemp;
    rcStream.Read(m_uUnk1c);
    rcStream.Read((CXYZ_f&)m_vPivot);
    rcStream.Read(uTemp);
    uint32 uKeys = uTemp;
    m_cKeys.RemoveAll();
    m_cKeys.AddNew(uKeys);
    for (uint32 i = 0; i < uTemp; i++)
        rcStream.ReadData(&m_cKeys.m_pacList[i], sizeof(SGfxKey));
    m_vVelocity.Clear();
    m_cFrame.SetIdentity();
    if (uTemp)
    {
        SGfxKey* psKey = m_cKeys.m_pacList;
        m_cFrame.SetQuaternion(psKey->m_fRotW, psKey->m_fRotX, psKey->m_fRotY, psKey->m_fRotZ);
        SetPos(m_cKeys.m_pacList->m_vPos);
    }
    uVersion &= 0xffff;
    if (uVersion > 1)
        rcStream.Read(m_uId);
    if (uVersion >= 3)
    {
        CMatrix cMatrix(true);
        rcStream.Read((CMatrix_f&)cMatrix);
        SetMatrix(&cMatrix, true);
    }
}

// FUNCTION: AOA_2_8_0 0x4fbb00
// ?SetPos@CGfxKtx@@QAEXABU_D3DVECTOR@@@Z
// FUNCTION: AOA_2_8_0 0x4fbb30
// ?Read@CDataStream@@QAEXAAUCMatrix_f@@@Z

// FUNCTION: AOA_2_8_0 0x4fbbc0
// ?ReadOld@CGfxKtx@@QAEXAAVCDataStream@@I@Z
void CGfxKtx::ReadOld(CDataStream& rcStream, uint32 uVersion)
{
    if (uVersion != 0)
        return;
    uint32 uTemp;
    rcStream.Read(uTemp);
#line 437
    AOA_ASSERT(m_eNodeType == (EType)uTemp);
    rcStream.Read(m_uParentId);
    rcStream.Read(uTemp);
    m_eParentType = (EType)uTemp;
    rcStream.Read(m_uUnk1c);
    rcStream.Read((CXYZ_f&)m_vPivot);
    m_vVelocity.x = 0;
    m_vVelocity.y = 0;
    m_vVelocity.z = 0;
    m_cFrame.SetIdentity();
    rcStream.Read(uTemp);
    CVarArray<SGfxOldKey> cOldKeys(true);
    cOldKeys.RemoveAll();
    cOldKeys.AddNew(uTemp);
    if (uTemp)
    {
        rcStream.ReadData(cOldKeys.m_pacList, uTemp * sizeof(SGfxOldKey));
        SetKeyCount(uTemp);
        ClearKeys();
        for (uint32 i = 0; i < uTemp; i++)
        {
            m_cKeys.m_pacList[i].m_vPos = cOldKeys.m_pacList[i].m_vPos;
            m_cKeys.m_pacList[i].m_vScale = cOldKeys.m_pacList[i].m_vScale;
            m_cKeys.m_pacList[i].m_dwUnk08 = cOldKeys.m_pacList[i].m_dwUnk08;
            m_cKeys.m_pacList[i].m_dwUnk04 = cOldKeys.m_pacList[i].m_dwUnk04;
            m_cKeys.m_pacList[i].m_dwTime = cOldKeys.m_pacList[i].m_dwTime;
        }
        SetPos(m_cKeys.m_pacList[0]);
    }
    else
        m_cKeys.RemoveAll();
}

// (one of the empty functions folded at 0x4010f0)
void CGfxKtx::SetAxes(const CMatrix3& rcAxes)
{
}

// TEMPLATE: AOA_2_8_0 0x4fc020
// ?Set@?$CVarArray@USGfxKey@@@@QAEXIPBUSGfxKey@@@Z
// TEMPLATE: AOA_2_8_0 0x4fc060
// ?Remove@?$CVarArray@USGfxKey@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x4fc160
// ?Fill@?$CVarArray@USGfxKey@@@@QAEXE@Z
// TEMPLATE: AOA_2_8_0 0x4fc1a0
// ?Add@?$CVarArray@USGfxKey@@@@QAEIIPBUSGfxKey@@@Z
// TEMPLATE: AOA_2_8_0 0x4fc350
// ?Add@?$CVarArray@USGfxOldKey@@@@QAEIIPBUSGfxOldKey@@@Z
// TEMPLATE: AOA_2_8_0 0x469fa0
// ?Remove@?$CVarArray@USGfxOldKey@@@@QAEXJJ@Z
