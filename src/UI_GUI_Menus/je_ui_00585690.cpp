// Function: je_ui_00585690
// Address:  0x00585690 (634 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:10:42.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00585690
/*
 * Notes:
 * Implements `CGuiStorePanel::OnBuyAction(void* pControl, void* pEventParam)` (`__thiscall`, `ret 0x8`, 634 bytes, SEH frame `0x24`) in `UI_GUI_Menus.cpp`.
 * 
 * Role & Struct Layout:
 * Handles purchase confirmation in the Jade Empire merchant/store UI panel. Key fields on `CGuiStorePanel`:
 * - `+0xbec`: `CGuiListBox m_itemList` (selected item holds `int32_t m_nItemId` at `+0x4c`)
 * - `+0x3ff0`: `CStoreData* m_pStoreData` (`float m_fBuyMultiplier` at `+0x5c`)
 * - `+0x3ff8`: `CStoreInventory* m_pInventory`
 * - `+0x4000`: `int32_t m_nPendingItemId`
 * - `+0x4004`: `int32_t m_nPendingPrice`
 * - `+0x4008`: `CTwoDA* m_pPriceTable`
 * 
 * Algorithm & Side Effects:
 * Filters for purchase trigger events (`pEventParam == 1 || pEventParam == &g_nPurchaseTriggerTag`), retrieves the global `CStyleDatabase*` from `g_pAppManager->m_pGameWorld` (`+0xa0`), and returns early if no item is selected. Looks up the item's base price and TLK name StrRef (`-1` default) first in `m_pInventory` (`FindItemIndex` / `GetItemByIndex`), falling back to `pStyleDb` (`FindStyleIndex` / `GetStyleByIndex`, reading `m_nBasePrice` at `+0x30` and `m_nNameStrRef` at `+0x0c`). Scales the base price by `m_pStoreData->m_fBuyMultiplier` and stores it in `m_nPendingPrice`. Queries `"MaxPrice"` from `m_pPriceTable` (or `0` if null) and stores `nItemId` in `m_nPendingItemId`. If `nPrice > nMaxPrice`, opens confirmation dialog `7` via `m_pGuiManager` (`+0xb4`), sets TLK custom token `0` to the item's localized name (or `""` when StrRef is `-1`), sets message StrRef `0xF99`, and registers `OnConfirmPurchase` for events `5` and `0x29` on `pDialog->m_eventDispatcher` (`+0x2c4`). Otherwise executes the purchase immediately via `ExecutePurchase()`.
 * 
 * Compiler Codegen Notes:
 * Using `if/else` for `SetCustomToken` eliminates the conditional destructor bitmask, while implicit `const char*` conversion into `const CString12&`, inline `GetStyleDatabase()`/`GetPlayerData()` accessors, and `/G7` inline `fnstcw`/`or ah, 0xc`/`fldcw`/`fistp` conversion reproduce all 172 instructions identically.
 */

#include "je_common.h"

class CString12 {
public:
    char* m_sText;
    uint32_t m_nLength;
    uint32_t m_nExtra;

    CString12();
    CString12(const char* szText);
    ~CString12();
};

class CStoreItemEntry {
public:
    void GetPrice(int32_t* pOutPrice);
    int32_t GetNameStrRef();
};

class CStoreInventory {
public:
    int32_t FindItemIndex(int32_t nItemId, int32_t* pOutIndex);
    CStoreItemEntry* GetItemByIndex(int32_t nIndex);
};

class CStyleRecord {
public:
    uint8_t m_pad00[0x0c];
    int32_t m_nNameStrRef; // +0x0c
    uint8_t m_pad10[0x20];
    int32_t m_nBasePrice;  // +0x30
};

class CStyleDatabase {
public:
    int32_t FindStyleIndex(int32_t nStyleId);
    CStyleRecord* GetStyleByIndex(int32_t nIndex);
};

class CGameWorld {
public:
    uint8_t m_pad000[0x1a0];
    void* m_pPlayerData; // +0x1a0

    void* GetPlayerData() {
        return m_pPlayerData;
    }

    CStyleDatabase* GetStyleDatabase();
};

class CTwoDA {
public:
    int32_t GetIntEntry(void* pRowKey, const CString12& sColumnName, int32_t* pOutValue);
};

class CStoreData {
public:
    uint8_t m_pad00[0x5c];
    float m_fBuyMultiplier; // +0x5c
};

class CListItem {
public:
    uint8_t m_pad00[0x4c];
    int32_t m_nItemId; // +0x4c
};

class CGuiListBox {
public:
    CListItem* GetSelectedItem();
};

class CGuiStorePanel;

typedef void (CGuiStorePanel::*GuiCallbackFn)();

class CGuiEventDispatcher {
public:
    void RegisterCallback(int32_t nEventId, CGuiStorePanel* pTarget, GuiCallbackFn pCallback);
};

