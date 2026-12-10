// Function: je_crt_00577db0
// Address:  0x00577db0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:47:17.311Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00577db0
/*
 * Notes:
 * CQuickslotHudPanel::RefreshQuickslotMappings synchronizes two 10-entry quickslot mapping arrays (m_aPrimarySlots at offset 0x3edc and m_aSecondarySlots at offset 0x3f04) from the active configuration object pointed to by m_pConfig at offset 0x4f84. Parameters: implicit this pointer in ecx (CQuickslotHudPanel*). For each index i in [0, 10), the method queries m_pConfig->GetAssignedSlot(0, i), stores the returned integer into m_aPrimarySlots[i], and clamps any out-of-range value (< 0 or >= 10) to -1. It immediately repeats the query with bank index 1 for m_aSecondarySlots[i], again normalizing out-of-range results to -1. All 20 slots are overwritten deterministically with no early exit. MSVC 7.1 /O2 folds the two contiguous 40-byte arrays onto a single walking pointer in esi starting at &m_aSecondarySlots[0] (offset 0x3f04), indexing m_aPrimarySlots[i] as [esi - 0x28] and advancing esi by 4 bytes per iteration.
 */

struct CQuickslotConfig {
    int GetAssignedSlot(int nBankIndex, int nButtonIndex);
};

struct CQuickslotHudPanel {
    unsigned int m_pad00[4023];
    int m_aPrimarySlots[10];
    int m_aSecondarySlots[10];
    unsigned int m_pad3F2C[1046];
    CQuickslotConfig* m_pConfig;

    void RefreshQuickslotMappings();
};

void CQuickslotHudPanel::RefreshQuickslotMappings() {
    for (int i = 0; i < 10; ++i) {
        int nPrimary = m_pConfig->GetAssignedSlot(0, i);
        m_aPrimarySlots[i] = nPrimary;
        if (nPrimary < 0 || nPrimary >= 10) {
            m_aPrimarySlots[i] = -1;
        }
        int nSecondary = m_pConfig->GetAssignedSlot(1, i);
        m_aSecondarySlots[i] = nSecondary;
        if (nSecondary < 0 || nSecondary >= 10) {
            m_aSecondarySlots[i] = -1;
        }
    }
}
