// Several numbered, named configurations of one kind and which of them is in
// use (original: ..\..\Src\UtilCode\MultiConfig.hpp). The class and method
// names are placeholders; the assert text gives psConfig.
#ifndef MULTICONFIG_HPP
#define MULTICONFIG_HPP

#include "Str.hpp"
#include "LinkList.hpp"

class CDataStream;

// One configuration under its name.
template <class T, class ID>
struct SMultiConfig
{
    SMultiConfig(const ID&) {}
    CStr& GetName() { return m_cName; }

    CStr m_cName;               // +0x00
    T    m_cConfig;             // +0x0c
};

template <class T, class ID = unsigned int>
class CMultiConfig
{
public:
    typedef SMultiConfig<T, ID> CConfig;
    typedef CLinkIDNode<CConfig, ID> CConfigNode;

    CMultiConfig()
    {
        m_cConfigs.SetUnique(true);
        m_idCurConfig = 0;
    }
    virtual ~CMultiConfig() {}                                  // slot 0
    virtual void SaveConfig(T* pcConfig, ID idConfig) = 0;      // slot 1 fill pcConfig in from this object
    virtual void ApplyConfig(T* pcConfig, ID idConfig) = 0;     // slot 2 set this object up as pcConfig says
    virtual void InitConfig(T* pcConfig, ID idConfig) = 0;      // slot 3 pcConfig was just made

    // configuration idConfig, or NULL
    T* GetConfig(ID idConfig)
    {
        CConfigNode* pcNode = m_cConfigs.Find(idConfig);
        if (pcNode && pcNode->m_pcItem)
            return &pcNode->m_pcItem->m_cConfig;
        return NULL;
    }
    // the same through the item: MakeConfig needs this one to match, the callers of
    // GetConfig the other
    T* FindConfig(ID idConfig)
    {
        CConfig* psConfig = m_cConfigs.GetItem(idConfig);
        if (psConfig)
            return &psConfig->m_cConfig;
        return NULL;
    }
    // the one in use, or NULL
    T* GetCurConfig() { return GetConfig(m_idCurConfig); }
    // configuration idConfig, made and put in use if it is new (0x456a40)
    T* MakeConfig(ID idConfig)
    {
        T* pcConfig = FindConfig(idConfig);
        if (!pcConfig)
        {
            CConfigNode* pcNode = m_cConfigs.AddNode(idConfig);
            CConfig* psConfig = pcNode->GetItem();
            pcConfig = &psConfig->m_cConfig;
            m_idCurConfig = idConfig;
            InitConfig(pcConfig, idConfig);
        }
        return pcConfig;
    }
    // the same as MakeConfig, with GetConfig: StoreConfig needs this one (placeholder name)
    T* GetOrMakeConfig(ID idConfig);
    // put configuration iConfig in use, the current one again if it is negative
    bool RecallConfig(int iConfig);
    // configuration iConfig with its name, or the current one; NULL if there is none
    CConfig* GetNamedConfig(int iConfig);
    // save this object as configuration iConfig, or as the current one
    void StoreConfig(int iConfig);
    bool WriteConfigs(CDataStream& rcStream)
    {
        if (m_cConfigs.GetCount() == 0)
            return false;
        rcStream.Write(m_cConfigs.GetCount());
        CConfigNode* pcNode = m_cConfigs.GetFirstNode();
        while (pcNode)
        {
            rcStream.Write(pcNode->GetNodeID());
            pcNode->GetItem()->m_cName.Write(rcStream);
            pcNode->GetItem()->m_cConfig.Write(rcStream);
            pcNode = pcNode->GetNext();
        }
        return true;
    }
    void ReadConfigs(CDataStream& rcStream)
    {
        unsigned int uCount;
        rcStream.Read(uCount);
        for (unsigned int i = 0; i < uCount; i++)
        {
            ID idConfig;
            rcStream.Read(idConfig);
            MakeConfig(idConfig);
            CConfig* psConfig = m_cConfigs.GetItem(idConfig);
#line 212
            AOA_ASSERT(psConfig);
            psConfig->m_cName.Read(rcStream);
            psConfig->m_cConfig.Read(rcStream);
        }
    }

    CLinkIDList<CConfig, ID> m_cConfigs;    // +0x04
    ID                       m_idCurConfig; // +0x14
};

template <class T, class ID>
T* CMultiConfig<T, ID>::GetOrMakeConfig(ID idConfig)
{
    T* pcConfig = GetConfig(idConfig);
    if (!pcConfig)
    {
        pcConfig = &m_cConfigs.AddNode(idConfig)->GetItem()->m_cConfig;
        m_idCurConfig = idConfig;
        InitConfig(pcConfig, idConfig);
    }
    return pcConfig;
}

template <class T, class ID>
bool CMultiConfig<T, ID>::RecallConfig(int iConfig)
{
    if (iConfig < 0)
        iConfig = m_idCurConfig;
    CConfigNode* pcNode = m_cConfigs.FindNode(iConfig);
    CConfig* psConfig = pcNode ? pcNode->m_pcItem : NULL;
    if (!psConfig)
        return false;
    m_idCurConfig = iConfig;
    ApplyConfig(&psConfig->m_cConfig, iConfig);
    return true;
}

template <class T, class ID>
SMultiConfig<T, ID>* CMultiConfig<T, ID>::GetNamedConfig(int iConfig)
{
    if (iConfig < 0)
        iConfig = m_idCurConfig;
    CConfigNode* pcNode = m_cConfigs.FindNode(iConfig);
    if (pcNode && pcNode->m_pcItem)
        return pcNode->m_pcItem;
    return NULL;
}

template <class T, class ID>
void CMultiConfig<T, ID>::StoreConfig(int iConfig)
{
    int idConfig = iConfig < 0 ? m_idCurConfig : iConfig;
    m_idCurConfig = idConfig;
    SaveConfig(GetOrMakeConfig(idConfig), idConfig);
}

#endif
