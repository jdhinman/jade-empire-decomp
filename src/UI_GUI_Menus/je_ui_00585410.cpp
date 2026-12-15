// Function: je_ui_00585410
// Address:  0x00585410 (636 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:07:58.185Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00585410
/*
 * Notes:
 * Handles the Buy button event in the Jade Empire store GUI panel (`CGuiStorePanel::OnBuyButton`, 636 bytes at 0x00585410, SEH-enabled).
 * 
 * Layout and parameters:
 * - `this` (`CGuiStorePanel*`): `m_listBox` (`+0x1138`), `m_pStore` (`+0x3ff0`), `m_pStoreInventory` (`+0x3ffc`), `m_nPendingItemId` (`+0x4000`), `m_pStore2DA` (`+0x4008`).
 * - Ignores events unless `nParam` equals `1` or `&g_nGuiConfirmAction`.
 * - `g_pClientExoApp` (`0x76c924`): `m_pInternal` (`+0xa0`, store row at `+0x1a0`), `m_pGuiManager` (`+0xb4`), `m_pTlkTable` (`+0xbc`).
 * 
 * Algorithm and modding hooks:
 * - Resolves the selected slot (`+0x4c`) to an item ID, checks `CanBuyItem` and player gold.
 * - If affordable, reads `"MaxPrice"` from `m_pStore2DA` (default `0`) and stores `m_nPendingItemId`. Prices above `MaxPrice` open modal panel `7` with custom token `0` set to the item name, StrRef `0xf11`, and `OnConfirmBuy` callbacks (events `5`, `0x29`); otherwise `CompletePurchase()` runs directly.
 * - If unaffordable, opens single-button modal panel `7` with StrRef `0x18fc3` and `OnDismissError`.
 * 
 * Codegen (MSVC 7.1 `/O2 /EHsc`):
 * - Two 12-byte `CExoString` instances drive EH states `0` and `1` in a `0x20`-byte frame; caching `nRow` and `pTlk` avoids `ebp` spilling.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nLength;

    CExoString(const char* szSource);
    ~CExoString();
};

class CStoreItem {
public:
    unsigned long GetNameStrRef();
};

class CStoreInventory {
public:
    void GetItemIdFromSlot(int nSlotIndex, int* pnItemId);
    CStoreItem* GetItem(int nItemId);
};

class CStore {
public:
    int CanBuyItem(int nItemId, int* pnPrice);
};

class C2DA {
public:
    int GetINTEntry(int nRow, const CExoString& sColumn, int* pnValue);
};

class CPlayerCreature {
public:
    int GetGold();
};

class CClientExoAppInternal {
public:
    unsigned char m_pad00[0x1a0];
    int m_nStoreRow;

    CPlayerCreature* GetPlayerCreature();
};

class CGuiStorePanel;
typedef void (CGuiStorePanel::*StoreEventCallback)(int, int);

class CGuiEventDispatcher {
public:
    void AddEventCallback(int nEventId, CGuiStorePanel* pTarget, StoreEventCallback pfnCallback);
};

class CGuiMessageBox {
public:
    unsigned char m_pad00[0x2c4];
    CGuiEventDispatcher m_eventDispatcher;

    void SetMessageStrRef(unsigned long nStrRef);
    void SetSingleButtonMode(int bSingle);
};

class CGuiManager {
public:
    void ShowPanel(int nPanelId, int bParam);
    CGuiMessageBox* GetPanel(int nPanelId);
};

class CTlkTable {
public:
    CExoString GetSimpleString(unsigned long nStrRef, int bAlt, int bParam);
    void SetCustomToken(int nToken, const CExoString& sValue);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xa0];
    CClientExoAppInternal* m_pInternal;
    unsigned char m_padA4[0x10];
    CGuiManager* m_pGuiManager;
    unsigned char m_padB8[0x04];
    CTlkTable* m_pTlkTable;
};

extern CClientExoApp* g_pClientExoApp;
extern int g_nGuiConfirmAction;

struct CGuiListBoxItem {
    unsigned char m_pad00[0x4c];
    int m_nSlotIndex;
};

class CGuiListBox {
public:
    CGuiListBoxItem* GetSelectedItem();
};

class CGuiStorePanel {
public:
    unsigned char m_pad00[0x1138];
    CGuiListBox m_listBox;
    unsigned char m_pad1139[0x3ff0 - 0x1138 - 1];
    CStore* m_pStore;
    unsigned char m_pad3ff4[0x08];
    CStoreInventory* m_pStoreInventory;
    int m_nPendingItemId;
    unsigned char m_pad4004[0x04];
    C2DA* m_pStore2DA;

    void CompletePurchase();
    void OnConfirmBuy(int nControlId, int nParam);
    void OnDismissError(int nControlId, int nParam);
    void OnBuyButton(int nControlId, int nParam);
};

void CGuiStorePanel::OnBuyButton(int nControlId, int nParam) {
    if (nParam != 1 && nParam != (int)&g_nGuiConfirmAction) {
        return;
    }

    int nPrice = 0;
    if (!m_listBox.GetSelectedItem()) {
        return;
    }

    int nSlotIndex = m_listBox.GetSelectedItem()->m_nSlotIndex;
    nParam = 0;
    m_pStoreInventory->GetItemIdFromSlot(nSlotIndex, &nParam);

    int bCanBuy = m_pStore->CanBuyItem(nParam, &nPrice);
    int nPlayerGold = g_pClientExoApp->m_pInternal->GetPlayerCreature()->GetGold();

    if (bCanBuy && nPrice <= nPlayerGold) {
        int nMaxPrice;
        if (m_pStore2DA) {
            CExoString sCol("MaxPrice");
            int nRow = g_pClientExoApp->m_pInternal->m_nStoreRow;
            m_pStore2DA->GetINTEntry(nRow, sCol, &nMaxPrice);
        } else {
            nMaxPrice = 0;
        }

        m_nPendingItemId = nParam;
        if (nPrice > nMaxPrice) {
            g_pClientExoApp->m_pGuiManager->ShowPanel(7, 0);
            CGuiMessageBox* pMsgBox = g_pClientExoApp->m_pGuiManager->GetPanel(7);
            CTlkTable* pTlk = g_pClientExoApp->m_pTlkTable;
            g_pClientExoApp->m_pTlkTable->SetCustomToken(
                0,
                pTlk->GetSimpleString(
                    m_pStoreInventory->GetItem(nParam)->GetNameStrRef(),
                    1,
                    0));
            pMsgBox->SetMessageStrRef(0xf11);
            pMsgBox->m_eventDispatcher.AddEventCallback(5, this, &CGuiStorePanel::OnConfirmBuy);
            pMsgBox->m_eventDispatcher.AddEventCallback(0x29, this, &CGuiStorePanel::OnConfirmBuy);
        } else {
            CompletePurchase();
        }
    } else {
        g_pClientExoApp->m_pGuiManager->ShowPanel(7, 0);
        CGuiMessageBox* pMsgBox = g_pClientExoApp->m_pGuiManager->GetPanel(7);
        pMsgBox->SetMessageStrRef(0x18fc3);
        pMsgBox->m_eventDispatcher.AddEventCallback(5, this, &CGuiStorePanel::OnDismissError);
        pMsgBox->m_eventDispatcher.AddEventCallback(0x29, this, &CGuiStorePanel::OnDismissError);
        pMsgBox->SetSingleButtonMode(1);
    }
}
