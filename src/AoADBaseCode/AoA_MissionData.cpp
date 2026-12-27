#line 2 "D:\\dv\\aoa\\src\\AoADBaseCode\\AoA_MissionData.cpp"
// The mission file (0x4c9da0-0x4cde31).
#include <time.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include <errno.h>       // not used here, it only sets the number of declarations (docs/pch.md)
#include "Str.hpp"
#include "WinTypes.hpp"
#include "LogFile.hpp"
#include "DataStream.hpp"
#include "AoA_MissionData.hpp"

// FUNCTION: 0x4c9da0
CMission::CMission(const char* pcName)
{
    Clear();
    if (pcName)
        m_cName.Set(pcName);
}

// FUNCTION: 0x4c9f10
CMission::~CMission()
{
}

// FUNCTION: 0x4ca090
void CMission::Write(CDataStream& rcStream)
{
    unsigned int i;
    unsigned int k;

    rcStream.Write((uint32)MISSION_DATAID);
    rcStream.Write((uint32)MISSION_VERSION);
    rcStream.Write(m_cName);
    rcStream.Write((uint32)m_dwUnk24);
    rcStream.WriteShort(m_sUnk28);
    rcStream.WriteShort(m_sUnk2a);
    rcStream.Write(m_cUnk44);
    rcStream.Write(m_cLists.GetCount());
    for (i = 0; i < m_cLists.GetCount(); i++)
    {
        rcStream.Write(m_cLists[i].m_cName);
        for (int j = 0; j < 5; j++)
        {
            rcStream.Write(m_cLists[i].m_acLists[j].GetCount());
            for (k = 0; k < m_cLists[i].m_acLists[j].GetCount(); k++)
                rcStream.Write(m_cLists[i].m_acLists[j][k].m_cName);
        }
    }
    rcStream.Write(m_cGroups.GetCount());
    for (i = 0; i < m_cGroups.GetCount(); i++)
    {
        rcStream.Write(m_cGroups.GetList()[i].m_cName);
        rcStream.Write(m_cGroups.GetList()[i].m_cTeam);
        rcStream.Write((uint32)m_cGroups.GetList()[i].m_dwUnk30);
        rcStream.Write(m_cGroups.GetList()[i].m_cUnk18);
        rcStream.Write(m_cGroups.GetList()[i].m_cUnk24);
        rcStream.Write((uint32)m_cGroups.GetList()[i].m_iType);
        rcStream.Write(m_cGroups.GetList()[i].m_cMembers.GetCount());
        for (k = 0; k < m_cGroups.GetList()[i].m_cMembers.GetCount(); k++)
        {
            rcStream.Write(m_cGroups.GetList()[i].m_cMembers[k].m_cName);
            rcStream.Write(m_cGroups.GetList()[i].m_cMembers[k].m_cUnk0c);
            rcStream.Write(m_cGroups.GetList()[i].m_cMembers[k].m_cUnk18);
            rcStream.Write(m_cGroups.GetList()[i].m_cMembers[k].m_cUnk24);
        }
        rcStream.Write(m_cGroups.GetList()[i].m_cUnk3c);
        rcStream.Write(m_cGroups.GetList()[i].m_cUnk48);
        rcStream.Write(m_cGroups.GetList()[i].m_cUnk54);
        rcStream.Write(m_cGroups.GetList()[i].m_cUnk60);
        rcStream.Write(m_cGroups.GetList()[i].m_cGoals.GetCount());
        for (k = 0; k < m_cGroups.GetList()[i].m_cGoals.GetCount(); k++)
        {
            rcStream.Write(m_cGroups.GetList()[i].m_cGoals[k].m_cName);
            rcStream.Write(m_cGroups.GetList()[i].m_cGoals[k].m_cUnk0c);
            rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwUnk64);
            rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwUnk68);
            rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwUnk6c);
            rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwUnk70);
            rcStream.Write((uint32)m_cGroups.GetList()[i].m_cGoals[k].m_dwUnk74);
        }
        rcStream.Write(m_cGroups.GetList()[i].m_cUnk94.GetCount());
        for (k = 0; k < m_cGroups.GetList()[i].m_cUnk94.GetCount(); k++)
        {
            rcStream.Write(m_cGroups.GetList()[i].m_cUnk94[k].m_cName);
            rcStream.Write(m_cGroups.GetList()[i].m_cUnk94[k].m_cUnk0c);
            rcStream.WriteULong(m_cGroups.GetList()[i].m_cUnk94[k].m_dwX);
            rcStream.WriteULong(m_cGroups.GetList()[i].m_cUnk94[k].m_dwY);
            rcStream.WriteULong(m_cGroups.GetList()[i].m_cUnk94[k].m_dwZ);
            rcStream.WriteULong(m_cGroups.GetList()[i].m_cUnk94[k].m_dwUnk24);
            rcStream.WriteULong(m_cGroups.GetList()[i].m_cUnk94[k].m_dwSpeed);
            rcStream.WriteULong(m_cGroups.GetList()[i].m_cUnk94[k].m_dwUnk2c);
        }
    }
}

