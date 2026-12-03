// Function: je_ui_00436390
// Address:  0x00436390 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:29:00.598Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436390
/*
 * Notes:
 * Purpose: Scans a 10-slot circular GUI menu (such as a style/quick-slot wheel in UI_GUI_Menus.cpp) forward from the slot after m_currentIndex until wrapping back to m_currentIndex. Once it encounters the first slot whose m_isActive field (+0x30) is 0, it latches a local flag and marks that slot and every subsequent eligible slot in the loop with m_needsUpdate = 1 (+0x3C), skipping slots with m_slotType == 2 or 14 (+0x20) or an invalid m_itemId == -1 (+0x00). Struct layout: CGuiMenuWheel contains MenuSlot m_slots[10] at +0x000 (stride 0x40 bytes, total 0x280 bytes) and int32_t m_currentIndex at +0x2C4. Each 0x40-byte MenuSlot exposes int32_t m_itemId (+0x00), int32_t m_slotType (+0x20), int32_t m_isActive (+0x30), and int32_t m_needsUpdate (+0x3C). ABI & codegen rationale: __thiscall member function (this in ECX, 0 stack args, plain ret). Using a 32-bit int32_t flag initialized after the initial index wrap keeps ECX pinned to this and triggers MSVC .NET 2003 shrink-wrapping (push esi/edi after the first wrap; push ebx and hoisted mov ebx, 1 inside the loop guard). Assignment-style index wrapping (if < 0 -> 9; else if >= 10 -> 0) avoids branchless setge/dec/and codegen. Writing the loop body as if (found) { ... } else if (m_slots[idx].m_isActive == 0) { found = 1; ... } makes MSVC 2003 hoist 1 into ebx, emit cmp dword ptr [edx+ecx+0x30], 0 paired with lea eax, [edx+ecx], and tail-merge the update block. Edge cases: Callers must keep m_currentIndex within [0, 9]; because the loop terminates when the wrapped index (always 0..9) equals m_currentIndex (reloaded from [ecx+0x2C4] each iteration), an out-of-range m_currentIndex would never terminate. If no visited slot has m_isActive == 0, no slots are modified.
 */

#include "je_common.h"

struct MenuSlot {
    int32_t m_itemId;
    uint8_t m_pad04[0x1C];
    int32_t m_slotType;
    uint8_t m_pad24[0x0C];
    int32_t m_isActive;
    uint8_t m_pad34[0x08];
    int32_t m_needsUpdate;
};

class CGuiMenuWheel {
public:
    MenuSlot m_slots[10];
    uint8_t m_pad280[0x44];
    int32_t m_currentIndex;

    static inline int32_t WrapSlotIndex(int32_t index) {
        if (index < 0) {
            index = 9;
        } else if (index >= 10) {
            index = 0;
        }
        return index;
    }

    void sub_00436390();
};

void CGuiMenuWheel::sub_00436390() {
    int32_t idx = WrapSlotIndex(m_currentIndex + 1);
    int32_t found = 0;
    while (idx != m_currentIndex) {
        if (found) {
            if (m_slots[idx].m_slotType != 2 && m_slots[idx].m_slotType != 14 && m_slots[idx].m_itemId != -1) {
                m_slots[idx].m_needsUpdate = 1;
            }
        } else if (m_slots[idx].m_isActive == 0) {
            found = 1;
            if (m_slots[idx].m_slotType != 2 && m_slots[idx].m_slotType != 14 && m_slots[idx].m_itemId != -1) {
                m_slots[idx].m_needsUpdate = 1;
            }
        }
        idx = WrapSlotIndex(idx + 1);
    }
}
