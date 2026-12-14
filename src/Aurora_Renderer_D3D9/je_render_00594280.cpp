// Function: je_render_00594280
// Address:  0x00594280 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:29:52.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00594280
/*
 * Notes:
 * Role & Subsystem:
 * CRenderBindingTable::FindSecondarySlotIndex (VA 0x00594280, 53 bytes, Aurora_Renderer_D3D9.cpp) searches a fixed 36-entry binding/mapping table (36 rows of 3 consecutive 32-bit IDs, 12 bytes per entry) for a matching identifier in a specified column and maps hits within the secondary slot range `[4, 11]` to a zero-based index `[0, 7]`.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): Pointer to `CRenderBindingTable`, beginning at `+0x00` with `CRenderBindingSlot m_aSlots[36]` (each 12 bytes: `int m_nIds[3]`).
 * - `nTargetId` ([esp+4]): 32-bit identifier to search for.
 * - `nColumn` ([esp+8]): Column index (`0..2`) selecting which 32-bit field in each 12-byte entry is compared.
 * - Returns `int` (EAX): `i - 4` (in `[0, 7]`) when the first matching row index `i` falls in `[4, 11]`, or `-1` if not found or if the first match lies outside `[4, 11]`.
 * 
 * Algorithm & Edge Cases:
 * Linearly scans `i = 0..35` comparing `nTargetId == m_aSlots[i].m_nIds[nColumn]`. On the first match, it immediately checks `if (i < 4 || i > 11) return -1;` and otherwise returns `i - 4`. Note that if `nTargetId` first appears in rows `0..3`, scanning terminates and returns `-1` even if it also appears in rows `4..11`.
 * 
 * Compiler Codegen:
 * Compiled under MSVC .NET 2003 `/O2 /G7` (Pentium 4 tuning). Strength reduction replaces indexed addressing with a strided pointer `lea ecx, [ecx+edx*4]` incremented by `add ecx, 0xc` per iteration, loop alignment emits `lea ecx, [ecx+0x0]`, and `/G7` emits `add eax, 1`, `or eax, -1` for `-1`, and `add eax, -4` for `i - 4`.
 */

#include "je_common.h"

struct CRenderBindingSlot {
    int m_nIds[3];
};

class CRenderBindingTable {
public:
    CRenderBindingSlot m_aSlots[36];

    int FindSecondarySlotIndex(int nTargetId, int nColumn) const;
};

int CRenderBindingTable::FindSecondarySlotIndex(int nTargetId, int nColumn) const {
    for (int i = 0; i < 36; ++i) {
        if (nTargetId == m_aSlots[i].m_nIds[nColumn]) {
            if (i < 4 || i > 11) {
                return -1;
            }
            return i - 4;
        }
    }
    return -1;
}