// FUNCTION: 0x4cae20
void CMission::Read(CDataStream& rcStream)
{
    Clear();
    uint32 uID;
    rcStream.Read(uID);
#line 399
    AOA_ASSERT(uID == MISSION_DATAID);
    uint32 uVersion;
    rcStream.Read(uVersion);
    if ((uVersion & 0xffff0000) == (MISSION_VERSION & 0xffff0000))
    {
        rcStream.Read(m_cName);
        rcStream.Read((uint32&)m_dwUnk24);
        rcStream.ReadShort(m_sUnk28);
        rcStream.ReadShort(m_sUnk2a);
        rcStream.Read(m_cUnk44);
        uint32 uNum;
        uint32 uItems;
        rcStream.Read(uNum);
        m_cLists.Empty();
        for (; uNum > 0; uNum--)
        {
            SMissionLists sLists;
            rcStream.Read(sLists.m_cName);
            for (int j = 0; j < 5; j++)
            {
                rcStream.Read(uItems);
                for (; uItems > 0; uItems--)
                {
                    SMissionString sString;
                    rcStream.Read(sString.m_cName);
                    sLists.m_acLists[j].Add(1, &sString);
                }
            }
            m_cLists.Add(1, &sLists);
        }
        uint32 uGroups;
        rcStream.Read(uGroups);
        for (; uGroups > 0; uGroups--)
        {
            SMissionGroup sGroup;
            rcStream.Read(sGroup.m_cName);
            rcStream.Read(sGroup.m_cTeam);
            rcStream.Read((uint32&)sGroup.m_dwUnk30);
            rcStream.Read(sGroup.m_cUnk18);
            rcStream.Read(sGroup.m_cUnk24);
            rcStream.Read((uint32&)sGroup.m_iType);
            rcStream.Read(uItems);
            SMissionMember sMember;
            for (; uItems > 0; uItems--)
            {
                rcStream.Read(sMember.m_cName);
                rcStream.Read(sMember.m_cUnk0c);
                rcStream.Read(sMember.m_cUnk18);
                rcStream.Read(sMember.m_cUnk24);
                sGroup.m_cMembers.Add(1, &sMember);
            }
            rcStream.Read(sGroup.m_cUnk3c);
            rcStream.Read(sGroup.m_cUnk48);
            rcStream.Read(sGroup.m_cUnk54);
            rcStream.Read(sGroup.m_cUnk60);
            rcStream.Read(uItems);
            SMissionGoal sGoal;
            for (; uItems > 0; uItems--)
            {
                memset(&sGoal, 0, sizeof(sGoal));
                rcStream.Read(sGoal.m_cName);
                rcStream.Read(sGoal.m_cUnk0c);
                rcStream.Read((uint32&)sGoal.m_dwUnk64);
                rcStream.Read((uint32&)sGoal.m_dwUnk68);
                rcStream.Read((uint32&)sGoal.m_dwUnk6c);
                rcStream.Read((uint32&)sGoal.m_dwUnk70);
                rcStream.Read((uint32&)sGoal.m_dwUnk74);
                sGroup.m_cGoals.Add(1, &sGoal);
            }
            rcStream.Read(uItems);
            SMissionUnk94 sUnk94;
            for (; uItems > 0; uItems--)
            {
                rcStream.Read(sUnk94.m_cName);
                rcStream.Read(sUnk94.m_cUnk0c);
                rcStream.ReadULong(sUnk94.m_dwX);
                rcStream.ReadULong(sUnk94.m_dwY);
                rcStream.ReadULong(sUnk94.m_dwZ);
                rcStream.ReadULong(sUnk94.m_dwUnk24);
                rcStream.ReadULong(sUnk94.m_dwSpeed);
                rcStream.ReadULong(sUnk94.m_dwUnk2c);
                sGroup.m_cUnk94.Add(1, &sUnk94);
            }
            m_cGroups.Add(1, &sGroup);
        }
    }
}

// FUNCTION: 0x4cbc50
void CMission::AddShip(CGameShip* pcShip, const char* pcGroup)
{
    m_cShips.Add(pcShip);
    for (unsigned int i = 0; i < m_cGroups.GetCount(); i++)
    {
        if (m_cGroups[i].m_cName.Compare(pcGroup, true))
        {
            m_cGroups[i].m_cShips.Add(pcShip);
            return;
        }
    }
}

