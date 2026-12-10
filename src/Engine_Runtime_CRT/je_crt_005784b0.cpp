// Function: je_crt_005784b0
// Address:  0x005784b0 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:02:26.790Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005784b0
/*
 * Notes:
 * CGuiStylePresetPanel::ApplyCurrentTabEntries (VA 0x005784b0, 122 B, Engine_Runtime_CRT.cpp / GUI preset panel subsystem) iterates over the 10 slot entries corresponding to the currently active tab (tab 0 or tab 1), applies each slot entry, and tail-calls RefreshTabView to update the screen.
 * 
 * Parameters & Layout:
 * - this (ECX): CGuiStylePresetPanel* containing:
 *   - +0x3edc: m_aPrimaryEntries[10] (int[10], 40 bytes, used when m_nActiveTab == 0)
 *   - +0x3f04: m_aSecondaryEntries[10] (int[10], 40 bytes, used when m_nActiveTab == 1)
 *   - +0x4f88: m_nActiveTab (int active tab index: 0 or 1)
 * 
 * Algorithm & Side Effects:
 * 1. Tests m_nActiveTab == 1. If true, loops i = 0..9 advancing a pointer across m_aSecondaryEntries (+0x3f04) and calls ApplyTabEntry(m_nActiveTab, i, m_aSecondaryEntries[i]) (VA 0x00578010) on each slot.
 * 2. Otherwise tests m_nActiveTab == 0. If true, loops i = 0..9 across m_aPrimaryEntries (+0x3edc) and calls ApplyTabEntry(m_nActiveTab, i, m_aPrimaryEntries[i]).
 * 3. Regardless of which tab was active, invokes RefreshTabView() (VA 0x00577b60) as a sibling tail call (jmp 0x577b60).
 * 
 * Modding & Codegen Notes:
 * The 10-slot limit is hard-coded in both loops (`cmp edi, 0xa`); modders expanding preset capacity must adjust both arrays and loop limits. Because ApplyTabEntry is an opaque external call, MSVC reloads m_nActiveTab (+0x4f88) on each iteration and tail-duplicates the RefreshTabView() tail jump into the tab 1 branch.
 */

class CGuiStylePresetPanel {
public:
    unsigned char m_pad00[0x3edc];
    int m_aPrimaryEntries[10];        // +0x3edc..+0x3f03
    int m_aSecondaryEntries[10];      // +0x3f04..+0x3f2b
    unsigned char m_pad3f2c[0x105c];
    int m_nActiveTab;                 // +0x4f88

    void ApplyTabEntry(int nTab, int nSlot, int nEntryId);
    void RefreshTabView();
    void ApplyCurrentTabEntries();
};

void CGuiStylePresetPanel::ApplyCurrentTabEntries() {
    if (m_nActiveTab == 1) {
        for (int i = 0; i < 10; i++) {
            ApplyTabEntry(m_nActiveTab, i, m_aSecondaryEntries[i]);
        }
    } else if (m_nActiveTab == 0) {
        for (int i = 0; i < 10; i++) {
            ApplyTabEntry(m_nActiveTab, i, m_aPrimaryEntries[i]);
        }
    }
    RefreshTabView();
}
