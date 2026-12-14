// Function: je_ui_0043f950
// Address:  0x0043f950 (55 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:44:02.398Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f950
/*
 * Notes:
 * Subsystem & Role:
 * `CGuiQuickBarPanel::ClearActiveSpecialSlot` is a `__thiscall` UI slot-management helper in `UI_GUI_Menus.cpp` that scans the panel's embedded 10-slot quick-bar array for the first active entry of category `14` (`0x0E`) in state `2`, clears that slot, and refreshes the bar layout.
 * 
 * Parameters & Data Structures:
 * - `this` (`ECX`): pointer to `CGuiQuickBarPanel`, containing an embedded `CQuickSlotBar m_slotBar` at offset `+0x14`.
 * - `CQuickSlotBar`: contains a fixed array `CQuickSlotEntry m_aSlots[10]`, where each `CQuickSlotEntry` is 64 (`0x40`) bytes with `int32_t m_nSlotState` at `+0x00` and `int32_t m_nSlotCategory` at `+0x20`.
 * 
 * Algorithm & Side Effects:
 * The function iterates `nSlot` from `0` through `9`. When it encounters an entry where `m_nSlotCategory == 14` and `m_nSlotState == 2`, it invokes `m_slotBar.ClearSlot(nSlot)`, tail-calls `m_slotBar.RefreshLayout()`, and returns immediately. If no slot matches, the panel is left unmodified.
 * 
 * Edge Cases & Codegen:
 * Only the first matching slot is cleared and refreshed; any subsequent matching entries are not visited. Under MSVC 7.1 `/O2` with `/G7` scheduling, the loop hoists the constant `0x0E` into `EDX`, advances a pointer by `0x40` bytes per iteration alongside `add eax, 1`, and optimizes `m_slotBar.RefreshLayout()` into a sibling tail jump (`pop esi; jmp`).
 */

#include "je_common.h"

struct CQuickSlotEntry {
    int32_t m_nSlotState;
    uint8_t m_aPadding[0x1C];
    int32_t m_nSlotCategory;
    uint8_t m_aTrailer[0x1C];
};

class CQuickSlotBar {
public:
    CQuickSlotEntry m_aSlots[10];

    void ClearSlot(int32_t nSlotIndex);
    void RefreshLayout();
};

class CGuiQuickBarPanel {
public:
    uint8_t m_aHeader[0x14];
    CQuickSlotBar m_slotBar;

    void ClearActiveSpecialSlot();
};

void CGuiQuickBarPanel::ClearActiveSpecialSlot() {
    for (int32_t nSlot = 0; nSlot < 10; ++nSlot) {
        if (m_slotBar.m_aSlots[nSlot].m_nSlotCategory == 14 &&
            m_slotBar.m_aSlots[nSlot].m_nSlotState == 2) {
            m_slotBar.ClearSlot(nSlot);
            m_slotBar.RefreshLayout();
            return;
        }
    }
}
