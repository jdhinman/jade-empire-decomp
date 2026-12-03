// Function: je_ui_004361d0
// Address:  0x004361d0 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:02:21.815Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_004361d0
/*
 * Notes:
 * Function Purpose: sub_004361d0 (UI_GUI_Menus.cpp) iterates clockwise through the 10-slot circular quick-slot ring starting immediately after m_currentSlot and stopping when it wraps back to m_currentSlot, flagging eligible non-empty slots as dirty/selectable (m_isDirty = 1). Once it encounters the first slot with m_isOccupied == 0, it latches foundEmpty = 1 and marks subsequent slots as candidates (shouldMark = 1). Slots whose m_slotType equals 14 (0x0e, a special style/menu slot category) override the candidate flag directly based on includeSpecialType (stack arg 1): if includeSpecialType is 0, the slot is skipped; if non-zero, it is marked even before an empty slot has been seen. Any candidate slot with a valid m_itemId (!= -1) has m_isDirty set to 1, and shouldMark resets each iteration.
 * 
 * Struct Layout & Offsets:
 * - CQuickSlotMenu::m_slots[10] at +0x000 (stride 0x40 = 64 bytes per CMenuSlotEntry, total 0x280 bytes):
 *   - +0x00: int32_t m_itemId (-1 indicates an invalid/unassigned slot entry)
 *   - +0x20: int32_t m_slotType (compared against 14 / 0x0e for special-type handling)
 *   - +0x38: int32_t m_isOccupied (0 triggers latching of foundEmpty)
 *   - +0x3c: int32_t m_isDirty (written as 1 when eligible)
 * - CQuickSlotMenu::m_currentSlot at +0x2c4 (int32_t active slot index in 0..9).
 * 
 * ABI & Codegen Rationale: This is a __thiscall member function taking two 32-bit stack arguments (ret 0x8); the second argument is unused in this method. Declaring slot via WrapSlotIndex(m_currentSlot + 1) before foundEmpty and shouldMark causes MSVC 2003 (/O2 /Oy) to defer pushing ebx/esi/edi until after the initial index wrap. Writing WrapSlotIndex with if (index < 0) index = 9; else if (index >= 10) index = 0; keeps the branchy jl/xor eax,eax form rather than branchless setge/sub/and masking. Structuring the latch as if (foundEmpty) { shouldMark = 1; } else if (...) { foundEmpty = 1; shouldMark = 1; } raises the frequency weight of constant 1 above 0x0e so edx hoists 1. Writing if (!includeSpecialType) { shouldMark = 0; } else { shouldMark = 1; } allows jump threading into the shared if (shouldMark) block to emit jne L38; jmp L41.
 * 
 * Edge Cases: Because WrapSlotIndex clamps negative values to 9 and values >= 10 to 0, m_currentSlot must lie in [0, 9] to guarantee loop termination; if m_currentSlot were outside 0..9, slot would never equal m_currentSlot and the loop would spin indefinitely. Slots with m_itemId == -1 are never marked dirty even when shouldMark is set. Modders adding custom quick-slot categories should note that type 14 bypasses the foundEmpty latch when includeSpecialType is non-zero and suppresses marking when includeSpecialType is zero.
 */

#include "je_common.h"

struct CMenuSlotEntry {
    int32_t m_itemId;
    uint8_t m_pad04[0x1c];
    int32_t m_slotType;
    uint8_t m_pad24[0x14];
    int32_t m_isOccupied;
    int32_t m_isDirty;
};

class CQuickSlotMenu {
public:
    CMenuSlotEntry m_slots[10];
    uint8_t m_pad280[0x44];
    int32_t m_currentSlot;

    static int32_t WrapSlotIndex(int32_t index) {
        if (index < 0) {
            index = 9;
        } else if (index >= 10) {
            index = 0;
        }
        return index;
    }

    void sub_004361d0(int32_t includeSpecialType, int32_t unusedParam);
};

void CQuickSlotMenu::sub_004361d0(int32_t includeSpecialType, int32_t unusedParam) {
    (void)unusedParam;
    int32_t slot = WrapSlotIndex(m_currentSlot + 1);
    int32_t foundEmpty = 0;
    int32_t shouldMark = 0;

    while (slot != m_currentSlot) {
        if (foundEmpty) {
            shouldMark = 1;
        } else if (m_slots[slot].m_isOccupied == 0) {
            foundEmpty = 1;
            shouldMark = 1;
        }

        if (m_slots[slot].m_slotType == 14) {
            if (!includeSpecialType) {
                shouldMark = 0;
            } else {
                shouldMark = 1;
            }
        }

        if (shouldMark) {
            if (m_slots[slot].m_itemId != -1) {
                m_slots[slot].m_isDirty = 1;
            }
            shouldMark = 0;
        }

        slot = WrapSlotIndex(slot + 1);
    }
}
