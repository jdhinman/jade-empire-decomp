// Function: je_render_005b75a0
// Address:  0x005b75a0 (67 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:15:40.111Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b75a0
/*
 * Notes:
 * CAurRenderItemArray::DelIndex (VA 0x005b75a0, 67 B, Aurora_Renderer_D3D9.cpp) is a CExoArrayList<T>::DelIndex instantiation for a 56-byte (0x38, 14-dword) trivially copyable renderer element type, removing the entry at `nIndex` and compacting all subsequent elements down by one slot.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `__thiscall`, cleans 4 bytes via `ret 0x4`): pointer to the dynamic array header.
 * - `this+0x00` (`m_pElements`): pointer to contiguous array of 56-byte `CAurRenderItem` structs.
 * - `this+0x04` (`m_nCount`): signed 32-bit active element count.
 * - `this+0x08` (`m_nCapacity`): allocated capacity (untouched by `DelIndex`).
 * - `nIndex` (`[esp+0x8]` after `push ebx`): 0-based index of the element to remove.
 * 
 * Algorithm & Side Effects:
 * 1. Unconditionally decrements `m_nCount` (`m_nCount--`).
 * 2. Iterates `i` from `nIndex` while `i < m_nCount`, copying `m_pElements[i + 1]` onto `m_pElements[i]` via 14-dword (`0xe`) `rep movsd` block assignments.
 * 3. Preserves element ordering; does not shrink or reallocate `m_pElements` and assumes `0 <= nIndex <= old_count - 1` (if `nIndex >= m_nCount` after decrement, no copy occurs). Called from `0x5b7a30` and `0x5b7ca0`.
 * 
 * Codegen Notes:
 * Compiled with MSVC 7.1 `/O2 /Oy /G7` (Pentium 4 tuning): uses `add [eax+4], -1` and `add ebx, 1` instead of `dec`/`inc`, computes `nIndex * 56` via shift-subtract-shift (`(ebx*8 - ebx) << 3`), and reloads `m_pElements` and `m_nCount` each iteration due to pointer aliasing across `rep movsd`.
 */

#include "je_common.h"

struct CAurRenderItem {
    uint32_t m_aFields[14];
};

class CAurRenderItemArray {
public:
    CAurRenderItem* m_pElements;
    int m_nCount;
    int m_nCapacity;

    void DelIndex(int nIndex);
};

void CAurRenderItemArray::DelIndex(int nIndex) {
    m_nCount--;
    for (int i = nIndex; i < m_nCount; i++) {
        m_pElements[i] = m_pElements[i + 1];
    }
}
