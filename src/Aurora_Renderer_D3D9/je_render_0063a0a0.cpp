// Function: je_render_0063a0a0
// Address:  0x0063a0a0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:10:47.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063a0a0
/*
 * Notes:
 * CRenderDynamicArray::EnsureCapacity (0x0063a0a0, 50 bytes, Aurora_Renderer_D3D9.cpp) ensures that a renderer dynamic array container has at least `nMinCapacity` allocated slots, geometrically growing capacity by powers of two when reallocation is required.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, __thiscall): Pointer to the dynamic array container.
 *   - `+0x00` (`m_pData`): Pointer to the element buffer.
 *   - `+0x04` (`m_nCount`): Active element count.
 *   - `+0x08` (`m_nCapacity`): Signed 32-bit allocated element capacity.
 * - `nMinCapacity` ([esp+0x4]): Minimum required capacity requested by the caller (called from `0x0063b010` and `0x0063bc10`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately (`ret 0x4`) if `nMinCapacity <= m_nCapacity`.
 * 2. Computes initial `nNewCapacity` as `m_nCapacity * 2` when `m_nCapacity != 0`, or `8` when the array is currently unallocated (`m_nCapacity == 0`).
 * 3. Repeatedly doubles `nNewCapacity` (`add eax, eax`) in a loop until `nNewCapacity >= nMinCapacity`.
 * 4. Tail-calls `this->SetCapacity(nNewCapacity)` (`0x00639f80`) to reallocate the backing buffer.
 * 
 * Edge Cases & Codegen:
 * Signed 32-bit comparisons (`jle`, `jge`, `jl`) are used throughout; very large requests that overflow signed `int` would wrap. MSVC 7.1 `/O2` emits the exact 16-byte loop alignment (`lea esp, [esp+0x0]`), overwrites `[esp+0x4]` with `nNewCapacity`, and tail-jumps to `SetCapacity`, matching all 18 instructions and 50 bytes.
 */

#include "je_common.h"

class CRenderDynamicArray {
public:
    void* m_pData;
    int   m_nCount;
    int   m_nCapacity;

    void SetCapacity(int nNewCapacity);
    void EnsureCapacity(int nMinCapacity);
};

void CRenderDynamicArray::EnsureCapacity(int nMinCapacity) {
    if (nMinCapacity > m_nCapacity) {
        int nNewCapacity = (m_nCapacity != 0) ? (m_nCapacity * 2) : 8;
        while (nNewCapacity < nMinCapacity) {
            nNewCapacity *= 2;
        }
        SetCapacity(nNewCapacity);
    }
}
