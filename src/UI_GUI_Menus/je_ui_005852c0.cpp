// Function: je_ui_005852c0
// Address:  0x005852c0 (303 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:07:19.527Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005852c0
/*
 * Notes:
 * CPanelStore::ConfirmSellItem (0x005852C0, 303 bytes, UI_GUI_Menus.cpp) finalizes selling the currently selected item in the store UI panel: removes it from the player's store inventory, credits silver to the player creature, updates or destroys the underlying item object, refreshes the store UI lists, and removes any -1 placeholder entry from the listed item IDs.
 * 
 * Parameters & Key Offsets:
 * - this (CPanelStore*, ecx -> esi): merchant/store UI panel instance.
 *   - +0x3FE4 m_aListedItemIds (CStoreItemIdList: +0x3FE4 m_nLength, +0x3FE8 m_nCapacity, +0x3FEC m_pElements; RemoveAt at 0x0057EBE0).
 *   - +0x3FF8 m_pMerchantInv (CMerchantInventory*: HasItem at 0x004E1D70, AddItemQuantity at 0x004E1C40).
 *   - +0x3FFC m_pPlayerInv (CStoreInventory*: RemoveItem at 0x004E2370).
 *   - +0x4000 m_nSelectedItemId (int32_t, -1 when no selection), +0x4004 m_nSelectedItemPrice (int32_t).
 * - g_pAppManager (0x0076C924): +0xA0 CServerExoApp* -> GetPlayerCreature (0x00424700 -> CNWSPlayerCreature*: GetSilver 0x004E6640, SetSilver 0x004E6650, FindInventorySlotByItemId 0x004EB760, RemoveInventorySlot 0x004EB8E0, DetachInventoryItem 0x004EB800).
 * - g_pExoBase (0x0076C588): +0x8 CExoDebug* -> Assert (0x006531F0) on ".\cpanelstore.cpp" line 0x5EC when RemoveInventorySlot returns < 0.
 * 
 * Algorithm & Side Effects:
 * 1. Returns early if m_nSelectedItemId == -1.
 * 2. Removes 1 unit of m_nSelectedItemId from m_pPlayerInv and adds m_nSelectedItemPrice to the player's silver.
 * 3. If m_pMerchantInv already stocks the item, increments its quantity by 1; otherwise locates and removes the item slot from the player creature (asserting on line 0x5EC if invalid) and deletes the detached CStoreItem.
 * 4. Refreshes merchant/player lists and silver display (0x005849F0, 0x00584C20, 0x00583490), resets selection/price to -1 and 0, and calls m_aListedItemIds.Remove(-1).
 * 
 * Codegen Details:
 * - Inlining CStoreItemIdList::Remove(-1) / IndexOf(-1) loads m_nLength and m_pElements via ecx (&m_aListedItemIds) and caches m_nLength in edx across the search loop.
 */

typedef signed int int32_t;
typedef unsigned short uint16_t;

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CStoreItem {
public:
    virtual ~CStoreItem();
};

class CStoreInventory {
public:
    void RemoveItem(uint16_t nItemId, int32_t nCount, int32_t nFlag);
};

class CMerchantInventory {
public:
    int32_t HasItem(uint16_t nItemId, int32_t* pOutSlot);
    void AddItemQuantity(uint16_t nItemId, int32_t nCount);
};

class CNWSPlayerCreature {
public:
    int32_t GetSilver(int32_t nFlag);
    void SetSilver(int32_t nSilver);
    int32_t FindInventorySlotByItemId(int32_t nItemId);
    int32_t RemoveInventorySlot(int32_t nSlot);
    CStoreItem* DetachInventoryItem(int32_t nSlot);
};

class CServerExoApp {
public:
    CNWSPlayerCreature* GetPlayerCreature();
};

class CAppManager {
public:
    unsigned char m_pad00[0xA0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CStoreItemIdList {
public:
    int32_t m_nLength;
    int32_t m_nCapacity;
    int32_t* m_pElements;

    void RemoveAt(int32_t nIndex);

    int32_t IndexOf(int32_t nValue) {
        int32_t nLen = m_nLength;
        for (int32_t i = 0; i < nLen; i++) {
            if (m_pElements[i] == nValue) {
                return i;
            }
        }
        return -1;
    }

    void Remove(int32_t nValue) {
        int32_t nIdx = IndexOf(nValue);
        if (nIdx >= 0) {
            RemoveAt(nIdx);
        }
    }
};

class CPanelStore {
public:
    unsigned char m_pad00[0x3FE4];
    CStoreItemIdList m_aListedItemIds;
    unsigned char m_pad3FF0[0x08];
    CMerchantInventory* m_pMerchantInv;
    CStoreInventory* m_pPlayerInv;
    int32_t m_nSelectedItemId;
    int32_t m_nSelectedItemPrice;

    void RefreshMerchantList();
    void RefreshPlayerList();
    void UpdateSilverDisplay();
    void ConfirmSellItem();
};

void CPanelStore::ConfirmSellItem() {
    if (m_nSelectedItemId == -1) {
        return;
    }

    m_pPlayerInv->RemoveItem((uint16_t)m_nSelectedItemId, 1, 0);
    CNWSPlayerCreature* pPlayer = g_pAppManager->m_pServerExoApp->GetPlayerCreature();
    pPlayer->SetSilver(pPlayer->GetSilver(0) + m_nSelectedItemPrice);

    int32_t nDummy;
    if (m_pMerchantInv->HasItem((uint16_t)m_nSelectedItemId, &nDummy)) {
        m_pMerchantInv->AddItemQuantity((uint16_t)m_nSelectedItemId, 1);
    } else {
        int32_t nSlot = pPlayer->FindInventorySlotByItemId(m_nSelectedItemId);
        if (nSlot >= 0) {
            int32_t nRemoved = pPlayer->RemoveInventorySlot(nSlot);
            if (nRemoved < 0) {
                g_pExoBase->m_pDebug->Assert(0x5EC, ".\\cpanelstore.cpp", 0);
            }
            CStoreItem* pItem = pPlayer->DetachInventoryItem(nRemoved);
            if (pItem) {
                delete pItem;
            }
        }
    }

    RefreshMerchantList();
    RefreshPlayerList();
    UpdateSilverDisplay();

    m_nSelectedItemId = -1;
    m_nSelectedItemPrice = 0;

    m_aListedItemIds.Remove(-1);
}
