// Outerchange (item store / hangar / bank) requests and replies. The handler's
// name comes from its log text "PANIC COCHdlr::HandleStructureReturned".
#ifndef OCHDLR_HPP
#define OCHDLR_HPP

#define OC_DESCRIPTION_MAX 4000
#define OC_NUMBER_LEN 20  // of a number as text
#define LIST_COLUMN_WIDTH 100
#define LIST_NAME_WIDTH 150
// Every state of a list's item, for ListView_SetItemState
#define LVIS_ALL (LVIS_FOCUSED | LVIS_SELECTED | LVIS_CUT | LVIS_DROPHILITED)

// Controls and places that the pages of the Outerchange share
#define IDC_OC_TAB 0x498
#define IDC_OC_SHIPS 0x49B
#define IDC_OC_PAGE_FRAME 0x49E  // on the parent: where the page goes
#define ITEM_ICON_PLACE 1, 1     // inside its frame
#define ITEM_ICON_SIZE 128, 128

#include "ClientComm.h"
#include "VarArray.hpp"

// Request and reply types.
enum {
  OC_INVENTORY = 1,
  OC_TRANSFER = 2,
  OC_CREDITS = 3,
  OC_TRANSACTIONS = 4,
  OC_BUY = 5,
  OC_SELL = 6,
  OC_STORE_SHIPS = 7,
  OC_STORE_MISSILES = 8,
  OC_STORE_PODS = 9,
  OC_STORE_GUNS = 10,
  OC_OWNED = 11,
  OC_SHIPS = 12,
  OC_CONFIGS = 13,
  OC_MISSILE_LIST = 14,
  OC_GUN_LIST = 15,
  OC_CONFIG_ITEMS = 16,
  OC_MOUNTS = 17,
  OC_ADD_CONFIG_ITEM = 19,
  OC_SAVE_CONFIG = 20
};

#pragma pack(push, 1)
// The start of every reply.
struct SOCReply {
#if AOA_VERSION >= AOA_2_9_2
  BYTE m_cType;  // +0x00 OC_*
#else
  char m_cType;  // +0x00 OC_*
#endif
  bool m_bFailed;    // +0x01
  DWORD m_dwConfig;  // +0x02 the number of a saved configuration
};
#pragma pack(pop)

// The records the replies carry.

// One stored ship or item.
struct SOCInventoryItem {
  char m_acName[OC_NAME_MAX];                // +0x0000
  char m_acBitmap[OC_NAME_MAX];              // +0x003C file name of its picture
  char m_acDescription[OC_DESCRIPTION_MAX];  // +0x0078
  DWORD m_dwId;                              // +0x1018
  int m_iPrice;                              // +0x101C
  int m_iQuantity;                           // +0x1020
  DWORD m_dwPrice;      // +0x1024 the store's prices depend on its stock
  DWORD m_dwStock;      // +0x1028
  DWORD m_dwFullStock;  // +0x102C
  float m_fDiscount;    // +0x1030 how much less the store pays for it
};

// One entry of the transaction history.
struct SOCTransaction {
  int m_iType;                   // +0x00 OC_TRANSFER, OC_BUY or OC_SELL
  int m_iPrice;                  // +0x04
  int m_iQuantity;               // +0x08
  char m_acItem[OC_NAME_MAX];    // +0x0C
  char m_acDate[OC_NAME_MAX];    // +0x48
  char m_acToFrom[OC_NAME_MAX];  // +0x84
};

// A saved ship configuration.
struct SOCConfig {
  char m_acName[OC_NAME_MAX];  // +0x00
  DWORD m_dwId;                // +0x3C
  DWORD m_dwUnused;            // +0x40
  DWORD m_dwShipId;            // +0x44
};

// One item on a mount of a saved configuration.
struct SOCConfigItem {
  DWORD m_dwConfigId;  // +0x0
  int m_iMount;        // +0x4
  DWORD m_dwItemId;    // +0x8
};

// A place on a ship for a gun or a missile rack.
struct SOCMount {
  DWORD m_dwShipId;       // +0x00
  int m_iType;            // +0x04 OC_MOUNT_*
  unsigned int m_uSize;   // +0x08 the biggest item it takes
  unsigned int m_uSpace;  // +0x0C
  int m_iId;              // +0x10
};
enum {
  OC_MOUNT_GUN = 12,
  OC_MOUNT_TURRET = 13,  // handled like a gun; the name is a guess
  OC_MOUNT_RACK = 20
};

