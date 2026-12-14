// Function: je_ui_00570050
// Address:  0x00570050 (28 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:32:19.305Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00570050
/*
 * Notes:
 * Subsystem & Role:
 * Dialog UI panel event filter CPanelDialog::OnConfirmSelection in UI_GUI_Menus.cpp. Checks whether nEventType matches primary click (1) or the global alternate selection event tag (0x0075B528), and if so tail-calls HandleConfirm(pSender, nEventType) (0x0056FF50).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CPanelDialog* panel instance preserved across the tail call.
 * - pSender ([esp+0x04]): void* UI event source.
 * - nEventType ([esp+0x08]): int event code compared against 1 and &g_nAlternateEventTag.
 * 
 * Algorithm & Side Effects:
 * 1. Tests nEventType == 1 or nEventType == &g_nAlternateEventTag.
 * 2. On match, writes EAX back to [esp+0x08] and sibling tail-jumps to HandleConfirm (0x0056FF50); otherwise returns via ret 0x8.
 * 
 * Compiler Codegen Notes:
 * Matches all 8 instructions of the MSVC 7.1 /O2 event filter and sibling tail-call forwarder cleanly.
 */

extern int g_nAlternateEventTag;

class CPanelDialog {
public:
    void HandleConfirm(void* pSender, int nEventType);
    void OnConfirmSelection(void* pSender, int nEventType);
};

void CPanelDialog::OnConfirmSelection(void* pSender, int nEventType) {
    if (nEventType == 1 || nEventType == (int)&g_nAlternateEventTag) {
        HandleConfirm(pSender, nEventType);
    }
}
