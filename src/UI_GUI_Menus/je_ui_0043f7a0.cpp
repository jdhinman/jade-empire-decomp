// Function: je_ui_0043f7a0
// Address:  0x0043f7a0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:15:51.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0043f7a0
/*
 * Notes:
 * Role & Subsystem:
 * Slot-indexed control/field accessor (`CGuiMenuPanel::GetSlotControl`) in `UI_GUI_Menus.cpp` (called from `0x004431B0`) that retrieves a 32-bit pointer/value from a fixed-stride (`0x8C` / 140 bytes per entry) embedded slot array at `this + 0xA8C`, guarding against the `0xFF` (invalid/unassigned slot) sentinel.
 * 
 * Parameters & Layout:
 * - `this` (`ECX`, `__thiscall`, callee cleans 4 bytes via `ret 0x4`): pointer to `CGuiMenuPanel`.
 * - `nSlotIndex` (`[esp+0x4]`, `uint32_t`): zero-based slot index, or `0xFF` (`255`) indicating no valid slot.
 * - `this + 0xA8C`: `m_aSlots` (`CGuiMenuSlot[]`), array of `0x8C`-byte (140-byte) slot records where `m_pControl` resides at offset `+0x0` of each record (or at a constant offset into an earlier base array with the same 140-byte stride).
 * - Return (`EAX`, `void*`): `m_aSlots[nSlotIndex].m_pControl` when `nSlotIndex != 0xFF`, or `NULL` (`0`) when `nSlotIndex == 0xFF`.
 * 
 * Algorithm & Side Effects:
 * Compares `nSlotIndex` against the sentinel `0xFF`. If not equal, computes the byte offset `nSlotIndex * 140` (`0x8C`) and returns the 32-bit dword at `this + 0xA8C + nSlotIndex * 0x8C`. If `nSlotIndex == 0xFF`, returns `0`. Pure read-only leaf accessor with no side effects.
 * 
 * Edge Cases & Invariants:
 * Only checks the `0xFF` sentinel; callers must ensure any other `nSlotIndex` is within the bounds of `m_aSlots`.
 * 
 * Compiler Codegen Details:
 * Under MSVC .NET 2003 (`/O2 /Ob2 /Oy`), `if (nSlotIndex != 0xFF)` emits `cmp edx, 0xff; je <null_tail>`, and multiplies by `140` (`7 * 5 * 4`) without `imul` using `lea eax, [edx*8+0]; sub eax, edx; lea eax, [eax+eax*4]; mov eax, [ecx+eax*4+0xa8c]; ret 0x4`, with `xor eax, eax; ret 0x4` at the tail.
 */

#include "je_common.h"

struct CGuiMenuSlot {
    void* m_pControl;
    unsigned char m_aSlotData[0x88]; // total size = 0x8C (140 bytes)
};

class CGuiMenuPanel {
public:
    unsigned char m_aHeader[0xA8C];
    CGuiMenuSlot m_aSlots[16];

    void* GetSlotControl(uint32_t nSlotIndex);
};

void* CGuiMenuPanel::GetSlotControl(uint32_t nSlotIndex) {
    if (nSlotIndex != 0xFF) {
        return m_aSlots[nSlotIndex].m_pControl;
    }
    return 0;
}
