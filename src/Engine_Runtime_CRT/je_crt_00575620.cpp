// Function: je_crt_00575620
// Address:  0x00575620 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:17:08.809Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00575620
/*
 * Notes:
 * CGuiPanel::OnListEvent is a two-argument Aurora GUI panel event callback (thiscall, 8 bytes of stack arguments cleaned via ret 0x8) that filters list-box events and forwards matching selections to the panel's selection handler.
 * 
 * Parameters:
 * - this (ECX): Pointer to the owning CGuiPanel instance.
 * - pControl ([esp+0x8]): Source CGuiControl pointer (unused in this handler, kept for the standard two-parameter GUI event callback signature).
 * - pEventData ([esp+0xC]): Event payload/tag pointer checked against two recognized sentinel values.
 * 
 * Key struct layout & globals:
 * - CGuiPanel+0x143C: m_listBox (embedded CGuiListBox exposing __thiscall int32_t GetSelectedIndex()).
 * - g_specialEventTag: Global static event tag address compared directly against pEventData.
 * 
 * Algorithm & side effects:
 * Unconditionally queries m_listBox.GetSelectedIndex() first, keeping the returned index live in EAX. Then checks whether pEventData equals the sentinel constant (void*)1 or the address &g_specialEventTag. If either matches, invokes this->HandleSelectionEvent(nSelectedIndex, pEventData); otherwise returns without further action.
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2 /Oy) preserves this in ESI, loads pEventData into ECX after GetSelectedIndex() returns in EAX, and performs short-circuit `cmp ecx, 1; je` / `cmp ecx, <addr>; jne` before pushing ECX and EAX for the member call (15 instructions, 44 bytes).
 */

#include "je_common.h"

extern uint32_t g_specialEventTag;

class CGuiListBox {
public:
    int32_t GetSelectedIndex();
};

class CGuiPanel {
public:
    uint8_t m_pad00[0x143C];
    CGuiListBox m_listBox; // +0x143C

    void HandleSelectionEvent(int32_t nSelectedIndex, void* pEventData);
    void OnListEvent(void* pControl, void* pEventData);
};

void CGuiPanel::OnListEvent(void* pControl, void* pEventData) {
    (void)pControl;
    int32_t nSelectedIndex = this->m_listBox.GetSelectedIndex();
    if (pEventData == (void*)1 || pEventData == &g_specialEventTag) {
        this->HandleSelectionEvent(nSelectedIndex, pEventData);
    }
}
