// Function: je_ui_00587540
// Address:  0x00587540 (299 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:40:41.184Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00587540
/*
 * Notes:
 * CGuiMerchantPanel::ValidateToggleUpgrade (0x00587540, 299 bytes, UI_GUI_Menus.cpp) validates whether the player can toggle (select or deselect) the currently highlighted upgrade tier in the merchant/technique upgrade panel, writing a localized error string reference on failure.
 * 
 * Parameters & Key Offsets:
 * - this (CGuiMerchantPanel*, ecx -> esi): upgrade store UI panel instance.
 *   - +0x00D4 m_pStoreTable (CTwoDATable*): panel-specific 2DA table mapping category/tier to a cost row index (GetIntEntry at 0x00658500).
 *   - +0x305C m_pMerchantState (CMerchantState*): committed upgrade state (+0x10 m_purchasedUpgrades, HasUpgrade at 0x0046B4B0).
 *   - +0x3070 m_pendingUpgrades (CUpgradeMatrix): uncommitted upgrade selections for the current transaction.
 *   - +0x3128 m_nSelectedTier (int32_t, 0-based), +0x312C m_nSelectedCategory (int32_t, 0-based), +0x3134 m_nRemainingSilver (uint32_t).
 * - pErrorStrRef (int32_t*): out-parameter receiving a TLK StrRef when validation fails.
 * - g_pTwoDAHolder (0x0076C928): -> m_pManager->GetTable(0x57) (0x0065E030) for the global upgrade cost 2DA table.
 * 
 * Algorithm & Side Effects:
 * 1. Computes 1-based category row nCategory = m_nSelectedCategory + 1 and queries m_pendingUpgrades.HasUpgrade(nCategory, nTier + 1).
 * 2. If already pending (deselecting): rejects with StrRef 0x585C if permanently purchased in m_pMerchantState->m_purchasedUpgrades, or with StrRef 0x5875 if a higher tier (nTier + 1 < 5) is still pending in m_pendingUpgrades.
 * 3. If not yet pending (selecting): rejects with StrRef 0x585D if nTier > 0 and the prerequisite tier nTier is not pending; otherwise looks up cost row from m_pStoreTable(m_nSelectedCategory, m_nSelectedTier + 2) and silver cost from table 0x57(nCostRow, 2), rejecting with StrRef 0x91EF if (uint32_t)nCost > m_nRemainingSilver.
 * 4. Returns 1 when all checks pass, 0 on any failure.
 * 
 * Codegen Details:
 * - Binding nCategory = m_nSelectedCategory + 1 produces add edi, 0x1 (rather than inc edi) and keeps nTier, nTier + 1, and nCategory in ebx/ebp/edi across all HasUpgrade calls with an 8-byte stack frame for nCostRow and nCost.
 */

typedef signed int int32_t;
typedef unsigned int uint32_t;

class CTwoDATable {
public:
    void GetIntEntry(int32_t nRow, int32_t nCol, int32_t* pOutValue);
};

class CTwoDAManager {
public:
    CTwoDATable* GetTable(int32_t nTableId);
};

class CTwoDAHolder {
public:
    CTwoDAManager* m_pManager;
};

extern CTwoDAHolder* g_pTwoDAHolder;

class CUpgradeMatrix {
public:
    int32_t m_nData;
    int32_t HasUpgrade(int32_t nRow, int32_t nCol);
};

class CMerchantState {
public:
    unsigned char m_pad00[0x10];
    CUpgradeMatrix m_purchasedUpgrades;
};

class CGuiMerchantPanel {
public:
    unsigned char m_pad00[0xD4];
    CTwoDATable* m_pStoreTable;
    unsigned char m_padD8[0x2F84];
    CMerchantState* m_pMerchantState;
    unsigned char m_pad3060[0x10];
    CUpgradeMatrix m_pendingUpgrades;
    unsigned char m_pad3074[0xB4];
    int32_t m_nSelectedTier;
    int32_t m_nSelectedCategory;
    unsigned char m_pad3130[0x04];
    uint32_t m_nRemainingSilver;

    int32_t ValidateToggleUpgrade(int32_t* pErrorStrRef);
};

int32_t CGuiMerchantPanel::ValidateToggleUpgrade(int32_t* pErrorStrRef) {
    int32_t nTier = m_nSelectedTier;
    int32_t nCategory = m_nSelectedCategory + 1;
    CUpgradeMatrix* pPending = &m_pendingUpgrades;

    if (pPending->HasUpgrade(nCategory, nTier + 1)) {
        if (m_pMerchantState->m_purchasedUpgrades.HasUpgrade(nCategory, nTier + 1)) {
            *pErrorStrRef = 0x585C;
            return 0;
        }
        if (nTier + 1 < 5 && pPending->HasUpgrade(nCategory, nTier + 2)) {
            *pErrorStrRef = 0x5875;
            return 0;
        }
    } else {
        if (nTier > 0 && !pPending->HasUpgrade(nCategory, nTier)) {
            *pErrorStrRef = 0x585D;
            return 0;
        }

        CTwoDATable* pCostTable = g_pTwoDAHolder->m_pManager->GetTable(0x57);
        int32_t nCostRow;
        int32_t nCost;
        m_pStoreTable->GetIntEntry(m_nSelectedCategory, m_nSelectedTier + 2, &nCostRow);
        pCostTable->GetIntEntry(nCostRow, 2, &nCost);
        if ((uint32_t)nCost > m_nRemainingSilver) {
            *pErrorStrRef = 0x91EF;
            return 0;
        }
    }

    return 1;
}
