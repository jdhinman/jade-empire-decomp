// Function: je_ui_00534fe0
// Address:  0x00534fe0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:56:22.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534fe0
/*
 * Notes:
 * CGuiMenuPanel::HandleCycleInput (UI_GUI_Menus.cpp, 48 bytes, __thiscall) handles a negative-direction GUI input event by advancing a 4-state category/tab index (0..3) with wrap-around and dispatching the updated selection to the panel's category-update method.
 * 
 * Parameters & Layout:
 * - this (ECX): Pointer to a CGuiMenuPanel instance containing a signed 32-bit category index m_nActiveCategory at offset +0x3d60.
 * - nControlId ([esp+0x4]): Unused control/event identifier passed by the GUI input callback signature.
 * - nInputValue ([esp+0x8]): Signed input delta/state; only values strictly less than zero trigger a category advance.
 * 
 * Behavior & Invariants:
 * When nInputValue < 0, increments m_nActiveCategory (+0x3d60) by 1, wraps values greater than 3 back to 0 (cycling through 0, 1, 2, 3), and invokes SetActiveCategory(m_nActiveCategory) (callee at 0x00534570). When nInputValue >= 0, returns immediately with no state change or side effects.
 * 
 * Codegen Notes:
 * MSVC 7.1 /O2 tests [esp+0x8] in-place with cmp/jge, uses memory-operand add DWORD PTR [ecx+0x3d60], 1 followed by cmp/jle and mov 0, then reloads m_nActiveCategory into EAX to push for the __thiscall callee before ret 0x8 without touching callee-saved registers.
 */

#include "je_common.h"

class CGuiMenuPanel {
public:
    uint8_t m_pad00[0x3d60];
    int32_t m_nActiveCategory;

    void SetActiveCategory(int32_t nCategory);
    void HandleCycleInput(int32_t nControlId, int32_t nInputValue);
};

void CGuiMenuPanel::HandleCycleInput(int32_t nControlId, int32_t nInputValue) {
    (void)nControlId;
    if (nInputValue < 0) {
        m_nActiveCategory++;
        if (m_nActiveCategory > 3) {
            m_nActiveCategory = 0;
        }
        SetActiveCategory(m_nActiveCategory);
    }
}