// Compiled from the headers (inlines, template members and deleting destructors).
inline SMissionGroup& SMissionGroup::operator=(const SMissionGroup& rcOther)
{
    CopyText(m_cName, rcOther.m_cName);
    CopyText(m_cTeam, rcOther.m_cTeam);
    CopyText(m_cUnk18, rcOther.m_cUnk18);
    CopyText(m_cUnk24, rcOther.m_cUnk24);
    m_dwUnk30 = rcOther.m_dwUnk30;
    m_iType = rcOther.GetType();
    m_dwUnk38 = rcOther.m_dwUnk38;
    CopyText(m_cUnk3c, rcOther.m_cUnk3c);
    CopyText(m_cUnk48, rcOther.m_cUnk48);
    CopyText(m_cUnk54, rcOther.m_cUnk54);
    CopyText(m_cUnk60, rcOther.m_cUnk60);
    m_cMembers = rcOther.m_cMembers;
    m_cGoals = rcOther.m_cGoals;
    m_cUnk94 = rcOther.m_cUnk94;
    m_cShips = rcOther.m_cShips;
    m_pcLeader = rcOther.m_pcLeader;
    return *this;
}

// FUNCTION: 0x4c9ef0 ??_GCMission@@UAEPAXI@Z
// FUNCTION: 0x4ca010 ??1SMissionLists@@QAE@XZ
// FUNCTION: 0x4cada0 ?WriteULong@CDataStream@@QAEXK@Z
// FUNCTION: 0x4cb870 ?ReadULong@CDataStream@@QAEXAAK@Z
// FUNCTION: 0x4cb8f0 ??0SMissionGroup@@QAE@XZ
// FUNCTION: 0x4cb9b0 ??1SMissionGroup@@QAE@XZ
// FUNCTION: 0x4cbae0 ??1SMissionMember@@QAE@XZ
// FUNCTION: 0x4cbb70 ??1SMissionGoal@@QAE@XZ
// FUNCTION: 0x4cbbf0 ??1SMissionUnk94@@QAE@XZ
// FUNCTION: 0x4cbd80 ??1?$CVarArray@USMissionMember@@@@QAE@XZ
// FUNCTION: 0x4cbdc0 ??1?$CVarArray@USMissionGoal@@@@QAE@XZ
// FUNCTION: 0x4cbe00 ??1?$CVarArray@USMissionUnk94@@@@QAE@XZ
// FUNCTION: 0x4cbe80 ??1?$CVarArray@USMissionLists@@@@QAE@XZ
// FUNCTION: 0x4cbed0 ??1?$CVarArray@USMissionGroup@@@@QAE@XZ
// FUNCTION: 0x4cbf20 ??1?$CVarArray@USMissionUnk84@@@@QAE@XZ
// FUNCTION: 0x4cbf60 ?Remove@?$CVarArray@USMissionMember@@@@QAEXJJ@Z
// FUNCTION: 0x4cc0e0 ?Add@?$CVarArray@USMissionMember@@@@QAEIIPBUSMissionMember@@@Z
// FUNCTION: 0x4cc350 ?Remove@?$CVarArray@USMissionGoal@@@@QAEXJJ@Z
// FUNCTION: 0x4cc510 ?Add@?$CVarArray@USMissionGoal@@@@QAEIIPBUSMissionGoal@@@Z
// FUNCTION: 0x4cc840 ?Remove@?$CVarArray@USMissionUnk94@@@@QAEXJJ@Z
// FUNCTION: 0x4cc9e0 ?Add@?$CVarArray@USMissionUnk94@@@@QAEIIPBUSMissionUnk94@@@Z
// FUNCTION: 0x4ccc80 ?Add@?$CVarArray@USMissionString@@@@QAEIIPBUSMissionString@@@Z
// FUNCTION: 0x4cce60 ?Remove@?$CVarArray@USMissionLists@@@@QAEXJJ@Z
// FUNCTION: 0x4cd050 ?Add@?$CVarArray@USMissionLists@@@@QAEIIPBUSMissionLists@@@Z
// FUNCTION: 0x4cd3b0 ??0SMissionLists@@QAE@XZ
// FUNCTION: 0x4cd420 ?Remove@?$CVarArray@USMissionGroup@@@@QAEXJJ@Z
// FUNCTION: 0x4cd6b0 ?Add@?$CVarArray@USMissionGroup@@@@QAEIIPBUSMissionGroup@@@Z
// FUNCTION: 0x4cda70 ?Remove@?$CVarArray@USMissionUnk84@@@@QAEXJJ@Z
// FUNCTION: 0x4cdb90 ??4?$CVarArray@USMissionUnk94@@@@QAEAAV0@ABV0@@Z
// FUNCTION: 0x4cdbf0 ??4?$CVarArray@PAVCGameShip@@@@QAEAAV0@ABV0@@Z
// FUNCTION: 0x4cdd20 ?Set@?$CVarArray@USMissionMember@@@@QAEXIPBUSMissionMember@@@Z
// FUNCTION: 0x4cdd80 ?Set@?$CVarArray@USMissionGoal@@@@QAEXIPBUSMissionGoal@@@Z
// FUNCTION: 0x4cdde0 ?Set@?$CVarArray@USMissionUnk94@@@@QAEXIPBUSMissionUnk94@@@Z

// emitted here from headers
// FUNCTION: 0x445a80 ??0SMissionMember@@QAE@XZ
// FUNCTION: 0x4e1910 ??1SMissionUnk84@@QAE@XZ