class CGuiConfirmDialog {
public:
    uint8_t m_pad000[0x2c4];
    CGuiEventDispatcher m_eventDispatcher; // +0x2c4

    void SetMessageStrRef(int32_t nStrRef);
};

class CGuiManager {
public:
    void ShowDialog(int32_t nDialogId, int32_t bModal);
    CGuiConfirmDialog* GetDialog(int32_t nDialogId);
};

class CTlkTable {
public:
    CString12 GetStringByStrRef(int32_t nStrRef, int32_t nGender, int32_t bFlag);
    void SetCustomToken(int32_t nTokenId, const CString12& sValue);
};

class CAppManager {
public:
    uint8_t m_pad000[0xa0];
    CGameWorld* m_pGameWorld;     // +0xa0
    uint8_t m_pad0a4[0x10];
    CGuiManager* m_pGuiManager;   // +0xb4
    uint8_t m_pad0b8[0x04];
    CTlkTable* m_pTlkTable;       // +0xbc

    CGameWorld* GetGameWorld() {
        return m_pGameWorld;
    }

    CGuiManager* GetGuiManager() {
        return m_pGuiManager;
    }

    CTlkTable* GetTlkTable() {
        return m_pTlkTable;
    }

    CStyleDatabase* GetStyleDatabase() {
        return m_pGameWorld->GetStyleDatabase();
    }
};

extern CAppManager* g_pAppManager;
extern uint32_t g_nPurchaseTriggerTag;

inline CAppManager* GetAppManager() {
    return g_pAppManager;
}

class CGuiStorePanel {
public:
    uint8_t m_pad000[0xbec];
    CGuiListBox m_itemList;       // +0xbec
    uint8_t m_padbf0[0x3400];
    CStoreData* m_pStoreData;     // +0x3ff0
    uint32_t m_nPad3ff4;          // +0x3ff4
    CStoreInventory* m_pInventory;// +0x3ff8
    uint32_t m_nPad3ffc;          // +0x3ffc
    int32_t m_nPendingItemId;     // +0x4000
    int32_t m_nPendingPrice;      // +0x4004
    CTwoDA* m_pPriceTable;        // +0x4008

    void ExecutePurchase();
    void OnConfirmPurchase();
    void OnBuyAction(void* pControl, void* pEventParam);
};

void CGuiStorePanel::OnBuyAction(void* pControl, void* pEventParam) {
    if (pEventParam != (void*)1 && pEventParam != &g_nPurchaseTriggerTag) {
        return;
    }

    CStyleDatabase* pStyleDb = GetAppManager()->GetStyleDatabase();
    if (!m_itemList.GetSelectedItem()) {
        return;
    }

    int32_t nItemId = m_itemList.GetSelectedItem()->m_nItemId;
    int32_t nPrice = 0;
    CString12 sUnused;
    int32_t nFoundIndex;
    int32_t nNameStrRef = -1;

    if (m_pInventory->FindItemIndex(nItemId, &nFoundIndex)) {
        m_pInventory->GetItemByIndex(nFoundIndex)->GetPrice(&nPrice);
        nNameStrRef = m_pInventory->GetItemByIndex(nFoundIndex)->GetNameStrRef();
    } else {
        int32_t nStyleIdx = pStyleDb->FindStyleIndex(nItemId);
        if (nStyleIdx >= 0) {
            CStyleRecord* pRec = pStyleDb->GetStyleByIndex(nStyleIdx);
            nPrice = pRec->m_nBasePrice;
            nNameStrRef = pRec->m_nNameStrRef;
        }
    }

    float fMult = m_pStoreData->m_fBuyMultiplier;
    nPrice = (int32_t)(nPrice * fMult);
    m_nPendingPrice = nPrice;

    int32_t nMaxPrice;
    if (m_pPriceTable) {
        m_pPriceTable->GetIntEntry(GetAppManager()->GetGameWorld()->GetPlayerData(), "MaxPrice", &nMaxPrice);
    } else {
        nMaxPrice = 0;
    }

    m_nPendingItemId = nItemId;
    if (nPrice > nMaxPrice) {
        GetAppManager()->GetGuiManager()->ShowDialog(7, 0);
        CGuiConfirmDialog* pDialog = GetAppManager()->GetGuiManager()->GetDialog(7);
        if (nNameStrRef != -1) {
            GetAppManager()->GetTlkTable()->SetCustomToken(
                0, GetAppManager()->GetTlkTable()->GetStringByStrRef(nNameStrRef, 1, 0));
        } else {
            GetAppManager()->GetTlkTable()->SetCustomToken(0, "");
        }
        pDialog->SetMessageStrRef(0xf99);
        pDialog->m_eventDispatcher.RegisterCallback(5, this, &CGuiStorePanel::OnConfirmPurchase);
        pDialog->m_eventDispatcher.RegisterCallback(0x29, this, &CGuiStorePanel::OnConfirmPurchase);
    } else {
        ExecutePurchase();
    }
}
