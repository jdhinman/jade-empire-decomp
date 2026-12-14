// Function: je_ui_0043fa50
// Address:  0x0043fa50 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:09:28.525Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043fa50
/*
 * Notes:
 * CGuiMenuState::HasActiveItems queries whether a GUI menu state object currently has any active/displayable entries (thiscall, 0 stack parameters, returns int32_t 1 or 0 in EAX).
 * 
 * Parameters:
 * - this (ECX): Pointer to the CGuiMenuState instance.
 * 
 * Key struct layout offsets on CGuiMenuState:
 * - +0x04: m_bHasContext (int32_t, nonzero when secondary/primary menu context is valid).
 * - +0x0C: m_bPrimaryActive (int32_t, nonzero when primary flag/count is active).
 * - +0x10: m_bSecondaryActive (int32_t, nonzero when secondary flag/count is active).
 * - +0x14: m_slotTable (embedded CGuiSlotTable whose GetActiveSlotCount() counts 0x40-byte slot entries with valid ID != -1 and hidden flag == 0).
 * 
 * Algorithm & side effects:
 * Pure query with no state mutations. First invokes m_slotTable.GetActiveSlotCount(); if the count is > 0, immediately returns 1. Otherwise checks whether either m_bPrimaryActive or m_bSecondaryActive is nonzero AND m_bHasContext is nonzero; if that condition fails, returns 0, otherwise returns 1.
 * 
 * Compiler codegen notes:
 * Structuring the guard with `return 0` inside the inner `if` and `return 1` as the final tail return makes MSVC 7.1 (/O2 /Oy) emit the `xor eax, eax; pop esi; ret` block before `mov eax, 1; pop esi; ret` with exact short-circuit branch polarities (`jg`, `jne`, `je`, `jne`) across all 18 instructions (44 bytes).
 */

#include "je_common.h"

class CGuiSlotTable {
public:
    int32_t GetActiveSlotCount();
};

class CGuiMenuState {
public:
    uint32_t m_nReserved00;
    int32_t m_bHasContext;     // +0x04
    uint32_t m_nReserved08;
    int32_t m_bPrimaryActive;  // +0x0C
    int32_t m_bSecondaryActive;// +0x10
    CGuiSlotTable m_slotTable; // +0x14

    int32_t HasActiveItems();
};

int32_t CGuiMenuState::HasActiveItems() {
    if (this->m_slotTable.GetActiveSlotCount() <= 0) {
        if ((this->m_bPrimaryActive == 0 && this->m_bSecondaryActive == 0) || this->m_bHasContext == 0) {
            return 0;
        }
    }
    return 1;
}
