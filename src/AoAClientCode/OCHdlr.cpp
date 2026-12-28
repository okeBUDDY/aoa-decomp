// Outerchange request/reply handler (COCHdlr). The obj sits between
// OCHangerDlg.cpp and OCNameSearch.cpp.

// the headers below need these first
#include "Str.hpp"
#include "WinTypes.hpp"

#include "OCHdlr.hpp"

// FUNCTION: AOA_2_8_0 0x4747E0
// ??0COCHdlr@@QAE@XZ
COCHdlr::COCHdlr() {}

// FUNCTION: AOA_2_8_0 0x474800
// ??1COCHdlr@@QAE@XZ
COCHdlr::~COCHdlr() {}

// FUNCTION: AOA_2_8_0 0x474830
// ?RequestCredits@COCHdlr@@QAEXK@Z
void COCHdlr::RequestCredits(DWORD dwPlayerId) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_CREDITS;
  sReq.m_dwPlayerId = dwPlayerId;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474870
// ?TransferCredits@COCHdlr@@QAEXHKPBDH@Z
void COCHdlr::TransferCredits(int iCredits, DWORD dwPlayerId, const char* pcTo,
                              int iSquad) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_TRANSFER;
  sReq.m_iCredits = iCredits;
  sReq.m_dwPlayerId = dwPlayerId;
  strcpy(sReq.m_acTo, pcTo);
  sReq.m_iSquad = iSquad;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x4748F0
// ?Buy@COCHdlr@@QAEXKPBDH@Z
void COCHdlr::Buy(DWORD dwPlayerId, const char* pcItem, int iAmount) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_BUY;
  sReq.m_dwPlayerId = dwPlayerId;
  sReq.m_iQuantity = 1;
  sReq.m_iAmount = iAmount;
  strcpy(sReq.m_acItem, pcItem);
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474970
// ?Sell@COCHdlr@@QAEXKPBDH@Z
void COCHdlr::Sell(DWORD dwPlayerId, const char* pcItem, int iAmount) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_SELL;
  sReq.m_dwPlayerId = dwPlayerId;
  sReq.m_iQuantity = 1;
  sReq.m_iAmount = iAmount;
  strcpy(sReq.m_acItem, pcItem);
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x4749F0
// ?AddConfigItem@COCHdlr@@QAEXHHPBD@Z
void COCHdlr::AddConfigItem(int iConfig, int iMount, const char* pcItem) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_ADD_CONFIG_ITEM;
  sReq.m_iConfig = iConfig;
  sReq.m_iMount = iMount;
  strcpy(sReq.m_acItem, pcItem);
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474A70
// ?SaveConfig@COCHdlr@@QAEXKPBD0H@Z
void COCHdlr::SaveConfig(DWORD dwPlayerId, const char* pcItem,
                         const char* pcConfig, int iCost) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_SAVE_CONFIG;
  sReq.m_dwPlayerId = dwPlayerId;
  strcpy(sReq.m_acItem, pcItem);
  strcpy(sReq.m_acConfig, pcConfig);
  sReq.m_iCost = iCost;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474B20
// ?RequestConfigItems@COCHdlr@@QAEXK@Z
void COCHdlr::RequestConfigItems(DWORD dwPlayerId) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_CONFIG_ITEMS;
  sReq.m_dwPlayerId = dwPlayerId;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474B60
// ?RequestShips@COCHdlr@@QAEXK@Z
void COCHdlr::RequestShips(DWORD dwPlayerId) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_SHIPS;
  sReq.m_dwPlayerId = dwPlayerId;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474BA0