// The pages of the store (COCHdlr::RequestStore)
#define STOREPAGE_MISSILES 1
#define STOREPAGE_PODS 2
#define STOREPAGE_SHIPS 3
#define STOREPAGE_GUNS 4

// A missile or a gun that can be mounted.
struct SOCMountItem {
  char m_acName[OC_NAME_MAX];  // +0x00
  unsigned int m_uSize;        // +0x3C
  unsigned int m_uSpace;       // +0x40 rack space (missile) or price (gun)
  DWORD m_dwId;                // +0x44
};

// An item on the lists of the hanger (the player's ships) and of the store. The
// store never fills in name and price.
struct SOCItem {
  char m_acBitmap[OC_NAME_MAX];              // +0x000
  char m_acName[OC_NAME_MAX];                // +0x03C
  char m_acDescription[OC_DESCRIPTION_MAX];  // +0x078
  int m_iPrice;                              // +0x1018
};

// Gets the Outerchange replies. Every slot is an empty default; the dialogs
// override the ones they show.
// VTABLE: AOA_2_8_0 0x595A6C
class IOCNotify {
 public:
  virtual void OnReply() {}  // slot 0, before each reply
  virtual void OnShips(char* pcData, unsigned int uSize) {}         // slot 1
  virtual void OnGunList(char* pcData, unsigned int uSize) {}       // slot 2
  virtual void OnMissileList(char* pcData, unsigned int uSize) {}   // slot 3
  virtual void OnConfigs(char* pcData, unsigned int uSize) {}       // slot 4
  virtual void OnMounts(char* pcData, unsigned int uSize) {}        // slot 5
  virtual void OnConfigItems(char* pcData, unsigned int uSize) {}   // slot 6
  virtual void OnConfigSaved(DWORD dwConfig) {}                     // slot 7
  virtual void OnConfigItemAdded() {}                               // slot 8
  virtual void OnInventory(char* pcData, unsigned int uSize) {}     // slot 9
  virtual void OnTransactions(char* pcData, unsigned int uSize) {}  // slot 10
  virtual void OnCredits(char* pcData, unsigned int uSize) {}       // slot 11
  virtual void OnUnusedEvent(char* pcData, unsigned int uSize) {
  }  // slot 12, nothing calls it
  virtual void OnError(SOCReply* psReply) {}                         // slot 13
  virtual void OnStoreShips(char* pcData, unsigned int uSize) {}     // slot 14
  virtual void OnStoreMissiles(char* pcData, unsigned int uSize) {}  // slot 15
  virtual void OnStorePods(char* pcData, unsigned int uSize) {}      // slot 16
  virtual void OnStoreGuns(char* pcData, unsigned int uSize) {}      // slot 17
  virtual void OnOwned(char* pcData, unsigned int uSize) {}          // slot 18
  virtual void OnChanged() {}  // slot 19, the holdings changed: ask again
};

// Sends Outerchange requests and hands the replies to its listeners.
class COCHdlr {
 public:
  COCHdlr();
  ~COCHdlr();

  void RequestCredits(DWORD dwPlayerId);
  void TransferCredits(int iCredits, DWORD dwPlayerId, const char* pcTo,
                       int iSquad);
  void Buy(DWORD dwPlayerId, const char* pcItem, int iAmount);
  void Sell(DWORD dwPlayerId, const char* pcItem, int iAmount);
  void AddConfigItem(int iConfig, int iMount, const char* pcItem);
  void SaveConfig(DWORD dwPlayerId, const char* pcItem, const char* pcConfig,
                  int iCost);
  void RequestConfigItems(DWORD dwPlayerId);
  void RequestShips(DWORD dwPlayerId);
  void RequestMissileList();
  void RequestGunList();
  void RequestConfigs(DWORD dwPlayerId);
  void RequestMounts();
  void RequestTransactions(DWORD dwPlayerId);
  void RequestInventory(DWORD dwPlayerId, int iPage);
  void RequestOwned(DWORD dwPlayerId, int iPage);
  void RequestStore(DWORD dwPlayerId, int iPage);

  void NotifyChanged();
  void HandleStructureReturned(char* pcData, unsigned int uSize,
                               SOCReply* psReply);
  void AddListener(IOCNotify* pcNotify);
  void RemoveListener(IOCNotify* pcNotify);

  DWORD m_dwUnused;                    // +0x00 never set by the ctor
  CVarArray<IOCNotify*> m_cListeners;  // +0x04

 private:
  void Send(SOCRequest* psReq) { g_pcComm->SendOuterchange(psReq); }
};

#endif
