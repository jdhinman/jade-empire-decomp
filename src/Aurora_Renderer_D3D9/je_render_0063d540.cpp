// Function: je_render_0063d540
// Address:  0x0063d540 (69 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:39:46.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d540
/*
 * Notes:
 * CExoArrayList_Vector4::DelIndex (Aurora_Renderer_D3D9.cpp) removes an element at a specified index from a 16-byte-stride `CExoArrayList` by decrementing the element count and shifting all subsequent elements left by one slot.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): `CExoArrayList` header with 16-byte elements:
 *   - `0x00` (`Vector4* m_pElement`): Pointer to contiguous array of 16-byte elements.
 *   - `0x04` (`int32_t m_nNum`): Current active element count.
 *   - `0x08` (`int32_t m_nAllocatedSize`): Allocated capacity (unchanged by removal).
 * - `nIndex` (`int32_t`, `[esp+0x4]`): Zero-based index of the element to remove.
 * 
 * Algorithm & Side Effects:
 * 1. Decrements `m_nNum` by 1.
 * 2. Iterates `nIndex` up to the new `m_nNum` (skipping the loop if removing the last element or if `nIndex >= m_nNum`).
 * 3. Copies each 16-byte element `m_pElement[nIndex + 1]` into `m_pElement[nIndex]` via four 32-bit dword moves.
 * 
 * Codegen & ABI:
 * - MSVC 7.1 `/O2 /Oy /G7` `__thiscall` (`ret 0x4`). Mutating `nIndex` directly as the loop counter (rather than introducing a separate `int i`) assigns `esi` to the index and `edx` to the 16-byte scaled offset (`shl edx, 4` / `add edx, 0x10`), matching all 29 instructions.
 */

#include "je_common.h"

struct CExoArrayList_Vector4 {
    Vector4* m_pElement;
    int32_t m_nNum;
    int32_t m_nAllocatedSize;

    void DelIndex(int32_t nIndex);
};

void CExoArrayList_Vector4::DelIndex(int32_t nIndex) {
    m_nNum--;
    for (; nIndex < m_nNum; ++nIndex) {
        m_pElement[nIndex] = m_pElement[nIndex + 1];
    }
}
