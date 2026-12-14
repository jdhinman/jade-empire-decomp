// Function: je_render_0064a210
// Address:  0x0064a210 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:41:37.253Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a210
/*
 * Notes:
 * Subsystem & Role:
 * Dynamic array append method (`CAuroraRenderArray::Add`, `__thiscall`, 54 bytes) inside the Aurora D3D9 renderer (`Aurora_Renderer_D3D9.cpp`). Unlike `CExoArrayList` (which stores count/capacity before the data pointer and uses an initial capacity of 16), this renderer-local container places the element buffer pointer first and grows from an initial capacity of 8.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX` -> `ESI`): pointer to `CAuroraRenderArray` with `uint32_t* m_pElements` at `+0x00`, `int32_t m_nNumElements` at `+0x04`, and `int32_t m_nArraySize` at `+0x08`.
 * - `nElement` (`[esp+0x4]`): `const uint32_t&` reference to the 4-byte value (handle, index, or pointer) to append.
 * 
 * Algorithm & Side Effects:
 * 1. Compares `m_nNumElements` (`[esi+0x4]`) against `m_nArraySize` (`[esi+0x8]`).
 * 2. When the array is full, computes the new capacity (`m_nArraySize ? m_nArraySize * 2 : 8`) and invokes `Allocate(int32_t)` (`0x648350`) to reallocate the backing buffer.
 * 3. Dereferences `nElement`, writes the 32-bit value to `m_pElements[m_nNumElements]`, and increments `m_nNumElements` by 1.
 * 4. No debug assertion is emitted if `m_nNumElements > m_nArraySize`; callers rely on `Allocate` succeeding before writing to `m_pElements`.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy /G7` (Pentium 4 tuning), saving only `ESI` for `this`, emitting `add eax, eax` for capacity doubling and `add DWORD PTR [esi+0x4], 0x1` instead of `inc` to avoid partial-flags stalls, and returning via `ret 0x4`.
 */

#include "je_common.h"

class CAuroraRenderArray {
public:
    uint32_t* m_pElements;
    int32_t m_nNumElements;
    int32_t m_nArraySize;

    void Allocate(int32_t nCapacity);
    void Add(const uint32_t& nElement);
};

void CAuroraRenderArray::Add(const uint32_t& nElement) {
    if (m_nNumElements == m_nArraySize) {
        Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
    }
    m_pElements[m_nNumElements] = nElement;
    m_nNumElements++;
}