// ?RequestMissileList@COCHdlr@@QAEXXZ
void COCHdlr::RequestMissileList() {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_MISSILE_LIST;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474BE0
// ?RequestGunList@COCHdlr@@QAEXXZ
void COCHdlr::RequestGunList() {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_GUN_LIST;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474C20
// ?RequestConfigs@COCHdlr@@QAEXK@Z
void COCHdlr::RequestConfigs(DWORD dwPlayerId) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_CONFIGS;
  sReq.m_dwPlayerId = dwPlayerId;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474C60
// ?RequestMounts@COCHdlr@@QAEXXZ
void COCHdlr::RequestMounts() {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_MOUNTS;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474CA0
// ?RequestTransactions@COCHdlr@@QAEXK@Z
void COCHdlr::RequestTransactions(DWORD dwPlayerId) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_TRANSACTIONS;
  sReq.m_dwPlayerId = dwPlayerId;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474CE0
// ?RequestInventory@COCHdlr@@QAEXKH@Z
void COCHdlr::RequestInventory(DWORD dwPlayerId, int iPage) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_INVENTORY;
  sReq.m_dwPlayerId = dwPlayerId;
  sReq.m_iQuantity = iPage;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474D30
// ?RequestOwned@COCHdlr@@QAEXKH@Z
void COCHdlr::RequestOwned(DWORD dwPlayerId, int iPage) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  sReq.m_cType = OC_OWNED;
  sReq.m_dwPlayerId = dwPlayerId;
  sReq.m_iQuantity = iPage;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474D80
// ?RequestStore@COCHdlr@@QAEXKH@Z
void COCHdlr::RequestStore(DWORD dwPlayerId, int iPage) {
  SOCRequest sReq;
  memset(&sReq, 0, sizeof(sReq));
  switch (iPage) {
    case STOREPAGE_SHIPS:
      sReq.m_cType = OC_STORE_SHIPS;
      break;
    case STOREPAGE_MISSILES:
      sReq.m_cType = OC_STORE_MISSILES;
      break;
    case STOREPAGE_PODS:
      sReq.m_cType = OC_STORE_PODS;
      break;
    case STOREPAGE_GUNS:
      sReq.m_cType = OC_STORE_GUNS;
      break;
  }
  sReq.m_dwPlayerId = dwPlayerId;
  sReq.m_cStorePage = (char)iPage;
  Send(&sReq);
}

// FUNCTION: AOA_2_8_0 0x474E00
// ?NotifyChanged@COCHdlr@@QAEXXZ
void COCHdlr::NotifyChanged() {
  for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++)
    m_cListeners.m_pacList[i]->OnChanged();
}

// Hands an answer of the station's store to all listeners, by the kind of
// request.
// FUNCTION: AOA_2_8_0 0x474E30
// ?HandleStructureReturned@COCHdlr@@QAEXPADIPAUSOCReply@@@Z
void COCHdlr::HandleStructureReturned(char* pcData, unsigned int uSize,
                                      SOCReply* psReply) {
  int iType = psReply->m_cType;
  for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++) {
    m_cListeners.m_pacList[i]->OnReply();
    switch (iType) {
      case OC_BUY:
        if (!psReply->m_bFailed) {
          m_cListeners.m_pacList[i]->OnReply();
          m_cListeners.m_pacList[i]->OnChanged();
        } else {
          m_cListeners.m_pacList[i]->OnReply();
          m_cListeners.m_pacList[i]->OnError(psReply);
        }
        break;
      case OC_SELL:
        if (!psReply->m_bFailed) {
          m_cListeners.m_pacList[i]->OnReply();
          m_cListeners.m_pacList[i]->OnChanged();
        } else {
          m_cListeners.m_pacList[i]->OnReply();
          m_cListeners.m_pacList[i]->OnError(psReply);
        }
        break;
      case OC_TRANSFER:
        if (!psReply->m_bFailed)
          m_cListeners.m_pacList[i]->OnReply();
        else {
          m_cListeners.m_pacList[i]->OnReply();
          m_cListeners.m_pacList[i]->OnError(psReply);
        }
        break;
      case OC_SAVE_CONFIG:
        if (!psReply->m_bFailed) {
          m_cListeners.m_pacList[i]->OnReply();
          m_cListeners.m_pacList[i]->OnConfigSaved(psReply->m_dwConfig);
        } else {
          m_cListeners.m_pacList[i]->OnReply();
          m_cListeners.m_pacList[i]->OnError(psReply);
        }
        break;
      case OC_ADD_CONFIG_ITEM:
        m_cListeners.m_pacList[i]->OnConfigItemAdded();
        break;
      case OC_INVENTORY:
        m_cListeners.m_pacList[i]->OnInventory(pcData, uSize);
        break;
      case OC_CREDITS:
        m_cListeners.m_pacList[i]->OnCredits(pcData, uSize);
        break;
      case OC_TRANSACTIONS:
        m_cListeners.m_pacList[i]->OnTransactions(pcData, uSize);
        break;
      case OC_STORE_SHIPS:
        m_cListeners.m_pacList[i]->OnStoreShips(pcData, uSize);
        break;
      case OC_STORE_MISSILES:
        m_cListeners.m_pacList[i]->OnStoreMissiles(pcData, uSize);
        break;
      case OC_STORE_PODS:
        m_cListeners.m_pacList[i]->OnStorePods(pcData, uSize);
        break;
      case OC_STORE_GUNS:
        m_cListeners.m_pacList[i]->OnStoreGuns(pcData, uSize);
        break;
      case OC_OWNED:
        m_cListeners.m_pacList[i]->OnOwned(pcData, uSize);
        break;
      case OC_SHIPS:
        m_cListeners.m_pacList[i]->OnShips(pcData, uSize);
        break;
      case OC_CONFIGS:
        m_cListeners.m_pacList[i]->OnConfigs(pcData, uSize);
        break;
      case OC_MISSILE_LIST:
        m_cListeners.m_pacList[i]->OnMissileList(pcData, uSize);
        break;
      case OC_GUN_LIST:
        m_cListeners.m_pacList[i]->OnGunList(pcData, uSize);
        break;
      case OC_MOUNTS:
        m_cListeners.m_pacList[i]->OnMounts(pcData, uSize);
        break;
      case OC_CONFIG_ITEMS:
        m_cListeners.m_pacList[i]->OnConfigItems(pcData, uSize);
        break;
      default:
        g_cLog.Printf(
            "PANIC COCHdlr::HandleStructureReturned unhandled type [%d]",
            iType);
        break;
    }
  }
}

// FUNCTION: AOA_2_8_0 0x4750B0
// ?AddListener@COCHdlr@@QAEXPAVIOCNotify@@@Z
void COCHdlr::AddListener(IOCNotify* pcNotify) {
  if (pcNotify == NULL) return;
  for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++) {
    if (m_cListeners.m_pacList[i] == pcNotify) return;
  }
  m_cListeners.Add(1u, &pcNotify);
}

// FUNCTION: AOA_2_8_0 0x4751B0
// ?RemoveListener@COCHdlr@@QAEXPAVIOCNotify@@@Z
void COCHdlr::RemoveListener(IOCNotify* pcNotify) {
  for (unsigned int i = 0u; i < m_cListeners.m_uCount; i++) {
    if (m_cListeners.m_pacList[i] == pcNotify) {
      m_cListeners.Remove(i, i);
      return;
    }
  }
}
