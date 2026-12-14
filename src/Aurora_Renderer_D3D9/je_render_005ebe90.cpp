// Function: je_render_005ebe90
// Address:  0x005ebe90 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:31:37.814Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ebe90
/*
 * Notes:
 * Subsystem & Role: Aurora D3D9 renderer batch/collection mutator (`CAuroraRenderBatch::AddItem`, in `Aurora_Renderer_D3D9.cpp`). Appends a 32-bit element (handle, index, or pointer) to an embedded `CAuroraArrayList` member at offset `+0x04`, growing the backing buffer when capacity is reached.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `__thiscall`, callee-cleaned `ret 4`): Enclosing renderer object:
 *   - `+0x04`: `CAuroraArrayList m_aItems`:
 *     - `+0x04` (`m_aItems+0x00`): `uint32_t* m_pElements`
 *     - `+0x08` (`m_aItems+0x04`): `int32_t m_nCount`
 *     - `+0x0c` (`m_aItems+0x08`): `int32_t m_nArraySize`
 * - `nItem` (`[esp+0x08]` after `push esi`): 32-bit value appended to the array.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `m_aItems.m_nCount` against `m_aItems.m_nArraySize`.
 * 2. When equal (buffer full or unallocated), computes the new capacity as `m_nArraySize ? m_nArraySize * 2 : 8` and calls `CAuroraArrayList::Allocate` (`0x0059a2d0`, `__thiscall`) with `&m_aItems` in `ecx`.
 * 3. Writes `nItem` to `m_aItems.m_pElements[m_aItems.m_nCount]` and increments `m_aItems.m_nCount` by 1.
 * 
 * Edge Cases & Codegen:
 * Handles empty/unallocated arrays (`m_nArraySize == 0`) by requesting an initial allocation of 8 elements. MSVC 7.1 (`/O2 /G7`) computes `&m_aItems` into `esi` via `lea esi, [ecx+0x4]`, uses `add eax, eax` for doubling, and emits `add DWORD PTR [esi+0x4], 0x1` under Pentium 4 tuning.
 */

#include "je_common.h"

class CAuroraArrayList {
public:
    uint32_t* m_pElements;
    int32_t m_nCount;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);

    void Add(uint32_t nValue) {
        if (m_nCount == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nCount] = nValue;
        m_nCount++;
    }
};

class CAuroraRenderBatch {
public:
    uint32_t m_nHeader;
    CAuroraArrayList m_aItems;

    void AddItem(uint32_t nItem);
};

void CAuroraRenderBatch::AddItem(uint32_t nItem) {
    m_aItems.Add(nItem);
}
