// Function: je_crt_00532890
// Address:  0x00532890 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:30:33.736Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532890
/*
 * Notes:
 * CGuiPanel::OnPanelEvent is a two-argument Aurora GUI panel event callback (thiscall, 8 bytes of stack arguments cleaned via ret 0x8) that transitions the panel into state 2 when triggered by event code 1 or -1.
 * 
 * Parameters:
 * - this (ECX): Pointer to the owning CGuiPanel instance.
 * - pControl ([esp+0x4]): Originating control pointer (unused in this handler, retained for the standard two-argument GUI callback signature).
 * - nEventCode ([esp+0x8]): Signed 32-bit event/action code checked against 1 and -1.
 * 
 * Key struct layout & callee:
 * - CGuiPanel+0x3A70: m_nPanelState (uint8_t state byte updated to 2 on matching events).
 * - CGuiPanel::SetPanelState(int32_t nState, int32_t bRefresh) (__thiscall, 2 stack parameters).
 * 
 * Algorithm & side effects:
 * Checks whether nEventCode is 1 or -1 (0xFFFFFFFF). If neither matches, returns immediately without modifying panel state. If either matches, stores 2 into m_nPanelState at this+0x3A70 and calls this->SetPanelState(2, 1) to apply the new state and refresh the panel.
 * 
 * Compiler codegen notes:
 * Because OnPanelEvent and SetPanelState share the exact same __thiscall 8-byte stack argument layout and void return type, MSVC 7.1 (/O2 /Oy) performs a sibling tail-call optimization: it overwrites `[esp+0x8]` with 1 and `[esp+0x4]` with 2 in place and jumps directly to SetPanelState (10 instructions, 45 bytes).
 */

#include "je_common.h"

class CGuiPanel {
public:
    uint8_t m_pad00[0x3A70];
    uint8_t m_nPanelState; // +0x3A70

    void SetPanelState(int32_t nState, int32_t bRefresh);
    void OnPanelEvent(void* pControl, int32_t nEventCode);
};

void CGuiPanel::OnPanelEvent(void* pControl, int32_t nEventCode) {
    (void)pControl;
    if (nEventCode == 1 || nEventCode == -1) {
        this->m_nPanelState = 2;
        this->SetPanelState(2, 1);
    }
}
