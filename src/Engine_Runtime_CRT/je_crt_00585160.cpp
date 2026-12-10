// Function: je_crt_00585160
// Address:  0x00585160 (315 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:29:21.523Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00585160
/*
 * Notes:
 * CGuiStorePanel::ConfirmPurchase completes an item purchase from the currently selected merchant store slot, querying the item price, decrementing finite store stock, deducting silver from the player character, granting the purchased item, refreshing the store UI panels, and logging the item ID in the purchased-items history.
 * 
 * Parameters and key struct offsets:
 * - `this` (`CGuiStorePanel*`, `ecx`):
 *   - `+0x3fe4`: `CPurchasedItemList m_PurchasedItems` (`Add(const uint32_t&)` at `0x4064a0`).
 *   - `+0x3ff0`: `CStorePriceHelper* m_pPriceHelper` (`CalculatePrice(int32_t, int32_t*)` at `0x4fa2a0`).
 *   - `+0x3ffc`: `CStoreInventory* m_pStoreInventory` (`m_aSlots` at `+0x04`: `m_nCount` at `+0x04`, `m_pElements` at `+0x0c`, 8-byte `CStoreSlot` holding `uint16_t m_nItemId` at `+0x00` and `uint8_t m_nQuantity` at `+0x03`; `RemoveItem(uint16_t, int32_t)` at `0x4e1c40`).
 *   - `+0x4000`: `int32_t m_nSelectedSlot` (`-1` when no slot is selected).
 * - `g_pAppManager->m_pWorld->GetPlayer()` (`0x76c924 -> +0xa0 -> 0x424700`): `CPlayerCharacter*` (`GetSilver()` at `0x4e6640`, `SetSilver(int32_t, int32_t)` at `0x4e6650`, `GrantItem(uint32_t, int32_t, int32_t)` at `0x4cd630`).
 * 
 * Algorithm and codegen notes:
 * - Returns immediately when `m_nSelectedSlot == -1`. Reads `uint16_t nItemId` via `CStoreInventory::GetSlot` (inlining `CStoreSlotArray::operator[]` with the `exobase.h:0x731` bounds assert) and calculates `nPrice`.
 * - If the slot quantity is not infinite (`0xff`), calls `RemoveItem(nItemId, 1)`.
 * - Deducts `nPrice` via `pPlayer->SetSilver(pPlayer->GetSilver() - nPrice, 1)` (the pending `push 1` argument keeps `nPrice` at `[esp+0x18]` during `sub eax, [esp+0x18]`), grants the item, calls `RefreshItemList`, `RefreshPlayerGold`, `RefreshDescription`, resets `m_nSelectedSlot = -1`, and passes `nItemId` to `m_PurchasedItems.Add(const uint32_t&)` (reusing the 4-byte slot at `-0x8` so the frame stays `sub esp, 0x8`).
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CStoreSlot {
    uint16_t m_nItemId;
    uint8_t m_nField02;
    uint8_t m_nQuantity;
    uint32_t m_nField04;
};

struct CStoreSlotArray {
    int32_t m_nCount;
    uint32_t m_nAllocSize;
    CStoreSlot* m_pElements;

    CStoreSlot& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x731, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CStoreInventory {
public:
    uint32_t m_nField00;
    CStoreSlotArray m_aSlots;

    CStoreSlot* GetSlot(int32_t nIndex) {
        if (nIndex < m_aSlots.m_nCount && nIndex >= 0) {
            return &m_aSlots[nIndex];
        }
        return 0;
    }

    void RemoveItem(uint16_t nItemId, int32_t nCount);
};

class CStorePriceHelper {
public:
    void CalculatePrice(int32_t nSlotIndex, int32_t* pOutPrice);
};

class CPlayerCharacter {
public:
    int32_t GetSilver();
    void SetSilver(int32_t nSilver, int32_t bFlag);
    void GrantItem(uint32_t nItemId, int32_t a, int32_t b);
};

class CWorldManager {
public:
    CPlayerCharacter* GetPlayer();
};

class CAppManager {
public:
    uint8_t m_pad00[0xa0];
    CWorldManager* m_pWorld;
};

extern CAppManager* g_pAppManager;

class CPurchasedItemList {
public:
    void Add(const uint32_t& nItemId);
};

class CGuiStorePanel {
public:
    uint8_t m_pad00[0x3fe4];
    CPurchasedItemList m_PurchasedItems;
    uint8_t m_pad3FE5[0x0b];
    CStorePriceHelper* m_pPriceHelper;
    uint8_t m_pad3FF4[0x08];
    CStoreInventory* m_pStoreInventory;
    int32_t m_nSelectedSlot;

    void RefreshItemList();
    void RefreshPlayerGold();
    void RefreshDescription();
    void ConfirmPurchase();
};

void CGuiStorePanel::ConfirmPurchase() {
    if (m_nSelectedSlot == -1) {
        return;
    }

    CPlayerCharacter* pPlayer = g_pAppManager->m_pWorld->GetPlayer();
    uint16_t nItemId = m_pStoreInventory->GetSlot(m_nSelectedSlot)->m_nItemId;
    int32_t nPrice;
    m_pPriceHelper->CalculatePrice(m_nSelectedSlot, &nPrice);

    if (m_pStoreInventory->GetSlot(m_nSelectedSlot)->m_nQuantity != 0xff) {
        m_pStoreInventory->RemoveItem(nItemId, 1);
    }

    pPlayer->SetSilver(pPlayer->GetSilver() - nPrice, 1);
    pPlayer->GrantItem(nItemId, 1, 1);

    RefreshItemList();
    RefreshPlayerGold();
    RefreshDescription();

    m_nSelectedSlot = -1;
    m_PurchasedItems.Add(nItemId);
}
