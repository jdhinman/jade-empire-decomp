// Function: je_crt_0054bd70
// Address:  0x0054bd70 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:24:32.857Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054bd70
/*
 * Notes:
 * Subsystem & Role:
 * UI panel event handler CPanelList::OnSelectDefault. Filters incoming UI events for primary click (1) or the global alternate selection event tag (0x0075B528), and invokes SelectEntry(0) (0x0054BA50) when matched.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelList* panel instance.
 * - pSender ([esp+0x04]): void* unused UI event source.
 * - nEventType ([esp+0x08]): int UI event code compared against 1 and &g_nAlternateEventTag.
 * 
 * Algorithm & Side Effects:
 * 1. Compares nEventType against 1 (je) and &g_nAlternateEventTag (jne skips call).
 * 2. On match, pushes 0 and calls SelectEntry(0) on this, then cleans 8 bytes via ret 0x8.
 * 
 * Compiler Codegen Notes:
 * Comparing against the address of an external global reproduces cmp eax, <addr> cleanly across all 8 instructions.
 */

extern int g_nAlternateEventTag;

class CPanelList {
public:
    void SelectEntry(int nIndex);
    void OnSelectDefault(void* pSender, int nEventType);
};

void CPanelList::OnSelectDefault(void* pSender, int nEventType) {
    if (nEventType == 1 || nEventType == (int)&g_nAlternateEventTag) {
        SelectEntry(0);
    }
}
